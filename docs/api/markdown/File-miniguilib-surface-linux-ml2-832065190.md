# `MiniGuiLib/surface_linux.ml2`

[Home](README.md) · [Files](Files.md)

Linux implementation. Shared native drawing and input interface with explicit SVG recording.

Package: [`MiniGuiLib.surface_linux`](Package-miniguilib-surface-linux-849479484.md)

Reachable from entry: **no**

## Imports

- `clipboard_text.ml2` as `clipboard` → [MiniGuiLib/clipboard_text.ml2](File-miniguilib-clipboard-text-ml2-601017038.md)
- `MiniGuiLib/minigui.ml` as `gui` → [MiniGuiLib/minigui.ml](File-miniguilib-minigui-ml-1319721044.md)
- `std/bytes.ml` as `bin` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `std/fs.ml` as `fs` → `../MiniLangCompilerML/std/fs.ml` — external dependency
- `std/path.ml` as `paths` → `../MiniLangCompilerML/std/path.ml` — external dependency
- `std/process.ml` as `process` → `../MiniLangCompilerML/std/process.ml` — external dependency
- `surface_types.ml2` as `types` → [MiniGuiLib/surface_types.ml2](File-miniguilib-surface-types-ml2-316870317.md)

## Declarations

<a id="function-function-miniguilib-surface-linux-clientposition-dynamic-clientposition-dynamic-window-int-samplepointer-miniguilib-surface-linux-ml2-1691302046"></a>
### _clientPosition

```ml2
dynamic _clientPosition(dynamic window, int samplePointer)
```

Internal helper. Linux backend. Request the client origin or sampled pointer position. Returns a coordinate pair or null if unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `samplePointer` | `int` | — | Select a pointer sample instead of the client origin. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L333)

<a id="function-function-miniguilib-surface-linux-alphabitmap-dynamic-alphabitmap-dynamic-window-int-x-int-y-int-width-int-height-string-key-dynamic-bmp-miniguilib-surface-linux-ml2-221693750"></a>
### alphaBitmap

```ml2
dynamic alphaBitmap(dynamic window, int x, int y, int width, int height, string key, dynamic bmp)
```

Linux backend. Scale a cached premultiplied BGRA bitmap or embed its original image in SVG. Returns the drawing result or an image error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `key` | `string` | — | Stable bitmap cache identifier. |
| `bmp` | `dynamic` | — | Bottom-up 32-bit BMP with premultiplied BGRA pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L630)

<a id="function-function-miniguilib-surface-linux-bitmap-dynamic-bitmap-dynamic-window-int-x-int-y-int-width-int-height-string-path-miniguilib-surface-linux-ml2-306579278"></a>
### bitmap

```ml2
dynamic bitmap(dynamic window, int x, int y, int width, int height, string path)
```

Linux backend. Load and scale a bitmap from a file. Returns the drawing result or a loading error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L613)

<a id="function-function-miniguilib-surface-linux-clear-dynamic-clear-dynamic-window-int-color-miniguilib-surface-linux-ml2-670219446"></a>
### clear

```ml2
dynamic clear(dynamic window, int color)
```

Linux backend. Paint the entire drawing area with one color.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L468)

<a id="function-function-miniguilib-surface-linux-clip-dynamic-clip-dynamic-window-int-x-int-y-int-width-int-height-miniguilib-surface-linux-ml2-271508252"></a>
### clip

```ml2
dynamic clip(dynamic window, int x, int y, int width, int height)
```

Linux backend. Intersect drawing with a client rectangle until resetClip.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L531)

<a id="function-function-miniguilib-surface-linux-close-dynamic-close-dynamic-window-miniguilib-surface-linux-ml2-1401073052"></a>
### close

```ml2
dynamic close(dynamic window)
```

Linux backend. Release the window and its drawing resources on the owner thread.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L352)

<a id="function-function-miniguilib-surface-linux-ellipse-dynamic-ellipse-dynamic-window-int-x-int-y-int-width-int-height-int-color-miniguilib-surface-linux-ml2-472059708"></a>
### ellipse

```ml2
dynamic ellipse(dynamic window, int x, int y, int width, int height, int color)
```

Linux backend. Fill an ellipse inscribed in the specified rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L504)

