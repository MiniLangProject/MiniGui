# `MiniGuiLib/annotations.ml2`

[Home](README.md) · [Files](Files.md)

Text and image annotations in zoomable workspace coordinates.

Package: [`MiniGuiLib.annotations`](Package-miniguilib-annotations-1177693412.md)

Reachable from entry: **no**

## Imports

- `presentation.ml2` as `geometry` → [MiniGuiLib/presentation.ml2](File-miniguilib-presentation-ml2-2052715206.md)
- `surface.ml2` as `surface` → [MiniGuiLib/surface.ml2](File-miniguilib-surface-ml2-1836847603.md)
- `workspace_visuals.ml2` as `visuals` → [MiniGuiLib/workspace_visuals.ml2](File-miniguilib-workspace-visuals-ml2-900629411.md)

## Declarations

- [MiniGuiLib.annotations.Annotation](Type-miniguilib-annotations-annotation-1743812991.md) — struct
<a id="function-function-miniguilib-annotations-draw-dynamic-draw-dynamic-window-dynamic-view-dynamic-annotation-dynamic-measuretext-null-miniguilib-annotations-ml2-1933656356"></a>
### draw

```ml2
dynamic draw(dynamic window, dynamic view, dynamic annotation, dynamic measureText = null)
```

Paint an annotation background and its text or image blocks.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `view` | `dynamic` | — | Workspace origin and zoom. |
| `annotation` | `dynamic` | — | Annotation model to paint. |
| `measureText` | `dynamic` | <code>null</code> | Callback for measuring styled text. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/annotations.ml2#L80)

<a id="function-function-miniguilib-annotations-drawtextline-dynamic-drawtextline-dynamic-window-dynamic-view-dynamic-line-int-x-int-y-dynamic-measuretext-miniguilib-annotations-ml2-902406208"></a>
### drawTextLine

```ml2
dynamic drawTextLine(dynamic window, dynamic view, dynamic line, int x, int y, dynamic measureText)
```

Position styled runs using measured text advances.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `view` | `dynamic` | — | Workspace origin and zoom. |
| `line` | `dynamic` | — | Ordered text runs and line height. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `measureText` | `dynamic` | — | Callback for measuring styled text. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/annotations.ml2#L58)

- [MiniGuiLib.annotations.ImageBlock](Type-miniguilib-annotations-imageblock-1330762572.md) — struct
- [MiniGuiLib.annotations.TextLine](Type-miniguilib-annotations-textline-1656612111.md) — struct
- [MiniGuiLib.annotations.TextRun](Type-miniguilib-annotations-textrun-287294722.md) — struct
