# SPDX-License-Identifier: Apache-2.0
"""Verify representative Python, C and C++ syntax colors in native editors."""

import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "minigui"))

from gui_parity import WindowsClient, X11Client, wait_for


PALETTE = {
    "comment": (0, 0, 255),
    "constant": (255, 0, 255),
    "escape": (106, 90, 205),
    "identifier": (0, 138, 140),
    "keyword": (165, 42, 42),
    "type": (46, 139, 87),
    "directive": (160, 32, 240),
}

CASES = {
    "python": (
        ({"comment"}, set()),
        ({"directive"}, set()),
        ({"keyword", "identifier"}, set()),
        ({"identifier", "constant"}, set()),
        ({"constant"}, {"comment"}),
        ({"constant"}, set()),
        ({"constant"}, set()),
    ),
    "c": (
        ({"directive", "constant"}, set()),
        ({"comment"}, set()),
        ({"comment"}, set()),
        ({"type", "constant"}, set()),
        ({"type", "escape"}, set()),
        (set(), {"keyword"}),
    ),
    "cpp": (
        ({"keyword"}, set()),
        ({"keyword"}, set()),
        ({"constant"}, {"comment"}),
        ({"type", "constant"}, set()),
        ({"comment"}, set()),
    ),
    "plain": ((set(), set(PALETTE)),) * 5,
}


def colors_by_row(frame, scale):
    crop = frame.crop(tuple(pixel * scale for pixel in (37, 10, 465, 250))).convert("RGB")
    pixels = crop.load()
    rows = []
    counts = None
    last = -10 * scale
    for y in range(crop.height):
        nonwhite = [pixels[x, y] for x in range(crop.width) if min(pixels[x, y]) < 135]
        if not nonwhite:
            continue
        if y - last > 3 * scale:
            counts = {name: 0 for name in PALETTE}
            rows.append(counts)
        last = y
        for color in nonwhite:
            for name, reference in PALETTE.items():
                if sum((value - target) ** 2 for value, target in zip(color, reference)) <= 25 ** 2:
                    counts[name] += 1
    return [{name for name, count in row.items() if count >= 4 * scale} for row in rows]


def main(executable):
    windows = sys.platform == "win32"
    client = WindowsClient() if windows else X11Client()
    scale = 1 if windows else int(os.environ.get("GDK_SCALE", "1"))
    executable = Path(executable).resolve()
    with tempfile.TemporaryDirectory(prefix="minigui-source-languages-") as directory:
        with subprocess.Popen([str(executable), directory]) as app:
            try:
                for stage, expected in CASES.items():
                    title = "MiniGui CodeEditor languages " + stage
                    window = wait_for(app, title, lambda: client.find(app.pid, title))
                    time.sleep(0.20)
                    frame = client.capture(window)
                    actual = colors_by_row(frame, scale)
                    if len(actual) != len(expected) or any(
                        not required <= row or forbidden & row
                        for row, (required, forbidden) in zip(actual, expected)
                    ):
                        output = executable.with_name(f"code-editor-languages-{stage}.png")
                        frame.save(output)
                        raise RuntimeError(f"{stage} colors were {actual}. Capture: {output}")
                    (Path(directory) / stage).touch()
                if app.wait(timeout=8):
                    raise RuntimeError(f"Native source languages failed with status {app.returncode}")
            finally:
                if app.poll() is None:
                    app.terminate()


if __name__ == "__main__":
    main(sys.argv[1])
