# `MiniGuiLib/surface_windows.ml2`

[Home](README.md) · [Files](Files.md)

Windows implementation. Shared native drawing and input interface with explicit SVG recording.

Package: [`MiniGuiLib.surface_windows`](Package-miniguilib-surface-windows-1573227579.md)

Reachable from entry: **no**

## Imports

- `clipboard_windows.ml2` as `nativeClipboard` → [MiniGuiLib/clipboard_windows.ml2](File-miniguilib-clipboard-windows-ml2-1197082532.md)
- `MiniGuiLib/minigui.ml` as `gui` → [MiniGuiLib/minigui.ml](File-miniguilib-minigui-ml-1319721044.md)
- `std/bytes.ml` as `bin` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `std/fs.ml` as `surfaceFiles` → `../MiniLangCompilerML/std/fs.ml` — external dependency
- `std/path.ml` as `surfacePaths` → `../MiniLangCompilerML/std/path.ml` — external dependency
- `std/process.ml` as `surfaceProcess` → `../MiniLangCompilerML/std/process.ml` — external dependency
- `std/time.ml` as `surfaceClock` → `../MiniLangCompilerML/std/time.ml` — external dependency
- `surface_types.ml2` as `types` → [MiniGuiLib/surface_types.ml2](File-miniguilib-surface-types-ml2-316870317.md)
- `tray_windows.ml2` as `nativeTray` → [MiniGuiLib/tray_windows.ml2](File-miniguilib-tray-windows-ml2-107209824.md)

## Declarations

<a id="global-global-miniguilib-surface-windows-activewindow-dynamic-activewindow-miniguilib-surface-windows-ml2-1143751941"></a>
### activeWindow

```ml2
dynamic activeWindow
```

Single GUI thread/window for this first desktop backend. Native callbacks defer close/paint decisions to poll so the host can protect unsaved changes. Native handle currently receiving surface messages.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L492)

<a id="extern_function-extern-function-miniguilib-surface-windows-adjustwindowrectex-extern-bool-adjustwindowrectex-bytes-rectangle-u32-style-bool-hasmenu-u32-extendedstyle-from-user32-dll-miniguilib-surface-windows-ml2-995428523"></a>
### AdjustWindowRectEx

```ml2
extern bool AdjustWindowRectEx(bytes rectangle, u32 style, bool hasMenu, u32 extendedStyle) from "user32.dll"
```

Convert desired client bounds to decorated window bounds.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `rectangle` | `bytes` | — | Native RECT structure. |
| `style` | `u32` | — | Native style flags. |
| `hasMenu` | `bool` | — | Include the menu bar in the calculation. |
| `extendedStyle` | `u32` | — | Extended window style bits. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L122)

<a id="function-function-miniguilib-surface-windows-alphabitmap-dynamic-alphabitmap-dynamic-window-int-x-int-y-int-width-int-height-string-key-dynamic-bmp-miniguilib-surface-windows-ml2-1214204244"></a>
### alphaBitmap

```ml2
dynamic alphaBitmap(dynamic window, int x, int y, int width, int height, string key, dynamic bmp)
```

Windows backend. Scale a cached premultiplied BGRA bitmap or embed its original image in SVG. Returns the drawing result or an image error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `key` | `string` | — | Stable bitmap cache identifier. |
| `bmp` | `dynamic` | — | Bottom-up 32-bit BMP with premultiplied BGRA pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1567)

<a id="extern_function-extern-function-miniguilib-surface-windows-bitblt-extern-bool-bitblt-ptr-destination-i32-x-i32-y-i32-width-i32-height-ptr-source-i32-sourcex-i32-sourcey-u32-operation-from-gdi32-dll-miniguilib-surface-windows-ml2-1704198831"></a>
### BitBlt

```ml2
extern bool BitBlt(ptr destination, i32 x, i32 y, i32 width, i32 height, ptr source, i32 sourceX, i32 sourceY, u32 operation) from "gdi32.dll"
```

Bind BitBlt from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `destination` | `ptr` | — | Output address or target drawing context. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `source` | `ptr` | — | Source buffer or device context. |
| `sourceX` | `i32` | — | Left source coordinate. |
| `sourceY` | `i32` | — | Top source coordinate. |
| `operation` | `u32` | — | Shell verb or raster operation. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L216)

<a id="function-function-miniguilib-surface-windows-bitmap-dynamic-bitmap-dynamic-window-int-x-int-y-int-width-int-height-string-path-miniguilib-surface-windows-ml2-107110752"></a>
### bitmap

```ml2
dynamic bitmap(dynamic window, int x, int y, int width, int height, string path)
```

Windows backend. Load and scale a bitmap from a file. Returns the drawing result or a loading error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1520)

<a id="function-function-miniguilib-surface-windows-cachebitmap-dynamic-cachebitmap-dynamic-window-string-key-dynamic-handle-int-width-int-height-miniguilib-surface-windows-ml2-1418718608"></a>
### cacheBitmap

```ml2
dynamic cacheBitmap(dynamic window, string key, dynamic handle, int width, int height)
```

Internal helper. Windows backend. Select a bitmap into a drawing context and retain it until close. Returns a cached image entry or error 7112.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `key` | `string` | — | Stable bitmap cache identifier. |
| `handle` | `dynamic` | — | Native resource handle. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1469)

<a id="global-global-miniguilib-surface-windows-capturelost-bool-capturelost-miniguilib-surface-windows-ml2-1540056204"></a>
### captureLost

```ml2
bool captureLost
```

Whether pointer capture has been revoked.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L508)

<a id="function-function-miniguilib-surface-windows-clear-dynamic-clear-dynamic-window-int-color-miniguilib-surface-windows-ml2-1954841202"></a>
### clear

```ml2
dynamic clear(dynamic window, int color)
```

Windows backend. Paint the entire drawing area with one color.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1148)

<a id="extern_function-extern-function-miniguilib-surface-windows-clienttoscreen-extern-bool-clienttoscreen-ptr-window-bytes-point-from-user32-dll-miniguilib-surface-windows-ml2-176491938"></a>
### ClientToScreen

```ml2
extern bool ClientToScreen(ptr window, bytes point) from "user32.dll"
```

Bind ClientToScreen from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `point` | `bytes` | — | Buffer for the screen or client coordinate pair. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L49)

<a id="function-function-miniguilib-surface-windows-clip-dynamic-clip-dynamic-window-int-x-int-y-int-width-int-height-miniguilib-surface-windows-ml2-1058112972"></a>
### clip

```ml2
dynamic clip(dynamic window, int x, int y, int width, int height)
```

Windows backend. Intersect drawing with a client rectangle until resetClip.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1319)

<a id="function-function-miniguilib-surface-windows-close-dynamic-close-dynamic-window-miniguilib-surface-windows-ml2-1452488766"></a>
### close

```ml2
dynamic close(dynamic window)
```

Windows backend. Release the window and its drawing resources on the owner thread.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L882)

<a id="global-global-miniguilib-surface-windows-closepending-bool-closepending-miniguilib-surface-windows-ml2-1262657264"></a>
### closePending

```ml2
bool closePending
```

Deferred close notification for the next poll.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L500)

<a id="extern_function-extern-function-miniguilib-surface-windows-createcompatiblebitmap-extern-ptr-createcompatiblebitmap-ptr-dc-i32-width-i32-height-from-gdi32-dll-miniguilib-surface-windows-ml2-1449072942"></a>
### CreateCompatibleBitmap

```ml2
extern ptr CreateCompatibleBitmap(ptr dc, i32 width, i32 height) from "gdi32.dll"
```

Bind CreateCompatibleBitmap from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L172)

<a id="extern_function-extern-function-miniguilib-surface-windows-createcompatibledc-extern-ptr-createcompatibledc-ptr-dc-from-gdi32-dll-miniguilib-surface-windows-ml2-863073421"></a>
### CreateCompatibleDC

```ml2
extern ptr CreateCompatibleDC(ptr dc) from "gdi32.dll"
```

Bind CreateCompatibleDC from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L165)

<a id="extern_function-extern-function-miniguilib-surface-windows-createdibsection-extern-ptr-createdibsection-ptr-dc-bytes-info-u32-usage-bytes-pixels-ptr-section-u32-offset-from-gdi32-dll-miniguilib-surface-windows-ml2-2038077579"></a>
### CreateDIBSection

```ml2
extern ptr CreateDIBSection(ptr dc, bytes info, u32 usage, bytes pixels, ptr section, u32 offset) from "gdi32.dll"
```

Bind CreateDIBSection from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `info` | `bytes` | — | Native information structure. |
| `usage` | `u32` | — | Color table interpretation. |
| `pixels` | `bytes` | — | Output address for bitmap pixel storage. |
| `section` | `ptr` | — | Optional shared bitmap section. |
| `offset` | `u32` | — | Starting byte offset. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L182)

<a id="extern_function-extern-function-miniguilib-surface-windows-createfontindirectw-extern-ptr-createfontindirectw-bytes-description-from-gdi32-dll-miniguilib-surface-windows-ml2-795557015"></a>
### CreateFontIndirectW

