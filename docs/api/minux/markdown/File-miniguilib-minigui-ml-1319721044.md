# `MiniGuiLib/minigui.ml`

[Home](README.md) · [Files](Files.md)

Native controls, windows, event routing and shared dialogs for MSON applications.

Package: [`MiniGuiLib.minigui`](Package-miniguilib-minigui-960251708.md)

Reachable from entry: **no**

## Imports

- `std/array.ml` as `arrays` → `../MiniLangCompilerML/std/array.ml` — external dependency
- `std/ds/hashmap.ml` as `hashmap` → `../MiniLangCompilerML/std/ds/hashmap.ml` — external dependency
- `std/ds/list.ml` as `list` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency
- `std/math.ml` as `math` → `../MiniLangCompilerML/std/math.ml` — external dependency
- `std/string.ml` as `str` → `../MiniLangCompilerML/std/string.ml` — external dependency
- `std/string_builder.ml` as `sb` → `../MiniLangCompilerML/std/string_builder.ml` — external dependency
- `std/time.ml` as `time` → `../MiniLangCompilerML/std/time.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-minigui-advancedcreate-function-advancedcreate-app-parent-id-kind-text-x-y-width-height-miniguilib-minigui-ml-109142021"></a>
### _advancedCreate

```ml
function _advancedCreate(app, parent, id, kind, text, x, y, width, height)
```

_advancedCreate for the native backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `parent` | `dynamic` | — | parent supplied by the caller. |
| `id` | `dynamic` | — | id supplied by the caller. |
| `kind` | `dynamic` | — | kind supplied by the caller. |
| `text` | `dynamic` | — | text supplied by the caller. |
| `x` | `dynamic` | — | x supplied by the caller. |
| `y` | `dynamic` | — | y supplied by the caller. |
| `width` | `dynamic` | — | width supplied by the caller. |
| `height` | `dynamic` | — | height supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10503)

<a id="function-function-miniguilib-minigui-advanceddraw-function-advanceddraw-control-op-x-y-width-height-color-text-miniguilib-minigui-ml-638736160"></a>
### _advancedDraw

```ml
function _advancedDraw(control, op, x, y, width, height, color, text)
```

_advancedDraw for the native backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `op` | `dynamic` | — | op supplied by the caller. |
| `x` | `dynamic` | — | x supplied by the caller. |
| `y` | `dynamic` | — | y supplied by the caller. |
| `width` | `dynamic` | — | width supplied by the caller. |
| `height` | `dynamic` | — | height supplied by the caller. |
| `color` | `dynamic` | — | color supplied by the caller. |
| `text` | `dynamic` | — | text supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10525)

<a id="function-function-miniguilib-minigui-advancedformat-function-advancedformat-control-start-endindex-color-bold-italic-miniguilib-minigui-ml-456966350"></a>
### _advancedFormat

```ml
function _advancedFormat(control, start, endIndex, color, bold, italic)
```

_advancedFormat for the native backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `start` | `dynamic` | — | start supplied by the caller. |
| `endIndex` | `dynamic` | — | end supplied by the caller. |
| `color` | `dynamic` | — | color supplied by the caller. |
| `bold` | `dynamic` | — | bold supplied by the caller. |
| `italic` | `dynamic` | — | italic supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10537)

<a id="function-function-miniguilib-minigui-advancedproperty-function-advancedproperty-control-key-text-value-miniguilib-minigui-ml-360835394"></a>
### _advancedProperty

```ml
function _advancedProperty(control, key, text, value)
```

_advancedProperty for the native backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | control supplied by the caller. |
| `key` | `dynamic` | — | key supplied by the caller. |
| `text` | `dynamic` | — | text supplied by the caller. |
| `value` | `dynamic` | — | value supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10512)

<a id="function-function-miniguilib-minigui-dialoginputcancel-function-dialoginputcancel-context-event-miniguilib-minigui-ml-1040675573"></a>
### _dialogInputCancel

```ml
function _dialogInputCancel(context, event)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `context` | `dynamic` | — |  |
| `event` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10555)

