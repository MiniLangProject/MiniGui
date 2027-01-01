# `MiniGuiLib/surface_minux.ml2`

[Home](README.md) · [Files](Files.md)

MinUX implementation. Shared native drawing and input interface with explicit SVG recording.

Package: [`MiniGuiLib.surface_minux`](Package-miniguilib-surface-minux-1120561431.md)

Reachable from entry: **no**

## Imports

- `MiniGuiLib/minigui.ml` as `gui` → [MiniGuiLib/minigui.ml](File-miniguilib-minigui-ml-1319721044.md)
- `std/bytes.ml` as `bin` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `surface_types.ml2` as `types` → [MiniGuiLib/surface_types.ml2](File-miniguilib-surface-types-ml2-316870317.md)

## Declarations

<a id="function-function-miniguilib-surface-minux-alphabitmap-dynamic-alphabitmap-dynamic-window-int-x-int-y-int-w-int-h-string-key-dynamic-bmp-miniguilib-surface-minux-ml2-795818248"></a>
### alphaBitmap

```ml2
dynamic alphaBitmap(dynamic window, int x, int y, int w, int h, string key, dynamic bmp)
```

Report that MinUX does not implement alphaBitmap on this surface. Always returns false.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `w` | `int` | — | Width in pixels. |
| `h` | `int` | — | Height in pixels. |
| `key` | `string` | — | Stable bitmap cache identifier. |
| `bmp` | `dynamic` | — | Bottom-up 32-bit BMP with premultiplied BGRA pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L374)

<a id="function-function-miniguilib-surface-minux-bitmap-dynamic-bitmap-dynamic-window-int-x-int-y-int-w-int-h-string-path-miniguilib-surface-minux-ml2-360765828"></a>
### bitmap

```ml2
dynamic bitmap(dynamic window, int x, int y, int w, int h, string path)
```

Report that MinUX does not implement bitmap on this surface. Always returns false.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `w` | `int` | — | Width in pixels. |
| `h` | `int` | — | Height in pixels. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L364)

<a id="function-function-miniguilib-surface-minux-clear-dynamic-clear-dynamic-window-int-color-miniguilib-surface-minux-ml2-634389074"></a>
### clear

```ml2
dynamic clear(dynamic window, int color)
```

MinUX backend. Paint the entire drawing area with one color.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L226)

<a id="function-function-miniguilib-surface-minux-clip-dynamic-clip-dynamic-window-int-x-int-y-int-width-int-height-miniguilib-surface-minux-ml2-983690092"></a>
### clip

```ml2
dynamic clip(dynamic window, int x, int y, int width, int height)
```

MinUX backend. Intersect drawing with a client rectangle until resetClip.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L271)

<a id="function-function-miniguilib-surface-minux-close-dynamic-close-dynamic-window-miniguilib-surface-minux-ml2-1035114390"></a>
### close

```ml2
dynamic close(dynamic window)
```

MinUX backend. Release the window and its drawing resources on the owner thread.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L153)

<a id="function-function-miniguilib-surface-minux-ellipse-dynamic-ellipse-dynamic-window-int-x-int-y-int-width-int-height-int-color-miniguilib-surface-minux-ml2-1602408394"></a>
### ellipse

```ml2
dynamic ellipse(dynamic window, int x, int y, int width, int height, int color)
```

MinUX backend. Fill an ellipse inscribed in the specified rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L262)

<a id="function-function-miniguilib-surface-minux-enabletray-dynamic-enabletray-dynamic-window-string-title-string-restorelabel-string-exitlabel-miniguilib-surface-minux-ml2-1933710453"></a>
### enableTray

```ml2
dynamic enableTray(dynamic window,string title,string restoreLabel,string exitLabel)
```

Report that MinUX does not implement enableTray on this surface. Always returns false.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |
| `restoreLabel` | `string` | — | Caption of the restore command. |
| `exitLabel` | `string` | — | Caption of the exit command. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L387)

<a id="function-function-miniguilib-surface-minux-flag-int-flag-bool-value-miniguilib-surface-minux-ml2-399946306"></a>
### flag

```ml2
int flag(bool value)
```

Internal helper. MinUX backend. Convert a Boolean option to a native flag.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `bool` | — | Boolean to convert. |


**Returns:** One if set, otherwise zero.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L111)