```ml2
extern ptr CreateFontIndirectW(bytes description) from "gdi32.dll"
```

Bind CreateFontIndirectW from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `description` | `bytes` | — | Native description or accessible help text. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L305)

<a id="extern_function-extern-function-miniguilib-surface-windows-createfontw-extern-ptr-createfontw-i32-height-i32-width-i32-escapement-i32-orientation-i32-weight-u32-italic-u32-underline-u32-strikeout-u32-charset-u32-outprecision-u32-clipprecision-u32-quality-u32-pitchandfamily-wstr-face-from-gdi32-dll-miniguilib-surface-windows-ml2-1972771059"></a>
### CreateFontW

```ml2
extern ptr CreateFontW(i32 height, i32 width, i32 escapement, i32 orientation, i32 weight, u32 italic, u32 underline, u32 strikeOut, u32 charSet, u32 outPrecision, u32 clipPrecision, u32 quality, u32 pitchAndFamily, wstr face) from "gdi32.dll"
```

Bind CreateFontW from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `height` | `i32` | — | Vertical extent in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `escapement` | `i32` | — | Baseline angle in tenths of a degree. |
| `orientation` | `i32` | — | Character angle in tenths of a degree. |
| `weight` | `i32` | — | Requested font weight. |
| `italic` | `u32` | — | Request italic type. |
| `underline` | `u32` | — | Request underlined type. |
| `strikeOut` | `u32` | — | Request strikeout text. |
| `charSet` | `u32` | — | Character set selector. |
| `outPrecision` | `u32` | — | Font matching policy. |
| `clipPrecision` | `u32` | — | Font clipping policy. |
| `quality` | `u32` | — | Font rendering quality selector. |
| `pitchAndFamily` | `u32` | — | Font pitch and family flags. |
| `face` | `wstr` | — | Requested typeface name. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L450)

<a id="extern_function-extern-function-miniguilib-surface-windows-createpen-extern-ptr-createpen-i32-style-i32-width-u32-color-from-gdi32-dll-miniguilib-surface-windows-ml2-1722077926"></a>
### CreatePen

```ml2
extern ptr CreatePen(i32 style, i32 width, u32 color) from "gdi32.dll"
```

Allocate a GDI stroke using the requested width and color.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `style` | `i32` | — | Native style flags. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `color` | `u32` | — | Packed RGB color. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L229)

<a id="extern_function-extern-function-miniguilib-surface-windows-createsolidbrush-extern-ptr-createsolidbrush-u32-color-from-gdi32-dll-miniguilib-surface-windows-ml2-486453167"></a>
### CreateSolidBrush

```ml2
extern ptr CreateSolidBrush(u32 color) from "gdi32.dll"
```

Allocate a single-color GDI fill brush.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `color` | `u32` | — | Packed RGB color. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L222)

<a id="global-global-miniguilib-surface-windows-currentapplication-dynamic-currentapplication-miniguilib-surface-windows-ml2-1955753575"></a>
### currentApplication

```ml2
dynamic currentApplication
```

Application dispatching the active surface's events.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L494)

<a id="global-global-miniguilib-surface-windows-cursorhandle-dynamic-cursorhandle-miniguilib-surface-windows-ml2-1331409133"></a>
### cursorHandle

```ml2
dynamic cursorHandle
```

Cached system cursor handle.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L538)

<a id="global-global-miniguilib-surface-windows-cursorshape-string-cursorshape-miniguilib-surface-windows-ml2-316655133"></a>
### cursorShape

```ml2
string cursorShape
```

Name of the selected cursor.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L540)

<a id="global-global-miniguilib-surface-windows-cursorwindow-dynamic-cursorwindow-miniguilib-surface-windows-ml2-1381874953"></a>
### cursorWindow

```ml2
dynamic cursorWindow
```

Window that owns the selected pointer.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L536)

<a id="extern_function-extern-function-miniguilib-surface-windows-deletedc-extern-bool-deletedc-ptr-dc-from-gdi32-dll-miniguilib-surface-windows-ml2-2120242647"></a>
### DeleteDC

```ml2
extern bool DeleteDC(ptr dc) from "gdi32.dll"
```

Bind DeleteDC from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L203)

<a id="extern_function-extern-function-miniguilib-surface-windows-deleteobject-extern-bool-deleteobject-ptr-object-from-gdi32-dll-miniguilib-surface-windows-ml2-1202678601"></a>
### DeleteObject

```ml2
extern bool DeleteObject(ptr object) from "gdi32.dll"
```

Bind DeleteObject from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `object` | `ptr` | — | Native drawing object handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L234)

<a id="extern_function-extern-function-miniguilib-surface-windows-dispatchmessagew-extern-i64-dispatchmessagew-bytes-message-from-user32-dll-miniguilib-surface-windows-ml2-1837163038"></a>
### DispatchMessageW

```ml2
extern i64 DispatchMessageW(bytes message) from "user32.dll"
```

Bind DispatchMessageW from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `message` | `bytes` | — | Native message number or message record. |


**Returns:** Native result from DispatchMessageW.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L147)

<a id="function-function-miniguilib-surface-windows-disposeapplication-void-disposeapplication-dynamic-application-miniguilib-surface-windows-ml2-84390851"></a>
### disposeApplication

```ml2
void disposeApplication(dynamic application)
```

Internal helper. Windows backend. Release the application used by a closing Windows surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `application` | `dynamic` | — | MiniGui application owning the window. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L761)

<a id="extern_function-extern-function-miniguilib-surface-windows-drawtextw-extern-i32-drawtextw-ptr-dc-wstr-text-i32-length-bytes-bounds-u32-flags-from-user32-dll-miniguilib-surface-windows-ml2-448870102"></a>
### DrawTextW

```ml2
extern i32 DrawTextW(ptr dc, wstr text, i32 length, bytes bounds, u32 flags) from "user32.dll"
```

Bind DrawTextW from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `text` | `wstr` | — | Text to transfer or display. |
| `length` | `i32` | — | Number of input units or available output units. |
| `bounds` | `bytes` | — | Rectangle in the parent's coordinate system. |
| `flags` | `u32` | — | Option bits defined by this entry point. |


**Returns:** Signed bridge result from DrawTextW.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L461)

<a id="extern_function-extern-function-miniguilib-surface-windows-ellipse-extern-bool-ellipse-ptr-dc-i32-left-i32-top-i32-right-i32-bottom-from-gdi32-dll-miniguilib-surface-windows-ml2-1746909384"></a>
### Ellipse

```ml2
extern bool Ellipse(ptr dc, i32 left, i32 top, i32 right, i32 bottom) from "gdi32.dll"
```

Bind Ellipse from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `left` | `i32` | — | Left boundary in pixels. |
| `top` | `i32` | — | Upper boundary in pixels. |
| `right` | `i32` | — | Right boundary in pixels. |
| `bottom` | `i32` | — | Lower boundary in pixels. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L345)

<a id="function-function-miniguilib-surface-windows-ellipse-dynamic-ellipse-dynamic-window-int-x-int-y-int-width-int-height-int-color-miniguilib-surface-windows-ml2-1339131058"></a>
### ellipse

```ml2
dynamic ellipse(dynamic window, int x, int y, int width, int height, int color)
```

Windows backend. Fill an ellipse inscribed in the specified rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1372)

<a id="function-function-miniguilib-surface-windows-enabletray-dynamic-enabletray-dynamic-window-string-title-string-restorelabel-string-exitlabel-miniguilib-surface-windows-ml2-947183969"></a>
### enableTray

```ml2
dynamic enableTray(dynamic window,string title,string restoreLabel,string exitLabel)
```

Windows backend. Register a notification icon with restore and exit commands. Returns whether the backend registered the icon.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |
| `restoreLabel` | `string` | — | Caption of the restore command. |
| `exitLabel` | `string` | — | Caption of the exit command. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1599)

<a id="extern_function-extern-function-miniguilib-surface-windows-fillrect-extern-i32-fillrect-ptr-dc-bytes-rectangle-ptr-brush-from-user32-dll-miniguilib-surface-windows-ml2-229807144"></a>
### FillRect

```ml2
extern i32 FillRect(ptr dc, bytes rectangle, ptr brush) from "user32.dll"
```

Bind FillRect from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `rectangle` | `bytes` | — | Native RECT structure. |
| `brush` | `ptr` | — | Native fill brush. |


**Returns:** Signed bridge result from FillRect.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L160)

<a id="global-global-miniguilib-surface-windows-firstactionseen-bool-firstactionseen-miniguilib-surface-windows-ml2-702691002"></a>
### firstActionSeen

```ml2
bool firstActionSeen
```

Whether the trace already recorded the first user action.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L528)

<a id="global-global-miniguilib-surface-windows-firstpointerseen-bool-firstpointerseen-miniguilib-surface-windows-ml2-783419008"></a>
### firstPointerSeen

```ml2
bool firstPointerSeen
```

Whether the trace already recorded pointer input.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L530)

