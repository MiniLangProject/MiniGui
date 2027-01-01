# `MiniGuiLib/surface.ml2`

[Home](README.md) · [Files](Files.md)

Shared native drawing and input interface with explicit SVG recording.

Package: [`MiniGuiLib.surface`](Package-miniguilib-surface-113561293.md)

Reachable from entry: **no**

## Imports

- `dispatcher.ml2` as `dispatcher` → [MiniGuiLib/dispatcher.ml2](File-miniguilib-dispatcher-ml2-261638303.md)
- `recording.ml2` as `recording` → [MiniGuiLib/recording.ml2](File-miniguilib-recording-ml2-707048867.md)
- `surface_windows.ml2` as `backend` → [MiniGuiLib/surface_windows.ml2](File-miniguilib-surface-windows-ml2-1960709565.md)

## Declarations

<a id="function-function-miniguilib-surface-alphabitmap-dynamic-alphabitmap-dynamic-window-int-x-int-y-int-width-int-height-string-key-dynamic-bmp-dynamic-original-miniguilib-surface-ml2-194811560"></a>
### alphaBitmap

```ml2
dynamic alphaBitmap(dynamic window, int x, int y, int width, int height, string key, dynamic bmp, dynamic original)
```

Scale a cached premultiplied BGRA bitmap or embed its original image in SVG. Returns the drawing result or an image error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `key` | `string` | — | Stable bitmap cache identifier. |
| `bmp` | `dynamic` | — | Bottom-up 32-bit BMP with premultiplied BGRA pixels. |
| `original` | `dynamic` | — | Original PNG or JPEG bytes for SVG embedding. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L557)

<a id="function-function-miniguilib-surface-beginrecording-dynamic-beginrecording-int-width-int-height-miniguilib-surface-ml2-1220099850"></a>
### beginRecording

```ml2
dynamic beginRecording(int width, int height)
```

Route drawing to a new offscreen SVG buffer until finishRecording. Returns a recording window to pass to drawing functions.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L25)

<a id="function-function-miniguilib-surface-bitmap-dynamic-bitmap-dynamic-window-int-x-int-y-int-width-int-height-string-path-miniguilib-surface-ml2-2022330404"></a>
### bitmap

```ml2
dynamic bitmap(dynamic window, int x, int y, int width, int height, string path)
```

Load and scale a bitmap from a file. Returns the drawing result or a loading error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L537)

<a id="function-function-miniguilib-surface-clear-dynamic-clear-dynamic-window-int-color-miniguilib-surface-ml2-987524542"></a>
### clear

```ml2
dynamic clear(dynamic window, int color)
```

Paint the entire drawing area with one color.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L242)

<a id="function-function-miniguilib-surface-clip-dynamic-clip-dynamic-window-int-x-int-y-int-width-int-height-miniguilib-surface-ml2-695013668"></a>
### clip

```ml2
dynamic clip(dynamic window, int x, int y, int width, int height)
```

Intersect drawing with a client rectangle until resetClip.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L507)

<a id="function-function-miniguilib-surface-close-dynamic-close-dynamic-window-miniguilib-surface-ml2-1380330410"></a>
### close

```ml2
dynamic close(dynamic window)
```

Release the window and its drawing resources on the owner thread.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L102)

<a id="function-function-miniguilib-surface-dpi-int-dpi-dynamic-window-miniguilib-surface-ml2-360789158"></a>
### dpi

```ml2
int dpi(dynamic window)
```

Dimensions on the native surface are physical pixels. Recording uses 96 DPI. Read the scale used to convert device-independent layout units.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


**Returns:** Dots per inch, using 96 for recordings.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L427)

<a id="function-function-miniguilib-surface-drawlines-dynamic-drawlines-dynamic-window-dynamic-points-int-color-miniguilib-surface-ml2-1742253222"></a>
### drawLines

```ml2
dynamic drawLines(dynamic window, dynamic points, int color)
```

Draw disjoint segments from consecutive pairs of endpoints. Returns the drawing result or error 7111 for an invalid or odd number of points.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L344)

