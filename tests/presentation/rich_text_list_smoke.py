# SPDX-License-Identifier: Apache-2.0
"""Verify visible list markers using each desktop's native client capture."""

import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "minigui"))

from gui_parity import WindowsClient, X11Client, wait_for


def groups(positions, gap):
    """Return bounding intervals for ink separated by no more than gap pixels."""
    intervals = []
    for pixel in positions:
        if intervals and pixel - intervals[-1][1] <= gap:
            intervals[-1][1] = pixel + 1
        else:
            intervals.append([pixel, pixel + 1])
    return intervals


def marker_shapes(frame, expected_rows, scale):
    # Crop the editor's visible text area, excluding its frame and scrollbar.
    text_box = tuple(pixel * scale for pixel in (12, 8, 420, 218))
    ink = frame.crop(text_box).convert("L").point(lambda value: 255 if value < 100 else 0)
    pixels = ink.load()
    rows = groups((y for y in range(ink.height) if any(pixels[x, y] for x in range(ink.width))), 3 * scale)
    if len(rows) != len(expected_rows):
        raise ValueError(f"expected {len(expected_rows)} visible rows, found {len(rows)}")
    shapes = []
    for (top, bottom), (body, listed) in zip(rows, expected_rows):
        columns = groups((x for x in range(ink.width) if any(pixels[x, y] for y in range(top, bottom))), 8 * scale)
        if len(columns) != int(body) + int(listed):
            raise ValueError(f"unexpected text row with ink groups {columns}")
        if body and columns[-1][1] - columns[-1][0] < 70 * scale:
            raise ValueError(f"the paragraph text is clipped: {columns[-1]}")
        if listed:
            left, right = columns[0]
            marker = ink.crop((left, top, right, bottom))
            marker = marker.crop(marker.getbbox())
            shapes.append((marker.size, marker.tobytes()))
        else:
            shapes.append(None)
    return shapes


EDITOR_TEXT_BOX = (12, 8, 433, 218)


def row_bounds(frame, scale):
    box = tuple(pixel * scale for pixel in EDITOR_TEXT_BOX)
    ink = frame.crop(box).convert("L").point(lambda value: 255 if value < 100 else 0)
    rows = groups((y for y in range(ink.height) if ink.crop((0, y, ink.width, y + 1)).getbbox()), 3 * scale)
    return [ink.crop((0, top, ink.width, bottom)).getbbox() for top, bottom in rows]


def check_right_edges(frame, scale):
    rows = row_bounds(frame, scale)
    edges = [row[2] for row in rows]
    width = (EDITOR_TEXT_BOX[2] - EDITOR_TEXT_BOX[0]) * scale
    if len(edges) != 3 or min(edges) < width * 0.7 or max(edges) - min(edges) > 2 * scale:
        raise ValueError(f"right-aligned text ended at different positions {edges}")
    return rows


def check_right_list(text, listed, scale):
    if len(listed) != len(text):
        raise ValueError(f"expected three right-aligned list items, found {listed}")
    for (left, _, right, _), (marker, _, end, _) in zip(text, listed):
        if marker >= left - 12 * scale or abs(end - right) > 2 * scale:
            raise ValueError(f"list marker should extend left from right-aligned text: {(left, right)} -> {(marker, end)}")


def check_right_insets(text, listed, scale):
    expected = [41, 0, 80]  # 615, 0 and 1,200 twips at 96 DPI.
    offsets = [plain[2] - indented[2] for plain, indented in zip(text, listed)]
    if len(listed) != len(expected) or any(
        abs(measured - reference * scale) > 4 * scale for measured, reference in zip(offsets, expected)
    ):
        raise ValueError(f"unexpected right indents in the rendered paragraphs: {offsets}")
    return listed


def check_right_inset_terminal(text, listed, scale):
    check_right_list(text, listed[:-1], scale)
    left, _, right, _ = listed[-1]
    if right - left > 40 * scale or abs(right - text[-1][2]) > 8 * scale:
        raise ValueError(f"the empty list marker did not respect the right indent: {(left, right)}")