<a id="function-function-miniguilib-surface-windows-focus-bool-focus-dynamic-window-miniguilib-surface-windows-ml2-526778327"></a>
### focus

```ml2
bool focus(dynamic window)
```

Windows backend. Return input focus to the drawing surface after editing a hosted control.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


**Returns:** True when the surface can receive focus.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L935)

<a id="function-function-miniguilib-surface-windows-fontfor-dynamic-fontfor-dynamic-window-int-size-int-weight-string-family-miniguilib-surface-windows-ml2-681080680"></a>
### fontFor

```ml2
dynamic fontFor(dynamic window, int size, int weight, string family)
```

Cached LOGFONTs avoid allocating an HFONT for every label on each repaint. Internal helper. Windows backend. Reuse or create a font for the current text style. Returns a window-owned font handle or stock fallback.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `size` | `int` | — | Font size in pixels. |
| `weight` | `int` | — | Requested font weight. |
| `family` | `string` | — | Font family, or an empty string for the default face. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1225)

<a id="extern_function-extern-function-miniguilib-surface-windows-gdialphablend-extern-bool-gdialphablend-ptr-destination-i32-x-i32-y-i32-width-i32-height-ptr-source-i32-sourcex-i32-sourcey-i32-sourcewidth-i32-sourceheight-u32-blend-from-gdi32-dll-miniguilib-surface-windows-ml2-2041305886"></a>
### GdiAlphaBlend

```ml2
extern bool GdiAlphaBlend(ptr destination, i32 x, i32 y, i32 width, i32 height, ptr source, i32 sourceX, i32 sourceY, i32 sourceWidth, i32 sourceHeight, u32 blend) from "gdi32.dll"
```

Bind GdiAlphaBlend from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `destination` | `ptr` | — | Output address or target drawing context. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `source` | `ptr` | — | Source buffer or device context. |
| `sourceX` | `i32` | — | Left source coordinate. |
| `sourceY` | `i32` | — | Top source coordinate. |
| `sourceWidth` | `i32` | — | Width of the source rectangle. |
| `sourceHeight` | `i32` | — | Height of the source rectangle. |
| `blend` | `u32` | — | Packed alpha blending settings. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L197)

<a id="extern_function-extern-function-miniguilib-surface-windows-gdiflush-extern-bool-gdiflush-from-gdi32-dll-miniguilib-surface-windows-ml2-1611016786"></a>
### GdiFlush

```ml2
extern bool GdiFlush() from "gdi32.dll"
```

Bind GdiFlush from gdi32.dll for surface windows.


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L300)

<a id="extern_function-extern-function-miniguilib-surface-windows-getcapture-extern-ptr-getcapture-from-user32-dll-miniguilib-surface-windows-ml2-734853699"></a>
### GetCapture

```ml2
extern ptr GetCapture() from "user32.dll"
```

Bind GetCapture from user32.dll for surface windows.


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L411)

<a id="extern_function-extern-function-miniguilib-surface-windows-getclassnamew-extern-i32-getclassnamew-ptr-window-bytes-output-i32-capacity-from-user32-dll-miniguilib-surface-windows-ml2-1063549167"></a>
### GetClassNameW

```ml2
extern i32 GetClassNameW(ptr window, bytes output, i32 capacity) from "user32.dll"
```

Copy the window class name to a UTF-16 buffer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `output` | `bytes` | — | Buffer receiving the native result. |
| `capacity` | `i32` | — | Maximum available output capacity. |


**Returns:** Signed bridge result from GetClassNameW.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L56)

<a id="extern_function-extern-function-miniguilib-surface-windows-getclientrect-extern-bool-getclientrect-ptr-window-bytes-rectangle-from-user32-dll-miniguilib-surface-windows-ml2-352995321"></a>
### GetClientRect

```ml2
extern bool GetClientRect(ptr window, bytes rectangle) from "user32.dll"
```

Bind GetClientRect from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `rectangle` | `bytes` | — | Native RECT structure. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L85)

<a id="function-function-miniguilib-surface-windows-getclipboardtext-dynamic-getclipboardtext-dynamic-window-miniguilib-surface-windows-ml2-188569478"></a>
### getClipboardText

```ml2
dynamic getClipboardText(dynamic window)
```

Windows backend. Read text from the desktop clipboard or the window-local MinUX or recording clipboard. Returns UTF-8 text, empty if absent, or a read error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1643)

<a id="extern_function-extern-function-miniguilib-surface-windows-getcursorpos-extern-bool-getcursorpos-bytes-point-from-user32-dll-miniguilib-surface-windows-ml2-682294340"></a>
### GetCursorPos

```ml2
extern bool GetCursorPos(bytes point) from "user32.dll"
```

Read the pointer position in screen pixels.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `point` | `bytes` | — | Buffer for the screen or client coordinate pair. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L37)

<a id="extern_function-extern-function-miniguilib-surface-windows-getdc-extern-ptr-getdc-ptr-window-from-user32-dll-miniguilib-surface-windows-ml2-654131175"></a>
### GetDC

```ml2
extern ptr GetDC(ptr window) from "user32.dll"
```

Bind GetDC from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L73)

<a id="extern_function-extern-function-miniguilib-surface-windows-getdevicecaps-extern-i32-getdevicecaps-ptr-dc-i32-index-from-gdi32-dll-miniguilib-surface-windows-ml2-193517759"></a>
### GetDeviceCaps

```ml2
extern i32 GetDeviceCaps(ptr dc, i32 index) from "gdi32.dll"
```

Bind GetDeviceCaps from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `index` | `i32` | — | Zero-based logical index. |


**Returns:** Signed bridge result from GetDeviceCaps.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L432)

<a id="extern_function-extern-function-miniguilib-surface-windows-getfocus-extern-ptr-getfocus-from-user32-dll-miniguilib-surface-windows-ml2-1896101739"></a>
### GetFocus

```ml2
extern ptr GetFocus() from "user32.dll"
```

Bind GetFocus from user32.dll for surface windows.


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L68)

<a id="extern_function-extern-function-miniguilib-surface-windows-getkeystate-extern-i32-getkeystate-i32-key-from-user32-dll-miniguilib-surface-windows-ml2-803630190"></a>
### GetKeyState

```ml2
extern i32 GetKeyState(i32 key) from "user32.dll"
```

GetKeyState returns a SHORT. The pinned compiler has no i16 extern return; read the integer return register and only inspect its defined low 16 bits. Bind GetKeyState from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `key` | `i32` | — | Native key code or resource identifier. |


**Returns:** Signed bridge result from GetKeyState.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L32)

<a id="extern_function-extern-function-miniguilib-surface-windows-getmonitorinfow-extern-bool-getmonitorinfow-ptr-monitor-bytes-info-from-user32-dll-miniguilib-surface-windows-ml2-489713208"></a>
### GetMonitorInfoW

```ml2
extern bool GetMonitorInfoW(ptr monitor, bytes info) from "user32.dll"
```

Read display bounds and the usable monitor work area.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `monitor` | `ptr` | — | Display monitor handle. |
| `info` | `bytes` | — | Native information structure. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L97)

<a id="extern_function-extern-function-miniguilib-surface-windows-getobjectw-extern-i32-getobjectw-ptr-object-i32-size-bytes-output-from-gdi32-dll-miniguilib-surface-windows-ml2-1838541666"></a>
### GetObjectW

```ml2
extern i32 GetObjectW(ptr object, i32 size, bytes output) from "gdi32.dll"
```

Bind GetObjectW from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `object` | `ptr` | — | Native drawing object handle. |
| `size` | `i32` | — | Buffer or structure size as defined by the native call. |
| `output` | `bytes` | — | Buffer receiving the native result. |


**Returns:** Signed bridge result from GetObjectW.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L369)

<a id="extern_function-extern-function-miniguilib-surface-windows-getstockobject-extern-ptr-getstockobject-i32-index-from-gdi32-dll-miniguilib-surface-windows-ml2-400040686"></a>
### GetStockObject

```ml2
extern ptr GetStockObject(i32 index) from "gdi32.dll"
```

Bind GetStockObject from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `index` | `i32` | — | Zero-based logical index. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L245)

<a id="extern_function-extern-function-miniguilib-surface-windows-getsystemmetrics-extern-i32-getsystemmetrics-i32-index-from-user32-dll-miniguilib-surface-windows-ml2-707103633"></a>
### GetSystemMetrics

```ml2
extern i32 GetSystemMetrics(i32 index) from "user32.dll"
```

Bind GetSystemMetrics from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `index` | `i32` | — | Zero-based logical index. |


**Returns:** Signed bridge result from GetSystemMetrics.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L114)

<a id="extern_function-extern-function-miniguilib-surface-windows-gettextextentpoint32w-extern-bool-gettextextentpoint32w-ptr-dc-wstr-text-i32-length-bytes-size-from-gdi32-dll-miniguilib-surface-windows-ml2-1848448638"></a>
### GetTextExtentPoint32W

```ml2
extern bool GetTextExtentPoint32W(ptr dc, wstr text, i32 length, bytes size) from "gdi32.dll"
```

