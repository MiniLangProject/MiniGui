# SPDX-License-Identifier: Apache-2.0
"""Verify CodeEditor indentation using native keyboard events."""

import subprocess
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "minigui"))

from gui_parity import WindowsClient, X11Client, wait_for


def main(executable):
    windows = sys.platform == "win32"
    client = WindowsClient() if windows else X11Client()
    with subprocess.Popen([str(Path(executable).resolve())]) as app:
        try:
            enter_cases = {
                "mixed": ["End"], "split": ["Home", "Right", "Right"],
                "column-zero": ["Home"], "blank": ["End"], "plain": ["End"], "bounded": ["End"],
            }
            cases = {phase: keys + ["Return"] for phase, keys in enter_cases.items()}
            if not windows:
                # The Windows fixture drives Tab from its window thread to set local modifier state.
                cases.update({
                    "tab-empty": ["Tab"],
                    "tab-partial": ["Home", "Right", "Right", "shift+Right", "shift+Right", "Tab"],
                    "tab-boundary": ["ctrl+Home", "shift+Down", "Tab"],
                    "tab-block": ["ctrl+a", "Tab"],
                    "tab-undo": ["ctrl+z"],
                    "tab-redo": ["ctrl+shift+z"],
                    "tab-outdent": ["ctrl+End", "ctrl+shift+Home", "shift+Tab"],
                    "tab-limited": ["ctrl+a", "Tab"],
                })
            for phase, keys in cases.items():
                title = "MiniGui CodeEditor " + phase
                window = wait_for(app, title, lambda: client.find(app.pid, title))
                if windows:
                    editor = client.user32.ChildWindowFromPointEx(window, client.types.POINT(16, 16), 0x7)
                    if not editor or editor == window:
                        raise RuntimeError("The native CodeEditor control is unavailable")
                    for key in keys:
                        code, pressed = {
                            "End": (35, 0x014F0001),
                            "Home": (36, 0x01470001),
                            "Right": (39, 0x014D0001),
                            "Return": (13, 0x001C0001),
                        }[key]
                        for message, flags in ((0x0100, pressed), (0x0101, pressed | 0xC0000000)):
                            if not client.user32.PostMessageW(editor, message, code, flags):
                                raise RuntimeError(f"Could not post {key} to CodeEditor")
                else:
                    subprocess.run(["xdotool", "windowfocus", "--sync", str(window)], check=True, timeout=5)
                    subprocess.run(["xdotool", "key", *keys], check=True, timeout=5)
            return app.wait(timeout=10)
        finally:
            if app.poll() is None:
                app.kill()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
