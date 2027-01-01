# `MiniGuiLib/presentation.ml2`

[Home](README.md) · [Files](Files.md)

Dock rectangles, track allocation, ribbon commands and document tabs.

Package: [`MiniGuiLib.presentation`](Package-miniguilib-presentation-242814650.md)

Reachable from entry: **no**

## Imports

- `std/ds/list.ml` as `lists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency
- `std/string.ml` as `strings` → `../MiniLangCompilerML/std/string.ml` — external dependency
- `surface.ml2` as `surface` → [MiniGuiLib/surface.ml2](File-miniguilib-surface-ml2-1836847603.md)

## Declarations

<a id="function-function-miniguilib-presentation-arrangedock-dynamic-arrangedock-int-x-int-y-int-width-int-height-dynamic-children-bool-lastchildfill-true-miniguilib-presentation-ml2-1110539845"></a>
### arrangeDock

```ml2
dynamic arrangeDock(int x, int y, int width, int height, dynamic children, bool lastChildFill = true)
```

DockPanel consumes children in declaration order. The last visible child fills the remaining rectangle when LastChildFill is enabled, as in WPF. Allocate edges in order and optionally fill with the last visible child. Returns ordered regions for visible children or error 7170.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `height` | `int` | — | Vertical extent in pixels. |
| `children` | `dynamic` | — | Child nodes in declaration order. |
| `lastChildFill` | `bool` | <code>true</code> | Allow the last visible child to occupy the remainder. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L169)

<a id="function-function-miniguilib-presentation-border-dynamic-border-dynamic-window-dynamic-bounds-int-fill-int-stroke-miniguilib-presentation-ml2-304719965"></a>
### border

```ml2
dynamic border(dynamic window, dynamic bounds, int fill, int stroke)
```

Draw a rectangular outline with a solid interior.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |
| `fill` | `int` | — | RGB fill color. |
| `stroke` | `int` | — | Outline color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L282)

<a id="function-function-miniguilib-presentation-button-dynamic-button-dynamic-window-dynamic-bounds-string-label-bool-enabled-true-bool-selected-false-miniguilib-presentation-ml2-215172342"></a>
### button

```ml2
dynamic button(dynamic window, dynamic bounds, string label, bool enabled = true, bool selected = false)
```

Draw a command button reflecting selection and enabled state.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |
| `label` | `string` | — | Text to display. |
| `enabled` | `bool` | <code>true</code> | Whether the parent chain permits input. |
| `selected` | `bool` | <code>false</code> | Selection state or active document identifier. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L612)

<a id="function-function-miniguilib-presentation-clamp-int-clamp-int-value-int-lower-int-upper-miniguilib-presentation-ml2-804531754"></a>
### clamp

```ml2
int clamp(int value, int lower, int upper)
```

Constrain an integer to inclusive limits.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `int` | — | Integer to clamp or interpolation step. |
| `lower` | `int` | — | Inclusive minimum. |
| `upper` | `int` | — | Inclusive maximum. |


**Returns:** Clamped value, using the lower limit for an inverted range.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L144)

<a id="function-function-miniguilib-presentation-command-dynamic-command-string-id-string-label-string-image-int-width-64-bool-horizontal-false-miniguilib-presentation-ml2-1985942786"></a>
### command

```ml2
dynamic command(string id, string label, string image, int width = 64, bool horizontal = false)
```

Create an enabled ribbon command with the label as its initial tooltip. Returns a RibbonCommand ready to insert into a group.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `id` | `string` | — | Stable identifier used for lookup. |
| `label` | `string` | — | Text to display. |
| `image` | `string` | — | Optional icon path. |
| `width` | `int` | <code>64</code> | Horizontal extent in pixels. |
| `horizontal` | `bool` | <code>false</code> | Arrange icon and text side by side. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L296)

<a id="function-function-miniguilib-presentation-contains-bool-contains-dynamic-bounds-int-x-int-y-miniguilib-presentation-ml2-221935327"></a>
### contains

```ml2
bool contains(dynamic bounds, int x, int y)
```

Test a point against a rectangle excluding the right and bottom edges.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |


**Returns:** True inside the half-open bounds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L156)

<a id="function-function-miniguilib-presentation-createribbon-dynamic-createribbon-dynamic-tabs-miniguilib-presentation-ml2-612705392"></a>
### createRibbon

```ml2
dynamic createRibbon(dynamic tabs)
```

Initialize ribbon selection and overflow state. Returns a RibbonState with the first tab selected.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tabs` | `dynamic` | — | Tab descriptors in display order. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L301)