<a id="function-function-miniguilib-surface-ellipse-dynamic-ellipse-dynamic-window-int-x-int-y-int-width-int-height-int-color-miniguilib-surface-ml2-774210906"></a>
### ellipse

```ml2
dynamic ellipse(dynamic window, int x, int y, int width, int height, int color)
```

Fill an ellipse inscribed in the specified rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L476)

<a id="function-function-miniguilib-surface-enabletray-dynamic-enabletray-dynamic-window-string-title-string-restorelabel-string-exitlabel-miniguilib-surface-ml2-1466300633"></a>
### enableTray

```ml2
dynamic enableTray(dynamic window,string title,string restoreLabel,string exitLabel)
```

Register a notification icon with restore and exit commands. Returns whether the backend registered the icon.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |
| `restoreLabel` | `string` | — | Caption of the restore command. |
| `exitLabel` | `string` | — | Caption of the exit command. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L154)

<a id="function-function-miniguilib-surface-fillarea-dynamic-fillarea-dynamic-window-dynamic-points-int-baseline-int-color-miniguilib-surface-ml2-672384240"></a>
### fillArea

```ml2
dynamic fillArea(dynamic window, dynamic points, int baseline, int color)
```

Keep each closed polygon within the shared backend limit. Adjacent spans share one boundary point so the filled area has no gaps. Fill the area between a path and a horizontal baseline. Returns false when polygons are unsupported, or error 7111 for invalid points.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `baseline` | `int` | — | Vertical coordinate closing the filled area. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L355)

<a id="function-function-miniguilib-surface-finishrecording-dynamic-finishrecording-dynamic-window-string-path-miniguilib-surface-ml2-579447100"></a>
### finishRecording

```ml2
dynamic finishRecording(dynamic window, string path)
```

Write the SVG frame and restore native drawing even on a save failure. Returns true or the save error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L36)

<a id="function-function-miniguilib-surface-focus-bool-focus-dynamic-window-miniguilib-surface-ml2-867570071"></a>
### focus

```ml2
bool focus(dynamic window)
```

Gives the drawing surface keyboard focus after a hosted control or dialog. Return input focus to the drawing surface after editing a hosted control.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


**Returns:** True when the surface can receive focus.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L128)

<a id="function-function-miniguilib-surface-getclipboardtext-dynamic-getclipboardtext-dynamic-window-miniguilib-surface-ml2-1050672698"></a>
### getClipboardText

```ml2
dynamic getClipboardText(dynamic window)
```

Read text from the desktop clipboard or the window-local MinUX or recording clipboard. Returns UTF-8 text, empty if absent, or a read error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L215)

<a id="function-function-miniguilib-surface-isrecording-bool-isrecording-miniguilib-surface-ml2-23566538"></a>
### isRecording

```ml2
bool isRecording()
```

Check whether drawing is routed to SVG.


**Returns:** True between beginRecording and finishRecording.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L20)

<a id="function-function-miniguilib-surface-line-dynamic-line-dynamic-window-int-x1-int-y1-int-x2-int-y2-int-color-miniguilib-surface-ml2-1333054112"></a>
### line

```ml2
dynamic line(dynamic window, int x1, int y1, int x2, int y2, int color)
```

