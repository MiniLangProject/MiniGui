# `MiniGuiLib/layout.ml2`

[Home](README.md) · [Files](Files.md)

Recursive measurement and arrangement of stack, grid, dock and leaf elements.

Package: [`MiniGuiLib.layout`](Package-miniguilib-layout-695248648.md)

Reachable from entry: **no**

## Imports

- `presentation.ml2` as `geometry` → [MiniGuiLib/presentation.ml2](File-miniguilib-presentation-ml2-2052715206.md)

## Declarations

<a id="function-function-miniguilib-layout-arrange-dynamic-arrange-dynamic-node-dynamic-bounds-miniguilib-layout-ml2-1875126652"></a>
### arrange

```ml2
dynamic arrange(dynamic node, dynamic bounds)
```

Assign final rectangles and notify each visible leaf. Returns the assigned bounds or a layout error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `dynamic` | — | Layout subtree to process. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L216)

<a id="function-function-miniguilib-layout-collapse-dynamic-collapse-dynamic-node-int-x-int-y-miniguilib-layout-ml2-1708247429"></a>
### collapse

```ml2
dynamic collapse(dynamic node, int x, int y)
```

Internal helper. Assign zero-sized bounds to a hidden subtree. Returns collapsed bounds.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `dynamic` | — | Layout subtree to process. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L204)

<a id="function-function-miniguilib-layout-desiredtracks-int-desiredtracks-dynamic-tracks-miniguilib-layout-ml2-321521386"></a>
### desiredTracks

```ml2
int desiredTracks(dynamic tracks)
```

Internal helper. Sum requested sizes across a row or column specification.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tracks` | `dynamic` | — | Ordered track specifications. |


**Returns:** Desired extent along the chosen axis.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L119)

<a id="function-function-miniguilib-layout-element-dynamic-element-string-kind-dynamic-children-miniguilib-layout-ml2-862547653"></a>
### element

```ml2
dynamic element(string kind, dynamic children = [])
```

Create a layout node with unconstrained defaults. Returns a new node with empty desired size and bounds.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `kind` | `string` | — | Container policy such as grid or dock. |
| `children` | `dynamic` | <code>&#91;&#93;</code> | Child nodes in declaration order. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L61)

- [MiniGuiLib.layout.Element](Type-miniguilib-layout-element-366402730.md) — struct
<a id="function-function-miniguilib-layout-frompixels-int-frompixels-int-pixels-int-dpi-miniguilib-layout-ml2-1431821437"></a>
### fromPixels

```ml2
int fromPixels(int pixels, int dpi)
```

Convert a physical coordinate to 96-DPI units.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `pixels` | `int` | — | Physical pixel coordinate. |
| `dpi` | `int` | — | Target display dots per inch. |


**Returns:** Integer device-independent units.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L295)

<a id="function-function-miniguilib-layout-greater-int-greater-int-a-int-b-miniguilib-layout-ml2-1503456372"></a>
### greater

```ml2
int greater(int a, int b)
```

Internal helper. Compare two layout dimensions.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `a` | `int` | — | First dimension. |
| `b` | `int` | — | Second dimension. |


**Returns:** Larger dimension.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L89)

<a id="function-function-miniguilib-layout-gridtracks-dynamic-gridtracks-dynamic-node-bool-horizontal-miniguilib-layout-ml2-2062223460"></a>
### gridTracks

```ml2
dynamic gridTracks(dynamic node, bool horizontal)
```

Accumulate child demands along one grid axis. Returns measured tracks or error 7181 for an invalid child index.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `dynamic` | — | Layout subtree to process. |
| `horizontal` | `bool` | — | Select column tracks when true, row tracks otherwise. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L95)

<a id="function-function-miniguilib-layout-leaf-dynamic-leaf-dynamic-measurecontent-dynamic-applybounds-dynamic-context-miniguilib-layout-ml2-159662549"></a>
### leaf

```ml2
dynamic leaf(dynamic measureContent, dynamic applyBounds, dynamic context)
```

Connect application measurement and positioning callbacks to the layout tree. Returns a leaf node holding the supplied context.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `measureContent` | `dynamic` | — | Callback computing a Size under the available constraints. |
| `applyBounds` | `dynamic` | — | Callback applying a leaf's final rectangle. |
| `context` | `dynamic` | — | Application state passed to callbacks. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L72)

<a id="function-function-miniguilib-layout-measure-dynamic-measure-dynamic-node-int-width-int-height-miniguilib-layout-ml2-1447361865"></a>
### measure

```ml2
dynamic measure(dynamic node, int width, int height)
```

Compute and store the desired size of a subtree under constraints. Returns a measured Size or a layout error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `dynamic` | — | Layout subtree to process. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L135)

<a id="function-function-miniguilib-layout-nonnegative-int-nonnegative-int-value-miniguilib-layout-ml2-659437601"></a>
### nonnegative

```ml2
int nonnegative(int value)
```

Internal helper. Limit a layout dimension to the supported nonnegative range.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `int` | — | Input to convert or assign. |


**Returns:** Clamped dimension.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L84)

<a id="function-function-miniguilib-layout-reflow-dynamic-reflow-dynamic-root-dynamic-viewport-miniguilib-layout-ml2-750473069"></a>
### reflow

```ml2
dynamic reflow(dynamic root, dynamic viewport)
```

Measure and arrange the complete tree in a viewport. Returns the result of the arrange pass.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `root` | `dynamic` | — | Root of the tree to traverse. |
| `viewport` | `dynamic` | — | Available root rectangle. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L280)

<a id="function-function-miniguilib-layout-setsplit-int-setsplit-dynamic-leadingtrack-int-pairsize-int-proposed-int-minleading-int-mintrailing-miniguilib-layout-ml2-1072236416"></a>
### setSplit

```ml2
int setSplit(dynamic leadingTrack, int pairSize, int proposed, int minLeading, int minTrailing)
```

Dragging a splitter sets the leading track to a fixed size. The caller passes the current allocated pair size so the remainder stays available. Resize the leading track while respecting both pane minimums.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `leadingTrack` | `dynamic` | — | Track to convert to an explicit pixel size. |
| `pairSize` | `int` | — | Total extent shared by both tracks. |
| `proposed` | `int` | — | Requested leading extent. |
| `minLeading` | `int` | — | Smallest permitted leading extent. |
| `minTrailing` | `int` | — | Smallest permitted trailing extent. |


**Returns:** New leading pixel extent.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L307)

- [MiniGuiLib.layout.Size](Type-miniguilib-layout-size-801399547.md) — struct
<a id="function-function-miniguilib-layout-topixels-int-topixels-int-dip-int-dpi-miniguilib-layout-ml2-839387711"></a>
### toPixels

```ml2
int toPixels(int dip, int dpi)
```

Scale a 96-DPI layout coordinate for a display.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dip` | `int` | — | Coordinate in 96-DPI units. |
| `dpi` | `int` | — | Target display dots per inch. |


**Returns:** Integer physical pixels.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L290)

<a id="function-function-miniguilib-layout-trackstart-int-trackstart-dynamic-sizes-int-index-miniguilib-layout-ml2-668893059"></a>
### trackStart

```ml2
int trackStart(dynamic sizes, int index)
```

Internal helper. Add the extents preceding a zero-based track.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `sizes` | `dynamic` | — | Allocated track extents. |
| `index` | `int` | — | Zero-based logical index. |


**Returns:** Offset from the grid origin.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L192)
