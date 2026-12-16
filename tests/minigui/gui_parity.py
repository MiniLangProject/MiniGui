# SPDX-License-Identifier: Apache-2.0
"""Capture native MiniGui client areas and measure visible startup and input."""

import argparse
import ctypes as C
import json
import re
import statistics
import subprocess
import sys
import time
from pathlib import Path

from PIL import Image, ImageChops


class BitmapInfo(C.Structure):
    _fields_ = [
        ("size", C.c_uint32), ("width", C.c_int32), ("height", C.c_int32),
        ("planes", C.c_uint16), ("bits", C.c_uint16), ("compression", C.c_uint32),
        ("image_size", C.c_uint32), ("x_density", C.c_int32), ("y_density", C.c_int32),
        ("colors_used", C.c_uint32), ("colors_important", C.c_uint32),
    ]


class WindowsClient:
    def __init__(self):
        from ctypes import wintypes as W

        self.types = W
        self.user32 = C.WinDLL("user32", use_last_error=True)
        self.gdi32 = C.WinDLL("gdi32", use_last_error=True)
        self.enum_callback = C.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
        self.user32.EnumWindows.argtypes = [self.enum_callback, W.LPARAM]
        self.user32.IsWindowVisible.argtypes = [W.HWND]
        self.user32.GetWindowThreadProcessId.argtypes = [W.HWND, C.POINTER(W.DWORD)]
        self.user32.GetWindowTextW.argtypes = [W.HWND, W.LPWSTR, C.c_int]
        self.user32.GetClientRect.argtypes = [W.HWND, C.POINTER(W.RECT)]
        self.user32.ClientToScreen.argtypes = [W.HWND, C.POINTER(W.POINT)]
        self.user32.ScreenToClient.argtypes = [W.HWND, C.POINTER(W.POINT)]
        self.user32.ChildWindowFromPointEx.argtypes = [W.HWND, W.POINT, W.UINT]
        self.user32.ChildWindowFromPointEx.restype = W.HWND
        self.user32.PostMessageW.argtypes = [W.HWND, W.UINT, W.WPARAM, W.LPARAM]
        self.user32.SetProcessDpiAwarenessContext.argtypes = [C.c_void_p]
        self.user32.SetProcessDpiAwarenessContext(C.c_void_p(-4))
        self.user32.PrintWindow.argtypes = [W.HWND, W.HDC, W.UINT]
        self.gdi32.CreateCompatibleDC.argtypes = [W.HDC]
        self.gdi32.CreateCompatibleDC.restype = W.HDC
        self.gdi32.CreateDIBSection.argtypes = [
            W.HDC, C.POINTER(BitmapInfo), W.UINT, C.POINTER(C.c_void_p), W.HANDLE, W.DWORD,
        ]
        self.gdi32.CreateDIBSection.restype = W.HBITMAP
        self.gdi32.SelectObject.argtypes = [W.HDC, W.HGDIOBJ]
        self.gdi32.SelectObject.restype = W.HGDIOBJ
        self.gdi32.DeleteObject.argtypes = [W.HGDIOBJ]
        self.gdi32.DeleteDC.argtypes = [W.HDC]

    def find(self, pid, title):
        found = None

        @self.enum_callback
        def find_visible(window, _):
            nonlocal found
            owner = self.types.DWORD()
            self.user32.GetWindowThreadProcessId(window, C.byref(owner))
            if owner.value == pid and self.user32.IsWindowVisible(window):
                text = C.create_unicode_buffer(512)
                self.user32.GetWindowTextW(window, text, len(text))
                if text.value == title:
                    found = window
                    return False
            return True

        self.user32.EnumWindows(find_visible, 0)
        return found

    def capture(self, window):
        rect = self.types.RECT()
        self.user32.GetClientRect(window, C.byref(rect))
        size = rect.right, rect.bottom
        info = BitmapInfo(C.sizeof(BitmapInfo), rect.right, -rect.bottom, 1, 32)
        pixels = C.c_void_p()
        dc = self.gdi32.CreateCompatibleDC(None)
        bitmap = self.gdi32.CreateDIBSection(dc, C.byref(info), 0, C.byref(pixels), None, 0)
        if not bitmap:
            self.gdi32.DeleteDC(dc)
            raise RuntimeError("Could not allocate a bitmap for the client area.")
        old_bitmap = self.gdi32.SelectObject(dc, bitmap)
        try:
            if not self.user32.PrintWindow(window, dc, 1):  # PW_CLIENTONLY
                raise RuntimeError("PrintWindow could not read the client area.")
            data = C.string_at(pixels, rect.right * rect.bottom * 4)
            return Image.frombytes("RGB", size, data, "raw", "BGRX")
        finally:
            self.gdi32.SelectObject(dc, old_bitmap)
            self.gdi32.DeleteObject(bitmap)
            self.gdi32.DeleteDC(dc)

    def click(self, window, x, y):
        point = self.types.POINT(x, y)
        while True:
            target = self.user32.ChildWindowFromPointEx(window, point, 0x7)
            if target == window or not target:
                break
            self.user32.ClientToScreen(window, C.byref(point))
            self.user32.ScreenToClient(target, C.byref(point))
            window = target
        position = (point.y << 16) | (point.x & 0xFFFF)
        self.user32.PostMessageW(window, 0x0201, 1, position)  # WM_LBUTTONDOWN
        self.user32.PostMessageW(window, 0x0202, 0, position)  # WM_LBUTTONUP

    def reset_pointer(self):
        pass  # The Win32 probe posts input directly to the target control.