Bind GetTextExtentPoint32W from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `text` | `wstr` | — | Text to transfer or display. |
| `length` | `i32` | — | Number of input units or available output units. |
| `size` | `bytes` | — | Buffer or structure size as defined by the native call. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L469)

<a id="extern_function-extern-function-miniguilib-surface-windows-getwindowplacement-extern-bool-getwindowplacement-ptr-window-bytes-placement-from-user32-dll-miniguilib-surface-windows-ml2-1823744341"></a>
### GetWindowPlacement

```ml2
extern bool GetWindowPlacement(ptr window, bytes placement) from "user32.dll"
```

Bind GetWindowPlacement from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `placement` | `bytes` | — | Serialized window placement. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L103)

<a id="extern_function-extern-function-miniguilib-surface-windows-intersectcliprect-extern-i32-intersectcliprect-ptr-dc-i32-left-i32-top-i32-right-i32-bottom-from-gdi32-dll-miniguilib-surface-windows-ml2-590004680"></a>
### IntersectClipRect

```ml2
extern i32 IntersectClipRect(ptr dc, i32 left, i32 top, i32 right, i32 bottom) from "gdi32.dll"
```

Bind IntersectClipRect from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `left` | `i32` | — | Left boundary in pixels. |
| `top` | `i32` | — | Upper boundary in pixels. |
| `right` | `i32` | — | Right boundary in pixels. |
| `bottom` | `i32` | — | Lower boundary in pixels. |


**Returns:** Signed bridge result from IntersectClipRect.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L325)

<a id="extern_function-extern-function-miniguilib-surface-windows-isdialogmessagew-extern-bool-isdialogmessagew-ptr-window-bytes-message-from-user32-dll-miniguilib-surface-windows-ml2-304924187"></a>
### IsDialogMessageW

```ml2
extern bool IsDialogMessageW(ptr window, bytes message) from "user32.dll"
```

Bind IsDialogMessageW from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `message` | `bytes` | — | Native message number or message record. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L142)

<a id="extern_function-extern-function-miniguilib-surface-windows-iswindow-extern-bool-iswindow-ptr-window-from-user32-dll-miniguilib-surface-windows-ml2-271849031"></a>
### IsWindow

```ml2
extern bool IsWindow(ptr window) from "user32.dll"
```

Bind IsWindow from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L20)

<a id="function-function-miniguilib-surface-windows-keydown-bool-keydown-int-key-miniguilib-surface-windows-ml2-206895658"></a>
### keyDown

```ml2
bool keyDown(int key)
```

Internal helper. Windows backend. Test the high bit of the Windows key state.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `key` | `int` | — | Virtual key code to query. |


**Returns:** True while the key is held.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L647)

<a id="global-global-miniguilib-surface-windows-lastmaximized-bool-lastmaximized-miniguilib-surface-windows-ml2-1834409092"></a>
### lastMaximized

```ml2
bool lastMaximized
```

Previous maximized state used for resize detection.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L504)

<a id="function-function-miniguilib-surface-windows-line-dynamic-line-dynamic-window-int-x1-int-y1-int-x2-int-y2-int-color-miniguilib-surface-windows-ml2-1553823532"></a>
### line

```ml2
dynamic line(dynamic window, int x1, int y1, int x2, int y2, int color)
```

