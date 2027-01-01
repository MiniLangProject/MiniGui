# `MiniGuiLib.minigui.Dialog`

[Home](README.md) · [Source file](File-miniguilib-minigui-ml-1319721044.md)

<a id="struct-struct-miniguilib-minigui-dialog-struct-dialog-miniguilib-minigui-ml-624450207"></a>
## Dialog

```ml
struct Dialog
```

Message boxes, file prompts, context menus and custom modal windows.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L2897)

## Members

<a id="static_method-static-method-miniguilib-minigui-dialog-buttonflags-static-function-buttonflags-buttons-miniguilib-minigui-ml-1185885913"></a>
### _buttonFlags

```ml
static function _buttonFlags(buttons)
```

Performs the _buttonFlags operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `buttons` | `dynamic` | — | buttons value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L2930)

<a id="static_method-static-method-miniguilib-minigui-dialog-colorfromhex-static-function-colorfromhex-text-miniguilib-minigui-ml-845117327"></a>
### _colorFromHex

```ml
static function _colorFromHex(text)
```

Performs the _colorFromHex operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `dynamic` | — | Text consumed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3083)

<a id="static_method-static-method-miniguilib-minigui-dialog-colortohex-static-function-colortohex-color-miniguilib-minigui-ml-78817243"></a>
### _colorToHex

```ml
static function _colorToHex(color)
```

Performs the _colorToHex operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `color` | `dynamic` | — | color value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3093)

<a id="static_method-static-method-miniguilib-minigui-dialog-filedialog-static-function-filedialog-app-title-filter-savedialog-miniguilib-minigui-ml-1045818614"></a>
### _fileDialog

```ml
static function _fileDialog(app, title, filter, saveDialog)
```

Performs the _fileDialog operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `filter` | `dynamic` | — | filter value consumed by this operation. |
| `saveDialog` | `dynamic` | — | saveDialog value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3005)

<a id="static_method-static-method-miniguilib-minigui-dialog-filterbytes-static-function-filterbytes-filter-miniguilib-minigui-ml-88419072"></a>
### _filterBytes

```ml
static function _filterBytes(filter)
```

Performs the _filterBytes operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `filter` | `dynamic` | — | filter value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L2986)

<a id="static_method-static-method-miniguilib-minigui-dialog-hexbyte-static-function-hexbyte-value-miniguilib-minigui-ml-1659154677"></a>
### _hexByte

```ml
static function _hexByte(value)
```

Performs the _hexByte operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3065)

<a id="static_method-static-method-miniguilib-minigui-dialog-hexdigit-static-function-hexdigit-value-miniguilib-minigui-ml-547276841"></a>
### _hexDigit

```ml
static function _hexDigit(value)
```

Performs the _hexDigit operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3057)

<a id="static_method-static-method-miniguilib-minigui-dialog-hexvalueat-static-function-hexvalueat-text-pos-miniguilib-minigui-ml-1448169679"></a>
### _hexValueAt

```ml
static function _hexValueAt(text, pos)
```

Performs the _hexValueAt operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `dynamic` | — | Text consumed by the operation. |
| `pos` | `dynamic` | — | pos value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3072)

<a id="static_method-static-method-miniguilib-minigui-dialog-iconflags-static-function-iconflags-icon-miniguilib-minigui-ml-343763499"></a>
### _iconFlags

```ml
static function _iconFlags(icon)
```

Performs the _iconFlags operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `icon` | `dynamic` | — | icon value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L2941)

<a id="static_method-static-method-miniguilib-minigui-dialog-message-static-function-message-app-title-message-flags-miniguilib-minigui-ml-1645118365"></a>
### _message

```ml
static function _message(app, title, message, flags)
```

Display a modal message with the requested buttons and icon.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Owning MiniGui application. |
| `title` | `dynamic` | — | Window or notification caption. |
| `message` | `dynamic` | — | Diagnostic or dialog text. |
| `flags` | `dynamic` | — | Native option bits. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L2967)