class XImage(C.Structure):
    _fields_ = [
        ("width", C.c_int),
        ("height", C.c_int),
        ("xoffset", C.c_int),
        ("format", C.c_int),
        ("data", C.c_void_p),
        ("byte_order", C.c_int),
        ("bitmap_unit", C.c_int),
        ("bitmap_bit_order", C.c_int),
        ("bitmap_pad", C.c_int),
        ("depth", C.c_int),
        ("bytes_per_line", C.c_int),
        ("bits_per_pixel", C.c_int),
        ("red_mask", C.c_ulong),
        ("green_mask", C.c_ulong),
        ("blue_mask", C.c_ulong),
    ]


class X11Client:
    def __init__(self):
        self.x11 = C.CDLL("libX11.so.6")
        self.x11.XOpenDisplay.argtypes = [C.c_char_p]
        self.x11.XOpenDisplay.restype = C.c_void_p
        self.x11.XGetImage.argtypes = [
            C.c_void_p, C.c_ulong, C.c_int, C.c_int, C.c_uint, C.c_uint, C.c_ulong, C.c_int
        ]
        self.x11.XGetImage.restype = C.POINTER(XImage)
        self.x11.XDestroyImage.argtypes = [C.POINTER(XImage)]
        self.x11.XGetGeometry.argtypes = [
            C.c_void_p, C.c_ulong, C.POINTER(C.c_ulong), C.POINTER(C.c_int), C.POINTER(C.c_int),
            C.POINTER(C.c_uint), C.POINTER(C.c_uint), C.POINTER(C.c_uint), C.POINTER(C.c_uint),
        ]
        self.x11.XDefaultRootWindow.argtypes = [C.c_void_p]
        self.x11.XDefaultRootWindow.restype = C.c_ulong
        self.x11.XDefaultScreen.argtypes = [C.c_void_p]
        self.x11.XDisplayHeight.argtypes = [C.c_void_p, C.c_int]
        self.x11.XTranslateCoordinates.argtypes = [
            C.c_void_p, C.c_ulong, C.c_ulong, C.c_int, C.c_int,
            C.POINTER(C.c_int), C.POINTER(C.c_int), C.POINTER(C.c_ulong),
        ]
        self.x11.XFlush.argtypes = [C.c_void_p]
        self.xtest = C.CDLL("libXtst.so.6")
        self.xtest.XTestFakeMotionEvent.argtypes = [C.c_void_p, C.c_int, C.c_int, C.c_int, C.c_ulong]
        self.xtest.XTestFakeButtonEvent.argtypes = [C.c_void_p, C.c_uint, C.c_int, C.c_ulong]
        self.display = self.x11.XOpenDisplay(None)
        if not self.display:
            raise RuntimeError("Open an X11 session or start the probe with xvfb-run.")

    def find(self, pid, title):
        result = subprocess.run(
            ["xdotool", "search", "--all", "--onlyvisible", "--pid", str(pid),
             "--name", "^" + re.escape(title) + "$"],
            capture_output=True, text=True, check=False,
        )
        if not result.stdout:
            return None
        return int(result.stdout.splitlines()[0])

    def capture(self, window):
        root, x, y = C.c_ulong(), C.c_int(), C.c_int()
        width, height, border, depth = C.c_uint(), C.c_uint(), C.c_uint(), C.c_uint()
        self.x11.XGetGeometry(
            self.display, window, C.byref(root), C.byref(x), C.byref(y),
            C.byref(width), C.byref(height), C.byref(border), C.byref(depth),
        )
        size = width.value, height.value
        image = self.x11.XGetImage(self.display, window, 0, 0, *size, -1, 2)
        if not image:
            raise RuntimeError("XGetImage could not read the client area.")
        try:
            frame = image.contents
            if (frame.byte_order, frame.bits_per_pixel,
                    frame.red_mask, frame.green_mask, frame.blue_mask) != (
                    0, 32, 0xFF0000, 0x00FF00, 0x0000FF):
                raise RuntimeError("Use an X11 TrueColor display or Xvfb with 24-bit depth.")
            data = C.string_at(frame.data, frame.bytes_per_line * height.value)
            return Image.frombytes("RGB", size, data, "raw", "BGRX", frame.bytes_per_line)
        finally:
            self.x11.XDestroyImage(image)

    def click(self, window, x, y):
        screen_x, screen_y, child = C.c_int(), C.c_int(), C.c_ulong()
        self.x11.XTranslateCoordinates(
            self.display, window, self.x11.XDefaultRootWindow(self.display), x, y,
            C.byref(screen_x), C.byref(screen_y), C.byref(child),
        )
        self.xtest.XTestFakeMotionEvent(self.display, -1, screen_x.value, screen_y.value, 0)
        self.xtest.XTestFakeButtonEvent(self.display, 1, True, 0)
        self.xtest.XTestFakeButtonEvent(self.display, 1, False, 0)
        self.x11.XFlush(self.display)

    def reset_pointer(self):
        screen = self.x11.XDefaultScreen(self.display)
        height = self.x11.XDisplayHeight(self.display, screen)
        self.xtest.XTestFakeMotionEvent(self.display, screen, 0, height - 1, 0)
        self.x11.XFlush(self.display)