Windows backend. Draw a straight segment between two endpoints.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x1` | `int` | — | Horizontal start coordinate. |
| `y1` | `int` | — | Vertical start coordinate. |
| `x2` | `int` | — | Horizontal end coordinate. |
| `y2` | `int` | — | Vertical end coordinate. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1160)

<a id="extern_function-extern-function-miniguilib-surface-windows-lineto-extern-bool-lineto-ptr-dc-i32-x-i32-y-from-gdi32-dll-miniguilib-surface-windows-ml2-2146816448"></a>
### LineTo

```ml2
extern bool LineTo(ptr dc, i32 x, i32 y) from "gdi32.dll"
```

Bind LineTo from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L260)

<a id="function-function-miniguilib-surface-windows-loadalphabitmap-dynamic-loadalphabitmap-dynamic-window-string-identity-dynamic-data-miniguilib-surface-windows-ml2-1671951470"></a>
### loadAlphaBitmap

```ml2
dynamic loadAlphaBitmap(dynamic window, string identity, dynamic data)
```

Internal helper. Windows backend. Create a cached DIB from premultiplied 32-bit source bytes. Returns a cached image or error 7112.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `identity` | `string` | — | Stable image cache key. |
| `data` | `dynamic` | — | Source bytes to decode or embed. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1536)

<a id="function-function-miniguilib-surface-windows-loadbitmap-dynamic-loadbitmap-dynamic-window-string-path-miniguilib-surface-windows-ml2-933540716"></a>
### loadBitmap

```ml2
dynamic loadBitmap(dynamic window, string path)
```

Internal helper. Windows backend. Resolve and cache a BMP file for repeated drawing. Returns a cached image or error 7112.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1489)

<a id="extern_function-extern-function-miniguilib-surface-windows-loadcursorw-extern-ptr-loadcursorw-ptr-instance-ptr-name-from-user32-dll-miniguilib-surface-windows-ml2-158470573"></a>
### LoadCursorW

```ml2
extern ptr LoadCursorW(ptr instance, ptr name) from "user32.dll"
```

Bind LoadCursorW from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `instance` | `ptr` | — | Module supplying the resource. |
| `name` | `ptr` | — | Native name or output buffer for the requested name. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L417)

<a id="extern_function-extern-function-miniguilib-surface-windows-loadimagew-extern-ptr-loadimagew-ptr-instance-wstr-name-u32-kind-i32-width-i32-height-u32-flags-from-user32-dll-miniguilib-surface-windows-ml2-2098459259"></a>
### LoadImageW

```ml2
extern ptr LoadImageW(ptr instance, wstr name, u32 kind, i32 width, i32 height, u32 flags) from "user32.dll"
```

Bind LoadImageW from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `instance` | `ptr` | — | Module supplying the resource. |
| `name` | `wstr` | — | Native name or output buffer for the requested name. |
| `kind` | `u32` | — | Type or operation discriminator. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `flags` | `u32` | — | Option bits defined by this entry point. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L362)

<a id="function-function-miniguilib-surface-windows-measuretext-int-measuretext-dynamic-window-string-label-int-size-bool-bold-string-family-miniguilib-surface-windows-ml2-1881534965"></a>
### measureText

```ml2
int measureText(dynamic window, string label, int size, bool bold, string family)
```

Windows backend. Measure the horizontal advance for the specified text style.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `label` | `string` | — | Text to display. |
| `size` | `int` | — | Font size in pixels. |
| `bold` | `bool` | — | Select a heavier face. |
| `family` | `string` | — | Font family, or an empty string for the default face. |


**Returns:** Width in pixels, estimated for SVG recordings.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1269)

<a id="extern_function-extern-function-miniguilib-surface-windows-monitorfromrect-extern-ptr-monitorfromrect-bytes-rectangle-u32-flags-from-user32-dll-miniguilib-surface-windows-ml2-175592384"></a>
### MonitorFromRect

```ml2
extern ptr MonitorFromRect(bytes rectangle, u32 flags) from "user32.dll"
```

Locate the display nearest a proposed rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `rectangle` | `bytes` | — | Native RECT structure. |
| `flags` | `u32` | — | Option bits defined by this entry point. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L91)

<a id="extern_function-extern-function-miniguilib-surface-windows-movetoex-extern-bool-movetoex-ptr-dc-i32-x-i32-y-ptr-oldpoint-from-gdi32-dll-miniguilib-surface-windows-ml2-1300937585"></a>
### MoveToEx

```ml2
extern bool MoveToEx(ptr dc, i32 x, i32 y, ptr oldPoint) from "gdi32.dll"
```

Bind MoveToEx from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `oldPoint` | `ptr` | — | Optional previous drawing position. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L253)

<a id="function-function-miniguilib-surface-windows-open-dynamic-open-string-title-int-width-int-height-bool-transient-false-int-workareapercent-0-dynamic-placement-null-bool-centered-false-miniguilib-surface-windows-ml2-894584670"></a>
### open

```ml2
dynamic open(string title, int width, int height, bool transient = false, int workAreaPercent = 0, dynamic placement = null, bool centered = false)
```

Windows backend. Create a buffered window on the UI thread using client-pixel dimensions. Returns a surface window or a native startup error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `transient` | `bool` | <code>false</code> | Request a temporary borderless window. |
| `workAreaPercent` | `int` | <code>0</code> | Initial percentage of the monitor work area. |
| `placement` | `dynamic` | <code>null</code> | Saved desktop bounds and maximization state. |
| `centered` | `bool` | <code>false</code> | Request initial window centering. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L779)

<a id="function-function-miniguilib-surface-windows-openexternal-dynamic-openexternal-dynamic-window-string-url-miniguilib-surface-windows-ml2-207875858"></a>
### openExternal

```ml2
dynamic openExternal(dynamic window, string url)
```

Windows backend. Hand a link to the desktop's external application handler. Returns the launch result or an unsupported-backend error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `url` | `string` | — | Link passed to the desktop handler. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1721)

<a id="extern_function-extern-function-miniguilib-surface-windows-peekmessagew-extern-bool-peekmessagew-bytes-message-ptr-window-u32-minimum-u32-maximum-u32-remove-from-user32-dll-miniguilib-surface-windows-ml2-1016350017"></a>
### PeekMessageW

```ml2
extern bool PeekMessageW(bytes message, ptr window, u32 minimum, u32 maximum, u32 remove) from "user32.dll"
```

Inspect or remove the next message in the specified range.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `message` | `bytes` | — | Native message number or message record. |
| `window` | `ptr` | — | Native window handle. |
| `minimum` | `u32` | — | Lowest message identifier. |
| `maximum` | `u32` | — | Highest message identifier. |
| `remove` | `u32` | — | Queue removal option. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L131)

<a id="global-global-miniguilib-surface-windows-pendingdpi-int-pendingdpi-miniguilib-surface-windows-ml2-449805537"></a>
### pendingDpi

```ml2
int pendingDpi
```

Display scale awaiting delivery to the controller.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L506)

<a id="function-function-miniguilib-surface-windows-pickfile-dynamic-pickfile-dynamic-window-bool-savemode-string-initialpath-miniguilib-surface-windows-ml2-235993028"></a>
### pickFile

```ml2
dynamic pickFile(dynamic window, bool saveMode, string initialPath)
```

Windows backend. Prompt for an existing or new file using the surface as owner. Returns the selected path, an empty string on cancellation, or a backend error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `saveMode` | `bool` | — | Request a save dialog rather than an open dialog. |
| `initialPath` | `string` | — | Suggested directory or file name. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1580)

<a id="function-function-miniguilib-surface-windows-placementbuffer-dynamic-placementbuffer-miniguilib-surface-windows-ml2-302323621"></a>
### placementBuffer

```ml2
dynamic placementBuffer()
```

Internal helper. Windows backend. Allocate a WINDOWPLACEMENT structure and initialize its length. Returns writable structure buffer.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L702)

<a id="function-function-miniguilib-surface-windows-pointerposition-dynamic-pointerposition-dynamic-window-miniguilib-surface-windows-ml2-1774121746"></a>
### pointerPosition

```ml2
dynamic pointerPosition(dynamic window)
```

Windows backend. Sample the current pointer for a docking drag. Returns a coordinate pair or null when unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L925)

<a id="function-function-miniguilib-surface-windows-pointerworkarea-dynamic-pointerworkarea-miniguilib-surface-windows-ml2-561662333"></a>
### pointerWorkArea

```ml2
dynamic pointerWorkArea()
```

Internal helper. Windows backend. Locate the usable desktop area of the monitor under the pointer. Returns work area edges in screen coordinates.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L742)

<a id="function-function-miniguilib-surface-windows-poll-dynamic-poll-dynamic-window-miniguilib-surface-windows-ml2-1128494822"></a>
### poll

```ml2
dynamic poll(dynamic window)
```

Windows backend. Process pending input without blocking the UI thread. Returns one normalized event, with kind none when idle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1804)

<a id="function-function-miniguilib-surface-windows-pollonce-dynamic-pollonce-dynamic-window-miniguilib-surface-windows-ml2-2141252036"></a>
### pollOnce

```ml2
dynamic pollOnce(dynamic window)
```

Internal helper. Windows backend. Process one Windows message and update pending surface state. Returns a normalized event for the message.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L983)

<a id="extern_function-extern-function-miniguilib-surface-windows-polygon-extern-bool-polygon-ptr-dc-bytes-points-i32-count-from-gdi32-dll-miniguilib-surface-windows-ml2-196392720"></a>
### Polygon

```ml2
extern bool Polygon(ptr dc, bytes points, i32 count) from "gdi32.dll"
```

Bind Polygon from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `points` | `bytes` | — | Array of integer [x, y] coordinate pairs. |
| `count` | `i32` | — | Number of elements in the input or output buffer. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L352)

<a id="function-function-miniguilib-surface-windows-polygon-dynamic-polygon-dynamic-window-dynamic-points-int-color-miniguilib-surface-windows-ml2-1679744778"></a>
### polygon

```ml2
dynamic polygon(dynamic window, dynamic points, int color)
```

Windows backend. Fill the closed outline described by client points. Returns false when the backend cannot fill the polygon.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1423)

<a id="extern_function-extern-function-miniguilib-surface-windows-polyline-extern-bool-polyline-ptr-dc-bytes-points-i32-count-from-gdi32-dll-miniguilib-surface-windows-ml2-1091112740"></a>
### Polyline

```ml2
extern bool Polyline(ptr dc, bytes points, i32 count) from "gdi32.dll"
```

Bind Polyline from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `points` | `bytes` | — | Array of integer [x, y] coordinate pairs. |
| `count` | `i32` | — | Number of elements in the input or output buffer. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L267)

<a id="extern_function-extern-function-miniguilib-surface-windows-polypolyline-extern-bool-polypolyline-ptr-dc-bytes-points-bytes-counts-u32-lines-from-gdi32-dll-miniguilib-surface-windows-ml2-758795497"></a>
### PolyPolyline

```ml2
extern bool PolyPolyline(ptr dc, bytes points, bytes counts, u32 lines) from "gdi32.dll"
```

Bind PolyPolyline from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `points` | `bytes` | — | Array of integer [x, y] coordinate pairs. |
| `counts` | `bytes` | — | Vertex counts for the individual paths. |
| `lines` | `u32` | — | Number of separate paths. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L275)

<a id="function-function-miniguilib-surface-windows-present-dynamic-present-dynamic-window-miniguilib-surface-windows-ml2-1346791446"></a>
### present

```ml2
dynamic present(dynamic window)
```

Windows backend. Submit the completed backbuffer to the native window. Returns whether the frame was accepted.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1203)

<a id="global-global-miniguilib-surface-windows-pumpcalls-int-pumpcalls-miniguilib-surface-windows-ml2-1352873555"></a>
### pumpCalls

```ml2
int pumpCalls
```

Number of polling calls observed by the diagnostic trace.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L510)

<a id="global-global-miniguilib-surface-windows-pumpclicks-int-pumpclicks-miniguilib-surface-windows-ml2-938723483"></a>
### pumpClicks

```ml2
int pumpClicks
```

Count of mouse button messages.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L516)

<a id="global-global-miniguilib-surface-windows-pumpheartbeatat-int-pumpheartbeatat-miniguilib-surface-windows-ml2-1366179091"></a>
### pumpHeartbeatAt

```ml2
int pumpHeartbeatAt
```

Time of the last message pump heartbeat.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L524)

<a id="global-global-miniguilib-surface-windows-pumpkeys-int-pumpkeys-miniguilib-surface-windows-ml2-1009414281"></a>
### pumpKeys

```ml2
int pumpKeys
```

Count of keyboard messages.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L518)

<a id="global-global-miniguilib-surface-windows-pumplastmessage-int-pumplastmessage-miniguilib-surface-windows-ml2-1986599647"></a>
### pumpLastMessage

```ml2
int pumpLastMessage
```

Most recent Windows message identifier.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L522)

<a id="global-global-miniguilib-surface-windows-pumpmessages-int-pumpmessages-miniguilib-surface-windows-ml2-1747262369"></a>
### pumpMessages

```ml2
int pumpMessages
```

Count of processed native messages.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L512)

<a id="global-global-miniguilib-surface-windows-pumpmousemoves-int-pumpmousemoves-miniguilib-surface-windows-ml2-1945943999"></a>
### pumpMouseMoves

```ml2
int pumpMouseMoves
```

Count of pointer movement messages.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L514)

<a id="global-global-miniguilib-surface-windows-pumpstarted-bool-pumpstarted-miniguilib-surface-windows-ml2-228069330"></a>
### pumpStarted

```ml2
bool pumpStarted
```

Whether the message loop has started.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L526)

<a id="global-global-miniguilib-surface-windows-pumpwheels-int-pumpwheels-miniguilib-surface-windows-ml2-1216051977"></a>
### pumpWheels

```ml2
int pumpWheels
```

Count of wheel messages.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L520)

<a id="function-function-miniguilib-surface-windows-recordnativemessage-dynamic-recordnativemessage-int-kind-miniguilib-surface-windows-ml2-1988491776"></a>
### recordNativeMessage

```ml2
dynamic recordNativeMessage(int kind)
```

Internal helper. Windows backend. Update message counters for startup diagnostics.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `kind` | `int` | — | Type or operation discriminator. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1756)

<a id="function-function-miniguilib-surface-windows-recordpumpheartbeat-dynamic-recordpumpheartbeat-miniguilib-surface-windows-ml2-12120373"></a>
### recordPumpHeartbeat

```ml2
dynamic recordPumpHeartbeat()
```

Internal helper. Windows backend. Write throttled input and message-loop diagnostics.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1779)

<a id="function-function-miniguilib-surface-windows-rect-dynamic-rect-dynamic-window-int-x-int-y-int-width-int-height-int-color-miniguilib-surface-windows-ml2-1202730476"></a>
### rect

```ml2
dynamic rect(dynamic window, int x, int y, int width, int height, int color)
```

Windows backend. Fill an axis-aligned rectangle in client coordinates.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1130)

<a id="global-global-miniguilib-surface-windows-redrawpending-bool-redrawpending-miniguilib-surface-windows-ml2-1869282364"></a>
### redrawPending

```ml2
bool redrawPending
```

Whether an invalidated area needs another frame.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L502)

<a id="extern_function-extern-function-miniguilib-surface-windows-releasecapture-extern-bool-releasecapture-from-user32-dll-miniguilib-surface-windows-ml2-1921974431"></a>
### ReleaseCapture

```ml2
extern bool ReleaseCapture() from "user32.dll"
```

Bind ReleaseCapture from user32.dll for surface windows.


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L407)

<a id="extern_function-extern-function-miniguilib-surface-windows-releasedc-extern-i32-releasedc-ptr-window-ptr-dc-from-user32-dll-miniguilib-surface-windows-ml2-1432186458"></a>
### ReleaseDC

```ml2
extern i32 ReleaseDC(ptr window, ptr dc) from "user32.dll"
```

Bind ReleaseDC from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `dc` | `ptr` | — | GDI device context. |


**Returns:** Signed bridge result from ReleaseDC.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L79)

<a id="function-function-miniguilib-surface-windows-resetclip-dynamic-resetclip-dynamic-window-miniguilib-surface-windows-ml2-1107429866"></a>
### resetClip

```ml2
dynamic resetClip(dynamic window)
```

Windows backend. Restore the previous drawing clip when supported by the backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1332)

<a id="function-function-miniguilib-surface-windows-resolveasset-string-resolveasset-string-path-miniguilib-surface-windows-ml2-1373127513"></a>
### resolveAsset

```ml2
string resolveAsset(string path)
```

Internal helper. Windows backend. Search for a resource relative to the program and its parents.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `string` | — | File path for this operation. |


**Returns:** Resolved path or original name.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1447)

<a id="extern_function-extern-function-miniguilib-surface-windows-restoredc-extern-bool-restoredc-ptr-dc-i32-saved-from-gdi32-dll-miniguilib-surface-windows-ml2-320546066"></a>
### RestoreDC

```ml2
extern bool RestoreDC(ptr dc, i32 saved) from "gdi32.dll"
```

Bind RestoreDC from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `saved` | `i32` | — | Graphics state identifier to restore. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L316)

<a id="function-function-miniguilib-surface-windows-restorewindowplacement-bool-restorewindowplacement-dynamic-window-dynamic-value-miniguilib-surface-windows-ml2-1038655051"></a>
### restoreWindowPlacement

```ml2
bool restoreWindowPlacement(dynamic window, dynamic value)
```

Internal helper. Windows backend. Apply saved normal bounds and maximization state.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `value` | `dynamic` | — | Saved placement or packed native integer. |


**Returns:** True if the native placement succeeded.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L729)

<a id="function-function-miniguilib-surface-windows-rgb-int-rgb-int-color-miniguilib-surface-windows-ml2-1153416899"></a>
### rgb

```ml2
int rgb(int color)
```

Internal helper. Windows backend. Convert the public RGB order to a Windows COLORREF.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `color` | `int` | — | Packed RGB color. |


**Returns:** Packed native color.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L655)

<a id="extern_function-extern-function-miniguilib-surface-windows-roundrect-extern-bool-roundrect-ptr-dc-i32-left-i32-top-i32-right-i32-bottom-i32-cornerwidth-i32-cornerheight-from-gdi32-dll-miniguilib-surface-windows-ml2-1517018059"></a>
### RoundRect

```ml2
extern bool RoundRect(ptr dc, i32 left, i32 top, i32 right, i32 bottom, i32 cornerWidth, i32 cornerHeight) from "gdi32.dll"
```

Bind RoundRect from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `left` | `i32` | — | Left boundary in pixels. |
| `top` | `i32` | — | Upper boundary in pixels. |
| `right` | `i32` | — | Right boundary in pixels. |
| `bottom` | `i32` | — | Lower boundary in pixels. |
| `cornerWidth` | `i32` | — | Width of the corner ellipse. |
| `cornerHeight` | `i32` | — | Height of the corner ellipse. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L336)

<a id="function-function-miniguilib-surface-windows-roundrect-dynamic-roundrect-dynamic-window-int-x-int-y-int-width-int-height-int-radius-int-color-miniguilib-surface-windows-ml2-1196655081"></a>
### roundRect

```ml2
dynamic roundRect(dynamic window, int x, int y, int width, int height, int radius, int color)
```

Windows backend. Fill a rectangle with rounded corners.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `radius` | `int` | — | Corner radius in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1348)

<a id="extern_function-extern-function-miniguilib-surface-windows-rtlmovememory-extern-void-rtlmovememory-ptr-output-ptr-address-u64-size-from-kernel32-dll-miniguilib-surface-windows-ml2-612163364"></a>
### RtlMoveMemory

```ml2
extern void RtlMoveMemory(ptr output, ptr address, u64 size) from "kernel32.dll"
```

Bind RtlMoveMemory from kernel32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `output` | `ptr` | — | Buffer receiving the native result. |
| `address` | `ptr` | — | Starting native address. |
| `size` | `u64` | — | Buffer or structure size as defined by the native call. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L486)

<a id="extern_function-extern-function-miniguilib-surface-windows-savedc-extern-i32-savedc-ptr-dc-from-gdi32-dll-miniguilib-surface-windows-ml2-5184049"></a>
### SaveDC

```ml2
extern i32 SaveDC(ptr dc) from "gdi32.dll"
```

Bind SaveDC from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |


**Returns:** Signed bridge result from SaveDC.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L310)

<a id="function-function-miniguilib-surface-windows-screenorigin-dynamic-screenorigin-dynamic-window-miniguilib-surface-windows-ml2-2009061504"></a>
### screenOrigin

```ml2
dynamic screenOrigin(dynamic window)
```

Windows backend. Translate the client origin to desktop coordinates. Returns screen coordinate pair or null.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L973)

<a id="extern_function-extern-function-miniguilib-surface-windows-screentoclient-extern-bool-screentoclient-ptr-window-bytes-point-from-user32-dll-miniguilib-surface-windows-ml2-662846050"></a>
### ScreenToClient

```ml2
extern bool ScreenToClient(ptr window, bytes point) from "user32.dll"
```

Bind ScreenToClient from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `point` | `bytes` | — | Buffer for the screen or client coordinate pair. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L43)

<a id="extern_function-extern-function-miniguilib-surface-windows-selectobject-extern-ptr-selectobject-ptr-dc-ptr-object-from-gdi32-dll-miniguilib-surface-windows-ml2-1892336470"></a>
### SelectObject

```ml2
extern ptr SelectObject(ptr dc, ptr object) from "gdi32.dll"
```

Bind SelectObject from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `object` | `ptr` | — | Native drawing object handle. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L240)

<a id="extern_function-extern-function-miniguilib-surface-windows-sendmessagew-extern-i64-sendmessagew-ptr-window-u32-message-ptr-wparam-ptr-lparam-from-user32-dll-miniguilib-surface-windows-ml2-1912332262"></a>
### SendMessageW

```ml2
extern i64 SendMessageW(ptr window, u32 message, ptr wparam, ptr lparam) from "user32.dll"
```

Bind SendMessageW from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `message` | `u32` | — | Native message number or message record. |
| `wparam` | `ptr` | — | First native message argument. |
| `lparam` | `ptr` | — | Second native message argument. |


**Returns:** Native result from SendMessageW.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L64)

<a id="extern_function-extern-function-miniguilib-surface-windows-setbkmode-extern-i32-setbkmode-ptr-dc-i32-mode-from-gdi32-dll-miniguilib-surface-windows-ml2-1708538302"></a>
### SetBkMode

```ml2
extern i32 SetBkMode(ptr dc, i32 mode) from "gdi32.dll"
```

Bind SetBkMode from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `mode` | `i32` | — | Native drawing mode. |


**Returns:** Signed bridge result from SetBkMode.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L287)

<a id="extern_function-extern-function-miniguilib-surface-windows-setbrushorgex-extern-bool-setbrushorgex-ptr-dc-i32-x-i32-y-ptr-oldorigin-from-gdi32-dll-miniguilib-surface-windows-ml2-1861646093"></a>
### SetBrushOrgEx

```ml2
extern bool SetBrushOrgEx(ptr dc, i32 x, i32 y, ptr oldOrigin) from "gdi32.dll"
```

Bind SetBrushOrgEx from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `oldOrigin` | `ptr` | — | Optional previous brush origin. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L383)

<a id="extern_function-extern-function-miniguilib-surface-windows-setcapture-extern-ptr-setcapture-ptr-handle-from-user32-dll-miniguilib-surface-windows-ml2-1897113267"></a>
### SetCapture

```ml2
extern ptr SetCapture(ptr handle) from "user32.dll"
```

Bind SetCapture from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — | Native resource handle. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L403)

<a id="function-function-miniguilib-surface-windows-setclipboardtext-dynamic-setclipboardtext-dynamic-window-string-text-miniguilib-surface-windows-ml2-21000752"></a>
### setClipboardText

```ml2
dynamic setClipboardText(dynamic window, string text)
```

Windows backend. Publish text to the desktop clipboard or store it locally on MinUX and SVG targets. Returns true on success or a transfer failure.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `text` | `string` | — | Text to transfer or display. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1653)

<a id="extern_function-extern-function-miniguilib-surface-windows-setcursor-extern-ptr-setcursor-ptr-cursor-from-user32-dll-miniguilib-surface-windows-ml2-77687551"></a>
### SetCursor

```ml2
extern ptr SetCursor(ptr cursor) from "user32.dll"
```

Bind SetCursor from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `cursor` | `ptr` | — | System cursor handle. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L422)

<a id="extern_function-extern-function-miniguilib-surface-windows-setfocus-extern-ptr-setfocus-ptr-window-from-user32-dll-miniguilib-surface-windows-ml2-1975533481"></a>
### SetFocus

```ml2
extern ptr SetFocus(ptr window) from "user32.dll"
```

Bind SetFocus from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L25)

<a id="function-function-miniguilib-surface-windows-setpointer-bool-setpointer-dynamic-window-string-shape-miniguilib-surface-windows-ml2-1727470939"></a>
### setPointer

```ml2
bool setPointer(dynamic window, string shape)
```

Windows backend. Select a named cursor over the surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `shape` | `string` | — | Named system pointer shape. |


**Returns:** True if the backend supports the requested cursor.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L946)

<a id="extern_function-extern-function-miniguilib-surface-windows-setprocessdpiaware-extern-bool-setprocessdpiaware-from-user32-dll-miniguilib-surface-windows-ml2-1940812301"></a>
### SetProcessDPIAware

```ml2
extern bool SetProcessDPIAware() from "user32.dll"
```

Bind SetProcessDPIAware from user32.dll for surface windows.


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L426)

<a id="extern_function-extern-function-miniguilib-surface-windows-setstretchbltmode-extern-i32-setstretchbltmode-ptr-dc-i32-mode-from-gdi32-dll-miniguilib-surface-windows-ml2-1327723338"></a>
### SetStretchBltMode

```ml2
extern i32 SetStretchBltMode(ptr dc, i32 mode) from "gdi32.dll"
```

Bind SetStretchBltMode from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `mode` | `i32` | — | Native drawing mode. |


**Returns:** Signed bridge result from SetStretchBltMode.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L375)

<a id="extern_function-extern-function-miniguilib-surface-windows-settextcolor-extern-u32-settextcolor-ptr-dc-u32-color-from-gdi32-dll-miniguilib-surface-windows-ml2-573179012"></a>
### SetTextColor

```ml2
extern u32 SetTextColor(ptr dc, u32 color) from "gdi32.dll"
```

Bind SetTextColor from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `color` | `u32` | — | Packed RGB color. |


**Returns:** Unsigned status, identifier or count from SetTextColor.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L281)

<a id="function-function-miniguilib-surface-windows-settitle-dynamic-settitle-dynamic-window-string-title-miniguilib-surface-windows-ml2-192647823"></a>
### setTitle

```ml2
dynamic setTitle(dynamic window, string title)
```

Windows backend. Update the top-level caption without reopening the surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1700)

<a id="function-function-miniguilib-surface-windows-settraybackground-dynamic-settraybackground-dynamic-window-bool-hidden-miniguilib-surface-windows-ml2-577038354"></a>
### setTrayBackground

```ml2
dynamic setTrayBackground(dynamic window,bool hidden)
```

Windows backend. Hide or restore the desktop window through its tray integration. Returns true when the operation is supported and succeeds.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `hidden` | `bool` | — | Hide when true and restore when false. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1621)

<a id="extern_function-extern-function-miniguilib-surface-windows-setwindowplacement-extern-bool-setwindowplacement-ptr-window-bytes-placement-from-user32-dll-miniguilib-surface-windows-ml2-1229010797"></a>
### SetWindowPlacement

```ml2
extern bool SetWindowPlacement(ptr window, bytes placement) from "user32.dll"
```

Bind SetWindowPlacement from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `placement` | `bytes` | — | Serialized window placement. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L109)

<a id="extern_function-extern-function-miniguilib-surface-windows-setwindowpos-extern-bool-setwindowpos-ptr-hwnd-ptr-after-i32-x-i32-y-i32-width-i32-height-u32-flags-from-user32-dll-miniguilib-surface-windows-ml2-488859625"></a>
### SetWindowPos

```ml2
extern bool SetWindowPos(ptr hwnd, ptr after, i32 x, i32 y, i32 width, i32 height, u32 flags) from "user32.dll"
```

Update window placement or stacking order according to the supplied flags.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `hwnd` | `ptr` | — | Native window handle. |
| `after` | `ptr` | — | Window insertion position in the Z order. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `flags` | `u32` | — | Option bits defined by this entry point. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L480)

<a id="extern_function-extern-function-miniguilib-surface-windows-shellexecutew-extern-ptr-shellexecutew-ptr-owner-wstr-operation-wstr-file-ptr-parameters-ptr-directory-i32-show-from-shell32-dll-miniguilib-surface-windows-ml2-1413546782"></a>
### ShellExecuteW

```ml2
extern ptr ShellExecuteW(ptr owner, wstr operation, wstr file, ptr parameters, ptr directory, i32 show) from "shell32.dll"
```

Bind ShellExecuteW from shell32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — | Native owner handle. |
| `operation` | `wstr` | — | Shell verb or raster operation. |
| `file` | `wstr` | — | File or URI passed to the shell. |
| `parameters` | `ptr` | — | Arguments for the shell operation. |
| `directory` | `ptr` | — | Working or library directory. |
| `show` | `i32` | — | Initial window display command. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1715)

<a id="function-function-miniguilib-surface-windows-showerror-dynamic-showerror-string-title-string-message-miniguilib-surface-windows-ml2-503491900"></a>
### showError

```ml2
dynamic showError(string title, string message)
```

Windows backend. Request a desktop error dialog during startup.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `message` | `string` | — | Diagnostic text to show. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1662)

<a id="function-function-miniguilib-surface-windows-signed16-int-signed16-int-value-miniguilib-surface-windows-ml2-2095593209"></a>
### signed16

```ml2
int signed16(int value)
```

Internal helper. Windows backend. Sign extend the low word of a message parameter.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `int` | — | Saved placement or packed native integer. |


**Returns:** Signed 16-bit coordinate.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L637)

<a id="function-function-miniguilib-surface-windows-signed32-int-signed32-dynamic-buffer-int-offset-miniguilib-surface-windows-ml2-1981763752"></a>
### signed32

```ml2
int signed32(dynamic buffer, int offset)
```

Internal helper. Windows backend. Decode a signed 32-bit value at a byte offset.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `buffer` | `dynamic` | — | Bytes containing the native field. |
| `offset` | `int` | — | Starting byte offset. |


**Returns:** Sign-extended integer.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L627)

<a id="global-global-miniguilib-surface-windows-startuplogpath-string-startuplogpath-miniguilib-surface-windows-ml2-1461968837"></a>
### startupLogPath

```ml2
string startupLogPath
```

Cached path of the optional startup trace.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L496)

<a id="global-global-miniguilib-surface-windows-startuplogstarted-bool-startuplogstarted-miniguilib-surface-windows-ml2-2109828284"></a>
### startupLogStarted

```ml2
bool startupLogStarted
```

Whether the startup log has been initialized.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L498)

<a id="extern_function-extern-function-miniguilib-surface-windows-stretchblt-extern-bool-stretchblt-ptr-destination-i32-x-i32-y-i32-width-i32-height-ptr-source-i32-sourcex-i32-sourcey-i32-sourcewidth-i32-sourceheight-u32-operation-from-gdi32-dll-miniguilib-surface-windows-ml2-446064534"></a>
### StretchBlt

```ml2
extern bool StretchBlt(ptr destination, i32 x, i32 y, i32 width, i32 height, ptr source, i32 sourceX, i32 sourceY, i32 sourceWidth, i32 sourceHeight, u32 operation) from "gdi32.dll"
```

Bind StretchBlt from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `destination` | `ptr` | — | Output address or target drawing context. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `source` | `ptr` | — | Source buffer or device context. |
| `sourceX` | `i32` | — | Left source coordinate. |
| `sourceY` | `i32` | — | Top source coordinate. |
| `sourceWidth` | `i32` | — | Width of the source rectangle. |
| `sourceHeight` | `i32` | — | Height of the source rectangle. |
| `operation` | `u32` | — | Shell verb or raster operation. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L398)

<a id="function-function-miniguilib-surface-windows-strokepoints-dynamic-strokepoints-dynamic-window-dynamic-points-int-color-bool-pairs-miniguilib-surface-windows-ml2-1523125223"></a>
### strokePoints

```ml2
dynamic strokePoints(dynamic window, dynamic points, int color, bool pairs)
```

The facade validates all coordinates before entering this backend. Windows backend. Draw a connected path or independent line segments. Returns the drawing result or error 7111 for malformed points.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `color` | `int` | — | Packed RGB color. |
| `pairs` | `bool` | — | Treat consecutive endpoint pairs as independent segments. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1393)

<a id="function-function-miniguilib-surface-windows-text-dynamic-text-dynamic-window-int-x-int-y-string-label-int-color-miniguilib-surface-windows-ml2-442792600"></a>
### text

```ml2
dynamic text(dynamic window, int x, int y, string label, int color)
```

Windows backend. Draw a label using the default text style.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `label` | `string` | — | Text to display. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1195)

<a id="function-function-miniguilib-surface-windows-textbox-dynamic-textbox-dynamic-window-int-x-int-y-int-width-int-height-string-label-int-color-int-size-int-weight-bool-center-bool-ellipsis-miniguilib-surface-windows-ml2-811730626"></a>
### textBox

```ml2
dynamic textBox(dynamic window, int x, int y, int width, int height, string label, int color, int size, int weight, bool center, bool ellipsis)
```

Windows backend. Place one line vertically centered inside the requested layout box. Returns false for an empty label or invalid extent.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `label` | `string` | — | Text to display. |
| `color` | `int` | — | Packed RGB color. |
| `size` | `int` | — | Font size in pixels. |
| `weight` | `int` | — | Requested font weight. |
| `center` | `bool` | — | Center the line horizontally. |
| `ellipsis` | `bool` | — | Request truncation with an ellipsis where supported. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1294)

<a id="function-function-miniguilib-surface-windows-textfont-dynamic-textfont-dynamic-window-int-x-int-y-string-label-int-color-int-size-bool-bold-false-string-family-miniguilib-surface-windows-ml2-924596353"></a>
### textFont

```ml2
dynamic textFont(dynamic window, int x, int y, string label, int color, int size, bool bold = false, string family = "")
```

Windows backend. Draw a single text run with an optional font family and weight.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `label` | `string` | — | Text to display. |
| `color` | `int` | — | Packed RGB color. |
| `size` | `int` | — | Font size in pixels. |
| `bold` | `bool` | <code>false</code> | Select a heavier face. |
| `family` | `string` | <code>&#34;&#34;</code> | Font family, or an empty string for the default face. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1250)

<a id="extern_function-extern-function-miniguilib-surface-windows-textoutw-extern-bool-textoutw-ptr-dc-i32-x-i32-y-wstr-label-i32-length-from-gdi32-dll-miniguilib-surface-windows-ml2-1023950066"></a>
### TextOutW

```ml2
extern bool TextOutW(ptr dc, i32 x, i32 y, wstr label, i32 length) from "gdi32.dll"
```

Bind TextOutW from gdi32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dc` | `ptr` | — | GDI device context. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `label` | `wstr` | — | Display text. |
| `length` | `i32` | — | Number of input units or available output units. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L296)