<a id="function-function-miniguilib-minigui-dialoginputok-function-dialoginputok-context-event-miniguilib-minigui-ml-1619618437"></a>
### _dialogInputOk

```ml
function _dialogInputOk(context, event)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `context` | `dynamic` | — |  |
| `event` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10546)

<a id="function-function-miniguilib-minigui-imagestretchmode-function-imagestretchmode-stretch-miniguilib-minigui-ml-1959170297"></a>
### _imageStretchMode

```ml
function _imageStretchMode(stretch)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `stretch` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10564)

<a id="function-function-miniguilib-minigui-inputnumber-function-inputnumber-text-miniguilib-minigui-ml-1208970727"></a>
### _inputNumber

```ml
function _inputNumber(text)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L68)

<a id="function-function-miniguilib-minigui-insidecontroltree-function-insidecontroltree-control-root-miniguilib-minigui-ml-169467469"></a>
### _insideControlTree

```ml
function _insideControlTree(control, root)
```

Tests the logical parent chain, including tab pages backed by sibling HWNDs.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — |  |
| `root` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L40)

<a id="function-function-miniguilib-minigui-itemcount-function-itemcount-itemstext-miniguilib-minigui-ml-2060651443"></a>
### _itemCount

```ml
function _itemCount(itemsText)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `itemsText` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7917)

<a id="function-function-miniguilib-minigui-itemtextat-function-itemtextat-itemstext-index-miniguilib-minigui-ml-1618130501"></a>
### _itemTextAt

```ml
function _itemTextAt(itemsText, index)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `itemsText` | `dynamic` | — |  |
| `index` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7897)

<a id="function-function-miniguilib-minigui-jointext-function-jointext-items-separator-miniguilib-minigui-ml-190570311"></a>
### _joinText

```ml
function _joinText(items, separator)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `items` | `dynamic` | — |  |
| `separator` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7885)

<a id="function-function-miniguilib-minigui-new-function-new-app-parent-id-kind-text-x-y-width-height-miniguilib-minigui-ml-1447891607"></a>
### _new

```ml
function _new(app, parent, id, kind, text, x, y, width, height)
```

_new for the native backend.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `parent` | `dynamic` | — | parent supplied by the caller. |
| `id` | `dynamic` | — | id supplied by the caller. |
| `kind` | `dynamic` | — | kind supplied by the caller. |
| `text` | `dynamic` | — | text supplied by the caller. |
| `x` | `dynamic` | — | x supplied by the caller. |
| `y` | `dynamic` | — | y supplied by the caller. |
| `width` | `dynamic` | — | width supplied by the caller. |
| `height` | `dynamic` | — | height supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7945)

<a id="function-function-miniguilib-minigui-newpicker-function-newpicker-app-parent-id-kind-text-x-y-width-height-miniguilib-minigui-ml-519202615"></a>
### _newPicker

```ml
function _newPicker(app, parent, id, kind, text, x, y, width, height)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — |  |
| `parent` | `dynamic` | — |  |
| `id` | `dynamic` | — |  |
| `kind` | `dynamic` | — |  |
| `text` | `dynamic` | — |  |
| `x` | `dynamic` | — |  |
| `y` | `dynamic` | — |  |
| `width` | `dynamic` | — |  |
| `height` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9112)

<a id="function-function-miniguilib-minigui-ownscontrol-function-ownscontrol-app-control-miniguilib-minigui-ml-1824886774"></a>
### _ownsControl

```ml
function _ownsControl(app, control)
```

Checks that a control belongs to this application before modifying it.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — |  |
| `control` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L60)

<a id="function-function-miniguilib-minigui-portablebordercolor-function-portablebordercolor-color-miniguilib-minigui-ml-2096174567"></a>
### _portableBorderColor

```ml
function _portableBorderColor(color)
```

Resolves an opaque application border color.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `color` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L99)

<a id="function-function-miniguilib-minigui-portablefontspec-function-portablefontspec-size-weight-miniguilib-minigui-ml-1756111929"></a>
### _portableFontSpec

```ml
function _portableFontSpec(size, weight)
```

Encodes a font's pixel size and numeric weight for the native backends.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `size` | `dynamic` | — |  |
| `weight` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L80)

<a id="function-function-miniguilib-minigui-registernativecontrol-function-registernativecontrol-app-parent-id-kind-handle-text-x-y-width-height-miniguilib-minigui-ml-69478009"></a>
### _registerNativeControl

```ml
function _registerNativeControl(app, parent, id, kind, handle, text, x, y, width, height)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — |  |
| `parent` | `dynamic` | — |  |
| `id` | `dynamic` | — |  |
| `kind` | `dynamic` | — |  |
| `handle` | `dynamic` | — |  |
| `text` | `dynamic` | — |  |
| `x` | `dynamic` | — |  |
| `y` | `dynamic` | — |  |
| `width` | `dynamic` | — |  |
| `height` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7965)