<a id="function-function-miniguilib-surface-minux-focus-bool-focus-dynamic-window-miniguilib-surface-minux-ml2-1120042579"></a>
### focus

```ml2
bool focus(dynamic window)
```

MinUX backend. Return input focus to the drawing surface after editing a hosted control.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


**Returns:** True when the surface can receive focus.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L340)

<a id="function-function-miniguilib-surface-minux-getclipboardtext-dynamic-getclipboardtext-dynamic-window-miniguilib-surface-minux-ml2-1370842302"></a>
### getClipboardText

```ml2
dynamic getClipboardText(dynamic window)
```

MinUX gives each window its own clipboard and owns window placement. MinUX backend. Read text from the desktop clipboard or the window-local MinUX or recording clipboard. Returns UTF-8 text, empty if absent, or a read error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L331)

<a id="function-function-miniguilib-surface-minux-hostapplication-dynamic-hostapplication-dynamic-window-string-id-miniguilib-surface-minux-ml2-1870045122"></a>
### hostApplication

```ml2
dynamic hostApplication(dynamic window, string id)
```

Root controls and surface pixels share the desktop input pipe. The native host composites controls with each frame and forwards their events to the same Application dispatcher used by the standalone MiniGui backend. MinUX backend. Obtain the application for controls hosted on this surface. Returns the application sharing the native surface lifecycle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `id` | `string` | — | Stable identifier used for lookup. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L139)

<a id="function-function-miniguilib-surface-minux-line-dynamic-line-dynamic-window-int-x1-int-y1-int-x2-int-y2-int-color-miniguilib-surface-minux-ml2-1022356780"></a>
### line

```ml2
dynamic line(dynamic window, int x1, int y1, int x2, int y2, int color)
```