- [MiniGuiLib.presentation.DockChild](Type-miniguilib-presentation-dockchild-2022350867.md) — struct
<a id="function-function-miniguilib-presentation-dockheader-dynamic-dockheader-dynamic-window-dynamic-bounds-string-title-bool-active-false-miniguilib-presentation-ml2-534260571"></a>
### dockHeader

```ml2
dynamic dockHeader(dynamic window, dynamic bounds, string title, bool active = false)
```

Paint a pane caption using active or inactive colors.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |
| `title` | `string` | — | Window or notification caption. |
| `active` | `bool` | <code>false</code> | Highlight the active pane. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L596)

- [MiniGuiLib.presentation.DocumentTab](Type-miniguilib-presentation-documenttab-1938613028.md) — struct
<a id="function-function-miniguilib-presentation-drawribbon-dynamic-drawribbon-dynamic-window-dynamic-state-miniguilib-presentation-ml2-487298232"></a>
### drawRibbon

```ml2
dynamic drawRibbon(dynamic window, dynamic state)
```

Draw tabs and command groups using current selection and hover state.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `state` | `dynamic` | — | Ribbon state shared by rendering and hit testing. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L436)

<a id="function-function-miniguilib-presentation-drawribbonoverlay-dynamic-drawribbonoverlay-dynamic-window-dynamic-state-miniguilib-presentation-ml2-1617794198"></a>
### drawRibbonOverlay

```ml2
dynamic drawRibbonOverlay(dynamic window, dynamic state)
```

Paint this after page content so the popup appears above docked documents. Paint the open overflow menu after the workspace content. Returns false when the menu is closed.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `state` | `dynamic` | — | Ribbon state shared by rendering and hit testing. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L494)

<a id="function-function-miniguilib-presentation-drawtabs-dynamic-drawtabs-dynamic-window-dynamic-tabs-string-selected-int-offset-0-miniguilib-presentation-ml2-891481448"></a>
### drawTabs

```ml2
dynamic drawTabs(dynamic window, dynamic tabs, string selected, int offset = 0)
```

Paint document titles, selection and close affordances.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `tabs` | `dynamic` | — | Tab descriptors in display order. |
| `selected` | `string` | — | Selection state or active document identifier. |
| `offset` | `int` | <code>0</code> | Horizontal tab scroll offset. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L551)

<a id="function-function-miniguilib-presentation-gradient-dynamic-gradient-dynamic-window-dynamic-bounds-int-top-int-bottom-miniguilib-presentation-ml2-1152629444"></a>
### gradient

```ml2
dynamic gradient(dynamic window, dynamic bounds, int top, int bottom)
```

Paint a vertical gradient between two RGB endpoints.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |
| `top` | `int` | — | RGB color at the upper edge. |
| `bottom` | `int` | — | RGB color at the lower edge. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L271)

<a id="function-function-miniguilib-presentation-groupwidth-int-groupwidth-dynamic-group-miniguilib-presentation-ml2-1684754515"></a>
### groupWidth

```ml2
int groupWidth(dynamic group)
```

Compute the width required by a group of ribbon controls.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `group` | `dynamic` | — | Ribbon command group. |


**Returns:** Group extent in pixels.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L305)

- [MiniGuiLib.presentation.HitRegion](Type-miniguilib-presentation-hitregion-452048857.md) — struct
<a id="function-function-miniguilib-presentation-measuretracks-dynamic-measuretracks-dynamic-tracks-int-available-miniguilib-presentation-ml2-886656336"></a>
### measureTracks

```ml2
dynamic measureTracks(dynamic tracks, int available)
```