def wait_for(process, description, predicate):
    deadline = time.perf_counter() + 10
    while time.perf_counter() < deadline:
        if process.poll() is not None:
            raise RuntimeError(f"Application exited with status {process.returncode} before {description}.")
        result = predicate()
        if result is not None:
            return result
        time.sleep(0.005)
    raise RuntimeError(f"Timed out while waiting for {description}.")


def painted_frame(client, window, box):
    image = client.capture(window)
    region = crop(image, box)
    if any(maximum - minimum >= 16 for minimum, maximum in region.getextrema()):
        return image
    return None


def crop(image, box):
    if box is None:
        return image
    left, top, right, bottom = box
    if not (0 <= left < right <= image.width and 0 <= top < bottom <= image.height):
        raise ValueError(f"Region {tuple(box)} is outside the {image.width}×{image.height} client area.")
    return image.crop(box)


def output_file(prefix, suffix):
    return prefix.with_name(prefix.name + suffix)


def probe(args):
    client = WindowsClient() if sys.platform == "win32" else X11Client()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    startup_ms = []
    interaction_ms = []
    for _ in range(args.samples):
        client.reset_pointer()
        started = time.perf_counter()
        with subprocess.Popen([str(args.app.resolve())]) as process:
            try:
                window = wait_for(process, "the visible window", lambda: client.find(process.pid, args.title))
                wait_for(process, "initial paint", lambda: painted_frame(client, window, args.ready_box))
                startup_ms.append((time.perf_counter() - started) * 1000)
                time.sleep(0.25)
                initial = client.capture(window)
                if args.click:
                    x, y = args.click
                    if not (0 <= x < initial.width and 0 <= y < initial.height):
                        raise ValueError(f"Click {tuple(args.click)} is outside the client area.")
                    baseline = crop(initial, args.response_box)

                    def response():
                        frame = client.capture(window)
                        if ImageChops.difference(baseline, crop(frame, args.response_box)).getbbox():
                            return frame
                        return None

                    started = time.perf_counter()
                    client.click(window, *args.click)
                    wait_for(process, "a change in the response area", response)
                    interaction_ms.append((time.perf_counter() - started) * 1000)
                    client.reset_pointer()
                    time.sleep(0.25)
                    after = client.capture(window)
            finally:
                if process.poll() is None:
                    process.terminate()
    initial.save(output_file(args.output, "-initial.png"))
    if args.click:
        after.save(output_file(args.output, "-after.png"))
    report = {
        "platform": sys.platform,
        "app": args.app.name,
        "size": list(initial.size),
        "startup_ms": startup_ms,
        "startup_median_ms": statistics.median(startup_ms),
    }
    if interaction_ms:
        report["interaction_ms"] = interaction_ms
        report["interaction_median_ms"] = statistics.median(interaction_ms)
    report_text = json.dumps(report, indent=2)
    output_file(args.output, "-timings.json").write_text(report_text + "\n", encoding="utf-8")
    print(report_text)
    return 0


