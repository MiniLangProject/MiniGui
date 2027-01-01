# `MiniGuiLib/recording.ml2`

[Home](README.md) · [Files](Files.md)

Deterministic SVG drawing and an isolated text clipboard for each recording.

Package: [`MiniGuiLib.recording`](Package-miniguilib-recording-2112457453.md)

Reachable from entry: **no**

## Imports

- `clipboard_text.ml2` as `clipboardText` → [MiniGuiLib/clipboard_text.ml2](File-miniguilib-clipboard-text-ml2-601017038.md)
- `std/encoding/base64.ml` as `base64` → `../MiniLangCompilerML/std/encoding/base64.ml` — external dependency
- `std/fs.ml` as `fs` → `../MiniLangCompilerML/std/fs.ml` — external dependency
- `std/string.ml` as `strings` → `../MiniLangCompilerML/std/string.ml` — external dependency
- `std/string_builder.ml` as `builders` → `../MiniLangCompilerML/std/string_builder.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-recording-add-dynamic-add-dynamic-window-string-element-miniguilib-recording-ml2-1192699983"></a>
### add

```ml2
dynamic add(dynamic window, string element)
```

Internal helper. SVG recording. Append one SVG element to the drawing stream.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `element` | `string` | — | Complete SVG element markup. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L87)

<a id="function-function-miniguilib-recording-bitmap-dynamic-bitmap-dynamic-window-int-x-int-y-int-width-int-height-string-path-miniguilib-recording-ml2-680768964"></a>
### bitmap

```ml2
dynamic bitmap(dynamic window, int x, int y, int width, int height, string path)
```

SVG recording. Load and scale a bitmap from a file. Returns the drawing result or a loading error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L264)

<a id="function-function-miniguilib-recording-clear-dynamic-clear-dynamic-window-int-fill-miniguilib-recording-ml2-753423732"></a>
### clear

```ml2
dynamic clear(dynamic window, int fill)
```

SVG recording. Paint the entire drawing area with one color.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `fill` | `int` | — | RGB fill color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L96)

<a id="function-function-miniguilib-recording-clip-dynamic-clip-dynamic-window-int-x-int-y-int-width-int-height-miniguilib-recording-ml2-1219880516"></a>
### clip

```ml2
dynamic clip(dynamic window, int x, int y, int width, int height)
```

SVG recording. Intersect drawing with a client rectangle until resetClip.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L231)

<a id="function-function-miniguilib-recording-color-string-color-int-value-miniguilib-recording-ml2-1103793929"></a>
### color

```ml2
string color(int value)
```

Internal helper. SVG recording. Convert a packed RGB value to SVG notation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `int` | — | RGB value in 0xRRGGBB order. |


**Returns:** Hash-prefixed hexadecimal color.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L44)

<a id="function-function-miniguilib-recording-coordinates-string-coordinates-dynamic-points-bool-pairs-false-miniguilib-recording-ml2-1253735332"></a>
### coordinates

```ml2
string coordinates(dynamic points, bool pairs = false)
```

Internal helper. SVG recording. Format endpoint pairs or a connected path for SVG output.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `pairs` | `bool` | <code>false</code> | Treat consecutive endpoint pairs as independent segments. |


**Returns:** SVG coordinates or path commands.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L162)

<a id="function-function-miniguilib-recording-ellipse-dynamic-ellipse-dynamic-window-int-x-int-y-int-width-int-height-int-fill-miniguilib-recording-ml2-615969240"></a>
### ellipse

```ml2
dynamic ellipse(dynamic window, int x, int y, int width, int height, int fill)
```

SVG recording. Fill an ellipse inscribed in the specified rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `fill` | `int` | — | RGB fill color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L152)

<a id="function-function-miniguilib-recording-escaped-string-escaped-string-value-miniguilib-recording-ml2-968288933"></a>
### escaped

```ml2
string escaped(string value)
```

Internal helper. SVG recording. Escape literal text for XML.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `string` | — | Text to escape for an SVG element. |


**Returns:** Encoded text safe for SVG markup.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L32)

<a id="function-function-miniguilib-recording-getclipboardtext-dynamic-getclipboardtext-dynamic-window-miniguilib-recording-ml2-1785661338"></a>
### getClipboardText

```ml2
dynamic getClipboardText(dynamic window)
```

Recording clipboard state is isolated per window and never reads the OS. Apply the same Unicode validation and newline policy as the native backend. SVG recording. Read text from the desktop clipboard or the window-local MinUX or recording clipboard. Returns UTF-8 text, empty if absent, or a read error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L70)

<a id="function-function-miniguilib-recording-imagedata-dynamic-imagedata-dynamic-window-int-x-int-y-int-width-int-height-string-mime-dynamic-data-miniguilib-recording-ml2-325179600"></a>
### imageData

```ml2
dynamic imageData(dynamic window, int x, int y, int width, int height, string mime, dynamic data)
```

Internal helper. SVG recording. Embed an image as a data URI at the requested size.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `mime` | `string` | — | Media type of the embedded image. |
| `data` | `dynamic` | — | Source bytes to decode or embed. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L250)

<a id="function-function-miniguilib-recording-line-dynamic-line-dynamic-window-int-x1-int-y1-int-x2-int-y2-int-fill-miniguilib-recording-ml2-64603550"></a>
### line

```ml2
dynamic line(dynamic window, int x1, int y1, int x2, int y2, int fill)
```

SVG recording. Draw a straight segment between two endpoints.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x1` | `int` | — | Horizontal start coordinate. |
| `y1` | `int` | — | Vertical start coordinate. |
| `x2` | `int` | — | Horizontal end coordinate. |
| `y2` | `int` | — | Vertical end coordinate. |
| `fill` | `int` | — | RGB fill color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L140)

