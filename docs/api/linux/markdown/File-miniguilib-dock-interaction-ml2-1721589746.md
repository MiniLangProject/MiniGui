# `MiniGuiLib/dock_interaction.ml2`

[Home](README.md) · [Files](Files.md)

Pointer-driven docking, drag feedback and timed auto-hide transitions.

Package: [`MiniGuiLib.dock_interaction`](Package-miniguilib-dock-interaction-1440084090.md)

Reachable from entry: **no**

## Imports

- `dock_host.ml2` as `dockHosts` → [MiniGuiLib/dock_host.ml2](File-miniguilib-dock-host-ml2-988719582.md)
- `docking.ml2` as `dock` → [MiniGuiLib/docking.ml2](File-miniguilib-docking-ml2-351249501.md)
- `MiniGuiLib/minigui.ml` as `gui` → [MiniGuiLib/minigui.ml](File-miniguilib-minigui-ml-1319721044.md)
- `presentation.ml2` as `geometry` → [MiniGuiLib/presentation.ml2](File-miniguilib-presentation-ml2-2052715206.md)
- `std/bytes.ml` as `dockBytes` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `surface_linux.ml2` as `dockDesktop` → [MiniGuiLib/surface_linux.ml2](File-miniguilib-surface-linux-ml2-832065190.md)
- `surface_types.ml2` as `dockEvents` → [MiniGuiLib/surface_types.ml2](File-miniguilib-surface-types-ml2-316870317.md)

## Declarations

<a id="function-function-miniguilib-dock-interaction-create-dynamic-create-dynamic-workspace-miniguilib-dock-interaction-ml2-1283667039"></a>
### create

```ml2
dynamic create(dynamic workspace)
```

Start a docking interaction with no capture or revealed pane. Returns an interaction state tied to the workspace.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `workspace` | `dynamic` | — | Docking model containing the panes. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L97)

<a id="function-function-miniguilib-dock-interaction-dismiss-bool-dismiss-dynamic-state-miniguilib-dock-interaction-ml2-1411262274"></a>
### dismiss

```ml2
bool dismiss(dynamic state)
```

Retract the open auto-hide overlay.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |


**Returns:** True if the visible state changed.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L127)

- [MiniGuiLib.dock_interaction.DockHeader](Type-miniguilib-dock-interaction-dockheader-417015674.md) — struct
- [MiniGuiLib.dock_interaction.DockTab](Type-miniguilib-dock-interaction-docktab-97028930.md) — struct
- [MiniGuiLib.dock_interaction.DockTarget](Type-miniguilib-dock-interaction-docktarget-1663142334.md) — struct
<a id="function-function-miniguilib-dock-interaction-drawpreview-dynamic-drawpreview-dynamic-state-dynamic-window-int-color-0x3278be-miniguilib-dock-interaction-ml2-306711156"></a>
### drawPreview

```ml2
dynamic drawPreview(dynamic state, dynamic window, int color = 0x3278BE)
```

Paint the current drop target while a pane is dragged. Returns true if there was a preview to draw.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `color` | `int` | <code>0x3278BE</code> | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L285)

<a id="function-function-miniguilib-dock-interaction-findtarget-dynamic-findtarget-dynamic-targets-int-x-int-y-miniguilib-dock-interaction-ml2-249697793"></a>
### findTarget

```ml2
dynamic findTarget(dynamic targets, int x, int y)
```

Hit-test candidate docking areas in declaration order. Returns the first matching target or null.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `targets` | `dynamic` | — | Candidate drop areas in hit-test order. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L104)

<a id="function-function-miniguilib-dock-interaction-handle-dynamic-handle-dynamic-state-dynamic-event-dynamic-headers-dynamic-targets-dynamic-tabs-int-now-int-screenx-int-screeny-dynamic-floatsize-miniguilib-dock-interaction-ml2-37441739"></a>
### handle

```ml2
dynamic handle(dynamic state, dynamic event, dynamic headers, dynamic targets, dynamic tabs, int now, int screenX, int screenY, dynamic floatSize)
```

The surface delivers mouse capture and normalized pointer events. Client coordinates locate targets; the client origin in screen coordinates locates floats. Interpret a normalized pointer or keyboard event for docking. Returns whether the workspace needs refreshing.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |
| `event` | `dynamic` | — | Normalized input or window event. |
| `headers` | `dynamic` | — | Rectangles of draggable pane captions. |
| `targets` | `dynamic` | — | Candidate drop areas in hit-test order. |
| `tabs` | `dynamic` | — | Tab descriptors in display order. |
| `now` | `int` | — | Monotonic time in milliseconds. |
| `screenX` | `int` | — | Horizontal desktop coordinate. |
| `screenY` | `int` | — | Vertical desktop coordinate. |
| `floatSize` | `dynamic` | — | Initial dimensions for a floating pane. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L183)

<a id="function-function-miniguilib-dock-interaction-handlewindow-dynamic-handlewindow-dynamic-state-dynamic-window-dynamic-event-dynamic-headers-dynamic-targets-dynamic-tabs-int-now-dynamic-floatsize-bool-focusinsideoverlay-miniguilib-dock-interaction-ml2-1561488259"></a>
### handleWindow

```ml2
dynamic handleWindow(dynamic state, dynamic window, dynamic event, dynamic headers, dynamic targets, dynamic tabs, int now, dynamic floatSize, bool focusInsideOverlay)
```