<a id="function-function-miniguilib-surface-windows-tracepath-string-tracepath-miniguilib-surface-windows-ml2-272508127"></a>
### tracePath

```ml2
string tracePath()
```

Windows backend. Resolve the optional Windows startup trace destination.


**Returns:** Trace file name.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1671)

<a id="function-function-miniguilib-surface-windows-tracestartup-dynamic-tracestartup-string-message-miniguilib-surface-windows-ml2-1832158837"></a>
### traceStartup

```ml2
dynamic traceStartup(string message)
```

Windows backend. Append a diagnostic to the optional startup trace on supported hosts.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `message` | `string` | — | Line to append to the trace. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1684)

<a id="extern_function-extern-function-miniguilib-surface-windows-translatemessage-extern-bool-translatemessage-bytes-message-from-user32-dll-miniguilib-surface-windows-ml2-390762499"></a>
### TranslateMessage

```ml2
extern bool TranslateMessage(bytes message) from "user32.dll"
```

Bind TranslateMessage from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `message` | `bytes` | — | Native message number or message record. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L136)

<a id="function-function-miniguilib-surface-windows-traybackground-bool-traybackground-dynamic-window-miniguilib-surface-windows-ml2-1918529515"></a>
### trayBackground

```ml2
bool trayBackground(dynamic window)
```