<a id="function-function-miniguilib-recording-open-dynamic-open-int-width-int-height-miniguilib-recording-ml2-1203039070"></a>
### open

```ml2
dynamic open(int width, int height)
```

SVG recording. Allocate an SVG drawing buffer with independent clipboard state. Returns a RecordingWindow or error 7160 for invalid dimensions.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L57)

<a id="function-function-miniguilib-recording-originalbitmap-dynamic-originalbitmap-dynamic-window-int-x-int-y-int-width-int-height-dynamic-data-miniguilib-recording-ml2-1930528315"></a>
### originalBitmap

```ml2
dynamic originalBitmap(dynamic window, int x, int y, int width, int height, dynamic data)
```

Internal helper. SVG recording. Embed the original PNG or JPEG bytes in an SVG frame. Returns false for an unrecognized image format.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `data` | `dynamic` | — | Source bytes to decode or embed. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L277)

<a id="function-function-miniguilib-recording-polygon-dynamic-polygon-dynamic-window-dynamic-points-int-fill-miniguilib-recording-ml2-1774924808"></a>
### polygon

```ml2
dynamic polygon(dynamic window, dynamic points, int fill)
```

SVG recording. Fill the closed outline described by client points. Returns false when the backend cannot fill the polygon.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `fill` | `int` | — | RGB fill color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L195)

- [MiniGuiLib.recording.RecordingWindow](Type-miniguilib-recording-recordingwindow-364100636.md) — struct
<a id="function-function-miniguilib-recording-rect-dynamic-rect-dynamic-window-int-x-int-y-int-width-int-height-int-fill-miniguilib-recording-ml2-2002680282"></a>
### rect

```ml2
dynamic rect(dynamic window, int x, int y, int width, int height, int fill)
```

SVG recording. Fill an axis-aligned rectangle in client coordinates.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `fill` | `int` | — | RGB fill color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L113)

<a id="function-function-miniguilib-recording-resetclip-dynamic-resetclip-dynamic-window-miniguilib-recording-ml2-1126415862"></a>
### resetClip

```ml2
dynamic resetClip(dynamic window)
```

SVG recording. Restore the previous drawing clip when supported by the backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L219)

<a id="function-function-miniguilib-recording-roundrect-dynamic-roundrect-dynamic-window-int-x-int-y-int-width-int-height-int-radius-int-fill-miniguilib-recording-ml2-1587952569"></a>
### roundRect

```ml2
dynamic roundRect(dynamic window, int x, int y, int width, int height, int radius, int fill)
```

SVG recording. Fill a rectangle with rounded corners.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `radius` | `int` | — | Corner radius in pixels. |
| `fill` | `int` | — | RGB fill color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L127)

<a id="function-function-miniguilib-recording-save-dynamic-save-dynamic-window-string-path-miniguilib-recording-ml2-362547392"></a>
### save

```ml2
dynamic save(dynamic window, string path)
```

SVG recording. Close remaining clip groups and write the SVG document. Returns the file write result.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L291)

<a id="function-function-miniguilib-recording-setclipboardtext-dynamic-setclipboardtext-dynamic-window-string-text-miniguilib-recording-ml2-1282894544"></a>
### setClipboardText

```ml2
dynamic setClipboardText(dynamic window, string text)
```

SVG recording. Publish text to the desktop clipboard or store it locally on MinUX and SVG targets. Returns true on success or a transfer failure.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `text` | `string` | — | Text to transfer or display. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L76)

<a id="function-function-miniguilib-recording-strokepoints-dynamic-strokepoints-dynamic-window-dynamic-points-int-fill-bool-pairs-miniguilib-recording-ml2-260675025"></a>
### strokePoints

```ml2
dynamic strokePoints(dynamic window, dynamic points, int fill, bool pairs)
```

SVG recording. Draw a connected path or independent line segments. Returns the drawing result or error 7111 for malformed points.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `fill` | `int` | — | RGB fill color. |
| `pairs` | `bool` | — | Treat consecutive endpoint pairs as independent segments. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L183)

<a id="function-function-miniguilib-recording-textfont-dynamic-textfont-dynamic-window-int-x-int-y-string-label-int-fill-int-size-bool-bold-false-string-family-miniguilib-recording-ml2-2119177603"></a>
### textFont

```ml2
dynamic textFont(dynamic window, int x, int y, string label, int fill, int size, bool bold = false, string family = "")
```

SVG recording. Draw a single text run with an optional font family and weight.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `label` | `string` | — | Text to display. |
| `fill` | `int` | — | RGB fill color. |
| `size` | `int` | — | Font size in pixels. |
| `bold` | `bool` | <code>false</code> | Select a heavier face. |
| `family` | `string` | <code>&#34;&#34;</code> | Font family, or an empty string for the default face. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/recording.ml2#L209)