<a id="static_method-static-method-miniguilib-minigui-dialog-owner-static-function-owner-app-miniguilib-minigui-ml-186149539"></a>
### _owner

```ml
static function _owner(app)
```

Find the native parent for a dialog, allowing an unowned prompt.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Owning MiniGui application. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L2922)

<a id="static_method-static-method-miniguilib-minigui-dialog-abortretryignore-static-function-abortretryignore-app-title-message-miniguilib-minigui-ml-662816968"></a>
### abortRetryIgnore

```ml
static function abortRetryIgnore(app, title, message)
```

Performs the abortRetryIgnore operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3192)

<a id="static_method-static-method-miniguilib-minigui-dialog-choosemenu-static-function-choosemenu-owner-items-miniguilib-minigui-ml-1807452253"></a>
### chooseMenu

```ml
static function chooseMenu(owner, items)
```

Open a menu at the pointer using records of ID, label and checked state. ID zero marks a separator. Dismissal returns zero.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `dynamic` | — | Reference window for ownership or positioning. |
| `items` | `dynamic` | — | Array of [id, label, checked] entries. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L2901)

<a id="static_method-static-method-miniguilib-minigui-dialog-close-static-function-close-dialog-result-miniguilib-minigui-ml-1280988937"></a>
### close

```ml
static function close(dialog, result)
```

Closes close owned by the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dialog` | `dynamic` | — | dialog value consumed by this operation. |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3221)

<a id="static_method-static-method-miniguilib-minigui-dialog-confirm-static-function-confirm-app-title-message-miniguilib-minigui-ml-598608940"></a>
### confirm

```ml
static function confirm(app, title, message)
```

Performs the confirm operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3152)

<a id="static_method-static-method-miniguilib-minigui-dialog-createcustom-static-function-createcustom-app-id-title-width-height-clientarea-false-borderless-false-miniguilib-minigui-ml-15289542"></a>
### createCustom

```ml
static function createCustom(app, id, title, width, height, clientArea = false, borderless = false)
```

Allocate a custom dialog window for application-defined content.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Owning MiniGui application. |
| `id` | `dynamic` | — | Stable identifier used for lookup. |
| `title` | `dynamic` | — | Window or notification caption. |
| `width` | `dynamic` | — | Horizontal extent in pixels. |
| `height` | `dynamic` | — | Vertical extent in pixels. |
| `clientArea` | `dynamic` | <code>false</code> | Interpret dimensions as the desired client size. |
| `borderless` | `dynamic` | <code>false</code> | Suppress the standard caption and border. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3204)

<a id="static_method-static-method-miniguilib-minigui-dialog-createinput-static-function-createinput-app-id-title-prompt-defaultvalue-width-miniguilib-minigui-ml-1295018710"></a>
### createInput

```ml
static function createInput(app, id, title, prompt, defaultValue, width)
```

Creates input for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `id` | `dynamic` | — | Stable identifier of the affected item. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `prompt` | `dynamic` | — | prompt value consumed by this operation. |
| `defaultValue` | `dynamic` | — | defaultValue value consumed by this operation. |
| `width` | `dynamic` | — | Width in the coordinate or storage units used by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3324)

<a id="static_method-static-method-miniguilib-minigui-dialog-disposecustom-static-function-disposecustom-dialog-miniguilib-minigui-ml-602120218"></a>
### disposeCustom

```ml
static function disposeCustom(dialog)
```

Release the custom window, child controls and bindings.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dialog` | `dynamic` | — | Custom dialog to operate on. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3266)

<a id="static_method-static-method-miniguilib-minigui-dialog-errormessage-static-function-errormessage-app-title-message-miniguilib-minigui-ml-888258862"></a>
### errorMessage

```ml
static function errorMessage(app, title, message)
```

Performs the errorMessage operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3144)

