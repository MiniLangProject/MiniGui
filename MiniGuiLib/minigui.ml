// SPDX-License-Identifier: Apache-2.0

//! Native controls, windows, event routing and shared dialogs for MSON applications.

/*
Copyright 2026 Nils Kopal

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

package MiniGuiLib.minigui
import std.string_builder as sb
import std.string as str
import std.array as arrays
import std.time as time
import std.ds.list as list
#if TARGET_OS == "windows"
import std.sort as sorting
#endif
#if TARGET_OS != "windows"
import std.math as math
#endif

#if TARGET_OS != "windows"
import std.ds.hashmap as hashmap
#endif

/// Tests the logical parent chain, including tab pages backed by sibling HWNDs.
/// @internal
function _insideControlTree(control, root)
  while control is void == false
    if control == root then return true end if
    control = control.parent
  end while
  return false
end function

/// Retains subscriptions outside a removed control tree.
/// @internal
function _withoutControlBindings(bindings, root)
  kept = []
  for each binding in bindings
    if _insideControlTree(binding.control, root) == false then kept = kept + [binding] end if
  end for
  return kept
end function

/// Checks that a control belongs to this application before modifying it.
/// @internal
function _ownsControl(app, control)
  for each item in app.controls
    if item == control then return true end if
  end for
  return false
end function

/// @internal
function _inputNumber(text)
  // An empty or invalid integer field has value zero on either backend.
  position = str.indexOf(text, ".", 0)
  if position >= 0 then text = str.substr(text, 0, position) end if
  if text == "" or text == "-" then return 0 end if
  value = toNumber(text)
  if typeof(value) == "int" then return value end if
  return 0
end function

/// Encodes a font's pixel size and numeric weight for the native backends.
/// @internal
function _portableFontSpec(size, weight)
  if typeof(size) != "int" or size < 1 then size = 12 end if
  if size > 32767 then size = 32767 end if
  if typeof(weight) == "string" then
    weight = str.toLowerAscii(str.trim(weight))
    if weight == "bold" or weight == "bolder" then weight = 700
    else if weight == "semibold" then weight = 600
    else if weight == "medium" then weight = 500
    else if weight == "light" or weight == "lighter" then weight = 300
    else weight = toNumber(weight)
    end if
  end if
  if typeof(weight) != "int" then weight = 400 end if
  if weight < 100 or weight > 900 or weight % 100 != 0 then weight = 400 end if
  return size * 1000 + weight
end function

/// Resolves an opaque application border color.
/// @internal
function _portableBorderColor(color)
  if typeof(color) != "string" then return void end if
  color = str.trim(color)
  if color == "" then return "#000000" end if
  if len(color) != 4 and len(color) != 7 then return void end if
  if color[0] != "#" then return void end if
  for i = 1 to len(color) - 1
    if str.contains("0123456789abcdefABCDEF", color[i]) == false then return void end if
  end for
  if len(color) == 4 then return "#" + color[1] + color[1] + color[2] + color[2] + color[3] + color[3] end if
  return color
end function

#if TARGET_OS == "windows"

/// Invokes the native CreateWindowExW entry point used by the minigui module.
/// @param exStyle exStyle value consumed by this operation.
/// @param className className value consumed by this operation.
/// @param windowName windowName value consumed by this operation.
/// @param style style value consumed by this operation.
/// @param x Horizontal coordinate used by the operation.
/// @param y Vertical coordinate used by the operation.
/// @param width Width in the coordinate or storage units used by the caller.
/// @param height Height in the coordinate or storage units used by the caller.
/// @param parent parent value consumed by this operation.
/// @param menu menu value consumed by this operation.
/// @param instance instance value consumed by this operation.
/// @param param param value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function CreateWindowExW(
exStyle as int,
className as wstr,
windowName as wstr,
style as int,
x as int,
y as int,
width as int,
height as int,
parent as ptr,
menu as ptr,
instance as ptr,
param as ptr
) from "user32.dll" symbol "CreateWindowExW" returns ptr

/// Invokes the native RegisterClassW entry point used by the minigui module.
/// @param wndClass wndClass value consumed by this operation.
/// @returns Native u32 result produced by the call.
extern function RegisterClassW(wndClass as bytes) from "user32.dll" returns u32
/// Invokes the native GetModuleHandleW entry point used by the minigui module.
/// @param moduleName moduleName value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function GetModuleHandleW(moduleName as ptr) from "kernel32.dll" returns ptr
/// Invokes the native LoadCursorW entry point used by the minigui module.
/// @param instance instance value consumed by this operation.
/// @param cursorName cursorName value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function LoadCursorW(instance as ptr, cursorName as ptr) from "user32.dll" returns ptr
/// Invokes the native GetLastError entry point used by the minigui module.
/// @returns Native u32 result produced by the call.
extern function GetLastError() from "kernel32.dll" returns u32
/// Invokes the native ShowWindow entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param cmd cmd value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function ShowWindow(hwnd as ptr, cmd as int) from "user32.dll" returns bool
/// Invokes the native UpdateWindow entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function UpdateWindow(hwnd as ptr) from "user32.dll" returns bool
/// Invokes the native DestroyWindow entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function DestroyWindow(hwnd as ptr) from "user32.dll" returns bool
/// Release a menu and its attached submenus.
/// @param menu Native menu handle.
/// @returns True on native success or a positive test.
extern function DestroyMenu(menu as ptr) from "user32.dll" returns bool
/// Invokes the native IsWindow entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function IsWindow(hwnd as ptr) from "user32.dll" returns bool
/// @internal
extern function IsWindowEnabled(hwnd as ptr) from "user32.dll" returns bool
/// Invokes the native EnableWindow entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param enable enable value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function EnableWindow(hwnd as ptr, enable as bool) from "user32.dll" returns bool
/// Invokes the native SetWindowTextW entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param text Text consumed by the operation.
/// @returns Native bool result produced by the call.
extern function SetWindowTextW(hwnd as ptr, text as wstr) from "user32.dll" returns bool
/// Invokes the native GetWindowTextW entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param text Text consumed by the operation.
/// @param maxCount Number of max to process.
/// @returns Native int result produced by the call.
extern function GetWindowTextW(hwnd as ptr, text as bytes, maxCount as int) from "user32.dll" returns int
/// Invokes the native GetWindowTextLengthW entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @returns Native int result produced by the call.
extern function GetWindowTextLengthW(hwnd as ptr) from "user32.dll" returns int
/// Invokes the native GetClientRect entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param rect rect value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function GetClientRect(hwnd as ptr, rect as bytes) from "user32.dll" returns bool
/// Reads the native window frame, including its non-client area.
/// @param hwnd Native window handle.
/// @param rect Output buffer for the four screen coordinates.
/// @returns True when the frame coordinates were read.
extern function GetWindowRect(hwnd as ptr, rect as bytes) from "user32.dll" returns bool
/// Locate the display associated with a window.
/// @param hwnd Native window handle.
/// @param flags Option bits defined by this entry point.
/// @returns Native address, handle or pointer-sized result.
extern function MonitorFromWindow(hwnd as ptr, flags as u32) from "user32.dll" returns ptr
/// Locate the display nearest a proposed rectangle.
/// @param rect Rectangle buffer in native coordinates.
/// @param flags Option bits defined by this entry point.
/// @returns Native address, handle or pointer-sized result.
extern function MonitorFromRect(rect as bytes, flags as u32) from "user32.dll" returns ptr
/// Read a related window by relationship code.
/// @param hwnd Native window handle.
/// @param command Native operation or child command line.
/// @returns Native address, handle or pointer-sized result.
extern function GetWindow(hwnd as ptr, command as u32) from "user32.dll" returns ptr
/// Copy the window class name to a UTF-16 buffer.
/// @param hwnd Native window handle.
/// @param name Native name or output buffer for the requested name.
/// @param length Number of input units or available output units.
/// @returns Native status or value from GetClassNameW.
extern function GetClassNameW(hwnd as ptr, name as bytes, length as int) from "user32.dll" returns int
/// Read the Windows identifier of the calling thread.
/// @returns Unsigned status, identifier or count from GetCurrentThreadId.
extern function GetCurrentThreadId() from "kernel32.dll" returns u32
/// Install a thread hook for dialog positioning.
/// @param kind Type or operation discriminator.
/// @param callback Native procedure address.
/// @param module Module containing the callback.
/// @param threadId Thread on which to install the hook.
/// @returns Native address, handle or pointer-sized result.
extern function SetWindowsHookExW(kind as int, callback as ptr, module as ptr, threadId as u32) from "user32.dll" returns ptr
/// Release a previously installed dialog hook.
/// @param hook Handle returned by the hook installer.
/// @returns True on native success or a positive test.
extern function UnhookWindowsHookEx(hook as ptr) from "user32.dll" returns bool
/// Forward a notification to the next registered hook.
/// @param hook Handle returned by the hook installer.
/// @param code Native error or hook status code.
/// @param wParam First native message argument.
/// @param lParam Second native message argument.
/// @returns Native address, handle or pointer-sized result.
extern function CallNextHookEx(hook as ptr, code as int, wParam as ptr, lParam as ptr) from "user32.dll" returns ptr
/// Read display bounds and the usable monitor work area.
/// @param monitor Display monitor handle.
/// @param info Native information structure.
/// @returns True on native success or a positive test.
extern function GetMonitorInfoW(monitor as ptr, info as bytes) from "user32.dll" returns bool
/// Convert desired client bounds to decorated window bounds.
/// @param rect Rectangle buffer in native coordinates.
/// @param style Native style flags.
/// @param hasMenu Include the menu bar in the calculation.
/// @param extendedStyle Extended window style bits.
/// @returns True on native success or a positive test.
extern function AdjustWindowRectEx(rect as bytes, style as u32, hasMenu as bool, extendedStyle as u32) from "user32.dll" returns bool
/// Update window placement or stacking order according to the supplied flags.
/// @param hwnd Native window handle.
/// @param after Window insertion position in the Z order.
/// @param x Horizontal client coordinate in pixels.
/// @param y Vertical client coordinate in pixels.
/// @param width Horizontal extent in pixels.
/// @param height Vertical extent in pixels.
/// @param flags Option bits defined by this entry point.
/// @returns True on native success or a positive test.
extern function SetWindowPos(hwnd as ptr, after as ptr, x as int, y as int, width as int, height as int, flags as u32) from "user32.dll" returns bool
/// Resize or reposition a window and optionally repaint it.
/// @param hwnd Native window handle.
/// @param x Horizontal client coordinate in pixels.
/// @param y Vertical client coordinate in pixels.
/// @param width Horizontal extent in pixels.
/// @param height Vertical extent in pixels.
/// @param repaint Repaint after moving the window.
/// @returns True on native success or a positive test.
extern function MoveWindow(hwnd as ptr, x as int, y as int, width as int, height as int, repaint as bool) from "user32.dll" returns bool
/// Invokes the native RedrawWindow entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param rect rect value consumed by this operation.
/// @param region region value consumed by this operation.
/// @param flags Bit flags controlling the operation.
/// @returns Native bool result produced by the call.
extern function RedrawWindow(hwnd as ptr, rect as ptr, region as ptr, flags as u32) from "user32.dll" returns bool
/// Invokes the native ClientToScreen entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param point point value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function ClientToScreen(hwnd as ptr, point as bytes) from "user32.dll" returns bool
/// Invokes the native SetCapture entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function SetCapture(hwnd as ptr) from "user32.dll" returns ptr
/// Invokes the native ReleaseCapture entry point used by the minigui module.
/// @returns Native bool result produced by the call.
extern function ReleaseCapture() from "user32.dll" returns bool
/// Invokes the native SetFocus entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function SetFocus(hwnd as ptr) from "user32.dll" returns ptr
/// @internal
extern function GetFocus() from "user32.dll" returns ptr
/// @internal
extern function GetKeyState(key as i32) from "user32.dll" returns i32
/// @internal
extern function GetAncestor(hwnd as ptr, flags as u32) from "user32.dll" returns ptr
/// @internal
extern function IsChild(parent as ptr, child as ptr) from "user32.dll" returns bool
/// @internal
extern function IsWindowVisible(hwnd as ptr) from "user32.dll" returns bool
/// @internal
extern function GetPropW(hwnd as ptr, name as wstr) from "user32.dll" returns ptr
/// @internal
extern function SetPropW(hwnd as ptr, name as wstr, data as ptr) from "user32.dll" returns bool
/// Invokes the native SetScrollRange entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param bar bar value consumed by this operation.
/// @param minimum minimum value consumed by this operation.
/// @param maximum maximum value consumed by this operation.
/// @param redraw redraw value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function SetScrollRange(hwnd as ptr, bar as int, minimum as int, maximum as int, redraw as bool) from "user32.dll" returns bool
/// Invokes the native SetScrollPos entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param bar bar value consumed by this operation.
/// @param position position value consumed by this operation.
/// @param redraw redraw value consumed by this operation.
/// @returns Native int result produced by the call.
extern function SetScrollPos(hwnd as ptr, bar as int, position as int, redraw as bool) from "user32.dll" returns int
/// Cancel a pending window timer.
/// @param hwnd Native window handle.
/// @param timerId Identifier of the timer to stop.
/// @returns True on native success or a positive test.
extern function KillTimer(hwnd as ptr, timerId as ptr) from "user32.dll" returns bool
/// Invokes the native SetTimer entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param timerId Identifier of timer.
/// @param elapsedMs elapsedMs value consumed by this operation.
/// @param timerProc timerProc value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function SetTimer(hwnd as ptr, timerId as u32, elapsedMs as u32, timerProc as ptr) from "user32.dll" returns ptr
/// Invokes the native SetWindowLongPtrW entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param index Zero-based index of the affected item.
/// @param newLong newLong value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function SetWindowLongPtrW(hwnd as ptr, index as int, newLong as ptr) from "user32.dll" returns ptr
/// Invokes the native GetWindowLongPtrW entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param index Zero-based index of the affected item.
/// @returns Native ptr result produced by the call.
extern function GetWindowLongPtrW(hwnd as ptr, index as int) from "user32.dll" returns ptr
/// Invokes the native SendMessageW entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param msg msg value consumed by this operation.
/// @param wParam wParam value consumed by this operation.
/// @param lParam lParam value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function SendMessageW(hwnd as ptr, msg as u32, wParam as ptr, lParam as ptr) from "user32.dll" returns ptr
/// Invokes the native SendMessageTextW entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param msg msg value consumed by this operation.
/// @param wParam wParam value consumed by this operation.
/// @param lParam lParam value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function SendMessageTextW(hwnd as ptr, msg as u32, wParam as ptr, lParam as wstr) from "user32.dll" symbol "SendMessageW" returns ptr
/// Invokes the native LoadImageW entry point used by the minigui module.
/// @param instance instance value consumed by this operation.
/// @param name Name of the affected item.
/// @param imageType imageType value consumed by this operation.
/// @param width Width in the coordinate or storage units used by the caller.
/// @param height Height in the coordinate or storage units used by the caller.
/// @param flags Bit flags controlling the operation.
/// @returns Native ptr result produced by the call.
extern function LoadImageW(instance as ptr, name as wstr, imageType as u32, width as int, height as int, flags as u32) from "user32.dll" returns ptr
/// Invokes the native MessageBoxW entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param text Text consumed by the operation.
/// @param caption caption value consumed by this operation.
/// @param flags Bit flags controlling the operation.
/// @returns Native int result produced by the call.
extern function MessageBoxW(hwnd as ptr, text as wstr, caption as wstr, flags as u32) from "user32.dll" returns int
/// Invokes the native CreatePopupMenu entry point used by the minigui module.
/// @returns Native ptr result produced by the call.
extern function CreatePopupMenu() from "user32.dll" returns ptr
/// Invokes the native AppendMenuW entry point used by the minigui module.
/// @param menu menu value consumed by this operation.
/// @param flags Bit flags controlling the operation.
/// @param itemId Identifier of item.
/// @param text Text consumed by the operation.
/// @returns Native bool result produced by the call.
extern function AppendMenuW(menu as ptr, flags as u32, itemId as ptr, text as wstr) from "user32.dll" returns bool
/// Request activation of a top-level window.
/// @param hwnd Native window handle.
/// @returns True on native success or a positive test.
extern function SetForegroundWindow(hwnd as ptr) from "user32.dll" returns bool
/// Queue a window message without waiting for processing.
/// @param hwnd Native window handle.
/// @param msg Native message identifier.
/// @param wParam First native message argument.
/// @param lParam Second native message argument.
/// @returns True on native success or a positive test.
extern function PostMessageW(hwnd as ptr, msg as u32, wParam as ptr, lParam as ptr) from "user32.dll" returns bool
/// Track a popup menu and return the selected command when requested.
/// @param menu Native menu handle.
/// @param flags Option bits defined by this entry point.
/// @param x Horizontal client coordinate in pixels.
/// @param y Vertical client coordinate in pixels.
/// @param owner Native owner handle.
/// @param params Optional popup placement data.
/// @returns Native status or value from TrackPopupMenuEx.
extern function TrackPopupMenuEx(menu as ptr, flags as u32, x as int, y as int, owner as ptr, params as ptr) from "user32.dll" returns int
/// Invokes the native SetTextColor entry point used by the minigui module.
/// @param hdc hdc value consumed by this operation.
/// @param color color value consumed by this operation.
/// @returns Native u32 result produced by the call.
extern function SetTextColor(hdc as ptr, color as u32) from "gdi32.dll" returns u32
/// Invokes the native SetBkColor entry point used by the minigui module.
/// @param hdc hdc value consumed by this operation.
/// @param color color value consumed by this operation.
/// @returns Native u32 result produced by the call.
extern function SetBkColor(hdc as ptr, color as u32) from "gdi32.dll" returns u32
/// Outline and fill a rounded rectangle using the selected GDI objects.
/// @param hdc Drawing context handle.
/// @param left Left boundary in pixels.
/// @param top Upper boundary in pixels.
/// @param right Right boundary in pixels.
/// @param bottom Lower boundary in pixels.
/// @param ellipseWidth Width of the corner ellipse.
/// @param ellipseHeight Height of the corner ellipse.
/// @returns True on native success or a positive test.
extern function MiniGuiRoundRect(hdc as ptr, left as int, top as int, right as int, bottom as int, ellipseWidth as int, ellipseHeight as int) from "gdi32.dll" symbol "RoundRect" returns bool
/// Set the current drawing position and optionally save its previous value.
/// @param hdc Drawing context handle.
/// @param x Horizontal client coordinate in pixels.
/// @param y Vertical client coordinate in pixels.
/// @param previous Optional output for the old pen position.
/// @returns True on native success or a positive test.
extern function MiniGuiMoveTo(hdc as ptr, x as int, y as int, previous as ptr) from "gdi32.dll" symbol "MoveToEx" returns bool
/// Draw from the current GDI position to the specified endpoint.
/// @param hdc Drawing context handle.
/// @param x Horizontal client coordinate in pixels.
/// @param y Vertical client coordinate in pixels.
/// @returns True on native success or a positive test.
extern function MiniGuiLineTo(hdc as ptr, x as int, y as int) from "gdi32.dll" symbol "LineTo" returns bool
/// Select theme data for a native control.
/// @param hwnd Native window handle.
/// @param appName Theme application name.
/// @param idList Theme class list.
/// @returns Native status or value from SetWindowTheme.
extern function SetWindowTheme(hwnd as ptr, appName as wstr, idList as wstr) from "uxtheme.dll" returns int
/// Allocate a GDI stroke using the requested width and color.
/// @param style Native style flags.
/// @param width Horizontal extent in pixels.
/// @param color Packed RGB color.
/// @returns Native address, handle or pointer-sized result.
extern function CreatePen(style as int, width as int, color as u32) from "gdi32.dll" returns ptr
/// Read the pointer position in screen pixels.
/// @param point Buffer for the screen or client coordinate pair.
/// @returns True on native success or a positive test.
extern function GetCursorPos(point as bytes) from "user32.dll" returns bool
/// Request hover or leave messages for a window.
/// @param event Native mouse tracking structure.
/// @returns True on native success or a positive test.
extern function TrackMouseEvent(event as bytes) from "user32.dll" returns bool
/// Allocate a single-color GDI fill brush.
/// @param color Packed RGB color.
/// @returns Native address, handle or pointer-sized result.
extern function CreateSolidBrush(color as u32) from "gdi32.dll" returns ptr
/// Releases a GDI object created by this module.
/// @param object Native GDI object handle.
/// @returns Whether the object was released.
extern function DeleteObject(object as ptr) from "gdi32.dll" returns bool
/// @internal
extern function GetDC(hwnd as ptr) from "user32.dll" returns ptr
/// @internal
extern function ReleaseDC(hwnd as ptr, hdc as ptr) from "user32.dll" returns int
/// @internal
extern function GetStockObject(index as int) from "gdi32.dll" returns ptr
/// @internal
extern function SelectObject(hdc as ptr, object as ptr) from "gdi32.dll" returns ptr
/// @internal
extern function GetTextExtentPoint32W(hdc as ptr, text as ptr, count as int, extent as bytes) from "gdi32.dll" returns bool
/// @internal
extern function SaveDC(hdc as ptr) from "gdi32.dll" returns int
/// @internal
extern function RestoreDC(hdc as ptr, saved as int) from "gdi32.dll" returns bool
/// @internal
extern function SetBkMode(hdc as ptr, mode as int) from "gdi32.dll" returns int
/// @internal
extern function GetSysColor(index as int) from "user32.dll" returns u32
/// @internal
extern function GetSysColorBrush(index as int) from "user32.dll" returns ptr
/// @internal
extern function FillRect(hdc as ptr, rect as bytes, brush as ptr) from "user32.dll" returns int
/// @internal
extern function DrawTextW(hdc as ptr, text as wstr, count as int, rect as bytes, flags as u32) from "user32.dll" returns int
/// @internal
extern function DrawFocusRect(hdc as ptr, rect as bytes) from "user32.dll" returns bool
/// Computes the UTF-16 capacity required for a UTF-8 string.
/// @internal
extern function MultiByteToWideCharSize(codePage as u32, flags as u32, text as cstr, inputCount as int, output as ptr, outputCount as int) from "kernel32.dll" symbol "MultiByteToWideChar" returns int
/// Converts a UTF-8 string into a caller-owned UTF-16 buffer.
/// @internal
extern function MultiByteToWideCharBytes(codePage as u32, flags as u32, text as cstr, inputCount as int, output as bytes, outputCount as int) from "kernel32.dll" symbol "MultiByteToWideChar" returns int
/// Invokes the native GetOpenFileNameW entry point used by the minigui module.
/// @param openFileName openFileName value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function GetOpenFileNameW(openFileName as bytes) from "comdlg32.dll" returns bool
/// Invokes the native GetSaveFileNameW entry point used by the minigui module.
/// @param openFileName openFileName value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function GetSaveFileNameW(openFileName as bytes) from "comdlg32.dll" returns bool
/// Invokes the native ChooseColorW entry point used by the minigui module.
/// @param chooseColor chooseColor value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function ChooseColorW(chooseColor as bytes) from "comdlg32.dll" returns bool
/// Invokes the native SHBrowseForFolderW entry point used by the minigui module.
/// @param browseInfo browseInfo value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function SHBrowseForFolderW(browseInfo as bytes) from "shell32.dll" returns ptr
/// Invokes the native SHGetPathFromIDListW entry point used by the minigui module.
/// @param itemList itemList value consumed by this operation.
/// @param path Path of the file or directory used by the operation.
/// @returns Native bool result produced by the call.
extern function SHGetPathFromIDListW(itemList as ptr, path as bytes) from "shell32.dll" returns bool
/// Invokes the native CoTaskMemFree entry point used by the minigui module.
/// @param value Value consumed or transformed by the operation.
extern function CoTaskMemFree(value as ptr) from "ole32.dll" returns void
/// Invokes the native CallWindowProcW entry point used by the minigui module.
/// @param prev prev value consumed by this operation.
/// @param hwnd hwnd value consumed by this operation.
/// @param msg msg value consumed by this operation.
/// @param wParam wParam value consumed by this operation.
/// @param lParam lParam value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function CallWindowProcW(prev as ptr, hwnd as ptr, msg as u32, wParam as ptr, lParam as ptr) from "user32.dll" symbol "CallWindowProcW" returns ptr
/// Invokes the native DefWindowProcW entry point used by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param msg msg value consumed by this operation.
/// @param wParam wParam value consumed by this operation.
/// @param lParam lParam value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function DefWindowProcW(hwnd as ptr, msg as u32, wParam as ptr, lParam as ptr) from "user32.dll" returns ptr
/// Invokes the native RtlMoveMemory entry point used by the minigui module.
/// @param dest dest value consumed by this operation.
/// @param src src value consumed by this operation.
/// @param size Size in the units required by the operation.
extern function RtlMoveMemory(dest as bytes, src as ptr, size as int) from "kernel32.dll" returns void
/// Invokes the native PostQuitMessage entry point used by the minigui module.
/// @param exitCode exitCode value consumed by this operation.
extern function PostQuitMessage(exitCode as int) from "user32.dll" returns void
/// Invokes the native GetMessageW entry point used by the minigui module.
/// @param msg msg value consumed by this operation.
/// @param hwnd hwnd value consumed by this operation.
/// @param msgMin msgMin value consumed by this operation.
/// @param msgMax msgMax value consumed by this operation.
/// @returns Native int result produced by the call.
extern function GetMessageW(msg as bytes, hwnd as ptr, msgMin as u32, msgMax as u32) from "user32.dll" returns int
/// Inspect or remove the next message in the specified range.
/// @param msg Native message identifier.
/// @param hwnd Native window handle.
/// @param msgMin Lowest message ID to inspect.
/// @param msgMax Highest message ID to inspect.
/// @param remove Queue removal option.
/// @returns True on native success or a positive test.
extern function PeekMessageW(msg as bytes, hwnd as ptr, msgMin as u32, msgMax as u32, remove as u32) from "user32.dll" returns bool
/// Distinguish cancellation from a common dialog failure.
/// @returns Unsigned status, identifier or count from CommDlgExtendedError.
extern function CommDlgExtendedError() from "comdlg32.dll" returns u32
/// Invokes the native TranslateMessage entry point used by the minigui module.
/// @param msg msg value consumed by this operation.
/// @returns Native bool result produced by the call.
extern function TranslateMessage(msg as bytes) from "user32.dll" returns bool
/// Invokes the native DispatchMessageW entry point used by the minigui module.
/// @param msg msg value consumed by this operation.
/// @returns Native ptr result produced by the call.
extern function DispatchMessageW(msg as bytes) from "user32.dll" returns ptr
/// Invokes the native InitCommonControls entry point used by the minigui module.
extern function InitCommonControls() from "comctl32.dll" returns void

/// Defines the gwlp wndproc constant used by the minigui module.
const GWLP_WNDPROC = -4
/// Defines the gwlp userdata constant used by the minigui module.
const GWLP_USERDATA = -21
/// Defines the error class already exists constant used by the minigui module.
const ERROR_CLASS_ALREADY_EXISTS = 1410
/// Defines the wm setfocus constant used by the minigui module.
const WM_SETFOCUS = 7
/// Defines the wm killfocus constant used by the minigui module.
const WM_KILLFOCUS = 8
/// Defines the wm size constant used by the minigui module.
const WM_SIZE = 5
/// Defines the wm timer constant used by the minigui module.
const WM_TIMER = 275
/// Defines the wm destroy constant used by the minigui module.
const WS_EX_CONTROLPARENT = 0x00010000
/// Notification that a window is being destroyed.
const WM_DESTROY = 2
/// Defines the wm close constant used by the minigui module.
const WM_CLOSE = 16
/// Defines the wm command constant used by the minigui module.
const WM_COMMAND = 273
/// Notification to draw an owner-drawn item.
const WM_DRAWITEM = 43
/// Defines the wm notify constant used by the minigui module.
const WM_NOTIFY = 78
/// Defines the wm ctlcoloredit constant used by the minigui module.
const WM_CTLCOLOREDIT = 307
/// Defines the wm ctlcolorlistbox constant used by the minigui module.
const WM_CTLCOLORLISTBOX = 308
/// Defines the wm ctlcolorbtn constant used by the minigui module.
const WM_CTLCOLORBTN = 309
/// Defines the wm ctlcolorstatic constant used by the minigui module.
const WM_CTLCOLORSTATIC = 312
/// Defines the wm hscroll constant used by the minigui module.
const WM_HSCROLL = 276
/// Defines the wm vscroll constant used by the minigui module.
const WM_VSCROLL = 277
/// Defines the wm mousemove constant used by the minigui module.
const WM_MOUSEMOVE = 512
/// Defines the wm lbuttondown constant used by the minigui module.
const WM_LBUTTONDOWN = 513
/// Defines the wm mousewheel constant used by the minigui module.
const WM_MOUSEWHEEL = 522
/// Handles scrolling on a mouse's horizontal axis.
const WM_MOUSEHWHEEL = 526
/// Defines the wm lbuttonup constant used by the minigui module.
const WM_LBUTTONUP = 514
/// Defines the wm lbuttondblclk constant used by the minigui module.
const WM_LBUTTONDBLCLK = 515
/// Defines the wm keydown constant used by the minigui module.
const WM_KEYDOWN = 256
/// @internal
const WM_QUIT = 18
/// @internal
const WM_CHAR = 258
/// @internal
const VK_CONTROL = 17
/// @internal
const VK_TAB = 9
/// @internal
const VK_SHIFT = 16
/// @internal
const GWL_STYLE = -16
/// Defines the vk return constant used by the minigui module.
const VK_RETURN = 13
/// Request for a button to perform its click action.
const BM_CLICK = 245
/// Defines the vk escape constant used by the minigui module.
const VK_ESCAPE = 27
/// Defines the wm rbuttonup constant used by the minigui module.
const WM_RBUTTONUP = 517
/// Defines the bn clicked constant used by the minigui module.
const BN_CLICKED = 0
/// Defines the en change constant used by the minigui module.
const EN_CHANGE = 768
/// Defines the em limittext constant used by the minigui module.
const EM_LIMITTEXT = 197
/// Defines the em setreadonly constant used by the minigui module.
const EM_SETREADONLY = 207
/// Defines the bm getcheck constant used by the minigui module.
const BM_GETCHECK = 240
/// Defines the bm setcheck constant used by the minigui module.
const BM_SETCHECK = 241
/// Defines the bst checked constant used by the minigui module.
const BST_CHECKED = 1
/// Defines the cb addstring constant used by the minigui module.
const CB_ADDSTRING = 323
/// Defines the cb getcursel constant used by the minigui module.
const CB_GETCURSEL = 327
/// Defines the cb getlbtext constant used by the minigui module.
const CB_GETLBTEXT = 328
/// Defines the cb getlbtextlen constant used by the minigui module.
const CB_GETLBTEXTLEN = 329
/// Defines the cb resetcontent constant used by the minigui module.
const CB_RESETCONTENT = 331
/// Defines the cb setcursel constant used by the minigui module.
const CB_SETCURSEL = 334
/// Defines the cbn selchange constant used by the minigui module.
const CBN_SELCHANGE = 1
/// @internal
const CBN_SETFOCUS = 3
/// @internal
const CBN_KILLFOCUS = 4
/// @internal
const CBN_EDITCHANGE = 5
/// @internal
const CB_GETDROPPEDSTATE = 343
/// Defines the lb addstring constant used by the minigui module.
const LB_ADDSTRING = 384
/// Defines the lb setcursel constant used by the minigui module.
const LB_SETCURSEL = 390
/// Defines the lb getcursel constant used by the minigui module.
const LB_GETCURSEL = 392
/// Defines the lb gettext constant used by the minigui module.
const LB_GETTEXT = 393
/// Defines the lb gettextlen constant used by the minigui module.
const LB_GETTEXTLEN = 394
/// Defines the lb resetcontent constant used by the minigui module.
const LB_RESETCONTENT = 388
/// Defines the lbn selchange constant used by the minigui module.
const LBN_SELCHANGE = 1
/// Defines the lvm getitemcount constant used by the minigui module.
const LVM_GETITEMCOUNT = 4100
/// Defines the lvm deleteallitems constant used by the minigui module.
const LVM_DELETEALLITEMS = 4105
/// Defines the lvm getnextitem constant used by the minigui module.
const LVM_GETNEXTITEM = 4108
/// Defines the lvm setitemstate constant used by the minigui module.
const LVM_SETITEMSTATE = 4139
/// Defines the lvm getsubitemrect constant used by the minigui module.
const LVM_GETSUBITEMRECT = 4152
/// Defines the lvm subitemhittest constant used by the minigui module.
const LVM_SUBITEMHITTEST = 4153
/// Defines the lvm insertitemw constant used by the minigui module.
const LVM_INSERTITEMW = 4173
/// Defines the lvm insertcolumnw constant used by the minigui module.
const LVM_INSERTCOLUMNW = 4193
/// Removes a report-list column.
const LVM_DELETECOLUMN = 4124
/// Sets the cue banner of a single-line Edit control.
const EM_SETCUEBANNER = 5377
/// Defines the lvm setitemtextw constant used by the minigui module.
const LVM_SETITEMTEXTW = 4212
/// Defines the lvn itemchanged constant used by the minigui module.
const LVN_ITEMCHANGED = -101
/// Defines the lvif text constant used by the minigui module.
const LVIF_TEXT = 1
/// Defines the lvcf text constant used by the minigui module.
const LVCF_TEXT = 4
/// Defines the lvcf width constant used by the minigui module.
const LVCF_WIDTH = 2
/// Defines the lvcf subitem constant used by the minigui module.
const LVCF_SUBITEM = 8
/// Defines the lvm setcolumnwidth constant used by the minigui module.
const LVM_SETCOLUMNWIDTH = 4126
/// Defines the lvis focused constant used by the minigui module.
const LVIS_FOCUSED = 1
/// Defines the lvis selected constant used by the minigui module.
const LVIS_SELECTED = 2
/// Defines the lvir bounds constant used by the minigui module.
const LVIR_BOUNDS = 0
/// Defines the lvni selected constant used by the minigui module.
const LVNI_SELECTED = 2
/// Defines the pbm setpos constant used by the minigui module.
const PBM_SETPOS = 1026
/// Defines the pbm setrange32 constant used by the minigui module.
const PBM_SETRANGE32 = 1030
/// Defines the sbm setpos constant used by the minigui module.
const SBM_SETPOS = 224
/// Defines the sbm getpos constant used by the minigui module.
const SBM_GETPOS = 225
/// Defines the sbm setrange constant used by the minigui module.
const SBM_SETRANGE = 226
/// Defines the tcm insertitemw constant used by the minigui module.
const TCM_INSERTITEMW = 4926
/// Reads the native tab label.
const TCM_GETITEMW = 4924
/// Defines the tcm getitemcount constant used by the minigui module.
const TCM_GETITEMCOUNT = 4868
/// Defines the tcm getitemrect constant used by the minigui module.
const TCM_GETITEMRECT = 4874
/// Defines the tcm getcursel constant used by the minigui module.
const TCM_GETCURSEL = 4875
/// Defines the tcm setcursel constant used by the minigui module.
const TCM_SETCURSEL = 4876
/// Defines the tcm hittest constant used by the minigui module.
const TCM_HITTEST = 4877
/// Defines the tcif text constant used by the minigui module.
const TCIF_TEXT = 1
/// Defines the tcn selchange constant used by the minigui module.
const TCN_SELCHANGE = -551
/// Defines the tbm getpos constant used by the minigui module.
const TBM_GETPOS = 1024
/// Defines the tbm setpos constant used by the minigui module.
const TBM_SETPOS = 1029
/// Defines the tbm setrangemin constant used by the minigui module.
const TBM_SETRANGEMIN = 1031
/// Defines the tbm setrangemax constant used by the minigui module.
const TBM_SETRANGEMAX = 1032
/// Defines the tbm setpagesize constant used by the minigui module.
const TBM_SETPAGESIZE = 1045
/// Defines the tbm setlinesize constant used by the minigui module.
const TBM_SETLINESIZE = 1047
/// Defines the udm setbuddy constant used by the minigui module.
const UDM_SETBUDDY = 1129
/// Defines the udm setrange32 constant used by the minigui module.
const UDM_SETRANGE32 = 1135
/// Defines the udm setpos32 constant used by the minigui module.
const UDM_SETPOS32 = 1137
/// Defines the udm getpos32 constant used by the minigui module.
const UDM_GETPOS32 = 1138
/// Defines the udn deltapos constant used by the minigui module.
const UDN_DELTAPOS = -722
/// Defines the tvm deleteitem constant used by the minigui module.
const TVM_DELETEITEM = 4353
/// Defines the tvm getnextitem constant used by the minigui module.
const TVM_GETNEXTITEM = 4362
/// @internal
const TVM_SELECTITEM = 4363
/// @internal
const TVGN_ROOT = 0
/// @internal
const TVGN_NEXT = 1
/// @internal
const TVGN_PREVIOUS = 2
/// @internal
const TVGN_PARENT = 3
/// @internal
const LVM_GETITEMTEXTW = 4211
/// @internal
const LVM_SETEXTENDEDLISTVIEWSTYLE = 4150
/// @internal
const LVS_EX_FULLROWSELECT = 32
/// Defines the tvm getitemw constant used by the minigui module.
const TVM_GETITEMW = 4414
/// Defines the tvm insertitemw constant used by the minigui module.
const TVM_INSERTITEMW = 4402
/// Defines the tvn selchangedw constant used by the minigui module.
const TVN_SELCHANGEDW = -451
/// Defines the tvif text constant used by the minigui module.
const TVIF_TEXT = 1
/// Defines the tvgn caret constant used by the minigui module.
const TVGN_CARET = 9
/// Defines the tvi root constant used by the minigui module.
const TVI_ROOT = -65536
/// Defines the tvi last constant used by the minigui module.
const TVI_LAST = -65534
/// Defines the sb settextw constant used by the minigui module.
const SB_SETTEXTW = 1035
/// Defines the sb gettextw constant used by the minigui module.
const SB_GETTEXTW = 1037
/// Defines the sb lineup constant used by the minigui module.
const SB_LINEUP = 0
/// Defines the sb linedown constant used by the minigui module.
const SB_LINEDOWN = 1
/// Defines the sb pageup constant used by the minigui module.
const SB_PAGEUP = 2
/// Defines the sb pagedown constant used by the minigui module.
const SB_PAGEDOWN = 3
/// Defines the sb thumbposition constant used by the minigui module.
const SB_THUMBPOSITION = 4
/// Defines the sb thumbtrack constant used by the minigui module.
const SB_THUMBTRACK = 5
/// Defines the sb top constant used by the minigui module.
const SB_TOP = 6
/// Defines the sb bottom constant used by the minigui module.
const SB_BOTTOM = 7
/// Identifies the horizontal window scrollbar.
const SB_HORZ = 0
/// Defines the sb vert constant used by the minigui module.
const SB_VERT = 1
/// Defines the idc arrow constant used by the minigui module.
const IDC_ARROW = 32512
/// Defines the ws overlappedwindow constant used by the minigui module.
const WS_OVERLAPPEDWINDOW = 13565952
/// Defines the ws visible constant used by the minigui module.
const WS_VISIBLE = 268435456
/// Defines the ws child constant used by the minigui module.
const WS_CHILD = 1073741824
/// Defines the ws clipchildren constant used by the minigui module.
const WS_CLIPCHILDREN = 33554432
/// Defines the ws border constant used by the minigui module.
const WS_BORDER = 8388608
/// Defines the ws vscroll constant used by the minigui module.
const WS_VSCROLL = 2097152
/// Defines the ws hscroll constant used by the minigui module.
const WS_HSCROLL = 1048576
/// Defines the ws tabstop constant used by the minigui module.
const WS_TABSTOP = 65536
/// Defines the es autohscroll constant used by the minigui module.
const ES_AUTOHSCROLL = 128
/// Defines the es multiline constant used by the minigui module.
const ES_MULTILINE = 4
/// Defines the es autovscroll constant used by the minigui module.
const ES_AUTOVSCROLL = 64
/// Defines the es wantreturn constant used by the minigui module.
const ES_WANTRETURN = 4096
/// Defines the es password constant used by the minigui module.
const ES_PASSWORD = 32
/// Defines the es number constant used by the minigui module.
const ES_NUMBER = 8192
/// @internal
const ES_READONLY = 2048
/// Defines the ss left constant used by the minigui module.
const SS_LEFT = 0
/// Preserve literal ampersands in static labels.
const SS_NOPREFIX = 128
/// Query the font assigned to a control.
const WM_GETFONT = 49
/// Stock system font identifier.
const SYSTEM_FONT = 13
/// Defines the ss centerimage constant used by the minigui module.
const SS_CENTERIMAGE = 512
/// Defines the ss notify constant used by the minigui module.
const SS_NOTIFY = 256
/// Defines the ss etchedhorz constant used by the minigui module.
const SS_ETCHEDHORZ = 16
/// Defines the ss etchedvert constant used by the minigui module.
const SS_ETCHEDVERT = 17
/// Defines the stm setimage constant used by the minigui module.
const STM_SETIMAGE = 370
/// Defines the image bitmap constant used by the minigui module.
const IMAGE_BITMAP = 0
/// Defines the lr loadfromfile constant used by the minigui module.
const LR_LOADFROMFILE = 16
/// Defines the bs pushbutton constant used by the minigui module.
const BS_PUSHBUTTON = 0
/// Delegate button painting to the parent.
const BS_OWNERDRAW = 11
/// Wrap lines between words when drawing text.
const DT_WORDBREAK = 16
/// Draw ampersands without interpreting access keys.
const DT_NOPREFIX = 2048
/// Owner-drawn item is disabled.
const ODS_DISABLED = 4
/// Owner-drawn item has focus.
const ODS_FOCUS = 16
/// Suppress the keyboard focus indicator.
const ODS_NOFOCUSRECT = 512
/// Defines the bs autocheckbox constant used by the minigui module.
const BS_AUTOCHECKBOX = 3
/// Defines the bs autoradiobutton constant used by the minigui module.
const BS_AUTORADIOBUTTON = 9
/// Defines the bs groupbox constant used by the minigui module.
const BS_GROUPBOX = 7
/// Defines the cbs dropdown constant used by the minigui module.
const CBS_DROPDOWN = 2
/// Defines the cbs dropdownlist constant used by the minigui module.
const CBS_DROPDOWNLIST = 3
/// Defines the cbs hasstrings constant used by the minigui module.
const CBS_HASSTRINGS = 512
/// Defines the lbs notify constant used by the minigui module.
const LBS_NOTIFY = 1
/// Defines the lvs report constant used by the minigui module.
const LVS_REPORT = 1
/// Defines the lvs singlesel constant used by the minigui module.
const LVS_SINGLESEL = 4
/// Defines the sbs horz constant used by the minigui module.
const SBS_HORZ = 0
/// Defines the sbs vert constant used by the minigui module.
const SBS_VERT = 1
/// Defines the tvs haslines constant used by the minigui module.
const TVS_HASLINES = 2
/// Defines the tvs linesatroot constant used by the minigui module.
const TVS_LINESATROOT = 4
/// Defines the tvs hasbuttons constant used by the minigui module.
const TVS_HASBUTTONS = 1
/// Defines the tbs autoticks constant used by the minigui module.
const TBS_AUTOTICKS = 1
/// Defines the tbs vert constant used by the minigui module.
const TBS_VERT = 2
/// Defines the uds setbuddyint constant used by the minigui module.
const UDS_SETBUDDYINT = 2
/// Defines the uds alignright constant used by the minigui module.
const UDS_ALIGNRIGHT = 4
/// Defines the uds arrowkeys constant used by the minigui module.
const UDS_ARROWKEYS = 32
/// Defines the uds nothousands constant used by the minigui module.
const UDS_NOTHOUSANDS = 128
/// Defines the dts shortdateformat constant used by the minigui module.
const DTS_SHORTDATEFORMAT = 0
/// Defines the dts updown constant used by the minigui module.
const DTS_UPDOWN = 1
/// Defines the dts timeformat constant used by the minigui module.
const DTS_TIMEFORMAT = 9
/// @internal
const DTM_GETSYSTEMTIME = 4097
/// @internal
const DTM_SETSYSTEMTIME = 4098
/// @internal
const DTM_SETFORMATW = 4146
/// @internal
const DTN_DATETIMECHANGE = -759
/// @internal
const MCN_SELCHANGE = -749
/// Defines the tts alwaystip constant used by the minigui module.
const TTS_ALWAYSTIP = 1
/// Defines the ttf idishwnd constant used by the minigui module.
const TTF_IDISHWND = 1
/// Defines the ttf subclass constant used by the minigui module.
const TTF_SUBCLASS = 16
/// Defines the ttm addtoolw constant used by the minigui module.
const TTM_ADDTOOLW = 1074
/// Defines the ttm setmaxtipwidth constant used by the minigui module.
const TTM_SETMAXTIPWIDTH = 1048
/// Defines the sw show constant used by the minigui module.
const SW_SHOW = 5
/// Defines the color btnface constant used by the minigui module.
const COLOR_BTNFACE = 15
/// Windows system color for disabled text.
const COLOR_GRAYTEXT = 17
/// Windows system color for highlighted links.
const COLOR_HOTLIGHT = 26
/// Leave the existing background behind drawn text.
const TRANSPARENT = 1
/// Defines the rdw invalidate constant used by the minigui module.
const RDW_INVALIDATE = 1
/// Defines the rdw erase constant used by the minigui module.
const RDW_ERASE = 4
/// Defines the rdw allchildren constant used by the minigui module.
const RDW_ALLCHILDREN = 128
/// Defines the rdw updatenow constant used by the minigui module.
const RDW_UPDATENOW = 256
/// Defines the mb ok constant used by the minigui module.
const MB_OK = 0
/// Defines the mb okcancel constant used by the minigui module.
const MB_OKCANCEL = 1
/// Defines the mb abortretryignore constant used by the minigui module.
const MB_ABORTRETRYIGNORE = 2
/// Defines the mb yesnocancel constant used by the minigui module.
const MB_YESNOCANCEL = 3
/// Defines the mb yesno constant used by the minigui module.
const MB_YESNO = 4
/// Defines the mb retrycancel constant used by the minigui module.
const MB_RETRYCANCEL = 5
/// Defines the mb iconerror constant used by the minigui module.
const MB_ICONERROR = 16
/// Defines the mb iconquestion constant used by the minigui module.
const MB_ICONQUESTION = 32
/// Defines the mb iconwarning constant used by the minigui module.
const MB_ICONWARNING = 48
/// Defines the mb iconinformation constant used by the minigui module.
const MB_ICONINFORMATION = 64
/// Defines the idok constant used by the minigui module.
const IDOK = 1
/// Defines the idcancel constant used by the minigui module.
const IDCANCEL = 2
/// Defines the idabort constant used by the minigui module.
const IDABORT = 3
/// Defines the idretry constant used by the minigui module.
const IDRETRY = 4
/// Defines the idignore constant used by the minigui module.
const IDIGNORE = 5
/// Defines the idyes constant used by the minigui module.
const IDYES = 6
/// Defines the idno constant used by the minigui module.
const IDNO = 7
/// Defines the mf string constant used by the minigui module.
const MF_STRING = 0
/// Defines the tpm rightbutton constant used by the minigui module.
const TPM_RIGHTBUTTON = 2
/// Defines the tpm returncmd constant used by the minigui module.
const TPM_RETURNCMD = 256
/// Defines the ofn overwriteprompt constant used by the minigui module.
const OFN_OVERWRITEPROMPT = 2
/// Defines the ofn hidereadonly constant used by the minigui module.
const OFN_HIDEREADONLY = 4
/// Defines the ofn pathmustexist constant used by the minigui module.
const OFN_PATHMUSTEXIST = 2048
/// Defines the ofn filemustexist constant used by the minigui module.
const OFN_FILEMUSTEXIST = 4096
/// Defines the ofn explorer constant used by the minigui module.
const OFN_EXPLORER = 524288
/// Defines the cc rgbinit constant used by the minigui module.
const CC_RGBINIT = 1
/// Defines the cc fullopen constant used by the minigui module.
const CC_FULLOPEN = 2
/// Defines the bif returnonlyfsdirs constant used by the minigui module.
const BIF_RETURNONLYFSDIRS = 1
/// Defines the bif newdialogstyle constant used by the minigui module.
const BIF_NEWDIALOGSTYLE = 64
/// Defines the mk lbutton constant used by the minigui module.
const MK_LBUTTON = 1
/// UTF-8 code page used for explicit native string buffers.
const CP_UTF8 = 65001
/// Reject malformed UTF-8 instead of silently replacing invalid input.
const MB_ERR_INVALID_CHARS = 8

/// Stores module-wide active app state for the minigui module.
_activeApp = void
/// Stores module-wide window proc ptr state for the minigui module.
_windowProcPtr = 0
/// Stores module-wide timer proc ptr state for the minigui module.
_timerProcPtr = 0
/// Retained native callback that observes dialog activation.
_dialogHookProc = 0
/// Retained timer callback for deferred chooser positioning.
_dialogTimerProc = 0
/// Stores module-wide old window proc ptr state for the minigui module.
_oldWindowProcPtr = 0
/// Stores module-wide subclass handles state for the minigui module.
_subclassHandles = []
/// Stores module-wide subclass old procs state for the minigui module.
_subclassOldProcs = []
/// Stores module-wide tooltip handles state for the minigui module.
_tooltipHandles = []
/// Maps tooltip entries to their target control handles.
_tooltipControlHandles = []
/// Stores module-wide tooltip text bytes state for the minigui module.
_tooltipTextBytes = []
/// Stores module-wide style handles state for the minigui module.
_styleHandles = []
/// Stores module-wide style foregrounds state for the minigui module.
_styleForegrounds = []
/// Stores module-wide style backgrounds state for the minigui module.
_styleBackgrounds = []
/// Stores module-wide style brushes state for the minigui module.
_styleBrushes = []
/// Optional runtime layout metadata. Controls without entries keep the legacy
_layoutHandles = []
/// Stores module-wide layout resize modes state for the minigui module.
_layoutResizeModes = []
/// Stores module-wide layout anchors state for the minigui module.
_layoutAnchors = []
/// Stores module-wide layout min widths state for the minigui module.
_layoutMinWidths = []
/// Stores module-wide layout min heights state for the minigui module.
_layoutMinHeights = []
/// Stores module-wide layout max widths state for the minigui module.
_layoutMaxWidths = []
/// Stores module-wide layout max heights state for the minigui module.
_layoutMaxHeights = []
/// Stores module-wide drag splitter state for the minigui module.
_dragSplitter = void
/// Stores module-wide drag splitter start x state for the minigui module.
_dragSplitterStartX = 0
/// Stores module-wide drag splitter start y state for the minigui module.
_dragSplitterStartY = 0
/// Stores module-wide drag splitter origin x state for the minigui module.
_dragSplitterOriginX = 0
/// Stores module-wide drag splitter origin y state for the minigui module.
_dragSplitterOriginY = 0
/// Stores module-wide data grid editor state for the minigui module.
_dataGridEditor = 0
/// Stores module-wide data grid edit grid state for the minigui module.
_dataGridEditGrid = void
/// Stores module-wide data grid edit row state for the minigui module.
_dataGridEditRow = -1
/// Stores module-wide data grid edit column state for the minigui module.
_dataGridEditColumn = -1
/// Stores module-wide data grid edit original state for the minigui module.
_dataGridEditOriginal = ""
/// @internal
_mutedSelectionHandle = 0
/// Stores module-wide window class registered state for the minigui module.
_windowClassRegistered = false
/// Stores module-wide window class name bytes state for the minigui module.
_windowClassNameBytes = void

/// Restores module runtime defaults when MiniGui is loaded through a compiler
/// pipeline that does not materialize imported-module initializers eagerly.
/// Keeping this idempotent also makes repeated in-process application runs safe.
/// @internal
function _ensureRuntimeState()
  global _windowProcPtr
  global _timerProcPtr
  global _dialogHookProc
  global _dialogTimerProc
  global _oldWindowProcPtr
  global _subclassHandles
  global _subclassOldProcs
  global _tooltipHandles
  global _tooltipControlHandles
  global _tooltipTextBytes
  global _styleHandles
  global _styleForegrounds
  global _styleBackgrounds
  global _styleBrushes
  global _layoutHandles
  global _layoutResizeModes
  global _layoutAnchors
  global _layoutMinWidths
  global _layoutMinHeights
  global _layoutMaxWidths
  global _layoutMaxHeights
  global _dragSplitterStartX
  global _dragSplitterStartY
  global _dragSplitterOriginX
  global _dragSplitterOriginY
  global _dataGridEditor
  global _dataGridEditRow
  global _dataGridEditColumn
  global _dataGridEditOriginal
  global _windowClassRegistered
  if _windowProcPtr is void then _windowProcPtr = 0 end if
  if _timerProcPtr is void then _timerProcPtr = 0 end if
  if _dialogHookProc is void then _dialogHookProc = 0 end if
  if _dialogTimerProc is void then _dialogTimerProc = 0 end if
  if _oldWindowProcPtr is void then _oldWindowProcPtr = 0 end if
  if _subclassHandles is void then _subclassHandles = [] end if
  if _subclassOldProcs is void then _subclassOldProcs = [] end if
  if _tooltipHandles is void then _tooltipHandles = [] end if
  if _tooltipControlHandles is void then _tooltipControlHandles = [] end if
  if _tooltipTextBytes is void then _tooltipTextBytes = [] end if
  if _styleHandles is void then _styleHandles = [] end if
  if _styleForegrounds is void then _styleForegrounds = [] end if
  if _styleBackgrounds is void then _styleBackgrounds = [] end if
  if _styleBrushes is void then _styleBrushes = [] end if
  if _layoutHandles is void then _layoutHandles = [] end if
  if _layoutResizeModes is void then _layoutResizeModes = [] end if
  if _layoutAnchors is void then _layoutAnchors = [] end if
  if _layoutMinWidths is void then _layoutMinWidths = [] end if
  if _layoutMinHeights is void then _layoutMinHeights = [] end if
  if _layoutMaxWidths is void then _layoutMaxWidths = [] end if
  if _layoutMaxHeights is void then _layoutMaxHeights = [] end if
  if _dragSplitterStartX is void then _dragSplitterStartX = 0 end if
  if _dragSplitterStartY is void then _dragSplitterStartY = 0 end if
  if _dragSplitterOriginX is void then _dragSplitterOriginX = 0 end if
  if _dragSplitterOriginY is void then _dragSplitterOriginY = 0 end if
  if _dataGridEditor is void then _dataGridEditor = 0 end if
  if _dataGridEditRow is void then _dataGridEditRow = -1 end if
  if _dataGridEditColumn is void then _dataGridEditColumn = -1 end if
  if _dataGridEditOriginal is void then _dataGridEditOriginal = "" end if
  if _windowClassRegistered is void then _windowClassRegistered = false end if
end function

/// Releases process-local GUI resources after an application message loop.
/// Native windows own and destroy tooltip HWNDs; this function releases the
/// GDI brushes owned directly by MiniGui and drops the corresponding roots.
/// @internal
function _releaseRuntimeResources()
  global _activeApp
  global _subclassHandles
  global _subclassOldProcs
  global _tooltipHandles
  global _tooltipControlHandles
  global _tooltipTextBytes
  global _styleHandles
  global _styleForegrounds
  global _styleBackgrounds
  global _styleBrushes
  global _layoutHandles
  global _layoutResizeModes
  global _layoutAnchors
  global _layoutMinWidths
  global _layoutMinHeights
  global _layoutMaxWidths
  global _layoutMaxHeights
  if len(_styleBrushes) > 0 then
    for i = 0 to len(_styleBrushes) - 1
      brush = _styleBrushes[i]
      if brush != 0 then DeleteObject(brush) end if
    end for
  end if
  if len(_tooltipHandles) > 0 then
    for tooltipIndex = 0 to len(_tooltipHandles) - 1
      tooltip = _tooltipHandles[tooltipIndex]
      if tooltip != 0 and IsWindow(tooltip) then DestroyWindow(tooltip) end if
    end for
  end if
  _activeApp = void
  _subclassHandles = []
  _subclassOldProcs = []
  _tooltipHandles = []
  _tooltipControlHandles = []
  _tooltipTextBytes = []
  _styleHandles = []
  _styleForegrounds = []
  _styleBackgrounds = []
  _styleBrushes = []
  _layoutHandles = []
  _layoutResizeModes = []
  _layoutAnchors = []
  _layoutMinWidths = []
  _layoutMinHeights = []
  _layoutMaxWidths = []
  _layoutMaxHeights = []
end function

/// Drops native metadata allocated for a destroyed child window.
/// @internal
function _forgetChildHandle(handle)
  global _dragSplitter
  if _dragSplitter is void == false and _dragSplitter.handle == handle then _dragSplitter = void end if
  global _subclassHandles
  global _subclassOldProcs
  index = _metadataIndexOf(_subclassHandles, handle)
  if index >= 0 then
    _subclassHandles = _removeMetadataAt(_subclassHandles, index)
    _subclassOldProcs = _removeMetadataAt(_subclassOldProcs, index)
  end if
  global _tooltipControlHandles
  global _tooltipHandles
  global _tooltipTextBytes
  index = _metadataIndexOf(_tooltipControlHandles, handle)
  if index >= 0 then
    if _tooltipHandles[index] != 0 and IsWindow(_tooltipHandles[index]) then DestroyWindow(_tooltipHandles[index]) end if
    _tooltipControlHandles = _removeMetadataAt(_tooltipControlHandles, index)
    _tooltipHandles = _removeMetadataAt(_tooltipHandles, index)
    _tooltipTextBytes = _removeMetadataAt(_tooltipTextBytes, index)
  end if
  global _styleHandles
  global _styleForegrounds
  global _styleBackgrounds
  global _styleBrushes
  index = _metadataIndexOf(_styleHandles, handle)
  if index >= 0 then
    if _styleBrushes[index] != 0 then DeleteObject(_styleBrushes[index]) end if
    _styleHandles = _removeMetadataAt(_styleHandles, index)
    _styleForegrounds = _removeMetadataAt(_styleForegrounds, index)
    _styleBackgrounds = _removeMetadataAt(_styleBackgrounds, index)
    _styleBrushes = _removeMetadataAt(_styleBrushes, index)
  end if
  global _layoutHandles
  global _layoutResizeModes
  global _layoutAnchors
  global _layoutMinWidths
  global _layoutMinHeights
  global _layoutMaxWidths
  global _layoutMaxHeights
  index = _metadataIndexOf(_layoutHandles, handle)
  if index >= 0 then
    _layoutHandles = _removeMetadataAt(_layoutHandles, index)
    _layoutResizeModes = _removeMetadataAt(_layoutResizeModes, index)
    _layoutAnchors = _removeMetadataAt(_layoutAnchors, index)
    _layoutMinWidths = _removeMetadataAt(_layoutMinWidths, index)
    _layoutMinHeights = _removeMetadataAt(_layoutMinHeights, index)
    _layoutMaxWidths = _removeMetadataAt(_layoutMaxWidths, index)
    _layoutMaxHeights = _removeMetadataAt(_layoutMaxHeights, index)
  end if
end function

/// Finds a child handle in a native metadata array.
/// @internal
function _metadataIndexOf(handles, handle)
  if len(handles) == 0 then return -1 end if
  return arrays.indexOf(handles, handle, 0)
end function

/// Returns an array with one metadata entry removed.
/// @internal
function _removeMetadataAt(values, index)
  return arrays.slice(values, 0, index) + arrays.slice(values, index + 1, len(values) - index - 1)
end function

/// Writes u32 le for the minigui workflow.
/// @param buf buf value consumed by this operation.
/// @param off off value consumed by this operation.
/// @param value Value consumed or transformed by the operation.
function inline _writeU32LE(buf, off, value)
  buf[off] = value & 255
  buf[off + 1] = (value >> 8) & 255
  buf[off + 2] = (value >> 16) & 255
  buf[off + 3] = (value >> 24) & 255
  return buf
end function

/// Writes ptr le for the minigui workflow.
/// @param buf buf value consumed by this operation.
/// @param off off value consumed by this operation.
/// @param value Value consumed or transformed by the operation.
function inline _writePtrLE(buf, off, value)
  buf[off] = value & 255
  buf[off + 1] = (value >> 8) & 255
  buf[off + 2] = (value >> 16) & 255
  buf[off + 3] = (value >> 24) & 255
  buf[off + 4] = (value >> 32) & 255
  buf[off + 5] = (value >> 40) & 255
  buf[off + 6] = (value >> 48) & 255
  buf[off + 7] = (value >> 56) & 255
  return buf
end function

/// Reads i32 le for the minigui workflow.
/// @param buf buf value consumed by this operation.
/// @param off off value consumed by this operation.
function inline _readI32LE(buf, off)
  value = buf[off] | (buf[off + 1] << 8) | (buf[off + 2] << 16) | (buf[off + 3] << 24)
  return value
end function

/// Reads s32 le for the minigui workflow.
/// @param buf buf value consumed by this operation.
/// @param off off value consumed by this operation.
function inline _readS32LE(buf, off)
  value = _readI32LE(buf, off)
  if value >= 2147483648 then return value - 4294967296 end if
  return value
end function

/// Reads ptr le for the minigui workflow.
/// @param buf buf value consumed by this operation.
/// @param off off value consumed by this operation.
function inline _readPtrLE(buf, off)
  value = buf[off] | (buf[off + 1] << 8) | (buf[off + 2] << 16) | (buf[off + 3] << 24)
  value = value | (buf[off + 4] << 32) | (buf[off + 5] << 40) | (buf[off + 6] << 48) | (buf[off + 7] << 56)
  return value
end function

/// Performs the _asInt operation for the minigui module.
/// @param value Value consumed or transformed by the operation.
function _asInt(value)
  return _inputNumber("" + value)
end function

/// Joins text for the minigui workflow.
/// @param items Items consumed or updated by the operation.
/// @param separator separator value consumed by this operation.
function _joinText(items, separator)
  output = sb.StringBuilder.new()
  if len(items) > 0 then
    for i = 0 to len(items) - 1
      if i > 0 then output.appendString(separator) end if
      output.appendString(items[i])
    end for
  end if
  return output.toString()
end function

/// Converts a MiniLang UTF-8 string to a NUL-terminated UTF-16LE buffer.
/// @param text Text consumed by the operation.
function _utf16Z(text)
  if typeof(text) != "string" then text = "" end if
  required = MultiByteToWideCharSize(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, 0, 0)
  if required <= 0 then return bytes(2, 0) end if
  output = bytes(required * 2, 0)
  if MultiByteToWideCharBytes(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, output, required) <= 0 then return bytes(2, 0) end if
  return output
end function

/// Performs the _ord operation for the minigui module.
/// @param text Text consumed by the operation.
function _ord(text)
  b = bytes(text)
  if len(b) > 0 then return b[0] end if
  return 0
end function

/// Performs the _itemTextAt operation for the minigui module.
/// @param itemsText itemsText value consumed by this operation.
/// @param index Zero-based index of the affected item.
function _itemTextAt(itemsText, index)
  current = sb.StringBuilder.new()
  currentIndex = 0
  if len(itemsText) > 0 then
    for i = 0 to len(itemsText) - 1
      ch = itemsText[i]
      if ch == "\n" then
        if currentIndex == index then return current.toString() end if
        current.clear()
        currentIndex = currentIndex + 1
      else
        current.appendString(ch)
      end if
    end for
  end if
  if currentIndex == index then return current.toString() end if
  return ""
end function

/// Performs the _itemCount operation for the minigui module.
/// @param itemsText itemsText value consumed by this operation.
function _itemCount(itemsText)
  if itemsText == "" then return 0 end if
  count = 1
  for i = 0 to len(itemsText) - 1
    if itemsText[i] == "\n" then count = count + 1 end if
  end for
  return count
end function

/// Performs the _textContains operation for the minigui module.
/// @param text Text consumed by the operation.
/// @param needle needle value consumed by this operation.
function _textContains(text, needle)
  if needle == "" then return true end if
  if len(text) < len(needle) then return false end if
  limit = len(text) - len(needle)
  for i = 0 to limit
    found = true
    for j = 0 to len(needle) - 1
      if text[i + j] != needle[j] then found = false end if
    end for
    if found then return true end if
  end for
  return false
end function

/// Normalizes edit text for the minigui workflow.
/// @param text Text consumed by the operation.
function _normalizeEditText(text)
  output = sb.StringBuilder.withCapacity(len(text) + 16)
  prev = ""
  if len(text) > 0 then
    for i = 0 to len(text) - 1
      ch = text[i]
      if ch == "\n" and prev != "\r" then
        output.appendString("\r\n")
      else
        output.appendString(ch)
      end if
      prev = ch
    end for
  end if
  return output.toString()
end function

/// Returns window text maintained by the minigui module.
/// @param hwnd hwnd value consumed by this operation.
function _getWindowText(hwnd)
  if hwnd == 0 then return "" end if
  n = GetWindowTextLengthW(hwnd)
  if n < 0 then return "" end if
  buf = bytes((n + 2) * 2, 0)
  GetWindowTextW(hwnd, buf, n + 1)
  text = decode16Z(buf)
  if typeof(text) == "string" then return text end if
  return ""
end function

/// Performs the _defaultWndProc operation for the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param msg msg value consumed by this operation.
/// @param wParam wParam value consumed by this operation.
/// @param lParam lParam value consumed by this operation.
function _defaultWndProc(hwnd, msg, wParam, lParam)
  global _subclassHandles
  global _subclassOldProcs
  if len(_subclassHandles) > 0 then
    for i = 0 to len(_subclassHandles) - 1
      if _subclassHandles[i] == hwnd then
        oldProc = _subclassOldProcs[i]
        if oldProc != 0 then return CallWindowProcW(oldProc, hwnd, msg, wParam, lParam) end if
      end if
    end for
  end if
  global _oldWindowProcPtr
  if _oldWindowProcPtr != 0 then
    return CallWindowProcW(_oldWindowProcPtr, hwnd, msg, wParam, lParam)
  end if
  return DefWindowProcW(hwnd, msg, wParam, lParam)
end function

/// Performs the _appForWindow operation for the minigui module.
/// @param hwnd hwnd value consumed by this operation.
function _appForWindow(hwnd)
  raw = GetWindowLongPtrW(hwnd, GWLP_USERDATA)
  if raw == 0 then return void end if
  return nativeValueFromRaw(raw)
end function

/// @internal
function _tabPath(control, root)
  steps = []
  while control.parent is void == false
    if IsWindowEnabled(control.handle) == false or IsWindowVisible(control.handle) == false then return void end if
    tab = GetPropW(control.handle, "MiniGuiTabIndex")
    if tab == 0 then tab = 2147483648 end if
    steps = [[tab, control.nativeId]] + steps
    control = control.parent
  end while
  if control.handle != root or IsWindowEnabled(root) == false then return void end if
  return steps
end function

/// @internal
function _tabBefore(first, second)
  left = first[1]
  right = second[1]
  count = len(left)
  if count > len(right) then count = len(right) end if
  for i = 0 to count - 1
    if left[i][0] != right[i][0] then return left[i][0] < right[i][0] end if
    if left[i][1] != right[i][1] then return left[i][1] < right[i][1] end if
  end for
  return len(left) < len(right)
end function

/// @internal
function _moveTabFocus(app, hwnd, backwards)
  root = GetAncestor(hwnd, 2)
  if root == 0 then return false end if
  if app is void then app = _appForWindow(root) end if
  if app is void then return false end if
  candidates = list.List.new()
  for each control in app.controls
    if (GetWindowLongPtrW(control.handle, GWL_STYLE) & WS_TABSTOP) == 0 then continue end if
    path = _tabPath(control, root)
    if path is void then continue end if
    candidates.add([control.handle, path])
  end for
  if candidates.size == 0 then return false end if
  ordered = sorting.sortBy(candidates.toArray(), _tabBefore)
  targetIndex = 0
  if backwards then targetIndex = len(ordered) - 1 end if
  for i = 0 to len(ordered) - 1
    handle = ordered[i][0]
    if handle == hwnd or IsChild(handle, hwnd) then
      if backwards then targetIndex = (i + len(ordered) - 1) % len(ordered)
      else targetIndex = (i + 1) % len(ordered)
      end if
      break
    end if
  end for
  target = ordered[targetIndex][0]
  SetFocus(target)
  return GetFocus() == target or IsChild(target, GetFocus())
end function

/// @internal
function _dispatchWindowMessage(app, message)
  if _readI32LE(message, 8) == WM_KEYDOWN and _readPtrLE(message, 16) == VK_TAB then
    target = _readPtrLE(message, 0)
    if Events.isControlKind(app, target, "CodeEditor") == false and (GetKeyState(VK_CONTROL) & 32768) == 0 then
      if _moveTabFocus(app, target, (GetKeyState(VK_SHIFT) & 32768) != 0) then return true end if
    end if
  end if
  if _readI32LE(message, 8) == WM_KEYDOWN and _readPtrLE(message, 16) == VK_RETURN then
    // An editable combo owns a Win32 edit child which receives key messages.
    target = _readPtrLE(message, 0)
    if Events._submitComboEdit(app, target) then return true end if
  end if
  TranslateMessage(message)
  DispatchMessageW(message)
  return true
end function

/// Paints a keyboard-focusable native button with the link label appearance.
/// @internal
function _drawLinkLabel(app, item)
  data = bytes(56, 0)
  RtlMoveMemory(data, item, 56)
  hwnd = _readPtrLE(data, 24)
  control = Events.controlByHandle(app, hwnd)
  if control is void or control.kind != "LinkLabel" then return false end if
  state = _readI32LE(data, 16)
  hdc = _readPtrLE(data, 32)
  rect = bytes(16, 0)
  RtlMoveMemory(rect, item + 40, 16)
  saved = SaveDC(hdc)
  SetTextColor(hdc, GetSysColor(COLOR_HOTLIGHT))
  brush = Control.applyCtlColor(app, hwnd, hdc)
  if brush == 0 then brush = GetSysColorBrush(COLOR_BTNFACE) end if
  FillRect(hdc, rect, brush)
  SetBkMode(hdc, TRANSPARENT)
  if (state & ODS_DISABLED) != 0 then SetTextColor(hdc, GetSysColor(COLOR_GRAYTEXT)) end if
  font = SendMessageW(hwnd, WM_GETFONT, 0, 0)
  if font != 0 then SelectObject(hdc, font) end if
  textRect = bytes(16, 0)
  RtlMoveMemory(textRect, item + 40, 16)
  _writeU32LE(textRect, 0, _readI32LE(textRect, 0) + 2)
  _writeU32LE(textRect, 4, _readI32LE(textRect, 4) + 2)
  DrawTextW(hdc, _getWindowText(hwnd), -1, textRect, DT_NOPREFIX | DT_WORDBREAK)
  if (state & ODS_FOCUS) != 0 and (state & ODS_NOFOCUSRECT) == 0 then DrawFocusRect(hdc, rect) end if
  if saved != 0 then RestoreDC(hdc, saved) end if
  return true
end function

/// Draw the button face, focus indicator and caption using its palette.
/// @param app Owning MiniGui application.
/// @param item Native drawing record.
function _paintButton(app, item)
  data = bytes(56, 0)
  RtlMoveMemory(data, item, 56)
  hwnd = _readPtrLE(data, 24)
  control = Events.controlByHandle(app, hwnd)
  if control is void or control.buttonPalette is void then return false end if
  colors = control.buttonPalette
  state = _readI32LE(data, 16)
  hdc = _readPtrLE(data, 32)
  rect = bytes(16, 0)
  RtlMoveMemory(rect, item + 40, 16)
  screen = bytes(16, 0)
  point = bytes(8, 0)
  hover = false
  if GetCursorPos(point) and GetWindowRect(hwnd, screen) then
    x = _readI32LE(point, 0)
    y = _readI32LE(point, 4)
    hover = x >= _readI32LE(screen, 0) and x < _readI32LE(screen, 8) and y >= _readI32LE(screen, 4) and y < _readI32LE(screen, 12)
  end if
  bg = colors[1]
  if hover then bg = colors[2] end if
  if (state & 1) != 0 then bg = colors[3] end if
  border = colors[4]
  fg = colors[5]
  if (state & ODS_DISABLED) != 0 then
    bg = colors[6]
    border = colors[7]
    fg = colors[8]
  end if
  saved = SaveDC(hdc)
  page = CreateSolidBrush(colors[0])
  FillRect(hdc, rect, page)
  DeleteObject(page)
  brush = CreateSolidBrush(bg)
  pen = CreatePen(0, 1, border)
  oldBrush = SelectObject(hdc, brush)
  oldPen = SelectObject(hdc, pen)
  left = _readI32LE(rect, 0)
  top = _readI32LE(rect, 4)
  right = _readI32LE(rect, 8)
  bottom = _readI32LE(rect, 12)
  MiniGuiRoundRect(hdc, left, top, right, bottom, 10, 10)
  SelectObject(hdc, oldBrush)
  SelectObject(hdc, oldPen)
  DeleteObject(brush)
  DeleteObject(pen)
  font = SendMessageW(hwnd, WM_GETFONT, 0, 0)
  if font != 0 then SelectObject(hdc, font) end if
  SetBkMode(hdc, TRANSPARENT)
  SetTextColor(hdc, fg)
  DrawTextW(hdc, _getWindowText(hwnd), -1, rect, 1 | 4 | 32 | DT_NOPREFIX)
  if saved != 0 then RestoreDC(hdc, saved) end if
  return true
end function

/// Paint one drop-down item while retaining native navigation.
/// @param app Owning MiniGui application.
/// @param item Native drawing record.
function _paintComboItem(app, item)
  data = bytes(56, 0)
  RtlMoveMemory(data, item, 56)
  hwnd = _readPtrLE(data, 24)
  control = Events.controlByHandle(app, hwnd)
  if control is void or control.comboPalette is void then return false end if
  colors = control.comboPalette
  hdc = _readPtrLE(data, 32)
  rect = bytes(16, 0)
  RtlMoveMemory(rect, item + 40, 16)
  bg = colors[0]
  if (_readI32LE(data, 16) & 1) != 0 then bg = colors[2] end if
  brush = CreateSolidBrush(bg)
  FillRect(hdc, rect, brush)
  DeleteObject(brush)
  index = _readI32LE(data, 8)
  if index < 0 then index = SendMessageW(hwnd, CB_GETCURSEL, 0, 0) end if
  if index >= 0 then
    label = _itemTextAt(control.lastText, index)
    // itemID is an index in the native value list, including its closed view.
    size = SendMessageW(hwnd, CB_GETLBTEXTLEN, index, 0)
    if size >= 0 and size <= 4096 then
      buffer = bytes((size + 1) * 2, 0)
      SendMessageW(hwnd, CB_GETLBTEXT, index, nativeBytesPtr(buffer))
      label = decode16Z(buffer)
    end if
    if typeof(label) == "string" and label != "" then
      saved = SaveDC(hdc)
      font = SendMessageW(hwnd, WM_GETFONT, 0, 0)
      if font != 0 then SelectObject(hdc, font) end if
      _writeU32LE(rect, 0, _readI32LE(rect, 0) + 8)
      SetBkMode(hdc, TRANSPARENT)
      SetTextColor(hdc, colors[1])
      DrawTextW(hdc, label, -1, rect, 4 | 32 | DT_NOPREFIX)
      if saved != 0 then RestoreDC(hdc, saved) end if
    end if
  end if
  return true
end function

/// Paint the drop-down arrow using the control palette.
/// @param control Live control owned by the GUI thread.
function _paintComboArrow(control)
  hwnd = control.handle
  hdc = GetDC(hwnd)
  if hdc == 0 then return false end if
  rect = bytes(16, 0)
  GetClientRect(hwnd, rect)
  width = _readI32LE(rect, 8)
  height = _readI32LE(rect, 12)
  if width > 44 and height > 12 then
    colors = control.comboPalette
    _writeU32LE(rect, 0, width - 19)
    _writeU32LE(rect, 4, 1)
    _writeU32LE(rect, 8, width - 2)
    _writeU32LE(rect, 12, height - 1)
    brush = CreateSolidBrush(colors[0])
    FillRect(hdc, rect, brush)
    DeleteObject(brush)
    pen = CreatePen(0, 1, colors[3])
    old = SelectObject(hdc, pen)
    cx = width - 10
    cy = height div 2
    MiniGuiMoveTo(hdc, cx - 4, cy - 2, void)
    MiniGuiLineTo(hdc, cx, cy + 2)
    MiniGuiLineTo(hdc, cx + 4, cy - 2)
    SelectObject(hdc, old)
    DeleteObject(pen)
  end if
  ReleaseDC(hwnd, hdc)
  return true
end function

/// Performs the _miniGuiWndProc operation for the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param msg msg value consumed by this operation.
/// @param wParam wParam value consumed by this operation.
/// @param lParam lParam value consumed by this operation.
function _miniGuiWndProc(hwnd, msg, wParam, lParam)
  global _activeApp
  if msg == WM_DRAWITEM and lParam != 0 then
    appDraw = _activeApp
    if appDraw is void then appDraw = _appForWindow(hwnd) end if
    if appDraw is void == false then
      if _drawLinkLabel(appDraw, lParam) or _paintButton(appDraw, lParam) or _paintComboItem(appDraw, lParam) then return 1 end if
    end if
  end if
  if msg == 15 then // WM_PAINT
    combo = Events.controlByHandle(_activeApp, hwnd)
    if combo is not void and combo.comboPalette is not void then
      result = _defaultWndProc(hwnd, msg, wParam, lParam)
      _paintComboArrow(combo)
      return result
    end if
  end if
  if msg == 20 then // WM_ERASEBKGND
    brush = Control.applyCtlColor(_activeApp, hwnd, wParam)
    if brush != 0 then
      bounds = bytes(16, 0)
      GetClientRect(hwnd, bounds)
      FillRect(wParam, bounds, brush)
      return 1
    end if
  end if
  if msg == WM_MOUSEMOVE or msg == 675 then // WM_MOUSELEAVE
    control = Events.controlByHandle(_activeApp, hwnd)
    if control is not void and control.buttonPalette is not void then
      hover = msg == WM_MOUSEMOVE
      if hover != control.buttonHover then
        control.buttonHover = hover
        if hover then
          tracking = bytes(24, 0)
          _writeU32LE(tracking, 0, 24)
          _writeU32LE(tracking, 4, 2)
          _writePtrLE(tracking, 8, hwnd)
          TrackMouseEvent(tracking)
        end if
        RedrawWindow(hwnd, void, void, RDW_INVALIDATE)
      end if
    end if
  end if
  if msg == WM_CTLCOLOREDIT or msg == WM_CTLCOLORSTATIC or msg == WM_CTLCOLORBTN or msg == WM_CTLCOLORLISTBOX then
    appColor = _activeApp
    if appColor is void then appColor = _appForWindow(hwnd) end if
    if appColor is void == false then
      colorBrush = Control.applyCtlColor(appColor, lParam, wParam)
      if colorBrush != 0 then return colorBrush end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_LBUTTONDOWN or msg == WM_LBUTTONUP or msg == WM_KEYDOWN then
    appList = _activeApp
    if appList is void then appList = _appForWindow(hwnd) end if
    controlList = Events.controlByHandle(appList, hwnd)
    if controlList is void == false and (controlList.kind == "ListView" or controlList.kind == "DataGrid") then
      // Selecting a row can deselect the old row and select the new one in
      // distinct LVN_ITEMCHANGED messages. Deliver the final transition once.
      global _mutedSelectionHandle
      savedMute = _mutedSelectionHandle
      _mutedSelectionHandle = hwnd
      result = _defaultWndProc(hwnd, msg, wParam, lParam)
      _mutedSelectionHandle = savedMute
      if savedMute != hwnd then Events._dispatchListSelection(appList, controlList) end if
      return result
    end if
  end if

  if msg == WM_KEYDOWN then
    appKey = _activeApp
    if appKey is void then appKey = _appForWindow(hwnd) end if
    if appKey is void == false then
      if wParam == VK_TAB and Events.isControlKind(appKey, hwnd, "CodeEditor") == false and (GetKeyState(VK_CONTROL) & 32768) == 0 then
        if _moveTabFocus(appKey, hwnd, (GetKeyState(VK_SHIFT) & 32768) != 0) then return 0 end if
      end if
      if wParam == VK_RETURN then
        if Events.isControlKind(appKey, hwnd, "LinkLabel") then
          if (lParam & 1073741824) == 0 and GetFocus() == hwnd and IsWindowEnabled(hwnd) then
            SendMessageW(hwnd, BM_CLICK, 0, 0)
          end if
          return 0
        end if
        if Events.commitDataGridEdit(appKey, hwnd, false) then return 0 end if
        if Events._submitInput(appKey, hwnd) then return 0 end if
      end if
      if wParam == VK_ESCAPE then
        if Events.commitDataGridEdit(appKey, hwnd, true) then return 0 end if
      end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_CHAR and (wParam == 13 or wParam == 10) then
    appChar = _activeApp
    if appChar is void then appChar = _appForWindow(hwnd) end if
    if Events.isControlKind(appChar, hwnd, "LinkLabel") then return 0 end if
    if Events._inputForReturn(appChar, hwnd) is void == false then return 0 end if
  end if

  if msg == WM_SETFOCUS or msg == WM_KILLFOCUS then
    appFocus = _activeApp
    if appFocus is void then appFocus = _appForWindow(hwnd) end if
    if appFocus is void == false then
      if msg == WM_KILLFOCUS then
        if Events.commitDataGridEdit(appFocus, hwnd, false) then return 0 end if
      end if
      // Combo boxes report logical focus including their edit child via WM_COMMAND.
      if Events.isControlKind(appFocus, hwnd, "ComboBox") == false and Events.isControlKind(appFocus, hwnd, "EditableComboBox") == false then
        Events.dispatchFocusByHandle(appFocus, hwnd, msg == WM_SETFOCUS)
        if msg == WM_KILLFOCUS then Events._validateOnBlur(appFocus, hwnd) end if
      end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_LBUTTONDOWN then
    appDown = _activeApp
    if appDown is void then appDown = _appForWindow(hwnd) end if
    if appDown is void == false then
      if Events.beginSplitterDrag(appDown, hwnd, lParam & 65535, (lParam >> 16) & 65535) then
        return 0
      end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_MOUSEMOVE then
    appMove = _activeApp
    if appMove is void then appMove = _appForWindow(hwnd) end if
    if appMove is void == false then
      if Events.dragSplitter(appMove, hwnd, wParam, lParam & 65535, (lParam >> 16) & 65535) then
        return 0
      end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_LBUTTONDBLCLK then
    appDbl = _activeApp
    if appDbl is void then appDbl = _appForWindow(hwnd) end if
    if appDbl is void == false then
      if Events.beginDataGridEdit(appDbl, hwnd, lParam & 65535, (lParam >> 16) & 65535) then return 0 end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_LBUTTONUP then
    appClick = _activeApp
    if appClick is void then appClick = _appForWindow(hwnd) end if
    if appClick is void == false then
      if Events.endSplitterDrag(appClick, hwnd) then return 0 end if
      // BUTTON's native procedure releases mouse capture and emits BN_CLICKED.
      // Dispatching the click here swallowed WM_LBUTTONUP, leaving capture stuck.
      buttonControl = Events.controlByHandle(appClick, hwnd)
      if buttonControl is void == false then
        if buttonControl.kind == "Button" or buttonControl.kind == "LinkLabel" or buttonControl.kind == "CheckBox" or buttonControl.kind == "ToggleSwitch" or buttonControl.kind == "RadioButton" or buttonControl.kind == "FilePicker" or buttonControl.kind == "FolderPicker" or buttonControl.kind == "ColorPicker" then
          return _defaultWndProc(hwnd, msg, wParam, lParam)
        end if
      end if
      if Events.isControlKind(appClick, hwnd, "TabControl") then
        result = _defaultWndProc(hwnd, msg, wParam, lParam)
        tabClickX = lParam & 65535
        tabClickY = (lParam >> 16) & 65535
        Events.dispatchTabClickedByHandle(appClick, hwnd, tabClickX, tabClickY)
        return result
      end if
      clickX = lParam & 65535
      if Events.dispatchClickByHandle(appClick, hwnd, clickX) then
        return 0
      end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_RBUTTONUP then
    appContext = _activeApp
    if appContext is void then appContext = _appForWindow(hwnd) end if
    if appContext is void == false then
      contextX = lParam & 65535
      contextY = (lParam >> 16) & 65535
      if Events.dispatchContextMenu(appContext, hwnd, contextX, contextY) then return 0 end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_COMMAND then
    app = _activeApp
    if app is void then app = _appForWindow(hwnd) end if
    if app is void then return _defaultWndProc(hwnd, msg, wParam, lParam) end if
    code = (wParam >> 16) & 65535
    nativeId = wParam & 65535
    if Events.dispatchCommand(app, code, nativeId, lParam) then
      return 0
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_NOTIFY then
    appNotify = _activeApp
    if appNotify is void then appNotify = _appForWindow(hwnd) end if
    if appNotify is void then return _defaultWndProc(hwnd, msg, wParam, lParam) end if
    if lParam != 0 then
      notifyHeader = bytes(24, 0)
      RtlMoveMemory(notifyHeader, lParam, 24)
      hwndFrom = _readPtrLE(notifyHeader, 0)
      notifyCode = _readS32LE(notifyHeader, 16)
      if Events.dispatchNotify(appNotify, hwndFrom, wParam, notifyCode, lParam) then
        // MiniGui has already applied the configured spin step to the buddy.
        if notifyCode == UDN_DELTAPOS then return 1 end if
        return 0
      end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_HSCROLL or msg == WM_VSCROLL then
    appScroll = _activeApp
    if appScroll is void then appScroll = _appForWindow(hwnd) end if
    if appScroll is void then return _defaultWndProc(hwnd, msg, wParam, lParam) end if
    codeScroll = wParam & 65535
    posScroll = (wParam >> 16) & 65535
    if Events.dispatchScroll(appScroll, codeScroll, posScroll, lParam) then
      return 0
    end if
    if lParam == 0 then
      bar = SB_VERT
      if msg == WM_HSCROLL then bar = SB_HORZ end if
      if Events.dispatchScrollViewer(appScroll, hwnd, codeScroll, posScroll, bar) then
        return 0
      end if
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_MOUSEWHEEL or msg == WM_MOUSEHWHEEL then
    appWheel = _activeApp
    if appWheel is void then appWheel = _appForWindow(hwnd) end if
    if appWheel is void then return _defaultWndProc(hwnd, msg, wParam, lParam) end if
    wheelCode = SB_LINEDOWN
    wheelDelta = (wParam >> 16) & 65535
    if wheelDelta > 32767 then wheelDelta = wheelDelta - 65536 end if
    if wheelDelta > 0 then wheelCode = SB_LINEUP end if
    bar = -1
    if msg == WM_MOUSEHWHEEL then
      bar = SB_HORZ
      wheelCode = SB_LINEUP
      if wheelDelta > 0 then wheelCode = SB_LINEDOWN end if
    end if
    if Events.dispatchScrollViewer(appWheel, hwnd, wheelCode, 0, bar) then
      return 0
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_SIZE then
    appSize = _activeApp
    if appSize is void then appSize = _appForWindow(hwnd) end if
    if appSize is void == false then
      widthSize = _asInt(lParam & 65535)
      heightSize = _asInt((lParam >> 16) & 65535)
      winSize = Events.findWindowByHandle(appSize, hwnd)
      if winSize is void == false then
        Application.resizeWindow(appSize, winSize, widthSize, heightSize)
        return 0
      end if
    end if
    // Native child controls must handle WM_SIZE themselves, otherwise combo
    // arrows and slider tracks keep their original dimensions after MoveWindow.
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  if msg == WM_CLOSE then
    appClose = _activeApp
    if appClose is void then appClose = _appForWindow(hwnd) end if
    if appClose is void == false then
      win = Events.findWindowByHandle(appClose, hwnd)
      if Events.dispatchClose(appClose, win) then
        return 0
      end if
      if appClose.startupWindow == win then appClose.running = false end if
    end if
    DestroyWindow(hwnd)
    return 0
  end if

  if msg == WM_DESTROY then
    appDestroy = _activeApp
    if appDestroy is void then appDestroy = _appForWindow(hwnd) end if
    if appDestroy is void then return _defaultWndProc(hwnd, msg, wParam, lParam) end if
    destroyedWindow = Events.findWindowByHandle(appDestroy, hwnd)
    // Child controls use the same subclass procedure and also receive
    // WM_DESTROY. Only destruction of the startup window ends the app loop.
    if destroyedWindow is void then return _defaultWndProc(hwnd, msg, wParam, lParam) end if
    if appDestroy.startupWindow == destroyedWindow then
      appDestroy.running = false
      PostQuitMessage(0)
    end if
    return _defaultWndProc(hwnd, msg, wParam, lParam)
  end if

  return _defaultWndProc(hwnd, msg, wParam, lParam)
end function

/// Performs the _registerWindowClass operation for the minigui module.
function _registerWindowClass()
  global _windowClassRegistered
  global _windowClassNameBytes
  if _windowClassRegistered then return true end if

  cb = _ensureWindowProc()
  if cb == 0 then return false end if

  _windowClassNameBytes = _utf16Z("MiniGuiWindow")
  namePtr = nativeBytesPtr(_windowClassNameBytes)
  if namePtr == 0 then return false end if

  cls = bytes(72, 0)
  _writeU32LE(cls, 0, 8) // CS_DBLCLKS
  _writePtrLE(cls, 8, cb)
  _writeU32LE(cls, 16, 0)
  _writeU32LE(cls, 20, 0)
  _writePtrLE(cls, 24, GetModuleHandleW(void))
  _writePtrLE(cls, 32, 0)
  _writePtrLE(cls, 40, LoadCursorW(void, IDC_ARROW))
  _writePtrLE(cls, 48, COLOR_BTNFACE + 1)
  _writePtrLE(cls, 56, 0)
  _writePtrLE(cls, 64, namePtr)

  atom = RegisterClassW(cls)
  if atom != 0 or GetLastError() == ERROR_CLASS_ALREADY_EXISTS then
    _windowClassRegistered = true
  end if
  return _windowClassRegistered
end function

/// Ensures window proc is available to the minigui workflow.
function _ensureWindowProc()
  global _windowProcPtr
  if _windowProcPtr == 0 then
    _windowProcPtr = nativeCallback(_miniGuiWndProc, "wndproc")
  end if
  return _windowProcPtr
end function

/// Performs the _miniGuiTimerProc operation for the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param msg msg value consumed by this operation.
/// @param wParam wParam value consumed by this operation.
/// @param lParam lParam value consumed by this operation.
function _miniGuiTimerProc(hwnd, msg, wParam, lParam)
  global _activeApp
  if _activeApp is void == false then
    Application.pollResize(_activeApp)
  end if
  return 0
end function

/// Ensures timer proc is available to the minigui workflow.
function _ensureTimerProc()
  global _timerProcPtr
  if _timerProcPtr == 0 then
    _timerProcPtr = nativeCallback(_miniGuiTimerProc, "wndproc")
  end if
  return _timerProcPtr
end function

/// Performs the _installWindowProc operation for the minigui module.
/// @param hwnd hwnd value consumed by this operation.
function _installWindowProc(hwnd)
  cb = _ensureWindowProc()
  return _installSpecificWindowProc(hwnd, cb)
end function

/// Performs the _installSpecificWindowProc operation for the minigui module.
/// @param hwnd hwnd value consumed by this operation.
/// @param cb cb value consumed by this operation.
function _installSpecificWindowProc(hwnd, cb)
  global _oldWindowProcPtr
  global _subclassHandles
  global _subclassOldProcs
  if cb == 0 then return false end if
  oldProc = SetWindowLongPtrW(hwnd, GWLP_WNDPROC, cb)
  if oldProc != 0 and oldProc != cb then
    found = false
    if len(_subclassHandles) > 0 then
      for i = 0 to len(_subclassHandles) - 1
        if _subclassHandles[i] == hwnd then
          _subclassOldProcs[i] = oldProc
          found = true
        end if
      end for
    end if
    if found == false then
      _subclassHandles = _subclassHandles + [hwnd]
      _subclassOldProcs = _subclassOldProcs + [oldProc]
    end if
  end if
  return true
end function

/// Represents the event data used by the minigui module.
struct Event
  /// Stores the sender value associated with event.
  sender,
  /// Stores the event type value associated with event.
  eventType,
  /// Stores the old value value associated with event.
  oldValue,
  /// Stores the new value value associated with event.
  newValue,
  /// Stores the cancel value associated with event.
  cancel,
end struct

/// Represents the binding data used by the minigui module.
struct Binding
  /// Stores the control value associated with binding.
  control,
  /// Stores the callback value associated with binding.
  callback,
  /// Stores the context value associated with binding.
  context,
  /// Stores the event type value associated with binding.
  eventType,
end struct

/// Represents the native control data used by the minigui module.
struct NativeControl
  /// Stores the id value associated with native control.
  id,
  /// Stores the kind value associated with native control.
  kind,
  /// Stores the handle value associated with native control.
  handle,
  /// Stores the native id value associated with native control.
  nativeId,
  /// Stores the text value associated with native control.
  text,
  /// Stores the x value associated with native control.
  x,
  /// Stores the y value associated with native control.
  y,
  /// Stores the width value associated with native control.
  width,
  /// Stores the height value associated with native control.
  height,
  /// Stores the visible value associated with native control.
  visible,
  /// Stores the enabled value associated with native control.
  enabled,
  /// Stores the last text value associated with native control.
  lastText,
  /// Stores the last selection value associated with native control.
  lastSelection,
  /// Stores the scroll min value associated with native control.
  scrollMin,
  /// Stores the scroll max value associated with native control.
  scrollMax,
  /// Stores the scroll value value associated with native control.
  scrollValue,
  /// Stores the small step value associated with native control.
  smallStep,
  /// Stores the large step value associated with native control.
  largeStep,
  /// Stores the base x value associated with native control.
  baseX,
  /// Stores the base y value associated with native control.
  baseY,
  /// Stores the base width value associated with native control.
  baseWidth,
  /// Stores the base height value associated with native control.
  baseHeight,
  /// Stores the base client width value associated with native control.
  baseClientWidth,
  /// Stores the base client height value associated with native control.
  baseClientHeight,
  /// Stores the parent value associated with native control.
  parent,
  /// Stores the base parent width value associated with native control.
  baseParentWidth,
  /// Stores the base parent height value associated with native control.
  baseParentHeight,
  /// Stores the configured axes and current offsets of a scroll viewer.
  scrollViewer = void,
  /// Optional owner-drawn color scheme.
  buttonPalette = void,
  /// Whether the pointer is over the button.
  buttonHover = false,
  /// Optional colors for a custom-drawn drop-down list.
  comboPalette = void,
end struct

/// @internal
struct ScrollViewerState
  horizontal,
  vertical,
  x,
  y,
  maximumX,
  maximumY,
end struct

/// Represents the application state data used by the minigui module.
struct ApplicationState
  /// Stores the windows value associated with application state.
  windows,
  /// Stores the controls value associated with application state.
  controls,
  /// Stores the click bindings value associated with application state.
  clickBindings,
  /// Stores the text bindings value associated with application state.
  textBindings,
  /// Stores the selection bindings value associated with application state.
  selectionBindings,
  /// Stores the scroll bindings value associated with application state.
  scrollBindings,
  /// Stores the load bindings value associated with application state.
  loadBindings,
  /// Stores the close bindings value associated with application state.
  closeBindings,
  /// Stores the resize bindings value associated with application state.
  resizeBindings,
  /// Stores the focus bindings value associated with application state.
  focusBindings,
  /// Stores the blur bindings value associated with application state.
  blurBindings,
  /// Stores the submit and validation callbacks for input controls.
  inputBindings,
  /// Stores the startup window value associated with application state.
  startupWindow,
  /// Stores the next native id value associated with application state.
  nextNativeId,
  /// Stores the running value associated with application state.
  running,
  /// Centre dialogs on the owner's screen instead of the owner rectangle.
  centerDialogsOnScreen = false,
end struct

/// Represents the dialog window data used by the minigui module.
struct DialogWindow
  /// Stores the app value associated with dialog window.
  app,
  /// Stores the window value associated with dialog window.
  window,
  /// Stores the prompt label value associated with dialog window.
  promptLabel,
  /// Stores the input box value associated with dialog window.
  inputBox,
  /// Stores the ok button value associated with dialog window.
  okButton,
  /// Stores the cancel button value associated with dialog window.
  cancelButton,
  /// Stores the result value associated with dialog window.
  result,
  /// Stores the value value associated with dialog window.
  value,
end struct

/// Performs the _dialogInputOk operation for the minigui module.
/// @param context Context that carries state for the operation.
/// @param event event value consumed by this operation.
function _dialogInputOk(context, event)
  if context is void then return 0 end if
  context.result = "ok"
  if context.inputBox is void == false then context.value = Control.getText(context.inputBox) end if
  if context.window is void == false and context.window.handle is void == false then ShowWindow(context.window.handle, 0) end if
  return 0
end function

/// Performs the _dialogInputCancel operation for the minigui module.
/// @param context Context that carries state for the operation.
/// @param event event value consumed by this operation.
function _dialogInputCancel(context, event)
  if context is void then return 0 end if
  context.result = "cancel"
  if context.window is void == false and context.window.handle is void == false then ShowWindow(context.window.handle, 0) end if
  return 0
end function

/// Represents the application data used by the minigui module.
struct Application
  /// Creates application for the minigui application module.
  static function create()
    _ensureRuntimeState()
    return ApplicationState([], [], [], [], [], [], [], [], [], [], [], [], void, 1000, false)
  end function

  /// Adds window to the state managed by the minigui module.
  /// @param app Application instance operated on by this call.
  /// @param window window value consumed by this operation.
  static function addWindow(app, window)
    global _activeApp
    _activeApp = app
    app.windows = app.windows + [window]
    if app.startupWindow is void then
      app.startupWindow = window
    end if
    return window
  end function

  /// Adds control to the state managed by the minigui module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  static function addControl(app, control)
    app.controls = app.controls + [control]
    if control is void == false then
      if control.parent is void == false then
        if control.parent.kind == "TabControl" then
          Control.updateTabPages(app, control.parent)
        end if
        if control.parent.kind == "ScrollViewer" then
          Control.updateScrollViewer(app, control.parent)
        end if
      end if
    end if
    return control
  end function

  /// Updates startup window maintained by the minigui module.
  /// @param app Application instance operated on by this call.
  /// @param window window value consumed by this operation.
  static function setStartupWindow(app, window)
    app.startupWindow = window
    return window
  end function

  /// Choose monitor work-area centering for this application's dialogs.
  /// @param app Owning MiniGui application.
  /// @param enabled Enable work-area centering for subsequent dialogs.
  static function setCenterDialogsOnScreen(app, enabled)
    app.centerDialogsOnScreen = enabled
    return true
  end function

  /// Performs the windowProc operation for the minigui application module.
  /// @param hwnd hwnd value consumed by this operation.
  /// @param msg msg value consumed by this operation.
  /// @param wParam wParam value consumed by this operation.
  /// @param lParam lParam value consumed by this operation.
  static function windowProc(hwnd, msg, wParam, lParam)
    return _miniGuiWndProc(hwnd, msg, wParam, lParam)
  end function

  /// Performs the timerProc operation for the minigui application module.
  /// @param hwnd hwnd value consumed by this operation.
  /// @param msg msg value consumed by this operation.
  /// @param wParam wParam value consumed by this operation.
  /// @param lParam lParam value consumed by this operation.
  static function timerProc(hwnd, msg, wParam, lParam)
    return _miniGuiTimerProc(hwnd, msg, wParam, lParam)
  end function

  /// Performs the resizeWindow operation for the minigui application module.
  /// @param app Application instance operated on by this call.
  /// @param window window value consumed by this operation.
  /// @param clientWidth clientWidth value consumed by this operation.
  /// @param clientHeight clientHeight value consumed by this operation.
  static function resizeWindow(app, window, clientWidth, clientHeight)
    if app is void then return false end if
    if window is void then return false end if
    if clientWidth <= 0 or clientHeight <= 0 then return false end if
    if window.width == clientWidth and window.height == clientHeight then return false end if
    oldSize = [window.width, window.height]
    window.width = clientWidth
    window.height = clientHeight
    for each c in app.controls
      if c is void then continue end if
      if Control._rootControl(c) != window then continue end if
      resized = Control.layoutBounds(c, c.parent.width, c.parent.height, c.baseParentWidth, c.baseParentHeight)
      Control.moveCurrent(c, resized[0], resized[1], resized[2], resized[3])
    end for
    for each c in app.controls
      if c is void then continue end if
      if c.kind != "TabControl" and c.kind != "ScrollViewer" then continue end if
      if Control._rootControl(c) != window then continue end if
      if c.kind == "TabControl" then Control.updateTabPages(app, c)
      else Control.updateScrollViewer(app, c)
      end if
    end for
    Events.dispatchResize(app, window, oldSize, [clientWidth, clientHeight])
    RedrawWindow(window.handle, void, void, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW)
    return true
  end function

  /// Performs the pollResize operation for the minigui application module.
  /// @param app Application instance operated on by this call.
  static function pollResize(app)
    if app is void then return false end if
    if len(app.windows) == 0 then return false end if
    for widx = 0 to len(app.windows) - 1
      win = app.windows[widx]
      if win is void == false and win.handle is void == false then
        rect = bytes(16, 0)
        if GetClientRect(win.handle, rect) then
          left = _readI32LE(rect, 0)
          top = _readI32LE(rect, 4)
          right = _readI32LE(rect, 8)
          bottom = _readI32LE(rect, 12)
          cw = right - left
          ch = bottom - top
          if cw > 0 and ch > 0 then
            if cw != win.width or ch != win.height then
              Application.resizeWindow(app, win, cw, ch)
            end if
          end if
        end if
      end if
    end for
    return true
  end function

  /// Performs the syncDynamicControls operation for the minigui application module.
  /// @param app Application instance operated on by this call.
  static function syncDynamicControls(app)
    if app is void then return false end if
    if len(app.controls) == 0 then return false end if
    for i = 0 to len(app.controls) - 1
      c = app.controls[i]
      if c is void == false then
        if c.kind == "TabControl" then Control.updateTabPages(app, c) end if
        if c.kind == "ScrollViewer" then Control.updateScrollViewer(app, c) end if
      end if
    end for
    return true
  end function

  /// Performs the redrawAll operation for the minigui application module.
  /// @param app Application instance operated on by this call.
  static function redrawAll(app)
    if app is void then return false end if
    if len(app.controls) > 0 then
      for i = 0 to len(app.controls) - 1
        c = app.controls[i]
        if c is void == false then
          if c.handle is void == false then
            RedrawWindow(c.handle, void, void, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW)
          end if
        end if
      end for
    end if
    if len(app.windows) > 0 then
      for w = 0 to len(app.windows) - 1
        win = app.windows[w]
        if win is void == false then
          if win.handle is void == false then
            RedrawWindow(win.handle, void, void, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW)
          end if
        end if
      end for
    end if
    return true
  end function

  /// Runs run for the minigui workflow.
  /// @param app Application instance operated on by this call.
  static function run(app)
    global _activeApp
    if app is void then return 1 end if
    if app.startupWindow is void then return 0 end if
    if app.startupWindow.handle is void then return 2 end if

    _activeApp = app
    Application.syncDynamicControls(app)
    app.running = true
    msg = bytes(48, 0)

    while app.running and IsWindow(app.startupWindow.handle)
      rc = GetMessageW(msg, void, 0, 0)
      if rc <= 0 then
        app.running = false
      else
        _dispatchWindowMessage(app, msg)
      end if
    end while

    app.running = false
    _releaseRuntimeResources()
    return 0
  end function
  /// Processes native messages, optionally waiting for one.
  /// @param app app supplied by the caller.
  /// @param wait wait supplied by the caller.
  static function pump(app, wait)
    if app is void then return false end if
    msg = bytes(48, 0)
    if wait then
      rc = GetMessageW(msg, void, 0, 0)
      if rc < 0 then return error(700, "MiniGui GetMessageW failed") end if
      if rc == 0 then app.running = false; return false end if
    else
      if not PeekMessageW(msg, void, 0, 0, 1) then return false end if
      if _readI32LE(msg, 8) == WM_QUIT then app.running = false; return false end if
    end if
    return _dispatchWindowMessage(app, msg)
  end function

  /// Destroys application windows and releases runtime resources.
  /// @param app app supplied by the caller.
  static function dispose(app)
    for each window in app.windows
      if IsWindow(window.handle) then DestroyWindow(window.handle) end if
    end for
    app.running = false
    _releaseRuntimeResources()
    return true
  end function


end struct

/// Represents the window data used by the minigui module.
struct Window
  /// Find the application owning a top-level window.
  /// @param window Top-level MiniGui window.
  static function application(window)
    return _appForWindow(window.handle)
  end function

  /// Creates window for the minigui window module.
  /// @param app Application instance operated on by this call.
  /// @param id Stable identifier of the affected item.
  /// @param title Human-readable title presented to the user.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param clipChildren Exclude child rectangles when painting the window background.
  /// @param transient Use a borderless tool window that does not own application shutdown.
  /// @param x Requested window position on the horizontal axis.
  /// @param y Requested window position on the vertical axis.
  static function create(app, id, title, width, height, clipChildren = false, transient = false, x = 100, y = 100)
    if width <= 0 then width = 640 end if
    if height <= 0 then height = 400 end if
    useRegistered = _registerWindowClass()
    className = "MiniGuiWindow"
    if useRegistered == false then className = "#32770" end if
    style = WS_OVERLAPPEDWINDOW
    extendedStyle = 0
    if transient then
      style = 0x80000000 // WS_POPUP
      extendedStyle = 0x80 // WS_EX_TOOLWINDOW
    end if
    if clipChildren then style = style | WS_CLIPCHILDREN end if
    hwnd = CreateWindowExW(extendedStyle, className, title, style, x, y, width, height, void, void, void, void)
    if hwnd == 0 and useRegistered then
      hwnd = CreateWindowExW(extendedStyle, "#32770", title, style, x, y, width, height, void, void, void, void)
      useRegistered = false
    end if
    if hwnd != 0 then SetWindowLongPtrW(hwnd, GWLP_USERDATA, nativeRawValue(app)) end if
    if hwnd != 0 then _installWindowProc(hwnd) end if
    clientWidth = width
    clientHeight = height
    if hwnd != 0 then
      rect = bytes(16, 0)
      if GetClientRect(hwnd, rect) then
        clientWidth = _readI32LE(rect, 8) - _readI32LE(rect, 0)
        clientHeight = _readI32LE(rect, 12) - _readI32LE(rect, 4)
      end if
    end if
    if clientWidth <= 0 then clientWidth = width end if
    if clientHeight <= 0 then clientHeight = height end if
    win = NativeControl(id, "Window", hwnd, 0, title, x, y, clientWidth, clientHeight, true, true, title, -1, 0, 100, 0, 1, 10, x, y, clientWidth, clientHeight, clientWidth, clientHeight, void, clientWidth, clientHeight)
    Application.addWindow(app, win)
    if transient and app.startupWindow == win then app.startupWindow = void end if
    return win
  end function

  /// Center the window on the owner's monitor or the pointer monitor at startup.
  /// @param window Top-level MiniGui window.
  /// @param owner Reference window for ownership or positioning.
  static function centerOnScreen(window, owner = void)
    handle = 0
    if owner is not void then handle = owner.handle end if
    return _centerWindow(window.handle, handle, true)
  end function

  /// Performs the show operation for the minigui window module.
  /// @param window window value consumed by this operation.
  static function show(window)
    if window is void then return false end if
    if window.handle is void then return false end if
    global _activeApp
    if _activeApp is void == false then Application.syncDynamicControls(_activeApp) end if
    SetTimer(window.handle, 1, 100, _ensureTimerProc())
    ShowWindow(window.handle, SW_SHOW)
    UpdateWindow(window.handle)
    Events.dispatchLoad(window)
    if _activeApp is void == false then Application.redrawAll(_activeApp) end if
    return true
  end function

  /// Performs the installProc operation for the minigui window module.
  /// @param window window value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  static function installProc(window, callback)
    global _oldWindowProcPtr
    if window is void then return false end if
    if window.handle is void then return false end if
    if callback == 0 then return false end if
    previous = SetWindowLongPtrW(window.handle, GWLP_WNDPROC, callback)
    if previous == 0 then return false end if
    _oldWindowProcPtr = 0
    return true
  end function

  /// Starts resize timer for the minigui workflow.
  /// @param window window value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  static function startResizeTimer(window, callback)
    if window is void then return false end if
    if window.handle is void then return false end if
    return SetTimer(window.handle, 1, 100, callback) != 0
  end function

  /// Closes close owned by the minigui module.
  /// @param window window value consumed by this operation.
  static function close(window)
    if window is void then return false end if
    if window.handle is void then return false end if
    return DestroyWindow(window.handle)
  end function

  /// Test whether the native top-level window still exists.
  /// @param window Top-level MiniGui window.
  static function isOpen(window)
    return window is void == false and IsWindow(window.handle)
  end function


  /// Updates title maintained by the minigui module.
  /// @param window window value consumed by this operation.
  /// @param title Human-readable title presented to the user.
  static function setTitle(window, title)
    return Control.setText(window, title)
  end function

  /// Returns client width maintained by the minigui module.
  /// @param window window value consumed by this operation.
  static function getClientWidth(window)
    if window is void then return 0 end if
    if window.handle is void then return 0 end if
    rect = bytes(16, 0)
    if GetClientRect(window.handle, rect) == false then return window.width end if
    return _readI32LE(rect, 8) - _readI32LE(rect, 0)
  end function

  /// Returns client height maintained by the minigui module.
  /// @param window window value consumed by this operation.
  static function getClientHeight(window)
    if window is void then return 0 end if
    if window.handle is void then return 0 end if
    rect = bytes(16, 0)
    if GetClientRect(window.handle, rect) == false then return window.height end if
    return _readI32LE(rect, 12) - _readI32LE(rect, 4)
  end function
end struct

// Keep an owned popup in the work area even if the owner straddles the
// screen edge. If the popup is taller than the work area, show its top.
/// Clamp the centered origin to the usable monitor interval.
/// @param first Left or top coordinate of the reference rectangle.
/// @param last Right or bottom coordinate of the reference rectangle.
/// @param size Extent of the window being positioned.
/// @param workStart First usable coordinate on the monitor.
/// @param workEnd End of the monitor work area.
function _centerCoordinate(first, last, size, workStart, workEnd)
  position = first + (last - first - size) div 2
  if position < workStart or size >= workEnd - workStart then return workStart end if
  if position + size > workEnd then return workEnd - size end if
  return position
end function

// RECT coordinates are signed. A maximized window can start at (-8,-8)
// even on the primary monitor. Centre relative to the origin to avoid
// rounding in the wrong direction for monitors left of or above it.
/// Position an owned window within the monitor work area.
/// @param handle Native resource handle.
/// @param owner Reference window for ownership or positioning.
/// @param onScreen Use the monitor work area for centering.
function _centerWindow(handle, owner, onScreen)
  bounds = bytes(16, 0)
  if not GetWindowRect(handle, bounds) then return false end if
  width = _readS32LE(bounds, 8) - _readS32LE(bounds, 0)
  height = _readS32LE(bounds, 12) - _readS32LE(bounds, 4)
  anchor = bytes(16, 0)
  monitor = 0
  if owner != 0 and GetWindowRect(owner, anchor) then
    monitor = MonitorFromWindow(owner, 2)
  else
    onScreen = true
    if GetCursorPos(anchor) then
      _writeU32LE(anchor, 8, _readS32LE(anchor, 0) + 1)
      _writeU32LE(anchor, 12, _readS32LE(anchor, 4) + 1)
      monitor = MonitorFromRect(anchor, 2)
    end if
    if monitor == 0 then monitor = MonitorFromWindow(handle, 2) end if
  end if
  info = bytes(40, 0)
  _writeU32LE(info, 0, len(info))
  if monitor == 0 or not GetMonitorInfoW(monitor, info) then return false end if
  offset = 0
  if onScreen then
    anchor = info
    offset = 4 // MONITORINFO.rcMonitor
  end if
  x = _centerCoordinate(_readS32LE(anchor, offset), _readS32LE(anchor, offset + 8), width, _readS32LE(info, 20), _readS32LE(info, 28))
  y = _centerCoordinate(_readS32LE(anchor, offset + 4), _readS32LE(anchor, offset + 12), height, _readS32LE(info, 24), _readS32LE(info, 32))
  return SetWindowPos(handle, 0, x, y, 0, 0, 21) // NOSIZE | NOZORDER | NOACTIVATE
end function

// Explorer may pump timer messages before it restores the chooser's size.
// Wait for the first visible frame, then stop tracking user moves.
/// Reposition the chooser after its first visible frame.
/// @param handle Native resource handle.
/// @param msg Native message identifier.
/// @param timer Timer identifier.
/// @param tick Timer timestamp.
function _placeNativeDialog(handle, msg, timer, tick)
  if not IsWindowVisible(handle) then return 0 end if
  KillTimer(handle, timer)
  _centerWindow(handle, GetWindow(handle, 4), true)
  return 0
end function

// Native message boxes and file choosers calculate their own size. Wait for
// activation and limit the callback to system dialogs on this UI thread.
/// Handle dialog activation on the UI thread.
/// @param code Native error or hook status code.
/// @param handle Native resource handle.
/// @param detail Hook-specific event data.
function _centerNativeDialog(code, handle, detail)
  global _dialogTimerProc
  if code == 5 then // HCBT_ACTIVATE
    name = bytes(32, 0)
    if GetClassNameW(handle, name, 16) == 6 and decode16Z(name) == "#32770" and not IsWindowVisible(handle) then
      _centerWindow(handle, GetWindow(handle, 4), true) // GW_OWNER
      SetTimer(handle, 1296515920, 1, _dialogTimerProc)
    end if
  end if
  return CallNextHookEx(0, code, handle, detail)
end function

/// Install the temporary positioning hook for an owned system dialog.
/// @param app Owning MiniGui application.
function _beginNativeDialog(app)
  global _dialogHookProc
  global _dialogTimerProc
  if app is void or not app.centerDialogsOnScreen then return 0 end if
  if _dialogHookProc == 0 then
    _dialogHookProc = nativeCallback(_centerNativeDialog, "ptr(i32,ptr,ptr)")
    _dialogTimerProc = nativeCallback(_placeNativeDialog, "wndproc")
  end if
  return SetWindowsHookExW(5, _dialogHookProc, 0, GetCurrentThreadId()) // WH_CBT
end function

/// Remove the positioning hook after the native call returns.
/// @param hook Installed hook to release.
function _endNativeDialog(hook)
  if hook != 0 then UnhookWindowsHookEx(hook) end if
  return 0
end function

/// Dispatch input until the custom dialog closes.
/// @param dialog Custom dialog to operate on.
/// @param onIdle Optional callback run while no input is pending.
/// @param context Application state passed to callbacks.
/// @param initialFocus Control to focus on entry.
function _runCustomModal(dialog, onIdle, context, initialFocus)
  Window.show(dialog.window)
  if initialFocus is not void then Control.focus(initialFocus) end if
  msg = bytes(48, 0)
  while dialog.result == "" and Window.isOpen(dialog.window)
    received = false
    if typeof(onIdle) == "function" then
      received = PeekMessageW(msg, void, 0, 0, 1)
    else
      if GetMessageW(msg, void, 0, 0) <= 0 then break end if
      received = true
    end if
    if received then
      if _readI32LE(msg, 8) == WM_QUIT then break end if
      target = _readPtrLE(msg, 0)
      key = _readPtrLE(msg, 16)
      current = Events.controlByHandle(dialog.app, target)
      dropdown = current is not void and (current.kind == "ComboBox" or current.kind == "EditableComboBox") and SendMessageW(target, CB_GETDROPPEDSTATE, 0, 0) != 0
      if _readI32LE(msg, 8) == WM_KEYDOWN and not dropdown and (target == dialog.window.handle or IsChild(dialog.window.handle, target)) then
        if key == VK_ESCAPE then
          Dialog.close(dialog, "cancel")
          continue
        end if
        if key == VK_RETURN and dialog.okButton is not void and (current is void or current.kind != "Button") then
          SendMessageW(dialog.okButton.handle, BM_CLICK, 0, 0)
          continue
        end if
        if key == VK_RETURN and current is not void and current.kind == "Button" then
          SendMessageW(current.handle, BM_CLICK, 0, 0)
          continue
        end if
      end if
      _dispatchWindowMessage(dialog.app, msg)
      Application.pollResize(dialog.app)
    else
      onIdle(context)
      time.sleep(10)
    end if
  end while
  return 0
end function

/// Message boxes, file prompts, context menus and custom modal windows.
struct Dialog
  /// Open a menu at the pointer using records of ID, label and checked state. ID zero marks a separator. Dismissal returns zero.
  /// @param owner Reference window for ownership or positioning.
  /// @param items Array of [id, label, checked] entries.
  static function chooseMenu(owner, items)
    if not Window.isOpen(owner) or len(items) == 0 then return 0 end if
    menu = CreatePopupMenu()
    if menu == 0 then return 0 end if
    for each item in items
      flags = 0
      if item[0] == 0 then flags = 0x800 end if
      if item[2] then flags = flags | 8 end if
      AppendMenuW(menu, flags, item[0], item[1])
    end for
    point = bytes(8, 0)
    GetCursorPos(point)
    SetForegroundWindow(owner.handle)
    choice = TrackPopupMenuEx(menu, TPM_RIGHTBUTTON | TPM_RETURNCMD, _readI32LE(point, 0), _readI32LE(point, 4), owner.handle, void)
    DestroyMenu(menu)
    PostMessageW(owner.handle, 0, 0, 0)
    return choice
  end function

  /// Find the native parent for a dialog, allowing an unowned prompt.
  /// @param app Owning MiniGui application.
  static function _owner(app)
    if app is void then return void end if
    if app.startupWindow is void then return void end if
    return app.startupWindow.handle
  end function

  /// Performs the _buttonFlags operation for the minigui dialog module.
  /// @param buttons buttons value consumed by this operation.
  static function _buttonFlags(buttons)
    if buttons == "okCancel" then return MB_OKCANCEL end if
    if buttons == "yesNo" then return MB_YESNO end if
    if buttons == "yesNoCancel" then return MB_YESNOCANCEL end if
    if buttons == "retryCancel" then return MB_RETRYCANCEL end if
    if buttons == "abortRetryIgnore" then return MB_ABORTRETRYIGNORE end if
    return MB_OK
  end function

  /// Performs the _iconFlags operation for the minigui dialog module.
  /// @param icon icon value consumed by this operation.
  static function _iconFlags(icon)
    if icon == "info" or icon == "information" then return MB_ICONINFORMATION end if
    if icon == "warning" then return MB_ICONWARNING end if
    if icon == "error" then return MB_ICONERROR end if
    if icon == "question" then return MB_ICONQUESTION end if
    return 0
  end function

  /// Performs the resultName operation for the minigui dialog module.
  /// @param code code value consumed by this operation.
  static function resultName(code)
    if code == IDOK then return "ok" end if
    if code == IDCANCEL then return "cancel" end if
    if code == IDABORT then return "abort" end if
    if code == IDRETRY then return "retry" end if
    if code == IDIGNORE then return "ignore" end if
    if code == IDYES then return "yes" end if
    if code == IDNO then return "no" end if
    return "unknown"
  end function

  /// Display a modal message with the requested buttons and icon.
  /// @param app Owning MiniGui application.
  /// @param title Window or notification caption.
  /// @param message Diagnostic or dialog text.
  /// @param flags Native option bits.
  static function _message(app, title, message, flags)
    hook = _beginNativeDialog(app)
    defer _endNativeDialog(hook)
    return MessageBoxW(Dialog._owner(app), message, title, flags)
  end function

  /// Performs the showMessage operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  /// @param buttons buttons value consumed by this operation.
  /// @param icon icon value consumed by this operation.
  static function showMessage(app, title, message, buttons, icon)
    code = Dialog._message(app, title, message, Dialog._buttonFlags(buttons) | Dialog._iconFlags(icon))
    return Dialog.resultName(code)
  end function

  /// Performs the _filterBytes operation for the minigui dialog module.
  /// @param filter filter value consumed by this operation.
  static function _filterBytes(filter)
    raw = filter
    if raw == "" then raw = "All files (*.*)|*.*" end if
    // Convert first, then replace UTF-16 separator characters. Converting a
    // NUL-containing UTF-8 string through a -1 API length would truncate it.
    output = _utf16Z(raw + "|")
    for i = 0 to (len(output) / 2) - 1
      if output[i * 2] == 124 and output[i * 2 + 1] == 0 then
        output[i * 2] = 0
      end if
    end for
    return output
  end function

  /// Performs the _fileDialog operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param filter filter value consumed by this operation.
  /// @param saveDialog saveDialog value consumed by this operation.
  static function _fileDialog(app, title, filter, saveDialog)
    return Dialog.fileWithPath(app, title, filter, saveDialog, "", "")
  end function

  /// Offer an initial path and default save extension. Cancellation returns an empty string.
  /// @param app Owning MiniGui application.
  /// @param title Window or notification caption.
  /// @param filter Pipe-separated labels and patterns such as Text|*.txt.
  /// @param saveDialog Select save mode.
  /// @param initialPath Suggested directory or file name.
  /// @param extension Default suffix for a save name without an extension.
  static function fileWithPath(app, title, filter, saveDialog, initialPath, extension)
    fileBytes = bytes(65536, 0)
    initial = _utf16Z(initialPath)
    if len(initial) > len(fileBytes) then return error(700, "Initial file path is too long") end if
    for k = 0 to len(initial) - 1
      fileBytes[k] = initial[k]
    end for
    filterBytes = Dialog._filterBytes(filter)
    titleBytes = _utf16Z(title)
    extensionBytes = _utf16Z(extension)
    ofn = bytes(152, 0)
    _writeU32LE(ofn, 0, 152)
    _writePtrLE(ofn, 8, Dialog._owner(app))
    _writePtrLE(ofn, 24, nativeBytesPtr(filterBytes))
    _writeU32LE(ofn, 44, 1)
    _writePtrLE(ofn, 48, nativeBytesPtr(fileBytes))
    _writeU32LE(ofn, 56, 32768)
    _writePtrLE(ofn, 88, nativeBytesPtr(titleBytes))
    _writePtrLE(ofn, 104, nativeBytesPtr(extensionBytes))
    flags = OFN_EXPLORER | OFN_HIDEREADONLY | OFN_PATHMUSTEXIST | 8
    if saveDialog then
      flags = flags | OFN_OVERWRITEPROMPT
    else
      flags = flags | OFN_FILEMUSTEXIST
    end if
    _writeU32LE(ofn, 96, flags)
    hook = _beginNativeDialog(app)
    defer _endNativeDialog(hook)
    accepted = false
    if saveDialog then accepted = GetSaveFileNameW(ofn)
    else accepted = GetOpenFileNameW(ofn) end if
    if not accepted then
      code = CommDlgExtendedError()
      if code != 0 then return error(700, "MiniGui file dialog failed (" + str(code) + ")") end if
      return ""
    end if
    return decode16Z(fileBytes)
  end function

  /// Performs the _hexDigit operation for the minigui dialog module.
  /// @param value Value consumed or transformed by the operation.
  static function _hexDigit(value)
    digits = "0123456789ABCDEF"
    v = value & 15
    return digits[v]
  end function

  /// Performs the _hexByte operation for the minigui dialog module.
  /// @param value Value consumed or transformed by the operation.
  static function _hexByte(value)
    return Dialog._hexDigit(value >> 4) + Dialog._hexDigit(value)
  end function

  /// Performs the _hexValueAt operation for the minigui dialog module.
  /// @param text Text consumed by the operation.
  /// @param pos pos value consumed by this operation.
  static function _hexValueAt(text, pos)
    if pos >= len(text) then return 0 end if
    c = _ord(text[pos])
    if c >= 48 and c <= 57 then return c - 48 end if
    if c >= 65 and c <= 70 then return c - 55 end if
    if c >= 97 and c <= 102 then return c - 87 end if
    return 0
  end function

  /// Performs the _colorFromHex operation for the minigui dialog module.
  /// @param text Text consumed by the operation.
  static function _colorFromHex(text)
    if len(text) < 7 then return 0 end if
    r = (Dialog._hexValueAt(text, 1) << 4) | Dialog._hexValueAt(text, 2)
    g = (Dialog._hexValueAt(text, 3) << 4) | Dialog._hexValueAt(text, 4)
    b = (Dialog._hexValueAt(text, 5) << 4) | Dialog._hexValueAt(text, 6)
    return r | (g << 8) | (b << 16)
  end function

  /// Performs the _colorToHex operation for the minigui dialog module.
  /// @param color color value consumed by this operation.
  static function _colorToHex(color)
    r = color & 255
    g = (color >> 8) & 255
    b = (color >> 16) & 255
    return "#" + Dialog._hexByte(r) + Dialog._hexByte(g) + Dialog._hexByte(b)
  end function

  /// Performs the showInfo operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function showInfo(app, title, message)
    return Dialog._message(app, title, message, MB_OK | MB_ICONINFORMATION)
  end function

  /// Performs the info operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function info(app, title, message)
    return Dialog.showMessage(app, title, message, "ok", "info")
  end function

  /// Performs the showWarning operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function showWarning(app, title, message)
    return Dialog._message(app, title, message, MB_OK | MB_ICONWARNING)
  end function

  /// Performs the warning operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function warning(app, title, message)
    return Dialog.showMessage(app, title, message, "ok", "warning")
  end function

  /// Performs the showError operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function showError(app, title, message)
    return Dialog._message(app, title, message, MB_OK | MB_ICONERROR)
  end function

  /// Performs the errorMessage operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function errorMessage(app, title, message)
    return Dialog.showMessage(app, title, message, "ok", "error")
  end function

  /// Performs the confirm operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function confirm(app, title, message)
    return Dialog._message(app, title, message, MB_OKCANCEL | MB_ICONQUESTION) == IDOK
  end function

  /// Performs the question operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function question(app, title, message)
    return Dialog.showMessage(app, title, message, "yesNo", "question")
  end function

  /// Performs the yesNo operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function yesNo(app, title, message)
    return Dialog.showMessage(app, title, message, "yesNo", "question")
  end function

  /// Performs the yesNoCancel operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function yesNoCancel(app, title, message)
    return Dialog.showMessage(app, title, message, "yesNoCancel", "question")
  end function

  /// Performs the retryCancel operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function retryCancel(app, title, message)
    return Dialog.showMessage(app, title, message, "retryCancel", "warning")
  end function

  /// Performs the abortRetryIgnore operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param message Human-readable message associated with the operation.
  static function abortRetryIgnore(app, title, message)
    return Dialog.showMessage(app, title, message, "abortRetryIgnore", "warning")
  end function

  /// Allocate a custom dialog window for application-defined content.
  /// @param app Owning MiniGui application.
  /// @param id Stable identifier used for lookup.
  /// @param title Window or notification caption.
  /// @param width Horizontal extent in pixels.
  /// @param height Vertical extent in pixels.
  /// @param clientArea Interpret dimensions as the desired client size.
  /// @param borderless Suppress the standard caption and border.
  static function createCustom(app, id, title, width, height, clientArea = false, borderless = false)
    if clientArea and not borderless then
      bounds = bytes(16, 0)
      _writeU32LE(bounds, 8, width)
      _writeU32LE(bounds, 12, height)
      if AdjustWindowRectEx(bounds, WS_OVERLAPPEDWINDOW, false, 0) then
        width = _readS32LE(bounds, 8) - _readS32LE(bounds, 0)
        height = _readS32LE(bounds, 12) - _readS32LE(bounds, 4)
      end if
    end if
    win = Window.create(app, id, title, width, height, true, borderless)
    return DialogWindow(app, win, void, void, void, void, "", "")
  end function

  /// Closes close owned by the minigui module.
  /// @param dialog dialog value consumed by this operation.
  /// @param result Result object populated or inspected by the operation.
  static function close(dialog, result)
    if dialog is void then return false end if
    dialog.result = result
    if dialog.window is void == false and dialog.window.handle is void == false then
      ShowWindow(dialog.window.handle, 0)
      return true
    end if
    return false
  end function

  /// Returns result maintained by the minigui module.
  /// @param dialog dialog value consumed by this operation.
  static function getResult(dialog)
    if dialog is void then return "" end if
    return dialog.result
  end function

  /// Returns value maintained by the minigui module.
  /// @param dialog dialog value consumed by this operation.
  static function getValue(dialog)
    if dialog is void then return "" end if
    if dialog.inputBox is void == false then dialog.value = Control.getText(dialog.inputBox) end if
    return dialog.value
  end function

  /// Updates value maintained by the minigui module.
  /// @param dialog dialog value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  static function setValue(dialog, value)
    if dialog is void then return false end if
    dialog.value = value
    if dialog.inputBox is void == false then return Control.setText(dialog.inputBox, value) end if
    return true
  end function

  /// Assign the action invoked when Enter activates the dialog default.
  /// @param dialog Custom dialog to operate on.
  /// @param button Action invoked by the default command.
  static function setDefault(dialog, button)
    dialog.okButton = button
    return true
  end function

  /// Release the custom window, child controls and bindings.
  /// @param dialog Custom dialog to operate on.
  static function disposeCustom(dialog)
    for each control in dialog.app.controls
      if control.parent == dialog.window then Control.destroyTree(dialog.app, control) end if
    end for
    kept = []
    for each window in dialog.app.windows
      if window != dialog.window then kept = kept + [window] end if
    end for
    dialog.app.windows = kept
    handle = dialog.window.handle
    Window.close(dialog.window)
    _forgetChildHandle(handle)
    dialog.window.handle = 0
    return true
  end function

  /// Dispatch input until the dialog closes. Returns the result string, cancel for no selection, or the handler error.
  /// @param dialog Custom dialog to operate on.
  /// @param owner Optional owner window, defaulting to the startup window.
  /// @param onIdle Optional callback run while no input is pending.
  /// @param context Application state passed to callbacks.
  /// @param initialFocus Control to focus on entry.
  static function showModal(dialog, owner = void, onIdle = void, context = void, initialFocus = void)
    if dialog is void or not Window.isOpen(dialog.window) then return "cancel" end if
    dialog.result = ""
    if owner is void then owner = dialog.app.startupWindow end if
    if owner != dialog.window and Window.isOpen(owner) then
      SetWindowLongPtrW(dialog.window.handle, -8, owner.handle) // GWLP_HWNDPARENT
      _centerWindow(dialog.window.handle, owner.handle, dialog.app.centerDialogsOnScreen)
    else if dialog.app.centerDialogsOnScreen then
      _centerWindow(dialog.window.handle, 0, true)
    end if
    disabled = []
    previousFocus = GetFocus()
    for each window in dialog.app.windows
      if window != dialog.window and IsWindowEnabled(window.handle) then
        EnableWindow(window.handle, false)
        disabled = disabled + [window.handle]
      end if
    end for
    outcome = try(_runCustomModal(dialog, onIdle, context, initialFocus))
    if typeof(outcome) == "error" then Dialog.close(dialog, "cancel") end if
    for each handle in disabled
      if IsWindow(handle) then EnableWindow(handle, true) end if
    end for
    if IsWindow(previousFocus) then SetFocus(previousFocus) end if
    if typeof(outcome) == "error" then return outcome end if
    if dialog.result == "" then return "cancel" end if
    return dialog.result
  end function

  /// Creates input for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param id Stable identifier of the affected item.
  /// @param title Human-readable title presented to the user.
  /// @param prompt prompt value consumed by this operation.
  /// @param defaultValue defaultValue value consumed by this operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  static function createInput(app, id, title, prompt, defaultValue, width)
    if width <= 0 then width = 420 end if
    win = Window.create(app, id, title, width, 160)
    label = Label.create(app, win, id + "_prompt", prompt, 14, 14, width - 42, 24)
    input = TextBox.create(app, win, id + "_input", defaultValue, 14, 44, width - 42, 26)
    ok = Button.create(app, win, id + "_ok", "OK", width - 194, 88, 80, 28)
    cancel = Button.create(app, win, id + "_cancel", "Cancel", width - 106, 88, 80, 28)
    dialog = DialogWindow(app, win, label, input, ok, cancel, "", defaultValue)
    Events.bindClick(app, ok, _dialogInputOk, dialog)
    Events.bindClick(app, cancel, _dialogInputCancel, dialog)
    return dialog
  end function

  /// Performs the showInput operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param prompt prompt value consumed by this operation.
  /// @param defaultValue defaultValue value consumed by this operation.
  static function showInput(app, title, prompt, defaultValue)
    dialog = Dialog.createInput(app, "__inputDialog", title, prompt, defaultValue, 420)
    result = Dialog.showModal(dialog)
    if result == "ok" then return Dialog.getValue(dialog) end if
    return ""
  end function

  /// Performs the pickOpenFile operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param filter filter value consumed by this operation.
  static function pickOpenFile(app, title, filter)
    return Dialog._fileDialog(app, title, filter, false)
  end function

  /// Performs the pickSaveFile operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param filter filter value consumed by this operation.
  static function pickSaveFile(app, title, filter)
    return Dialog._fileDialog(app, title, filter, true)
  end function

  /// Performs the pickFolder operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  static function pickFolder(app, title)
    pathBytes = bytes(4096, 0)
    titleBytes = _utf16Z(title)
    displayName = bytes(520, 0)
    bi = bytes(64, 0)
    _writePtrLE(bi, 0, Dialog._owner(app))
    _writePtrLE(bi, 16, nativeBytesPtr(displayName))
    _writePtrLE(bi, 24, nativeBytesPtr(titleBytes))
    _writeU32LE(bi, 32, BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE)
    itemList = SHBrowseForFolderW(bi)
    if itemList == 0 then return "" end if
    ok = SHGetPathFromIDListW(itemList, pathBytes)
    CoTaskMemFree(itemList)
    if ok == false then return "" end if
    return decode16Z(pathBytes)
  end function

  /// Performs the pickColor operation for the minigui dialog module.
  /// @param app Application instance operated on by this call.
  /// @param title Human-readable title presented to the user.
  /// @param fallback Value returned when no explicit result is available.
  static function pickColor(app, title, fallback)
    customColors = bytes(64, 0)
    cc = bytes(72, 0)
    _writeU32LE(cc, 0, 72)
    _writePtrLE(cc, 8, Dialog._owner(app))
    _writeU32LE(cc, 24, Dialog._colorFromHex(fallback))
    _writePtrLE(cc, 32, nativeBytesPtr(customColors))
    _writeU32LE(cc, 40, CC_RGBINIT | CC_FULLOPEN)
    if ChooseColorW(cc) == false then return fallback end if
    return Dialog._colorToHex(_readI32LE(cc, 24))
  end function
end struct

/// Represents the label data used by the minigui module.
struct Label
  /// Creates label for the minigui label module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    hwnd = CreateWindowExW(0, "STATIC", text, WS_CHILD | WS_VISIBLE | SS_LEFT, x, y, width, height, parent.handle, void, void, void)
    c = NativeControl(id, "Label", hwnd, 0, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the button data used by the minigui module.
struct Button
  /// Creates button for the minigui button module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "Button", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the text box data used by the minigui module.
struct TextBox
  /// Creates text box for the minigui text box module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL
    hwnd = CreateWindowExW(0, "EDIT", text, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "TextBox", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the file picker data used by the minigui module.
struct FilePicker
  /// Creates file picker for the minigui file picker module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param title Human-readable title presented to the user.
  /// @param filter filter value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, title, filter)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    label = text
    if label == "" then label = "Browse..." end if
    hwnd = CreateWindowExW(0, "BUTTON", label, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "FilePicker", hwnd, nid, label, x, y, width, height, true, true, title + "\n" + filter, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the folder picker data used by the minigui module.
struct FolderPicker
  /// Creates folder picker for the minigui folder picker module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param title Human-readable title presented to the user.
  static function create(app, parent, id, text, x, y, width, height, title)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    label = text
    if label == "" then label = "Browse..." end if
    hwnd = CreateWindowExW(0, "BUTTON", label, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "FolderPicker", hwnd, nid, label, x, y, width, height, true, true, title, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the color picker data used by the minigui module.
struct ColorPicker
  /// Creates color picker for the minigui color picker module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param title Human-readable title presented to the user.
  /// @param value Value consumed or transformed by the operation.
  static function create(app, parent, id, text, x, y, width, height, title, value)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    label = text
    if label == "" then label = "Choose color" end if
    hwnd = CreateWindowExW(0, "BUTTON", label, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "ColorPicker", hwnd, nid, label, x, y, width, height, true, true, title + "\n" + value, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the search box data used by the minigui module.
struct SearchBox
  /// Creates search box for the minigui search box module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL
    hwnd = CreateWindowExW(0, "EDIT", text, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "SearchBox", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the text area data used by the minigui module.
struct TextArea
  /// Creates text area for the minigui text area module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN
    startText = _normalizeEditText(text)
    hwnd = CreateWindowExW(0, "EDIT", startText, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "TextArea", hwnd, nid, startText, x, y, width, height, true, true, startText, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the password box data used by the minigui module.
struct PasswordBox
  /// Creates password box for the minigui password box module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL | ES_PASSWORD
    hwnd = CreateWindowExW(0, "EDIT", text, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "PasswordBox", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the number box data used by the minigui module.
struct NumberBox
  /// Creates number box for the minigui number box module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param minimum minimum value consumed by this operation.
  /// @param maximum maximum value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  /// @param step step value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, minimum, maximum, value, step)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER
    startText = text
    if startText == "" then startText = "" + value end if
    hwnd = CreateWindowExW(0, "EDIT", startText, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "NumberBox", hwnd, nid, startText, x, y, width, height, true, true, startText, -1, minimum, maximum, value, step, step, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the spin box data used by the minigui module.
struct SpinBox
  /// Creates spin box for the minigui spin box module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param minimum minimum value consumed by this operation.
  /// @param maximum maximum value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  /// @param step step value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, minimum, maximum, value, step)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    upDownId = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER
    startText = text
    if startText == "" then startText = "" + value end if
    hwnd = CreateWindowExW(0, "EDIT", startText, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    upDown = CreateWindowExW(0, "msctls_updown32", "", WS_CHILD | WS_VISIBLE | UDS_SETBUDDYINT | UDS_ALIGNRIGHT | UDS_ARROWKEYS | UDS_NOTHOUSANDS, x + width - 18, y, 18, height, parent.handle, upDownId, void, void)
    if upDown != 0 then
      SendMessageW(upDown, UDM_SETBUDDY, hwnd, 0)
      SendMessageW(upDown, UDM_SETRANGE32, minimum, maximum)
      SendMessageW(upDown, UDM_SETPOS32, 0, value)
    end if
    c = NativeControl(id, "SpinBox", hwnd, nid, startText, x, y, width, height, true, true, startText, -1, minimum, maximum, value, step, step, x, y, width, height, upDownId, upDown, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the check box data used by the minigui module.
struct CheckBox
  /// Creates check box for the minigui check box module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param checked checked value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, checked)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    if checked then SendMessageW(hwnd, BM_SETCHECK, BST_CHECKED, 0) end if
    c = NativeControl(id, "CheckBox", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the toggle switch data used by the minigui module.
struct ToggleSwitch
  /// Creates toggle switch for the minigui toggle switch module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param checked checked value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, checked)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    if checked then SendMessageW(hwnd, BM_SETCHECK, BST_CHECKED, 0) end if
    c = NativeControl(id, "ToggleSwitch", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the radio button data used by the minigui module.
struct RadioButton
  /// Creates radio button for the minigui radio button module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param checked checked value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, checked)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTORADIOBUTTON, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "RadioButton", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Application.addControl(app, c)
    Control.setChecked(c, checked)
    return c
  end function
end struct

/// Represents the image data used by the minigui module.
struct Image
  /// Creates image for the minigui image module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param source source value consumed by this operation.
  /// @param stretch stretch value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, source, stretch)
    label = text
    if label == "" then label = source end if
    control = _advancedCreate(app, parent, id, "Image", label, x, y, width, height)
    if typeof(control) == "error" then return control end if
    mx_property(control.handle, "imageStretch", "", _imageStretchMode(stretch))
    if source != "" then Control.setImageSource(control, source) end if
    return control
  end function
end struct

/// Represents the separator data used by the minigui module.
struct Separator
  /// Creates separator for the minigui separator module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param orientation orientation value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, orientation)
    style = WS_CHILD | WS_VISIBLE | SS_ETCHEDHORZ
    if orientation == "vertical" then style = WS_CHILD | WS_VISIBLE | SS_ETCHEDVERT end if
    hwnd = CreateWindowExW(0, "STATIC", text, style, x, y, width, height, parent.handle, void, void, void)
    c = NativeControl(id, "Separator", hwnd, 0, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the splitter data used by the minigui module.
struct Splitter
  /// Creates splitter for the minigui splitter module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param orientation orientation value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, orientation)
    return Splitter.createPane(app, parent, id, text, x, y, width, height, orientation, "", "")
  end function

  /// Creates pane for the minigui splitter module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param orientation orientation value consumed by this operation.
  /// @param targetBefore targetBefore value consumed by this operation.
  /// @param targetAfter targetAfter value consumed by this operation.
  static function createPane(app, parent, id, text, x, y, width, height, orientation, targetBefore, targetAfter)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | SS_ETCHEDHORZ
    if orientation == "vertical" then style = WS_CHILD | WS_VISIBLE | SS_ETCHEDVERT end if
    hwnd = CreateWindowExW(0, "STATIC", text, style | SS_NOTIFY, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    meta = orientation + "\n" + targetBefore + "\n" + targetAfter
    c = NativeControl(id, "Splitter", hwnd, nid, text, x, y, width, height, true, true, meta, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the link label data used by the minigui module.
struct LinkLabel
  /// Creates link label for the minigui link label module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param url url value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, url)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    label = text
    if label == "" then label = url end if
    hwnd = CreateWindowExW(0, "BUTTON", label, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "LinkLabel", hwnd, nid, label, x, y, width, height, true, true, label, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the panel data used by the minigui module.
struct Panel
  /// Creates panel for the minigui panel module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(WS_EX_CONTROLPARENT, "STATIC", text, WS_CHILD | WS_VISIBLE, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "Panel", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function

  /// Creates tab page for the minigui panel module.
  /// @param app Application instance operated on by this call.
  /// @param tabControl tabControl value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function createTabPage(app, tabControl, id, text, x, y, width, height)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    nativeParent = tabControl
    nativeX = x
    nativeY = y
    if tabControl is void == false then
      if tabControl.parent is void == false then
        nativeParent = tabControl.parent
        nativeX = tabControl.x + x
        nativeY = tabControl.y + y
      end if
    end if
    hwnd = CreateWindowExW(0, "STATIC", text, WS_CHILD | WS_VISIBLE, nativeX, nativeY, width, height, nativeParent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    pageIndex = TabControl._nextPageIndex(app, tabControl)
    c = NativeControl(id, "TabPage", hwnd, nid, text, x, y, width, height, true, true, text, pageIndex, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, tabControl, tabControl.width, tabControl.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the scroll viewer data used by the minigui module.
struct ScrollViewer
  /// Creates scroll viewer for the minigui scroll viewer module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param horizontalScroll horizontalScroll value consumed by this operation.
  /// @param verticalScroll verticalScroll value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, horizontalScroll, verticalScroll)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_BORDER
    if horizontalScroll then style = style | WS_HSCROLL end if
    if verticalScroll then style = style | WS_VSCROLL end if
    hwnd = CreateWindowExW(0, "STATIC", text, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "ScrollViewer", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    c.scrollViewer = ScrollViewerState(horizontalScroll, verticalScroll, 0, 0, 0, 0)
    Control.updateScrollViewer(app, c)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the group box data used by the minigui module.
struct GroupBox
  /// Creates group box for the minigui group box module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "BUTTON", text, WS_CHILD | WS_VISIBLE | BS_GROUPBOX, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "GroupBox", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the scroll bar data used by the minigui module.
struct ScrollBar
  /// Creates scroll bar for the minigui scroll bar module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param orientation orientation value consumed by this operation.
  /// @param minimum minimum value consumed by this operation.
  /// @param maximum maximum value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  /// @param smallStep smallStep value consumed by this operation.
  /// @param largeStep largeStep value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, orientation, minimum, maximum, value, smallStep, largeStep)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | SBS_VERT
    if orientation == "horizontal" then style = WS_CHILD | WS_VISIBLE | SBS_HORZ end if
    hwnd = CreateWindowExW(0, "SCROLLBAR", text, style | WS_TABSTOP, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "ScrollBar", hwnd, nid, text, x, y, width, height, true, true, text, -1, minimum, maximum, value, smallStep, largeStep, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Control.setScrollRange(c, minimum, maximum)
    Control.setScrollSteps(c, smallStep, largeStep)
    Control.setScrollValue(c, value)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the slider data used by the minigui module.
struct Slider
  /// Creates slider for the minigui slider module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param orientation orientation value consumed by this operation.
  /// @param minimum minimum value consumed by this operation.
  /// @param maximum maximum value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  /// @param smallStep smallStep value consumed by this operation.
  /// @param largeStep largeStep value consumed by this operation.
  static function create(app, parent, id, text, x, y, width, height, orientation, minimum, maximum, value, smallStep, largeStep)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | TBS_AUTOTICKS
    if orientation == "vertical" then style = WS_CHILD | WS_VISIBLE | TBS_AUTOTICKS | TBS_VERT end if
    hwnd = CreateWindowExW(0, "msctls_trackbar32", text, style | WS_TABSTOP, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "Slider", hwnd, nid, text, x, y, width, height, true, true, text, -1, minimum, maximum, value, smallStep, largeStep, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Control.setScrollRange(c, minimum, maximum)
    Control.setScrollSteps(c, smallStep, largeStep)
    Control.setScrollValue(c, value)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the progress bar data used by the minigui module.
struct ProgressBar
  /// Creates progress bar for the minigui progress bar module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param minimum minimum value consumed by this operation.
  /// @param maximum maximum value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  static function create(app, parent, id, text, x, y, width, height, minimum, maximum, value)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "msctls_progress32", text, WS_CHILD | WS_VISIBLE, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "ProgressBar", hwnd, nid, text, x, y, width, height, true, true, text, -1, minimum, maximum, value, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Control.setValueRange(c, minimum, maximum)
    Control.setValue(c, value)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the tab control data used by the minigui module.
struct TabControl
  /// Creates tab control for the minigui tab control module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param items Items consumed or updated by the operation.
  /// @param selectedIndex Zero-based index of selected.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "SysTabControl32", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "TabControl", hwnd, nid, text, x, y, width, height, true, true, text, selectedIndex, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    if len(items) > 0 then
      for i = 0 to len(items) - 1
        TabControl.addTab(c, i, items[i])
      end for
    end if
    if selectedIndex >= 0 and selectedIndex < len(items) then
      SendMessageW(hwnd, TCM_SETCURSEL, selectedIndex, 0)
    end if
    c.lastSelection = Control.getSelectedIndex(c)
    return Application.addControl(app, c)
  end function

  /// Adds tab to the state managed by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param index Zero-based index of the affected item.
  /// @param text Text consumed by the operation.
  static function addTab(control, index, text)
    if control is void then return false end if
    if control.handle is void or control.kind != "TabControl" or index < 0 then return false end if
    count = SendMessageW(control.handle, TCM_GETITEMCOUNT, 0, 0)
    if index > count then index = count end if
    selected = Control.getSelectedIndex(control)
    textBytes = _utf16Z(text)
    item = bytes(40, 0)
    _writeU32LE(item, 0, TCIF_TEXT)
    _writePtrLE(item, 16, nativeBytesPtr(textBytes))
    _writeU32LE(item, 24, len(text))
    inserted = SendMessageW(control.handle, TCM_INSERTITEMW, index, nativeBytesPtr(item))
    if inserted < 0 then return false end if
    if selected >= inserted then SendMessageW(control.handle, TCM_SETCURSEL, selected + 1, 0) end if
    control.lastSelection = Control.getSelectedIndex(control)
    global _activeApp
    if _activeApp is void == false then
      hasPages = false
      for each child in _activeApp.controls
        if child.kind == "TabPage" and child.parent == control then
          if child.lastSelection >= inserted then child.lastSelection = child.lastSelection + 1 end if
          hasPages = true
        end if
      end for
      if hasPages then Control.updateTabPages(_activeApp, control) end if
    end if
    return true
  end function

  /// @internal
  static function _nextPageIndex(app, tabControl)
    count = SendMessageW(tabControl.handle, TCM_GETITEMCOUNT, 0, 0)
    used = array(count + 1, false)
    for each control in app.controls
      if control.kind == "TabPage" and control.parent == tabControl and control.lastSelection <= count then
        used[control.lastSelection] = true
      end if
    end for
    for i = 0 to count
      if used[i] == false then return i end if
    end for
    return count
  end function
end struct

/// @internal
function _isActionBar(control)
  return control.kind == "MenuBar" or control.kind == "ToolBar"
end function

/// @internal
function _actionBarSeparator(kind)
  if kind == "ToolBar" then return "  |  " end if
  return "    "
end function

/// @internal
function _actionBarLabel(kind, items)
  if len(items) == 0 then return "" end if
  return "  " + _joinText(items, _actionBarSeparator(kind))
end function

/// @internal
function _actionBarTextWidth(hdc, text, extent)
  chars = _utf16Z(text)
  if GetTextExtentPoint32W(hdc, nativeBytesPtr(chars), (len(chars) - 2) >> 1, extent) then
    return _readS32LE(extent, 0)
  end if
  return 0
end function

/// Represents the menu bar data used by the minigui module.
struct MenuBar
  /// Creates menu bar for the minigui menu bar module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param items Items consumed or updated by the operation.
  static function create(app, parent, id, text, x, y, width, height, items)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    label = text
    if len(items) > 0 then label = _actionBarLabel("MenuBar", items) end if
    hwnd = CreateWindowExW(0, "STATIC", label, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOTIFY | SS_NOPREFIX, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "MenuBar", hwnd, nid, label, x, y, width, height, true, true, label, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    c.lastText = [] + items
    return Application.addControl(app, c)
  end function
end struct

/// Represents the context menu data used by the minigui module.
struct ContextMenu
  /// Creates context menu for the minigui context menu module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param items Items consumed or updated by the operation.
  static function create(app, parent, id, text, x, y, width, height, items)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    menu = CreatePopupMenu()
    if len(items) > 0 then
      for i = 0 to len(items) - 1
        AppendMenuW(menu, MF_STRING, i + 1, items[i])
      end for
    end if
    c = NativeControl(id, "ContextMenu", menu, nid, text, x, y, width, height, false, true, _joinText(items, "\n"), -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the status bar data used by the minigui module.
struct StatusBar
  /// Creates status bar for the minigui status bar module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "msctls_statusbar32", text, WS_CHILD | WS_VISIBLE, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "StatusBar", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the tool bar data used by the minigui module.
struct ToolBar
  /// Creates tool bar for the minigui tool bar module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param items Items consumed or updated by the operation.
  static function create(app, parent, id, text, x, y, width, height, items)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    label = text
    if len(items) > 0 then label = _actionBarLabel("ToolBar", items) end if
    hwnd = CreateWindowExW(0, "STATIC", label, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOTIFY | SS_NOPREFIX, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "ToolBar", hwnd, nid, label, x, y, width, height, true, true, label, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    c.lastText = [] + items
    return Application.addControl(app, c)
  end function
end struct

/// Represents the tree view data used by the minigui module.
struct TreeView
  /// Creates tree view for the minigui tree view module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param items Items consumed or updated by the operation.
  static function create(app, parent, id, text, x, y, width, height, items)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "SysTreeView32", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | TVS_HASLINES | TVS_LINESATROOT | TVS_HASBUTTONS, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "TreeView", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Control.setItems(c, items)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the list view data used by the minigui module.
struct ListView
  /// Creates list view for the minigui list view module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param items Items consumed or updated by the operation.
  /// @param selectedIndex Zero-based index of selected.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "SysListView32", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | LVS_REPORT | LVS_SINGLESEL, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then SendMessageW(hwnd, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_FULLROWSELECT, LVS_EX_FULLROWSELECT) end if
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "ListView", hwnd, nid, text, x, y, width, height, true, true, text, selectedIndex, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Control.ensureListViewColumn(c)
    Control.setItems(c, items)
    if selectedIndex >= 0 then Control.setSelectedIndex(c, selectedIndex) end if
    c.lastSelection = Control.getSelectedIndex(c)
    return Application.addControl(app, c)
  end function

  /// Creates columns for the minigui list view module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param columns columns value consumed by this operation.
  /// @param items Items consumed or updated by the operation.
  /// @param selectedIndex Zero-based index of selected.
  static function createColumns(app, parent, id, text, x, y, width, height, columns, items, selectedIndex)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "SysListView32", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | LVS_REPORT | LVS_SINGLESEL, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then SendMessageW(hwnd, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_FULLROWSELECT, LVS_EX_FULLROWSELECT) end if
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "ListView", hwnd, nid, text, x, y, width, height, true, true, text, selectedIndex, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Control.setListViewColumns(c, columns)
    Control.setItems(c, items)
    if selectedIndex >= 0 then Control.setSelectedIndex(c, selectedIndex) end if
    c.lastSelection = Control.getSelectedIndex(c)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the data grid data used by the minigui module.
struct DataGrid
  /// Creates data grid for the minigui data grid module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param columns columns value consumed by this operation.
  /// @param items Items consumed or updated by the operation.
  /// @param selectedIndex Zero-based index of selected.
  static function create(app, parent, id, text, x, y, width, height, columns, items, selectedIndex)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "SysListView32", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | LVS_REPORT | LVS_SINGLESEL, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then SendMessageW(hwnd, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_FULLROWSELECT, LVS_EX_FULLROWSELECT) end if
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "DataGrid", hwnd, nid, text, x, y, width, height, true, true, text, selectedIndex, 0, 100, 0, 1, 0, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Control.setListViewColumns(c, columns)
    Control.setItems(c, items)
    if selectedIndex >= 0 then Control.setSelectedIndex(c, selectedIndex) end if
    c.lastSelection = Control.getSelectedIndex(c)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the date picker data used by the minigui module.
struct DatePicker
  /// Creates date picker for the minigui date picker module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "SysDateTimePick32", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | DTS_SHORTDATEFORMAT, x, y, width, height, parent.handle, nid, void, void)
    c = NativeControl(id, "DatePicker", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    _initializePicker(c, text, "yyyy'-'MM'-'dd")
    return Application.addControl(app, c)
  end function
end struct

/// Represents the date time picker data used by the minigui module.
struct DateTimePicker
  /// Creates date time picker for the minigui date time picker module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "SysDateTimePick32", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | DTS_SHORTDATEFORMAT, x, y, width, height, parent.handle, nid, void, void)
    c = NativeControl(id, "DateTimePicker", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    _initializePicker(c, text, "yyyy'-'MM'-'dd HH':'mm':'ss")
    return Application.addControl(app, c)
  end function
end struct

/// @internal
function _pickerNumber(text, offset, count)
  value = 0
  for i = offset to offset + count - 1
    digit = str.indexOf("0123456789", text[i], 0)
    if typeof(digit) != "int" or digit < 0 then return -1 end if
    value = value * 10 + digit
  end for
  return value
end function

/// @internal
function _pickerTwoDigits(value)
  if value < 10 then return "0" + value end if
  return "" + value
end function

/// @internal
function _getPickerText(control)
  value = bytes(16, 0)
  // MCM_GETCURSEL shares the message number and SYSTEMTIME with DTM_GETSYSTEMTIME.
  status = SendMessageW(control.handle, DTM_GETSYSTEMTIME, 0, nativeBytesPtr(value))
  if control.kind == "Calendar" then
    if status == 0 then return "" end if
  else if status != 0 then
    return ""
  end if
  time = ""
  if control.kind == "TimePicker" or control.kind == "DateTimePicker" then
    time = _pickerTwoDigits(value[8]) + ":" + _pickerTwoDigits(value[10]) + ":" + _pickerTwoDigits(value[12])
  end if
  if control.kind == "TimePicker" then return time end if
  date = "" + (value[0] + value[1] * 256) + "-" + _pickerTwoDigits(value[2]) + "-" + _pickerTwoDigits(value[6])
  if control.kind == "DateTimePicker" then return date + " " + time end if
  return date
end function

/// @internal
function _setPickerText(control, text)
  if typeof(text) != "string" then return false end if
  isTime = control.kind == "TimePicker"
  isDateTime = control.kind == "DateTimePicker"
  isCalendar = control.kind == "Calendar"
  expected = 10
  if isTime then expected = 8 end if
  if isDateTime then expected = 19 end if
  if len(text) != expected then return false end if
  value = bytes(16, 0)
  if isCalendar == false then
    if SendMessageW(control.handle, DTM_GETSYSTEMTIME, 0, nativeBytesPtr(value)) != 0 then return false end if
  end if
  if isTime == false then
    if text[4] != "-" or text[7] != "-" then return false end if
    year = _pickerNumber(text, 0, 4)
    month = _pickerNumber(text, 5, 2)
    day = _pickerNumber(text, 8, 2)
    if year * 10000 + month * 100 + day < 17520914 or month < 1 or month > 12 or day < 1 then return false end if
    monthDays = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    days = monthDays[month - 1]
    if month == 2 and year % 4 == 0 and (year % 100 != 0 or year % 400 == 0) then days = 29 end if
    if day > days then return false end if
    value[0] = year & 255
    value[1] = year >> 8
    value[2] = month
    value[6] = day
  end if
  if isTime or isDateTime then
    start = 0
    if isDateTime then
      if text[10] != " " then return false end if
      start = 11
    end if
    if text[start + 2] != ":" or text[start + 5] != ":" then return false end if
    hour = _pickerNumber(text, start, 2)
    minute = _pickerNumber(text, start + 3, 2)
    second = _pickerNumber(text, start + 6, 2)
    if hour < 0 or hour > 23 or minute < 0 or minute > 59 or second < 0 or second > 59 then return false end if
    value[8] = hour
    value[10] = minute
    value[12] = second
  end if
  previous = control.lastText
  control.lastText = text
  // MCM_SETCURSEL and DTM_SETSYSTEMTIME use the same message and structure.
  if SendMessageW(control.handle, DTM_SETSYSTEMTIME, 0, nativeBytesPtr(value)) == 0 then
    control.lastText = previous
    return false
  end if
  control.text = text
  return true
end function

/// @internal
function _initializePicker(control, text, format)
  if control.handle == 0 then return false end if
  if format != "" then SendMessageTextW(control.handle, DTM_SETFORMATW, 0, format) end if
  if text != "" then _setPickerText(control, text) end if
  control.text = Control.getText(control)
  control.lastText = control.text
  _installWindowProc(control.handle)
  return true
end function

/// Represents the time picker data used by the minigui module.
struct TimePicker
  /// Creates time picker for the minigui time picker module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "SysDateTimePick32", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | DTS_TIMEFORMAT | DTS_UPDOWN, x, y, width, height, parent.handle, nid, void, void)
    c = NativeControl(id, "TimePicker", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    _initializePicker(c, text, "HH':'mm':'ss")
    return Application.addControl(app, c)
  end function
end struct

/// Represents the calendar data used by the minigui module.
struct Calendar
  /// Creates calendar for the minigui calendar module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    InitCommonControls()
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    hwnd = CreateWindowExW(0, "SysMonthCal32", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER, x, y, width, height, parent.handle, nid, void, void)
    c = NativeControl(id, "Calendar", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    _initializePicker(c, text, "")
    return Application.addControl(app, c)
  end function
end struct

/// Represents the combo box data used by the minigui module.
struct ComboBox
  /// Create a drop-down list with an optional owner-drawn palette.
  /// @param app Owning MiniGui application.
  /// @param parent Parent node or host window.
  /// @param id Stable identifier used for lookup.
  /// @param text Source text or initial control label.
  /// @param x Horizontal client coordinate in pixels.
  /// @param y Vertical client coordinate in pixels.
  /// @param width Horizontal extent in pixels.
  /// @param height Vertical extent in pixels.
  /// @param items Menu records or display strings in declaration order.
  /// @param selectedIndex Zero-based initial selection or -1 for no selection.
  /// @param palette Optional custom colors for the drop-down list.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex, palette = void)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_HASSTRINGS
    style = style
    if palette is not void then style = style | 16 | CBS_HASSTRINGS end if // CBS_OWNERDRAWFIXED
    hwnd = CreateWindowExW(0, "COMBOBOX", text, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "ComboBox", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    if palette is not void then
      c.comboPalette = []
      for each color in palette
        c.comboPalette = c.comboPalette + [Dialog._colorFromHex(color)]
      end for
      SetWindowTheme(hwnd, "", "")
      SendMessageW(hwnd, 339, -1, 28) // CB_SETITEMHEIGHT
      SendMessageW(hwnd, 339, 0, 26)
    end if
    Control.setItems(c, items)
    if selectedIndex >= 0 then Control.setSelectedIndex(c, selectedIndex) end if
    c.lastSelection = Control.getSelectedIndex(c)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the editable combo box data used by the minigui module.
struct EditableComboBox
  /// Creates editable combo box for the minigui editable combo box module.
  /// @param app Application instance operated on by this call.
  /// @param parent parent value consumed by this operation.
  /// @param id Stable identifier of the affected item.
  /// @param text Text consumed by the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  /// @param items Items consumed or updated by the operation.
  /// @param selectedIndex Zero-based index of selected.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWN | CBS_HASSTRINGS
    hwnd = CreateWindowExW(0, "COMBOBOX", text, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "EditableComboBox", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Control.setItems(c, items)
    if selectedIndex >= 0 then Control.setSelectedIndex(c, selectedIndex) end if
    c.lastSelection = Control.getSelectedIndex(c)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the list box data used by the minigui module.
struct ListBox
  /// Create an editable combo box with optional exact height.
  /// @param app Owning MiniGui application.
  /// @param parent Parent node or host window.
  /// @param id Stable identifier used for lookup.
  /// @param text Source text or initial control label.
  /// @param x Horizontal client coordinate in pixels.
  /// @param y Vertical client coordinate in pixels.
  /// @param width Horizontal extent in pixels.
  /// @param height Vertical extent in pixels.
  /// @param items Menu records or display strings in declaration order.
  /// @param selectedIndex Zero-based initial selection or -1 for no selection.
  /// @param exactHeight Retain the requested control height.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex, exactHeight = false)
    nid = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | WS_VSCROLL | LBS_NOTIFY
    style = style
    if exactHeight then style = style | 256 end if // LBS_NOINTEGRALHEIGHT
    hwnd = CreateWindowExW(0, "LISTBOX", text, style, x, y, width, height, parent.handle, nid, void, void)
    if hwnd != 0 then _installWindowProc(hwnd) end if
    c = NativeControl(id, "ListBox", hwnd, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
    Control.setItems(c, items)
    if selectedIndex >= 0 then Control.setSelectedIndex(c, selectedIndex) end if
    c.lastSelection = Control.getSelectedIndex(c)
    return Application.addControl(app, c)
  end function
end struct

/// Represents the control data used by the minigui module.
struct Control
  /// Remove a native child subtree and its event subscriptions.
  /// @param app Owning MiniGui application.
  /// @param root Root of the subtree to remove.
  static function destroyTree(app, root)
    if root is void or _ownsControl(app, root) == false then return false end if
    removed = []
    kept = []
    for each control in app.controls
      if _insideControlTree(control, root) then removed = removed + [control]
      else kept = kept + [control]
      end if
    end for
    app.controls = kept
    app.clickBindings = _withoutControlBindings(app.clickBindings, root)
    app.textBindings = _withoutControlBindings(app.textBindings, root)
    app.selectionBindings = _withoutControlBindings(app.selectionBindings, root)
    app.scrollBindings = _withoutControlBindings(app.scrollBindings, root)
    app.loadBindings = _withoutControlBindings(app.loadBindings, root)
    app.closeBindings = _withoutControlBindings(app.closeBindings, root)
    app.resizeBindings = _withoutControlBindings(app.resizeBindings, root)
    app.focusBindings = _withoutControlBindings(app.focusBindings, root)
    app.blurBindings = _withoutControlBindings(app.blurBindings, root)
    app.inputBindings = _withoutControlBindings(app.inputBindings, root)
    for i = len(removed) - 1 to 0
      control = removed[i]
      handle = control.handle
      if control.kind == "ContextMenu" then
        if handle != 0 then DestroyMenu(handle) end if
      else
        if control.kind == "SpinBox" and control.baseClientHeight != 0 then DestroyWindow(control.baseClientHeight) end if
        if handle != 0 and IsWindow(handle) then DestroyWindow(handle) end if
      end if
      if handle != 0 then _forgetChildHandle(handle) end if
      control.handle = 0
      control.parent = void
    end for
    return true
  end function

  /// Reapply stored layout rules to descendants of a resized container.
  /// @param app Owning MiniGui application.
  /// @param parent Parent node or host window.
  static function reflowChildren(app, parent)
    for each child in app.controls
      if child.parent is void or child.parent.nativeId != parent.nativeId then continue end if
      bounds = Control.layoutBounds(child, parent.width, parent.height, child.baseParentWidth, child.baseParentHeight)
      childWidth = bounds[2]
      childHeight = bounds[3]
      if childWidth < 1 then childWidth = 1 end if
      if childHeight < 1 then childHeight = 1 end if
      Control.moveCurrent(child, bounds[0], bounds[1], childWidth, childHeight)
      Control.reflowChildren(app, child)
    end for
    if parent.kind == "TabControl" then Control.updateTabPages(app, parent) end if
    if parent.kind == "ScrollViewer" then Control.updateScrollViewer(app, parent) end if
    return true
  end function

  /// Updates text maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param text Text consumed by the operation.
  static function setText(control, text)
    if control is void then return false end if
    if control.kind == "TimePicker" or control.kind == "DatePicker" or control.kind == "DateTimePicker" or control.kind == "Calendar" then
      if control.handle is void then return false end if
      return _setPickerText(control, text)
    end if
    if control.kind == "TextArea" or control.kind == "RichTextBox" or control.kind == "CodeEditor" then text = _normalizeEditText(text) end if
    control.text = text
    control.lastText = text
    if control.handle is void then return false end if
    if control.kind == "StatusBar" then
      SendMessageTextW(control.handle, SB_SETTEXTW, 0, text)
      return true
    end if
    return SetWindowTextW(control.handle, text)
  end function

  /// Returns text maintained by the minigui module.
  /// @param control control value consumed by this operation.
  static function getText(control)
    if control is void then return "" end if
    if control.handle is void then return control.text end if
    if control.kind == "TimePicker" or control.kind == "DatePicker" or control.kind == "DateTimePicker" or control.kind == "Calendar" then
      control.text = _getPickerText(control)
      return control.text
    end if
    if control.kind == "StatusBar" then
      sbuf = bytes(1024, 0)
      SendMessageW(control.handle, SB_GETTEXTW, 0, nativeBytesPtr(sbuf))
      stext = decode16Z(sbuf)
      if typeof(stext) == "string" then
        control.text = stext
        return stext
      end if
      return control.text
    end if
    if control.kind == "PasswordBox" then return _getWindowText(control.handle) end if
    n = GetWindowTextLengthW(control.handle)
    if n == 0 then
      control.text = ""
      return ""
    end if
    if n < 0 then return control.text end if
    buf = bytes((n + 2) * 2, 0)
    GetWindowTextW(control.handle, buf, n + 1)
    text = decode16Z(buf)
    if typeof(text) == "string" then
      control.text = text
      return text
    end if
    return control.text
  end function

  /// Updates enabled maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param enabled enabled value consumed by this operation.
  static function setEnabled(control, enabled)
    if control is void then return false end if
    if IsWindow(control.handle) == false then return false end if
    EnableWindow(control.handle, enabled)
    control.enabled = enabled
    return true
  end function

  /// Updates visible maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param visible visible value consumed by this operation.
  static function setVisible(control, visible)
    if control is void then return false end if
    if control.kind == "TrayIcon" then
      v = 0
      if visible then v = 1 end if
      control.visible = visible
      return mx_property(control.handle, "visible", "", v) != 0
    end if
    if control.kind == "ContextMenu" then return false end if
    if IsWindow(control.handle) == false then return false end if
    control.visible = visible
    if visible then
      ShowWindow(control.handle, SW_SHOW)
    else
      ShowWindow(control.handle, 0)
    end if
    return true
  end function

  /// Gives the native control keyboard focus.
  /// @param control Control to focus.
  static function focus(control)
    if control is void or IsWindow(control.handle) == false then return false end if
    SetFocus(control.handle)
    focused = GetFocus()
    return focused == control.handle or IsChild(control.handle, focused)
  end function

  /// Updates tooltip maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param text Text consumed by the operation.
  static function setTooltip(control, text)
    if control is void then return false end if
    if control.handle is void then return false end if
    if text == "" then return false end if
    InitCommonControls()
    owner = void
    if control.parent is void == false then owner = control.parent.handle end if
    tooltip = CreateWindowExW(0, "tooltips_class32", "", TTS_ALWAYSTIP, 0, 0, 0, 0, owner, void, void, void)
    if tooltip == 0 then return false end if
    textBytes = _utf16Z(text)
    tool = bytes(72, 0)
    _writeU32LE(tool, 0, 72)
    _writeU32LE(tool, 4, TTF_IDISHWND | TTF_SUBCLASS)
    _writePtrLE(tool, 8, owner)
    _writePtrLE(tool, 16, control.handle)
    _writePtrLE(tool, 48, nativeBytesPtr(textBytes))
    SendMessageW(tooltip, TTM_ADDTOOLW, 0, nativeBytesPtr(tool))
    SendMessageW(tooltip, TTM_SETMAXTIPWIDTH, 0, 360)
    global _tooltipHandles
    global _tooltipControlHandles
    global _tooltipTextBytes
    existing = -1
    if len(_tooltipControlHandles) > 0 then
      for i = 0 to len(_tooltipControlHandles) - 1
        if _tooltipControlHandles[i] == control.handle then existing = i end if
      end for
    end if
    if existing >= 0 then
      oldTooltip = _tooltipHandles[existing]
      _tooltipHandles[existing] = tooltip
      _tooltipTextBytes[existing] = textBytes
      if oldTooltip != 0 then DestroyWindow(oldTooltip) end if
    else
      _tooltipHandles = _tooltipHandles + [tooltip]
      _tooltipControlHandles = _tooltipControlHandles + [control.handle]
      _tooltipTextBytes = _tooltipTextBytes + [textBytes]
    end if
    return true
  end function

  /// Updates tab index maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param tabIndex Zero-based index of tab.
  static function setTabIndex(control, tabIndex)
    if control is void then return false end if
    if tabIndex < 0 or tabIndex > 2147483647 then return false end if
    return SetPropW(control.handle, "MiniGuiTabIndex", tabIndex + 1)
  end function

  /// Performs the _styleIndex operation for the minigui control module.
  /// @param handle Native or runtime handle used by the operation.
  static function _styleIndex(handle)
    global _styleHandles
    if len(_styleHandles) > 0 then
      for i = 0 to len(_styleHandles) - 1
        if _styleHandles[i] == handle then return i end if
      end for
    end if
    return -1
  end function

  /// Ensures style is available to the minigui workflow.
  /// @param control control value consumed by this operation.
  static function _ensureStyle(control)
    if control is void then return -1 end if
    if control.handle is void then return -1 end if
    global _styleHandles
    global _styleForegrounds
    global _styleBackgrounds
    global _styleBrushes
    index = Control._styleIndex(control.handle)
    if index >= 0 then return index end if
    _styleHandles = _styleHandles + [control.handle]
    _styleForegrounds = _styleForegrounds + [-1]
    _styleBackgrounds = _styleBackgrounds + [-1]
    _styleBrushes = _styleBrushes + [0]
    return len(_styleHandles) - 1
  end function

  /// Assign the button's nine normal, hover, pressed and disabled colors.
  /// @param control Live control owned by the GUI thread.
  /// @param colors Page, normal, hover, pressed, border, foreground, disabled background, disabled border and disabled foreground.
  static function setButtonPalette(control, colors)
    if control is void or control.kind != "Button" or len(colors) != 9 then return false end if
    palette = []
    for each color in colors
      palette = palette + [Dialog._colorFromHex(color)]
    end for
    control.buttonPalette = palette
    style = GetWindowLongPtrW(control.handle, GWL_STYLE)
    SetWindowLongPtrW(control.handle, GWL_STYLE, (style & ~15) | BS_OWNERDRAW)
    return RedrawWindow(control.handle, void, void, RDW_INVALIDATE)
  end function

  /// Toggle word wrapping for a label.
  /// @param control Live control owned by the GUI thread.
  /// @param wrapped Enable multiline label wrapping.
  static function setTextWrap(control, wrapped)
    if control is void or control.kind != "Label" then return false end if
    style = GetWindowLongPtrW(control.handle, GWL_STYLE)
    if wrapped then style = style & ~31 // SS_LEFT wraps native static text
    else style = (style & ~31) | 12 end if // SS_LEFTNOWORDWRAP
    SetWindowLongPtrW(control.handle, GWL_STYLE, style)
    RedrawWindow(control.handle, void, void, 5)
    return true
  end function

  /// Apply a foreground color to the native control.
  /// @param control Live control owned by the GUI thread.
  /// @param color RGB color expressed as a hex string.
  static function setForeground(control, color)
    index = Control._ensureStyle(control)
    if index < 0 then return false end if
    global _styleForegrounds
    _styleForegrounds[index] = Dialog._colorFromHex(color)
    RedrawWindow(control.handle, void, void, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW)
    return true
  end function

  /// Loads a source image, or clears it when the source is empty.
  /// @param control Image control to update.
  /// @param source Image file path.
  static function setImageSource(control, source)
    if control is void then return false end if
    return mx_property(control.handle, "source", source, 0) != 0
  end function

  /// Loads a source image, or clears it when the source is empty.
  /// @param control Image control to update.
  /// @param source Image file path.
  static function setSource(control, source)
    return Control.setImageSource(control, source)
  end function

  /// Sets the embedded browser address or the link label destination.
  /// @param control WebView or LinkLabel control to update.
  /// @param url Destination URL.
  static function setUrl(control, url)
    if control is void then return false end if
    if control.kind == "LinkLabel" then
      control.lastText = url
      return true
    end if
    return mx_property(control.handle, "url", url, 0) != 0
  end function

  /// Updates background maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param color color value consumed by this operation.
  static function setBackground(control, color)
    index = Control._ensureStyle(control)
    if index < 0 then return false end if
    global _styleBackgrounds
    global _styleBrushes
    nativeColor = Dialog._colorFromHex(color)
    _styleBackgrounds[index] = nativeColor
    oldBrush = _styleBrushes[index]
    newBrush = CreateSolidBrush(nativeColor)
    if newBrush == 0 then return false end if
    _styleBrushes[index] = newBrush
    if oldBrush != 0 then DeleteObject(oldBrush) end if
    RedrawWindow(control.handle, void, void, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW)
    return true
  end function

  /// Updates border maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param color color value consumed by this operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  static function setBorder(control, color, width)
    if control is void then return false end if
    if typeof(width) != "int" or width < -1 or width > 2147483647 then return false end if
    if width == -1 then width = 1 end if
    if width > 0 then
      color = _portableBorderColor(color)
      if color is void then return false end if
    else
      color = ""
    end if
    return mx_property(control.handle, "border", color, width) != 0
  end function

  /// Updates font maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param family family value consumed by this operation.
  /// @param size Size in the units required by the operation.
  /// @param weight weight value consumed by this operation.
  static function setFont(control, family, size, weight)
    if control is void then return false end if
    return mx_property(control.handle, "fontSpec", family, _portableFontSpec(size, weight)) != 0
  end function

  /// Performs the applyCtlColor operation for the minigui control module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param hdc hdc value consumed by this operation.
  static function applyCtlColor(app, hwndControl, hdc)
    index = Control._styleIndex(hwndControl)
    if index < 0 then return 0 end if
    global _styleForegrounds
    global _styleBackgrounds
    global _styleBrushes
    fg = _styleForegrounds[index]
    bg = _styleBackgrounds[index]
    if fg >= 0 then SetTextColor(hdc, fg) end if
    if bg >= 0 then
      SetBkColor(hdc, bg)
      brush = _styleBrushes[index]
      if brush != 0 then return brush end if
    end if
    return 0
  end function

  /// Updates read only maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param readOnly readOnly value consumed by this operation.
  static function setReadOnly(control, readOnly)
    if control is void then return false end if
    if control.handle is void then return false end if
    if control.kind == "TextBox" or control.kind == "SearchBox" or control.kind == "TextArea" or control.kind == "RichTextBox" or control.kind == "CodeEditor" or control.kind == "PasswordBox" or control.kind == "NumberBox" or control.kind == "SpinBox" then
      flag = 0
      if readOnly then flag = 1 end if
      SendMessageW(control.handle, EM_SETREADONLY, flag, 0)
      return true
    end if
    return false
  end function

  /// Updates max length maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param maxLength maxLength value consumed by this operation.
  static function setMaxLength(control, maxLength)
    if control is void then return false end if
    if control.handle is void then return false end if
    if maxLength < 0 then maxLength = 0 end if
    if control.kind == "TextBox" or control.kind == "SearchBox" or control.kind == "TextArea" or control.kind == "RichTextBox" or control.kind == "CodeEditor" or control.kind == "PasswordBox" or control.kind == "NumberBox" or control.kind == "SpinBox" then
      SendMessageW(control.handle, EM_LIMITTEXT, maxLength, 0)
      return true
    end if
    return false
  end function

  /// Sets the cue text displayed by an empty single-line input.
  /// @param control Single-line input control.
  /// @param text Cue text to display.
  static function setPlaceholder(control, text)
    if control is void or control.handle is void then return false end if
    return SendMessageTextW(control.handle, EM_SETCUEBANNER, 1, text) != 0
  end function

  /// Performs the _layoutIndex operation for the minigui control module.
  /// @param control control value consumed by this operation.
  static function _layoutIndex(control)
    if control is void then return -1 end if
    if control.handle is void then return -1 end if
    global _layoutHandles
    if len(_layoutHandles) > 0 then
      for i = 0 to len(_layoutHandles) - 1
        if _layoutHandles[i] == control.handle then return i end if
      end for
    end if
    return -1
  end function

  /// Updates layout maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param resizeMode resizeMode value consumed by this operation.
  /// @param anchor anchor value consumed by this operation.
  /// @param minWidth minWidth value consumed by this operation.
  /// @param minHeight minHeight value consumed by this operation.
  /// @param maxWidth maxWidth value consumed by this operation.
  /// @param maxHeight maxHeight value consumed by this operation.
  static function setLayout(control, resizeMode, anchor, minWidth, minHeight, maxWidth, maxHeight)
    if control is void then return false end if
    if control.handle is void then return false end if
    if resizeMode == "" then resizeMode = "scale" end if
    if resizeMode != "scale" and resizeMode != "none" and resizeMode != "anchor" and resizeMode != "fill" then resizeMode = "scale" end if
    if anchor == "" then anchor = "left,top" end if
    global _layoutHandles
    global _layoutResizeModes
    global _layoutAnchors
    global _layoutMinWidths
    global _layoutMinHeights
    global _layoutMaxWidths
    global _layoutMaxHeights
    index = Control._layoutIndex(control)
    if index < 0 then
      _layoutHandles = _layoutHandles + [control.handle]
      _layoutResizeModes = _layoutResizeModes + [resizeMode]
      _layoutAnchors = _layoutAnchors + [anchor]
      _layoutMinWidths = _layoutMinWidths + [minWidth]
      _layoutMinHeights = _layoutMinHeights + [minHeight]
      _layoutMaxWidths = _layoutMaxWidths + [maxWidth]
      _layoutMaxHeights = _layoutMaxHeights + [maxHeight]
    else
      _layoutResizeModes[index] = resizeMode
      _layoutAnchors[index] = anchor
      _layoutMinWidths[index] = minWidth
      _layoutMinHeights[index] = minHeight
      _layoutMaxWidths[index] = maxWidth
      _layoutMaxHeights[index] = maxHeight
    end if
    return true
  end function

  /// Performs the layoutValue operation for the minigui control module.
  /// @param control control value consumed by this operation.
  /// @param slot slot value consumed by this operation.
  /// @param fallback Value returned when no explicit result is available.
  static function layoutValue(control, slot, fallback)
    index = Control._layoutIndex(control)
    if index < 0 then return fallback end if
    global _layoutResizeModes
    global _layoutAnchors
    global _layoutMinWidths
    global _layoutMinHeights
    global _layoutMaxWidths
    global _layoutMaxHeights
    if slot == "mode" then return _layoutResizeModes[index] end if
    if slot == "anchor" then return _layoutAnchors[index] end if
    if slot == "minWidth" then return _layoutMinWidths[index] end if
    if slot == "minHeight" then return _layoutMinHeights[index] end if
    if slot == "maxWidth" then return _layoutMaxWidths[index] end if
    if slot == "maxHeight" then return _layoutMaxHeights[index] end if
    return fallback
  end function

  /// Performs the clampLayoutWidth operation for the minigui control module.
  /// @param control control value consumed by this operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  static function clampLayoutWidth(control, width)
    minWidth = Control.layoutValue(control, "minWidth", -1)
    maxWidth = Control.layoutValue(control, "maxWidth", -1)
    if minWidth >= 0 and width < minWidth then width = minWidth end if
    if maxWidth >= 0 and width > maxWidth then width = maxWidth end if
    if width < 1 then width = 1 end if
    return width
  end function

  /// Performs the clampLayoutHeight operation for the minigui control module.
  /// @param control control value consumed by this operation.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function clampLayoutHeight(control, height)
    minHeight = Control.layoutValue(control, "minHeight", -1)
    maxHeight = Control.layoutValue(control, "maxHeight", -1)
    if minHeight >= 0 and height < minHeight then height = minHeight end if
    if maxHeight >= 0 and height > maxHeight then height = maxHeight end if
    if height < 1 then height = 1 end if
    return height
  end function

  /// Performs the layoutBounds operation for the minigui control module.
  /// @param control control value consumed by this operation.
  /// @param parentWidth parentWidth value consumed by this operation.
  /// @param parentHeight parentHeight value consumed by this operation.
  /// @param baseParentWidth baseParentWidth value consumed by this operation.
  /// @param baseParentHeight baseParentHeight value consumed by this operation.
  static function layoutBounds(control, parentWidth, parentHeight, baseParentWidth, baseParentHeight)
    if control is void then return [0, 0, 1, 1] end if
    if baseParentWidth <= 0 then baseParentWidth = parentWidth end if
    if baseParentHeight <= 0 then baseParentHeight = parentHeight end if
    deltaW = parentWidth - baseParentWidth
    deltaH = parentHeight - baseParentHeight
    mode = Control.layoutValue(control, "mode", "scale")
    anchor = Control.layoutValue(control, "anchor", "left,top")
    nx = control.baseX
    ny = control.baseY
    nw = control.baseWidth
    nh = control.baseHeight
    if mode == "scale" then
      nx = control.baseX * parentWidth / baseParentWidth
      ny = control.baseY * parentHeight / baseParentHeight
      nw = control.baseWidth * parentWidth / baseParentWidth
      nh = control.baseHeight * parentHeight / baseParentHeight
    else if mode == "fill" then
      nw = control.baseWidth + deltaW
      nh = control.baseHeight + deltaH
    else if mode == "anchor" then
      left = _textContains(anchor, "left")
      top = _textContains(anchor, "top")
      right = _textContains(anchor, "right")
      bottom = _textContains(anchor, "bottom")
      if left and right then nw = control.baseWidth + deltaW
      else if right then nx = control.baseX + deltaW
      end if
      if top and bottom then nh = control.baseHeight + deltaH
      else if bottom then ny = control.baseY + deltaH
      end if
    end if
    nw = Control.clampLayoutWidth(control, nw)
    nh = Control.clampLayoutHeight(control, nh)
    return [_asInt(nx), _asInt(ny), _asInt(nw), _asInt(nh)]
  end function

  /// Updates bounds maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function setBounds(control, x, y, width, height)
    if control is void then return false end if
    if control.kind == "Window" then
      if control.handle is void or control.handle == 0 then return false end if
      control.x = _asInt(x)
      control.y = _asInt(y)
      return MoveWindow(control.handle, control.x, control.y, _asInt(width), _asInt(height), true)
    end if
    control.baseX = x
    control.baseY = y
    control.baseWidth = width
    control.baseHeight = height
    moved = Control.moveCurrent(control, x, y, width, height)
    if moved == false then return false end if
    viewer = control.parent
    if viewer is void == false and viewer.kind == "ScrollViewer" then
      Control.updateScrollViewer(_appForWindow(Control._rootControl(viewer).handle), viewer)
    end if
    if control.kind == "ScrollViewer" then
      Control.updateScrollViewer(_appForWindow(Control._rootControl(control).handle), control)
    end if
    return true
  end function

  /// @internal
  static function _rootControl(control)
    while control.parent is void == false
      control = control.parent
    end while
    return control
  end function

  /// Performs the moveCurrent operation for the minigui control module.
  /// @param control control value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function moveCurrent(control, x, y, width, height)
    if control is void then return false end if
    x = _asInt(x)
    y = _asInt(y)
    width = _asInt(width)
    height = _asInt(height)
    control.x = x
    control.y = y
    control.width = width
    control.height = height
    if control.kind == "ContextMenu" then return true end if
    if control.handle is void then return false end if
    nativeX = x
    nativeY = y
    if control.kind == "TabPage" then
      if control.parent is void == false then
        nativeX = control.parent.x + x
        nativeY = control.parent.y + y
      end if
    end if
    if control.parent is void == false then
      viewer = control.parent.scrollViewer
      if viewer is void == false then
        nativeX = nativeX - viewer.x
        nativeY = nativeY - viewer.y
      end if
    end if
    moved = MoveWindow(control.handle, nativeX, nativeY, width, height, true)
    if control.kind == "SpinBox" and control.baseClientHeight != 0 then
      MoveWindow(control.baseClientHeight, nativeX + width - 18, nativeY, 18, height, true)
    end if
    if control.kind == "ListView" or control.kind == "DataGrid" then
      Control.updateListViewColumnWidths(control)
    end if
    return moved
  end function

  /// Finds by id used by the minigui module.
  /// @param app Application instance operated on by this call.
  /// @param id Stable identifier of the affected item.
  static function findById(app, id)
    if app is void then return void end if
    if len(app.controls) > 0 then
      for i = 0 to len(app.controls) - 1
        c = app.controls[i]
        if c is void == false then
          if c.id == id then return c end if
        end if
      end for
    end if
    return void
  end function

  /// Performs the splitterOrientation operation for the minigui control module.
  /// @param splitter splitter value consumed by this operation.
  static function splitterOrientation(splitter)
    if splitter is void then return "horizontal" end if
    value = _itemTextAt(splitter.lastText, 0)
    if value == "" then return "horizontal" end if
    return value
  end function

  /// Performs the splitterTargetBeforeId operation for the minigui control module.
  /// @param splitter splitter value consumed by this operation.
  static function splitterTargetBeforeId(splitter)
    if splitter is void then return "" end if
    return _itemTextAt(splitter.lastText, 1)
  end function

  /// Performs the splitterTargetAfterId operation for the minigui control module.
  /// @param splitter splitter value consumed by this operation.
  static function splitterTargetAfterId(splitter)
    if splitter is void then return "" end if
    return _itemTextAt(splitter.lastText, 2)
  end function

  /// Performs the resizeSplitterTargets operation for the minigui control module.
  /// @param app Application instance operated on by this call.
  /// @param splitter splitter value consumed by this operation.
  /// @param oldX oldX value consumed by this operation.
  /// @param oldY oldY value consumed by this operation.
  /// @param newX newX value consumed by this operation.
  /// @param newY newY value consumed by this operation.
  static function resizeSplitterTargets(app, splitter, oldX, oldY, newX, newY)
    if app is void then return false end if
    if splitter is void then return false end if
    if splitter.kind != "Splitter" then return false end if
    beforeId = Control.splitterTargetBeforeId(splitter)
    afterId = Control.splitterTargetAfterId(splitter)
    if beforeId == "" or afterId == "" then return false end if
    before = Control.findById(app, beforeId)
    after = Control.findById(app, afterId)
    if before is void or after is void then return false end if
    orientation = Control.splitterOrientation(splitter)
    if orientation == "vertical" then
      deltaX = newX - oldX
      beforeWidth = before.width + deltaX
      afterX = after.x + deltaX
      afterWidth = after.width - deltaX
      if beforeWidth < 20 then return false end if
      if afterWidth < 20 then return false end if
      Control.setBounds(before, before.x, before.y, beforeWidth, before.height)
      Control.setBounds(after, afterX, after.y, afterWidth, after.height)
      return true
    end if
    deltaY = newY - oldY
    beforeHeight = before.height + deltaY
    afterY = after.y + deltaY
    afterHeight = after.height - deltaY
    if beforeHeight < 20 then return false end if
    if afterHeight < 20 then return false end if
    Control.setBounds(before, before.x, before.y, before.width, beforeHeight)
    Control.setBounds(after, after.x, afterY, after.width, afterHeight)
    return true
  end function

  /// Updates position maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  static function setPosition(control, x, y)
    if control is void then return false end if
    if control.kind == "Window" then
      frame = bytes(16, 0)
      if GetWindowRect(control.handle, frame) == false then return false end if
      width = _readS32LE(frame, 8) - _readS32LE(frame, 0)
      height = _readS32LE(frame, 12) - _readS32LE(frame, 4)
      return Control.setBounds(control, x, y, width, height)
    end if
    return Control.setBounds(control, x, y, control.width, control.height)
  end function

  /// Updates size maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param width Width in the coordinate or storage units used by the caller.
  /// @param height Height in the coordinate or storage units used by the caller.
  static function setSize(control, width, height)
    if control is void then return false end if
    return Control.setBounds(control, control.x, control.y, width, height)
  end function

  /// Returns whether checked satisfies the required condition.
  /// @param control control value consumed by this operation.
  static function isChecked(control)
    if control is void then return false end if
    if control.handle is void then return false end if
    return SendMessageW(control.handle, BM_GETCHECK, 0, 0) == BST_CHECKED
  end function

  /// Reads the native checkbox or radio button state.
  /// @param control Control whose check state is queried.
  static function getChecked(control)
    return Control.isChecked(control)
  end function

  /// Updates checked maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param checked checked value consumed by this operation.
  static function setChecked(control, checked)
    if control is void then return false end if
    if control.handle is void then return false end if
    state = 0
    if checked then
      state = BST_CHECKED
      global _activeApp
      if control.kind == "RadioButton" and _activeApp is void == false then
        for each sibling in _activeApp.controls
          if sibling.kind == "RadioButton" and sibling != control and sibling.parent == control.parent then
            SendMessageW(sibling.handle, BM_SETCHECK, 0, 0)
          end if
        end for
      end if
    end if
    SendMessageW(control.handle, BM_SETCHECK, state, 0)
    return true
  end function

  /// @internal
  static function _setActionBarItems(control, items)
    if control.handle is void or control.handle == 0 then return false end if
    label = _actionBarLabel(control.kind, items)
    if SetWindowTextW(control.handle, label) == false then return false end if
    control.text = label
    control.lastText = [] + items
    return true
  end function

  /// Clears items maintained by the minigui module.
  /// @param control control value consumed by this operation.
  static function clearItems(control)
    if control is void then return false end if
    if control.handle is void then return false end if
    if _isActionBar(control) then return Control._setActionBarItems(control, []) end if
    if control.kind == "ComboBox" or control.kind == "EditableComboBox" then
      SendMessageW(control.handle, CB_RESETCONTENT, 0, 0)
      control.lastSelection = -1
      return true
    end if
    if control.kind == "ListBox" then
      SendMessageW(control.handle, LB_RESETCONTENT, 0, 0)
      control.lastSelection = -1
      return true
    end if
    if control.kind == "ListView" or control.kind == "DataGrid" then
      global _mutedSelectionHandle
      previousMute = _mutedSelectionHandle
      _mutedSelectionHandle = control.handle
      SendMessageW(control.handle, LVM_DELETEALLITEMS, 0, 0)
      _mutedSelectionHandle = previousMute
      control.lastSelection = -1
      return true
    end if
    if control.kind == "TreeView" then
      global _mutedSelectionHandle
      previousMute = _mutedSelectionHandle
      _mutedSelectionHandle = control.handle
      SendMessageW(control.handle, TVM_DELETEITEM, 0, TVI_ROOT)
      _mutedSelectionHandle = previousMute
      control.lastSelection = -1
      return true
    end if
    return false
  end function

  /// Adds item to the state managed by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param text Text consumed by the operation.
  static function addItem(control, text)
    if control is void then return -1 end if
    if control.handle is void then return -1 end if
    if _isActionBar(control) then
      items = control.lastText
      if typeof(items) != "array" then items = [] end if
      if Control._setActionBarItems(control, items + [text]) then return len(items) end if
      return -1
    end if
    if control.kind == "ComboBox" or control.kind == "EditableComboBox" then return SendMessageTextW(control.handle, CB_ADDSTRING, 0, text) end if
    if control.kind == "ListBox" then return SendMessageTextW(control.handle, LB_ADDSTRING, 0, text) end if
    if control.kind == "ListView" or control.kind == "DataGrid" then
      index = Control.addListViewItem(control, text)
      if index == 0 then control.text = text
      else if index > 0 then control.text = control.text + "\n" + text
      end if
      return index
    end if
    if control.kind == "TreeView" then return Control.addTreeViewItem(control, text) end if
    if control.kind == "TabControl" then
      index = SendMessageW(control.handle, TCM_GETITEMCOUNT, 0, 0)
      if TabControl.addTab(control, index, text) then return index end if
    end if
    return -1
  end function

  /// Ensures list view column is available to the minigui workflow.
  /// @param control control value consumed by this operation.
  static function ensureListViewColumn(control)
    if control is void then return false end if
    if control.handle is void then return false end if
    if control.kind != "ListView" and control.kind != "DataGrid" then return false end if
    titleBytes = _utf16Z("Value")
    column = bytes(40, 0)
    _writeU32LE(column, 0, LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM)
    _writeU32LE(column, 8, control.width - 8)
    _writePtrLE(column, 16, nativeBytesPtr(titleBytes))
    _writeU32LE(column, 24, 5)
    _writeU32LE(column, 28, 0)
    SendMessageW(control.handle, LVM_INSERTCOLUMNW, 0, nativeBytesPtr(column))
    control.lastText = "Value"
    return true
  end function

  /// Updates list view columns maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param columns columns value consumed by this operation.
  static function setListViewColumns(control, columns)
    if control is void then return false end if
    if control.handle is void then return false end if
    if control.kind != "ListView" and control.kind != "DataGrid" then return false end if
    if len(columns) <= 0 then return Control.ensureListViewColumn(control) end if
    control.lastText = _joinText(columns, "\t")
    columnWidth = control.width - 8
    if len(columns) > 0 then columnWidth = _asInt(columnWidth / len(columns)) end if
    if columnWidth < 40 then columnWidth = 40 end if
    for i = 0 to len(columns) - 1
      title = columns[i]
      titleBytes = _utf16Z(title)
      column = bytes(40, 0)
      _writeU32LE(column, 0, LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM)
      _writeU32LE(column, 8, columnWidth)
      _writePtrLE(column, 16, nativeBytesPtr(titleBytes))
      _writeU32LE(column, 24, len(title))
      _writeU32LE(column, 28, i)
      SendMessageW(control.handle, LVM_INSERTCOLUMNW, i, nativeBytesPtr(column))
    end for
    return true
  end function

  /// Replaces the columns and clears the rows of a native table.
  /// @param control Table to update.
  /// @param columns New column labels.
  static function setColumns(control, columns)
    if control is void then return false end if
    if control.kind != "DataGrid" and control.kind != "ListView" then return false end if
    Control.clearItems(control)
    control.text = ""
    while SendMessageW(control.handle, LVM_DELETECOLUMN, 0, 0) != 0
    end while
    return Control.setListViewColumns(control, columns)
  end function

  /// Updates list view column widths for the minigui workflow.
  /// @param control control value consumed by this operation.
  static function updateListViewColumnWidths(control)
    if control is void then return false end if
    if control.handle is void then return false end if
    if control.kind != "ListView" and control.kind != "DataGrid" then return false end if
    columnCount = Control.listViewFieldCount(control.lastText)
    if columnCount <= 0 then columnCount = 1 end if
    columnWidth = control.width - 8
    if columnCount > 1 then columnWidth = _asInt(columnWidth / columnCount) end if
    if columnWidth < 40 then columnWidth = 40 end if
    for i = 0 to columnCount - 1
      SendMessageW(control.handle, LVM_SETCOLUMNWIDTH, i, columnWidth)
    end for
    return true
  end function

  /// Updates column width maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param index Zero-based index of the affected item.
  /// @param width Width in the coordinate or storage units used by the caller.
  static function setColumnWidth(control, index, width)
    if control is void then return false end if
    if control.handle is void then return false end if
    if control.kind != "ListView" and control.kind != "DataGrid" then return false end if
    if index < 0 then return false end if
    if width < 1 then width = 1 end if
    SendMessageW(control.handle, LVM_SETCOLUMNWIDTH, index, width)
    return true
  end function

  /// Updates column widths maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param widths widths value consumed by this operation.
  static function setColumnWidths(control, widths)
    if control is void then return false end if
    if len(widths) <= 0 then return false end if
    for i = 0 to len(widths) - 1
      Control.setColumnWidth(control, i, widths[i])
    end for
    return true
  end function

  /// Updates editable maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param editable editable value consumed by this operation.
  static function setEditable(control, editable)
    if control is void then return false end if
    if control.kind != "DataGrid" then return false end if
    control.largeStep = 0
    if editable then control.largeStep = 1 end if
    return true
  end function

  /// Returns whether editable satisfies the required condition.
  /// @param control control value consumed by this operation.
  static function isEditable(control)
    if control is void then return false end if
    if control.kind != "DataGrid" then return false end if
    return control.largeStep == 1
  end function

  /// Performs the listViewColumnCount operation for the minigui control module.
  /// @param control control value consumed by this operation.
  static function listViewColumnCount(control)
    if control is void then return 1 end if
    count = Control.listViewFieldCount(control.lastText)
    if count <= 0 then count = 1 end if
    return count
  end function

  /// Performs the listViewColumnAtX operation for the minigui control module.
  /// @param control control value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  static function listViewColumnAtX(control, x)
    count = Control.listViewColumnCount(control)
    columnWidth = control.width
    if count > 0 then columnWidth = _asInt(control.width / count) end if
    if columnWidth < 1 then columnWidth = 1 end if
    column = _asInt(x / columnWidth)
    if column < 0 then column = 0 end if
    if column >= count then column = count - 1 end if
    return column
  end function

  /// Performs the listViewHitTest operation for the minigui control module.
  /// @param control control value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  static function listViewHitTest(control, x, y)
    if control is void then return [-1, -1] end if
    if control.handle is void then return [-1, -1] end if
    if control.kind != "ListView" and control.kind != "DataGrid" then return [-1, -1] end if
    hit = bytes(32, 0)
    _writeU32LE(hit, 0, x)
    _writeU32LE(hit, 4, y)
    row = SendMessageW(control.handle, LVM_SUBITEMHITTEST, 0, nativeBytesPtr(hit))
    if row < 0 then return [-1, -1] end if
    item = _readS32LE(hit, 12)
    column = _readS32LE(hit, 16)
    if item >= 0 then row = item end if
    if column < 0 then column = Control.listViewColumnAtX(control, x) end if
    return [row, column]
  end function

  /// Performs the listViewCellRect operation for the minigui control module.
  /// @param control control value consumed by this operation.
  /// @param row row value consumed by this operation.
  /// @param column column value consumed by this operation.
  static function listViewCellRect(control, row, column)
    if control is void then return [0, 0, 0, 0] end if
    if control.handle is void then return [0, 0, 0, 0] end if
    rect = bytes(16, 0)
    _writeU32LE(rect, 0, LVIR_BOUNDS)
    _writeU32LE(rect, 4, column)
    if SendMessageW(control.handle, LVM_GETSUBITEMRECT, row, nativeBytesPtr(rect)) != 0 then
      left = _readI32LE(rect, 0)
      top = _readI32LE(rect, 4)
      right = _readI32LE(rect, 8)
      bottom = _readI32LE(rect, 12)
      width = right - left
      height = bottom - top
      if width > 0 and height > 0 then return [left, top, width, height] end if
    end if
    columnCount = Control.listViewColumnCount(control)
    columnWidth = control.width
    if columnCount > 0 then columnWidth = _asInt(control.width / columnCount) end if
    if columnWidth < 40 then columnWidth = 40 end if
    return [column * columnWidth, 20 + row * 16, columnWidth, 20]
  end function

  /// Performs the listViewFieldCount operation for the minigui control module.
  /// @param text Text consumed by the operation.
  static function listViewFieldCount(text)
    count = 1
    if len(text) > 0 then
      for i = 0 to len(text) - 1
        if text[i] == "\t" then count = count + 1 end if
      end for
    end if
    return count
  end function

  /// Performs the listViewFieldAt operation for the minigui control module.
  /// @param text Text consumed by the operation.
  /// @param index Zero-based index of the affected item.
  static function listViewFieldAt(text, index)
    current = sb.StringBuilder.new()
    currentIndex = 0
    if len(text) > 0 then
      for i = 0 to len(text) - 1
        ch = text[i]
        if ch == "\t" then
          if currentIndex == index then return current.toString() end if
          current.clear()
          currentIndex = currentIndex + 1
        else
          current.appendString(ch)
        end if
      end for
    end if
    if currentIndex == index then return current.toString() end if
    return ""
  end function

  /// Performs the replaceListViewField operation for the minigui control module.
  /// @param text Text consumed by the operation.
  /// @param index Zero-based index of the affected item.
  /// @param value Value consumed or transformed by the operation.
  static function replaceListViewField(text, index, value)
    fieldCount = Control.listViewFieldCount(text)
    if index >= fieldCount then fieldCount = index + 1 end if
    parts = array(fieldCount)
    for i = 0 to fieldCount - 1
      if i == index then
        parts[i] = value
      else
        parts[i] = Control.listViewFieldAt(text, i)
      end if
    end for
    return _joinText(parts, "\t")
  end function

  /// Performs the replaceListViewRowText operation for the minigui control module.
  /// @param text Text consumed by the operation.
  /// @param row row value consumed by this operation.
  /// @param rowText rowText value consumed by this operation.
  static function replaceListViewRowText(text, row, rowText)
    rowCount = _itemCount(text)
    if row >= rowCount then rowCount = row + 1 end if
    rows = array(rowCount)
    for i = 0 to rowCount - 1
      if i == row then
        rows[i] = rowText
      else
        rows[i] = _itemTextAt(text, i)
      end if
    end for
    return _joinText(rows, "\n")
  end function

  /// Updates list view cell native maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param row row value consumed by this operation.
  /// @param column column value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  static function setListViewCellNative(control, row, column, value)
    if control is void then return false end if
    if control.handle is void then return false end if
    if control.kind != "ListView" and control.kind != "DataGrid" then return false end if
    if row < 0 or column < 0 then return false end if
    valueBytes = _utf16Z(value)
    item = bytes(56, 0)
    _writeU32LE(item, 0, LVIF_TEXT)
    _writeU32LE(item, 4, row)
    _writeU32LE(item, 8, column)
    _writePtrLE(item, 24, nativeBytesPtr(valueBytes))
    _writeU32LE(item, 32, len(value))
    SendMessageW(control.handle, LVM_SETITEMTEXTW, row, nativeBytesPtr(item))
    return true
  end function

  /// Updates cell text maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param row row value consumed by this operation.
  /// @param column column value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  static function setCellText(control, row, column, value)
    if control is void then return false end if
    if control.kind != "ListView" and control.kind != "DataGrid" then return false end if
    if row < 0 or column < 0 then return false end if
    rowText = _itemTextAt(control.text, row)
    rowText = Control.replaceListViewField(rowText, column, value)
    control.text = Control.replaceListViewRowText(control.text, row, rowText)
    return Control.setListViewCellNative(control, row, column, value)
  end function

  /// Returns cell text maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param row row value consumed by this operation.
  /// @param column column value consumed by this operation.
  static function getCellText(control, row, column)
    if control is void then return "" end if
    if control.kind != "ListView" and control.kind != "DataGrid" then return "" end if
    if row < 0 or column < 0 then return "" end if
    return Control.listViewFieldAt(_itemTextAt(control.text, row), column)
  end function

  /// Adds list view item to the state managed by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param text Text consumed by the operation.
  static function addListViewItem(control, text)
    firstText = Control.listViewFieldAt(text, 0)
    textBytes = _utf16Z(firstText)
    item = bytes(56, 0)
    index = SendMessageW(control.handle, LVM_GETITEMCOUNT, 0, 0)
    _writeU32LE(item, 0, LVIF_TEXT)
    _writeU32LE(item, 4, index)
    _writeU32LE(item, 8, 0)
    _writePtrLE(item, 24, nativeBytesPtr(textBytes))
    _writeU32LE(item, 32, len(firstText))
    inserted = SendMessageW(control.handle, LVM_INSERTITEMW, 0, nativeBytesPtr(item))
    fieldCount = Control.listViewFieldCount(text)
    if fieldCount > 1 then
      for s = 1 to fieldCount - 1
        subText = Control.listViewFieldAt(text, s)
        subBytes = _utf16Z(subText)
        subItem = bytes(56, 0)
        _writeU32LE(subItem, 0, LVIF_TEXT)
        _writeU32LE(subItem, 4, inserted)
        _writeU32LE(subItem, 8, s)
        _writePtrLE(subItem, 24, nativeBytesPtr(subBytes))
        _writeU32LE(subItem, 32, len(subText))
        SendMessageW(control.handle, LVM_SETITEMTEXTW, inserted, nativeBytesPtr(subItem))
      end for
    end if
    return inserted
  end function

  /// Adds tree view item to the state managed by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param text Text consumed by the operation.
  static function addTreeViewItem(control, text)
    return Control.addTreeViewItemWithParent(control, text, 0)
  end function

  /// Adds tree view item with parent to the state managed by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param text Text consumed by the operation.
  /// @param parentItem parentItem value consumed by this operation.
  static function addTreeViewItemWithParent(control, text, parentItem)
    textBytes = _utf16Z(text)
    item = bytes(80, 0)
    _writePtrLE(item, 0, parentItem)
    _writePtrLE(item, 8, TVI_LAST)
    _writeU32LE(item, 16, TVIF_TEXT)
    _writePtrLE(item, 40, nativeBytesPtr(textBytes))
    _writeU32LE(item, 48, len(text))
    return SendMessageW(control.handle, TVM_INSERTITEMW, 0, nativeBytesPtr(item))
  end function

  /// Performs the treeItemLevel operation for the minigui control module.
  /// @param text Text consumed by the operation.
  static function treeItemLevel(text)
    level = 0
    pos = 0
    while pos + 1 < len(text) and text[pos] == " " and text[pos + 1] == " "
      level = level + 1
      pos = pos + 2
    end while
    return level
  end function

  /// Performs the treeItemText operation for the minigui control module.
  /// @param text Text consumed by the operation.
  static function treeItemText(text)
    pos = 0
    while pos + 1 < len(text) and text[pos] == " " and text[pos + 1] == " "
      pos = pos + 2
    end while
    output = sb.StringBuilder.withCapacity(len(text) - pos)
    if pos < len(text) then
      for i = pos to len(text) - 1
        output.appendString(text[i])
      end for
    end if
    return output.toString()
  end function

  /// Updates tree items maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param items Items consumed or updated by the operation.
  static function setTreeItems(control, items)
    if control is void then return false end if
    if control.handle is void then return false end if
    if control.kind != "TreeView" then return false end if
    Control.clearItems(control)
    control.text = _joinText(items, "\n")
    parents = []
    if len(items) > 0 then
      for i = 0 to len(items) - 1
        raw = items[i]
        level = Control.treeItemLevel(raw)
        label = Control.treeItemText(raw)
        parentItem = 0
        if level > 0 and len(parents) >= level then parentItem = parents[level - 1] end if
        inserted = Control.addTreeViewItemWithParent(control, label, parentItem)
        if len(parents) <= level then
          parents = parents + [inserted]
        else
          parents[level] = inserted
        end if
      end for
    end if
    return true
  end function

  /// Returns item text at click maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  static function getItemTextAtClick(control, x)
    item = Control._actionBarItemAtClick(control, x)
    if item is void then return "" end if
    return item
  end function

  /// @internal
  static function _actionBarItemAtClick(control, x)
    if control is void or _isActionBar(control) == false then return void end if
    items = control.lastText
    if typeof(items) != "array" or len(items) == 0 then return void end if
    hdc = GetDC(control.handle)
    if hdc == 0 then return void end if
    font = SendMessageW(control.handle, WM_GETFONT, 0, 0)
    if font == 0 then font = GetStockObject(SYSTEM_FONT) end if
    previousFont = SelectObject(hdc, font)
    extent = bytes(8, 0)
    padding = _actionBarTextWidth(hdc, "  ", extent)
    separator = _actionBarTextWidth(hdc, _actionBarSeparator(control.kind), extent)
    left = padding
    clicked = void
    for each item in items
      right = left + _actionBarTextWidth(hdc, item, extent)
      if x >= left - padding and x < right + padding then
        clicked = item
        break
      end if
      left = right + separator
    end for
    SelectObject(hdc, previousFont)
    ReleaseDC(control.handle, hdc)
    return clicked
  end function

  /// Returns tree view selected text maintained by the minigui module.
  /// @param control control value consumed by this operation.
  static function getTreeViewSelectedText(control)
    if control is void then return "" end if
    if control.handle is void then return "" end if
    if control.kind != "TreeView" then return "" end if
    hItem = SendMessageW(control.handle, TVM_GETNEXTITEM, TVGN_CARET, 0)
    if hItem == 0 then return "" end if
    textBuf = bytes(512, 0)
    item = bytes(64, 0)
    _writeU32LE(item, 0, TVIF_TEXT)
    _writePtrLE(item, 8, hItem)
    _writePtrLE(item, 24, nativeBytesPtr(textBuf))
    _writeU32LE(item, 32, 255)
    SendMessageW(control.handle, TVM_GETITEMW, 0, nativeBytesPtr(item))
    text = decode16Z(textBuf)
    if typeof(text) == "string" then return text end if
    return ""
  end function

  /// Returns list view selected text maintained by the minigui module.
  /// @param control control value consumed by this operation.
  static function getListViewSelectedText(control)
    if control is void then return "" end if
    if control.kind != "ListView" and control.kind != "DataGrid" then return "" end if
    index = Control.getSelectedIndex(control)
    if index < 0 then return "" end if
    row = sb.StringBuilder.new()
    item = bytes(56, 0)
    capacity = 256
    text = bytes(capacity * 2, 0)
    for column = 0 to Control.listViewColumnCount(control) - 1
      if column > 0 then row.appendString("\t") end if
      _writeU32LE(item, 8, column)
      while true
        text[0] = 0
        text[1] = 0
        _writePtrLE(item, 24, nativeBytesPtr(text))
        _writeU32LE(item, 32, capacity)
        length = SendMessageW(control.handle, LVM_GETITEMTEXTW, index, nativeBytesPtr(item))
        if length < capacity - 1 or capacity >= 65536 then break end if
        capacity = capacity * 2
        text = bytes(capacity * 2, 0)
      end while
      row.appendString(decode16Z(text))
    end for
    return row.toString()
  end function

  /// Updates items maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param items Items consumed or updated by the operation.
  static function setItems(control, items)
    if control is void then return false end if
    if _isActionBar(control) then return Control._setActionBarItems(control, items) end if
    if control.kind == "TreeView" then return Control.setTreeItems(control, items) end if
    if Control.clearItems(control) == false then return false end if
    if control.kind == "ListView" or control.kind == "DataGrid" then
      rows = sb.StringBuilder.new()
      for each item in items
        row = item
        if typeof(item) == "array" then row = _joinText(item, "\t") end if
        if Control.addListViewItem(control, row) > 0 then rows.appendString("\n") end if
        rows.appendString(row)
      end for
      control.text = rows.toString()
      return true
    end if
    control.text = _joinText(items, "\n")
    if len(items) > 0 then
      for i = 0 to len(items) - 1
        Control.addItem(control, items[i])
      end for
    end if
    return true
  end function

  /// Returns selected index maintained by the minigui module.
  /// @param control control value consumed by this operation.
  static function getSelectedIndex(control)
    if control is void then return -1 end if
    if control.handle is void then return -1 end if
    if control.kind == "ComboBox" or control.kind == "EditableComboBox" then return SendMessageW(control.handle, CB_GETCURSEL, 0, 0) end if
    if control.kind == "ListBox" then return SendMessageW(control.handle, LB_GETCURSEL, 0, 0) end if
    if control.kind == "TabControl" then return SendMessageW(control.handle, TCM_GETCURSEL, 0, 0) end if
    if control.kind == "ListView" or control.kind == "DataGrid" then
      return SendMessageW(control.handle, LVM_GETNEXTITEM, -1, LVNI_SELECTED)
    end if
    if control.kind == "TreeView" then
      item = SendMessageW(control.handle, TVM_GETNEXTITEM, TVGN_CARET, 0)
      if item == 0 then return -1 end if
      parent = SendMessageW(control.handle, TVM_GETNEXTITEM, TVGN_PARENT, item)
      while parent != 0
        item = parent
        parent = SendMessageW(control.handle, TVM_GETNEXTITEM, TVGN_PARENT, item)
      end while
      index = 0
      previous = SendMessageW(control.handle, TVM_GETNEXTITEM, TVGN_PREVIOUS, item)
      while previous != 0
        index = index + 1
        previous = SendMessageW(control.handle, TVM_GETNEXTITEM, TVGN_PREVIOUS, previous)
      end while
      return index
    end if
    return -1
  end function

  /// Updates selected index maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param index Zero-based index of the affected item.
  static function setSelectedIndex(control, index)
    if control is void then return false end if
    if control.handle is void then return false end if
    if control.kind == "ComboBox" or control.kind == "EditableComboBox" then
      SendMessageW(control.handle, CB_SETCURSEL, index, 0)
      control.lastSelection = Control.getSelectedIndex(control)
      if control.kind == "EditableComboBox" then control.lastText = Control.getText(control) end if
      return true
    end if
    if control.kind == "ListBox" then
      SendMessageW(control.handle, LB_SETCURSEL, index, 0)
      control.lastSelection = Control.getSelectedIndex(control)
      return true
    end if
    if control.kind == "TabControl" then
      SendMessageW(control.handle, TCM_SETCURSEL, index, 0)
      control.lastSelection = Control.getSelectedIndex(control)
      global _activeApp
      if _activeApp is void == false then
        Control.updateTabPages(_activeApp, control)
      end if
      return true
    end if
    if control.kind == "TreeView" then
      global _mutedSelectionHandle
      previousMute = _mutedSelectionHandle
      _mutedSelectionHandle = control.handle
      item = 0
      if index >= 0 then
        item = SendMessageW(control.handle, TVM_GETNEXTITEM, TVGN_ROOT, 0)
        while index > 0 and item != 0
          item = SendMessageW(control.handle, TVM_GETNEXTITEM, TVGN_NEXT, item)
          index = index - 1
        end while
      end if
      SendMessageW(control.handle, TVM_SELECTITEM, TVGN_CARET, item)
      _mutedSelectionHandle = previousMute
      control.lastSelection = Control.getSelectedIndex(control)
      return true
    end if
    if control.kind == "ListView" or control.kind == "DataGrid" then
      global _mutedSelectionHandle
      previousMute = _mutedSelectionHandle
      _mutedSelectionHandle = control.handle
      item = bytes(56, 0)
      _writeU32LE(item, 16, LVIS_SELECTED | LVIS_FOCUSED)
      SendMessageW(control.handle, LVM_SETITEMSTATE, -1, nativeBytesPtr(item))
      if index >= 0 and index < SendMessageW(control.handle, LVM_GETITEMCOUNT, 0, 0) then
        _writeU32LE(item, 12, LVIS_SELECTED | LVIS_FOCUSED)
        SendMessageW(control.handle, LVM_SETITEMSTATE, index, nativeBytesPtr(item))
      end if
      _mutedSelectionHandle = previousMute
      control.lastSelection = Control.getSelectedIndex(control)
      return true
    end if
    return false
  end function

  /// Updates tab pages for the minigui workflow.
  /// @param app Application instance operated on by this call.
  /// @param tabControl tabControl value consumed by this operation.
  static function updateTabPages(app, tabControl)
    if app is void then return false end if
    if tabControl is void then return false end if
    if tabControl.kind != "TabControl" then return false end if
    hasTabPages = false
    if len(app.controls) > 0 then
      for p = 0 to len(app.controls) - 1
        pc = app.controls[p]
        if pc is void == false then
          if pc.kind == "TabPage" and pc.parent is void == false and pc.parent.handle == tabControl.handle then
            hasTabPages = true
          end if
        end if
      end for
    end if
    if hasTabPages and tabControl.handle is void == false then
      tabHeaderWidth = tabControl.width
      tabCount = SendMessageW(tabControl.handle, TCM_GETITEMCOUNT, 0, 0)
      if tabCount > 0 then
        tabRect = bytes(16, 0)
        if SendMessageW(tabControl.handle, TCM_GETITEMRECT, tabCount - 1, nativeBytesPtr(tabRect)) != 0 then
          tabHeaderWidth = _readI32LE(tabRect, 8) + 2
          if tabHeaderWidth < 1 then tabHeaderWidth = tabControl.width end if
          if tabHeaderWidth > tabControl.width then tabHeaderWidth = tabControl.width end if
        end if
      end if
      MoveWindow(tabControl.handle, tabControl.x, tabControl.y, tabHeaderWidth, 30, true)
    end if
    selected = Control.getSelectedIndex(tabControl)
    if selected < 0 then selected = tabControl.lastSelection end if
    if selected < 0 then selected = 0 end if
    tabControl.lastSelection = selected
    pageIndex = 0
    if len(app.controls) > 0 then
      for i = 0 to len(app.controls) - 1
        c = app.controls[i]
        if c is void == false then
          if c.parent is void == false and c.parent.handle == tabControl.handle then
            index = pageIndex
            if c.kind == "TabPage" then index = c.lastSelection end if
            pageVisible = index == selected
            Control.applyEffectiveVisible(c, pageVisible)
            for j = 0 to len(app.controls) - 1
              child = app.controls[j]
              if child is void == false then
                if Control.isDescendantOf(app, child, c) then
                  Control.applyEffectiveVisible(child, pageVisible)
                end if
              end if
            end for
            pageIndex = pageIndex + 1
          end if
        end if
      end for
    end if
    return true
  end function

  /// Performs the applyEffectiveVisible operation for the minigui control module.
  /// @param control control value consumed by this operation.
  /// @param parentVisible parentVisible value consumed by this operation.
  static function applyEffectiveVisible(control, parentVisible)
    if control is void then return false end if
    if control.handle is void then return false end if
    if parentVisible and control.visible then
      return ShowWindow(control.handle, SW_SHOW)
    end if
    return ShowWindow(control.handle, 0)
  end function

  /// Returns whether descendant of satisfies the required condition.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param ancestor ancestor value consumed by this operation.
  static function isDescendantOf(app, control, ancestor)
    if app is void then return false end if
    if control is void then return false end if
    if ancestor is void then return false end if
    current = control
    safety = 0
    while current is void == false and safety < 64
      safety = safety + 1
      if current.parent is void then return false end if
      if current.parent.handle == ancestor.handle then return true end if
      parentHandle = current.parent.handle
      foundParent = void
      if len(app.controls) > 0 then
        for i = 0 to len(app.controls) - 1
          maybeParent = app.controls[i]
          if maybeParent is void == false then
            if maybeParent.handle == parentHandle then foundParent = maybeParent end if
          end if
        end for
      end if
      current = foundParent
    end while
    return false
  end function

  /// Updates scroll viewer for the minigui workflow.
  /// @param app Application instance operated on by this call.
  /// @param scrollViewer scrollViewer value consumed by this operation.
  static function updateScrollViewer(app, scrollViewer)
    if app is void then return false end if
    if scrollViewer is void then return false end if
    if scrollViewer.kind != "ScrollViewer" then return false end if
    state = scrollViewer.scrollViewer
    maxRight = 0
    maxBottom = 0
    for each child in app.controls
      if child is void or child.parent is void then continue end if
      if child.parent.handle != scrollViewer.handle then continue end if
      right = child.x + child.width + 8
      bottom = child.y + child.height + 8
      if right > maxRight then maxRight = right end if
      if bottom > maxBottom then maxBottom = bottom end if
    end for
    if state.horizontal then
      state.maximumX = maxRight - scrollViewer.width
      if state.maximumX < 0 then state.maximumX = 0 end if
      if state.x > state.maximumX then state.x = state.maximumX end if
      SetScrollRange(scrollViewer.handle, SB_HORZ, 0, state.maximumX, true)
    end if
    if state.vertical then
      state.maximumY = maxBottom - scrollViewer.height
      if state.maximumY < 0 then state.maximumY = 0 end if
      if state.y > state.maximumY then state.y = state.maximumY end if
      SetScrollRange(scrollViewer.handle, SB_VERT, 0, state.maximumY, true)
    end if
    return Control._applyScrollViewer(app, scrollViewer)
  end function

  /// Performs the scrollViewerTo operation for the minigui control module.
  /// @param app Application instance operated on by this call.
  /// @param scrollViewer scrollViewer value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  static function scrollViewerTo(app, scrollViewer, value)
    if app is void then return false end if
    if scrollViewer is void then return false end if
    if scrollViewer.kind != "ScrollViewer" then return false end if
    state = scrollViewer.scrollViewer
    if state.vertical then return Control._scrollViewerAxisTo(app, scrollViewer, SB_VERT, value) end if
    if state.horizontal then return Control._scrollViewerAxisTo(app, scrollViewer, SB_HORZ, value) end if
    return true
  end function

  /// @internal
  static function _scrollViewerAxisTo(app, scrollViewer, bar, value)
    state = scrollViewer.scrollViewer
    if value < 0 then value = 0 end if
    if bar == SB_VERT then
      if value > state.maximumY then value = state.maximumY end if
      if state.y == value then return true end if
      state.y = value
    else
      if value > state.maximumX then value = state.maximumX end if
      if state.x == value then return true end if
      state.x = value
    end if
    Control._applyScrollViewer(app, scrollViewer)
    RedrawWindow(scrollViewer.handle, void, void, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW)
    return true
  end function

  /// @internal
  static function _applyScrollViewer(app, scrollViewer)
    state = scrollViewer.scrollViewer
    scrollViewer.scrollMin = 0
    if state.vertical then
      scrollViewer.scrollMax = state.maximumY
      scrollViewer.scrollValue = state.y
      SetScrollPos(scrollViewer.handle, SB_VERT, state.y, true)
    else
      scrollViewer.scrollMax = state.maximumX
      scrollViewer.scrollValue = state.x
    end if
    if state.horizontal then SetScrollPos(scrollViewer.handle, SB_HORZ, state.x, true) end if
    for each child in app.controls
      if child is void or child.parent is void then continue end if
      if child.parent.handle == scrollViewer.handle then
        Control.moveCurrent(child, child.x, child.y, child.width, child.height)
      end if
    end for
    return true
  end function

  /// Returns selected text maintained by the minigui module.
  /// @param control control value consumed by this operation.
  static function getSelectedText(control)
    if control is void then return "" end if
    if control.handle is void then return "" end if
    if control.kind == "TreeView" then return Control.getTreeViewSelectedText(control) end if
    if control.kind == "ListView" or control.kind == "DataGrid" then return Control.getListViewSelectedText(control) end if
    idx = Control.getSelectedIndex(control)
    if idx < 0 then return "" end if
    if control.kind == "TabControl" then
      textBytes = bytes(8192, 0)
      item = bytes(40, 0)
      _writeU32LE(item, 0, TCIF_TEXT)
      _writePtrLE(item, 16, nativeBytesPtr(textBytes))
      _writeU32LE(item, 24, 4096)
      if SendMessageW(control.handle, TCM_GETITEMW, idx, nativeBytesPtr(item)) == 0 then return "" end if
      return decode16Z(textBytes)
    end if
    msgLen = LB_GETTEXTLEN
    msgText = LB_GETTEXT
    if control.kind == "ComboBox" or control.kind == "EditableComboBox" then
      msgLen = CB_GETLBTEXTLEN
      msgText = CB_GETLBTEXT
    else if control.kind != "ListBox" then
      return ""
    end if
    n = SendMessageW(control.handle, msgLen, idx, 0)
    if n <= 0 then return "" end if
    buf = bytes((n + 2) * 2, 0)
    SendMessageW(control.handle, msgText, idx, nativeBytesPtr(buf))
    text = decode16Z(buf)
    if typeof(text) == "string" then return text end if
    return ""
  end function

  /// Updates value range maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param minimum minimum value consumed by this operation.
  /// @param maximum maximum value consumed by this operation.
  static function setValueRange(control, minimum, maximum)
    if control is void then return false end if
    if control.kind == "NumberBox" or control.kind == "SpinBox" then
      control.scrollMin = minimum
      control.scrollMax = maximum
      if control.kind == "SpinBox" and control.baseClientHeight != 0 then
        SendMessageW(control.baseClientHeight, UDM_SETRANGE32, minimum, maximum)
      end if
      return true
    end if
    if control.kind == "ProgressBar" then
      control.scrollMin = minimum
      control.scrollMax = maximum
      if control.scrollValue < minimum then control.scrollValue = minimum end if
      if control.scrollValue > maximum then control.scrollValue = maximum end if
      if control.handle is void then return false end if
      SendMessageW(control.handle, PBM_SETRANGE32, minimum, maximum)
      SendMessageW(control.handle, PBM_SETPOS, control.scrollValue, 0)
      return true
    end if
    return Control.setScrollRange(control, minimum, maximum)
  end function

  /// Sets the limits for a numeric or range control.
  /// @param control Native control to update.
  /// @param minimum Lower limit of the value.
  /// @param maximum Upper limit of the value.
  static function setRange(control, minimum, maximum)
    return Control.setValueRange(control, minimum, maximum)
  end function

  /// Updates value maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  static function setValue(control, value)
    if control is void then return false end if
    if control.kind == "NumberBox" or control.kind == "SpinBox" then
      if value < control.scrollMin then value = control.scrollMin end if
      if value > control.scrollMax then value = control.scrollMax end if
      control.scrollValue = value
      text = "" + value
      if control.kind == "SpinBox" and control.baseClientHeight != 0 then
        control.lastText = text
        SendMessageW(control.baseClientHeight, UDM_SETPOS32, 0, value)
      end if
      return Control.setText(control, text)
    end if
    if control.kind == "ProgressBar" then
      if value < control.scrollMin then value = control.scrollMin end if
      if value > control.scrollMax then value = control.scrollMax end if
      control.scrollValue = value
      if control.handle is void then return false end if
      SendMessageW(control.handle, PBM_SETPOS, value, 0)
      return true
    end if
    return Control.setScrollValue(control, value)
  end function

  /// Returns value maintained by the minigui module.
  /// @param control control value consumed by this operation.
  static function getValue(control)
    if control is void then return 0 end if
    if control.kind == "NumberBox" or control.kind == "SpinBox" then
      return _inputNumber(Control.getText(control))
    end if
    if control.kind == "ProgressBar" then return control.scrollValue end if
    return Control.getScrollValue(control)
  end function

  /// Updates scroll range maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param minimum minimum value consumed by this operation.
  /// @param maximum maximum value consumed by this operation.
  static function setScrollRange(control, minimum, maximum)
    if control is void then return false end if
    control.scrollMin = minimum
    control.scrollMax = maximum
    if control.scrollValue < minimum then control.scrollValue = minimum end if
    if control.scrollValue > maximum then control.scrollValue = maximum end if
    if control.handle is void then return false end if
    if control.kind == "ScrollBar" then
      SendMessageW(control.handle, SBM_SETRANGE, minimum, maximum)
      SendMessageW(control.handle, SBM_SETPOS, control.scrollValue, 1)
      return true
    end if
    if control.kind == "Slider" then
      SendMessageW(control.handle, TBM_SETRANGEMIN, 1, minimum)
      SendMessageW(control.handle, TBM_SETRANGEMAX, 1, maximum)
      SendMessageW(control.handle, TBM_SETPOS, 1, control.scrollValue)
      return true
    end if
    return false
  end function

  /// Updates scroll steps maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param smallStep smallStep value consumed by this operation.
  /// @param largeStep largeStep value consumed by this operation.
  static function setScrollSteps(control, smallStep, largeStep)
    if control is void then return false end if
    if smallStep <= 0 then smallStep = 1 end if
    if largeStep <= 0 then largeStep = 10 end if
    control.smallStep = smallStep
    control.largeStep = largeStep
    if control.handle is void then return true end if
    if control.kind == "Slider" then
      SendMessageW(control.handle, TBM_SETLINESIZE, 0, smallStep)
      SendMessageW(control.handle, TBM_SETPAGESIZE, 0, largeStep)
    end if
    return true
  end function

  /// Sets the line step and corresponding page step of a numeric control.
  /// @param control Numeric or scroll control to update.
  /// @param step Requested line step.
  static function setStep(control, step)
    if step < 1 then step = 1 end if
    return Control.setScrollSteps(control, step, step * 10)
  end function

  /// Updates scroll value maintained by the minigui module.
  /// @param control control value consumed by this operation.
  /// @param value Value consumed or transformed by the operation.
  static function setScrollValue(control, value)
    if control is void then return false end if
    if control.kind == "ScrollViewer" then
      root = Control._rootControl(control)
      return Control.scrollViewerTo(_appForWindow(root.handle), control, value)
    end if
    if value < control.scrollMin then value = control.scrollMin end if
    if value > control.scrollMax then value = control.scrollMax end if
    control.scrollValue = value
    if control.handle is void then return false end if
    if control.kind == "ScrollBar" then
      SendMessageW(control.handle, SBM_SETPOS, value, 1)
      return true
    end if
    if control.kind == "Slider" then
      SendMessageW(control.handle, TBM_SETPOS, 1, value)
      return true
    end if
    return false
  end function

  /// Returns scroll value maintained by the minigui module.
  /// @param control control value consumed by this operation.
  static function getScrollValue(control)
    if control is void then return 0 end if
    if control.handle is void then return control.scrollValue end if
    if control.kind == "Slider" then
      valueSlider = SendMessageW(control.handle, TBM_GETPOS, 0, 0)
      control.scrollValue = valueSlider
      return valueSlider
    end if
    if control.kind != "ScrollBar" then return control.scrollValue end if
    value = SendMessageW(control.handle, SBM_GETPOS, 0, 0)
    control.scrollValue = value
    return value
  end function
end struct

/// Represents the events data used by the minigui module.
struct Events
  /// Performs the bindLoad operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param window window value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindLoad(app, window, callback, context)
    app.loadBindings = app.loadBindings + [Binding(window, callback, context, "load")]
    return window
  end function

  /// Performs the bindClose operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param window window value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindClose(app, window, callback, context)
    app.closeBindings = app.closeBindings + [Binding(window, callback, context, "close")]
    return window
  end function

  /// Performs the bindResized operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param window window value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindResized(app, window, callback, context)
    app.resizeBindings = app.resizeBindings + [Binding(window, callback, context, "resized")]
    return window
  end function

  /// Performs the bindClick operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindClick(app, control, callback, context)
    app.clickBindings = app.clickBindings + [Binding(control, callback, context, "click")]
    return control
  end function

  /// Performs the bindClicked operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindClicked(app, control, callback, context)
    app.clickBindings = app.clickBindings + [Binding(control, callback, context, "clicked")]
    return control
  end function

  /// Performs the bindTextEvent operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  /// @param eventType eventType value consumed by this operation.
  static function bindTextEvent(app, control, callback, context, eventType)
    app.textBindings = app.textBindings + [Binding(control, callback, context, eventType)]
    if control is void == false then
      control.lastText = Control.getText(control)
    end if
    return control
  end function

  /// Performs the bindTextChanged operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindTextChanged(app, control, callback, context)
    return Events.bindTextEvent(app, control, callback, context, "textChanged")
  end function

  /// Performs the bindSelectionEvent operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  /// @param eventType eventType value consumed by this operation.
  static function bindSelectionEvent(app, control, callback, context, eventType)
    app.selectionBindings = app.selectionBindings + [Binding(control, callback, context, eventType)]
    if control is void == false then
      control.lastSelection = Control.getSelectedIndex(control)
    end if
    return control
  end function

  /// Performs the bindSelectionChanged operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindSelectionChanged(app, control, callback, context)
    return Events.bindSelectionEvent(app, control, callback, context, "selectionChanged")
  end function

  /// Performs the bindSelected operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindSelected(app, control, callback, context)
    return Events.bindSelectionEvent(app, control, callback, context, "selected")
  end function

  /// Performs the bindScrollEvent operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  /// @param eventType eventType value consumed by this operation.
  static function bindScrollEvent(app, control, callback, context, eventType)
    app.scrollBindings = app.scrollBindings + [Binding(control, callback, context, eventType)]
    if control is void == false then
      control.scrollValue = Control.getScrollValue(control)
    end if
    return control
  end function

  /// Performs the bindScrollChanged operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindScrollChanged(app, control, callback, context)
    return Events.bindScrollEvent(app, control, callback, context, "scrollChanged")
  end function

  /// Performs the bindValueChanged operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindValueChanged(app, control, callback, context)
    if control is void == false then
      if control.kind == "ComboBox" or control.kind == "EditableComboBox" or control.kind == "ListBox" or control.kind == "TabControl" or control.kind == "TreeView" or control.kind == "ListView" or control.kind == "DataGrid" then
        return Events.bindSelectionEvent(app, control, callback, context, "valueChanged")
      end if
      if control.kind == "ScrollBar" or control.kind == "Slider" or control.kind == "ProgressBar" or control.kind == "ScrollViewer" then
        return Events.bindScrollEvent(app, control, callback, context, "valueChanged")
      end if
    end if
    return Events.bindTextEvent(app, control, callback, context, "valueChanged")
  end function

  /// Performs the bindChanged operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindChanged(app, control, callback, context)
    if control is void == false then
      if control.kind == "EditableComboBox" then Events.bindTextEvent(app, control, callback, context, "changed") end if
      if control.kind == "ComboBox" or control.kind == "EditableComboBox" or control.kind == "ListBox" or control.kind == "TabControl" or control.kind == "TreeView" or control.kind == "ListView" or control.kind == "DataGrid" then
        return Events.bindSelectionEvent(app, control, callback, context, "changed")
      end if
      if control.kind == "ScrollBar" or control.kind == "Slider" or control.kind == "ProgressBar" or control.kind == "ScrollViewer" then
        return Events.bindScrollEvent(app, control, callback, context, "changed")
      end if
    end if
    return Events.bindTextEvent(app, control, callback, context, "changed")
  end function

  /// Performs the bindChange operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindChange(app, control, callback, context)
    if control is void == false then
      if control.kind == "EditableComboBox" then Events.bindTextEvent(app, control, callback, context, "change") end if
      if control.kind == "ComboBox" or control.kind == "EditableComboBox" or control.kind == "ListBox" or control.kind == "TabControl" or control.kind == "TreeView" or control.kind == "ListView" or control.kind == "DataGrid" then
        return Events.bindSelectionEvent(app, control, callback, context, "change")
      end if
      if control.kind == "ScrollBar" or control.kind == "Slider" or control.kind == "ProgressBar" or control.kind == "ScrollViewer" then
        return Events.bindScrollEvent(app, control, callback, context, "change")
      end if
    end if
    return Events.bindTextEvent(app, control, callback, context, "change")
  end function

  /// Performs the bindFocus operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindFocus(app, control, callback, context)
    app.focusBindings = app.focusBindings + [Binding(control, callback, context, "focus")]
    return control
  end function

  /// Performs the bindBlur operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param callback Callback invoked when the operation completes or the event occurs.
  /// @param context Context that carries state for the operation.
  static function bindBlur(app, control, callback, context)
    app.blurBindings = app.blurBindings + [Binding(control, callback, context, "blur")]
    return control
  end function

  /// Runs a handler on Enter in a single-line input or Ctrl+Enter in a multiline input.
  /// @param app Application that owns the control.
  /// @param control Input control that emits the event.
  /// @param callback Function to call.
  /// @param context Handler context.
  static function bindSubmit(app, control, callback, context)
    return Events._bindInput(app, control, callback, context, "submit")
  end function

  /// Runs a cancellable validation handler before submitting an input or on blur.
  /// @param app Application that owns the control.
  /// @param control Input control to validate.
  /// @param callback Function to call.
  /// @param context Handler context.
  static function bindValidating(app, control, callback, context)
    return Events._bindInput(app, control, callback, context, "validating")
  end function

  /// Runs a handler after input validation succeeds.
  /// @param app Application that owns the control.
  /// @param control Input control that was validated.
  /// @param callback Function to call.
  /// @param context Handler context.
  static function bindValidated(app, control, callback, context)
    return Events._bindInput(app, control, callback, context, "validated")
  end function

  /// @internal
  static function _bindInput(app, control, callback, context, kind)
    if control is void or typeof(control) == "error" then return control end if
    app.inputBindings = app.inputBindings + [Binding(control, callback, context, kind)]
    return control
  end function

  /// @internal
  static function _inputByHandle(app, hwnd)
    if app is void then return void end if
    for each binding in app.inputBindings
      if binding.control.handle == hwnd then return binding.control end if
    end for
    return void
  end function

  /// @internal
  static function _inputForReturn(app, hwnd)
    control = Events._inputByHandle(app, hwnd)
    if control is void then return void end if
    if control.kind == "TextArea" or control.kind == "RichTextBox" or control.kind == "CodeEditor" then
      if (GetKeyState(VK_CONTROL) & 32768) == 0 then return void end if
    end if
    return control
  end function

  /// @internal
  static function _emitInput(app, control, kind, value)
    for each binding in app.inputBindings
      if binding.control == control and binding.eventType == kind then
        event = Event(control, kind, void, value, false)
        binding.callback(binding.context, event)
        if event.cancel and kind == "validating" then return false end if
      end if
    end for
    return true
  end function

  /// @internal
  static function _validateInput(app, control, value)
    if Events._emitInput(app, control, "validating", value) == false then return false end if
    Events._emitInput(app, control, "validated", value)
    return true
  end function

  /// @internal
  static function _submitInput(app, hwnd)
    control = Events._inputForReturn(app, hwnd)
    if control is void then return false end if
    value = Control.getText(control)
    if Events._validateInput(app, control, value) then Events._emitInput(app, control, "submit", value) end if
    return true
  end function

  /// @internal
  static function _submitComboEdit(app, hwnd)
    if app is void then return false end if
    for each binding in app.inputBindings
      control = binding.control
      if control.kind == "EditableComboBox" and IsChild(control.handle, hwnd) then
        if SendMessageW(control.handle, CB_GETDROPPEDSTATE, 0, 0) != 0 then return false end if
        return Events._submitInput(app, control.handle)
      end if
    end for
    return false
  end function

  /// @internal
  static function _validateOnBlur(app, hwnd)
    control = Events._inputByHandle(app, hwnd)
    if control is void == false then Events._validateInput(app, control, Control.getText(control)) end if
  end function

  /// Performs the dispatch operation for the minigui events module.
  /// @param binding binding value consumed by this operation.
  /// @param eventType eventType value consumed by this operation.
  /// @param oldValue oldValue value consumed by this operation.
  /// @param newValue newValue value consumed by this operation.
  static function dispatch(binding, eventType, oldValue, newValue)
    if binding is void then return void end if
    ev = Event(binding.control, eventType, oldValue, newValue, false)
    return binding.callback(binding.context, ev)
  end function

  /// @internal
  static function _dispatchBound(bindings, control, oldValue, newValue)
    handled = false
    for each binding in bindings
      if binding.control == control then
        Events.dispatch(binding, binding.eventType, oldValue, newValue)
        handled = true
      end if
    end for
    return handled
  end function

  /// @internal
  static function _dispatchTextChange(app, control, oldText, newText)
    control.lastText = newText
    if oldText == newText then return false end if
    if control.kind != "SpinBox" and control.kind != "NumberBox" then
      return Events._dispatchBound(app.textBindings, control, oldText, newText)
    end if
    oldNumber = _inputNumber(oldText)
    newNumber = _inputNumber(newText)
    for each binding in app.textBindings
      if binding.control == control and binding.eventType != "valueChanged" then
        Events.dispatch(binding, binding.eventType, oldText, newText)
      end if
    end for
    if oldNumber != newNumber then
      for each binding in app.textBindings
        if binding.control == control and binding.eventType == "valueChanged" then
          Events.dispatch(binding, "valueChanged", oldNumber, newNumber)
        end if
      end for
    end if
    return true
  end function

  /// Finds window by handle used by the minigui module.
  /// @param app Application instance operated on by this call.
  /// @param hwnd hwnd value consumed by this operation.
  static function findWindowByHandle(app, hwnd)
    if app is void then return void end if
    if len(app.windows) == 0 then return void end if
    for i = 0 to len(app.windows) - 1
      w = app.windows[i]
      if w is void == false and w.handle == hwnd then return w end if
    end for
    return void
  end function

  /// Performs the dispatchLoad operation for the minigui events module.
  /// @param window window value consumed by this operation.
  static function dispatchLoad(window)
    global _activeApp
    if _activeApp is void then return false end if
    bindings = _activeApp.loadBindings
    handled = false
    for each b in bindings
      if b.control == window then
        Events.dispatch(b, "load", void, void)
        handled = true
      end if
    end for
    return handled
  end function

  /// Performs the dispatchClose operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param window window value consumed by this operation.
  static function dispatchClose(app, window)
    if app is void then return false end if
    if len(app.closeBindings) == 0 then return false end if
    handled = false
    for i = 0 to len(app.closeBindings) - 1
      b = app.closeBindings[i]
      if b.control == window then
        ev = Event(window, "close", void, void, false)
        b.callback(b.context, ev)
        if ev.cancel then return true end if
        handled = true
      end if
    end for
    return false
  end function

  /// Performs the dispatchResize operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param window window value consumed by this operation.
  /// @param oldValue oldValue value consumed by this operation.
  /// @param newValue newValue value consumed by this operation.
  static function dispatchResize(app, window, oldValue, newValue)
    if app is void then return false end if
    if len(app.resizeBindings) == 0 then return false end if
    for i = 0 to len(app.resizeBindings) - 1
      b = app.resizeBindings[i]
      if b.control == window then
        Events.dispatch(b, "resized", oldValue, newValue)
      end if
    end for
    return false
  end function

  /// Performs the controlByHandle operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  static function controlByHandle(app, hwndControl)
    if app is void then return void end if
    if len(app.controls) > 0 then
      for i = 0 to len(app.controls) - 1
        c = app.controls[i]
        if c is void == false then
          if c.handle == hwndControl then return c end if
        end if
      end for
    end if
    return void
  end function

  /// Performs the dispatchControlTextBindings operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param control control value consumed by this operation.
  /// @param eventType eventType value consumed by this operation.
  /// @param oldValue oldValue value consumed by this operation.
  /// @param newValue newValue value consumed by this operation.
  static function dispatchControlTextBindings(app, control, eventType, oldValue, newValue)
    if app is void then return false end if
    return Events._dispatchBound(app.textBindings, control, oldValue, newValue)
  end function

  /// Performs the beginSplitterDrag operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  static function beginSplitterDrag(app, hwndControl, x, y)
    c = Events.controlByHandle(app, hwndControl)
    if c is void then return false end if
    if c.kind != "Splitter" then return false end if
    global _dragSplitter
    global _dragSplitterStartX
    global _dragSplitterStartY
    global _dragSplitterOriginX
    global _dragSplitterOriginY
    _dragSplitter = c
    _dragSplitterStartX = x
    _dragSplitterStartY = y
    _dragSplitterOriginX = c.x
    _dragSplitterOriginY = c.y
    SetCapture(hwndControl)
    return true
  end function

  /// Performs the dragSplitter operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param flags Bit flags controlling the operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  static function dragSplitter(app, hwndControl, flags, x, y)
    global _dragSplitter
    if _dragSplitter is void then return false end if
    if (flags & MK_LBUTTON) == 0 then
      ReleaseCapture()
      _dragSplitter = void
      return false
    end if
    c = _dragSplitter
    if c.handle != hwndControl then return false end if
    global _dragSplitterStartX
    global _dragSplitterStartY
    global _dragSplitterOriginX
    global _dragSplitterOriginY
    oldValue = c.scrollValue
    newX = _dragSplitterOriginX
    newY = _dragSplitterOriginY
    orientation = Control.splitterOrientation(c)
    if orientation == "vertical" then
      newX = _dragSplitterOriginX + x - _dragSplitterStartX
      if newX < 0 then newX = 0 end if
      c.scrollValue = newX
    else
      newY = _dragSplitterOriginY + y - _dragSplitterStartY
      if newY < 0 then newY = 0 end if
      c.scrollValue = newY
    end if
    Control.resizeSplitterTargets(app, c, c.x, c.y, newX, newY)
    Control.setBounds(c, newX, newY, c.width, c.height)
    if oldValue != c.scrollValue then
      Events.dispatchControlTextBindings(app, c, "changed", oldValue, c.scrollValue)
    end if
    return true
  end function

  /// Performs the endSplitterDrag operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  static function endSplitterDrag(app, hwndControl)
    global _dragSplitter
    if _dragSplitter is void then return false end if
    if _dragSplitter.handle != hwndControl then return false end if
    ReleaseCapture()
    _dragSplitter = void
    return true
  end function

  /// Performs the beginDataGridEdit operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  static function beginDataGridEdit(app, hwndControl, x, y)
    grid = Events.controlByHandle(app, hwndControl)
    if grid is void then return false end if
    if grid.kind != "DataGrid" then return false end if
    if Control.isEditable(grid) == false then return false end if
    count = SendMessageW(grid.handle, LVM_GETITEMCOUNT, 0, 0)
    if count <= 0 then return false end if
    hit = Control.listViewHitTest(grid, x, y)
    row = hit[0]
    column = hit[1]
    if row < 0 then return false end if
    if row >= count then return false end if
    if column < 0 then column = 0 end if
    cellRect = Control.listViewCellRect(grid, row, column)
    editorX = cellRect[0]
    editorY = cellRect[1]
    columnWidth = cellRect[2]
    editorHeight = cellRect[3]
    if columnWidth < 20 then columnWidth = 20 end if
    if editorHeight < 18 then editorHeight = 20 end if
    text = Control.getCellText(grid, row, column)
    global _dataGridEditor
    global _dataGridEditGrid
    global _dataGridEditRow
    global _dataGridEditColumn
    global _dataGridEditOriginal
    if _dataGridEditor != 0 then Events.commitDataGridEdit(app, _dataGridEditor, false) end if
    editId = app.nextNativeId
    app.nextNativeId = app.nextNativeId + 1
    editor = CreateWindowExW(0, "EDIT", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL, editorX, editorY, columnWidth, editorHeight, grid.handle, editId, void, void)
    if editor == 0 then return false end if
    _installWindowProc(editor)
    _dataGridEditor = editor
    _dataGridEditGrid = grid
    _dataGridEditRow = row
    _dataGridEditColumn = column
    _dataGridEditOriginal = text
    SetFocus(editor)
    return true
  end function

  /// Performs the commitDataGridEdit operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param cancel cancel value consumed by this operation.
  static function commitDataGridEdit(app, hwndControl, cancel)
    global _dataGridEditor
    if _dataGridEditor == 0 then return false end if
    if hwndControl != _dataGridEditor then return false end if
    global _dataGridEditGrid
    global _dataGridEditRow
    global _dataGridEditColumn
    global _dataGridEditOriginal
    editor = _dataGridEditor
    grid = _dataGridEditGrid
    row = _dataGridEditRow
    column = _dataGridEditColumn
    original = _dataGridEditOriginal
    _dataGridEditor = 0
    _dataGridEditGrid = void
    _dataGridEditRow = -1
    _dataGridEditColumn = -1
    _dataGridEditOriginal = ""
    if cancel == false then
      newText = _getWindowText(editor)
      if newText != original then
        if Control.setCellText(grid, row, column, newText) then
          for each binding in app.selectionBindings
            kind = binding.eventType
            if binding.control == grid and (kind == "valueChanged" or kind == "changed" or kind == "change") then
              Events.dispatch(binding, kind, [row, column], newText)
            end if
          end for
        end if
      end if
    end if
    DestroyWindow(editor)
    return true
  end function

  /// Performs the dispatchFocusByHandle operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param focused focused value consumed by this operation.
  static function dispatchFocusByHandle(app, hwndControl, focused)
    if app is void then return false end if
    bindings = app.blurBindings
    eventType = "blur"
    if focused then
      bindings = app.focusBindings
      eventType = "focus"
    end if
    handled = false
    if len(bindings) > 0 then
      for i = 0 to len(bindings) - 1
        b = bindings[i]
        c = b.control
        if c is void == false then
          if c.handle == hwndControl then
            Events.dispatch(b, eventType, false, true)
            handled = true
          end if
        end if
      end for
    end if
    return handled
  end function

  /// Performs the dispatchNotify operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param nativeId Identifier of native.
  /// @param code code value consumed by this operation.
  /// @param lParam lParam value consumed by this operation.
  static function dispatchNotify(app, hwndControl, nativeId, code, lParam)
    if app is void then return false end if
    if code == DTN_DATETIMECHANGE or code == MCN_SELCHANGE then
      control = Events.controlByHandle(app, hwndControl)
      if control is void == false then
        previous = control.lastText
        value = Control.getText(control)
        if previous != value then
          control.lastText = value
          Events.dispatchControlTextBindings(app, control, "textChanged", previous, value)
        end if
        return true
      end if
    end if
    if code == TVN_SELCHANGEDW or code == LVN_ITEMCHANGED then
      control = Events.controlByHandle(app, hwndControl)
      if control is void then return false end if
      global _mutedSelectionHandle
      if _mutedSelectionHandle == hwndControl then return true end if
      if control.kind == "TreeView" then
        previous = control.lastSelection
        control.lastSelection = Control.getSelectedIndex(control)
        value = Control.getTreeViewSelectedText(control)
        if value == "" then value = control.lastSelection end if
        Events._dispatchBound(app.selectionBindings, control, previous, value)
        return true
      end if
      if control.kind == "ListView" or control.kind == "DataGrid" then
        return Events._dispatchListSelection(app, control)
      end if
    end if
    if code == UDN_DELTAPOS then
      for each control in app.controls
        if control.kind != "SpinBox" or control.baseClientHeight != hwndControl then continue end if
        if (GetWindowLongPtrW(control.handle, GWL_STYLE) & ES_READONLY) != 0 then return true end if
        if lParam == 0 then return true end if
        notification = bytes(32, 0)
        RtlMoveMemory(notification, lParam, 32)
        delta = _readS32LE(notification, 28)
        if delta == 0 then return true end if
        oldText = Control.getText(control)
        step = control.smallStep
        if delta < 0 then step = -step end if
        Control.setValue(control, _inputNumber(oldText) + step)
        Events._dispatchTextChange(app, control, oldText, Control.getText(control))
        return true
      end for
    end if
    if code == TCN_SELCHANGE then
      return Events.dispatchTabChangedByHandle(app, hwndControl)
    end if
    return false
  end function

  /// Performs the dispatchClickByHandle operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  static function dispatchClickByHandle(app, hwndControl, x)
    if app is void then return false end if
    if len(app.clickBindings) == 0 then return false end if
    for i = 0 to len(app.clickBindings) - 1
      b = app.clickBindings[i]
      c = b.control
      if c is void == false then
        if c.handle == hwndControl then
          clickValue = true
          if _isActionBar(c) then
            clickValue = Control._actionBarItemAtClick(c, x)
            if clickValue is void then return true end if
          else if c.kind == "FilePicker" then
            clickValue = Dialog.pickOpenFile(app, _itemTextAt(c.lastText, 0), _itemTextAt(c.lastText, 1))
          else if c.kind == "FolderPicker" then
            clickValue = Dialog.pickFolder(app, c.lastText)
          else if c.kind == "ColorPicker" then
            clickValue = Dialog.pickColor(app, _itemTextAt(c.lastText, 0), _itemTextAt(c.lastText, 1))
          end if
          Events._dispatchBound(app.clickBindings, c, false, clickValue)
          return true
        end if
      end if
    end for
    return false
  end function

  /// Performs the dispatchContextMenu operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  static function dispatchContextMenu(app, hwndControl, x, y)
    if app is void then return false end if
    if len(app.controls) == 0 then return false end if
    for i = 0 to len(app.controls) - 1
      c = app.controls[i]
      if c is void == false then
        if c.kind == "ContextMenu" and c.parent is void == false and c.parent.handle == hwndControl then
          point = bytes(8, 0)
          _writeU32LE(point, 0, x)
          _writeU32LE(point, 4, y)
          ClientToScreen(hwndControl, point)
          screenX = _readI32LE(point, 0)
          screenY = _readI32LE(point, 4)
          command = TrackPopupMenuEx(c.handle, TPM_RETURNCMD | TPM_RIGHTBUTTON, screenX, screenY, hwndControl, void)
          if command <= 0 then return true end if
          itemText = _itemTextAt(c.lastText, command - 1)
          Events._dispatchBound(app.clickBindings, c, false, itemText)
          return true
        end if
      end if
    end for
    return false
  end function

  /// Returns whether control kind satisfies the required condition.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param kind kind value consumed by this operation.
  static function isControlKind(app, hwndControl, kind)
    if app is void then return false end if
    if len(app.controls) > 0 then
      for i = 0 to len(app.controls) - 1
        c = app.controls[i]
        if c is void == false then
          if c.handle == hwndControl and c.kind == kind then return true end if
        end if
      end for
    end if
    return false
  end function

  /// Performs the dispatchTabChangedByHandle operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  static function dispatchTabChangedByHandle(app, hwndControl)
    c = Events.controlByHandle(app, hwndControl)
    if c is void then return false end if
    if c.kind != "TabControl" then return false end if
    oldValue = c.lastSelection
    newValue = Control.getSelectedIndex(c)
    if newValue < 0 or newValue == oldValue then return true end if
    c.lastSelection = newValue
    Control.updateTabPages(app, c)
    Events._dispatchBound(app.selectionBindings, c, oldValue, newValue)
    return true
  end function

  /// Performs the dispatchTabClickedByHandle operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param x Horizontal coordinate used by the operation.
  /// @param y Vertical coordinate used by the operation.
  static function dispatchTabClickedByHandle(app, hwndControl, x, y)
    c = Events.controlByHandle(app, hwndControl)
    if c is void then return false end if
    if c.kind != "TabControl" then return false end if
    hit = bytes(12, 0)
    _writeU32LE(hit, 0, x)
    _writeU32LE(hit, 4, y)
    index = SendMessageW(c.handle, TCM_HITTEST, 0, nativeBytesPtr(hit))
    if index < 0 then return false end if
    SendMessageW(c.handle, TCM_SETCURSEL, index, 0)
    return Events.dispatchTabChangedByHandle(app, hwndControl)
  end function

  /// @internal
  static function _dispatchListSelection(app, control)
    previous = control.lastSelection
    index = Control.getSelectedIndex(control)
    if previous != index then
      control.lastSelection = index
      value = Control.getListViewSelectedText(control)
      if value == "" then value = index end if
      Events._dispatchBound(app.selectionBindings, control, previous, value)
    end if
    return true
  end function

  /// Performs the dispatchScrollViewer operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param hwndControl hwndControl value consumed by this operation.
  /// @param code code value consumed by this operation.
  /// @param pos pos value consumed by this operation.
  /// @param bar Scrollbar axis or -1 to use the viewer's primary axis.
  static function dispatchScrollViewer(app, hwndControl, code, pos, bar = -1)
    if app is void then return false end if
    c = Events.controlByHandle(app, hwndControl)
    if c is void then return false end if
    if c.kind != "ScrollViewer" then return false end if
    state = c.scrollViewer
    if bar == -1 then
      bar = SB_HORZ
      if state.vertical then bar = SB_VERT end if
    end if
    if bar == SB_VERT and state.vertical == false then return false end if
    if bar == SB_HORZ and state.horizontal == false then return false end if
    oldValue = state.x
    maximum = state.maximumX
    if bar == SB_VERT then
      oldValue = state.y
      maximum = state.maximumY
    end if
    newValue = oldValue
    if code == SB_LINEUP then newValue = oldValue - c.smallStep end if
    if code == SB_LINEDOWN then newValue = oldValue + c.smallStep end if
    if code == SB_PAGEUP then newValue = oldValue - c.largeStep end if
    if code == SB_PAGEDOWN then newValue = oldValue + c.largeStep end if
    if code == SB_TOP then newValue = 0 end if
    if code == SB_BOTTOM then newValue = maximum end if
    if code == SB_THUMBPOSITION or code == SB_THUMBTRACK then newValue = pos end if
    Control._scrollViewerAxisTo(app, c, bar, newValue)
    newValue = state.x
    if bar == SB_VERT then newValue = state.y end if
    if oldValue != newValue then
      Events._dispatchBound(app.scrollBindings, c, oldValue, newValue)
    end if
    return true
  end function

  /// Performs the dispatchScroll operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param code code value consumed by this operation.
  /// @param pos pos value consumed by this operation.
  /// @param hwndControl hwndControl value consumed by this operation.
  static function dispatchScroll(app, code, pos, hwndControl)
    if app is void then return false end if
    if hwndControl == 0 then return false end if
    c = Events.controlByHandle(app, hwndControl)
    if c is void then return false end if
    if c.kind != "ScrollBar" and c.kind != "Slider" then return false end if
    oldValue = c.scrollValue
    newValue = Control.getScrollValue(c)
    if code == SB_LINEUP then newValue = oldValue - c.smallStep end if
    if code == SB_LINEDOWN then newValue = oldValue + c.smallStep end if
    if code == SB_PAGEUP then newValue = oldValue - c.largeStep end if
    if code == SB_PAGEDOWN then newValue = oldValue + c.largeStep end if
    if code == SB_TOP then newValue = c.scrollMin end if
    if code == SB_BOTTOM then newValue = c.scrollMax end if
    if code == SB_THUMBPOSITION or code == SB_THUMBTRACK then newValue = pos end if
    Control.setScrollValue(c, newValue)
    if oldValue != c.scrollValue then
      Events._dispatchBound(app.scrollBindings, c, oldValue, c.scrollValue)
    end if
    return true
  end function

  /// Performs the dispatchCommand operation for the minigui events module.
  /// @param app Application instance operated on by this call.
  /// @param code code value consumed by this operation.
  /// @param nativeId Identifier of native.
  /// @param hwndControl hwndControl value consumed by this operation.
  static function dispatchCommand(app, code, nativeId, hwndControl)
    if app is void then return false end if

    if code == BN_CLICKED and len(app.clickBindings) > 0 then
      for i = 0 to len(app.clickBindings) - 1
        b = app.clickBindings[i]
        c = b.control
        if c is void == false then
          if c.nativeId == nativeId or c.handle == hwndControl then
            // These static controls dispatch clicks on mouse release.
            if _isActionBar(c) then return true end if
            clickValue = true
            if c.kind == "TrayIcon" then clickValue = mx_property(c.handle, "selectedIndex", "", 0) end if
            if c.kind == "FilePicker" then
              clickValue = Dialog.pickOpenFile(app, _itemTextAt(c.lastText, 0), _itemTextAt(c.lastText, 1))
            else if c.kind == "FolderPicker" then
              clickValue = Dialog.pickFolder(app, c.lastText)
            else if c.kind == "ColorPicker" then
              clickValue = Dialog.pickColor(app, _itemTextAt(c.lastText, 0), _itemTextAt(c.lastText, 1))
            end if
            Events._dispatchBound(app.clickBindings, c, false, clickValue)
            return true
          end if
        end if
      end for
    end if

    if code != EN_CHANGE and code != CBN_EDITCHANGE and code != CBN_SETFOCUS and code != CBN_KILLFOCUS and code != CBN_SELCHANGE and code != LBN_SELCHANGE then return false end if
    c = Events.controlByHandle(app, hwndControl)
    if c is void then return false end if
    combo = c.kind == "ComboBox" or c.kind == "EditableComboBox"
    if combo and (code == CBN_SETFOCUS or code == CBN_KILLFOCUS) then
      Events.dispatchFocusByHandle(app, hwndControl, code == CBN_SETFOCUS)
      if code == CBN_KILLFOCUS then Events._validateOnBlur(app, hwndControl) end if
      return true
    end if
    if code == EN_CHANGE and c.kind == "PasswordBox" then return true end if
    if code == EN_CHANGE or (code == CBN_EDITCHANGE and c.kind == "EditableComboBox") then
      Events._dispatchTextChange(app, c, c.lastText, Control.getText(c))
      return true
    end if
    if (code == CBN_SELCHANGE and combo) or (code == LBN_SELCHANGE and c.kind == "ListBox") then
      oldSelection = c.lastSelection
      newSelection = Control.getSelectedIndex(c)
      if c.kind == "EditableComboBox" then c.lastText = Control.getSelectedText(c) end if
      if oldSelection != newSelection then
        c.lastSelection = newSelection
        Events._dispatchBound(app.selectionBindings, c, oldSelection, Control.getSelectedText(c))
      end if
      return true
    end if

    return false
  end function
end struct

// System-only builds use the real MiniGui Window/Application/Dialog and standard
// Win32 controls without a mandatory minigui_extra.dll loader dependency.
// Calling an extension-only control is an explicit capability error.
#if defined(MINIGUI_SYSTEM_ONLY)
function mx_create(kind, parent, id, text, x, y, width, height)
  return error(701, "MiniGui extension control is unavailable in the system-only profile: " + kind)
end function
function mx_property(node, key, text, value)
  return error(701, "MiniGui extension property is unavailable in the system-only profile: " + key)
end function
function mx_draw(node, op, x, y, width, height, color, text)
  return error(701, "MiniGui extension drawing is unavailable in the system-only profile")
end function
function mx_format(node, start, endIndex, color, bold, italic)
  return error(701, "MiniGui extension rich text is unavailable in the system-only profile")
end function
#else
/// @internal
extern function mx_create(kind as cstr, parent as ptr, id as int, text as cstr, x as int, y as int, width as int, height as int) from "minigui_extra.dll" returns ptr
/// @internal
extern function mx_property(node as ptr, key as cstr, text as cstr, value as int) from "minigui_extra.dll" returns int
/// @internal
extern function mx_draw(node as ptr, op as int, x as double, y as double, width as double, height as double, color as cstr, text as cstr) from "minigui_extra.dll" returns void
/// @internal
extern function mx_format(node as ptr, start as int, endIndex as int, color as cstr, bold as int, italic as int) from "minigui_extra.dll" returns int
#endif
/// _advancedCreate for the native backend.
/// @param app app supplied by the caller.
/// @param parent parent supplied by the caller.
/// @param id id supplied by the caller.
/// @param kind kind supplied by the caller.
/// @param text text supplied by the caller.
/// @param x x supplied by the caller.
/// @param y y supplied by the caller.
/// @param width width supplied by the caller.
/// @param height height supplied by the caller.
function _advancedCreate(app, parent, id, kind, text, x, y, width, height)
  nid = app.nextNativeId
  app.nextNativeId = nid + 1
  handle = mx_create(kind, parent.handle, nid, text, x, y, width, height)
  if handle == 0 then return error(700, "Native control creation failed: " + kind) end if
  if kind == "RichTextBox" or kind == "CodeEditor" then _installWindowProc(handle) end if
  c = NativeControl(id, kind, handle, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, 0, 0, parent, parent.width, parent.height)
  return Application.addControl(app, c)
end function

/// _advancedProperty for the native backend.
/// @param control control supplied by the caller.
/// @param key key supplied by the caller.
/// @param text text supplied by the caller.
/// @param value value supplied by the caller.
function _advancedProperty(control, key, text, value)
  return mx_property(control.handle, key, text, value)
end function

/// _advancedDraw for the native backend.
/// @param control control supplied by the caller.
/// @param op op supplied by the caller.
/// @param x x supplied by the caller.
/// @param y y supplied by the caller.
/// @param width width supplied by the caller.
/// @param height height supplied by the caller.
/// @param color color supplied by the caller.
/// @param text text supplied by the caller.
function _advancedDraw(control, op, x, y, width, height, color, text)
  mx_draw(control.handle, op, x, y, width, height, color, text)
  return true
end function

/// _advancedFormat for the native backend.
/// @param control control supplied by the caller.
/// @param start start supplied by the caller.
/// @param endIndex end supplied by the caller.
/// @param color color supplied by the caller.
/// @param bold bold supplied by the caller.
/// @param italic italic supplied by the caller.
function _advancedFormat(control, start, endIndex, color, bold, italic)
  b = 0; i = 0
  if bold then b = 1 end if
  if italic then i = 1 end if
  return mx_format(control.handle, start, endIndex, color, b, i)
end function

#else

/// @internal
#if TARGET_OS == "minux"
extern function mg_message(owner as ptr, title as cstr, message as cstr, buttons as cstr, icon as cstr) from "libminigui_minux.so" returns int
#else
extern function mg_message(owner as ptr, title as cstr, message as cstr, buttons as cstr, icon as cstr) from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_modal(window as ptr, owner as ptr, enabled as int) from "libminigui_minux.so" returns void
/// Open a popup of encoded command entries and return the selected identifier.
/// @param owner Native owner handle.
/// @param items Encoded menu commands.
/// @returns Native status or value from mg_choose_menu.
extern function mg_choose_menu(owner as ptr, items as cstr) from "libminigui_minux.so" returns int
#else
extern function mg_modal(window as ptr, owner as ptr, enabled as int) from "$ORIGIN/libminigui_gtk.so" returns void
/// Center a GTK window in the owner's work area.
/// @param window Native window handle.
/// @param owner Native owner handle.
extern function mg_center_on_screen(window as ptr, owner as ptr) from "$ORIGIN/libminigui_gtk.so" returns void
/// Open a popup of encoded command entries and return the selected identifier.
/// @param owner Native owner handle.
/// @param items Encoded menu commands.
/// @returns Native status or value from mg_choose_menu.
extern function mg_choose_menu(owner as ptr, items as cstr) from "$ORIGIN/libminigui_gtk.so" returns int
/// Assign the default action for a dialog.
/// @param window Native window handle.
/// @param button Action invoked by the default command.
extern function mg_dialog_default(window as ptr, button as ptr) from "$ORIGIN/libminigui_gtk.so" returns void
#endif
// Native GTK callbacks enqueue events; MiniLang drains them on its UI thread.
/// @internal
#if TARGET_OS == "minux"
extern function mg_init() from "libminigui_minux.so" returns int
#else
extern function mg_init() from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_create(kind as cstr, parent as ptr, id as int, text as cstr, x as int, y as int, width as int, height as int) from "libminigui_minux.so" returns ptr
#else
extern function mg_create(kind as cstr, parent as ptr, id as int, text as cstr, x as int, y as int, width as int, height as int) from "$ORIGIN/libminigui_gtk.so" returns ptr
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_alive(node as ptr) from "libminigui_minux.so" returns bool
#else
extern function mg_alive(node as ptr) from "$ORIGIN/libminigui_gtk.so" returns bool
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_show(node as ptr, visible as int) from "libminigui_minux.so" returns void
#else
extern function mg_show(node as ptr, visible as int) from "$ORIGIN/libminigui_gtk.so" returns void
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_destroy(node as ptr) from "libminigui_minux.so" returns void
#else
extern function mg_destroy(node as ptr) from "$ORIGIN/libminigui_gtk.so" returns void
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_bounds(node as ptr, x as double, y as double, width as double, height as double) from "libminigui_minux.so" returns void
#else
extern function mg_bounds(node as ptr, x as double, y as double, width as double, height as double) from "$ORIGIN/libminigui_gtk.so" returns void
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_text(node as ptr, text as cstr) from "libminigui_minux.so" returns void
#else
extern function mg_text(node as ptr, text as cstr) from "$ORIGIN/libminigui_gtk.so" returns void
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_get_text(node as ptr) from "libminigui_minux.so" returns cstr
#else
extern function mg_get_text(node as ptr) from "$ORIGIN/libminigui_gtk.so" returns cstr
/// @internal
extern function mg_selected_text(node as ptr) from "$ORIGIN/libminigui_gtk.so" returns cstr
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_columns(node as ptr, columns as cstr) from "libminigui_minux.so" returns void
#else
extern function mg_columns(node as ptr, columns as cstr) from "$ORIGIN/libminigui_gtk.so" returns void
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_clear(node as ptr) from "libminigui_minux.so" returns void
#else
extern function mg_clear(node as ptr) from "$ORIGIN/libminigui_gtk.so" returns void
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_add(node as ptr, row as cstr) from "libminigui_minux.so" returns void
#else
extern function mg_add(node as ptr, row as cstr) from "$ORIGIN/libminigui_gtk.so" returns int
/// @internal
extern function mg_add_tree_item(node as ptr, text as cstr, parentItem as int) from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_selection(node as ptr, value as int, set as int) from "libminigui_minux.so" returns int
#else
extern function mg_selection(node as ptr, value as int, set as int) from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_value(node as ptr, value as int, set as int) from "libminigui_minux.so" returns int
#else
extern function mg_value(node as ptr, value as int, set as int) from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_range(node as ptr, minimum as int, maximum as int, step as int) from "libminigui_minux.so" returns void
#else
extern function mg_range(node as ptr, minimum as int, maximum as int, step as int) from "$ORIGIN/libminigui_gtk.so" returns void
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_property(node as ptr, key as cstr, text as cstr, value as int) from "libminigui_minux.so" returns int
#else
extern function mg_property(node as ptr, key as cstr, text as cstr, value as int) from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_draw(node as ptr, op as int, x as double, y as double, width as double, height as double, color as cstr, text as cstr) from "libminigui_minux.so" returns void
#else
extern function mg_draw(node as ptr, op as int, x as double, y as double, width as double, height as double, color as cstr, text as cstr) from "$ORIGIN/libminigui_gtk.so" returns void
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_poll(wait as int) from "libminigui_minux.so" returns int
#else
extern function mg_poll(wait as int) from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_event(field as int) from "libminigui_minux.so" returns int
#else
extern function mg_event(field as int) from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_event_text() from "libminigui_minux.so" returns cstr
#else
extern function mg_event_text() from "$ORIGIN/libminigui_gtk.so" returns cstr
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_dialog(parent as ptr, kind as int, title as cstr, text as cstr) from "libminigui_minux.so" returns cstr
#else
extern function mg_dialog(parent as ptr, kind as int, title as cstr, text as cstr) from "$ORIGIN/libminigui_gtk.so" returns cstr
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_file_dialog(parent as ptr, save as int, title as cstr, filter as cstr, initialPath as cstr, extension as cstr) from "libminigui_minux.so" returns cstr
#else
extern function mg_file_dialog(parent as ptr, save as int, title as cstr, filter as cstr, initialPath as cstr, extension as cstr) from "$ORIGIN/libminigui_gtk.so" returns cstr
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_shutdown() from "libminigui_minux.so" returns void
#else
extern function mg_shutdown() from "$ORIGIN/libminigui_gtk.so" returns void
#endif

#if TARGET_OS == "linux"
/// Create a child control scoped to one presentation host.
/// @param root Native root handle.
/// @param kind Type or operation discriminator.
/// @param parent Native parent or parent identifier.
/// @param id Stable identifier used for lookup.
/// @param text Text to transfer or display.
/// @param x Horizontal client coordinate in pixels.
/// @param y Vertical client coordinate in pixels.
/// @param width Horizontal extent in pixels.
/// @param height Vertical extent in pixels.
/// @returns Native address, handle or pointer-sized result.
extern function mg_create_scoped(root as ptr, kind as cstr, parent as ptr, id as int, text as cstr, x as int, y as int, width as int, height as int) from "$ORIGIN/libminigui_gtk.so" returns ptr
/// Dispatch an event only for the specified surface.
/// @param root Native root handle.
/// @param wait Whether the native dispatcher may block.
/// @returns Native status or value from mg_poll_surface.
extern function mg_poll_surface(root as ptr, wait as int) from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_format(node as ptr, start as int, endIndex as int, color as cstr, bold as int, italic as int) from "libminigui_minux.so" returns int
#else
extern function mg_format(node as ptr, start as int, endIndex as int, color as cstr, bold as int, italic as int) from "$ORIGIN/libminigui_gtk.so" returns int
#endif
/// @internal
#if TARGET_OS == "minux"
extern function mg_cell(node as ptr, row as int, column as int, text as cstr, set as int) from "libminigui_minux.so" returns cstr
#else
extern function mg_cell(node as ptr, row as int, column as int, text as cstr, set as int) from "$ORIGIN/libminigui_gtk.so" returns cstr
#endif
/// Runtime Event data.
struct Event
  /// Stores the sender value associated with event.
  sender,
  /// Stores the event type value associated with event.
  eventType,
  /// Stores the old value value associated with event.
  oldValue,
  /// Stores the new value value associated with event.
  newValue,
  /// Stores the cancel value associated with event.
  cancel,
end struct

/// Runtime Binding data.
struct Binding
  /// Stores the control value associated with binding.
  control,
  /// Stores the callback value associated with binding.
  callback,
  /// Stores the context value associated with binding.
  context,
  /// Stores the event type value associated with binding.
  eventType,
end struct

/// Runtime NativeControl data.
struct NativeControl
  /// Stores the id value associated with native control.
  id,
  /// Stores the kind value associated with native control.
  kind,
  /// Stores the handle value associated with native control.
  handle,
  /// Stores the native id value associated with native control.
  nativeId,
  /// Stores the text value associated with native control.
  text,
  /// Stores the x value associated with native control.
  x,
  /// Stores the y value associated with native control.
  y,
  /// Stores the width value associated with native control.
  width,
  /// Stores the height value associated with native control.
  height,
  /// Stores the visible value associated with native control.
  visible,
  /// Stores the enabled value associated with native control.
  enabled,
  /// Stores the last text value associated with native control.
  lastText,
  /// Stores the last selection value associated with native control.
  lastSelection,
  /// Stores the scroll min value associated with native control.
  scrollMin,
  /// Stores the scroll max value associated with native control.
  scrollMax,
  /// Stores the scroll value value associated with native control.
  scrollValue,
  /// Stores the small step value associated with native control.
  smallStep,
  /// Stores the large step value associated with native control.
  largeStep,
  /// Stores the base x value associated with native control.
  baseX,
  /// Stores the base y value associated with native control.
  baseY,
  /// Stores the base width value associated with native control.
  baseWidth,
  /// Stores the base height value associated with native control.
  baseHeight,
  /// Stores the base client width value associated with native control.
  baseClientWidth,
  /// Stores the base client height value associated with native control.
  baseClientHeight,
  /// Stores the parent value associated with native control.
  parent,
  /// Stores the base parent width value associated with native control.
  baseParentWidth,
  /// Stores the base parent height value associated with native control.
  baseParentHeight,
  /// Stores the layout override used when the parent resizes.
  layout,
  /// Stores the direct children in creation order for resize traversal.
  children,
  /// Stores the application that owns a top-level window.
  ownerApp,
  /// Stores whether a top-level window is a borderless tool window.
  windowTransient = false,
end struct

/// Runtime ApplicationState data.
struct ApplicationState
  /// Stores the windows value associated with application state.
  windows,
  /// Stores the controls value associated with application state.
  controls,
  /// Stores the click bindings value associated with application state.
  clickBindings,
  /// Stores the text bindings value associated with application state.
  textBindings,
  /// Stores the selection bindings value associated with application state.
  selectionBindings,
  /// Stores the scroll bindings value associated with application state.
  scrollBindings,
  /// Stores the load bindings value associated with application state.
  loadBindings,
  /// Stores the close bindings value associated with application state.
  closeBindings,
  /// Stores the resize bindings value associated with application state.
  resizeBindings,
  /// Stores the focus bindings value associated with application state.
  focusBindings,
  /// Stores the blur bindings value associated with application state.
  blurBindings,
  /// Stores the startup window value associated with application state.
  startupWindow,
  /// Stores the next native id value associated with application state.
  nextNativeId,
  /// Stores the running value associated with application state.
  running,
  /// Maps the native event ID to its control.
  eventControls,
  /// Maps the native event ID to its installed handlers.
  eventBindings,
#if TARGET_OS == "linux"
  /// Parent that owns the GTK event scope for hosted controls.
  surfaceRoot = void,
#endif
  /// Use screen centring when positioning dialogs.
  centerDialogsOnScreen = false,
end struct

/// Runtime DialogWindow data.
struct DialogWindow
  /// Stores the app value associated with dialog window.
  app,
  /// Stores the window value associated with dialog window.
  window,
  /// Stores the prompt label value associated with dialog window.
  promptLabel,
  /// Stores the input box value associated with dialog window.
  inputBox,
  /// Stores the ok button value associated with dialog window.
  okButton,
  /// Stores the cancel button value associated with dialog window.
  cancelButton,
  /// Stores the result value associated with dialog window.
  result,
  /// Stores the value value associated with dialog window.
  value,
end struct

/// @internal
function _joinText(items, separator)
  output = sb.StringBuilder.new()
  if len(items) > 0 then
    for i = 0 to len(items) - 1
      if i > 0 then output.appendString(separator) end if
      output.appendString(items[i])
    end for
  end if
  return output.toString()
end function

/// @internal
function _itemTextAt(itemsText, index)
  current = sb.StringBuilder.new()
  currentIndex = 0
  if len(itemsText) > 0 then
    for i = 0 to len(itemsText) - 1
      ch = itemsText[i]
      if ch == "\n" then
        if currentIndex == index then return current.toString() end if
        current.clear()
        currentIndex = currentIndex + 1
      else
        current.appendString(ch)
      end if
    end for
  end if
  if currentIndex == index then return current.toString() end if
  return ""
end function

/// @internal
function _itemCount(itemsText)
  if itemsText == "" then return 0 end if
  count = 1
  for i = 0 to len(itemsText) - 1
    if itemsText[i] == "\n" then count = count + 1 end if
  end for
  return count
end function


#if TARGET_OS == "linux"
// Dimensions of the Windows reference frame at 96 DPI.
/// Horizontal decoration allowance at 96 DPI.
const _referenceWindowFrameWidth = 16
/// Vertical decoration allowance at 96 DPI.
const _referenceWindowFrameHeight = 39
#endif

/// _new for the native backend.
/// @param app app supplied by the caller.
/// @param parent parent supplied by the caller.
/// @param id id supplied by the caller.
/// @param kind kind supplied by the caller.
/// @param text text supplied by the caller.
/// @param x x supplied by the caller.
/// @param y y supplied by the caller.
/// @param width width supplied by the caller.
/// @param height height supplied by the caller.
function _new(app, parent, id, kind, text, x, y, width, height)
  handle = 0
  nativeParent = 0
  if parent is void == false then nativeParent = parent.handle end if
  nid = app.nextNativeId
#if TARGET_OS == "linux"
  if app.surfaceRoot is void then
    handle = mg_create(kind, nativeParent, nid, text, x, y, width, height)
  else
    if app.surfaceRoot.handle == 0 then return error(700, "The surface application's controls have been disposed") end if
    handle = mg_create_scoped(app.surfaceRoot.handle, kind, nativeParent, nid, text, x, y, width, height)
  end if
#else
  handle = mg_create(kind, nativeParent, nid, text, x, y, width, height)
#endif
  if handle == 0 then return error(700, "Native GUI backend could not create " + kind + " (unsupported control or window/resource limit)") end if
  return _registerNativeControl(app, parent, id, kind, handle, text, x, y, width, height)
end function

/// @internal
function _registerNativeControl(app, parent, id, kind, handle, text, x, y, width, height)
  nid = app.nextNativeId
  app.nextNativeId = nid + 1
  pw = width
  ph = height
  if parent is void == false then pw = parent.width; ph = parent.height end if
  c = NativeControl(id, kind, handle, nid, text, x, y, width, height, true, true, text, -1, 0, 100, 0, 1, 10, x, y, width, height, width, height, parent, pw, ph, void, void, void)
  if parent is void == false then
    if parent.children is void then parent.children = list.List.new() end if
    parent.children.add(c)
  end if
  app.eventControls.set(nid, c)
  if kind == "Window" then
    c.ownerApp = app
    app.windows = app.windows + [c]
    if app.startupWindow is void then app.startupWindow = c end if
  else
    app.controls = app.controls + [c]
  end if
  return c
end function

/// Native Application operations.
struct Application
  /// @internal
  static function _createState()
    return ApplicationState([], [], [], [], [], [], [], [], [], [], [], void, 1000, false, hashmap.HashMap.new(), hashmap.HashMap.new())
  end function

#if TARGET_OS == "linux"
  /// @internal
  static function _attachSurface(handle, title, width, height)
    app = Application._createState()
    app.surfaceRoot = _registerNativeControl(app, void, "__surface", "Window", handle, title, 0, 0, width, height)
    app.surfaceRoot.windowTransient = true
    return app
  end function

  /// @internal
  static function _disposeSurface(app)
    i = len(app.controls)
    while i > 0
      i = i - 1
      control = app.controls[i]
      if control.handle != 0 then mg_destroy(control.handle) end if
      control.handle = 0
      control.parent = void
      control.children = void
    end while
    for each window in app.windows
      if window != app.surfaceRoot and window.handle != 0 then mg_destroy(window.handle) end if
      window.handle = 0
      window.children = void
    end for
    app.controls = []
    app.windows = []
    app.startupWindow = void
    return true
  end function
#endif

  /// create for the Application backend implementation.
  static function create()
    if mg_init() == 0 then
#if TARGET_OS == "minux"
      return error(700, "MinUX GUI applications must be launched by the desktop with command/snapshot pipes")
#else
      return error(700, "GTK cannot connect to a display")
#endif
    end if
    return Application._createState()
  end function

  /// setStartupWindow for the Application backend implementation.
  /// @param app app supplied by the caller.
  /// @param window window supplied by the caller.
  static function setStartupWindow(app, window)
    app.startupWindow = window
#if TARGET_OS == "linux"
    if app.centerDialogsOnScreen and window is not void then mg_property(window.handle, "centerDialogsOnScreen", "", 1) end if
#endif
    return window
  end function

  /// Choose monitor work-area centering for this application's dialogs.
  /// @param app Owning MiniGui application.
  /// @param enabled Enable work-area centering for subsequent dialogs.
  static function setCenterDialogsOnScreen(app, enabled)
    app.centerDialogsOnScreen = enabled
#if TARGET_OS == "linux"
    if app.startupWindow is not void then
      value = 0
      if enabled then value = 1 end if
      mg_property(app.startupWindow.handle, "centerDialogsOnScreen", "", value)
    end if
#endif
    return true
  end function

  /// run for the Application backend implementation.
  /// @param app app supplied by the caller.
  static function run(app)
    if app.startupWindow is void then return 0 end if
    app.running = true
#if TARGET_OS == "minux"
    for each window in app.windows
      Events._emit(app, window, "load", void, void)
    end for
#endif
    while app.running and mg_alive(app.startupWindow.handle)
      Application.pump(app, true)
    end while
    Application.dispose(app)
    return 0
  end function

  /// dispose for the Application backend implementation.
  /// @param app app supplied by the caller.
  static function dispose(app)
    app.running = false
    app.eventControls.clear()
    app.eventBindings.clear()
#if TARGET_OS == "linux"
    if app.surfaceRoot is void == false then return Application._disposeSurface(app) end if
#endif
    mg_shutdown()
    return true
  end function

  /// pump for the Application backend implementation.
  /// @param app app supplied by the caller.
  /// @param wait wait supplied by the caller.
  static function pump(app, wait)
    block = 0
    if wait then block = 1 end if
#if TARGET_OS == "linux"
    if app.surfaceRoot is void == false then
      if app.surfaceRoot.handle == 0 then return false end if
      return Application._dispatchNative(app, mg_poll_surface(app.surfaceRoot.handle, block))
    end if
#endif
    kind = mg_poll(block)
    return Application._dispatchNative(app, kind)
  end function

  /// @internal
  static function _dispatchNative(app, kind)
    if kind == 0 then return false end if
    c = app.eventControls.get(mg_event(0))
    if c is void then return true end if
    if mg_alive(c.handle) == 0 then return true end if
    if kind == 1 then
      value = true
      if c.kind == "FilePicker" then value = Dialog.pickOpenFile(app, _itemTextAt(c.lastText, 0), _itemTextAt(c.lastText, 1)) end if
      if c.kind == "FolderPicker" then value = Dialog.pickFolder(app, c.lastText) end if
      if c.kind == "ColorPicker" then value = Dialog.pickColor(app, _itemTextAt(c.lastText, 0), _itemTextAt(c.lastText, 1)) end if
      if c.kind == "TrayIcon" then value = mg_event(1) end if
      if c.kind == "MenuBar" or c.kind == "ToolBar" or c.kind == "ContextMenu" then value = mg_event_text() end if
      Events._emit(app, c, "click", false, value)
    else if kind == 2 then
      if c.kind == "PasswordBox" then return true end if
      previous = c.lastText
#if TARGET_OS == "minux"
      value = Control.getText(c)
#else
      value = mg_event_text()
#endif
      c.lastText = value
      if previous != value then
        Events._emit(app, c, "textChanged", previous, value)
#if TARGET_OS == "linux"
        if c.kind == "NumberBox" or c.kind == "SpinBox" then
          oldNumber = _inputNumber(previous)
          newNumber = _inputNumber(value)
          if oldNumber != newNumber then Events._emit(app, c, "valueChanged", oldNumber, newNumber) end if
        end if
#endif
      end if
    else if kind == 3 then
      previous = c.lastSelection
      c.lastSelection = mg_event(1)
#if TARGET_OS == "minux"
      value = Control.getSelectedText(c)
#else
      value = mg_event_text()
      if c.kind == "EditableComboBox" then c.lastText = value end if
      if c.kind == "TabControl" then value = c.lastSelection end if
      if (c.kind == "TreeView" or c.kind == "ListView" or c.kind == "DataGrid") and value == "" then value = c.lastSelection end if
#endif
      if previous != c.lastSelection or c.kind == "TreeView" then
        Events._emit(app, c, "selectionChanged", previous, value)
      end if
    else if kind == 4 then
#if TARGET_OS == "linux"
      if c.kind == "ScrollViewer" then
        c.scrollValue = Control.getValue(c)
        Events._emit(app, c, "valueChanged", mg_event(2), mg_event(1))
        return true
      end if
#endif
      previous = c.scrollValue
      c.scrollValue = mg_event(1)
      if c.kind == "Splitter" then
        delta = c.scrollValue - c.smallStep
        c.smallStep = c.scrollValue
        beforeId = _itemTextAt(c.lastText, 0)
        afterId = _itemTextAt(c.lastText, 1)
        for each pane in app.controls
          if pane.parent is void then continue end if
          if pane.parent.handle != c.parent.handle then continue end if
          vertical = c.height > c.width
          if pane.id == beforeId then
            if vertical then Control.setBounds(pane, pane.x, pane.y, pane.width + delta, pane.height)
            else Control.setBounds(pane, pane.x, pane.y, pane.width, pane.height + delta)
            end if
          end if
          if pane.id == afterId then
            if vertical then Control.setBounds(pane, pane.x + delta, pane.y, pane.width - delta, pane.height)
            else Control.setBounds(pane, pane.x, pane.y + delta, pane.width, pane.height - delta)
            end if
          end if
        end for
        if c.height > c.width then Control.setBounds(c, c.x + delta, c.y, c.width, c.height)
        else Control.setBounds(c, c.x, c.y + delta, c.width, c.height)
        end if
      end if
      if previous != c.scrollValue then Events._emit(app, c, "valueChanged", previous, c.scrollValue) end if
    else if kind == 5 then
      canceled = Events._emit(app, c, "close", void, void)
      if canceled == false then Window.close(c) end if
    else if kind == 6 then
      Application.resizeWindow(app, c, mg_event(1), mg_event(2))
    else if kind == 7 then Events._emit(app, c, "focus", false, true)
    else if kind == 8 then
      value = mg_event_text()
      Events._emit(app, c, "blur", false, true)
      Events._validate(app, c, value)
    else if kind == 9 then Events._emit(app, c, "valueChanged", [mg_event(1), mg_event(2)], mg_event_text())
    else if kind == 11 then
      value = mg_event_text()
      if Events._validate(app, c, value) then Events._emit(app, c, "submit", void, value) end if
    end if
    return true
  end function

  /// resizeWindow for the Application backend implementation.
  /// @param app app supplied by the caller.
  /// @param window window supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function resizeWindow(app, window, width, height)
    if width <= 0 or height <= 0 then return false end if
    if window.width == width and window.height == height then return false end if
    old = [window.width, window.height]
    window.width = width
    window.height = height
    Control._resizeChildren(app, window)
    Events._emit(app, window, "resized", old, [width, height])
    return true
  end function

end struct

/// Native Window operations.
struct Window
  /// Find the application owning a top-level window.
  /// @param window Top-level MiniGui window.
  static function application(window)
    return window.ownerApp
  end function

  /// create for the Window backend implementation.
  /// @param app app supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param clipChildren Compatibility option for Win32. GTK paints children over the window surface.
  /// @param transient Use a borderless tool window that does not own application shutdown.
  /// @param x Requested window position on the horizontal axis.
  /// @param y Requested window position on the vertical axis.
  static function create(app, id, title, width, height, clipChildren = false, transient = false, x = 100, y = 100)
#if TARGET_OS == "linux"
    if width <= 0 then width = 640 end if
    if height <= 0 then height = 400 end if
    // MSON window dimensions include the Windows reference frame at 96 DPI.
    // GTK expects client dimensions and adds the desktop frame separately.
    if not transient then
      width = width - _referenceWindowFrameWidth
      height = height - _referenceWindowFrameHeight
    end if
    if width < 1 then width = 1 end if
    if height < 1 then height = 1 end if
    win = _new(app, void, id, "Window", title, x, y, width, height)
    if transient and typeof(win) != "error" then
      win.windowTransient = true
      mg_property(win.handle, "toolWindow", "", 1)
      if app.startupWindow == win then app.startupWindow = void end if
    end if
    return win
#else
    return _new(app, void, id, "Window", title, 0, 0, width, height)
#endif
  end function

  /// Center the window on the owner's monitor or the pointer monitor at startup.
  /// @param window Top-level MiniGui window.
  /// @param owner Reference window for ownership or positioning.
  static function centerOnScreen(window, owner = void)
#if TARGET_OS == "linux"
    handle = 0
    if owner is not void and owner != window then handle = owner.handle end if
    mg_center_on_screen(window.handle, handle)
    return true
#else
    return false
#endif
  end function

  /// show for the Window backend implementation.
  /// @param window window supplied by the caller.
  static function show(window)
    if window is void or typeof(window) == "error" then return false end if
    if mg_alive(window.handle) == 0 then return false end if
    mg_show(window.handle, 1)
#if TARGET_OS == "linux"
    Events._emit(window.ownerApp, window, "load", void, void)
#endif
    return true
  end function

  /// close for the Window backend implementation.
  /// @param window window supplied by the caller.
  static function close(window)
    mg_destroy(window.handle)
    return true
  end function

  /// Test whether the native top-level window still exists.
  /// @param window Top-level MiniGui window.
  static function isOpen(window)
    return window is void == false and mg_alive(window.handle) != 0
  end function


  /// setTitle for the Window backend implementation.
  /// @param window window supplied by the caller.
  /// @param title title supplied by the caller.
  static function setTitle(window, title)
    return Control.setText(window, title)
  end function

  /// getClientWidth for the Window backend implementation.
  /// @param window window supplied by the caller.
  static function getClientWidth(window)
#if TARGET_OS == "linux"
    width = mg_property(window.handle, "clientWidth", "", 0)
    if width > 0 then return width end if
#endif
    return window.width
  end function

  /// getClientHeight for the Window backend implementation.
  /// @param window window supplied by the caller.
  static function getClientHeight(window)
#if TARGET_OS == "linux"
    height = mg_property(window.handle, "clientHeight", "", 0)
    if height > 0 then return height end if
#endif
    return window.height
  end function

end struct

/// Native Label operations.
struct Label
  /// create for the Label backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    c = _new(app, parent, id, "Label", text, x, y, width, height)
    return c
  end function

end struct

/// Native Button operations.
struct Button
  /// create for the Button backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    c = _new(app, parent, id, "Button", text, x, y, width, height)
    return c
  end function

end struct

/// Native TextBox operations.
struct TextBox
  /// create for the TextBox backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    c = _new(app, parent, id, "TextBox", text, x, y, width, height)
    return c
  end function

end struct

/// Native FilePicker operations.
struct FilePicker
  /// create for the FilePicker backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param filter filter supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, title, filter)
    c = _new(app, parent, id, "FilePicker", text, x, y, width, height)
    c.lastText = title + "\n" + filter
    return c
  end function

end struct

/// Native FolderPicker operations.
struct FolderPicker
  /// create for the FolderPicker backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param title title supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, title)
    c = _new(app, parent, id, "FolderPicker", text, x, y, width, height)
    c.lastText = title
    return c
  end function

end struct

/// Native ColorPicker operations.
struct ColorPicker
  /// create for the ColorPicker backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param value value supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, title, value)
    c = _new(app, parent, id, "ColorPicker", text, x, y, width, height)
    c.lastText = title + "\n" + value
    return c
  end function

end struct

/// Native SearchBox operations.
struct SearchBox
  /// create for the SearchBox backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    c = _new(app, parent, id, "SearchBox", text, x, y, width, height)
    return c
  end function

end struct

/// Native TextArea operations.
struct TextArea
  /// create for the TextArea backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    c = _new(app, parent, id, "TextArea", text, x, y, width, height)
#if TARGET_OS == "linux"
    if typeof(c) != "error" then
      c.text = Control.getText(c)
      c.lastText = c.text
    end if
#endif
    return c
  end function

end struct

/// Native PasswordBox operations.
struct PasswordBox
  /// create for the PasswordBox backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    c = _new(app, parent, id, "PasswordBox", text, x, y, width, height)
    return c
  end function

end struct

/// Native NumberBox operations.
struct NumberBox
  /// create for the NumberBox backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param minimum minimum supplied by the caller.
  /// @param maximum maximum supplied by the caller.
  /// @param value value supplied by the caller.
  /// @param step step supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, minimum, maximum, value, step)
    c = _new(app, parent, id, "NumberBox", text, x, y, width, height)
    Control.setRange(c, minimum, maximum)
#if TARGET_OS == "minux"
    Control.setValue(c, value)
#else
    if text == "" then Control.setValue(c, value) end if
#endif
    Control.setStep(c, step)
    return c
  end function

end struct

/// Native SpinBox operations.
struct SpinBox
  /// create for the SpinBox backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param minimum minimum supplied by the caller.
  /// @param maximum maximum supplied by the caller.
  /// @param value value supplied by the caller.
  /// @param step step supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, minimum, maximum, value, step)
    c = _new(app, parent, id, "SpinBox", text, x, y, width, height)
    Control.setRange(c, minimum, maximum)
    Control.setValue(c, value)
    Control.setStep(c, step)
    return c
  end function

end struct

/// Native CheckBox operations.
struct CheckBox
  /// create for the CheckBox backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param checked checked supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, checked)
    c = _new(app, parent, id, "CheckBox", text, x, y, width, height)
    Control.setChecked(c, checked)
    return c
  end function

end struct

/// Native ToggleSwitch operations.
struct ToggleSwitch
  /// create for the ToggleSwitch backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param checked checked supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, checked)
    c = _new(app, parent, id, "ToggleSwitch", text, x, y, width, height)
    Control.setChecked(c, checked)
    return c
  end function

end struct

/// Native RadioButton operations.
struct RadioButton
  /// create for the RadioButton backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param checked checked supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, checked)
    c = _new(app, parent, id, "RadioButton", text, x, y, width, height)
    Control.setChecked(c, checked)
    return c
  end function

end struct

/// Native Image operations.
struct Image
  /// create for the Image backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param source source supplied by the caller.
  /// @param stretch stretch supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, source, stretch)
#if TARGET_OS == "linux"
    if text == "" then text = source end if
#endif
    c = _new(app, parent, id, "Image", text, x, y, width, height)
    if typeof(c) == "error" then return c end if
#if TARGET_OS == "linux"
    mg_property(c.handle, "imageStretch", "", _imageStretchMode(stretch))
#endif
    mg_property(c.handle, "source", source, 0)
    return c
  end function

end struct

/// Native Separator operations.
struct Separator
  /// create for the Separator backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param orientation orientation supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, orientation)
    c = _new(app, parent, id, "Separator", text, x, y, width, height)
    mg_property(c.handle, "orientation", orientation, 0)
    return c
  end function

end struct

/// Native Splitter operations.
struct Splitter
  /// create for the Splitter backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param orientation orientation supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, orientation)
    c = _new(app, parent, id, "Splitter", text, x, y, width, height)
    mg_property(c.handle, "orientation", orientation, 0)
    return c
  end function

  /// createPane for the Splitter backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param orientation orientation supplied by the caller.
  /// @param targetBefore targetBefore supplied by the caller.
  /// @param targetAfter targetAfter supplied by the caller.
  static function createPane(app, parent, id, text, x, y, width, height, orientation, targetBefore, targetAfter)
    c = _new(app, parent, id, "Splitter", text, x, y, width, height)
    mg_property(c.handle, "orientation", orientation, 0)
    c.lastText = targetBefore + "\n" + targetAfter
    c.smallStep = 0
    return c
  end function

end struct

/// Native LinkLabel operations.
struct LinkLabel
  /// create for the LinkLabel backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param url url supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, url)
#if TARGET_OS == "linux"
    if text == "" then text = url end if
#endif
    c = _new(app, parent, id, "LinkLabel", text, x, y, width, height)
    mg_property(c.handle, "url", url, 0)
    return c
  end function

end struct

/// Native Panel operations.
struct Panel
  /// create for the Panel backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    c = _new(app, parent, id, "Panel", text, x, y, width, height)
    return c
  end function

  /// Creates the next native notebook page content panel.
  /// @param app app supplied by the caller.
  /// @param tabControl tabControl supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function createTabPage(app, tabControl, id, text, x, y, width, height)
    return _new(app, tabControl, id, "Panel", text, 0, 0, width, height)
  end function


end struct

/// Native ScrollViewer operations.
struct ScrollViewer
  /// create for the ScrollViewer backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param horizontalScroll horizontalScroll supplied by the caller.
  /// @param verticalScroll verticalScroll supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, horizontalScroll, verticalScroll)
    c = _new(app, parent, id, "ScrollViewer", text, x, y, width, height)
#if TARGET_OS == "linux"
    if typeof(c) != "error" then
      axes = 0
      if horizontalScroll then axes = axes + 1 end if
      if verticalScroll then axes = axes + 2 end if
      mg_property(c.handle, "scrollAxes", "", axes)
    end if
#endif
    return c
  end function

end struct

/// Native GroupBox operations.
struct GroupBox
  /// create for the GroupBox backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    c = _new(app, parent, id, "GroupBox", text, x, y, width, height)
    return c
  end function

end struct

/// Native ScrollBar operations.
struct ScrollBar
  /// create for the ScrollBar backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param orientation orientation supplied by the caller.
  /// @param minimum minimum supplied by the caller.
  /// @param maximum maximum supplied by the caller.
  /// @param value value supplied by the caller.
  /// @param smallStep smallStep supplied by the caller.
  /// @param largeStep largeStep supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, orientation, minimum, maximum, value, smallStep, largeStep)
    c = _new(app, parent, id, "ScrollBar", text, x, y, width, height)
    Control.setRange(c, minimum, maximum)
#if TARGET_OS == "linux"
    Control.setScrollSteps(c, smallStep, largeStep)
#endif
    Control.setValue(c, value)
    mg_property(c.handle, "orientation", orientation, 0)
    return c
  end function

end struct

/// Native Slider operations.
struct Slider
  /// create for the Slider backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param orientation orientation supplied by the caller.
  /// @param minimum minimum supplied by the caller.
  /// @param maximum maximum supplied by the caller.
  /// @param value value supplied by the caller.
  /// @param smallStep smallStep supplied by the caller.
  /// @param largeStep largeStep supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, orientation, minimum, maximum, value, smallStep, largeStep)
    c = _new(app, parent, id, "Slider", text, x, y, width, height)
    Control.setRange(c, minimum, maximum)
#if TARGET_OS == "linux"
    Control.setScrollSteps(c, smallStep, largeStep)
#endif
    Control.setValue(c, value)
    mg_property(c.handle, "orientation", orientation, 0)
    return c
  end function

end struct

/// Native ProgressBar operations.
struct ProgressBar
  /// create for the ProgressBar backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param minimum minimum supplied by the caller.
  /// @param maximum maximum supplied by the caller.
  /// @param value value supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, minimum, maximum, value)
    c = _new(app, parent, id, "ProgressBar", text, x, y, width, height)
    Control.setRange(c, minimum, maximum)
    Control.setValue(c, value)
    return c
  end function

end struct

/// Native TabControl operations.
struct TabControl
  /// create for the TabControl backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param items items supplied by the caller.
  /// @param selectedIndex selectedIndex supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex)
    c = _new(app, parent, id, "TabControl", text, x, y, width, height)
    Control.setItems(c, items)
    if selectedIndex >= 0 and selectedIndex < len(items) then Control.setSelectedIndex(c, selectedIndex) end if
    return c
  end function

#if TARGET_OS == "linux"
  /// Inserts a tab at the given zero-based index.
  /// @param control Tab control to update.
  /// @param index Index at which to insert the tab.
  /// @param text Tab label to display.
  static function addTab(control, index, text)
    if control is void or control.kind != "TabControl" or index < 0 then return false end if
    if mg_property(control.handle, "insertTab", text, index) == 0 then return false end if
    control.lastSelection = Control.getSelectedIndex(control)
    return true
  end function
#endif
end struct

/// Native MenuBar operations.
struct MenuBar
  /// create for the MenuBar backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param items items supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, items)
    c = _new(app, parent, id, "MenuBar", text, x, y, width, height)
#if TARGET_OS == "linux"
    if len(items) == 0 then
      Control.setText(c, text)
      return c
    end if
#endif
    Control.setItems(c, items)
    return c
  end function

end struct

/// Native ContextMenu operations.
struct ContextMenu
  /// create for the ContextMenu backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param items items supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, items)
    c = _new(app, parent, id, "ContextMenu", text, x, y, width, height)
    Control.setItems(c, items)
    return c
  end function

end struct

/// Native StatusBar operations.
struct StatusBar
  /// create for the StatusBar backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    c = _new(app, parent, id, "StatusBar", text, x, y, width, height)
    return c
  end function

end struct

/// Native ToolBar operations.
struct ToolBar
  /// create for the ToolBar backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param items items supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, items)
    c = _new(app, parent, id, "ToolBar", text, x, y, width, height)
#if TARGET_OS == "linux"
    if len(items) == 0 then
      Control.setText(c, text)
      return c
    end if
#endif
    Control.setItems(c, items)
    return c
  end function

end struct

/// Native TreeView operations.
struct TreeView
  /// create for the TreeView backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param items items supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, items)
    c = _new(app, parent, id, "TreeView", text, x, y, width, height)
    Control.setItems(c, items)
    return c
  end function

end struct

/// Native ListView operations.
struct ListView
  /// create for the ListView backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param items items supplied by the caller.
  /// @param selectedIndex selectedIndex supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex)
    c = _new(app, parent, id, "ListView", text, x, y, width, height)
    Control.setItems(c, items)
    Control.setSelectedIndex(c, selectedIndex)
    return c
  end function

  /// createColumns for the ListView backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param columns columns supplied by the caller.
  /// @param items items supplied by the caller.
  /// @param selectedIndex selectedIndex supplied by the caller.
  static function createColumns(app, parent, id, text, x, y, width, height, columns, items, selectedIndex)
    c = _new(app, parent, id, "ListView", text, x, y, width, height)
    Control.setColumns(c, columns)
    Control.setItems(c, items)
    Control.setSelectedIndex(c, selectedIndex)
    return c
  end function

end struct

/// Native DataGrid operations.
struct DataGrid
  /// create for the DataGrid backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param columns columns supplied by the caller.
  /// @param items items supplied by the caller.
  /// @param selectedIndex selectedIndex supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, columns, items, selectedIndex)
    c = _new(app, parent, id, "DataGrid", text, x, y, width, height)
    Control.setColumns(c, columns)
    Control.setItems(c, items)
    Control.setSelectedIndex(c, selectedIndex)
    return c
  end function

end struct

/// @internal
function _newPicker(app, parent, id, kind, text, x, y, width, height)
  c = _new(app, parent, id, kind, text, x, y, width, height)
#if TARGET_OS == "linux"
  if typeof(c) != "error" then
    c.text = Control.getText(c)
    c.lastText = c.text
  end if
#endif
  return c
end function

/// Native DatePicker operations.
struct DatePicker
  /// create for the DatePicker backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _newPicker(app, parent, id, "DatePicker", text, x, y, width, height)
  end function

end struct

/// Native DateTimePicker operations.
struct DateTimePicker
  /// create for the DateTimePicker backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _newPicker(app, parent, id, "DateTimePicker", text, x, y, width, height)
  end function

end struct

/// Native TimePicker operations.
struct TimePicker
  /// create for the TimePicker backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _newPicker(app, parent, id, "TimePicker", text, x, y, width, height)
  end function

end struct

/// Native Calendar operations.
struct Calendar
  /// create for the Calendar backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _newPicker(app, parent, id, "Calendar", text, x, y, width, height)
  end function

end struct

/// Native ComboBox operations.
struct ComboBox
  /// Create a drop-down list with an optional owner-drawn palette.
  /// @param app Owning MiniGui application.
  /// @param parent Parent node or host window.
  /// @param id Stable identifier used for lookup.
  /// @param text Source text or initial control label.
  /// @param x Horizontal client coordinate in pixels.
  /// @param y Vertical client coordinate in pixels.
  /// @param width Horizontal extent in pixels.
  /// @param height Vertical extent in pixels.
  /// @param items Menu records or display strings in declaration order.
  /// @param selectedIndex Zero-based initial selection or -1 for no selection.
  /// @param palette Optional custom colors for the drop-down list.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex, palette = void)
    c = _new(app, parent, id, "ComboBox", text, x, y, width, height)
#if TARGET_OS == "linux"
    if palette is not void then
      css = "button { background: " + palette[0] + "; color: " + palette[1] + "; border: 1px solid #333a46; box-shadow: none; text-shadow: none; }"
      css = css + " arrow { color: " + palette[3] + "; } menu { background: " + palette[0] + "; color: " + palette[1] + "; }"
      mg_property(c.handle, "comboCss", css, height)
    end if
#endif
    Control.setItems(c, items)
    Control.setSelectedIndex(c, selectedIndex)
    return c
  end function

end struct

/// Native EditableComboBox operations.
struct EditableComboBox
  /// create for the EditableComboBox backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param items items supplied by the caller.
  /// @param selectedIndex selectedIndex supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex)
    c = _new(app, parent, id, "EditableComboBox", text, x, y, width, height)
    Control.setItems(c, items)
    Control.setSelectedIndex(c, selectedIndex)
    return c
  end function

end struct

/// Native ListBox operations.
struct ListBox
  /// Create an editable combo box with optional exact height.
  /// @param app Owning MiniGui application.
  /// @param parent Parent node or host window.
  /// @param id Stable identifier used for lookup.
  /// @param text Source text or initial control label.
  /// @param x Horizontal client coordinate in pixels.
  /// @param y Vertical client coordinate in pixels.
  /// @param width Horizontal extent in pixels.
  /// @param height Vertical extent in pixels.
  /// @param items Menu records or display strings in declaration order.
  /// @param selectedIndex Zero-based initial selection or -1 for no selection.
  /// @param exactHeight Retain the requested control height.
  static function create(app, parent, id, text, x, y, width, height, items, selectedIndex, exactHeight = false)
    c = _new(app, parent, id, "ListBox", text, x, y, width, height)
    Control.setItems(c, items)
    Control.setSelectedIndex(c, selectedIndex)
    return c
  end function

end struct

/// Native Control operations.
struct Control
  /// Remove a native child subtree and its event subscriptions.
  /// @param app Owning MiniGui application.
  /// @param root Root of the subtree to remove.
  static function destroyTree(app, root)
    if root is void or _ownsControl(app, root) == false then return false end if
    removed = []
    kept = []
    for each control in app.controls
      if _insideControlTree(control, root) then removed = removed + [control]
      else kept = kept + [control]
      end if
    end for
    app.controls = kept
    parent = root.parent
    if parent is void == false and parent.children is void == false then
      children = parent.children
      for i = 0 to children.size - 1
        if children.buf[i] == root then
          children.removeAt(i)
          break
        end if
      end for
    end if
    for each control in removed
      app.eventControls.remove(control.nativeId)
      app.eventBindings.remove(control.nativeId)
    end for
    for i = len(removed) - 1 to 0
      control = removed[i]
      if control.handle != 0 then mg_destroy(control.handle) end if
      control.handle = 0
      control.parent = void
      control.children = void
    end for
    return true
  end function

  /// setText for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param text text supplied by the caller.
  static function setText(control, text)
#if TARGET_OS == "linux"
    if control.kind == "TimePicker" or control.kind == "DatePicker" or control.kind == "DateTimePicker" or control.kind == "Calendar" then
      if typeof(text) != "string" or mg_property(control.handle, "pickerText", text, 0) == 0 then return false end if
      control.text = text
      control.lastText = text
      return true
    end if
    if control.kind == "TextArea" or control.kind == "RichTextBox" or control.kind == "CodeEditor" then
      mg_text(control.handle, text)
      control.text = Control.getText(control)
      control.lastText = control.text
      return true
    end if
#endif
    control.text = text
    control.lastText = text
    mg_text(control.handle, text)
    return true
  end function

  /// getText for the Control backend implementation.
  /// @param control control supplied by the caller.
  static function getText(control)
    return mg_get_text(control.handle)
  end function

  /// setVisible for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param visible visible supplied by the caller.
  static function setVisible(control, visible)
    control.visible = visible
    v = 0
    if visible then v = 1 end if
    mg_show(control.handle, v)
    return true
  end function

  /// setEnabled for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param enabled enabled supplied by the caller.
  static function setEnabled(control, enabled)
    v = 0
    if enabled then v = 1 end if
    if mg_property(control.handle, "enabled", "", v) == 0 then return false end if
    control.enabled = enabled
    return true
  end function

  /// setReadOnly for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param readOnly readOnly supplied by the caller.
  static function setReadOnly(control, readOnly)
    v = 0
    if readOnly then v = 1 end if
    return mg_property(control.handle, "readOnly", "", v) != 0
  end function

  /// setEditable for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param editable editable supplied by the caller.
  static function setEditable(control, editable)
    v = 0
    if editable then v = 1 end if
    return mg_property(control.handle, "editable", "", v) != 0
  end function

  /// Returns whether native cell editing is enabled.
  /// @param control Data grid to inspect.
  static function isEditable(control)
    if control is void then return false end if
    return mg_property(control.handle, "editableState", "", 0) != 0
  end function

  /// setTooltip for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param text text supplied by the caller.
  static function setTooltip(control, text)
    return mg_property(control.handle, "tooltip", text, 0) != 0
  end function

  /// setPlaceholder for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param text text supplied by the caller.
  static function setPlaceholder(control, text)
    return mg_property(control.handle, "placeholder", text, 0) != 0
  end function

  /// setImageSource for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param source source supplied by the caller.
  static function setImageSource(control, source)
    return mg_property(control.handle, "source", source, 0) != 0
  end function

  /// setSource for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param source source supplied by the caller.
  static function setSource(control, source)
    return mg_property(control.handle, "source", source, 0) != 0
  end function

  /// setUrl for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param url url supplied by the caller.
  static function setUrl(control, url)
    if control is void then return false end if
    if control.kind == "LinkLabel" then control.lastText = url end if
    return mg_property(control.handle, "url", url, 0) != 0
  end function

  /// setMaxLength for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param maxLength maxLength supplied by the caller.
  static function setMaxLength(control, maxLength)
    return mg_property(control.handle, "maxLength", "", maxLength) != 0
  end function

  /// setChecked for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param checked checked supplied by the caller.
  static function setChecked(control, checked)
    v = 0
    if checked then v = 1 end if
    control.scrollValue = mg_value(control.handle, v, 1)
    return true
  end function

  /// getChecked for the Control backend implementation.
  /// @param control control supplied by the caller.
  static function getChecked(control)
    return mg_value(control.handle, 0, 0) != 0
  end function

  /// setValue for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param value value supplied by the caller.
  static function setValue(control, value)
    if control.kind == "ColorPicker" then
      control.lastText = _itemTextAt(control.lastText, 0) + "\n" + value
      return true
    end if
    control.scrollValue = mg_value(control.handle, value, 1)
    if control.kind == "NumberBox" or control.kind == "SpinBox" then
      control.lastText = Control.getText(control)
    end if
    return true
  end function

  /// getValue for the Control backend implementation.
  /// @param control control supplied by the caller.
  static function getValue(control)
#if TARGET_OS == "linux"
    if control.kind == "NumberBox" or control.kind == "SpinBox" then
      return _inputNumber(Control.getText(control))
    end if
#endif
    return mg_value(control.handle, 0, 0)
  end function

  /// setRange for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param minimum minimum supplied by the caller.
  /// @param maximum maximum supplied by the caller.
  static function setRange(control, minimum, maximum)
#if TARGET_OS == "linux"
    if control.kind == "ScrollViewer" then return false end if
#endif
    control.scrollMin = minimum
    control.scrollMax = maximum
    mg_range(control.handle, minimum, maximum, control.smallStep)
    control.scrollValue = mg_value(control.handle, 0, 0)
    if control.kind == "NumberBox" or control.kind == "SpinBox" then
      control.lastText = Control.getText(control)
    end if
    return true
  end function

  /// Sets the limits for a numeric or range control.
  /// @param control Native control to update.
  /// @param minimum Lower limit of the value.
  /// @param maximum Upper limit of the value.
  static function setValueRange(control, minimum, maximum)
    return Control.setRange(control, minimum, maximum)
  end function

  /// Sets the bounds of a scrollbar or slider.
  /// @param control Native scrollbar or slider.
  /// @param minimum Lower limit of the value.
  /// @param maximum Upper limit of the value.
  static function setScrollRange(control, minimum, maximum)
    if control is void then return false end if
    if control.kind != "ScrollBar" and control.kind != "Slider" then return false end if
    return Control.setRange(control, minimum, maximum)
  end function

  /// Reads the current scroll position.
  /// @param control Native range or scroll control.
  static function getScrollValue(control)
    if control is void then return 0 end if
    return Control.getValue(control)
  end function

  /// Sets the scroll position without sending an input event.
  /// @param control Native scrollbar, slider, or scroll viewer.
  /// @param value Requested position.
  static function setScrollValue(control, value)
    if control is void then return false end if
    if control.kind != "ScrollBar" and control.kind != "Slider" and control.kind != "ScrollViewer" then return false end if
    return Control.setValue(control, value)
  end function

  /// Scrolls vertically when enabled, or horizontally when only that axis is enabled.
  /// @param app Application that owns the scroll viewer.
  /// @param scrollViewer Native scroll viewer.
  /// @param value Requested position.
  static function scrollViewerTo(app, scrollViewer, value)
    if app is void or scrollViewer is void then return false end if
    if scrollViewer.kind != "ScrollViewer" then return false end if
    return Control.setValue(scrollViewer, value)
  end function

  /// setStep for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param step step supplied by the caller.
  static function setStep(control, step)
    if control is void then return false end if
    if step < 1 then step = 1 end if
    control.smallStep = step
    control.largeStep = step * 10
    mg_range(control.handle, control.scrollMin, control.scrollMax, step)
    return true
  end function

  /// setColumns for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param columns columns supplied by the caller.
  static function setColumns(control, columns)
#if TARGET_OS == "linux"
    if control is void or control.handle is void then return false end if
    if control.kind != "DataGrid" and control.kind != "ListView" then return false end if
#endif
    control.lastText = _joinText(columns, "\t")
    mg_columns(control.handle, control.lastText)
#if TARGET_OS == "linux"
    control.text = ""
    control.lastSelection = -1
#endif
    return true
  end function

  /// setItems for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param items items supplied by the caller.
  static function setItems(control, items)
    mg_clear(control.handle)
    rows = sb.StringBuilder.new()
    if len(items) > 0 then
      for i = 0 to len(items) - 1
        row = items[i]
        if typeof(row) == "array" then row = _joinText(row, "\t") end if
        if i > 0 then rows.appendString("\n") end if
        rows.appendString(row)
        mg_add(control.handle, row)
      end for
    end if
    control.text = rows.toString()
    control.lastSelection = Control.getSelectedIndex(control)
    return true
  end function

  /// addItem for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param text text supplied by the caller.
  static function addItem(control, text)
#if TARGET_OS == "linux"
    if control is void then return -1 end if
    if control.kind == "TreeView" then return Control.addTreeViewItem(control, text) end if
    return mg_add(control.handle, text)
#else
    mg_add(control.handle, text)
    return true
#endif
  end function

#if TARGET_OS == "linux"
  /// Adds a top-level tree item and returns its handle.
  /// @param control Tree view that owns the item.
  /// @param text Item label.
  static function addTreeViewItem(control, text)
    return Control.addTreeViewItemWithParent(control, text, 0)
  end function

  /// Adds a tree item under an existing item and returns its handle.
  /// @param control Tree view that owns the items.
  /// @param text Item label.
  /// @param parentItem Handle of the parent item or zero for a root.
  static function addTreeViewItemWithParent(control, text, parentItem)
    if control is void then return 0 end if
    return mg_add_tree_item(control.handle, text, parentItem)
  end function

  /// Replaces a tree's items using two spaces per indentation level.
  /// @param control Tree view to update.
  /// @param items Ordered item labels.
  static function setTreeItems(control, items)
    if control is void or control.kind != "TreeView" then return false end if
    return Control.setItems(control, items)
  end function
#endif

  /// clearItems for the Control backend implementation.
  /// @param control control supplied by the caller.
  static function clearItems(control)
    mg_clear(control.handle)
    control.lastSelection = Control.getSelectedIndex(control)
    control.text = ""
    return true
  end function

  /// setSelectedIndex for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param index index supplied by the caller.
  static function setSelectedIndex(control, index)
    control.lastSelection = mg_selection(control.handle, index, 1)
#if TARGET_OS == "linux"
    if control.kind == "EditableComboBox" then control.lastText = Control.getText(control) end if
#endif
    return true
  end function

  /// getSelectedIndex for the Control backend implementation.
  /// @param control control supplied by the caller.
  static function getSelectedIndex(control)
    return mg_selection(control.handle, 0, 0)
  end function

  /// getSelectedText for the Control backend implementation.
  /// @param control control supplied by the caller.
  static function getSelectedText(control)
#if TARGET_OS == "minux"
    if control.kind == "TreeView" then return mg_get_text(control.handle) end if
    return _itemTextAt(control.text, Control.getSelectedIndex(control))
#else
    return mg_selected_text(control.handle)
#endif
  end function

  /// getCellText for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param row row supplied by the caller.
  /// @param column column supplied by the caller.
  static function getCellText(control, row, column)
    return mg_cell(control.handle, row, column, "", 0)
  end function

  /// setCellText for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param row row supplied by the caller.
  /// @param column column supplied by the caller.
  /// @param value value supplied by the caller.
  static function setCellText(control, row, column, value)
    mg_cell(control.handle, row, column, value, 1)
    return true
  end function

  /// setBounds for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function setBounds(control, x, y, width, height)
    if control is void then return false end if
#if TARGET_OS == "linux"
    if control.kind == "Window" then
      control.x = math.truncInt(x)
      control.y = math.truncInt(y)
      if control.windowTransient == false then
        width = width - _referenceWindowFrameWidth
        height = height - _referenceWindowFrameHeight
      end if
      mg_bounds(control.handle, x, y, width, height)
      return true
    end if
    control.baseX = x
    control.baseY = y
    control.baseWidth = width
    control.baseHeight = height
#endif
    return Control._moveCurrent(control, x, y, width, height)
  end function

  /// Finds the first control with an application-level ID.
  /// @param app Application that owns the control.
  /// @param id Application-level ID to find.
  static function findById(app, id)
    if app is void then return void end if
    for each control in app.controls
      if control.id == id then return control end if
    end for
    return void
  end function

  /// Updates a control's position.
  /// @param control Control to move.
  /// @param x New horizontal position.
  /// @param y New vertical position.
  static function setPosition(control, x, y)
    if control is void then return false end if
#if TARGET_OS == "linux"
    if control.kind == "Window" and control.windowTransient == false then
      return Control.setBounds(control, x, y, control.width + _referenceWindowFrameWidth, control.height + _referenceWindowFrameHeight)
    end if
#endif
    return Control.setBounds(control, x, y, control.width, control.height)
  end function

  /// Updates a control's size.
  /// @param control Control to resize.
  /// @param width New width.
  /// @param height New height.
  static function setSize(control, width, height)
    if control is void then return false end if
    return Control.setBounds(control, control.x, control.y, width, height)
  end function

  /// @internal
  static function _moveCurrent(control, x, y, width, height)
    x = math.truncInt(x)
    y = math.truncInt(y)
    width = math.truncInt(width)
    height = math.truncInt(height)
    if control.x == x and control.y == y and control.width == width and control.height == height then return true end if
    control.x = x
    control.y = y
    control.width = width
    control.height = height
    mg_bounds(control.handle, x, y, width, height)
    return true
  end function

  /// setLayout for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param mode mode supplied by the caller.
  /// @param anchor anchor supplied by the caller.
  /// @param minWidth minWidth supplied by the caller.
  /// @param minHeight minHeight supplied by the caller.
  /// @param maxWidth maxWidth supplied by the caller.
  /// @param maxHeight maxHeight supplied by the caller.
  static function setLayout(control, mode, anchor, minWidth, minHeight, maxWidth, maxHeight)
    if mode != "none" and mode != "anchor" and mode != "fill" then mode = "scale" end if
    control.layout = [mode, str.contains(anchor, "left"), str.contains(anchor, "top"), str.contains(anchor, "right"), str.contains(anchor, "bottom"), minWidth, minHeight, maxWidth, maxHeight]
    return true
  end function

  /// Reapply stored layout rules to descendants of a resized container.
  /// @param app Owning MiniGui application.
  /// @param parent Parent node or host window.
  static function reflowChildren(app, parent)
    return Control._resizeChildren(app, parent)
  end function

  /// _resizeChildren for the Control backend implementation.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  static function _resizeChildren(app, parent)
    if parent.children is void then return true end if
    children = parent.children
    for i = 0 to children.size - 1
      c = children.buf[i]
      rule = c.layout
      mode = "scale"
      if rule is void == false then mode = rule[0] end if
      dx = parent.width - c.baseParentWidth
      dy = parent.height - c.baseParentHeight
      x = c.baseX; y = c.baseY; w = c.baseWidth; h = c.baseHeight
      if mode == "fill" then w = w + dx; h = h + dy end if
      if mode == "scale" then
        if c.baseParentWidth > 0 then
          x = x * parent.width / c.baseParentWidth
          w = w * parent.width / c.baseParentWidth
        end if
        if c.baseParentHeight > 0 then
          y = y * parent.height / c.baseParentHeight
          h = h * parent.height / c.baseParentHeight
        end if
      end if
      if mode == "anchor" then
        if rule[3] then
          if rule[1] then w = w + dx else x = x + dx end if
        end if
        if rule[4] then
          if rule[2] then h = h + dy else y = y + dy end if
        end if
      end if
      if rule is void == false then
        if rule[5] >= 0 and w < rule[5] then w = rule[5] end if
        if rule[6] >= 0 and h < rule[6] then h = rule[6] end if
        if rule[7] >= 0 and w > rule[7] then w = rule[7] end if
        if rule[8] >= 0 and h > rule[8] then h = rule[8] end if
      end if
      if w < 1 then w = 1 end if
      if h < 1 then h = 1 end if
      Control._moveCurrent(c, x, y, w, h)
      Control._resizeChildren(app, c)
    end for
    return true
  end function

  /// Assign the button's nine normal, hover, pressed and disabled colors.
  /// @param control Live control owned by the GUI thread.
  /// @param colors Page, normal, hover, pressed, border, foreground, disabled background, disabled border and disabled foreground.
  static function setButtonPalette(control, colors)
    if control is void or control.kind != "Button" or len(colors) != 9 then return false end if
#if TARGET_OS == "linux"
    css = "button { color: " + colors[5] + "; background: " + colors[1] + "; border: 1px solid " + colors[4] + "; border-radius: 5px; box-shadow: none; text-shadow: none; }"
    css = css + " button:hover { background: " + colors[2] + "; } button:active { background: " + colors[3] + "; }"
    css = css + " button:disabled { background: " + colors[6] + "; border-color: " + colors[7] + "; color: " + colors[8] + "; }"
    return mg_property(control.handle, "css", css, 0) != 0
#elif TARGET_OS == "minux"
    for i = 0 to 8
      mg_property(control.handle, "palette", colors[i], i)
    end for
    return true
#else
    return false
#endif
  end function

  /// Toggle word wrapping for a label.
  /// @param control Live control owned by the GUI thread.
  /// @param wrapped Enable multiline label wrapping.
  static function setTextWrap(control, wrapped)
    if control is void or control.kind != "Label" then return false end if
#if TARGET_OS == "linux" or TARGET_OS == "minux"
    value = 0
    if wrapped then value = 1 end if
    return mg_property(control.handle, "wrapText", "", value) != 0
#else
    return false
#endif
  end function

  /// Apply a foreground color to the native control.
  /// @param control Live control owned by the GUI thread.
  /// @param color RGB color expressed as a hex string.
  static function setForeground(control, color)
    if control is void then return false end if
    return mg_property(control.handle, "foreground", color, 0) != 0
  end function

  /// setBackground for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param color color supplied by the caller.
  static function setBackground(control, color)
    if control is void then return false end if
    return mg_property(control.handle, "background", color, 0) != 0
  end function

  /// setFont for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param family family supplied by the caller.
  /// @param size size supplied by the caller.
  /// @param weight weight supplied by the caller.
  static function setFont(control, family, size, weight)
    if control is void then return false end if
    return mg_property(control.handle, "fontSpec", family, _portableFontSpec(size, weight)) != 0
  end function

  /// setBorder for the Control backend implementation.
  /// @param control control supplied by the caller.
  /// @param color color supplied by the caller.
  /// @param width width supplied by the caller.
  static function setBorder(control, color, width)
    if control is void then return false end if
    if typeof(width) != "int" or width < -1 or width > 2147483647 then return false end if
    if width == -1 then width = 1 end if
    if width > 0 then
      if typeof(color) != "string" then return false end if
      hex = _portableBorderColor(color)
      if hex is void == false then color = hex end if
    else
      color = ""
    end if
    return mg_property(control.handle, "border", color, width) != 0
  end function

  /// Orders keyboard focus among sibling controls.
  /// @param control control supplied by the caller.
  /// @param tabIndex tabIndex supplied by the caller.
  static function setTabIndex(control, tabIndex)
    return mg_property(control.handle, "tabIndex", "", tabIndex) != 0
  end function

  /// Sets a native table column width.
  /// @param control control supplied by the caller.
  /// @param column column supplied by the caller.
  /// @param width width supplied by the caller.
  static function setColumnWidth(control, column, width)
    return mg_property(control.handle, "columnWidth", "" + column, width) != 0
  end function

  /// Applies widths to successive table columns.
  /// @param control control supplied by the caller.
  /// @param widths widths supplied by the caller.
  static function setColumnWidths(control, widths)
    if len(widths) == 0 then return true end if
    for i = 0 to len(widths) - 1
      Control.setColumnWidth(control, i, widths[i])
    end for
    return true
  end function

  /// Moves keyboard focus to a native control.
  /// @param control control supplied by the caller.
  static function focus(control)
    return mg_property(control.handle, "focus", "", 0) != 0
  end function


  /// Reads the native checkbox state.
  /// @param control control supplied by the caller.
  static function isChecked(control)
    return Control.getChecked(control)
  end function
  /// Sets keyboard and page increments for a range control.
  /// @param control control supplied by the caller.
  /// @param smallStep smallStep supplied by the caller.
  /// @param largeStep largeStep supplied by the caller.
  static function setScrollSteps(control, smallStep, largeStep)
    if smallStep <= 0 then smallStep = 1 end if
    if largeStep <= 0 then largeStep = 10 end if
    control.smallStep = smallStep
    control.largeStep = largeStep
#if TARGET_OS == "linux"
    if control.kind == "ScrollViewer" then
      mg_property(control.handle, "smallStep", "", smallStep)
      return mg_property(control.handle, "largeStep", "", largeStep) != 0
    end if
#endif
    mg_range(control.handle, control.scrollMin, control.scrollMax, smallStep)
    return mg_property(control.handle, "largeStep", "", largeStep) != 0
  end function

end struct

/// Native Events operations.
struct Events
  /// bindLoad for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindLoad(app, control, callback, context)
    return Events._bind(app, control, callback, context, "load")
  end function

  /// bindClose for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindClose(app, control, callback, context)
    return Events._bind(app, control, callback, context, "close")
  end function

  /// bindResized for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindResized(app, control, callback, context)
    return Events._bind(app, control, callback, context, "resized")
  end function

  /// bindClick for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindClick(app, control, callback, context)
    return Events._bind(app, control, callback, context, "click")
  end function

  /// bindClicked for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindClicked(app, control, callback, context)
    return Events._bind(app, control, callback, context, "clicked")
  end function

  /// bindTextChanged for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindTextChanged(app, control, callback, context)
    return Events._bind(app, control, callback, context, "textChanged")
  end function

  /// bindChanged for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindChanged(app, control, callback, context)
    return Events._bind(app, control, callback, context, "changed")
  end function

  /// bindChange for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindChange(app, control, callback, context)
    return Events._bind(app, control, callback, context, "change")
  end function

  /// bindSelectionChanged for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindSelectionChanged(app, control, callback, context)
    return Events._bind(app, control, callback, context, "selectionChanged")
  end function

  /// bindSelected for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindSelected(app, control, callback, context)
    return Events._bind(app, control, callback, context, "selected")
  end function

  /// bindValueChanged for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindValueChanged(app, control, callback, context)
    return Events._bind(app, control, callback, context, "valueChanged")
  end function

  /// bindScrollChanged for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindScrollChanged(app, control, callback, context)
    return Events._bind(app, control, callback, context, "scrollChanged")
  end function

  /// bindFocus for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindFocus(app, control, callback, context)
    return Events._bind(app, control, callback, context, "focus")
  end function

  /// bindBlur for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindBlur(app, control, callback, context)
    return Events._bind(app, control, callback, context, "blur")
  end function

  /// bindSubmit for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindSubmit(app, control, callback, context)
    return Events._bind(app, control, callback, context, "submit")
  end function

  /// bindValidating for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindValidating(app, control, callback, context)
    return Events._bind(app, control, callback, context, "validating")
  end function

  /// bindValidated for the Events backend implementation.
  /// @param app app supplied by the caller.
  /// @param control control supplied by the caller.
  /// @param callback callback supplied by the caller.
  /// @param context context supplied by the caller.
  static function bindValidated(app, control, callback, context)
    return Events._bind(app, control, callback, context, "validated")
  end function

  /// @internal
  static function _bind(app, control, callback, context, kind)
    if control is void or typeof(control) == "error" then return control end if
    handlers = app.eventBindings.get(control.nativeId)
    if handlers is void then handlers = [] end if
    app.eventBindings.set(control.nativeId, handlers + [Binding(control, callback, context, kind)])
#if TARGET_OS == "linux"
    if control.kind == "TrayIcon" and (kind == "click" or kind == "clicked") then
      mg_property(control.handle, "trayActivation", "", 1)
    end if
#endif
    return control
  end function

  /// @internal
  static function _emit(app, control, kind, oldValue, newValue)
    bindings = app.eventBindings.get(control.nativeId)
    if bindings is void then return false end if
    for each b in bindings
      matches = b.eventType == kind
      if kind == "click" and b.eventType == "clicked" then matches = true end if
      if kind == "selectionChanged" and (b.eventType == "selected" or b.eventType == "valueChanged") then matches = true end if
      if kind == "valueChanged" and b.eventType == "scrollChanged" then matches = true end if
#if TARGET_OS == "linux"
      textNumber = control.kind == "NumberBox" or control.kind == "SpinBox"
      genericChange = kind == "textChanged" or kind == "selectionChanged" or (kind == "valueChanged" and textNumber == false)
      if (b.eventType == "changed" or b.eventType == "change") and genericChange then matches = true end if
#else
      if kind == "textChanged" and b.eventType == "valueChanged" and control.kind == "NumberBox" then matches = true end if
      if (b.eventType == "changed" or b.eventType == "change") and (kind == "textChanged" or kind == "selectionChanged" or kind == "valueChanged") then matches = true end if
#endif
      if matches then
        e = Event(control, b.eventType, oldValue, newValue, false)
        b.callback(b.context, e)
        if e.cancel and (kind == "close" or kind == "validating") then return true end if
      end if
    end for
    return false
  end function

  /// @internal
  static function _validate(app, control, value)
    if Events._emit(app, control, "validating", void, value) then return false end if
    Events._emit(app, control, "validated", void, value)
    return true
  end function

end struct

/// Dispatch input until the custom dialog closes.
/// @param dialog Custom dialog to operate on.
/// @param onIdle Optional callback run while no input is pending.
/// @param context Application state passed to callbacks.
/// @param initialFocus Control to focus on entry.
function _runCustomModal(dialog, onIdle, context, initialFocus)
#if TARGET_OS == "linux"
  if dialog.okButton is not void then mg_dialog_default(dialog.window.handle, dialog.okButton.handle) end if
#elif TARGET_OS == "minux"
  if dialog.okButton is not void then mg_property(dialog.okButton.handle, "default", "", 1) end if
#endif
  Window.show(dialog.window)
  if initialFocus is not void then Control.focus(initialFocus) end if
  while dialog.result == "" and Window.isOpen(dialog.window)
    idle = typeof(onIdle) == "function"
    if not Application.pump(dialog.app, not idle) and idle then
      onIdle(context)
      time.sleep(10)
    end if
  end while
  return 0
end function

/// Message boxes, file prompts, context menus and custom modal windows.
struct Dialog
  /// Open a menu at the pointer using records of ID, label and checked state. ID zero marks a separator. Dismissal returns zero.
  /// @param owner Reference window for ownership or positioning.
  /// @param items Array of [id, label, checked] entries.
  static function chooseMenu(owner, items)
#if TARGET_OS == "linux" or TARGET_OS == "minux"
    if not Window.isOpen(owner) or len(items) == 0 then return 0 end if
    rows = sb.StringBuilder.new()
    for each item in items
      checked = "0"
      if item[2] then checked = "1" end if
      rows.appendString("" + item[0] + "\t" + checked + "\t" + item[1] + "\n")
    end for
    return mg_choose_menu(owner.handle, rows.toString())
#else
    return 0
#endif
  end function

  /// Find the native parent for a dialog, allowing an unowned prompt.
  /// @param app Owning MiniGui application.
  static function _owner(app)
    if app is void then return 0 end if
    if app.startupWindow is void then return 0 end if
    return app.startupWindow.handle
  end function
  /// Shows a native message dialog and returns a named result.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  /// @param buttons buttons supplied by the caller.
  /// @param icon icon supplied by the caller.
  static function showMessage(app, title, message, buttons, icon)
    return Dialog.resultName(mg_message(Dialog._owner(app), title, message, buttons, icon))
  end function
  /// Returns true only when the user confirms.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function confirm(app, title, message)
    return mg_message(Dialog._owner(app), title, message, "okCancel", "question") == 1
  end function
  /// Shows a native info message.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function showInfo(app, title, message)
    return mg_message(Dialog._owner(app), title, message, "ok", "info")
  end function
  /// Shows a native warning message.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function showWarning(app, title, message)
    return mg_message(Dialog._owner(app), title, message, "ok", "warning")
  end function
  /// Shows a native error message.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function showError(app, title, message)
    return mg_message(Dialog._owner(app), title, message, "ok", "error")
  end function
  /// Implements resultName for Linux dialogs.
  /// @param code code supplied by the caller.
  static function resultName(code)
    if code == 1 then return "ok" end if
    if code == 2 then return "cancel" end if
    if code == 3 then return "abort" end if
    if code == 4 then return "retry" end if
    if code == 5 then return "ignore" end if
    if code == 6 then return "yes" end if
    if code == 7 then return "no" end if
    return "unknown"
  end function
  /// Implements info for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function info(app, title, message)
    return Dialog.showMessage(app, title, message, "ok", "info")
  end function
  /// Implements warning for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function warning(app, title, message)
    return Dialog.showMessage(app, title, message, "ok", "warning")
  end function
  /// Implements errorMessage for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function errorMessage(app, title, message)
    return Dialog.showMessage(app, title, message, "ok", "error")
  end function
  /// Implements question for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function question(app, title, message)
    return Dialog.showMessage(app, title, message, "yesNo", "question")
  end function
  /// Implements yesNo for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function yesNo(app, title, message)
    return Dialog.showMessage(app, title, message, "yesNo", "question")
  end function
  /// Implements yesNoCancel for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function yesNoCancel(app, title, message)
    return Dialog.showMessage(app, title, message, "yesNoCancel", "question")
  end function
  /// Implements retryCancel for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function retryCancel(app, title, message)
    return Dialog.showMessage(app, title, message, "retryCancel", "warning")
  end function
  /// Implements abortRetryIgnore for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param message message supplied by the caller.
  static function abortRetryIgnore(app, title, message)
    return Dialog.showMessage(app, title, message, "abortRetryIgnore", "warning")
  end function
  /// Allocate a custom dialog window for application-defined content.
  /// @param app Owning MiniGui application.
  /// @param id Stable identifier used for lookup.
  /// @param title Window or notification caption.
  /// @param width Horizontal extent in pixels.
  /// @param height Vertical extent in pixels.
  /// @param clientArea Interpret dimensions as the desired client size.
  /// @param borderless Suppress the standard caption and border.
  static function createCustom(app, id, title, width, height, clientArea = false, borderless = false)
#if TARGET_OS == "linux"
    if clientArea and not borderless then
      width = width + _referenceWindowFrameWidth
      height = height + _referenceWindowFrameHeight
    end if
#endif
    win = Window.create(app, id, title, width, height, true, borderless)
    return DialogWindow(app, win, void, void, void, void, "", "")
  end function
  /// Implements createInput for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param prompt prompt supplied by the caller.
  /// @param defaultValue defaultValue supplied by the caller.
  /// @param width width supplied by the caller.
  static function createInput(app, id, title, prompt, defaultValue, width)
    if width <= 0 then width = 420 end if
    win = Window.create(app, id, title, width, 160)
    label = Label.create(app, win, id + "_prompt", prompt, 14, 14, width - 42, 24)
    input = TextBox.create(app, win, id + "_input", defaultValue, 14, 44, width - 42, 26)
    ok = Button.create(app, win, id + "_ok", "OK", width - 194, 88, 80, 28)
    cancel = Button.create(app, win, id + "_cancel", "Cancel", width - 106, 88, 80, 28)
    dialog = DialogWindow(app, win, label, input, ok, cancel, "", defaultValue)
    Events.bindClick(app, ok, _dialogInputOk, dialog)
    Events.bindClick(app, cancel, _dialogInputCancel, dialog)
    return dialog
  end function
  /// Implements showInput for Linux dialogs.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param prompt prompt supplied by the caller.
  /// @param defaultValue defaultValue supplied by the caller.
  static function showInput(app, title, prompt, defaultValue)
    dialog = Dialog.createInput(app, "__inputDialog", title, prompt, defaultValue, 420)
    result = Dialog.showModal(dialog)
    if result == "ok" then return Dialog.getValue(dialog) end if
    return ""
  end function
  /// Implements getValue for Linux dialogs.
  /// @param dialog dialog supplied by the caller.
  static function getValue(dialog)
    if dialog is void then return "" end if
    if dialog.inputBox is void == false then dialog.value = Control.getText(dialog.inputBox) end if
    return dialog.value
  end function
  /// Implements getResult for Linux dialogs.
  /// @param dialog dialog supplied by the caller.
  static function getResult(dialog)
    if dialog is void then return "" end if
    return dialog.result
  end function
  /// Implements setValue for Linux dialogs.
  /// @param dialog dialog supplied by the caller.
  /// @param value value supplied by the caller.
  static function setValue(dialog, value)
    if dialog is void then return false end if
    dialog.value = value
    if dialog.inputBox is void == false then return Control.setText(dialog.inputBox, value) end if
    return true
  end function
  /// Ends a custom modal dialog without destroying its content.
  /// @param dialog dialog supplied by the caller.
  /// @param result result supplied by the caller.
  static function close(dialog, result)
    dialog.result = result
    mg_show(dialog.window.handle, 0)
    return true
  end function
  /// Assign the action invoked when Enter activates the dialog default.
  /// @param dialog Custom dialog to operate on.
  /// @param button Action invoked by the default command.
  static function setDefault(dialog, button)
    dialog.okButton = button
    return true
  end function

  /// Release the custom window, child controls and bindings.
  /// @param dialog Custom dialog to operate on.
  static function disposeCustom(dialog)
    for each control in dialog.app.controls
      if control.parent == dialog.window then Control.destroyTree(dialog.app, control) end if
    end for
    kept = []
    for each window in dialog.app.windows
      if window != dialog.window then kept = kept + [window] end if
    end for
    dialog.app.windows = kept
    dialog.app.eventControls.remove(dialog.window.nativeId)
    dialog.app.eventBindings.remove(dialog.window.nativeId)
    Window.close(dialog.window)
    dialog.window.handle = 0
    return true
  end function

  /// Dispatch input until the dialog closes. Returns the result string, cancel for no selection, or the handler error.
  /// @param dialog Custom dialog to operate on.
  /// @param owner Optional owner window, defaulting to the startup window.
  /// @param onIdle Optional callback run while no input is pending.
  /// @param context Application state passed to callbacks.
  /// @param initialFocus Control to focus on entry.
  static function showModal(dialog, owner = void, onIdle = void, context = void, initialFocus = void)
    if dialog is void or not Window.isOpen(dialog.window) then return "cancel" end if
    dialog.result = ""
    if owner is void then owner = dialog.app.startupWindow end if
    ownerHandle = 0
    if Window.isOpen(owner) and owner != dialog.window then ownerHandle = owner.handle end if
    mg_modal(dialog.window.handle, ownerHandle, 1)
    if dialog.app.centerDialogsOnScreen then Window.centerOnScreen(dialog.window, owner) end if
    outcome = try(_runCustomModal(dialog, onIdle, context, initialFocus))
    if typeof(outcome) == "error" then Dialog.close(dialog, "cancel") end if
    mg_modal(dialog.window.handle, ownerHandle, 0)
    if typeof(outcome) == "error" then return outcome end if
    if dialog.result == "" then return "cancel" end if
    return dialog.result
  end function
  /// Opens the native pickOpenFile dialog.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param filter filter supplied by the caller.
  static function pickOpenFile(app, title, filter)
    owner = 0
    if app.startupWindow is void == false then owner = app.startupWindow.handle end if
    return mg_dialog(owner, 0, title, filter)
  end function
  /// Opens the native pickSaveFile dialog.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param filter filter supplied by the caller.
  static function pickSaveFile(app, title, filter)
    owner = 0
    if app.startupWindow is void == false then owner = app.startupWindow.handle end if
    return mg_dialog(owner, 1, title, filter)
  end function
  /// Opens the native pickFolder dialog.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  static function pickFolder(app, title)
    owner = 0
    if app.startupWindow is void == false then owner = app.startupWindow.handle end if
    return mg_dialog(owner, 2, title, "")
  end function
  /// Opens the native pickColor dialog.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param initialColor initialColor supplied by the caller.
  static function pickColor(app, title, initialColor)
    owner = 0
    if app.startupWindow is void == false then owner = app.startupWindow.handle end if
    return mg_dialog(owner, 3, title, initialColor)
  end function
  /// Native file dialog with a suggested path, extension and unchanged CWD.
  /// Cancellation returns an empty string; the initial path may name a folder,
  /// an existing file or, when saving, a new file in an existing folder.
  /// @param app app supplied by the caller.
  /// @param title title supplied by the caller.
  /// @param filter MiniGui filter string such as "Text files (*.txt)|*.txt".
  /// @param saveDialog saveDialog supplied by the caller.
  /// @param initialPath initialPath supplied by the caller.
  /// @param extension Default extension appended to a save name without one.
  static function fileWithPath(app, title, filter, saveDialog, initialPath, extension)
    owner = 0
    if app.startupWindow is void == false then owner = app.startupWindow.handle end if
    save = 0
    if saveDialog then save = 1 end if
    return mg_file_dialog(owner, save, title, filter, initialPath, extension)
  end function

end struct

/// _advancedCreate for the native backend.
/// @param app app supplied by the caller.
/// @param parent parent supplied by the caller.
/// @param id id supplied by the caller.
/// @param kind kind supplied by the caller.
/// @param text text supplied by the caller.
/// @param x x supplied by the caller.
/// @param y y supplied by the caller.
/// @param width width supplied by the caller.
/// @param height height supplied by the caller.
function _advancedCreate(app, parent, id, kind, text, x, y, width, height)
  return _new(app, parent, id, kind, text, x, y, width, height)
end function

/// _advancedProperty for the native backend.
/// @param control control supplied by the caller.
/// @param key key supplied by the caller.
/// @param text text supplied by the caller.
/// @param value value supplied by the caller.
function _advancedProperty(control, key, text, value)
  return mg_property(control.handle, key, text, value)
end function

/// _advancedDraw for the native backend.
/// @param control control supplied by the caller.
/// @param op op supplied by the caller.
/// @param x x supplied by the caller.
/// @param y y supplied by the caller.
/// @param width width supplied by the caller.
/// @param height height supplied by the caller.
/// @param color color supplied by the caller.
/// @param text text supplied by the caller.
function _advancedDraw(control, op, x, y, width, height, color, text)
  mg_draw(control.handle, op, x, y, width, height, color, text)
  return true
end function

/// _advancedFormat for the native backend.
/// @param control control supplied by the caller.
/// @param start start supplied by the caller.
/// @param endIndex end supplied by the caller.
/// @param color color supplied by the caller.
/// @param bold bold supplied by the caller.
/// @param italic italic supplied by the caller.
function _advancedFormat(control, start, endIndex, color, bold, italic)
  b = 0; i = 0
  if bold then b = 1 end if
  if italic then i = 1 end if
  return mg_format(control.handle, start, endIndex, color, b, i)
end function


/// @internal
function _dialogInputOk(context, event)
  if context is void then return 0 end if
  context.result = "ok"
  if context.inputBox is void == false then context.value = Control.getText(context.inputBox) end if
  if context.window is void == false and context.window.handle is void == false then mg_show(context.window.handle, 0) end if
  return 0
end function

/// @internal
function _dialogInputCancel(context, event)
  if context is void then return 0 end if
  context.result = "cancel"
  if context.window is void == false and context.window.handle is void == false then mg_show(context.window.handle, 0) end if
  return 0
end function

#endif
/// @internal
function _imageStretchMode(stretch)
  if stretch == "fill" then return 1 end if
  if stretch == "uniform" then return 2 end if
  if stretch == "uniformToFill" then return 3 end if
  return 0
end function

/// Native RichTextBox operations.
struct RichTextBox
  /// Creates a native RichTextBox control.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _advancedCreate(app, parent, id, "RichTextBox", text, x, y, width, height)
  end function

  /// Formats a character range; end is exclusive.
  /// @param control control supplied by the caller.
  /// @param start start supplied by the caller.
  /// @param endIndex end supplied by the caller.
  /// @param color color supplied by the caller.
  /// @param bold bold supplied by the caller.
  /// @param italic italic supplied by the caller.
  static function formatRange(control, start, endIndex, color, bold, italic)
    return _advancedFormat(control, start, endIndex, color, bold, italic)
  end function

end struct

/// Native CodeEditor operations.
struct CodeEditor
  /// Creates a native CodeEditor control.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _advancedCreate(app, parent, id, "CodeEditor", text, x, y, width, height)
  end function

  /// Selects the syntax language for the editor.
  /// @param control control supplied by the caller.
  /// @param language language supplied by the caller.
  static function setLanguage(control, language)
    return _advancedProperty(control, "language", language, 0)
  end function

end struct

/// Native WebView operations.
struct WebView
  /// Creates a native WebView control.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _advancedCreate(app, parent, id, "WebView", text, x, y, width, height)
  end function

  /// Navigates the embedded browser to a URL.
  /// @param control control supplied by the caller.
  /// @param url url supplied by the caller.
  static function navigate(control, url)
    return _advancedProperty(control, "url", url, 0)
  end function

  /// Displays HTML in the embedded browser.
  /// @param control control supplied by the caller.
  /// @param html html supplied by the caller.
  static function loadHtml(control, html)
    return _advancedProperty(control, "html", html, 0)
  end function

  /// Returns 1 when ready, 0 during initialization, or -1 after initialization failure.
  /// @param control control supplied by the caller.
  static function getStatus(control)
    return _advancedProperty(control, "status", "", 0)
  end function

end struct

/// Native TrayIcon operations.
struct TrayIcon
  /// Creates a native TrayIcon control.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _advancedCreate(app, parent, id, "TrayIcon", text, x, y, width, height)
  end function

  /// Sets the system tray context menu labels.
  /// @param control control supplied by the caller.
  /// @param items items supplied by the caller.
  static function setItems(control, items)
    return _advancedProperty(control, "items", _joinText(items, "\n"), 0)
  end function

  /// Sets an icon file on Windows or icon name/path on Linux. An empty source restores the default.
  /// @param control control supplied by the caller.
  /// @param source source supplied by the caller.
  static function setIcon(control, source)
    return _advancedProperty(control, "icon", source, 0)
  end function

end struct

/// Native DrawingCanvas operations.
struct DrawingCanvas
  /// Creates a native DrawingCanvas control.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _advancedCreate(app, parent, id, "DrawingCanvas", text, x, y, width, height)
  end function

  /// Clears retained drawing commands.
  /// @param control control supplied by the caller.
  static function clear(control)
    return _advancedDraw(control, 0, 0, 0, 0, 0, "#ffffff", "")
  end function

  /// Appends a line that is repainted after window exposure.
  /// @param control control supplied by the caller.
  /// @param x1 x1 supplied by the caller.
  /// @param y1 y1 supplied by the caller.
  /// @param x2 x2 supplied by the caller.
  /// @param y2 y2 supplied by the caller.
  /// @param color color supplied by the caller.
  static function line(control, x1, y1, x2, y2, color)
    return _advancedDraw(control, 1, x1, y1, x2, y2, color, "")
  end function

  /// Appends a filled rectangle.
  /// @param control control supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param color color supplied by the caller.
  static function fillRect(control, x, y, width, height, color)
    return _advancedDraw(control, 2, x, y, width, height, color, "")
  end function

  /// Appends text at the supplied position.
  /// @param control control supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param color color supplied by the caller.
  static function drawText(control, x, y, text, color)
    return _advancedDraw(control, 3, x, y, 0, 0, color, text)
  end function

end struct

/// Native Chart operations.
struct Chart
  /// Creates a native Chart control.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height)
    return _advancedCreate(app, parent, id, "Chart", text, x, y, width, height)
  end function

  /// Clears retained drawing commands.
  /// @param control control supplied by the caller.
  static function clear(control)
    return _advancedDraw(control, 0, 0, 0, 0, 0, "#ffffff", "")
  end function

  /// Draws a bar or line chart from nonnegative numeric values.
  /// @param control control supplied by the caller.
  /// @param values values supplied by the caller.
  /// @param chartType chartType supplied by the caller.
  /// @param color color supplied by the caller.
  static function setValues(control, values, chartType, color)
    Chart.clear(control)
    if len(values) == 0 then return true end if
    maximum = 1
    for each value in values
      if value > maximum then maximum = value end if
    end for
    width = control.width - 24
    height = control.height - 24
    step = width / len(values)
    px = 12; py = height + 12
    for i = 0 to len(values) - 1
      x = 12 + i * step
      y = 12 + height - values[i] * height / maximum
      if chartType == "line" then
        if i > 0 then _advancedDraw(control, 1, px, py, x, y, color, "") end if
      else
        _advancedDraw(control, 2, x, y, step - 3, height + 12 - y, color, "")
      end if
      px = x; py = y
    end for
    return true
  end function

end struct

/// Native PropertyGrid operations.
struct PropertyGrid
  /// Creates an editable two-column property table.
  /// @param app app supplied by the caller.
  /// @param parent parent supplied by the caller.
  /// @param id id supplied by the caller.
  /// @param text text supplied by the caller.
  /// @param x x supplied by the caller.
  /// @param y y supplied by the caller.
  /// @param width width supplied by the caller.
  /// @param height height supplied by the caller.
  /// @param items items supplied by the caller.
  static function create(app, parent, id, text, x, y, width, height, items)
    rows = []
    for each item in items
      row = item
      if typeof(item) == "array" then row = _joinText(item, "\t") end if
      rows = rows + [row]
    end for
    c = DataGrid.create(app, parent, id, text, x, y, width, height, ["Property", "Value"], rows, -1)
    Control.setEditable(c, true)
    return c
  end function

  /// Returns the property value at a row.
  /// @param control control supplied by the caller.
  /// @param row row supplied by the caller.
  static function getValue(control, row)
    return Control.getCellText(control, row, 1)
  end function

  /// Updates the property value at a row.
  /// @param control control supplied by the caller.
  /// @param row row supplied by the caller.
  /// @param value value supplied by the caller.
  static function setValue(control, row, value)
    return Control.setCellText(control, row, 1, value)
  end function

end struct

