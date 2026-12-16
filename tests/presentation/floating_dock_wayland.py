# SPDX-License-Identifier: Apache-2.0
"""Drive the real GTK drag grip through Weston's X11 backend."""

import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time

from PIL import Image, ImageChops, ImageGrab


WORKSPACE = (0x26, 0xAB, 0x87)
GRIP = (0xD8, 0x41, 0x67)


def color_region(screen, color):
    diff = ImageChops.difference(screen, Image.new("RGB", screen.size, color))
    red, green, blue = diff.split()
    return ImageChops.lighter(ImageChops.lighter(red, green), blue).point([255] + [0] * 255).getbbox()


def wait_for(process, description, predicate):
    deadline = time.monotonic() + 8
    while time.monotonic() < deadline:
        if process.poll() is not None:
            raise RuntimeError(f"Exited with {process.returncode} before {description}")
        result = predicate()
        if result is not None:
            return result
        time.sleep(0.03)
    raise RuntimeError(f"Timed out while waiting for {description}")


def capture():
    return ImageGrab.grab(xdisplay=os.environ["DISPLAY"]).convert("RGB")


def find_clients():
    screen = capture()
    workspace = color_region(screen, WORKSPACE)
    grip = color_region(screen, GRIP)
    return (screen, workspace, grip) if workspace and grip else None


def drag(start, end):
    def input_action(*command):
        subprocess.run(["xdotool", *map(str, command)], check=True)

    input_action("mousemove", *start)
    input_action("mousedown", 1)
    try:
        for step in range(1, 7):
            time.sleep(0.06)
            input_action("mousemove", *(a + (b - a) * step // 6 for a, b in zip(start, end)))
        time.sleep(0.15)
    finally:
        input_action("mouseup", 1)


def verify_drop(application):
    screen, workspace, grip_bounds = wait_for(application, "the native dock grip and workspace", find_clients)
    grip = (grip_bounds[0] + grip_bounds[2]) // 2, (grip_bounds[1] + grip_bounds[3]) // 2
    outside = (8, 8)
    if screen.getpixel(outside) in (WORKSPACE, GRIP):
        raise RuntimeError("The Weston desktop corner is covered by a test window")
    drag(grip, outside)
    time.sleep(0.20)
    screen, workspace, grip_bounds = wait_for(application, "the pane after a canceled drop", find_clients)
    grip = (grip_bounds[0] + grip_bounds[2]) // 2, (grip_bounds[1] + grip_bounds[3]) // 2
    left, top, right, bottom = workspace
    destination = next(((x, y) for y in range(top + 20, bottom - 20, 24)
                        for x in range(left + 20, right - 20, 24)
                        if screen.getpixel((x, y)) == WORKSPACE), None)
    if destination is None:
        raise RuntimeError("The floating pane obscures every dock target")
    drag(grip, destination)
    if application.wait(timeout=10) != 0:
        raise RuntimeError(f"Wayland docking failed with status {application.returncode}")


def main(executable):
    weston = os.environ.get("WESTON") or shutil.which("weston")
    if not weston:
        raise RuntimeError("Set WESTON or install the Weston compositor")
    with tempfile.TemporaryDirectory(prefix="minigui-wayland-") as directory:
        config = Path(directory) / "config"
        (config / "gtk-3.0").mkdir(parents=True)
        (config / "gtk-3.0" / "gtk.css").write_text(
            "button#minigui-dock-grip { background: #d84167; border-color: #d84167; }\n",
            encoding="utf-8")
        environment = dict(os.environ, XDG_RUNTIME_DIR=directory, WAYLAND_DISPLAY="minigui-test",
                           XDG_CONFIG_HOME=str(config), GDK_BACKEND="wayland", GDK_SCALE="1")
        log_path = Path(directory) / "weston.log"
        with subprocess.Popen([weston, "--backend=x11-backend.so", "--socket=minigui-test",
                               "--width=1080", "--height=760", "--renderer=pixman",
                               "--no-config", f"--log={log_path}"], env=environment) as compositor:
            try:
                wait_for(compositor, "the Wayland socket",
                         lambda: True if (Path(directory) / "minigui-test").exists() else None)
                with subprocess.Popen([str(Path(executable).resolve())], env=environment) as application:
                    try:
                        verify_drop(application)
                    finally:
                        if application.poll() is None:
                            application.kill()
            except BaseException:
                if log_path.is_file():
                    print(log_path.read_text(), file=sys.stderr)
                raise
            finally:
                if compositor.poll() is None:
                    compositor.terminate()


if __name__ == "__main__":
    main(sys.argv[1])