Pointer sampling also sees moves over native children and outside the surface. Combine client input with screen coordinates and auto-hide timers. Returns true when another layout or paint is needed.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `event` | `dynamic` | — | Normalized input or window event. |
| `headers` | `dynamic` | — | Rectangles of draggable pane captions. |
| `targets` | `dynamic` | — | Candidate drop areas in hit-test order. |
| `tabs` | `dynamic` | — | Tab descriptors in display order. |
| `now` | `int` | — | Monotonic time in milliseconds. |
| `floatSize` | `dynamic` | — | Initial dimensions for a floating pane. |
| `focusInsideOverlay` | `bool` | — | Keep the overlay visible while it contains focus. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L324)

- [MiniGuiLib.dock_interaction.Interaction](Type-miniguilib-dock-interaction-interaction-1285015132.md) — struct
<a id="extern_function-extern-function-miniguilib-dock-interaction-mg-dock-poll-x11-extern-i32-mg-dock-poll-x11-ptr-floating-bytes-result-from-origin-libminigui-gtk-so-miniguilib-dock-interaction-ml2-1118765262"></a>
### mg_dock_poll_x11

```ml2
extern i32 mg_dock_poll_x11(ptr floating, bytes result) from "$ORIGIN/libminigui_gtk.so"
```

Consume a pending X11 docking action.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `floating` | `ptr` | — | Native floating pane window. |
| `result` | `bytes` | — | Output buffer for the native response. |


**Returns:** Signed bridge result from mg_dock_poll_x11.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L34)

<a id="extern_function-extern-function-miniguilib-dock-interaction-mgs-dock-poll-extern-i32-mgs-dock-poll-ptr-floating-ptr-surfacewindow-bytes-result-from-origin-libminigui-gtk-so-miniguilib-dock-interaction-ml2-153092211"></a>
### mgs_dock_poll

```ml2
extern i32 mgs_dock_poll(ptr floating, ptr surfaceWindow, bytes result) from "$ORIGIN/libminigui_gtk.so"
```

Translate floating pane input to workspace coordinates.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `floating` | `ptr` | — | Native floating pane window. |
| `surfaceWindow` | `ptr` | — | Native presentation surface handle. |
| `result` | `bytes` | — | Output buffer for the native response. |


**Returns:** Signed bridge result from mgs_dock_poll.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L41)

<a id="function-function-miniguilib-dock-interaction-pin-bool-pin-dynamic-state-string-id-miniguilib-dock-interaction-ml2-499507186"></a>
### pin

```ml2
bool pin(dynamic state, string id)
```

Return an auto-hidden pane to its dock.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |
| `id` | `string` | — | Stable identifier used for lookup. |


**Returns:** True if the pane changed mode.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L156)

<a id="function-function-miniguilib-dock-interaction-pollfloating-dynamic-pollfloating-dynamic-state-dynamic-surfacewindow-dynamic-pane-dynamic-targets-miniguilib-dock-interaction-ml2-1177601335"></a>
### pollFloating

```ml2
dynamic pollFloating(dynamic state, dynamic surfaceWindow, dynamic pane, dynamic targets)
```

Complete a title-bar drag or a Wayland dock-grip drop. Consume a native floating grip action and update docking state. Returns true if a floating interaction changed the workspace.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |
| `surfaceWindow` | `dynamic` | — | Open native presentation window. |
| `pane` | `dynamic` | — | Floating pane host. |
| `targets` | `dynamic` | — | Candidate drop areas in hit-test order. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L372)

<a id="function-function-miniguilib-dock-interaction-present-dynamic-present-dynamic-state-dynamic-dockhost-dynamic-normalbounds-dynamic-tabs-miniguilib-dock-interaction-ml2-233252345"></a>
### present

```ml2
dynamic present(dynamic state, dynamic dockHost, dynamic normalBounds, dynamic tabs)
```

Synchronize mounted content after a gesture or timer changed the model. Choose normal or overlay bounds for a native pane. Returns the result of presenting the selected host.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |
| `dockHost` | `dynamic` | — | Host for the pane being presented. |
| `normalBounds` | `dynamic` | — | Bounds when the pane is docked. |
| `tabs` | `dynamic` | — | Tab descriptors in display order. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L299)

<a id="function-function-miniguilib-dock-interaction-resetdrag-bool-resetdrag-dynamic-state-miniguilib-dock-interaction-ml2-2078347572"></a>
### resetDrag

```ml2
bool resetDrag(dynamic state)
```

Internal helper. Forget the pressed header and current drop target.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L116)

<a id="function-function-miniguilib-dock-interaction-reveal-bool-reveal-dynamic-state-string-id-miniguilib-dock-interaction-ml2-1903665320"></a>
### reveal

```ml2
bool reveal(dynamic state, string id)
```

Show an auto-hidden pane and reset its dismissal timer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |
| `id` | `string` | — | Stable identifier used for lookup. |


**Returns:** True if the overlay state changed.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L141)

<a id="function-function-miniguilib-dock-interaction-tick-bool-tick-dynamic-state-int-now-bool-focusinsideoverlay-miniguilib-dock-interaction-ml2-989205027"></a>
### tick

```ml2
bool tick(dynamic state, int now, bool focusInsideOverlay)
```

Advance hover and dismissal timers while respecting overlay focus.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `state` | `dynamic` | — | State returned by create for this docking workspace. |
| `now` | `int` | — | Monotonic time in milliseconds. |
| `focusInsideOverlay` | `bool` | — | Keep the overlay visible while it contains focus. |


**Returns:** True if visibility changed.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L268)
