# `MiniGuiLib.minigui.Application`

[Home](README.md) · [Source file](File-miniguilib-minigui-ml-1319721044.md)

<a id="struct-struct-miniguilib-minigui-application-struct-application-miniguilib-minigui-ml-1406119329"></a>
## Application

```ml
struct Application
```

Native Application operations.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7988)

## Members

<a id="static_method-static-method-miniguilib-minigui-application-attachsurface-static-function-attachsurface-handle-title-width-height-miniguilib-minigui-ml-1472948651"></a>
### _attachSurface

```ml
static function _attachSurface(handle, title, width, height)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `dynamic` | — |  |
| `title` | `dynamic` | — |  |
| `width` | `dynamic` | — |  |
| `height` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7996)

<a id="static_method-static-method-miniguilib-minigui-application-createstate-static-function-createstate-miniguilib-minigui-ml-752347368"></a>
### _createState

```ml
static function _createState()
```


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L7990)

<a id="static_method-static-method-miniguilib-minigui-application-dispatchnative-static-function-dispatchnative-app-kind-miniguilib-minigui-ml-1709089183"></a>
### _dispatchNative

```ml
static function _dispatchNative(app, kind)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — |  |
| `kind` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8111)

<a id="static_method-static-method-miniguilib-minigui-application-disposesurface-static-function-disposesurface-app-miniguilib-minigui-ml-1097864581"></a>
### _disposeSurface

```ml
static function _disposeSurface(app)
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8004)

<a id="static_method-static-method-miniguilib-minigui-application-create-static-function-create-miniguilib-minigui-ml-1950541448"></a>
### create

```ml
static function create()
```

create for the Application backend implementation.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8027)

<a id="static_method-static-method-miniguilib-minigui-application-dispose-static-function-dispose-app-miniguilib-minigui-ml-1526319089"></a>
### dispose

```ml
static function dispose(app)
```

dispose for the Application backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8083)

<a id="static_method-static-method-miniguilib-minigui-application-pump-static-function-pump-app-wait-miniguilib-minigui-ml-558180210"></a>
### pump

```ml
static function pump(app, wait)
```

pump for the Application backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `wait` | `dynamic` | — | wait supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8097)

<a id="static_method-static-method-miniguilib-minigui-application-resizewindow-static-function-resizewindow-app-window-width-height-miniguilib-minigui-ml-538788546"></a>
### resizeWindow

```ml
static function resizeWindow(app, window, width, height)
```

resizeWindow for the Application backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `window` | `dynamic` | — | window supplied by the caller. |
| `width` | `dynamic` | — | width supplied by the caller. |
| `height` | `dynamic` | — | height supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8215)

<a id="static_method-static-method-miniguilib-minigui-application-run-static-function-run-app-miniguilib-minigui-ml-1153699829"></a>
### run

```ml
static function run(app)
```

run for the Application backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8066)

<a id="static_method-static-method-miniguilib-minigui-application-setcenterdialogsonscreen-static-function-setcenterdialogsonscreen-app-enabled-miniguilib-minigui-ml-847892542"></a>
### setCenterDialogsOnScreen

```ml
static function setCenterDialogsOnScreen(app, enabled)
```

Choose monitor work-area centering for this application's dialogs.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Owning MiniGui application. |
| `enabled` | `dynamic` | — | Enable work-area centering for subsequent dialogs. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8052)

<a id="static_method-static-method-miniguilib-minigui-application-setstartupwindow-static-function-setstartupwindow-app-window-miniguilib-minigui-ml-848416671"></a>
### setStartupWindow

```ml
static function setStartupWindow(app, window)
```

setStartupWindow for the Application backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `window` | `dynamic` | — | window supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8041)
