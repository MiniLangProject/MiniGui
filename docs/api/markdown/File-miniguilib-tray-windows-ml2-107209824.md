# `MiniGuiLib/tray_windows.ml2`

[Home](README.md) · [Files](Files.md)

Windows notification icon lifecycle, action menu and timed balloon handling.

Package: [`MiniGuiLib.tray_windows`](Package-miniguilib-tray-windows-1125460124.md)

Reachable from entry: **no**

## Imports

- `process_native.ml2` as `trayProcess` → [MiniGuiLib/process_native.ml2](File-miniguilib-process-native-ml2-1417470347.md)
- `std/string.ml` as `strings` → `../MiniLangCompilerML/std/string.ml` — external dependency
- `std/time.ml` as `clock` → `../MiniLangCompilerML/std/time.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-tray-windows-action-string-action-dynamic-tray-int-event-int-position-miniguilib-tray-windows-ml2-842058081"></a>
### action

```ml2
string action(dynamic tray,int event,int position)
```

Translate a notification icon callback into a controller action.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tray` | `dynamic` | — | Notification icon state. |
| `event` | `int` | — | Normalized input or window event. |
| `position` | `int` | — | Packed screen position. |


**Returns:** Tray action selected by the user.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L209)

<a id="function-function-miniguilib-tray-windows-add-dynamic-add-dynamic-tray-miniguilib-tray-windows-ml2-455220378"></a>
### add

```ml2
dynamic add(dynamic tray)
```

Register the icon with the Windows notification area. Returns true when registration succeeded.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tray` | `dynamic` | — | Notification icon state. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L134)

<a id="extern_function-extern-function-miniguilib-tray-windows-appendmenuw-extern-bool-appendmenuw-ptr-menu-u32-flags-ptr-id-wstr-label-from-user32-dll-miniguilib-tray-windows-ml2-2133292784"></a>
### AppendMenuW

```ml2
extern bool AppendMenuW(ptr menu,u32 flags,ptr id,wstr label) from "user32.dll"
```

Bind AppendMenuW from user32.dll for tray windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `menu` | `ptr` | — | Native menu handle. |
| `flags` | `u32` | — | Option bits defined by this entry point. |
| `id` | `ptr` | — | Stable identifier used for lookup. |
| `label` | `wstr` | — | Display text. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L37)

<a id="function-function-miniguilib-tray-windows-background-bool-background-dynamic-owner-miniguilib-tray-windows-ml2-703143756"></a>
### background

```ml2
bool background(dynamic owner)
```

Check whether a native top-level window is minimized or invisible.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `dynamic` | — | Top-level window associated with the tray icon. |


**Returns:** True for a background window.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L228)

<a id="function-function-miniguilib-tray-windows-balloon-dynamic-balloon-dynamic-tray-string-title-string-message-string-severity-int-duration-miniguilib-tray-windows-ml2-385934904"></a>
### balloon

```ml2
dynamic balloon(dynamic tray,string title,string message,string severity,int duration)
```

Display a notification and remember its expiration time.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tray` | `dynamic` | — | Notification icon state. |
| `title` | `string` | — | Window or notification caption. |
| `message` | `string` | — | Diagnostic or dialog text. |
| `severity` | `string` | — | Notification icon category. |
| `duration` | `int` | — | Requested display interval in milliseconds. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L174)

<a id="constant-constant-miniguilib-tray-windows-callback-message-const-callback-message-0x8055-miniguilib-tray-windows-ml2-1538645971"></a>
### CALLBACK_MESSAGE

```ml2
const CALLBACK_MESSAGE = 0x8055
```

Private Windows message for notification icon events.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L77)

<a id="function-function-miniguilib-tray-windows-close-dynamic-close-dynamic-tray-miniguilib-tray-windows-ml2-2000194402"></a>
### close

```ml2
dynamic close(dynamic tray)
```