<a id="function-function-miniguilib-minigui-runcustommodal-function-runcustommodal-dialog-onidle-context-initialfocus-miniguilib-minigui-ml-1851600084"></a>
### _runCustomModal

```ml
function _runCustomModal(dialog, onIdle, context, initialFocus)
```

Dispatch input until the custom dialog closes.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dialog` | `dynamic` | — | Custom dialog to operate on. |
| `onIdle` | `dynamic` | — | Optional callback run while no input is pending. |
| `context` | `dynamic` | — | Application state passed to callbacks. |
| `initialFocus` | `dynamic` | — | Control to focus on entry. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10164)

<a id="function-function-miniguilib-minigui-withoutcontrolbindings-function-withoutcontrolbindings-bindings-root-miniguilib-minigui-ml-1801973040"></a>
### _withoutControlBindings

```ml
function _withoutControlBindings(bindings, root)
```

Retains subscriptions outside a removed control tree.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `bindings` | `dynamic` | — |  |
| `root` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L50)

- [MiniGuiLib.minigui.Application](Type-miniguilib-minigui-application-1605122988.md) — struct
- [MiniGuiLib.minigui.ApplicationState](Type-miniguilib-minigui-applicationstate-2092619441.md) — struct
- [MiniGuiLib.minigui.Binding](Type-miniguilib-minigui-binding-1005909067.md) — struct
- [MiniGuiLib.minigui.Button](Type-miniguilib-minigui-button-1520404438.md) — struct
- [MiniGuiLib.minigui.Calendar](Type-miniguilib-minigui-calendar-1740464088.md) — struct
- [MiniGuiLib.minigui.Chart](Type-miniguilib-minigui-chart-586409834.md) — struct
- [MiniGuiLib.minigui.CheckBox](Type-miniguilib-minigui-checkbox-903069219.md) — struct
- [MiniGuiLib.minigui.CodeEditor](Type-miniguilib-minigui-codeeditor-1337733838.md) — struct
- [MiniGuiLib.minigui.ColorPicker](Type-miniguilib-minigui-colorpicker-360522475.md) — struct
- [MiniGuiLib.minigui.ComboBox](Type-miniguilib-minigui-combobox-2072734281.md) — struct
- [MiniGuiLib.minigui.ContextMenu](Type-miniguilib-minigui-contextmenu-115441878.md) — struct
- [MiniGuiLib.minigui.Control](Type-miniguilib-minigui-control-487621723.md) — struct
- [MiniGuiLib.minigui.DataGrid](Type-miniguilib-minigui-datagrid-312471086.md) — struct
- [MiniGuiLib.minigui.DatePicker](Type-miniguilib-minigui-datepicker-2133079376.md) — struct
- [MiniGuiLib.minigui.DateTimePicker](Type-miniguilib-minigui-datetimepicker-50480545.md) — struct
- [MiniGuiLib.minigui.Dialog](Type-miniguilib-minigui-dialog-758938230.md) — struct
- [MiniGuiLib.minigui.DialogWindow](Type-miniguilib-minigui-dialogwindow-1871481418.md) — struct
- [MiniGuiLib.minigui.DrawingCanvas](Type-miniguilib-minigui-drawingcanvas-1632518052.md) — struct
- [MiniGuiLib.minigui.EditableComboBox](Type-miniguilib-minigui-editablecombobox-1293251185.md) — struct
- [MiniGuiLib.minigui.Event](Type-miniguilib-minigui-event-173082466.md) — struct
- [MiniGuiLib.minigui.Events](Type-miniguilib-minigui-events-1317937091.md) — struct
- [MiniGuiLib.minigui.FilePicker](Type-miniguilib-minigui-filepicker-1049747810.md) — struct
- [MiniGuiLib.minigui.FolderPicker](Type-miniguilib-minigui-folderpicker-1673436.md) — struct
- [MiniGuiLib.minigui.GroupBox](Type-miniguilib-minigui-groupbox-375763974.md) — struct
- [MiniGuiLib.minigui.Image](Type-miniguilib-minigui-image-1271556347.md) — struct
- [MiniGuiLib.minigui.Label](Type-miniguilib-minigui-label-1189359004.md) — struct
- [MiniGuiLib.minigui.LinkLabel](Type-miniguilib-minigui-linklabel-829611492.md) — struct
- [MiniGuiLib.minigui.ListBox](Type-miniguilib-minigui-listbox-399936991.md) — struct
- [MiniGuiLib.minigui.ListView](Type-miniguilib-minigui-listview-417190859.md) — struct
- [MiniGuiLib.minigui.MenuBar](Type-miniguilib-minigui-menubar-1972806118.md) — struct
<a id="extern_function-extern-function-miniguilib-minigui-mg-add-extern-function-mg-add-node-as-ptr-row-as-cstr-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-1958130085"></a>
### mg_add

```ml
extern function mg_add(node as ptr, row as cstr) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `row` | `cstr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7626)

<a id="extern_function-extern-function-miniguilib-minigui-mg-alive-extern-function-mg-alive-node-as-ptr-from-libminigui-minux-so-returns-bool-miniguilib-minigui-ml-1818340773"></a>
### mg_alive

```ml
extern function mg_alive(node as ptr) from "libminigui_minux.so" returns bool
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7576)

