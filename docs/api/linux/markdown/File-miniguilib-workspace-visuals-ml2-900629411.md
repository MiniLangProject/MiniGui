# `MiniGuiLib/workspace_visuals.ml2`

[Home](README.md) · [Files](Files.md)

Zoom transforms and hit testing for canvas visuals and overlay adorners.

Package: [`MiniGuiLib.workspace_visuals`](Package-miniguilib-workspace-visuals-1464760045.md)

Reachable from entry: **no**

## Imports

- `presentation.ml2` as `geometry` → [MiniGuiLib/presentation.ml2](File-miniguilib-presentation-ml2-2052715206.md)
- `surface.ml2` as `surface` → [MiniGuiLib/surface.ml2](File-miniguilib-surface-ml2-1836847603.md)

## Declarations

- [MiniGuiLib.workspace_visuals.Adorner](Type-miniguilib-workspace-visuals-adorner-1415740550.md) — struct
<a id="function-function-miniguilib-workspace-visuals-drawadorners-dynamic-drawadorners-dynamic-window-dynamic-view-dynamic-adorners-miniguilib-workspace-visuals-ml2-315211527"></a>
### drawAdorners

```ml2
dynamic drawAdorners(dynamic window, dynamic view, dynamic adorners)
```

Paint transformed overlay fills and borders above the document.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `view` | `dynamic` | — | Translation and zoom used to display the document. |
| `adorners` | `dynamic` | — | Overlay elements in painting order. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/workspace_visuals.ml2#L98)

<a id="function-function-miniguilib-workspace-visuals-fromscreen-dynamic-fromscreen-dynamic-view-int-x-int-y-miniguilib-workspace-visuals-ml2-413179556"></a>
### fromScreen

```ml2
dynamic fromScreen(dynamic view, int x, int y)
```

Invert the viewport translation and zoom. Returns workspace coordinates as a pair.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `view` | `dynamic` | — | Translation and zoom used to display the document. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/workspace_visuals.ml2#L61)

<a id="function-function-miniguilib-workspace-visuals-hit-dynamic-hit-dynamic-view-dynamic-visuals-dynamic-adorners-int-x-int-y-miniguilib-workspace-visuals-ml2-1065027507"></a>
### hit

```ml2
dynamic hit(dynamic view, dynamic visuals, dynamic adorners, int x, int y)
```

Both collections are in paint order. Non-interactive overlays pass through. Search visible adorners and visuals in front-to-back order. Returns the topmost hit or null.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `view` | `dynamic` | — | Translation and zoom used to display the document. |
| `visuals` | `dynamic` | — | Document visuals in painting order. |
| `adorners` | `dynamic` | — | Overlay elements in painting order. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/workspace_visuals.ml2#L75)

<a id="function-function-miniguilib-workspace-visuals-toscreen-dynamic-toscreen-dynamic-view-dynamic-bounds-miniguilib-workspace-visuals-ml2-1912298357"></a>
### toScreen

```ml2
dynamic toScreen(dynamic view, dynamic bounds)
```

Transform workspace bounds into surface coordinates. Returns scaled client rectangle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `view` | `dynamic` | — | Translation and zoom used to display the document. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/workspace_visuals.ml2#L46)

- [MiniGuiLib.workspace_visuals.Viewport](Type-miniguilib-workspace-visuals-viewport-1231910159.md) — struct
- [MiniGuiLib.workspace_visuals.Visual](Type-miniguilib-workspace-visuals-visual-2029481301.md) — struct
