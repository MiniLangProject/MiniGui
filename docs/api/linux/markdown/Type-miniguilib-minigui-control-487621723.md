# `MiniGuiLib.minigui.Control`

[Home](README.md) · [Source file](File-miniguilib-minigui-ml-1319721044.md)

<a id="struct-struct-miniguilib-minigui-control-struct-control-miniguilib-minigui-ml-1814320675"></a>
## Control

```ml
struct Control
```

Native Control operations.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9267)

## Members

<a id="static_method-static-method-miniguilib-minigui-control-movecurrent-static-function-movecurrent-control-x-y-width-height-miniguilib-minigui-ml-2108125878"></a>
### _moveCurrent

```ml
static function _moveCurrent(control, x, y, width, height)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — |  |
| `x` | `dynamic` | — |  |
| `y` | `dynamic` | — |  |
| `width` | `dynamic` | — |  |
| `height` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9736)

<a id="static_method-static-method-miniguilib-minigui-control-resizechildren-static-function-resizechildren-app-parent-miniguilib-minigui-ml-271315916"></a>
### _resizeChildren

```ml
static function _resizeChildren(app, parent)
```

_resizeChildren for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `parent` | `dynamic` | — | parent supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9774)

<a id="static_method-static-method-miniguilib-minigui-control-additem-static-function-additem-control-text-miniguilib-minigui-ml-436639455"></a>
### addItem

```ml
static function addItem(control, text)
```

addItem for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `text` | `dynamic` | — | text supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9582)

<a id="static_method-static-method-miniguilib-minigui-control-addtreeviewitem-static-function-addtreeviewitem-control-text-miniguilib-minigui-ml-1256155943"></a>
### addTreeViewItem

```ml
static function addTreeViewItem(control, text)
```

Adds a top-level tree item and returns its handle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Tree view that owns the item. |
| `text` | `dynamic` | — | Item label. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9597)

<a id="static_method-static-method-miniguilib-minigui-control-addtreeviewitemwithparent-static-function-addtreeviewitemwithparent-control-text-parentitem-miniguilib-minigui-ml-1530336686"></a>
### addTreeViewItemWithParent

```ml
static function addTreeViewItemWithParent(control, text, parentItem)
```

Adds a tree item under an existing item and returns its handle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Tree view that owns the items. |
| `text` | `dynamic` | — | Item label. |
| `parentItem` | `dynamic` | — | Handle of the parent item or zero for a root. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9605)

<a id="static_method-static-method-miniguilib-minigui-control-clearitems-static-function-clearitems-control-miniguilib-minigui-ml-1975727740"></a>
### clearItems

```ml
static function clearItems(control)
```

clearItems for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9621)

<a id="static_method-static-method-miniguilib-minigui-control-destroytree-static-function-destroytree-app-root-miniguilib-minigui-ml-1410188788"></a>
### destroyTree

```ml
static function destroyTree(app, root)
```

Remove a native child subtree and its event subscriptions.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Owning MiniGui application. |
| `root` | `dynamic` | — | Root of the subtree to remove. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9271)

<a id="static_method-static-method-miniguilib-minigui-control-findbyid-static-function-findbyid-app-id-miniguilib-minigui-ml-895897225"></a>
### findById

```ml
static function findById(app, id)
```

Finds the first control with an application-level ID.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application that owns the control. |
| `id` | `dynamic` | — | Application-level ID to find. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9704)

<a id="static_method-static-method-miniguilib-minigui-control-focus-static-function-focus-control-miniguilib-minigui-ml-1853982098"></a>
### focus

```ml
static function focus(control)
```

Moves keyboard focus to a native control.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9924)

<a id="static_method-static-method-miniguilib-minigui-control-getcelltext-static-function-getcelltext-control-row-column-miniguilib-minigui-ml-1566890508"></a>
### getCellText

```ml
static function getCellText(control, row, column)
```

getCellText for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `row` | `dynamic` | — | row supplied by the caller. |
| `column` | `dynamic` | — | column supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9660)

<a id="static_method-static-method-miniguilib-minigui-control-getchecked-static-function-getchecked-control-miniguilib-minigui-ml-1297341492"></a>
### getChecked

```ml
static function getChecked(control)
```

getChecked for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9438)

<a id="static_method-static-method-miniguilib-minigui-control-getscrollvalue-static-function-getscrollvalue-control-miniguilib-minigui-ml-533761282"></a>
### getScrollValue

```ml
static function getScrollValue(control)
```

Reads the current scroll position.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Native range or scroll control. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9506)

<a id="static_method-static-method-miniguilib-minigui-control-getselectedindex-static-function-getselectedindex-control-miniguilib-minigui-ml-1755985608"></a>
### getSelectedIndex

```ml
static function getSelectedIndex(control)
```

getSelectedIndex for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9641)

<a id="static_method-static-method-miniguilib-minigui-control-getselectedtext-static-function-getselectedtext-control-miniguilib-minigui-ml-240685330"></a>
### getSelectedText

```ml
static function getSelectedText(control)
```

getSelectedText for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9647)

<a id="static_method-static-method-miniguilib-minigui-control-gettext-static-function-gettext-control-miniguilib-minigui-ml-2101156482"></a>
### getText

```ml
static function getText(control)
```

getText for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9331)

<a id="static_method-static-method-miniguilib-minigui-control-getvalue-static-function-getvalue-control-miniguilib-minigui-ml-1058234584"></a>
### getValue

```ml
static function getValue(control)
```

getValue for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9459)

<a id="static_method-static-method-miniguilib-minigui-control-ischecked-static-function-ischecked-control-miniguilib-minigui-ml-1875340054"></a>
### isChecked

```ml
static function isChecked(control)
```

Reads the native checkbox state.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9931)

<a id="static_method-static-method-miniguilib-minigui-control-iseditable-static-function-iseditable-control-miniguilib-minigui-ml-535417514"></a>
### isEditable

```ml
static function isEditable(control)
```

Returns whether native cell editing is enabled.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Data grid to inspect. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9377)

<a id="static_method-static-method-miniguilib-minigui-control-reflowchildren-static-function-reflowchildren-app-parent-miniguilib-minigui-ml-1412123452"></a>
### reflowChildren

```ml
static function reflowChildren(app, parent)
```

Reapply stored layout rules to descendants of a resized container.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Owning MiniGui application. |
| `parent` | `dynamic` | — | Parent node or host window. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9767)

<a id="static_method-static-method-miniguilib-minigui-control-scrollviewerto-static-function-scrollviewerto-app-scrollviewer-value-miniguilib-minigui-ml-1667990916"></a>
### scrollViewerTo

```ml
static function scrollViewerTo(app, scrollViewer, value)
```

Scrolls vertically when enabled, or horizontally when only that axis is enabled.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application that owns the scroll viewer. |
| `scrollViewer` | `dynamic` | — | Native scroll viewer. |
| `value` | `dynamic` | — | Requested position. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9524)

<a id="static_method-static-method-miniguilib-minigui-control-setbackground-static-function-setbackground-control-color-miniguilib-minigui-ml-1836358903"></a>
### setBackground

```ml
static function setBackground(control, color)
```

setBackground for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `color` | `dynamic` | — | color supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9863)

<a id="static_method-static-method-miniguilib-minigui-control-setborder-static-function-setborder-control-color-width-miniguilib-minigui-ml-887880001"></a>
### setBorder

```ml
static function setBorder(control, color, width)
```

setBorder for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `color` | `dynamic` | — | color supplied by the caller. |
| `width` | `dynamic` | — | width supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9882)

<a id="static_method-static-method-miniguilib-minigui-control-setbounds-static-function-setbounds-control-x-y-width-height-miniguilib-minigui-ml-1835310032"></a>
### setBounds

```ml
static function setBounds(control, x, y, width, height)
```

setBounds for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `x` | `dynamic` | — | x supplied by the caller. |
| `y` | `dynamic` | — | y supplied by the caller. |
| `width` | `dynamic` | — | width supplied by the caller. |
| `height` | `dynamic` | — | height supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9680)

<a id="static_method-static-method-miniguilib-minigui-control-setbuttonpalette-static-function-setbuttonpalette-control-colors-miniguilib-minigui-ml-1357119932"></a>
### setButtonPalette

```ml
static function setButtonPalette(control, colors)
```

Assign the button's nine normal, hover, pressed and disabled colors.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `colors` | `dynamic` | — | Page, normal, hover, pressed, border, foreground, disabled background, disabled border and disabled foreground. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9821)

<a id="static_method-static-method-miniguilib-minigui-control-setcelltext-static-function-setcelltext-control-row-column-value-miniguilib-minigui-ml-1778153831"></a>
### setCellText

```ml
static function setCellText(control, row, column, value)
```

setCellText for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `row` | `dynamic` | — | row supplied by the caller. |
| `column` | `dynamic` | — | column supplied by the caller. |
| `value` | `dynamic` | — | value supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9669)

<a id="static_method-static-method-miniguilib-minigui-control-setchecked-static-function-setchecked-control-checked-miniguilib-minigui-ml-1737039223"></a>
### setChecked

```ml
static function setChecked(control, checked)
```

setChecked for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `checked` | `dynamic` | — | checked supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9429)

<a id="static_method-static-method-miniguilib-minigui-control-setcolumns-static-function-setcolumns-control-columns-miniguilib-minigui-ml-1613073181"></a>
### setColumns

```ml
static function setColumns(control, columns)
```

setColumns for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `columns` | `dynamic` | — | columns supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9545)

<a id="static_method-static-method-miniguilib-minigui-control-setcolumnwidth-static-function-setcolumnwidth-control-column-width-miniguilib-minigui-ml-461085764"></a>
### setColumnWidth

```ml
static function setColumnWidth(control, column, width)
```

Sets a native table column width.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `column` | `dynamic` | — | column supplied by the caller. |
| `width` | `dynamic` | — | width supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9907)

<a id="static_method-static-method-miniguilib-minigui-control-setcolumnwidths-static-function-setcolumnwidths-control-widths-miniguilib-minigui-ml-128633677"></a>
### setColumnWidths

```ml
static function setColumnWidths(control, widths)
```

Applies widths to successive table columns.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `widths` | `dynamic` | — | widths supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9914)

<a id="static_method-static-method-miniguilib-minigui-control-seteditable-static-function-seteditable-control-editable-miniguilib-minigui-ml-1111949810"></a>
### setEditable

```ml
static function setEditable(control, editable)
```

setEditable for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `editable` | `dynamic` | — | editable supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9369)

<a id="static_method-static-method-miniguilib-minigui-control-setenabled-static-function-setenabled-control-enabled-miniguilib-minigui-ml-140519927"></a>
### setEnabled

```ml
static function setEnabled(control, enabled)
```

setEnabled for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `enabled` | `dynamic` | — | enabled supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9349)

<a id="static_method-static-method-miniguilib-minigui-control-setfont-static-function-setfont-control-family-size-weight-miniguilib-minigui-ml-1721283901"></a>
### setFont

```ml
static function setFont(control, family, size, weight)
```

setFont for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `family` | `dynamic` | — | family supplied by the caller. |
| `size` | `dynamic` | — | size supplied by the caller. |
| `weight` | `dynamic` | — | weight supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9873)

<a id="static_method-static-method-miniguilib-minigui-control-setforeground-static-function-setforeground-control-color-miniguilib-minigui-ml-1020013207"></a>
### setForeground

```ml
static function setForeground(control, color)
```

Apply a foreground color to the native control.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `color` | `dynamic` | — | RGB color expressed as a hex string. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9855)

<a id="static_method-static-method-miniguilib-minigui-control-setimagesource-static-function-setimagesource-control-source-miniguilib-minigui-ml-2080240489"></a>
### setImageSource

```ml
static function setImageSource(control, source)
```

setImageSource for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `source` | `dynamic` | — | source supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9399)

<a id="static_method-static-method-miniguilib-minigui-control-setitems-static-function-setitems-control-items-miniguilib-minigui-ml-1155598642"></a>
### setItems

```ml
static function setItems(control, items)
```

setItems for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `items` | `dynamic` | — | items supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9562)

<a id="static_method-static-method-miniguilib-minigui-control-setlayout-static-function-setlayout-control-mode-anchor-minwidth-minheight-maxwidth-maxheight-miniguilib-minigui-ml-141219450"></a>
### setLayout

```ml
static function setLayout(control, mode, anchor, minWidth, minHeight, maxWidth, maxHeight)
```

setLayout for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `mode` | `dynamic` | — | mode supplied by the caller. |
| `anchor` | `dynamic` | — | anchor supplied by the caller. |
| `minWidth` | `dynamic` | — | minWidth supplied by the caller. |
| `minHeight` | `dynamic` | — | minHeight supplied by the caller. |
| `maxWidth` | `dynamic` | — | maxWidth supplied by the caller. |
| `maxHeight` | `dynamic` | — | maxHeight supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9758)

<a id="static_method-static-method-miniguilib-minigui-control-setmaxlength-static-function-setmaxlength-control-maxlength-miniguilib-minigui-ml-2015921332"></a>
### setMaxLength

```ml
static function setMaxLength(control, maxLength)
```

setMaxLength for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `maxLength` | `dynamic` | — | maxLength supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9422)

<a id="static_method-static-method-miniguilib-minigui-control-setplaceholder-static-function-setplaceholder-control-text-miniguilib-minigui-ml-54201713"></a>
### setPlaceholder

```ml
static function setPlaceholder(control, text)
```

setPlaceholder for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `text` | `dynamic` | — | text supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9392)

<a id="static_method-static-method-miniguilib-minigui-control-setposition-static-function-setposition-control-x-y-miniguilib-minigui-ml-885587583"></a>
### setPosition

```ml
static function setPosition(control, x, y)
```

Updates a control's position.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Control to move. |
| `x` | `dynamic` | — | New horizontal position. |
| `y` | `dynamic` | — | New vertical position. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9716)

<a id="static_method-static-method-miniguilib-minigui-control-setrange-static-function-setrange-control-minimum-maximum-miniguilib-minigui-ml-2123205638"></a>
### setRange

```ml
static function setRange(control, minimum, maximum)
```

setRange for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `minimum` | `dynamic` | — | minimum supplied by the caller. |
| `maximum` | `dynamic` | — | maximum supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9472)

<a id="static_method-static-method-miniguilib-minigui-control-setreadonly-static-function-setreadonly-control-readonly-miniguilib-minigui-ml-904919164"></a>
### setReadOnly

```ml
static function setReadOnly(control, readOnly)
```

setReadOnly for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `readOnly` | `dynamic` | — | readOnly supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9360)

<a id="static_method-static-method-miniguilib-minigui-control-setscrollrange-static-function-setscrollrange-control-minimum-maximum-miniguilib-minigui-ml-388111760"></a>
### setScrollRange

```ml
static function setScrollRange(control, minimum, maximum)
```

Sets the bounds of a scrollbar or slider.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Native scrollbar or slider. |
| `minimum` | `dynamic` | — | Lower limit of the value. |
| `maximum` | `dynamic` | — | Upper limit of the value. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9498)

<a id="static_method-static-method-miniguilib-minigui-control-setscrollsteps-static-function-setscrollsteps-control-smallstep-largestep-miniguilib-minigui-ml-655846264"></a>
### setScrollSteps

```ml
static function setScrollSteps(control, smallStep, largeStep)
```

Sets keyboard and page increments for a range control.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `smallStep` | `dynamic` | — | smallStep supplied by the caller. |
| `largeStep` | `dynamic` | — | largeStep supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9938)

<a id="static_method-static-method-miniguilib-minigui-control-setscrollvalue-static-function-setscrollvalue-control-value-miniguilib-minigui-ml-829160053"></a>
### setScrollValue

```ml
static function setScrollValue(control, value)
```

Sets the scroll position without sending an input event.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Native scrollbar, slider, or scroll viewer. |
| `value` | `dynamic` | — | Requested position. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9514)

<a id="static_method-static-method-miniguilib-minigui-control-setselectedindex-static-function-setselectedindex-control-index-miniguilib-minigui-ml-1357404376"></a>
### setSelectedIndex

```ml
static function setSelectedIndex(control, index)
```

setSelectedIndex for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `index` | `dynamic` | — | index supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9631)

<a id="static_method-static-method-miniguilib-minigui-control-setsize-static-function-setsize-control-width-height-miniguilib-minigui-ml-1259784487"></a>
### setSize

```ml
static function setSize(control, width, height)
```

Updates a control's size.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Control to resize. |
| `width` | `dynamic` | — | New width. |
| `height` | `dynamic` | — | New height. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9730)

<a id="static_method-static-method-miniguilib-minigui-control-setsource-static-function-setsource-control-source-miniguilib-minigui-ml-1786247141"></a>
### setSource

```ml
static function setSource(control, source)
```

setSource for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `source` | `dynamic` | — | source supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9406)

<a id="static_method-static-method-miniguilib-minigui-control-setstep-static-function-setstep-control-step-miniguilib-minigui-ml-1255615328"></a>
### setStep

```ml
static function setStep(control, step)
```

setStep for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `step` | `dynamic` | — | step supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9533)

<a id="static_method-static-method-miniguilib-minigui-control-settabindex-static-function-settabindex-control-tabindex-miniguilib-minigui-ml-1519533725"></a>
### setTabIndex

```ml
static function setTabIndex(control, tabIndex)
```

Orders keyboard focus among sibling controls.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `tabIndex` | `dynamic` | — | tabIndex supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9899)

<a id="static_method-static-method-miniguilib-minigui-control-settext-static-function-settext-control-text-miniguilib-minigui-ml-113968263"></a>
### setText

```ml
static function setText(control, text)
```

setText for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `text` | `dynamic` | — | text supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9308)

<a id="static_method-static-method-miniguilib-minigui-control-settextwrap-static-function-settextwrap-control-wrapped-miniguilib-minigui-ml-66839117"></a>
### setTextWrap

```ml
static function setTextWrap(control, wrapped)
```

Toggle word wrapping for a label.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `wrapped` | `dynamic` | — | Enable multiline label wrapping. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9841)

<a id="static_method-static-method-miniguilib-minigui-control-settooltip-static-function-settooltip-control-text-miniguilib-minigui-ml-1453905537"></a>
### setTooltip

```ml
static function setTooltip(control, text)
```

setTooltip for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `text` | `dynamic` | — | text supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9385)

<a id="static_method-static-method-miniguilib-minigui-control-settreeitems-static-function-settreeitems-control-items-miniguilib-minigui-ml-676872302"></a>
### setTreeItems

```ml
static function setTreeItems(control, items)
```

Replaces a tree's items using two spaces per indentation level.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Tree view to update. |
| `items` | `dynamic` | — | Ordered item labels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9613)

<a id="static_method-static-method-miniguilib-minigui-control-seturl-static-function-seturl-control-url-miniguilib-minigui-ml-715902199"></a>
### setUrl

```ml
static function setUrl(control, url)
```

setUrl for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `url` | `dynamic` | — | url supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9413)

<a id="static_method-static-method-miniguilib-minigui-control-setvalue-static-function-setvalue-control-value-miniguilib-minigui-ml-1798949747"></a>
### setValue

```ml
static function setValue(control, value)
```

setValue for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `value` | `dynamic` | — | value supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9445)

<a id="static_method-static-method-miniguilib-minigui-control-setvaluerange-static-function-setvaluerange-control-minimum-maximum-miniguilib-minigui-ml-1233204440"></a>
### setValueRange

```ml
static function setValueRange(control, minimum, maximum)
```

Sets the limits for a numeric or range control.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Native control to update. |
| `minimum` | `dynamic` | — | Lower limit of the value. |
| `maximum` | `dynamic` | — | Upper limit of the value. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9490)

<a id="static_method-static-method-miniguilib-minigui-control-setvisible-static-function-setvisible-control-visible-miniguilib-minigui-ml-1846519804"></a>
### setVisible

```ml
static function setVisible(control, visible)
```

setVisible for the Control backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `visible` | `dynamic` | — | visible supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9338)