Windows backend. Test whether the window is minimized or hidden.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


**Returns:** True if the desktop window is in the background.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1615)

<a id="function-function-miniguilib-surface-windows-trayballoon-dynamic-trayballoon-dynamic-window-string-title-string-body-string-severity-int-duration-miniguilib-surface-windows-ml2-11864925"></a>
### trayBalloon

```ml2
dynamic trayBalloon(dynamic window,string title,string body,string severity,int duration)
```

Windows backend. Request a notification using the desktop's timing and display policy. Returns whether the notification was accepted.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |
| `body` | `string` | — | Message displayed below the notification title. |
| `severity` | `string` | — | Notification icon category. |
| `duration` | `int` | — | Requested display interval in milliseconds. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1634)

<a id="global-global-miniguilib-surface-windows-traytaskbarmessage-int-traytaskbarmessage-miniguilib-surface-windows-ml2-1388089115"></a>
### trayTaskbarMessage

```ml2
int trayTaskbarMessage
```

Registered taskbar recreation message.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L532)

<a id="global-global-miniguilib-surface-windows-traytaskbarrestarted-bool-traytaskbarrestarted-miniguilib-surface-windows-ml2-695380192"></a>
### trayTaskbarRestarted

```ml2
bool trayTaskbarRestarted
```

