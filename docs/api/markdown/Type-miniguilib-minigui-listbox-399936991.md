# `MiniGuiLib.minigui.ListBox`

[Home](README.md) · [Source file](File-miniguilib-minigui-ml-1319721044.md)

<a id="struct-struct-miniguilib-minigui-listbox-struct-listbox-miniguilib-minigui-ml-2119852507"></a>
## ListBox

```ml
struct ListBox
```

Represents the list box data used by the minigui module.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L4613)

## Members

<a id="static_method-static-method-miniguilib-minigui-listbox-create-static-function-create-app-parent-id-text-x-y-width-height-items-selectedindex-exactheight-false-miniguilib-minigui-ml-970333563"></a>
### create

```ml
static function create(app, parent, id, text, x, y, width, height, items, selectedIndex, exactHeight = false)
```

Create an editable combo box with optional exact height.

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
| `exactHeight` | `dynamic` | <code>false</code> | Retain the requested control height. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L4626)