<a id="function-function-miniguilib-surface-linux-enabletray-dynamic-enabletray-dynamic-window-string-title-string-restorelabel-string-exitlabel-miniguilib-surface-linux-ml2-1998532737"></a>
### enableTray

```ml2
dynamic enableTray(dynamic window, string title, string restoreLabel, string exitLabel)
```

Linux backend. Register a notification icon with restore and exit commands. Returns whether the backend registered the icon.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |
| `restoreLabel` | `string` | — | Caption of the restore command. |
| `exitLabel` | `string` | — | Caption of the exit command. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L738)

<a id="function-function-miniguilib-surface-linux-flag-int-flag-bool-enabled-miniguilib-surface-linux-ml2-1032411068"></a>
### flag

```ml2
int flag(bool enabled)
```

Internal helper. Linux backend. Convert a Boolean option to a native flag.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `enabled` | `bool` | — | Whether the parent chain permits input. |


**Returns:** One if set, otherwise zero.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L229)

<a id="function-function-miniguilib-surface-linux-focus-bool-focus-dynamic-window-miniguilib-surface-linux-ml2-1962321659"></a>
### focus

```ml2
bool focus(dynamic window)
```

Linux backend. Return input focus to the drawing surface after editing a hosted control.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


**Returns:** True when the surface can receive focus.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L367)

<a id="function-function-miniguilib-surface-linux-getclipboardtext-dynamic-getclipboardtext-dynamic-window-miniguilib-surface-linux-ml2-75209572"></a>
### getClipboardText

```ml2
dynamic getClipboardText(dynamic window)
```

Linux backend. Read text from the desktop clipboard or the window-local MinUX or recording clipboard. Returns UTF-8 text, empty if absent, or a read error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L444)

<a id="function-function-miniguilib-surface-linux-hostapplication-dynamic-hostapplication-dynamic-window-miniguilib-surface-linux-ml2-1977978436"></a>
### hostApplication

```ml2
dynamic hostApplication(dynamic window)
```

Linux backend. Obtain the application for controls hosted on this surface. Returns the application sharing the native surface lifecycle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L302)

<a id="function-function-miniguilib-surface-linux-line-dynamic-line-dynamic-window-int-x1-int-y1-int-x2-int-y2-int-color-miniguilib-surface-linux-ml2-368605668"></a>
### line

```ml2
dynamic line(dynamic window, int x1, int y1, int x2, int y2, int color)
```

