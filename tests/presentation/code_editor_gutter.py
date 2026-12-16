# SPDX-License-Identifier: Apache-2.0
"""Verify CodeEditor line numbers and gutter input on native clients."""

import ctypes
import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "minigui"))

from gui_parity import WindowsClient, X11Client, wait_for


def line_rows(frame, scale):
    left, top, right, bottom = (pixel * scale for pixel in (12, 11, 58, 178))
    ink = frame.crop((left, top, right, bottom)).convert("L").point(lambda pixel: 255 if pixel < 100 else 0)
    rows = []
    start = None
    for y in range(ink.height + 1):
        painted = y < ink.height and ink.crop((0, y, ink.width, y + 1)).getbbox() is not None
        if painted and start is None:
            start = y
        if not painted and start is not None:
            glyph = ink.crop((0, start, ink.width, y))
            glyph = glyph.crop(glyph.getbbox())
            rows.append((top + start, top + y, glyph))
            start = None
    return rows


def keyboard(client, window, key):
    subprocess.run(["xdotool", "windowfocus", "--sync", str(window)], check=True, timeout=5)
    subprocess.run(["xdotool", "key", key], check=True, timeout=5)


def click_number(client, window, x, y, modifier=None):
    if isinstance(client, WindowsClient):
        point = client.types.POINT(x, y)
        editor = client.user32.ChildWindowFromPointEx(window, point, 0x7)
        if not editor or editor == window:
            raise RuntimeError("The native CodeEditor control is unavailable")
        client.user32.ClientToScreen(window, ctypes.byref(point))
        client.user32.ScreenToClient(editor, ctypes.byref(point))
        packed = (point.y << 16) | (point.x & 0xFFFF)
        flags = {"ctrl": 0x0008, "shift": 0x0004}.get(modifier, 0)
        messages = [(0x0201, flags | 1), (0x0202, flags)]
        if modifier == "double":
            messages += [(0x0203, 1), (0x0202, 0)]
        for message, buttons in messages:
            if not client.user32.PostMessageW(editor, message, buttons, packed):
                raise RuntimeError("Could not post a gutter click")
        return editor

    commands = ["xdotool", "mousemove", "--window", str(window), str(x), str(y)]
    if modifier == "double":
        commands += ["click", "--repeat", "2", "--delay", "60", "1"]
    elif modifier:
        commands += ["keydown", modifier, "click", "1", "keyup", modifier]
    else:
        commands += ["click", "1"]
    subprocess.run(commands, check=True, timeout=5)
    return None


def main(executable):
    windows = sys.platform == "win32"
    client = WindowsClient() if windows else X11Client()
    scale = 1 if windows else int(os.environ.get("GDK_SCALE", "1"))
    executable = Path(executable).resolve()
    with tempfile.TemporaryDirectory(prefix="minigui-gutter-") as stages:
        with subprocess.Popen([str(executable), stages]) as app:
            try:
                def find(phase):
                    title = "MiniGui CodeEditor gutter " + phase
                    return wait_for(app, title, lambda: client.find(app.pid, title))

                frames = {}
                for phase in ("empty", "top", "bottom", "returned"):
                    if not windows and phase != "empty":
                        window = find("scroll-" + phase)
                        keyboard(client, window, "ctrl+End" if phase == "bottom" else "ctrl+Home")
                        (Path(stages) / ("scroll-" + phase)).touch()
                    window = find(phase)
                    time.sleep(0.18)
                    frame = client.capture(window)
                    frames[phase] = line_rows(frame, scale)
                    (Path(stages) / phase).touch()
                    if len(frames[phase]) < (1 if phase == "empty" else 4):
                        output = executable.with_name(f"code-gutter-{phase}.png")
                        frame.save(output)
                        raise RuntimeError(f"No visible line-number gutter during {phase}. Capture: {output}")

                def shapes(phase):
                    return [(glyph.size, glyph.tobytes()) for _, _, glyph in frames[phase]]

                if len(frames["empty"]) != 1 or shapes("empty")[0] != shapes("top")[0]:
                    raise RuntimeError("The empty CodeEditor did not show the first line number")
                if max(glyph.width for _, _, glyph in frames["bottom"]) <= max(
                    glyph.width for _, _, glyph in frames["top"]
                ):
                    raise RuntimeError("The gutter did not display wider three-digit numbers after scrolling")
                if shapes("top") != shapes("returned"):
                    raise RuntimeError("The original line numbers did not reappear after scrolling back")

                first, second = [(a + b) // 2 for a, b, _ in frames["top"][:2]]
                for phase, modifier in (("click", None), ("ctrl-click", "ctrl"),
                                        ("shift-click", "shift"), ("double-click", "double")):
                    window = find(phase)
                    # Keep independent clicks outside GTK's multi-click distance.
                    x = (14 if phase in ("click", "shift-click") else 22) * scale
                    if modifier == "shift":
                        click_number(client, window, x, first)
                    editor = click_number(client, window, x, second, modifier)
                    if windows and not client.user32.PostMessageW(editor, 0x0102, ord("X"), 1):
                        raise RuntimeError("Could not type into the CodeEditor after clicking the gutter")
                    if not windows:
                        subprocess.run(["xdotool", "type", "X"], check=True, timeout=5)
                return app.wait(timeout=10)
            finally:
                if app.poll() is None:
                    app.kill()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