def compare(args):
    with Image.open(args.first) as first_file, Image.open(args.second) as second_file:
        first, second = first_file.convert("RGB"), second_file.convert("RGB")
    different_size = first.size != second.size
    if different_size:
        print(f"Client dimensions differ: {first.size} versus {second.size}.")
    if args.box:
        first, second = crop(first, args.box), crop(second, args.box)
    elif different_size:
        width, height = min(first.width, second.width), min(first.height, second.height)
        first, second = first.crop((0, 0, width, height)), second.crop((0, 0, width, height))
        print(f"Comparing the shared {width}×{height} region.")
    difference = ImageChops.difference(first, second)
    red, green, blue = difference.split()
    histogram = ImageChops.lighter(ImageChops.lighter(red, green), blue).histogram()
    changed = sum(histogram[1:])
    total = first.width * first.height
    print(f"{changed:,} of {total:,} pixels differ ({100 * changed / total:.2f}%).")
    if args.diff:
        difference.save(args.diff)
    match_percent = 100 * (total - changed) / total
    return int(match_percent < args.min_match or (different_size and not args.box))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    capture = commands.add_parser("capture")
    capture.add_argument("app", type=Path)
    capture.add_argument("title")
    capture.add_argument("output", type=Path, help="output filename prefix")
    capture.add_argument("--samples", type=int, default=5)
    capture.add_argument("--ready-box", type=int, nargs=4, metavar=("LEFT", "TOP", "RIGHT", "BOTTOM"))
    capture.add_argument("--click", type=int, nargs=2, metavar=("X", "Y"))
    capture.add_argument("--response-box", type=int, nargs=4, metavar=("LEFT", "TOP", "RIGHT", "BOTTOM"))
    diff = commands.add_parser("compare")
    diff.add_argument("first", type=Path)
    diff.add_argument("second", type=Path)
    diff.add_argument("--diff", type=Path)
    diff.add_argument("--box", type=int, nargs=4, metavar=("LEFT", "TOP", "RIGHT", "BOTTOM"))
    diff.add_argument("--min-match", type=float, default=100.0, help="required percentage of identical pixels")
    args = parser.parse_args()
    if args.command == "compare":
        if not 0 <= args.min_match <= 100:
            parser.error("--min-match must be between 0 and 100")
        return compare(args)
    if args.samples < 1:
        parser.error("--samples must be positive")
    if bool(args.click) != bool(args.response_box):
        parser.error("--click and --response-box must be specified together")
    return probe(args)


if __name__ == "__main__":
    sys.exit(main())
