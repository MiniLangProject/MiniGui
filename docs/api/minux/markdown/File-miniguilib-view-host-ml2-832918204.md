# `MiniGuiLib/view_host.ml2`

[Home](README.md) · [Files](Files.md)

Mount, arrange and release native controls beside owner-drawn content.

Package: [`MiniGuiLib.view_host`](Package-miniguilib-view-host-1859826066.md)

Reachable from entry: **no**

## Imports

- `MiniGuiLib/minigui.ml` as `gui` → [MiniGuiLib/minigui.ml](File-miniguilib-minigui-ml-1319721044.md)
- `surface_minux.ml2` as `desktop` → [MiniGuiLib/surface_minux.ml2](File-miniguilib-surface-minux-ml2-1691201453.md)

## Declarations

<a id="function-function-miniguilib-view-host-arrange-dynamic-arrange-dynamic-host-dynamic-bounds-miniguilib-view-host-ml2-651562968"></a>
### arrange

```ml2
dynamic arrange(dynamic host, dynamic bounds)
```

Save the slot bounds and reflow any mounted content. Returns true for an empty slot or the child reflow result.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `host` | `dynamic` | — | Mounted content slot. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L82)

<a id="function-function-miniguilib-view-host-attach-dynamic-attach-dynamic-host-dynamic-factory-dynamic-context-null-dynamic-ondetach-null-miniguilib-view-host-ml2-117318618"></a>
### attach

```ml2
dynamic attach(dynamic host, dynamic factory, dynamic context = null, dynamic onDetach = null)
```

The factory follows the MSON-generated create(app, parent, id, x, y) contract. Build content in a private host panel using the supplied factory. Returns the root control or error 7182 for an invalid mount.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `host` | `dynamic` | — | Mounted content slot. |
| `factory` | `dynamic` | — | Callback constructing the root control in its host. |
| `context` | `dynamic` | <code>null</code> | Application state passed to callbacks. |
| `onDetach` | `dynamic` | <code>null</code> | Optional teardown callback receiving the original context. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L127)

- [MiniGuiLib.view_host.ContentHost](Type-miniguilib-view-host-contenthost-1166227163.md) — struct
<a id="function-function-miniguilib-view-host-create-dynamic-create-dynamic-app-dynamic-parent-string-id-dynamic-bounds-miniguilib-view-host-ml2-543736218"></a>
### create

```ml2
dynamic create(dynamic app, dynamic parent, string id, dynamic bounds)
```

A surface window exposes its MiniGui application and native parent. Define a content slot beneath an existing native parent. Returns an empty host with the requested bounds.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `app` | `dynamic` | — | Owning MiniGui application. |
| `parent` | `dynamic` | — | Existing window or panel in the same application. |
| `id` | `string` | — | Stable identifier used for lookup. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L41)

<a id="function-function-miniguilib-view-host-detach-bool-detach-dynamic-host-miniguilib-view-host-ml2-246058065"></a>
### detach

```ml2
bool detach(dynamic host)
```

Notify the owner and remove the mounted panel, children and handlers.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `host` | `dynamic` | — | Mounted content slot. |


**Returns:** False for a reentrant change or failed removal.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L94)

<a id="function-function-miniguilib-view-host-finishchange-bool-finishchange-dynamic-host-miniguilib-view-host-ml2-1225942713"></a>
### finishChange

```ml2
bool finishChange(dynamic host)
```

Internal helper. Release the host's mount or teardown guard.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `host` | `dynamic` | — | Mounted content slot. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L114)

<a id="function-function-miniguilib-view-host-fromsurface-dynamic-fromsurface-dynamic-window-string-id-dynamic-bounds-miniguilib-view-host-ml2-2024438704"></a>
### fromSurface

```ml2
dynamic fromSurface(dynamic window, string id, dynamic bounds)
```

Bind a host to an open presentation window on the UI thread. Returns an empty content host or error 7182 when unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `id` | `string` | — | Stable identifier used for lookup. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L51)

<a id="function-function-miniguilib-view-host-visible-bool-visible-dynamic-host-bool-value-miniguilib-view-host-ml2-1300575924"></a>
### visible

```ml2
bool visible(dynamic host, bool value)
```

Show or hide mounted controls without rebuilding the view.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `host` | `dynamic` | — | Mounted content slot. |
| `value` | `bool` | — | True to show the mounted content. |


**Returns:** False if no panel is attached.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/view_host.ml2#L71)