Linux backend. Draw a straight segment between two endpoints.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x1` | `int` | — | Horizontal start coordinate. |
| `y1` | `int` | — | Vertical start coordinate. |
| `x2` | `int` | — | Horizontal end coordinate. |
| `y2` | `int` | — | Vertical end coordinate. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L485)

<a id="function-function-miniguilib-surface-linux-measuretext-int-measuretext-dynamic-window-string-label-int-size-bool-bold-string-family-miniguilib-surface-linux-ml2-1821813103"></a>
### measureText

```ml2
int measureText(dynamic window, string label, int size, bool bold, string family)
```

Linux backend. Measure the horizontal advance for the specified text style.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `label` | `string` | — | Text to display. |
| `size` | `int` | — | Font size in pixels. |
| `bold` | `bool` | — | Select a heavier face. |
| `family` | `string` | — | Font family, or an empty string for the default face. |


**Returns:** Width in pixels, estimated for SVG recordings.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L560)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-alpha-bitmap-extern-i32-mgs-alpha-bitmap-ptr-window-i32-x-i32-y-i32-width-i32-height-cstr-key-bytes-bmp-i32-sourcewidth-i32-sourceheight-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-58957662"></a>
### mgs_alpha_bitmap

```ml2
extern i32 mgs_alpha_bitmap(ptr window, i32 x, i32 y, i32 width, i32 height, cstr key, bytes bmp, i32 sourceWidth, i32 sourceHeight) from "$ORIGIN/libminigui_gtk.so"
```

Blend cached BGRA pixels onto the GTK surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `key` | `cstr` | — | Native key code or resource identifier. |
| `bmp` | `bytes` | — | Bottom-up 32-bit BMP with premultiplied BGRA pixels. |
| `sourceWidth` | `i32` | — | Width of the source rectangle. |
| `sourceHeight` | `i32` | — | Height of the source rectangle. |


**Returns:** Signed bridge result from mgs_alpha_bitmap.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L153)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-bitmap-extern-i32-mgs-bitmap-ptr-window-i32-x-i32-y-i32-width-i32-height-cstr-path-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-462814623"></a>
### mgs_bitmap

```ml2
extern i32 mgs_bitmap(ptr window, i32 x, i32 y, i32 width, i32 height, cstr path) from "$ORIGIN/libminigui_gtk.so"
```

Draw a bitmap resource by path.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `path` | `cstr` | — | File path for this operation. |


**Returns:** Signed bridge result from mgs_bitmap.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L140)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-client-position-extern-i32-mgs-client-position-ptr-window-i32-samplepointer-bytes-packet-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1607887568"></a>
### mgs_client_position

```ml2
extern i32 mgs_client_position(ptr window, i32 samplePointer, bytes packet) from "$ORIGIN/libminigui_gtk.so"
```

Query the client origin or pointer sample.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `samplePointer` | `i32` | — | Select a pointer sample instead of the client origin. |
| `packet` | `bytes` | — | Buffer for an event or geometry record. |


**Returns:** Signed bridge result from mgs_client_position.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L58)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-clip-extern-i32-mgs-clip-ptr-window-i32-x-i32-y-i32-width-i32-height-i32-restore-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-2051150402"></a>
### mgs_clip

```ml2
extern i32 mgs_clip(ptr window, i32 x, i32 y, i32 width, i32 height, i32 restore) from "$ORIGIN/libminigui_gtk.so"
```

Intersect or reset the active drawing clip.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `restore` | `i32` | — | Restore the previous drawing clip. |


**Returns:** Signed bridge result from mgs_clip.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L95)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-close-extern-void-mgs-close-ptr-window-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1716026658"></a>
### mgs_close

```ml2
extern void mgs_close(ptr window) from "$ORIGIN/libminigui_gtk.so"
```

Release the surface and its native data.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L29)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-copy-result-extern-void-mgs-copy-result-ptr-window-bytes-output-i32-length-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1200135780"></a>
### mgs_copy_result

```ml2
extern void mgs_copy_result(ptr window, bytes output, i32 length) from "$ORIGIN/libminigui_gtk.so"
```

Transfer the last bridge string into application memory.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `output` | `bytes` | — | Buffer receiving the native result. |
| `length` | `i32` | — | Number of input units or available output units. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L176)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-dimensions-extern-void-mgs-dimensions-ptr-window-bytes-packet-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1785339099"></a>
### mgs_dimensions

```ml2
extern void mgs_dimensions(ptr window, bytes packet) from "$ORIGIN/libminigui_gtk.so"
```

Query current surface dimensions and scale.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `packet` | `bytes` | — | Buffer for an event or geometry record. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L46)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-enable-tray-extern-i32-mgs-enable-tray-ptr-window-cstr-title-cstr-restorelabel-cstr-exitlabel-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-609468974"></a>
### mgs_enable_tray

```ml2
extern i32 mgs_enable_tray(ptr window, cstr title, cstr restoreLabel, cstr exitLabel) from "$ORIGIN/libminigui_gtk.so"
```

Create a notification icon and its action menu.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `title` | `cstr` | — | Window or notification caption. |
| `restoreLabel` | `cstr` | — | Caption of the restore command. |
| `exitLabel` | `cstr` | — | Caption of the exit command. |


**Returns:** Signed bridge result from mgs_enable_tray.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L710)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-focus-extern-i32-mgs-focus-ptr-window-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1257097868"></a>
### mgs_focus

```ml2
extern i32 mgs_focus(ptr window) from "$ORIGIN/libminigui_gtk.so"
```

Restore keyboard focus to the drawing area.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** Signed bridge result from mgs_focus.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L100)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-font-text-extern-i32-mgs-font-text-ptr-window-i32-x-i32-y-cstr-text-u32-color-i32-size-i32-bold-i32-show-cstr-family-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-800922574"></a>
### mgs_font_text

```ml2
extern i32 mgs_font_text(ptr window, i32 x, i32 y, cstr text, u32 color, i32 size, i32 bold, i32 show, cstr family) from "$ORIGIN/libminigui_gtk.so"
```

Measure or draw a single font run.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `text` | `cstr` | — | Text to transfer or display. |
| `color` | `u32` | — | Packed RGB color. |
| `size` | `i32` | — | Buffer or structure size as defined by the native call. |
| `bold` | `i32` | — | Select a heavier face. |
| `show` | `i32` | — | Initial window display command. |
| `family` | `cstr` | — | Font family, or an empty string for the default face. |


**Returns:** Signed bridge result from mgs_font_text.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L129)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-get-clipboard-extern-i32-mgs-get-clipboard-ptr-window-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-894727698"></a>
### mgs_get_clipboard

```ml2
extern i32 mgs_get_clipboard(ptr window) from "$ORIGIN/libminigui_gtk.so"
```

Read clipboard text into the bridge result buffer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** Signed bridge result from mgs_get_clipboard.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L170)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-host-extern-ptr-mgs-host-ptr-window-i64-id-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-456283202"></a>
### mgs_host

```ml2
extern ptr mgs_host(ptr window, i64 id) from "$ORIGIN/libminigui_gtk.so"
```

Obtain the native container for mounted controls.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `id` | `i64` | — | Stable identifier used for lookup. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L35)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-open-extern-ptr-mgs-open-cstr-title-i32-width-i32-height-i32-transient-i32-percent-i32-x-i32-y-i32-placed-i32-maximized-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-24847304"></a>
### mgs_open

```ml2
extern ptr mgs_open(cstr title, i32 width, i32 height, i32 transient, i32 percent, i32 x, i32 y, i32 placed, i32 maximized) from "$ORIGIN/libminigui_gtk.so"
```

Allocate a GTK window and its Cairo backbuffer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `cstr` | — | Window or notification caption. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `transient` | `i32` | — | Request a temporary borderless window. |
| `percent` | `i32` | — | Initial percentage of the monitor work area. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `placed` | `i32` | — | Whether saved placement data is available. |
| `maximized` | `i32` | — | Request maximized placement. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L24)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-open-external-extern-i32-mgs-open-external-ptr-window-cstr-uri-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1391958014"></a>
### mgs_open_external

```ml2
extern i32 mgs_open_external(ptr window, cstr uri) from "$ORIGIN/libminigui_gtk.so"
```

Open a URI using the system association.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `uri` | `cstr` | — | Resource to open externally. |


**Returns:** Signed bridge result from mgs_open_external.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L200)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-pick-file-extern-i32-mgs-pick-file-ptr-window-i32-save-cstr-initialpath-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-31121616"></a>
### mgs_pick_file

```ml2
extern i32 mgs_pick_file(ptr window, i32 save, cstr initialPath) from "$ORIGIN/libminigui_gtk.so"
```

Open an owned GTK file chooser.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `save` | `i32` | — | Select a save prompt. |
| `initialPath` | `cstr` | — | Suggested directory or file name. |


**Returns:** Signed bridge result from mgs_pick_file.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L183)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-placement-extern-void-mgs-placement-ptr-window-bytes-packet-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1191037681"></a>
### mgs_placement

```ml2
extern void mgs_placement(ptr window, bytes packet) from "$ORIGIN/libminigui_gtk.so"
```

Return the GTK window position and size.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `packet` | `bytes` | — | Buffer for an event or geometry record. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L51)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-pointer-extern-i32-mgs-pointer-ptr-window-cstr-shape-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1092498341"></a>
### mgs_pointer

```ml2
extern i32 mgs_pointer(ptr window, cstr shape) from "$ORIGIN/libminigui_gtk.so"
```

Select the requested client cursor.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `shape` | `cstr` | — | Named system pointer shape. |


**Returns:** Signed bridge result from mgs_pointer.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L64)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-poll-extern-i32-mgs-poll-ptr-window-bytes-packet-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-361844831"></a>
### mgs_poll

```ml2
extern i32 mgs_poll(ptr window, bytes packet) from "$ORIGIN/libminigui_gtk.so"
```

Retrieve an input event in the shared packet layout.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `packet` | `bytes` | — | Buffer for an event or geometry record. |


**Returns:** Signed bridge result from mgs_poll.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L41)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-polygon-extern-i32-mgs-polygon-ptr-window-bytes-points-i32-count-u32-color-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-560170616"></a>
### mgs_polygon

```ml2
extern i32 mgs_polygon(ptr window, bytes points, i32 count, u32 color) from "$ORIGIN/libminigui_gtk.so"
```

Fill the given vertex sequence.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `points` | `bytes` | — | Array of integer [x, y] coordinate pairs. |
| `count` | `i32` | — | Number of elements in the input or output buffer. |
| `color` | `u32` | — | Packed RGB color. |


**Returns:** Signed bridge result from mgs_polygon.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L85)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-present-extern-i32-mgs-present-ptr-window-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1350349498"></a>
### mgs_present

```ml2
extern i32 mgs_present(ptr window) from "$ORIGIN/libminigui_gtk.so"
```

Submit the current drawing buffer to the desktop.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** Signed bridge result from mgs_present.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L159)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-set-clipboard-extern-i32-mgs-set-clipboard-ptr-window-cstr-text-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-730554169"></a>
### mgs_set_clipboard

```ml2
extern i32 mgs_set_clipboard(ptr window, cstr text) from "$ORIGIN/libminigui_gtk.so"
```

Publish text through the GTK clipboard selection.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `text` | `cstr` | — | Text to transfer or display. |


**Returns:** Signed bridge result from mgs_set_clipboard.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L165)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-set-title-extern-void-mgs-set-title-ptr-window-cstr-title-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-2076653568"></a>
### mgs_set_title

```ml2
extern void mgs_set_title(ptr window, cstr title) from "$ORIGIN/libminigui_gtk.so"
```

Set the desktop window caption.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `title` | `cstr` | — | Window or notification caption. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L188)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-set-tray-background-extern-i32-mgs-set-tray-background-ptr-window-i32-hidden-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-2005220510"></a>
### mgs_set_tray_background

```ml2
extern i32 mgs_set_tray_background(ptr window, i32 hidden) from "$ORIGIN/libminigui_gtk.so"
```

Switch between foreground and tray modes.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `hidden` | `i32` | — | Hide when true and restore when false. |


**Returns:** Signed bridge result from mgs_set_tray_background.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L721)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-shape-extern-i32-mgs-shape-ptr-window-i32-shape-i32-x-i32-y-i32-width-i32-height-i32-radius-u32-color-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-422963092"></a>
### mgs_shape

```ml2
extern i32 mgs_shape(ptr window, i32 shape, i32 x, i32 y, i32 width, i32 height, i32 radius, u32 color) from "$ORIGIN/libminigui_gtk.so"
```

Paint a primitive identified by the bridge shape code.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `shape` | `i32` | — | Named system pointer shape. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `radius` | `i32` | — | Corner radius in pixels. |
| `color` | `u32` | — | Packed RGB color. |


**Returns:** Signed bridge result from mgs_shape.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L76)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-show-error-extern-i32-mgs-show-error-cstr-title-cstr-message-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1209773009"></a>
### mgs_show_error

```ml2
extern i32 mgs_show_error(cstr title, cstr message) from "$ORIGIN/libminigui_gtk.so"
```

Present a GTK error message.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `cstr` | — | Window or notification caption. |
| `message` | `cstr` | — | Native message number or message record. |


**Returns:** Signed bridge result from mgs_show_error.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L194)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-text-box-extern-i32-mgs-text-box-ptr-window-i32-x-i32-y-i32-width-i32-height-cstr-text-u32-color-i32-size-i32-weight-i32-center-i32-ellipsis-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-492907225"></a>
### mgs_text_box

```ml2
extern i32 mgs_text_box(ptr window, i32 x, i32 y, i32 width, i32 height, cstr text, u32 color, i32 size, i32 weight, i32 center, i32 ellipsis) from "$ORIGIN/libminigui_gtk.so"
```

Paint text in a bounded layout rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `text` | `cstr` | — | Text to transfer or display. |
| `color` | `u32` | — | Packed RGB color. |
| `size` | `i32` | — | Buffer or structure size as defined by the native call. |
| `weight` | `i32` | — | Requested font weight. |
| `center` | `i32` | — | Center the line horizontally. |
| `ellipsis` | `i32` | — | Request truncation with an ellipsis where supported. |


**Returns:** Signed bridge result from mgs_text_box.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L115)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-tray-background-extern-i32-mgs-tray-background-ptr-window-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1955438206"></a>
### mgs_tray_background

```ml2
extern i32 mgs_tray_background(ptr window) from "$ORIGIN/libminigui_gtk.so"
```

Test if the native surface is hidden.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** Signed bridge result from mgs_tray_background.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L715)

<a id="extern_function-extern-function-miniguilib-surface-linux-mgs-tray-balloon-extern-i32-mgs-tray-balloon-ptr-window-cstr-title-cstr-body-cstr-severity-i32-duration-from-origin-libminigui-gtk-so-miniguilib-surface-linux-ml2-1742344245"></a>
### mgs_tray_balloon

```ml2
extern i32 mgs_tray_balloon(ptr window, cstr title, cstr body, cstr severity, i32 duration) from "$ORIGIN/libminigui_gtk.so"
```

Send a desktop notification.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |
| `title` | `cstr` | — | Window or notification caption. |
| `body` | `cstr` | — | Message displayed below the notification title. |
| `severity` | `cstr` | — | Notification icon category. |
| `duration` | `i32` | — | Requested display interval in milliseconds. |


**Returns:** Signed bridge result from mgs_tray_balloon.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L730)

<a id="function-function-miniguilib-surface-linux-open-dynamic-open-string-title-int-width-int-height-bool-transient-false-int-percent-0-dynamic-placement-null-bool-centered-false-miniguilib-surface-linux-ml2-870864538"></a>
### open

```ml2
dynamic open(string title, int width, int height, bool transient = false, int percent = 0, dynamic placement = null, bool centered = false)
```

Linux backend. Create a buffered window on the UI thread using client-pixel dimensions. Returns a surface window or a native startup error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `transient` | `bool` | <code>false</code> | Request a temporary borderless window. |
| `percent` | `int` | <code>0</code> | Initial percentage of the monitor work area. |
| `placement` | `dynamic` | <code>null</code> | Saved desktop bounds and maximization state. |
| `centered` | `bool` | <code>false</code> | Request initial window centering. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L270)

<a id="function-function-miniguilib-surface-linux-openexternal-dynamic-openexternal-dynamic-window-string-uri-miniguilib-surface-linux-ml2-647702067"></a>
### openExternal

```ml2
dynamic openExternal(dynamic window, string uri)
```

Linux backend. Hand a link to the desktop's external application handler. Returns the launch result or an unsupported-backend error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `uri` | `string` | — | Resource to open externally. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L696)

<a id="function-function-miniguilib-surface-linux-pickfile-dynamic-pickfile-dynamic-window-bool-save-string-initialpath-miniguilib-surface-linux-ml2-449488575"></a>
### pickFile

```ml2
dynamic pickFile(dynamic window, bool save, string initialPath)
```

Linux backend. Prompt for an existing or new file using the surface as owner. Returns the selected path, an empty string on cancellation, or a backend error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `save` | `bool` | — | Select a save prompt. |
| `initialPath` | `string` | — | Suggested directory or file name. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L657)

<a id="function-function-miniguilib-surface-linux-pointerposition-dynamic-pointerposition-dynamic-window-miniguilib-surface-linux-ml2-99564496"></a>
### pointerPosition

```ml2
dynamic pointerPosition(dynamic window)
```

Linux backend. Sample the current pointer for a docking drag. Returns a coordinate pair or null when unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L348)

<a id="function-function-miniguilib-surface-linux-poll-dynamic-poll-dynamic-window-miniguilib-surface-linux-ml2-232206708"></a>
### poll

```ml2
dynamic poll(dynamic window)
```

Linux backend. Process pending input without blocking the UI thread. Returns one normalized event, with kind none when idle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L421)

<a id="function-function-miniguilib-surface-linux-pollsurface-dynamic-pollsurface-dynamic-window-miniguilib-surface-linux-ml2-116001044"></a>
### pollSurface

```ml2
dynamic pollSurface(dynamic window)
```

Internal helper. Linux backend. Decode one native GTK input packet. Returns a normalized event.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L386)

<a id="function-function-miniguilib-surface-linux-polygon-dynamic-polygon-dynamic-window-dynamic-points-int-color-miniguilib-surface-linux-ml2-8142558"></a>
### polygon

```ml2
dynamic polygon(dynamic window, dynamic points, int color)
```

Linux backend. Fill the closed outline described by client points. Returns false when the backend cannot fill the polygon.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L512)

<a id="function-function-miniguilib-surface-linux-present-dynamic-present-dynamic-window-miniguilib-surface-linux-ml2-607384564"></a>
### present

```ml2
dynamic present(dynamic window)
```

Linux backend. Submit the completed backbuffer to the native window. Returns whether the frame was accepted.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L650)

<a id="function-function-miniguilib-surface-linux-rect-dynamic-rect-dynamic-window-int-x-int-y-int-width-int-height-int-color-miniguilib-surface-linux-ml2-1838712902"></a>
### rect

```ml2
dynamic rect(dynamic window, int x, int y, int width, int height, int color)
```

Linux backend. Fill an axis-aligned rectangle in client coordinates.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L476)

<a id="function-function-miniguilib-surface-linux-resetclip-dynamic-resetclip-dynamic-window-miniguilib-surface-linux-ml2-2079458936"></a>
### resetClip

```ml2
dynamic resetClip(dynamic window)
```

Linux backend. Restore the previous drawing clip when supported by the backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L535)

<a id="function-function-miniguilib-surface-linux-resolveasset-string-resolveasset-string-path-miniguilib-surface-linux-ml2-1513452411"></a>
### resolveAsset

```ml2
string resolveAsset(string path)
```

Internal helper. Linux backend. Search for a resource relative to the program and its parents.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `string` | — | File path for this operation. |


**Returns:** Resolved path or original name.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L590)

<a id="function-function-miniguilib-surface-linux-roundrect-dynamic-roundrect-dynamic-window-int-x-int-y-int-width-int-height-int-radius-int-color-miniguilib-surface-linux-ml2-1641584911"></a>
### roundRect

```ml2
dynamic roundRect(dynamic window, int x, int y, int width, int height, int radius, int color)
```

Linux backend. Fill a rectangle with rounded corners.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `radius` | `int` | — | Corner radius in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L495)

<a id="function-function-miniguilib-surface-linux-screenorigin-dynamic-screenorigin-dynamic-window-miniguilib-surface-linux-ml2-1496641934"></a>
### screenOrigin

```ml2
dynamic screenOrigin(dynamic window)
```

Linux backend. Translate the client origin to desktop coordinates. Returns screen coordinate pair or null.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L344)

<a id="function-function-miniguilib-surface-linux-setclipboardtext-dynamic-setclipboardtext-dynamic-window-string-text-miniguilib-surface-linux-ml2-596463732"></a>
### setClipboardText

```ml2
dynamic setClipboardText(dynamic window, string text)
```

Linux backend. Publish text to the desktop clipboard or store it locally on MinUX and SVG targets. Returns true on success or a transfer failure.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `text` | `string` | — | Text to transfer or display. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L458)

<a id="function-function-miniguilib-surface-linux-setpointer-bool-setpointer-dynamic-window-string-shape-miniguilib-surface-linux-ml2-1131500919"></a>
### setPointer

```ml2
bool setPointer(dynamic window, string shape)
```

Linux backend. Select a named cursor over the surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `shape` | `string` | — | Named system pointer shape. |


**Returns:** True if the backend supports the requested cursor.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L376)

<a id="function-function-miniguilib-surface-linux-settitle-dynamic-settitle-dynamic-window-string-title-miniguilib-surface-linux-ml2-1722304705"></a>
### setTitle

```ml2
dynamic setTitle(dynamic window, string title)
```

Linux backend. Update the top-level caption without reopening the surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L670)

<a id="function-function-miniguilib-surface-linux-settraybackground-dynamic-settraybackground-dynamic-window-bool-hidden-miniguilib-surface-linux-ml2-1154893748"></a>
### setTrayBackground

```ml2
dynamic setTrayBackground(dynamic window, bool hidden)
```

Linux backend. Hide or restore the desktop window through its tray integration. Returns true when the operation is supported and succeeds.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `hidden` | `bool` | — | Hide when true and restore when false. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L756)

<a id="function-function-miniguilib-surface-linux-showerror-dynamic-showerror-string-title-string-message-miniguilib-surface-linux-ml2-42926378"></a>
### showError

```ml2
dynamic showError(string title, string message)
```

Linux backend. Request a desktop error dialog during startup.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `message` | `string` | — | Diagnostic or dialog text. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L686)

<a id="function-function-miniguilib-surface-linux-signed32-int-signed32-dynamic-source-int-offset-miniguilib-surface-linux-ml2-1624595001"></a>
### signed32

```ml2
int signed32(dynamic source, int offset)
```

Internal helper. Linux backend. Decode a signed 32-bit value at a byte offset.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `source` | `dynamic` | — | Native event packet. |
| `offset` | `int` | — | Starting byte offset. |


**Returns:** Sign-extended integer.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L239)

<a id="function-function-miniguilib-surface-linux-textbox-dynamic-textbox-dynamic-window-int-x-int-y-int-width-int-height-string-label-int-color-int-size-int-weight-bool-center-bool-ellipsis-miniguilib-surface-linux-ml2-479684440"></a>
### textBox

```ml2
dynamic textBox(dynamic window, int x, int y, int width, int height, string label, int color, int size, int weight, bool center, bool ellipsis)
```

Linux backend. Place one line vertically centered inside the requested layout box. Returns false for an empty label or invalid extent.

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


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L579)

<a id="function-function-miniguilib-surface-linux-textfont-dynamic-textfont-dynamic-window-int-x-int-y-string-label-int-color-int-size-bool-bold-false-string-family-miniguilib-surface-linux-ml2-269461891"></a>
### textFont

```ml2
dynamic textFont(dynamic window, int x, int y, string label, int color, int size, bool bold = false, string family = "")
```

Linux backend. Draw a single text run with an optional font family and weight.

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


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L546)

<a id="function-function-miniguilib-surface-linux-traybackground-bool-traybackground-dynamic-window-miniguilib-surface-linux-ml2-789273319"></a>
### trayBackground

```ml2
bool trayBackground(dynamic window)
```

Linux backend. Test whether the window is minimized or hidden.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


**Returns:** True if the desktop window is in the background.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L747)

<a id="function-function-miniguilib-surface-linux-trayballoon-dynamic-trayballoon-dynamic-window-string-title-string-body-string-severity-int-duration-miniguilib-surface-linux-ml2-1633038121"></a>
### trayBalloon

```ml2
dynamic trayBalloon(dynamic window, string title, string body, string severity, int duration)
```

Linux backend. Request a notification using the desktop's timing and display policy. Returns whether the notification was accepted.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |
| `body` | `string` | — | Message displayed below the notification title. |
| `severity` | `string` | — | Notification icon category. |
| `duration` | `int` | — | Requested display interval in milliseconds. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L768)

<a id="function-function-miniguilib-surface-linux-validplacement-bool-validplacement-dynamic-placement-miniguilib-surface-linux-ml2-1788060886"></a>
### validPlacement

```ml2
bool validPlacement(dynamic placement)
```

Internal helper. Linux backend. Check saved bounds before restoring a GTK window.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `placement` | `dynamic` | — | Saved desktop bounds and maximization state. |


**Returns:** True when the placement is usable.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L249)

- [MiniGuiLib.surface_linux.Window](Type-miniguilib-surface-linux-window-1268297834.md) — struct
<a id="global-global-miniguilib-surface-linux-windowopen-bool-windowopen-miniguilib-surface-linux-ml2-1108186348"></a>
### windowOpen

```ml2
bool windowOpen
```

Tracks the single open GTK presentation window.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L224)

<a id="function-function-miniguilib-surface-linux-windowplacement-dynamic-windowplacement-dynamic-window-miniguilib-surface-linux-ml2-794737100"></a>
### windowPlacement

```ml2
dynamic windowPlacement(dynamic window)
```

Linux backend. Read normal bounds and maximization state for later restoration. Returns a placement record or null when unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_linux.ml2#L318)
