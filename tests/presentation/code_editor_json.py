# SPDX-License-Identifier: Apache-2.0
"""Verify JSON token colors, language switches and live edits on native clients."""

import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "minigui"))

from gui_parity import WindowsClient, X11Client, wait_for


def colors(frame, scale):
    area = frame.crop(tuple(pixel * scale for pixel in (37, 10, 410, 195))).convert("RGB")
    rows = []
    current = None
    pixels = area.load()
    for y in range(area.height):
        hits = [0, 0, 0, 0]
        for x in range(area.width):
            red, green, blue = pixels[x, y]
            if min(red, green, blue) >= 135:
                continue
            hits[0] += 1
            if red >= 190 and blue >= 190 and abs(red - blue) <= 25 and red - green > 70:
                hits[1] += 1
            elif 75 <= red <= 175 and green <= red + 15 and blue - red > 45 and blue - green > 55:
                hits[2] += 1
            elif red >= 235 and green <= 45 and blue <= 45:
                hits[3] += 1
        if hits[0]:
            if current is None:
                current = hits
            else:
                current = [a + b for a, b in zip(current, hits)]
        elif current is not None:
            rows.append(current)
            current = None
    return rows


def main(executable):
    windows = sys.platform == "win32"
    client = WindowsClient() if windows else X11Client()
    scale = 1 if windows else int(os.environ.get("GDK_SCALE", "1"))
    executable = Path(executable).resolve()
    with tempfile.TemporaryDirectory(prefix="minigui-json-") as stages:
        with subprocess.Popen([str(executable), stages]) as app:
            try:
                def find(phase):
                    title = "MiniGui CodeEditor JSON " + phase
                    return wait_for(app, title, lambda: client.find(app.pid, title))

                def position(phase, keys):
                    window = find(phase)
                    subprocess.run(["xdotool", "windowfocus", "--sync", str(window), "key",
                                    "ctrl+Home", "Down", *keys], check=True, timeout=5)
                    (Path(stages) / phase).touch()

                def edit(phase, message, key, flags, linux_keys):
                    window = find(phase)
                    if windows:
                        editor = client.user32.ChildWindowFromPointEx(window, client.types.POINT(16, 16), 0x7)
                        if not editor or editor == window or not client.user32.PostMessageW(editor, message, key, flags):
                            raise RuntimeError(f"Could not send input during {phase}")
                    else:
                        subprocess.run(["xdotool", *linux_keys], check=True, timeout=5)

                if not windows:
                    position("position", ["End", "Left"])
                number_ink = 0
                for phase in ("colored", "updated", "plain", "errors", "repaired", "error-plain"):
                    if phase == "updated":
                        edit("edit", 0x0102, ord("9"), 1, ["type", "9"])
                    if phase == "errors" and not windows:
                        position("position-error", ["Home", "Right", "Right", "Right", "Right"])
                    if phase == "repaired":
                        edit("repair", 0x0100, 0x2E, 0x01530001, ["key", "Delete"])
                    window = find(phase)
                    time.sleep(0.25)
                    frame = client.capture(window)
                    rows = colors(frame, scale)
                    error_fixture = phase in ("errors", "repaired", "error-plain")
                    valid = len(rows) == (6 if error_fixture else 8)
                    if phase in ("plain", "error-plain"):
                        valid = valid and all(not any(row[1:]) for row in rows)
                    elif error_fixture:
                        valid = (valid and rows[1][1] and bool(rows[1][3]) == (phase == "errors")
                                 and rows[2][1] and rows[2][3] and rows[3][1] and rows[3][3]
                                 and rows[4][1] and not rows[4][3])
                    else:
                        valid = valid and all(row[1] and not row[3] for row in rows[1:7]) and rows[5][2]
                    if valid and phase == "colored":
                        number_ink = rows[1][1]
                    if valid and phase == "updated":
                        valid = rows[1][1] > number_ink + 4 * scale * scale
                    if not valid:
                        output = executable.with_name(f"code-json-{phase}.png")
                        frame.save(output)
                        raise RuntimeError(f"Incorrect JSON colors during {phase}: {rows}. Capture: {output}")
                    (Path(stages) / phase).touch()
                return app.wait(timeout=10)
            finally:
                if app.poll() is None:
                    app.kill()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