<a id="static_method-static-method-miniguilib-minigui-dialog-filewithpath-static-function-filewithpath-app-title-filter-savedialog-initialpath-extension-miniguilib-minigui-ml-1195159896"></a>
### fileWithPath

```ml
static function fileWithPath(app, title, filter, saveDialog, initialPath, extension)
```

Offer an initial path and default save extension. Cancellation returns an empty string.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Owning MiniGui application. |
| `title` | `dynamic` | — | Window or notification caption. |
| `filter` | `dynamic` | — | Pipe-separated labels and patterns such as Text\|*.txt. |
| `saveDialog` | `dynamic` | — | Select save mode. |
| `initialPath` | `dynamic` | — | Suggested directory or file name. |
| `extension` | `dynamic` | — | Default suffix for a save name without an extension. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3016)

<a id="static_method-static-method-miniguilib-minigui-dialog-getresult-static-function-getresult-dialog-miniguilib-minigui-ml-1311561314"></a>
### getResult

```ml
static function getResult(dialog)
```

Returns result maintained by the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dialog` | `dynamic` | — | dialog value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3233)

<a id="static_method-static-method-miniguilib-minigui-dialog-getvalue-static-function-getvalue-dialog-miniguilib-minigui-ml-2137203328"></a>
### getValue

```ml
static function getValue(dialog)
```

Returns value maintained by the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dialog` | `dynamic` | — | dialog value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3240)

<a id="static_method-static-method-miniguilib-minigui-dialog-info-static-function-info-app-title-message-miniguilib-minigui-ml-133940052"></a>
### info

```ml
static function info(app, title, message)
```

Performs the info operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3112)

<a id="static_method-static-method-miniguilib-minigui-dialog-pickcolor-static-function-pickcolor-app-title-fallback-miniguilib-minigui-ml-901897117"></a>
### pickColor

```ml
static function pickColor(app, title, fallback)
```

Performs the pickColor operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3389)

<a id="static_method-static-method-miniguilib-minigui-dialog-pickfolder-static-function-pickfolder-app-title-miniguilib-minigui-ml-497446665"></a>
### pickFolder

```ml
static function pickFolder(app, title)
```

Performs the pickFolder operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3368)

<a id="static_method-static-method-miniguilib-minigui-dialog-pickopenfile-static-function-pickopenfile-app-title-filter-miniguilib-minigui-ml-697429695"></a>
### pickOpenFile

```ml
static function pickOpenFile(app, title, filter)
```

Performs the pickOpenFile operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `filter` | `dynamic` | — | filter value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3353)

<a id="static_method-static-method-miniguilib-minigui-dialog-picksavefile-static-function-picksavefile-app-title-filter-miniguilib-minigui-ml-344312933"></a>
### pickSaveFile

```ml
static function pickSaveFile(app, title, filter)
```

Performs the pickSaveFile operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `filter` | `dynamic` | — | filter value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3361)

<a id="static_method-static-method-miniguilib-minigui-dialog-question-static-function-question-app-title-message-miniguilib-minigui-ml-1509293812"></a>
### question

```ml
static function question(app, title, message)
```

Performs the question operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3160)

<a id="static_method-static-method-miniguilib-minigui-dialog-resultname-static-function-resultname-code-miniguilib-minigui-ml-109138141"></a>
### resultName

```ml
static function resultName(code)
```

Performs the resultName operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `code` | `dynamic` | — | code value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L2951)

<a id="static_method-static-method-miniguilib-minigui-dialog-retrycancel-static-function-retrycancel-app-title-message-miniguilib-minigui-ml-466623524"></a>
### retryCancel

```ml
static function retryCancel(app, title, message)
```

Performs the retryCancel operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3184)

<a id="static_method-static-method-miniguilib-minigui-dialog-setdefault-static-function-setdefault-dialog-button-miniguilib-minigui-ml-2121355420"></a>
### setDefault

```ml
static function setDefault(dialog, button)
```

