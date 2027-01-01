# `MiniGuiLib.view_host.ContentHost`

[Home](README.md) · [Source file](File-miniguilib-view-host-ml2-832918204.md)

<a id="struct-struct-miniguilib-view-host-contenthost-struct-contenthost-miniguilib-view-host-ml2-1895319535"></a>
## ContentHost

```ml2
struct ContentHost
```

Slot for one mounted native control tree.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L12)

## Members

<a id="field-field-miniguilib-view-host-contenthost-app-dynamic-app-miniguilib-view-host-ml2-338117891"></a>
### app

```ml2
dynamic app
```

Owning application.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L15)

<a id="field-field-miniguilib-view-host-contenthost-bounds-dynamic-bounds-miniguilib-view-host-ml2-396927499"></a>
### bounds

```ml2
dynamic bounds
```

Current slot rectangle.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L29)

<a id="field-field-miniguilib-view-host-contenthost-changing-bool-changing-miniguilib-view-host-ml2-299358414"></a>
### changing

```ml2
bool changing
```

Guard against nested changes.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L31)

<a id="field-field-miniguilib-view-host-contenthost-content-dynamic-content-miniguilib-view-host-ml2-1931851931"></a>
### content

```ml2
dynamic content
```

Mounted root control.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L23)

<a id="field-field-miniguilib-view-host-contenthost-context-dynamic-context-miniguilib-view-host-ml2-1944212371"></a>
### context

```ml2
dynamic context
```

State for teardown.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L25)

<a id="field-field-miniguilib-view-host-contenthost-id-string-id-miniguilib-view-host-ml2-552262479"></a>
### id

```ml2
string id
```

Host identifier.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L19)

<a id="field-field-miniguilib-view-host-contenthost-ondetach-dynamic-ondetach-miniguilib-view-host-ml2-680024133"></a>
### onDetach

```ml2
dynamic onDetach
```

Cleanup handler.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L27)

<a id="field-field-miniguilib-view-host-contenthost-panel-dynamic-panel-miniguilib-view-host-ml2-1683209647"></a>
### panel

```ml2
dynamic panel
```

Private wrapper panel.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L21)

<a id="field-field-miniguilib-view-host-contenthost-parent-dynamic-parent-miniguilib-view-host-ml2-92857565"></a>
### parent

```ml2
dynamic parent
```

Native parent.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L17)