<a id="extern_function-extern-function-miniguilib-minigui-mg-bounds-extern-function-mg-bounds-node-as-ptr-x-as-double-y-as-double-width-as-double-height-as-double-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-314312173"></a>
### mg_bounds

```ml
extern function mg_bounds(node as ptr, x as double, y as double, width as double, height as double) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `x` | `double` | — |  |
| `y` | `double` | — |  |
| `width` | `double` | — |  |
| `height` | `double` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7594)

<a id="extern_function-extern-function-miniguilib-minigui-mg-cell-extern-function-mg-cell-node-as-ptr-row-as-int-column-as-int-text-as-cstr-set-as-int-from-libminigui-minux-so-returns-cstr-miniguilib-minigui-ml-171706097"></a>
### mg_cell

```ml
extern function mg_cell(node as ptr, row as int, column as int, text as cstr, set as int) from "libminigui_minux.so" returns cstr
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `row` | `int` | — |  |
| `column` | `int` | — |  |
| `text` | `cstr` | — |  |
| `set` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7726)

<a id="extern_function-extern-function-miniguilib-minigui-mg-choose-menu-extern-function-mg-choose-menu-owner-as-ptr-items-as-cstr-from-libminigui-minux-so-returns-int-miniguilib-minigui-ml-2021789155"></a>
### mg_choose_menu

```ml
extern function mg_choose_menu(owner as ptr, items as cstr) from "libminigui_minux.so" returns int
```

Open a popup of encoded command entries and return the selected identifier.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — | Native owner handle. |
| `items` | `cstr` | — | Encoded menu commands. |


**Returns:** Native status or value from mg_choose_menu.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7544)

<a id="extern_function-extern-function-miniguilib-minigui-mg-clear-extern-function-mg-clear-node-as-ptr-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-236794455"></a>
### mg_clear