Remove the icon from the notification area.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tray` | `dynamic` | — | Notification icon state. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L162)

<a id="function-function-miniguilib-tray-windows-coordinate-int-coordinate-int-value-miniguilib-tray-windows-ml2-2110216911"></a>
### coordinate

```ml2
int coordinate(int value)
```

Internal helper. Decode a signed mouse coordinate from the tray callback.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `int` | — | Text or packed coordinate to encode or decode. |


**Returns:** Signed screen coordinate.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L201)

<a id="extern_function-extern-function-miniguilib-tray-windows-createpopupmenu-extern-ptr-createpopupmenu-from-user32-dll-miniguilib-tray-windows-ml2-1902989763"></a>
### CreatePopupMenu

```ml2
extern ptr CreatePopupMenu() from "user32.dll"
```

Bind CreatePopupMenu from user32.dll for tray windows.


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L29)

<a id="extern_function-extern-function-miniguilib-tray-windows-destroymenu-extern-bool-destroymenu-ptr-menu-from-user32-dll-miniguilib-tray-windows-ml2-244064530"></a>
### DestroyMenu

```ml2
extern bool DestroyMenu(ptr menu) from "user32.dll"
```

Release a menu and its attached submenus.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `menu` | `ptr` | — | Native menu handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L42)

<a id="function-function-miniguilib-tray-windows-expire-dynamic-expire-dynamic-tray-int-now-miniguilib-tray-windows-ml2-89931909"></a>
### expire

```ml2
dynamic expire(dynamic tray,int now)
```

Clear an elapsed notification without blocking the message loop.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tray` | `dynamic` | — | Notification icon state. |
| `now` | `int` | — | Monotonic time in milliseconds. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L191)

<a id="function-function-miniguilib-tray-windows-icondata-dynamic-icondata-dynamic-tray-int-flags-miniguilib-tray-windows-ml2-459269292"></a>
### iconData

```ml2
dynamic iconData(dynamic tray,int flags)
```

