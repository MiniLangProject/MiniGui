# SPDX-License-Identifier: Apache-2.0
"""Verify floating dock transitions using Openbox's real system title bars."""

import os
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path


FLOATING = "MiniGui X11 floating pane"


def command(*args, check=True):
    return subprocess.run(args, text=True, capture_output=True, check=check, timeout=5).stdout


def wait_for(process, description, predicate):
    deadline = time.monotonic() + 10
    while time.monotonic() < deadline:
        if process.poll() is not None:
            raise RuntimeError(f"Process exited with {process.returncode} before {description}")
        result = predicate()
        if result:
            return result
        time.sleep(0.03)
    raise RuntimeError(f"Timed out waiting for {description}")


def find_window(process, title):
    matches = command("xdotool", "search", "--all", "--onlyvisible", "--pid", str(process.pid),
                      "--name", f"^{re.escape(title)}$", check=False).splitlines()
    return matches[0] if matches else None


def wait_for_window(process, title):
    return wait_for(process, title, lambda: find_window(process, title))


def geometry(window):
    details = command("xwininfo", "-id", window)
    return tuple(int(re.search(rf"{key}:\s*(-?\d+)", details)[1])
                 for key in ("Absolute upper-left X", "Absolute upper-left Y", "Width", "Height"))


def move_pointer(x, y):
    command("xdotool", "mousemove", str(x), str(y))


def drag_titlebar(window, x, y):
    client_x, client_y, width, _ = geometry(window)
    frame = command("xprop", "-id", window, "_NET_FRAME_EXTENTS")
    _, _, top, _ = map(int, frame.partition("=")[2].split(","))
    if top < 8:
        raise RuntimeError("The floating window has no native Openbox title bar")
    start_x, start_y = client_x + width // 2, client_y - top // 2
    move_pointer(start_x, start_y)
    time.sleep(0.06)
    command("xdotool", "mousedown", "1")
    try:
        time.sleep(0.09)
        for numerator, denominator in ((1, 20), (1, 3), (2, 3), (1, 1)):
            move_pointer(start_x + (x - start_x) * numerator // denominator,
                         start_y + (y - start_y) * numerator // denominator)
            time.sleep(0.09)
        if geometry(window)[:2] == (client_x, client_y):
            raise RuntimeError("The Openbox window did not move during its system title-bar drag")
    finally:
        command("xdotool", "mouseup", "1")


def exercise(app, signals):
    parent = wait_for_window(app, "MiniGui X11 dock observing")
    floating = wait_for_window(app, FLOATING)
    parent_x, parent_y, _, _ = geometry(parent)
    original_x, original_y, _, _ = geometry(floating)

    (signals / "move").touch()
    wait_for_window(app, "MiniGui X11 dock programmatic move")

    def overlaps_target():
        x, y, _, _ = geometry(floating)
        return parent_x + 105 <= x < parent_x + 305 and parent_y + 100 <= y < parent_y + 240

    wait_for(app, "native programmatic reposition into the target", overlaps_target)
    time.sleep(0.3)
    (signals / "restore").touch()
    wait_for_window(app, "MiniGui X11 dock drag ready")
    wait_for(app, "native position restored", lambda: geometry(floating)[:2] == (original_x, original_y))

    drag_titlebar(floating, original_x + 180, original_y + 230)
    wait_for_window(app, "MiniGui X11 dock outside drop")
    # Allow Openbox's title-bar double-click interval to pass.
    time.sleep(0.55)
    drag_titlebar(floating, parent_x + 190, parent_y + 168)
    wait_for_window(app, "MiniGui X11 dock redocked")
    wait_for(app, "floating window becomes hidden", lambda: not find_window(app, FLOATING))
    move_pointer(parent_x + 190, parent_y + 168)
    command("xdotool", "click", "1")


def main(executable):
    os.environ["LC_ALL"] = "C"
    wm_path = os.environ.get("OPENBOX", "openbox")
    with subprocess.Popen([wm_path, "--sm-disable"], stdout=subprocess.DEVNULL) as wm:
        try:
            wait_for(wm, "Openbox setup", lambda: "window id #" in
                     command("xprop", "-root", "_NET_SUPPORTING_WM_CHECK"))
            with tempfile.TemporaryDirectory(prefix="minigui-dock-") as directory:
                with subprocess.Popen([str(Path(executable).resolve()), directory]) as app:
                    try:
                        exercise(app, Path(directory))
                        return app.wait(timeout=10)
                    finally:
                        if app.poll() is None:
                            app.kill()
        finally:
            if wm.poll() is None:
                wm.terminate()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
