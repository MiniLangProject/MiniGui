# `MiniGuiLib.minigui.Events`

[Home](README.md) · [Source file](File-miniguilib-minigui-ml-1319721044.md)

<a id="struct-struct-miniguilib-minigui-events-struct-events-miniguilib-minigui-ml-1781828655"></a>
## Events

```ml
struct Events
```

Native Events operations.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9956)

## Members

<a id="static_method-static-method-miniguilib-minigui-events-bind-static-function-bind-app-control-callback-context-kind-miniguilib-minigui-ml-1876396929"></a>
### _bind

```ml
static function _bind(app, control, callback, context, kind)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — |  |
| `control` | `dynamic` | — |  |
| `callback` | `dynamic` | — |  |
| `context` | `dynamic` | — |  |
| `kind` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10111)

<a id="static_method-static-method-miniguilib-minigui-events-emit-static-function-emit-app-control-kind-oldvalue-newvalue-miniguilib-minigui-ml-298103166"></a>
### _emit

```ml
static function _emit(app, control, kind, oldValue, newValue)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — |  |
| `control` | `dynamic` | — |  |
| `kind` | `dynamic` | — |  |
| `oldValue` | `dynamic` | — |  |
| `newValue` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10125)

<a id="static_method-static-method-miniguilib-minigui-events-validate-static-function-validate-app-control-value-miniguilib-minigui-ml-1704951734"></a>
### _validate

```ml
static function _validate(app, control, value)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — |  |
| `control` | `dynamic` | — |  |
| `value` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10151)

<a id="static_method-static-method-miniguilib-minigui-events-bindblur-static-function-bindblur-app-control-callback-context-miniguilib-minigui-ml-1137879427"></a>
### bindBlur

```ml
static function bindBlur(app, control, callback, context)
```

bindBlur for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10079)

<a id="static_method-static-method-miniguilib-minigui-events-bindchange-static-function-bindchange-app-control-callback-context-miniguilib-minigui-ml-1220486673"></a>
### bindChange

```ml
static function bindChange(app, control, callback, context)
```

bindChange for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10025)

<a id="static_method-static-method-miniguilib-minigui-events-bindchanged-static-function-bindchanged-app-control-callback-context-miniguilib-minigui-ml-785666435"></a>
### bindChanged

```ml
static function bindChanged(app, control, callback, context)
```

bindChanged for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10016)

<a id="static_method-static-method-miniguilib-minigui-events-bindclick-static-function-bindclick-app-control-callback-context-miniguilib-minigui-ml-1176465155"></a>
### bindClick

```ml
static function bindClick(app, control, callback, context)
```

bindClick for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9989)

<a id="static_method-static-method-miniguilib-minigui-events-bindclicked-static-function-bindclicked-app-control-callback-context-miniguilib-minigui-ml-1715132163"></a>
### bindClicked

```ml
static function bindClicked(app, control, callback, context)
```

bindClicked for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9998)

<a id="static_method-static-method-miniguilib-minigui-events-bindclose-static-function-bindclose-app-control-callback-context-miniguilib-minigui-ml-1048849467"></a>
### bindClose

```ml
static function bindClose(app, control, callback, context)
```

bindClose for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9971)

<a id="static_method-static-method-miniguilib-minigui-events-bindfocus-static-function-bindfocus-app-control-callback-context-miniguilib-minigui-ml-1848656115"></a>
### bindFocus

```ml
static function bindFocus(app, control, callback, context)
```

bindFocus for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10070)

<a id="static_method-static-method-miniguilib-minigui-events-bindload-static-function-bindload-app-control-callback-context-miniguilib-minigui-ml-555969393"></a>
### bindLoad

```ml
static function bindLoad(app, control, callback, context)
```

bindLoad for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9962)

<a id="static_method-static-method-miniguilib-minigui-events-bindresized-static-function-bindresized-app-control-callback-context-miniguilib-minigui-ml-751678663"></a>
### bindResized

```ml
static function bindResized(app, control, callback, context)
```

bindResized for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L9980)

<a id="static_method-static-method-miniguilib-minigui-events-bindscrollchanged-static-function-bindscrollchanged-app-control-callback-context-miniguilib-minigui-ml-744122627"></a>
### bindScrollChanged

```ml
static function bindScrollChanged(app, control, callback, context)
```

bindScrollChanged for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10061)

<a id="static_method-static-method-miniguilib-minigui-events-bindselected-static-function-bindselected-app-control-callback-context-miniguilib-minigui-ml-552328163"></a>
### bindSelected

```ml
static function bindSelected(app, control, callback, context)
```

bindSelected for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10043)

<a id="static_method-static-method-miniguilib-minigui-events-bindselectionchanged-static-function-bindselectionchanged-app-control-callback-context-miniguilib-minigui-ml-971855473"></a>
### bindSelectionChanged

```ml
static function bindSelectionChanged(app, control, callback, context)
```

bindSelectionChanged for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10034)

<a id="static_method-static-method-miniguilib-minigui-events-bindsubmit-static-function-bindsubmit-app-control-callback-context-miniguilib-minigui-ml-199991237"></a>
### bindSubmit

```ml
static function bindSubmit(app, control, callback, context)
```

bindSubmit for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10088)

<a id="static_method-static-method-miniguilib-minigui-events-bindtextchanged-static-function-bindtextchanged-app-control-callback-context-miniguilib-minigui-ml-799711667"></a>
### bindTextChanged

```ml
static function bindTextChanged(app, control, callback, context)
```

bindTextChanged for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10007)

<a id="static_method-static-method-miniguilib-minigui-events-bindvalidated-static-function-bindvalidated-app-control-callback-context-miniguilib-minigui-ml-2058014891"></a>
### bindValidated

```ml
static function bindValidated(app, control, callback, context)
```

bindValidated for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10106)

<a id="static_method-static-method-miniguilib-minigui-events-bindvalidating-static-function-bindvalidating-app-control-callback-context-miniguilib-minigui-ml-596228435"></a>
### bindValidating

```ml
static function bindValidating(app, control, callback, context)
```

bindValidating for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10097)

<a id="static_method-static-method-miniguilib-minigui-events-bindvaluechanged-static-function-bindvaluechanged-app-control-callback-context-miniguilib-minigui-ml-1918292755"></a>
### bindValueChanged

```ml
static function bindValueChanged(app, control, callback, context)
```

bindValueChanged for the Events backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `control` | `dynamic` | — | control supplied by the caller. |
| `callback` | `dynamic` | — | callback supplied by the caller. |
| `context` | `dynamic` | — | context supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L10052)