Assign the action invoked when Enter activates the dialog default.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dialog` | `dynamic` | — | Custom dialog to operate on. |
| `button` | `dynamic` | — | Action invoked by the default command. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3259)

<a id="static_method-static-method-miniguilib-minigui-dialog-setvalue-static-function-setvalue-dialog-value-miniguilib-minigui-ml-420652195"></a>
### setValue

```ml
static function setValue(dialog, value)
```

Updates value maintained by the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dialog` | `dynamic` | — | dialog value consumed by this operation. |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3249)

<a id="static_method-static-method-miniguilib-minigui-dialog-showerror-static-function-showerror-app-title-message-miniguilib-minigui-ml-1379798868"></a>
### showError

```ml
static function showError(app, title, message)
```

Performs the showError operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3136)

<a id="static_method-static-method-miniguilib-minigui-dialog-showinfo-static-function-showinfo-app-title-message-miniguilib-minigui-ml-1643086678"></a>
### showInfo

```ml
static function showInfo(app, title, message)
```

Performs the showInfo operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3104)

<a id="static_method-static-method-miniguilib-minigui-dialog-showinput-static-function-showinput-app-title-prompt-defaultvalue-miniguilib-minigui-ml-1039424635"></a>
### showInput

```ml
static function showInput(app, title, prompt, defaultValue)
```

Performs the showInput operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `prompt` | `dynamic` | — | prompt value consumed by this operation. |
| `defaultValue` | `dynamic` | — | defaultValue value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3342)

<a id="static_method-static-method-miniguilib-minigui-dialog-showmessage-static-function-showmessage-app-title-message-buttons-icon-miniguilib-minigui-ml-1675846092"></a>
### showMessage

```ml
static function showMessage(app, title, message, buttons, icon)
```

Performs the showMessage operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |
| `buttons` | `dynamic` | — | buttons value consumed by this operation. |
| `icon` | `dynamic` | — | icon value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L2979)

<a id="static_method-static-method-miniguilib-minigui-dialog-showmodal-static-function-showmodal-dialog-owner-void-onidle-void-context-void-initialfocus-void-miniguilib-minigui-ml-1656243577"></a>
### showModal

```ml
static function showModal(dialog, owner = void, onIdle = void, context = void, initialFocus = void)
```

Dispatch input until the dialog closes. Returns the result string, cancel for no selection, or the handler error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dialog` | `dynamic` | — | Custom dialog to operate on. |
| `owner` | `dynamic` | <code>void</code> | Optional owner window, defaulting to the startup window. |
| `onIdle` | `dynamic` | <code>void</code> | Optional callback run while no input is pending. |
| `context` | `dynamic` | <code>void</code> | Application state passed to callbacks. |
| `initialFocus` | `dynamic` | <code>void</code> | Control to focus on entry. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3288)

<a id="static_method-static-method-miniguilib-minigui-dialog-showwarning-static-function-showwarning-app-title-message-miniguilib-minigui-ml-869786756"></a>
### showWarning

```ml
static function showWarning(app, title, message)
```

Performs the showWarning operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3120)

<a id="static_method-static-method-miniguilib-minigui-dialog-warning-static-function-warning-app-title-message-miniguilib-minigui-ml-406805796"></a>
### warning

```ml
static function warning(app, title, message)
```

Performs the warning operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3128)

<a id="static_method-static-method-miniguilib-minigui-dialog-yesno-static-function-yesno-app-title-message-miniguilib-minigui-ml-94362612"></a>
### yesNo

```ml
static function yesNo(app, title, message)
```

Performs the yesNo operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3168)

<a id="static_method-static-method-miniguilib-minigui-dialog-yesnocancel-static-function-yesnocancel-app-title-message-miniguilib-minigui-ml-1637556960"></a>
### yesNoCancel

```ml
static function yesNoCancel(app, title, message)
```

Performs the yesNoCancel operation for the minigui dialog module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Application instance operated on by this call. |
| `title` | `dynamic` | — | Human-readable title presented to the user. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L3176)