MinUX backend. Draw a straight segment between two endpoints.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x1` | `int` | — | Horizontal start coordinate. |
| `y1` | `int` | — | Vertical start coordinate. |
| `x2` | `int` | — | Horizontal end coordinate. |
| `y2` | `int` | — | Vertical end coordinate. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L243)

<a id="function-function-miniguilib-surface-minux-measuretext-int-measuretext-dynamic-window-string-label-int-size-bool-bold-string-family-miniguilib-surface-minux-ml2-574671481"></a>
### measureText

```ml2
int measureText(dynamic window, string label, int size, bool bold, string family)
```

MinUX backend. Measure the horizontal advance for the specified text style.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `label` | `string` | — | Text to display. |
| `size` | `int` | — | Font size in pixels. |
| `bold` | `bool` | — | Select a heavier face. |
| `family` | `string` | — | Font family, or an empty string for the default face. |


**Returns:** Width in pixels, estimated for SVG recordings.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L300)

<a id="extern_function-extern-function-miniguilib-surface-minux-mgs-clip-extern-i32-mgs-clip-ptr-window-i32-x-i32-y-i32-w-i32-h-i32-reset-from-libminigui-minux-so-miniguilib-surface-minux-ml2-772309623"></a>
### mgs_clip

```ml2
extern i32 mgs_clip(ptr window, i32 x, i32 y, i32 w, i32 h, i32 reset) from "libminigui_minux.so"
```

Intersect or reset the active drawing clip.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `w` | `i32` | — | Width in pixels. |
| `h` | `i32` | — | Height in pixels. |
| `reset` | `i32` | — | Reset the drawing clip. |


**Returns:** Signed bridge result from mgs_clip.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L51)

<a id="extern_function-extern-function-miniguilib-surface-minux-mgs-close-extern-void-mgs-close-ptr-window-from-libminigui-minux-so-miniguilib-surface-minux-ml2-1268525964"></a>
### mgs_close

```ml2
extern void mgs_close(ptr window) from "libminigui_minux.so"
```

Release the surface and its native data.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L18)

<a id="extern_function-extern-function-miniguilib-surface-minux-mgs-create-extern-ptr-mgs-create-cstr-title-i32-width-i32-height-from-libminigui-minux-so-miniguilib-surface-minux-ml2-816183029"></a>
### mgs_create

```ml2
extern ptr mgs_create(cstr title, i32 width, i32 height) from "libminigui_minux.so"
```

Allocate a MinUX window and its private backbuffer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `cstr` | — | Window or notification caption. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L14)

<a id="extern_function-extern-function-miniguilib-surface-minux-mgs-font-text-extern-i32-mgs-font-text-ptr-window-i32-x-i32-y-cstr-label-u32-color-i32-size-i32-bold-i32-paint-i32-fixedfont-from-libminigui-minux-so-miniguilib-surface-minux-ml2-632778143"></a>
### mgs_font_text

```ml2
extern i32 mgs_font_text(ptr window, i32 x, i32 y, cstr label, u32 color, i32 size, i32 bold, i32 paint, i32 fixedFont) from "libminigui_minux.so"
```

Measure or draw a single font run.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `label` | `cstr` | — | Display text. |
| `color` | `u32` | — | Packed RGB color. |
| `size` | `i32` | — | Buffer or structure size as defined by the native call. |
| `bold` | `i32` | — | Select a heavier face. |
| `paint` | `i32` | — | Draw glyphs when set, otherwise measure only. |
| `fixedFont` | `i32` | — | Use the fixed-width font for terminal text. |


**Returns:** Signed bridge result from mgs_font_text.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L64)

<a id="extern_function-extern-function-miniguilib-surface-minux-mgs-poll-extern-i32-mgs-poll-ptr-window-bytes-packet-from-libminigui-minux-so-miniguilib-surface-minux-ml2-513059975"></a>
### mgs_poll

```ml2
extern i32 mgs_poll(ptr window, bytes packet) from "libminigui_minux.so"
```

Retrieve an input event in the shared packet layout.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `packet` | `bytes` | — | Buffer for an event or geometry record. |


**Returns:** Signed bridge result from mgs_poll.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L29)

<a id="extern_function-extern-function-miniguilib-surface-minux-mgs-present-extern-i32-mgs-present-ptr-window-from-libminigui-minux-so-miniguilib-surface-minux-ml2-263980078"></a>
### mgs_present

```ml2
extern i32 mgs_present(ptr window) from "libminigui_minux.so"
```

Submit the current drawing buffer to the desktop.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** Signed bridge result from mgs_present.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L83)

<a id="extern_function-extern-function-miniguilib-surface-minux-mgs-set-title-extern-void-mgs-set-title-ptr-window-cstr-title-from-libminigui-minux-so-miniguilib-surface-minux-ml2-1045704370"></a>
### mgs_set_title

```ml2
extern void mgs_set_title(ptr window, cstr title) from "libminigui_minux.so"
```

Set the desktop window caption.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `title` | `cstr` | — | Window or notification caption. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L23)

<a id="extern_function-extern-function-miniguilib-surface-minux-mgs-shape-extern-i32-mgs-shape-ptr-window-i32-shape-i32-x-i32-y-i32-w-i32-h-i32-r-u32-color-from-libminigui-minux-so-miniguilib-surface-minux-ml2-1271154888"></a>
### mgs_shape

```ml2
extern i32 mgs_shape(ptr window, i32 shape, i32 x, i32 y, i32 w, i32 h, i32 r, u32 color) from "libminigui_minux.so"
```

Paint a primitive identified by the bridge shape code.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `shape` | `i32` | — | Named system pointer shape. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `w` | `i32` | — | Width in pixels. |
| `h` | `i32` | — | Height in pixels. |
| `r` | `i32` | — | Corner radius in pixels. |
| `color` | `u32` | — | Packed RGB color. |


**Returns:** Signed bridge result from mgs_shape.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L41)

<a id="extern_function-extern-function-miniguilib-surface-minux-mgs-text-box-extern-i32-mgs-text-box-ptr-window-i32-x-i32-y-i32-w-i32-h-cstr-label-u32-color-i32-size-i32-weight-i32-center-from-libminigui-minux-so-miniguilib-surface-minux-ml2-1404681163"></a>
### mgs_text_box

```ml2
extern i32 mgs_text_box(ptr window, i32 x, i32 y, i32 w, i32 h, cstr label, u32 color, i32 size, i32 weight, i32 center) from "libminigui_minux.so"
```

Paint text in a bounded layout rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `w` | `i32` | — | Width in pixels. |
| `h` | `i32` | — | Height in pixels. |
| `label` | `cstr` | — | Display text. |
| `color` | `u32` | — | Packed RGB color. |
| `size` | `i32` | — | Buffer or structure size as defined by the native call. |
| `weight` | `i32` | — | Requested font weight. |
| `center` | `i32` | — | Center the line horizontally. |


**Returns:** Signed bridge result from mgs_text_box.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L78)

<a id="function-function-miniguilib-surface-minux-open-dynamic-open-string-title-int-width-int-height-bool-transient-false-int-percent-0-dynamic-placement-null-bool-centered-false-miniguilib-surface-minux-ml2-590274482"></a>
### open

```ml2
dynamic open(string title, int width, int height, bool transient = false, int percent = 0, dynamic placement = null, bool centered = false)
```

MinUX backend. Create a buffered window on the UI thread using client-pixel dimensions. Returns a surface window or a native startup error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `transient` | `bool` | <code>false</code> | Accepted for API compatibility and ignored by MinUX. |
| `percent` | `int` | <code>0</code> | Accepted for API compatibility and ignored by MinUX. |
| `placement` | `dynamic` | <code>null</code> | Accepted for API compatibility and ignored by MinUX. |
| `centered` | `bool` | <code>false</code> | Accepted for API compatibility and ignored by MinUX. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L122)

<a id="function-function-miniguilib-surface-minux-openexternal-dynamic-openexternal-dynamic-window-string-url-miniguilib-surface-minux-ml2-9870156"></a>
### openExternal

```ml2
dynamic openExternal(dynamic window,string url)
```

Reject desktop link launches on MinUX. Returns error 7162.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `url` | `string` | — | Link passed to the desktop handler. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L414)

<a id="function-function-miniguilib-surface-minux-pickfile-dynamic-pickfile-dynamic-window-bool-save-string-path-miniguilib-surface-minux-ml2-633978601"></a>
### pickFile

```ml2
dynamic pickFile(dynamic window, bool save, string path)
```

Reject requests for a native surface file chooser on MinUX. Returns error 7101.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `save` | `bool` | — | Select a save prompt. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L380)

<a id="function-function-miniguilib-surface-minux-poll-dynamic-poll-dynamic-window-miniguilib-surface-minux-ml2-507779342"></a>
### poll

```ml2
dynamic poll(dynamic window)
```

MinUX backend. Process pending input without blocking the UI thread. Returns one normalized event, with kind none when idle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L166)

<a id="function-function-miniguilib-surface-minux-polygon-dynamic-polygon-dynamic-window-dynamic-points-int-color-miniguilib-surface-minux-ml2-419873138"></a>
### polygon

```ml2
dynamic polygon(dynamic window, dynamic points, int color)
```

Report that MinUX does not implement polygon on this surface. Always returns false.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L355)

<a id="function-function-miniguilib-surface-minux-present-dynamic-present-dynamic-window-miniguilib-surface-minux-ml2-1402611854"></a>
### present

```ml2
dynamic present(dynamic window)
```

MinUX backend. Submit the completed backbuffer to the native window. Returns whether the frame was accepted.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L206)

<a id="function-function-miniguilib-surface-minux-rect-dynamic-rect-dynamic-window-int-x-int-y-int-width-int-height-int-color-miniguilib-surface-minux-ml2-584281860"></a>
### rect

```ml2
dynamic rect(dynamic window, int x, int y, int width, int height, int color)
```

MinUX backend. Fill an axis-aligned rectangle in client coordinates.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L234)

<a id="function-function-miniguilib-surface-minux-resetclip-dynamic-resetclip-dynamic-window-miniguilib-surface-minux-ml2-1067229314"></a>
### resetClip

```ml2
dynamic resetClip(dynamic window)
```

MinUX backend. Restore the previous drawing clip when supported by the backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L275)

<a id="function-function-miniguilib-surface-minux-roundrect-dynamic-roundrect-dynamic-window-int-x-int-y-int-width-int-height-int-radius-int-color-miniguilib-surface-minux-ml2-1376025573"></a>
### roundRect

```ml2
dynamic roundRect(dynamic window, int x, int y, int width, int height, int radius, int color)
```

MinUX backend. Fill a rectangle with rounded corners.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `radius` | `int` | — | Corner radius in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L253)

<a id="function-function-miniguilib-surface-minux-setclipboardtext-dynamic-setclipboardtext-dynamic-window-string-value-miniguilib-surface-minux-ml2-1830151966"></a>
### setClipboardText

```ml2
dynamic setClipboardText(dynamic window, string value)
```

MinUX backend. Publish text to the desktop clipboard or store it locally on MinUX and SVG targets. Returns true on success or a transfer failure.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `value` | `string` | — | Text retained by this window. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L336)

<a id="function-function-miniguilib-surface-minux-setpointer-bool-setpointer-dynamic-window-string-shape-miniguilib-surface-minux-ml2-1435449439"></a>
### setPointer

```ml2
bool setPointer(dynamic window, string shape)
```

Report that MinUX does not implement setPointer on this surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `shape` | `string` | — | Named system pointer shape. |


**Returns:** Always false.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L345)

<a id="function-function-miniguilib-surface-minux-settitle-dynamic-settitle-dynamic-window-string-title-miniguilib-surface-minux-ml2-609518051"></a>
### setTitle

```ml2
dynamic setTitle(dynamic window, string title)
```

MinUX backend. Update the top-level caption without reopening the surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L216)

<a id="function-function-miniguilib-surface-minux-settraybackground-dynamic-settraybackground-dynamic-window-bool-hidden-miniguilib-surface-minux-ml2-1755513626"></a>
### setTrayBackground

```ml2
dynamic setTrayBackground(dynamic window,bool hidden)
```

Report that MinUX does not implement setTrayBackground on this surface. Always returns false.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `hidden` | `bool` | — | Hide when true and restore when false. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L396)

<a id="function-function-miniguilib-surface-minux-showerror-dynamic-showerror-string-title-string-message-miniguilib-surface-minux-ml2-1881360078"></a>
### showError

```ml2
dynamic showError(string title,string message)
```

Report that MinUX does not implement showError on this surface. Always returns false.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `message` | `string` | — | Diagnostic or dialog text. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L409)

<a id="function-function-miniguilib-surface-minux-textbox-dynamic-textbox-dynamic-window-int-x-int-y-int-width-int-height-string-label-int-color-int-size-int-weight-bool-center-bool-ellipsis-miniguilib-surface-minux-ml2-1912465698"></a>
### textBox

```ml2
dynamic textBox(dynamic window, int x, int y, int width, int height, string label, int color, int size, int weight, bool center, bool ellipsis)
```

MinUX backend. Place one line vertically centered inside the requested layout box. Returns false for an empty label or invalid extent.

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
| `ellipsis` | `bool` | — | Accepted for API compatibility and ignored by MinUX. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L319)

<a id="function-function-miniguilib-surface-minux-textfont-dynamic-textfont-dynamic-window-int-x-int-y-string-label-int-color-int-size-bool-bold-false-string-family-miniguilib-surface-minux-ml2-653070405"></a>
### textFont

```ml2
dynamic textFont(dynamic window, int x, int y, string label, int color, int size, bool bold = false, string family = "")
```

MinUX backend. Draw a single text run with an optional font family and weight.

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


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L286)

<a id="function-function-miniguilib-surface-minux-traybackground-bool-traybackground-dynamic-window-miniguilib-surface-minux-ml2-1310909287"></a>
### trayBackground

```ml2
bool trayBackground(dynamic window)
```

Report that MinUX does not implement trayBackground on this surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


**Returns:** Always false.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L391)

<a id="function-function-miniguilib-surface-minux-trayballoon-dynamic-trayballoon-dynamic-window-string-title-string-body-string-severity-int-duration-miniguilib-surface-minux-ml2-1666345249"></a>
### trayBalloon

```ml2
dynamic trayBalloon(dynamic window,string title,string body,string severity,int duration)
```

Report that MinUX does not implement trayBalloon on this surface. Always returns false.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |
| `body` | `string` | — | Message displayed below the notification title. |
| `severity` | `string` | — | Notification icon category. |
| `duration` | `int` | — | Requested display interval in milliseconds. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L404)

- [MiniGuiLib.surface_minux.Window](Type-miniguilib-surface-minux-window-601971427.md) — struct
<a id="function-function-miniguilib-surface-minux-windowplacement-dynamic-windowplacement-dynamic-window-miniguilib-surface-minux-ml2-1636008558"></a>
### windowPlacement

```ml2
dynamic windowPlacement(dynamic window)
```

Leave placement to the MinUX desktop. Always returns null.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_minux.ml2#L349)
