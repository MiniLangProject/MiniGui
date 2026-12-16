# SPDX-License-Identifier: Apache-2.0
"""Test action bars and LinkLabel with native mouse input on Win32 and X11."""

import os
import subprocess
import sys
import time
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "minigui"))

from gui_parity import WindowsClient, X11Client, wait_for


def main(executable):
    windows = sys.platform == "win32"
    client = WindowsClient() if windows else X11Client()
    scale = 1 if windows else int(os.environ.get("GDK_SCALE", "1"))
    gestures = (
        ("menu-file", 24, 19),
        ("menu-edit", 56, 19),
        ("toolbar-new", 25, 64),
        ("toolbar-open", 70, 64),
        ("toolbar-background", 200, 64),
        ("toolbar-update", 30, 64),
        ("toolbar-cleared", 30, 64),
        ("toolbar-again", 30, 64),
        ("toolbar-disabled", 30, 64),
        ("toolbar-caption", 30, 64),
        ("toolbar-restored", 30, 64),
        ("link-label", 38, 112),
    )
    with subprocess.Popen([str(Path(executable).resolve())]) as app:
        try:
            for phase, x, y in gestures:
                title = "MiniGui action bar " + phase
                window = wait_for(app, title, lambda: client.find(app.pid, title))
                if phase == "menu-file":
                    time.sleep(0.15)
                client.click(window, x * scale, y * scale)
            if app.wait(timeout=8):
                raise RuntimeError("Action bar callback assertions failed")
        finally:
            if app.poll() is None:
                app.terminate()


if __name__ == "__main__":
    main(sys.argv[1])