```ml
extern function mg_clear(node as ptr) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7620)

<a id="extern_function-extern-function-miniguilib-minigui-mg-columns-extern-function-mg-columns-node-as-ptr-columns-as-cstr-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-2092311948"></a>
### mg_columns

```ml
extern function mg_columns(node as ptr, columns as cstr) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `columns` | `cstr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7614)

<a id="extern_function-extern-function-miniguilib-minigui-mg-create-extern-function-mg-create-kind-as-cstr-parent-as-ptr-id-as-int-text-as-cstr-x-as-int-y-as-int-width-as-int-height-as-int-from-libminigui-minux-so-returns-ptr-miniguilib-minigui-ml-543255446"></a>
### mg_create

```ml
extern function mg_create(kind as cstr, parent as ptr, id as int, text as cstr, x as int, y as int, width as int, height as int) from "libminigui_minux.so" returns ptr
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `kind` | `cstr` | — |  |
| `parent` | `ptr` | — |  |
| `id` | `int` | — |  |
| `text` | `cstr` | — |  |
| `x` | `int` | — |  |
| `y` | `int` | — |  |
| `width` | `int` | — |  |
| `height` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7570)

<a id="extern_function-extern-function-miniguilib-minigui-mg-destroy-extern-function-mg-destroy-node-as-ptr-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-1471102609"></a>
### mg_destroy

```ml
extern function mg_destroy(node as ptr) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7588)

<a id="extern_function-extern-function-miniguilib-minigui-mg-dialog-extern-function-mg-dialog-parent-as-ptr-kind-as-int-title-as-cstr-text-as-cstr-from-libminigui-minux-so-returns-cstr-miniguilib-minigui-ml-439864525"></a>
### mg_dialog

```ml
extern function mg_dialog(parent as ptr, kind as int, title as cstr, text as cstr) from "libminigui_minux.so" returns cstr
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `parent` | `ptr` | — |  |
| `kind` | `int` | — |  |
| `title` | `cstr` | — |  |
| `text` | `cstr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7682)

<a id="extern_function-extern-function-miniguilib-minigui-mg-draw-extern-function-mg-draw-node-as-ptr-op-as-int-x-as-double-y-as-double-width-as-double-height-as-double-color-as-cstr-text-as-cstr-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-935285101"></a>
### mg_draw

```ml
extern function mg_draw(node as ptr, op as int, x as double, y as double, width as double, height as double, color as cstr, text as cstr) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `op` | `int` | — |  |
| `x` | `double` | — |  |
| `y` | `double` | — |  |
| `width` | `double` | — |  |
| `height` | `double` | — |  |
| `color` | `cstr` | — |  |
| `text` | `cstr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7658)

<a id="extern_function-extern-function-miniguilib-minigui-mg-event-extern-function-mg-event-field-as-int-from-libminigui-minux-so-returns-int-miniguilib-minigui-ml-312362695"></a>
### mg_event

```ml
extern function mg_event(field as int) from "libminigui_minux.so" returns int
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `field` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7670)

<a id="extern_function-extern-function-miniguilib-minigui-mg-event-text-extern-function-mg-event-text-from-libminigui-minux-so-returns-cstr-miniguilib-minigui-ml-615009505"></a>
### mg_event_text

```ml
extern function mg_event_text() from "libminigui_minux.so" returns cstr
```


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7676)

<a id="extern_function-extern-function-miniguilib-minigui-mg-file-dialog-extern-function-mg-file-dialog-parent-as-ptr-save-as-int-title-as-cstr-filter-as-cstr-initialpath-as-cstr-extension-as-cstr-from-libminigui-minux-so-returns-cstr-miniguilib-minigui-ml-1106938623"></a>
### mg_file_dialog

```ml
extern function mg_file_dialog(parent as ptr, save as int, title as cstr, filter as cstr, initialPath as cstr, extension as cstr) from "libminigui_minux.so" returns cstr
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `parent` | `ptr` | — |  |
| `save` | `int` | — |  |
| `title` | `cstr` | — |  |
| `filter` | `cstr` | — |  |
| `initialPath` | `cstr` | — |  |
| `extension` | `cstr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7688)

<a id="extern_function-extern-function-miniguilib-minigui-mg-format-extern-function-mg-format-node-as-ptr-start-as-int-endindex-as-int-color-as-cstr-bold-as-int-italic-as-int-from-libminigui-minux-so-returns-int-miniguilib-minigui-ml-492872555"></a>
### mg_format

