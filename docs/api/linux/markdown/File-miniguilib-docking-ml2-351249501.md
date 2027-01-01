# `MiniGuiLib/docking.ml2`

[Home](README.md) · [Files](Files.md)

Docking model, active panes and serializable workspace layouts.

Package: [`MiniGuiLib.docking`](Package-miniguilib-docking-2066928031.md)

Reachable from entry: **no**

## Imports

- `presentation.ml2` as `geometry` → [MiniGuiLib/presentation.ml2](File-miniguilib-presentation-ml2-2052715206.md)

## Declarations

<a id="function-function-miniguilib-docking-activate-bool-activate-dynamic-workspace-string-id-miniguilib-docking-ml2-1502428390"></a>
### activate

```ml2
bool activate(dynamic workspace, string id)
```

Select one open pane among peers with the same area and mode.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `workspace` | `dynamic` | — | Docking model containing the panes. |
| `id` | `string` | — | Stable identifier used for lookup. |


**Returns:** False for unknown or closed panes.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/docking.ml2#L69)

<a id="function-function-miniguilib-docking-find-dynamic-find-dynamic-workspace-string-id-miniguilib-docking-ml2-1960963151"></a>
### find

```ml2
dynamic find(dynamic workspace, string id)
```

Look up a pane by its stable workspace ID. Returns the matching pane or null.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `workspace` | `dynamic` | — | Docking model containing the panes. |
| `id` | `string` | — | Stable identifier used for lookup. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/docking.ml2#L49)

<a id="function-function-miniguilib-docking-floatbounds-dynamic-floatbounds-dynamic-bounds-miniguilib-docking-ml2-1351540231"></a>
### floatBounds

```ml2
dynamic floatBounds(dynamic bounds)
```

Copy a proposed floating rectangle after checking positive dimensions. Returns an independent rectangle or error 7184.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `bounds` | `dynamic` | — | Rectangle in the parent's coordinate system. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/docking.ml2#L58)

<a id="function-function-miniguilib-docking-move-dynamic-move-dynamic-workspace-string-id-string-area-string-mode-dynamic-bounds-null-miniguilib-docking-ml2-1545055091"></a>
### move

```ml2
dynamic move(dynamic workspace, string id, string area, string mode, dynamic bounds = null)
```

Change a pane's area and mode while preserving a selection in the old group. Returns the updated pane or error 7184 for an invalid transition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `workspace` | `dynamic` | — | Docking model containing the panes. |
| `id` | `string` | — | Stable identifier used for lookup. |
| `area` | `string` | — | Destination edge or document. |
| `mode` | `string` | — | Pane visibility and hosting mode. |
| `bounds` | `dynamic` | <code>null</code> | Rectangle in the parent's coordinate system. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/docking.ml2#L87)

- [MiniGuiLib.docking.Pane](Type-miniguilib-docking-pane-521066501.md) — struct
<a id="function-function-miniguilib-docking-restore-dynamic-restore-dynamic-workspace-dynamic-records-miniguilib-docking-ml2-1017664530"></a>
### restore

```ml2
dynamic restore(dynamic workspace, dynamic records)
```

Apply saved placement records to the current workspace. Returns true after restoration or error 7184.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `workspace` | `dynamic` | — | Docking model containing the panes. |
| `records` | `dynamic` | — | Layout records returned by snapshot. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/docking.ml2#L133)

<a id="function-function-miniguilib-docking-snapshot-dynamic-snapshot-dynamic-workspace-miniguilib-docking-ml2-802247535"></a>
### snapshot

```ml2
dynamic snapshot(dynamic workspace)
```

Plain arrays are suitable for the application's own settings serializer. Capture placement and selection for persistence. Returns an array of pane layout records.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `workspace` | `dynamic` | — | Docking model containing the panes. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/docking.ml2#L116)

<a id="function-function-miniguilib-docking-validarea-bool-validarea-string-area-miniguilib-docking-ml2-262673218"></a>
### validArea

```ml2
bool validArea(string area)
```

Recognize the four dock edges and document area.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `area` | `string` | — | Destination edge or document. |


**Returns:** True for a supported area name.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/docking.ml2#L32)

<a id="function-function-miniguilib-docking-validmode-bool-validmode-string-mode-miniguilib-docking-ml2-1743067360"></a>
### validMode

```ml2
bool validMode(string mode)
```

Recognize docked, autoHide, floating and closed modes.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `mode` | `string` | — | Pane visibility and hosting mode. |


**Returns:** True for a supported pane mode.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/docking.ml2#L40)

- [MiniGuiLib.docking.Workspace](Type-miniguilib-docking-workspace-781414632.md) — struct