def check_centered(text, listed, scale):
    if len(text) != 2 or len(listed) != len(text):
        raise ValueError(f"expected two centered rows, found {listed}")
    for (left, _, right, _), (marker, _, end, _) in zip(text, listed):
        if end - marker <= right - left or abs(marker + end - left - right) > 6 * scale:
            raise ValueError(f"marker and text should be centered together: {(left, right)} -> {(marker, end)}")


def check_centered_terminal(text, listed, scale):
    if len(listed) != 3:
        raise ValueError(f"expected a visible third, empty list item, found {listed}")
    check_centered(text, listed[:2], scale)
    left, _, right, _ = text[-1]
    marker, _, end, _ = listed[-1]
    if end - marker >= (right - left) / 2 or abs(marker + end - left - right) > 24 * scale:
        raise ValueError(f"terminal marker should be centered: {(left, right)} -> {(marker, end)}")
    return end - marker


def check_right_terminal(text, listed, scale):
    if len(listed) != 3:
        raise ValueError(f"expected a visible third, empty list item, found {listed}")
    check_centered(text, listed[:2], scale)
    left, _, right, _ = text[-1]
    marker, _, end, _ = listed[-1]
    width = (EDITOR_TEXT_BOX[2] - EDITOR_TEXT_BOX[0]) * scale
    if marker < width * 0.9 or end - marker >= (right - left) / 2:
        raise ValueError(f"terminal marker should be right-aligned: {(marker, end)}")


def send_key(client, window, text, windows):
    if windows:
        editor = client.user32.ChildWindowFromPointEx(window, client.types.POINT(16, 16), 0x7)
        if not editor or editor == window:
            raise RuntimeError("The native Rich Edit control is unavailable")
        if text == "\r":
            for message, flags in ((0x0100, 0x001C0001), (0x0101, 0xC01C0001)):  # VK_RETURN
                if not client.user32.PostMessageW(editor, message, 13, flags):
                    raise RuntimeError("Could not post Enter to Rich Edit")
            return
        for character in text:
            if not client.user32.PostMessageW(editor, 0x0102, ord(character), 1):  # WM_CHAR
                raise RuntimeError("Could not post a keyboard character to Rich Edit")
        return
    subprocess.run(["xdotool", "windowfocus", "--sync", str(window)], check=True, timeout=5)
    if text == "\r":
        subprocess.run(["xdotool", "key", "Return"], check=True, timeout=5)
    else:
        subprocess.run(["xdotool", "type", text], check=True, timeout=5)


