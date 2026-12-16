# SPDX-License-Identifier: Apache-2.0
"""Verify MiniGui's owner-drawn accessibility from another process."""
import os
from pathlib import Path
import subprocess
import sys
import time

import gi

gi.require_version("Atspi", "2.0")
from gi.repository import Atspi


def elements(node):
    yield node
    for index in range(node.get_child_count()):
        child = node.get_child_at_index(index)
        if child is not None:
            yield from elements(child)


def wait_for(process, description, ready):
    deadline = time.monotonic() + 8
    while time.monotonic() < deadline:
        if process.poll() is not None:
            raise RuntimeError(f"Probe exited with status {process.returncode} while waiting for {description}")
        result = ready()
        if result:
            return result
        time.sleep(0.03)
    raise RuntimeError(f"Could not observe {description}")


def find_root():
    desktop = Atspi.get_desktop(0)
    for node in elements(desktop):
        if node.get_name() == "MiniGui Accessible Workspace":
            return node
    return None


def window_containing(node):
    while node and node.get_role() != Atspi.Role.FRAME:
        node = node.get_parent()
    return node


def main(executable):
    Atspi.init()
    with subprocess.Popen([str(Path(executable).resolve()), "--atspi"]) as app:
        try:
            root = wait_for(app, "the published tree after rejecting an invalid replacement", find_root)
            assert root.get_accessible_id() == "root"
            items = {node.get_accessible_id(): node for node in elements(root)}
            assert set(items) == {"root", "increment", "panel", "disabled", "stop"}
            frame = window_containing(root)
            assert frame is not None
            native = next(node for node in elements(frame) if node.get_name() == "MiniGui native button")
            assert native.get_role() == Atspi.Role.PUSH_BUTTON
            increment, disabled = items["increment"], items["disabled"]
            assert increment.get_role() == Atspi.Role.PUSH_BUTTON
            assert increment.get_description() == "Increase the count"
            assert increment.get_parent().get_accessible_id() == "root"
            assert disabled.get_parent().get_accessible_id() == "panel"
            assert not disabled.get_state_set().contains(Atspi.StateType.ENABLED)
            # The AT-SPI adapter may acknowledge a queued request before ATK rejects it.
            disabled.do_action(0)
            rect = increment.get_extents(Atspi.CoordType.WINDOW)
            scale = int(os.environ.get("GDK_SCALE", "1"))
            assert (rect.x, rect.y, rect.width, rect.height) == (24 // scale, 30 // scale,
                (144 + scale - 1) // scale - 24 // scale, (75 + scale - 1) // scale - 30 // scale)
            target = root.get_accessible_at_point(rect.x + 1, rect.y + 1, Atspi.CoordType.WINDOW)
            assert target.get_accessible_id() == "increment"

            title = "MiniGui accessibility smoke"
            window = subprocess.check_output(["xdotool", "search", "--all", "--onlyvisible",
                "--pid", str(app.pid), "--name", "^" + title + "$"], text=True)
            subprocess.run(["xdotool", "windowfocus", window.splitlines()[0]], check=True)
            assert native.grab_focus()
            wait_for(app, "focus on the hosted native button",
                lambda: native.get_state_set().contains(Atspi.StateType.FOCUSED))
            assert increment.grab_focus()
            wait_for(app, "the focus callback and focused AT-SPI state",
                lambda: increment.get_state_set().contains(Atspi.StateType.FOCUSED))
            assert increment.get_name() == "Increment"
            assert increment.get_n_actions() == 1
            assert increment.do_action(0)
            wait_for(app, "the invoke callback and changed name on the same accessible object",
                lambda: increment.get_name() == "Incremented 1")
            assert items["stop"].do_action(0)
            assert app.wait(timeout=8) == 0
            print("PASS: AT-SPI tree, stable IDs, states, bounds, hit testing, focus and invoke")
        finally:
            if app.poll() is None:
                app.terminate()


if __name__ == "__main__":
    main(sys.argv[1])