```ml
extern function mg_format(node as ptr, start as int, endIndex as int, color as cstr, bold as int, italic as int) from "libminigui_minux.so" returns int
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `start` | `int` | — |  |
| `endIndex` | `int` | — |  |
| `color` | `cstr` | — |  |
| `bold` | `int` | — |  |
| `italic` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7720)

<a id="extern_function-extern-function-miniguilib-minigui-mg-get-text-extern-function-mg-get-text-node-as-ptr-from-libminigui-minux-so-returns-cstr-miniguilib-minigui-ml-839904549"></a>
### mg_get_text

```ml
extern function mg_get_text(node as ptr) from "libminigui_minux.so" returns cstr
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7606)

<a id="extern_function-extern-function-miniguilib-minigui-mg-init-extern-function-mg-init-from-libminigui-minux-so-returns-int-miniguilib-minigui-ml-1898620780"></a>
### mg_init

```ml
extern function mg_init() from "libminigui_minux.so" returns int
```

Native GTK callbacks enqueue events; MiniLang drains them on its UI thread.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7564)

<a id="extern_function-extern-function-miniguilib-minigui-mg-message-extern-function-mg-message-owner-as-ptr-title-as-cstr-message-as-cstr-buttons-as-cstr-icon-as-cstr-from-libminigui-minux-so-returns-int-miniguilib-minigui-ml-140365992"></a>
### mg_message

```ml
extern function mg_message(owner as ptr, title as cstr, message as cstr, buttons as cstr, icon as cstr) from "libminigui_minux.so" returns int
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — |  |
| `title` | `cstr` | — |  |
| `message` | `cstr` | — |  |
| `buttons` | `cstr` | — |  |
| `icon` | `cstr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7533)

<a id="extern_function-extern-function-miniguilib-minigui-mg-modal-extern-function-mg-modal-window-as-ptr-owner-as-ptr-enabled-as-int-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-1311130112"></a>
### mg_modal

```ml
extern function mg_modal(window as ptr, owner as ptr, enabled as int) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — |  |
| `owner` | `ptr` | — |  |
| `enabled` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7539)

<a id="extern_function-extern-function-miniguilib-minigui-mg-poll-extern-function-mg-poll-wait-as-int-from-libminigui-minux-so-returns-int-miniguilib-minigui-ml-1142312724"></a>
### mg_poll

```ml
extern function mg_poll(wait as int) from "libminigui_minux.so" returns int
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `wait` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7664)

<a id="extern_function-extern-function-miniguilib-minigui-mg-property-extern-function-mg-property-node-as-ptr-key-as-cstr-text-as-cstr-value-as-int-from-libminigui-minux-so-returns-int-miniguilib-minigui-ml-364577320"></a>
### mg_property

```ml
extern function mg_property(node as ptr, key as cstr, text as cstr, value as int) from "libminigui_minux.so" returns int
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `key` | `cstr` | — |  |
| `text` | `cstr` | — |  |
| `value` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7652)

<a id="extern_function-extern-function-miniguilib-minigui-mg-range-extern-function-mg-range-node-as-ptr-minimum-as-int-maximum-as-int-step-as-int-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-164872866"></a>
### mg_range

```ml
extern function mg_range(node as ptr, minimum as int, maximum as int, step as int) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `minimum` | `int` | — |  |
| `maximum` | `int` | — |  |
| `step` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7646)

<a id="extern_function-extern-function-miniguilib-minigui-mg-selection-extern-function-mg-selection-node-as-ptr-value-as-int-set-as-int-from-libminigui-minux-so-returns-int-miniguilib-minigui-ml-608760305"></a>
### mg_selection

```ml
extern function mg_selection(node as ptr, value as int, set as int) from "libminigui_minux.so" returns int
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `value` | `int` | — |  |
| `set` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7634)

<a id="extern_function-extern-function-miniguilib-minigui-mg-show-extern-function-mg-show-node-as-ptr-visible-as-int-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-33986914"></a>
### mg_show

```ml
extern function mg_show(node as ptr, visible as int) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `visible` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7582)

<a id="extern_function-extern-function-miniguilib-minigui-mg-shutdown-extern-function-mg-shutdown-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-433113011"></a>
### mg_shutdown

