# `MiniGuiLib.minigui.ComboBox`

[Home](README.md) · [Source file](File-miniguilib-minigui-ml-1319721044.md)

<a id="struct-struct-miniguilib-minigui-combobox-struct-combobox-miniguilib-minigui-ml-1691068891"></a>
## ComboBox

```ml
struct ComboBox
```

Represents the combo box data used by the minigui module.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L4547)

## Members

<a id="static_method-static-method-miniguilib-minigui-combobox-create-static-function-create-app-parent-id-text-x-y-width-height-items-selectedindex-palette-void-miniguilib-minigui-ml-391044677"></a>
### create

```ml
static function create(app, parent, id, text, x, y, width, height, items, selectedIndex, palette = void)
```

Create a drop-down list with an optional owner-drawn palette.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Owning MiniGui application. |
| `parent` | `dynamic` | — | Parent node or host window. |
| `id` | `dynamic` | — | Stable identifier used for lookup. |
| `text` | `dynamic` | — | Source text or initial control label. |
| `x` | `dynamic` | — | Horizontal client coordinate in pixels. |
| `y` | `dynamic` | — | Vertical client coordinate in pixels. |
| `width` | `dynamic` | — | Horizontal extent in pixels. |
| `height` | `dynamic` | — | Vertical extent in pixels. |
| `items` | `dynamic` | — | Menu records or display strings in declaration order. |
| `selectedIndex` | `dynamic` | — | Zero-based initial selection or -1 for no selection. |
| `palette` | `dynamic` | <code>void</code> | Optional custom colors for the drop-down list. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L4560)