GridLength supports fixed pixels, Auto desired sizes and weighted Star tracks. Integer remainder is distributed deterministically to Star tracks. Allocate pixel and Auto sizes before dividing the remainder by Star weights. Returns integer track sizes in order or error 7171.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tracks` | `dynamic` | — | Ordered track specifications. |
| `available` | `int` | — | Number of pixels to distribute. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L220)

<a id="function-function-miniguilib-presentation-mix-int-mix-int-first-int-last-int-value-int-total-miniguilib-presentation-ml2-397935020"></a>
### mix

```ml2
int mix(int first, int last, int value, int total)
```

Interpolate the three RGB channels at a given step.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `first` | `int` | — | Initial RGB color. |
| `last` | `int` | — | Final RGB color. |
| `value` | `int` | — | Integer to clamp or interpolation step. |
| `total` | `int` | — | Number of interpolation steps. |


**Returns:** Blended RGB color.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L258)

- [MiniGuiLib.presentation.Rect](Type-miniguilib-presentation-rect-88100970.md) — struct
<a id="function-function-miniguilib-presentation-region-dynamic-region-dynamic-regions-string-id-miniguilib-presentation-ml2-1985057955"></a>
### region

```ml2
dynamic region(dynamic regions, string id)
```

Resolve a child rectangle by ID. Returns the assigned bounds or a zero rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `regions` | `dynamic` | — | Result of arrangeDock. |
| `id` | `string` | — | Stable identifier used for lookup. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L208)

- [MiniGuiLib.presentation.Region](Type-miniguilib-presentation-region-671919408.md) — struct
- [MiniGuiLib.presentation.RibbonCommand](Type-miniguilib-presentation-ribboncommand-1705963117.md) — struct
- [MiniGuiLib.presentation.RibbonGroup](Type-miniguilib-presentation-ribbongroup-1044872951.md) — struct
<a id="function-function-miniguilib-presentation-ribbonhit-string-ribbonhit-dynamic-state-int-width-int-x-int-y-miniguilib-presentation-ml2-710211693"></a>
### ribbonHit

```ml2
string ribbonHit(dynamic state, int width, int x, int y)
```

Resolve pointer input against the current ribbon geometry.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | Ribbon state shared by rendering and hit testing. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |


**Returns:** Action string or an empty string for no hit.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L399)

<a id="function-function-miniguilib-presentation-ribbonregions-dynamic-ribbonregions-dynamic-state-int-width-miniguilib-presentation-ml2-1240515760"></a>
### ribbonRegions

```ml2
dynamic ribbonRegions(dynamic state, int width)
```

Arrange active commands, tabs and overflow targets for the available width. Returns ordered ribbon hit regions.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | Ribbon state shared by rendering and hit testing. |
| `width` | `int` | — | Horizontal extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L315)

- [MiniGuiLib.presentation.RibbonState](Type-miniguilib-presentation-ribbonstate-903908665.md) — struct
- [MiniGuiLib.presentation.RibbonTab](Type-miniguilib-presentation-ribbontab-385840563.md) — struct
<a id="function-function-miniguilib-presentation-tabhit-string-tabhit-dynamic-tabs-int-width-int-x-int-y-int-offset-0-miniguilib-presentation-ml2-216962721"></a>
### tabHit

```ml2
string tabHit(dynamic tabs, int width, int x, int y, int offset = 0)
```

Resolve a document selection or close request.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tabs` | `dynamic` | — | Tab descriptors in display order. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `offset` | `int` | <code>0</code> | Horizontal tab scroll offset. |


**Returns:** Action string or an empty string outside the tabs.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L581)

<a id="function-function-miniguilib-presentation-tabregions-dynamic-tabregions-dynamic-tabs-int-width-int-offset-0-miniguilib-presentation-ml2-1929159002"></a>
### tabRegions

```ml2
dynamic tabRegions(dynamic tabs, int width, int offset = 0)
```

Arrange document tabs and close buttons from a scroll offset. Returns tab hit regions for this width.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tabs` | `dynamic` | — | Tab descriptors in display order. |
| `width` | `int` | — | Horizontal extent in pixels. |
| `offset` | `int` | <code>0</code> | Horizontal tab scroll offset. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/presentation.ml2#L531)

- [MiniGuiLib.presentation.Track](Type-miniguilib-presentation-track-1606088531.md) — struct