Draw a straight segment between two endpoints.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x1` | `int` | — | Horizontal start coordinate. |
| `y1` | `int` | — | Vertical start coordinate. |
| `x2` | `int` | — | Horizontal end coordinate. |
| `y2` | `int` | — | Vertical end coordinate. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L276)

<a id="function-function-miniguilib-surface-measuretext-int-measuretext-dynamic-window-string-label-int-size-bool-bold-false-string-family-miniguilib-surface-ml2-1020008136"></a>
### measureText

```ml2
int measureText(dynamic window, string label, int size, bool bold = false, string family = "")
```

Measure the horizontal advance for the specified text style.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `label` | `string` | — | Text to display. |
| `size` | `int` | — | Font size in pixels. |
| `bold` | `bool` | <code>false</code> | Select a heavier face. |
| `family` | `string` | <code>&#34;&#34;</code> | Font family, or an empty string for the default face. |


**Returns:** Width in pixels, estimated for SVG recordings.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L442)

<a id="function-function-miniguilib-surface-open-dynamic-open-string-title-int-width-int-height-bool-centered-false-miniguilib-surface-ml2-1591035119"></a>
### open

```ml2
dynamic open(string title, int width, int height, bool centered = false)
```

Create a buffered window on the UI thread using client-pixel dimensions. Returns a surface window or a native startup error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `centered` | `bool` | <code>false</code> | Request initial window centering. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L50)

<a id="function-function-miniguilib-surface-openexternal-dynamic-openexternal-dynamic-window-string-url-miniguilib-surface-ml2-1337086610"></a>
### openExternal

```ml2
dynamic openExternal(dynamic window, string url)
```

Hand a link to the desktop's external application handler. Returns the launch result or an unsupported-backend error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `url` | `string` | — | Link passed to the desktop handler. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L643)

<a id="function-function-miniguilib-surface-openplaced-dynamic-openplaced-string-title-dynamic-placement-null-int-workareapercent-75-miniguilib-surface-ml2-1955552769"></a>
### openPlaced

```ml2
dynamic openPlaced(string title, dynamic placement = null, int workAreaPercent = 75)
```

Restore previous desktop placement or size a window relative to the work area. Returns a newly opened surface or a backend error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `placement` | `dynamic` | <code>null</code> | Saved desktop bounds and maximization state. |
| `workAreaPercent` | `int` | <code>75</code> | Initial percentage of the monitor work area. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L78)

<a id="function-function-miniguilib-surface-opentransient-dynamic-opentransient-string-title-int-width-int-height-miniguilib-surface-ml2-785189557"></a>
### openTransient

```ml2
dynamic openTransient(string title, int width, int height)
```

Create a borderless temporary surface before opening the main window. Returns a transient surface or a backend error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L64)

<a id="function-function-miniguilib-surface-pickfile-dynamic-pickfile-dynamic-window-bool-savemode-string-initialpath-miniguilib-surface-ml2-733117912"></a>
### pickFile

```ml2
dynamic pickFile(dynamic window, bool saveMode, string initialPath)
```

Prompt for an existing or new file using the surface as owner. Returns the selected path, an empty string on cancellation, or a backend error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `saveMode` | `bool` | — | Request a save dialog rather than an open dialog. |
| `initialPath` | `string` | — | Suggested directory or file name. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L585)

<a id="function-function-miniguilib-surface-poll-dynamic-poll-dynamic-window-miniguilib-surface-ml2-1349848394"></a>
### poll

```ml2
dynamic poll(dynamic window)
```

Process pending input without blocking the UI thread. Returns one normalized event, with kind none when idle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L139)

<a id="function-function-miniguilib-surface-pollwithdispatcher-dynamic-pollwithdispatcher-dynamic-window-dynamic-queue-int-budget-32-miniguilib-surface-ml2-819113624"></a>
### pollWithDispatcher

```ml2
dynamic pollWithDispatcher(dynamic window, dynamic queue, int budget = 32)
```

Use this in place of poll when a workspace has background UI producers. Drain a bounded amount of posted UI work before polling for input. Returns the next event from poll.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `queue` | `dynamic` | — | Dispatcher on the calling thread. |
| `budget` | `int` | <code>32</code> | Maximum number of callbacks to process this pass. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L206)

<a id="function-function-miniguilib-surface-polygon-dynamic-polygon-dynamic-window-dynamic-points-int-color-miniguilib-surface-ml2-38615274"></a>
### polygon

```ml2
dynamic polygon(dynamic window, dynamic points, int color)
```

Fill the closed outline described by client points. Returns false when the backend cannot fill the polygon.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L491)

<a id="function-function-miniguilib-surface-polyline-dynamic-polyline-dynamic-window-dynamic-points-int-color-miniguilib-surface-ml2-383363420"></a>
### polyline

```ml2
dynamic polyline(dynamic window, dynamic points, int color)
```

Connect each successive pair of points with a line. Returns the drawing result or error 7111 for invalid points.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L336)

<a id="function-function-miniguilib-surface-present-dynamic-present-dynamic-window-miniguilib-surface-ml2-234008202"></a>
### present

```ml2
dynamic present(dynamic window)
```

Submit the completed backbuffer to the native window. Returns whether the frame was accepted.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L570)

<a id="global-global-miniguilib-surface-recordingactive-bool-recordingactive-miniguilib-surface-ml2-1252311486"></a>
### recordingActive

```ml2
bool recordingActive
```

Routes surface calls to the current SVG recording.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L17)

<a id="function-function-miniguilib-surface-rect-dynamic-rect-dynamic-window-int-x-int-y-int-width-int-height-int-color-miniguilib-surface-ml2-1371063284"></a>
### rect

```ml2
dynamic rect(dynamic window, int x, int y, int width, int height, int color)
```

Fill an axis-aligned rectangle in client coordinates.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L259)

<a id="function-function-miniguilib-surface-resetclip-dynamic-resetclip-dynamic-window-miniguilib-surface-ml2-388090022"></a>
### resetClip

```ml2
dynamic resetClip(dynamic window)
```

Restore the previous drawing clip when supported by the backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L519)

<a id="function-function-miniguilib-surface-roundrect-dynamic-roundrect-dynamic-window-int-x-int-y-int-width-int-height-int-radius-int-color-miniguilib-surface-ml2-1175843177"></a>
### roundRect

```ml2
dynamic roundRect(dynamic window, int x, int y, int width, int height, int radius, int color)
```

Fill a rectangle with rounded corners.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `radius` | `int` | — | Corner radius in pixels. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L459)

<a id="function-function-miniguilib-surface-setclipboardtext-dynamic-setclipboardtext-dynamic-window-string-text-miniguilib-surface-ml2-604149776"></a>
### setClipboardText

```ml2
dynamic setClipboardText(dynamic window, string text)
```

Publish text to the desktop clipboard or store it locally on MinUX and SVG targets. Returns true on success or a transfer failure.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `text` | `string` | — | Text to transfer or display. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L229)

<a id="function-function-miniguilib-surface-setpointer-bool-setpointer-dynamic-window-string-shape-miniguilib-surface-ml2-1234988807"></a>
### setPointer

```ml2
bool setPointer(dynamic window, string shape)
```

Select a named cursor over the surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `shape` | `string` | — | Named system pointer shape. |


**Returns:** True if the backend supports the requested cursor.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L116)

<a id="function-function-miniguilib-surface-settitle-dynamic-settitle-dynamic-window-string-title-miniguilib-surface-ml2-2095651175"></a>
### setTitle

```ml2
dynamic setTitle(dynamic window, string title)
```

Update the top-level caption without reopening the surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L630)

<a id="function-function-miniguilib-surface-settraybackground-dynamic-settraybackground-dynamic-window-bool-hidden-miniguilib-surface-ml2-2047055966"></a>
### setTrayBackground

```ml2
dynamic setTrayBackground(dynamic window,bool hidden)
```

Hide or restore the desktop window through its tray integration. Returns true when the operation is supported and succeeds.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `hidden` | `bool` | — | Hide when true and restore when false. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L177)

<a id="function-function-miniguilib-surface-showerror-dynamic-showerror-string-title-string-message-miniguilib-surface-ml2-1477329364"></a>
### showError

```ml2
dynamic showError(string title, string message)
```

Request a desktop error dialog during startup.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `title` | `string` | — | Window or notification caption. |
| `message` | `string` | — | Diagnostic or dialog text. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L597)

<a id="function-function-miniguilib-surface-strokepoints-dynamic-strokepoints-dynamic-window-dynamic-points-int-color-bool-pairs-miniguilib-surface-ml2-1119011639"></a>
### strokePoints

```ml2
dynamic strokePoints(dynamic window, dynamic points, int color, bool pairs)
```

Internal helper. Draw a connected path or independent line segments. Returns the drawing result or error 7111 for malformed points.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |
| `color` | `int` | — | Packed RGB color. |
| `pairs` | `bool` | — | Treat consecutive endpoint pairs as independent segments. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L309)

<a id="function-function-miniguilib-surface-text-dynamic-text-dynamic-window-int-x-int-y-string-label-int-color-miniguilib-surface-ml2-1523757400"></a>
### text

```ml2
dynamic text(dynamic window, int x, int y, string label, int color)
```

Draw a label using the default text style.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `label` | `string` | — | Text to display. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L624)

<a id="function-function-miniguilib-surface-textbox-dynamic-textbox-dynamic-window-int-x-int-y-int-width-int-height-string-label-int-color-int-size-int-weight-400-bool-center-false-bool-ellipsis-false-miniguilib-surface-ml2-26632925"></a>
### textBox

```ml2
dynamic textBox(dynamic window, int x, int y, int width, int height, string label, int color, int size, int weight = 400, bool center = false, bool ellipsis = false)
```

Paint one vertically centered line inside a clipped rectangle. Place one line vertically centered inside the requested layout box. Returns false for an empty label or invalid extent.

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
| `weight` | `int` | <code>400</code> | Requested font weight. |
| `center` | `bool` | <code>false</code> | Center the line horizontally. |
| `ellipsis` | `bool` | <code>false</code> | Request truncation with an ellipsis where supported. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L407)

<a id="function-function-miniguilib-surface-textfont-dynamic-textfont-dynamic-window-int-x-int-y-string-label-int-color-int-size-bool-bold-false-string-family-miniguilib-surface-ml2-1606836405"></a>
### textFont

```ml2
dynamic textFont(dynamic window, int x, int y, string label, int color, int size, bool bold = false, string family = "")
```

Draw a single text run with an optional font family and weight.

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


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L383)

<a id="function-function-miniguilib-surface-tracestartup-dynamic-tracestartup-string-message-miniguilib-surface-ml2-1877445153"></a>
### traceStartup

```ml2
dynamic traceStartup(string message)
```

Append a diagnostic to the optional startup trace on supported hosts.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `message` | `string` | — | Diagnostic or dialog text. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L609)

<a id="function-function-miniguilib-surface-traybackground-bool-traybackground-dynamic-window-miniguilib-surface-ml2-1811423603"></a>
### trayBackground

```ml2
bool trayBackground(dynamic window)
```

Test whether the window is minimized or hidden.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


**Returns:** True if the desktop window is in the background.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L165)

<a id="function-function-miniguilib-surface-trayballoon-dynamic-trayballoon-dynamic-window-string-title-string-body-string-severity-int-duration-miniguilib-surface-ml2-230939409"></a>
### trayBalloon

```ml2
dynamic trayBalloon(dynamic window,string title,string body,string severity,int duration)
```

Request a notification using the desktop's timing and display policy. Returns whether the notification was accepted.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `title` | `string` | — | Window or notification caption. |
| `body` | `string` | — | Message displayed below the notification title. |
| `severity` | `string` | — | Notification icon category. |
| `duration` | `int` | — | Requested display interval in milliseconds. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L192)

<a id="function-function-miniguilib-surface-validpoints-bool-validpoints-dynamic-points-miniguilib-surface-ml2-633748630"></a>
### validPoints

```ml2
bool validPoints(dynamic points)
```

Connected points or consecutive endpoint pairs. Reject malformed paths before any native call or partial drawing, including on recording targets. Internal helper. Check 2 to 65536 integer coordinate pairs before drawing.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `points` | `dynamic` | — | Array of integer [x, y] coordinate pairs. |


**Returns:** True for signed 32-bit points of the expected shape.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L291)

<a id="function-function-miniguilib-surface-windowplacement-dynamic-windowplacement-dynamic-window-miniguilib-surface-ml2-2139819474"></a>
### windowPlacement

```ml2
dynamic windowPlacement(dynamic window)
```

Read normal bounds and maximization state for later restoration. Returns a placement record or null when unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface.ml2#L92)
