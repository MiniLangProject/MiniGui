# `MiniGuiLib.minigui.Window`

[Home](README.md) · [Source file](File-miniguilib-minigui-ml-1319721044.md)

<a id="struct-struct-miniguilib-minigui-window-struct-window-miniguilib-minigui-ml-1084394935"></a>
## Window

```ml
struct Window
```

Native Window operations.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8229)

## Members

<a id="static_method-static-method-miniguilib-minigui-window-application-static-function-application-window-miniguilib-minigui-ml-442411486"></a>
### application

```ml
static function application(window)
```

Find the application owning a top-level window.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Top-level MiniGui window. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8232)

<a id="static_method-static-method-miniguilib-minigui-window-centeronscreen-static-function-centeronscreen-window-owner-void-miniguilib-minigui-ml-217778752"></a>
### centerOnScreen

```ml
static function centerOnScreen(window, owner = void)
```

Center the window on the owner's monitor or the pointer monitor at startup.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Top-level MiniGui window. |
| `owner` | `dynamic` | <code>void</code> | Reference window for ownership or positioning. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8273)

<a id="static_method-static-method-miniguilib-minigui-window-close-static-function-close-window-miniguilib-minigui-ml-1463026958"></a>
### close

```ml
static function close(window)
```

close for the Window backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | window supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8298)

<a id="static_method-static-method-miniguilib-minigui-window-create-static-function-create-app-id-title-width-height-clipchildren-false-transient-false-x-100-y-100-miniguilib-minigui-ml-1043603303"></a>
### create

```ml
static function create(app, id, title, width, height, clipChildren = false, transient = false, x = 100, y = 100)
```

create for the Window backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | app supplied by the caller. |
| `id` | `dynamic` | — | id supplied by the caller. |
| `title` | `dynamic` | — | title supplied by the caller. |
| `width` | `dynamic` | — | width supplied by the caller. |
| `height` | `dynamic` | — | height supplied by the caller. |
| `clipChildren` | `dynamic` | <code>false</code> | Compatibility option for Win32. GTK paints children over the window surface. |
| `transient` | `dynamic` | <code>false</code> | Use a borderless tool window that does not own application shutdown. |
| `x` | `dynamic` | <code>100</code> | Requested window position on the horizontal axis. |
| `y` | `dynamic` | <code>100</code> | Requested window position on the vertical axis. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8246)

<a id="static_method-static-method-miniguilib-minigui-window-getclientheight-static-function-getclientheight-window-miniguilib-minigui-ml-852548574"></a>
### getClientHeight

```ml
static function getClientHeight(window)
```

getClientHeight for the Window backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | window supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8329)

<a id="static_method-static-method-miniguilib-minigui-window-getclientwidth-static-function-getclientwidth-window-miniguilib-minigui-ml-1260740472"></a>
### getClientWidth

```ml
static function getClientWidth(window)
```

getClientWidth for the Window backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | window supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8319)

<a id="static_method-static-method-miniguilib-minigui-window-isopen-static-function-isopen-window-miniguilib-minigui-ml-1748348966"></a>
### isOpen

```ml
static function isOpen(window)
```

Test whether the native top-level window still exists.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Top-level MiniGui window. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8305)

<a id="static_method-static-method-miniguilib-minigui-window-settitle-static-function-settitle-window-title-miniguilib-minigui-ml-74257072"></a>
### setTitle

```ml
static function setTitle(window, title)
```

setTitle for the Window backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | window supplied by the caller. |
| `title` | `dynamic` | — | title supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8313)

<a id="static_method-static-method-miniguilib-minigui-window-show-static-function-show-window-miniguilib-minigui-ml-1715024080"></a>
### show

```ml
static function show(window)
```

show for the Window backend implementation.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | window supplied by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/minigui.ml#L8286)
