# `MiniGuiLib/dock_host.ml2`

[Home](README.md) · [Files](Files.md)

Native content lifetime as a pane moves between docked and floating windows.

Package: [`MiniGuiLib.dock_host`](Package-miniguilib-dock-host-1780046468.md)

Reachable from entry: **no**

## Imports

- `docking.ml2` as `dock` → [MiniGuiLib/docking.ml2](File-miniguilib-docking-ml2-351249501.md)
- `MiniGuiLib/minigui.ml` as `gui` → [MiniGuiLib/minigui.ml](File-miniguilib-minigui-ml-1319721044.md)
- `presentation.ml2` as `geometry` → [MiniGuiLib/presentation.ml2](File-miniguilib-presentation-ml2-2052715206.md)
- `view_host.ml2` as `hosts` → [MiniGuiLib/view_host.ml2](File-miniguilib-view-host-ml2-832918204.md)

## Declarations

<a id="function-function-miniguilib-dock-host-closefloating-dynamic-closefloating-dynamic-pane-dynamic-event-miniguilib-dock-host-ml2-227190867"></a>
### closeFloating

```ml2
dynamic closeFloating(dynamic pane, dynamic event)
```

Internal helper. Handle the floating window close request without losing the pane model.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `pane` | `dynamic` | — | Host of the affected pane. |
| `event` | `dynamic` | — | Normalized input or window event. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_host.ml2#L70)

<a id="function-function-miniguilib-dock-host-create-dynamic-create-dynamic-workspace-string-id-dynamic-docked-dynamic-factory-dynamic-context-null-dynamic-ondetach-null-miniguilib-dock-host-ml2-208952366"></a>
### create

```ml2
dynamic create(dynamic workspace, string id, dynamic docked, dynamic factory, dynamic context = null, dynamic onDetach = null)
```

Associate one pane with a host and a content factory. Returns unattached DockHost.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `workspace` | `dynamic` | — | Docking model containing the panes. |
| `id` | `string` | — | Stable identifier used for lookup. |
| `docked` | `dynamic` | — | Host within the main workspace. |
| `factory` | `dynamic` | — | Callback constructing the root control in its host. |
| `context` | `dynamic` | <code>null</code> | Application state passed to callbacks. |
| `onDetach` | `dynamic` | <code>null</code> | Optional teardown callback receiving the original context. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_host.ml2#L50)

<a id="function-function-miniguilib-dock-host-detach-bool-detach-dynamic-pane-miniguilib-dock-host-ml2-702609925"></a>
### detach

```ml2
bool detach(dynamic pane)
```

The application reuses the hidden native floating window until it shuts down. Release both mounts and close the floating window.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `pane` | `dynamic` | — | Host of the affected pane. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_host.ml2#L190)

<a id="function-function-miniguilib-dock-host-dockedvisibility-bool-dockedvisibility-dynamic-pane-bool-value-miniguilib-dock-host-ml2-741253216"></a>
### dockedVisibility

```ml2
bool dockedVisibility(dynamic pane, bool value)
```

Internal helper. Change visibility of the content mounted in the dock.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `pane` | `dynamic` | — | Host of the affected pane. |
| `value` | `bool` | — | Input to convert or assign. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_host.ml2#L87)

- [MiniGuiLib.dock_host.DockHost](Type-miniguilib-dock-host-dockhost-1727943291.md) — struct
<a id="function-function-miniguilib-dock-host-ensurefloating-dynamic-ensurefloating-dynamic-pane-dynamic-model-miniguilib-dock-host-ml2-897901164"></a>
### ensureFloating

```ml2
dynamic ensureFloating(dynamic pane, dynamic model)
```

Internal helper. Create a floating window and host on demand. Returns a floating content host or a docking error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `pane` | `dynamic` | — | Host of the affected pane. |
| `model` | `dynamic` | — | Current pane model with the proposed floating bounds. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_host.ml2#L106)

<a id="function-function-miniguilib-dock-host-hidefloating-bool-hidefloating-dynamic-pane-miniguilib-dock-host-ml2-859317177"></a>
### hideFloating

```ml2
bool hideFloating(dynamic pane)
```

Internal helper. Hide the floating window when its pane leaves floating mode.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `pane` | `dynamic` | — | Host of the affected pane. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_host.ml2#L59)

<a id="extern_function-extern-function-miniguilib-dock-host-mgs-dock-grip-extern-i32-mgs-dock-grip-ptr-floating-from-origin-libminigui-gtk-so-miniguilib-dock-host-ml2-1657308102"></a>
### mgs_dock_grip

```ml2
extern i32 mgs_dock_grip(ptr floating) from "$ORIGIN/libminigui_gtk.so"
```

Bind mgs_dock_grip from libminigui_gtk.so for dock host.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `floating` | `ptr` | — | Native floating pane window. |


**Returns:** Signed bridge result from mgs_dock_grip.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_host.ml2#L14)

<a id="function-function-miniguilib-dock-host-resizefloating-dynamic-resizefloating-dynamic-pane-dynamic-event-miniguilib-dock-host-ml2-1787306081"></a>
### resizeFloating

```ml2
dynamic resizeFloating(dynamic pane, dynamic event)
```

Internal helper. Arrange mounted content to fit the floating client area.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `pane` | `dynamic` | — | Host of the affected pane. |
| `event` | `dynamic` | — | Normalized input or window event. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_host.ml2#L96)

<a id="function-function-miniguilib-dock-host-show-dynamic-show-dynamic-pane-dynamic-bounds-miniguilib-dock-host-ml2-1837987008"></a>
### show

```ml2
dynamic show(dynamic pane, dynamic bounds)
```

The application supplies the dock or auto-hide overlay rectangle from its shell layout. Reconcile native hosts with the pane's mode and assigned bounds. Returns true when visible content is presented, or an error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `pane` | `dynamic` | — | Host of the affected pane. |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_host.ml2#L134)