Pending tray re-registration after an Explorer restart.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L534)

<a id="function-function-miniguilib-surface-windows-updatesize-dynamic-updatesize-dynamic-window-miniguilib-surface-windows-ml2-174374188"></a>
### updateSize

```ml2
dynamic updateSize(dynamic window)
```

Internal helper. Windows backend. Resize the drawing buffer to match the current client area.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L662)

<a id="function-function-miniguilib-surface-windows-utf16length-int-utf16length-string-label-miniguilib-surface-windows-ml2-288113158"></a>
### utf16Length

```ml2
int utf16Length(string label)
```

Internal helper. Windows backend. Count Windows code units for a UTF-8 label.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `label` | `string` | — | Text to display. |


**Returns:** Number of UTF-16 units excluding the terminator.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1176)

<a id="function-function-miniguilib-surface-windows-validatenativeinput-dynamic-validatenativeinput-dynamic-window-miniguilib-surface-windows-ml2-2146956358"></a>
### validateNativeInput

```ml2
dynamic validateNativeInput(dynamic window)
```

A STATIC label class without SS_NOTIFY reports HTTRANSPARENT for WM_NCHITTEST. A painted surface must be backed by an actual top-level MiniGuiWindow. Check the real native response, not a local hit-test model. Windows backend. Check native surface class and input state during startup.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L1734)

<a id="extern_function-extern-function-miniguilib-surface-windows-validaterect-extern-bool-validaterect-ptr-window-ptr-rectangle-from-user32-dll-miniguilib-surface-windows-ml2-466019916"></a>
### ValidateRect

```ml2
extern bool ValidateRect(ptr window, ptr rectangle) from "user32.dll"
```

Bind ValidateRect from user32.dll for surface windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `rectangle` | `ptr` | — | Native RECT structure. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L153)

<a id="function-function-miniguilib-surface-windows-validwindowplacement-bool-validwindowplacement-dynamic-value-miniguilib-surface-windows-ml2-698909546"></a>
### validWindowPlacement

```ml2
bool validWindowPlacement(dynamic value)
```

WINDOWPLACEMENT.rcNormalPosition is in workspace coordinates for the main window. Pass it back to SetWindowPlacement instead of treating it as screen pixels. Internal helper. Windows backend. Check dimensions and coordinates of a saved window placement.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Saved placement or packed native integer. |


**Returns:** True when safe to restore.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L688)

- [MiniGuiLib.surface_windows.Window](Type-miniguilib-surface-windows-window-1360544143.md) — struct
<a id="function-function-miniguilib-surface-windows-windowplacement-dynamic-windowplacement-dynamic-window-miniguilib-surface-windows-ml2-1322739910"></a>
### windowPlacement

```ml2
dynamic windowPlacement(dynamic window)
```

Windows backend. Read normal bounds and maximization state for later restoration. Returns a placement record or null when unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L712)

<a id="function-function-miniguilib-surface-windows-windowprocedure-dynamic-windowprocedure-dynamic-handle-dynamic-message-dynamic-wparam-dynamic-lparam-miniguilib-surface-windows-ml2-1154018703"></a>
### windowProcedure

```ml2
dynamic windowProcedure(dynamic handle, dynamic message, dynamic wparam, dynamic lparam)
```

Windows backend. Route window messages to the surface or the MiniGui application handler. Returns the native window procedure result.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `dynamic` | — | Native resource handle. |
| `message` | `dynamic` | — | Windows message number. |
| `wparam` | `dynamic` | — | First native message argument. |
| `lparam` | `dynamic` | — | Second native message argument. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L548)