Internal helper. Construct the native notification icon record. Returns serialized Win32 icon data.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tray` | `dynamic` | — | Notification icon state. |
| `flags` | `int` | — | Native option bits. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L118)

<a id="extern_function-extern-function-miniguilib-tray-windows-isiconic-extern-bool-isiconic-ptr-window-from-user32-dll-miniguilib-tray-windows-ml2-424581225"></a>
### IsIconic

```ml2
extern bool IsIconic(ptr window) from "user32.dll"
```

Bind IsIconic from user32.dll for tray windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L69)

<a id="extern_function-extern-function-miniguilib-tray-windows-iswindowvisible-extern-bool-iswindowvisible-ptr-window-from-user32-dll-miniguilib-tray-windows-ml2-2006300391"></a>
### IsWindowVisible

```ml2
extern bool IsWindowVisible(ptr window) from "user32.dll"
```

Bind IsWindowVisible from user32.dll for tray windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L74)

<a id="extern_function-extern-function-miniguilib-tray-windows-loadiconw-extern-ptr-loadiconw-ptr-instance-ptr-name-from-user32-dll-miniguilib-tray-windows-ml2-2121100809"></a>
### LoadIconW

```ml2
extern ptr LoadIconW(ptr instance, ptr name) from "user32.dll"
```

Bind LoadIconW from user32.dll for tray windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `instance` | `ptr` | — | Module supplying the resource. |
| `name` | `ptr` | — | Native name or output buffer for the requested name. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L25)

<a id="function-function-miniguilib-tray-windows-open-dynamic-open-dynamic-owner-dynamic-icon-string-title-string-restorelabel-string-exitlabel-miniguilib-tray-windows-ml2-239592660"></a>
### open

```ml2
dynamic open(dynamic owner,dynamic icon,string title,string restoreLabel,string exitLabel)
```

Create a Windows tray icon and remember the taskbar restart message. Returns tray state or a registration error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `dynamic` | — | Top-level window associated with the tray icon. |
| `icon` | `dynamic` | — | Native icon handle. |
| `title` | `string` | — | Window or notification caption. |
| `restoreLabel` | `string` | — | Caption of the restore command. |
| `exitLabel` | `string` | — | Caption of the exit command. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L152)

<a id="extern_function-extern-function-miniguilib-tray-windows-registerwindowmessagew-extern-u32-registerwindowmessagew-wstr-name-from-user32-dll-miniguilib-tray-windows-ml2-1953810542"></a>
### RegisterWindowMessageW

```ml2
extern u32 RegisterWindowMessageW(wstr name) from "user32.dll"
```

Bind RegisterWindowMessageW from user32.dll for tray windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `name` | `wstr` | — | Native name or output buffer for the requested name. |


**Returns:** Unsigned status, identifier or count from RegisterWindowMessageW.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L19)

<a id="function-function-miniguilib-tray-windows-setbackground-dynamic-setbackground-dynamic-owner-bool-hidden-miniguilib-tray-windows-ml2-1902071799"></a>
### setBackground

```ml2
dynamic setBackground(dynamic owner,bool hidden)
```

Hide the window or bring it back to the foreground.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `dynamic` | — | Top-level window associated with the tray icon. |
| `hidden` | `bool` | — | Hide when true and restore when false. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L233)

<a id="extern_function-extern-function-miniguilib-tray-windows-setforegroundwindow-extern-bool-setforegroundwindow-ptr-window-from-user32-dll-miniguilib-tray-windows-ml2-1352901043"></a>
### SetForegroundWindow

```ml2
extern bool SetForegroundWindow(ptr window) from "user32.dll"
```

Request activation of a top-level window.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L58)

<a id="extern_function-extern-function-miniguilib-tray-windows-shell-notifyiconw-extern-bool-shell-notifyiconw-u32-message-bytes-data-from-shell32-dll-miniguilib-tray-windows-ml2-516113688"></a>
### Shell_NotifyIconW

```ml2
extern bool Shell_NotifyIconW(u32 message, bytes data) from "shell32.dll"
```

Bind Shell_NotifyIconW from shell32.dll for tray windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `message` | `u32` | — | Native message number or message record. |
| `data` | `bytes` | — | Native structure for the requested operation. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L14)

<a id="extern_function-extern-function-miniguilib-tray-windows-showwindow-extern-bool-showwindow-ptr-window-i32-command-from-user32-dll-miniguilib-tray-windows-ml2-1371869796"></a>
### ShowWindow

```ml2
extern bool ShowWindow(ptr window,i32 command) from "user32.dll"
```

Bind ShowWindow from user32.dll for tray windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `command` | `i32` | — | Native operation or child command line. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L64)

<a id="extern_function-extern-function-miniguilib-tray-windows-trackpopupmenu-extern-u32-trackpopupmenu-ptr-menu-u32-flags-i32-x-i32-y-i32-reserved-ptr-owner-ptr-rectangle-from-user32-dll-miniguilib-tray-windows-ml2-1718552912"></a>
### TrackPopupMenu

```ml2
extern u32 TrackPopupMenu(ptr menu,u32 flags,i32 x,i32 y,i32 reserved,ptr owner,ptr rectangle) from "user32.dll"
```

Bind TrackPopupMenu from user32.dll for tray windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `menu` | `ptr` | — | Native menu handle. |
| `flags` | `u32` | — | Option bits defined by this entry point. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `reserved` | `i32` | — | Reserved by the native API. |
| `owner` | `ptr` | — | Native owner handle. |
| `rectangle` | `ptr` | — | Native RECT structure. |


**Returns:** Unsigned status, identifier or count from TrackPopupMenu.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L53)

- [MiniGuiLib.tray_windows.Tray](Type-miniguilib-tray-windows-tray-1738244570.md) — struct
<a id="function-function-miniguilib-tray-windows-utf16field-dynamic-utf16field-dynamic-data-int-offset-int-units-string-value-miniguilib-tray-windows-ml2-1628220422"></a>
### utf16Field

```ml2
dynamic utf16Field(dynamic data,int offset,int units,string value)
```

Internal helper. Copy text into a fixed-width Unicode notification field.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `data` | `dynamic` | — | Writable notification record. |
| `offset` | `int` | — | Starting byte in the notification record. |
| `units` | `int` | — | Available UTF-16 code units. |
| `value` | `string` | — | Text or packed coordinate to encode or decode. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/tray_windows.ml2#L103)
