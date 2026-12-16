# SPDX-License-Identifier: Apache-2.0
"""Drive the hosted-control smoke executable using native client-area input."""

import os
import subprocess
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "minigui"))

from gui_parity import WindowsClient, X11Client, wait_for


def main(executable):
    windows = sys.platform == "win32"
    client = WindowsClient() if windows else X11Client()
    scale = int(os.environ.get("GDK_SCALE", "1"))
    with subprocess.Popen([str(Path(executable).resolve())]) as app:
        try:
            def window(title):
                return wait_for(app, title, lambda: client.find(app.pid, title))

            ready = window("MiniGui host ready")
            if not windows:
                classic = window("MiniGui classic before disposal")
                client.click(classic, 35 * scale, 25 * scale)
            client.click(ready, 20, 20)
            client.click(ready, 148, 72)

            moved = window("MiniGui host moved")
            client.click(moved, 148, 72)
            client.click(moved, 304, 136)
            client.click(window("MiniGui host hidden"), 304, 136)
            client.click(window("MiniGui host shown"), 304, 136)

            if not windows:
                survivor = window("MiniGui classic survives surface close")
                client.click(survivor, 35 * scale, 25 * scale)
            client.click(window("MiniGui host reopened"), 148, 72)
            return app.wait(timeout=10)
        finally:
            if app.poll() is None:
                app.kill()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