def main(executable):
    windows = sys.platform == "win32"
    client = WindowsClient() if windows else X11Client()
    scale = 1 if windows else int(os.environ.get("GDK_SCALE", "1"))
    executable = Path(executable).resolve()
    with tempfile.TemporaryDirectory(prefix="minigui-rtf-list-") as directory:
        with subprocess.Popen([str(executable), directory]) as app:
            try:
                marker_sets = {}
                centered = []
                plain, numbered, empty = (True, False), (True, True), (False, True)
                phases = {
                    "plain": (plain,) * 4,
                    "bullets": (numbered,) * 4,
                    "decimals": (numbered,) * 4,
                    "undone": (numbered,) * 4,
                    "reset": (numbered, plain, numbered, numbered),
                    "enter-terminal": "\r",
                    "terminal-empty": (numbered, empty),
                    "type-terminal": "MMMMMMMMMM",
                    "terminal-typed": (numbered, numbered),
                    "enter-next": "\r",
                    "terminal-next": (numbered, numbered, empty),
                    "exit-terminal": "\r",
                    "terminal-exited": (numbered, numbered),
                    "terminal-undo": (numbered, numbered, empty),
                    "terminal-redo": (numbered, numbered),
                    "terminal-formatted": (plain, empty),
                    "terminal-reopened": (plain, empty),
                    "right-aligned": (plain,) * 3,
                    "right-decimals": (numbered,) * 3,
                    "right-decimals-reopened": (numbered,) * 3,
                    "right-decimals-realigned": (numbered,) * 3,
                    "right-inset": (plain,) * 3,
                    "right-inset-decimals": (numbered,) * 3,
                    "right-inset-reopened": (numbered,) * 3,
                    "right-inset-enter": "\r",
                    "right-inset-terminal": (numbered, numbered, numbered, empty),
                    "right-inset-terminal-reopened": (numbered, numbered, numbered, empty),
                    "centered-text": (plain,) * 2,
                    "centered-bullets": (numbered,) * 2,
                    "centered-realigned": (numbered,) * 2,
                    "centered-decimals": (numbered,) * 2,
                    "centered-enter-terminal": "\r",
                    "centered-terminal": (numbered, numbered, empty),
                    "centered-terminal-reopened": (numbered, numbered, empty),
                    "centered-terminal-bullet": (numbered, numbered, empty),
                    "right-terminal-bullet": (numbered, numbered, empty),
                    "right-terminal-reopened": (numbered, numbered, empty),
                }
                for phase, action in phases.items():
                    title = "MiniGui rich lists " + phase
                    window = wait_for(app, title, lambda: client.find(app.pid, title))
                    if isinstance(action, str):
                        send_key(client, window, action, windows)
                        continue
                    time.sleep(0.15)
                    frame = client.capture(window)
                    try:
                        if phase == "right-aligned":
                            right_aligned = check_right_edges(frame, scale)
                        elif phase.startswith("right-decimals"):
                            check_right_list(right_aligned, row_bounds(frame, scale), scale)
                        elif phase == "right-inset":
                            right_indented = check_right_insets(right_aligned, row_bounds(frame, scale), scale)
                        elif phase.startswith("right-inset-terminal"):
                            check_right_inset_terminal(right_indented, row_bounds(frame, scale), scale)
                        elif phase.startswith("right-inset"):
                            check_right_list(right_indented, row_bounds(frame, scale), scale)
                        elif phase == "centered-text":
                            centered = row_bounds(frame, scale)
                        elif phase.startswith("centered-terminal"):
                            width = check_centered_terminal(centered, row_bounds(frame, scale), scale)
                            if phase == "centered-terminal-reopened":
                                reopened_marker_width = width
                            elif phase == "centered-terminal-bullet" and width >= reopened_marker_width:
                                raise ValueError("the bullet marker should be narrower than the decimal marker")
                        elif phase.startswith("right-terminal"):
                            check_right_terminal(centered, row_bounds(frame, scale), scale)
                        elif phase.startswith("centered-"):
                            check_centered(centered, row_bounds(frame, scale), scale)
                        else:
                            marker_sets[phase] = marker_shapes(frame, action, scale)
                    except ValueError as error:
                        output = executable.with_name(f"rich-lists-{phase}.png")
                        frame.save(output)
                        raise RuntimeError(f"{phase}: {error}. Capture: {output}") from error
                    (Path(directory) / phase).touch()

                if len(set(marker_sets["bullets"])) != 1:
                    raise RuntimeError("The four bullet markers are not identical")
                if len(set(marker_sets["decimals"])) != 4:
                    raise RuntimeError("The four decimal markers do not differ")
                if marker_sets["undone"] != marker_sets["bullets"]:
                    raise RuntimeError("Undo did not restore the bullet markers")
                first, second = marker_sets["decimals"][:2]
                if marker_sets["reset"] != [first, None, first, second]:
                    raise RuntimeError("The plain paragraph did not restart decimal numbering")
                if marker_sets["terminal-undo"] != marker_sets["terminal-next"]:
                    raise RuntimeError("Undo did not restore the terminal marker")
                if marker_sets["terminal-redo"] != marker_sets["terminal-exited"]:
                    raise RuntimeError("Redo did not clear the terminal marker")
                if marker_sets["terminal-reopened"] != marker_sets["terminal-formatted"]:
                    raise RuntimeError("RTF reopened with a different terminal marker")
                return app.wait(timeout=10)
            finally:
                if app.poll() is None:
                    app.kill()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