```ml
extern function mg_shutdown() from "libminigui_minux.so" returns void
```


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7694)

<a id="extern_function-extern-function-miniguilib-minigui-mg-text-extern-function-mg-text-node-as-ptr-text-as-cstr-from-libminigui-minux-so-returns-void-miniguilib-minigui-ml-1454044110"></a>
### mg_text

```ml
extern function mg_text(node as ptr, text as cstr) from "libminigui_minux.so" returns void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `text` | `cstr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7600)

<a id="extern_function-extern-function-miniguilib-minigui-mg-value-extern-function-mg-value-node-as-ptr-value-as-int-set-as-int-from-libminigui-minux-so-returns-int-miniguilib-minigui-ml-151944175"></a>
### mg_value

```ml
extern function mg_value(node as ptr, value as int, set as int) from "libminigui_minux.so" returns int
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `ptr` | — |  |
| `value` | `int` | — |  |
| `set` | `int` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7640)

- [MiniGuiLib.minigui.NativeControl](Type-miniguilib-minigui-nativecontrol-249550938.md) — struct
- [MiniGuiLib.minigui.NumberBox](Type-miniguilib-minigui-numberbox-1673605572.md) — struct
- [MiniGuiLib.minigui.Panel](Type-miniguilib-minigui-panel-1796001828.md) — struct
- [MiniGuiLib.minigui.PasswordBox](Type-miniguilib-minigui-passwordbox-1578552828.md) — struct
- [MiniGuiLib.minigui.ProgressBar](Type-miniguilib-minigui-progressbar-2050757430.md) — struct
- [MiniGuiLib.minigui.PropertyGrid](Type-miniguilib-minigui-propertygrid-137288887.md) — struct
- [MiniGuiLib.minigui.RadioButton](Type-miniguilib-minigui-radiobutton-2120866377.md) — struct
- [MiniGuiLib.minigui.RichTextBox](Type-miniguilib-minigui-richtextbox-1511588.md) — struct
- [MiniGuiLib.minigui.ScrollBar](Type-miniguilib-minigui-scrollbar-1767258424.md) — struct
- [MiniGuiLib.minigui.ScrollViewer](Type-miniguilib-minigui-scrollviewer-1330694613.md) — struct
- [MiniGuiLib.minigui.SearchBox](Type-miniguilib-minigui-searchbox-189843555.md) — struct
- [MiniGuiLib.minigui.Separator](Type-miniguilib-minigui-separator-1724365817.md) — struct
- [MiniGuiLib.minigui.Slider](Type-miniguilib-minigui-slider-1448461179.md) — struct
- [MiniGuiLib.minigui.SpinBox](Type-miniguilib-minigui-spinbox-73951299.md) — struct
- [MiniGuiLib.minigui.Splitter](Type-miniguilib-minigui-splitter-693560105.md) — struct
- [MiniGuiLib.minigui.StatusBar](Type-miniguilib-minigui-statusbar-969880253.md) — struct
- [MiniGuiLib.minigui.TabControl](Type-miniguilib-minigui-tabcontrol-1354852254.md) — struct
- [MiniGuiLib.minigui.TextArea](Type-miniguilib-minigui-textarea-1993982468.md) — struct
- [MiniGuiLib.minigui.TextBox](Type-miniguilib-minigui-textbox-245475314.md) — struct
- [MiniGuiLib.minigui.TimePicker](Type-miniguilib-minigui-timepicker-1929323797.md) — struct
- [MiniGuiLib.minigui.ToggleSwitch](Type-miniguilib-minigui-toggleswitch-1594220486.md) — struct
- [MiniGuiLib.minigui.ToolBar](Type-miniguilib-minigui-toolbar-853395957.md) — struct
- [MiniGuiLib.minigui.TrayIcon](Type-miniguilib-minigui-trayicon-674147511.md) — struct
- [MiniGuiLib.minigui.TreeView](Type-miniguilib-minigui-treeview-42567539.md) — struct
- [MiniGuiLib.minigui.WebView](Type-miniguilib-minigui-webview-1864129617.md) — struct
- [MiniGuiLib.minigui.Window](Type-miniguilib-minigui-window-1943367786.md) — struct
