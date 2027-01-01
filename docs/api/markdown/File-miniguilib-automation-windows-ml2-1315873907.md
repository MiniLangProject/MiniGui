# `MiniGuiLib/automation_windows.ml2`

[Home](README.md) · [Files](Files.md)

Windows implementation. Publish accessible controls to UI Automation or AT-SPI on the surface thread.

Package: [`MiniGuiLib.automation_windows`](Package-miniguilib-automation-windows-363660015.md)

Reachable from entry: **no**

## Imports

- `automation_tree.ml2` as `automationTree` → [MiniGuiLib/automation_tree.ml2](File-miniguilib-automation-tree-ml2-1556222928.md)
- `std/bytes.ml` as `bin` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `std/ds/hashmap.ml` as `maps` → `../MiniLangCompilerML/std/ds/hashmap.ml` — external dependency
- `std/ds/list.ml` as `lists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-automation-windows-add-bool-add-dynamic-automation-int-id-int-parent-dynamic-element-int-flags-miniguilib-automation-windows-ml2-1944381634"></a>
### add

```ml2
bool add(dynamic automation, int id, int parent, dynamic element, int flags)
```

Internal helper. Windows backend. Append one element to the native provider's staged tree.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `id` | `int` | — | Numeric provider ID for this element. |
| `parent` | `int` | — | Native ID of the containing element. |
| `element` | `dynamic` | — | Node to expose to assistive technology. |
| `flags` | `int` | — | Native option bits. |


**Returns:** True when the provider accepted the node.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L113)

- [MiniGuiLib.automation_windows.Automation](Type-miniguilib-automation-windows-automation-980820644.md) — struct
<a id="function-function-miniguilib-automation-windows-create-dynamic-create-dynamic-surfacewindow-dynamic-focuschanged-null-dynamic-context-null-miniguilib-automation-windows-ml2-468770894"></a>
### create

```ml2
dynamic create(dynamic surfaceWindow, dynamic focusChanged = null, dynamic context = null)
```

Windows backend. Connect an open surface to its native accessibility provider. Returns provider state or error 7186 when unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `surfaceWindow` | `dynamic` | — | Open native presentation window. |
| `focusChanged` | `dynamic` | <code>null</code> | Callback notified when the accessibility focus changes. |
| `context` | `dynamic` | <code>null</code> | Application state passed to callbacks. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L72)

<a id="function-function-miniguilib-automation-windows-drain-int-drain-dynamic-automation-int-budget-32-miniguilib-automation-windows-ml2-1593899413"></a>
### drain

```ml2
int drain(dynamic automation, int budget = 32)
```

Calls MiniLang actions only on the owning UI thread. Windows backend. Dispatch a bounded batch of native focus and invoke requests.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `budget` | `int` | <code>32</code> | Maximum number of callbacks to process this pass. |


**Returns:** Number of requests processed.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L164)

<a id="function-function-miniguilib-automation-windows-grabfocus-dynamic-grabfocus-dynamic-automation-miniguilib-automation-windows-ml2-1252363415"></a>
### grabFocus

```ml2
dynamic grabFocus(dynamic automation)
```

Windows backend. Give the native surface keyboard focus.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L153)

<a id="extern_function-extern-function-miniguilib-automation-windows-mg-uia-add-extern-i32-mg-uia-add-ptr-hwnd-i32-id-i32-parent-i32-role-wstr-name-wstr-description-wstr-automationid-i32-x-i32-y-i32-width-i32-height-u32-flags-from-minigui-desktop-dll-miniguilib-automation-windows-ml2-2109689572"></a>
### mg_uia_add

```ml2
extern i32 mg_uia_add(ptr hwnd, i32 id, i32 parent, i32 role, wstr name, wstr description, wstr automationId, i32 x, i32 y, i32 width, i32 height, u32 flags) from "minigui_desktop.dll"
```

Add one node to the pending accessibility tree.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `hwnd` | `ptr` | — | Native window handle. |
| `id` | `i32` | — | Stable identifier used for lookup. |
| `parent` | `i32` | — | Native parent or parent identifier. |
| `role` | `i32` | — | Native accessibility role. |
| `name` | `wstr` | — | Native name or output buffer for the requested name. |
| `description` | `wstr` | — | Native description or accessible help text. |
| `automationId` | `wstr` | — | Stable control identifier for automation. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `flags` | `u32` | — | Option bits defined by this entry point. |


**Returns:** Signed bridge result from mg_uia_add.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L31)

<a id="extern_function-extern-function-miniguilib-automation-windows-mg-uia-begin-extern-i32-mg-uia-begin-ptr-hwnd-i32-focused-from-minigui-desktop-dll-miniguilib-automation-windows-ml2-1501002712"></a>
### mg_uia_begin

```ml2
extern i32 mg_uia_begin(ptr hwnd, i32 focused) from "minigui_desktop.dll"
```

Start a new accessibility tree publication.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `hwnd` | `ptr` | — | Native window handle. |
| `focused` | `i32` | — | Numeric identity of the focused element. |


**Returns:** Signed bridge result from mg_uia_begin.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L15)

<a id="extern_function-extern-function-miniguilib-automation-windows-mg-uia-commit-extern-i32-mg-uia-commit-ptr-hwnd-from-minigui-desktop-dll-miniguilib-automation-windows-ml2-1866208765"></a>
### mg_uia_commit

```ml2
extern i32 mg_uia_commit(ptr hwnd) from "minigui_desktop.dll"
```

Expose the staged accessibility tree.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `hwnd` | `ptr` | — | Native window handle. |


**Returns:** Signed bridge result from mg_uia_commit.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L37)

<a id="extern_function-extern-function-miniguilib-automation-windows-mg-uia-poll-extern-i32-mg-uia-poll-ptr-hwnd-bytes-output-from-minigui-desktop-dll-miniguilib-automation-windows-ml2-1415788345"></a>
### mg_uia_poll

```ml2
extern i32 mg_uia_poll(ptr hwnd, bytes output) from "minigui_desktop.dll"
```

Read a pending accessibility provider action.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `hwnd` | `ptr` | — | Native window handle. |
| `output` | `bytes` | — | Buffer receiving the native result. |


**Returns:** Signed bridge result from mg_uia_poll.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L43)

<a id="function-function-miniguilib-automation-windows-publish-dynamic-publish-dynamic-automation-dynamic-root-string-focused-miniguilib-automation-windows-ml2-1324689823"></a>
### publish

```ml2
dynamic publish(dynamic automation, dynamic root, string focused = "")
```

Publish client-pixel geometry after layout or focus changes. Windows backend. Replace the accessible tree and identify the focused element. Returns true after committing the tree, or error 7186.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `root` | `dynamic` | — | Root of the tree to traverse. |
| `focused` | `string` | <code>&#34;&#34;</code> | Identifier of the focused element, or empty for none. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L140)

<a id="function-function-miniguilib-automation-windows-roleid-int-roleid-string-role-miniguilib-automation-windows-ml2-1842522662"></a>
### roleId

```ml2
int roleId(string role)
```

Internal helper. Windows backend. Map a control role to its Windows automation type.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `role` | `string` | — | Accessible control role. |


**Returns:** UI Automation control type identifier.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L80)

<a id="extern_function-extern-function-miniguilib-automation-windows-setfocus-extern-ptr-setfocus-ptr-hwnd-from-user32-dll-miniguilib-automation-windows-ml2-2041940180"></a>
### SetFocus

```ml2
extern ptr SetFocus(ptr hwnd) from "user32.dll"
```

Bind SetFocus from user32.dll for automation windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `hwnd` | `ptr` | — | Native window handle. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L48)

<a id="function-function-miniguilib-automation-windows-stableid-int-stableid-dynamic-automation-string-id-miniguilib-automation-windows-ml2-520870651"></a>
### stableId

```ml2
int stableId(dynamic automation, string id)
```

Internal helper. Windows backend. Assign or reuse the native number for an application element ID.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `id` | `string` | — | Numeric provider ID for this element. |


**Returns:** Persistent numeric ID for this provider.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L101)

<a id="function-function-miniguilib-automation-windows-stage-dynamic-stage-dynamic-automation-dynamic-staged-dynamic-seen-dynamic-element-int-id-int-parent-bool-enabled-miniguilib-automation-windows-ml2-1852907041"></a>
### stage

```ml2
dynamic stage(dynamic automation, dynamic staged, dynamic seen, dynamic element, int id, int parent, bool enabled)
```

Internal helper. Windows backend. Validate unique IDs and stage up to 8192 nodes with inherited enabled state. Returns true on success, or error 7186.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `staged` | `dynamic` | — | Nodes collected for the next publication. |
| `seen` | `dynamic` | — | Set of IDs already used by this tree. |
| `element` | `dynamic` | — | Node to expose to assistive technology. |
| `id` | `int` | — | Numeric provider ID for this element. |
| `parent` | `int` | — | Native ID of the containing element. |
| `enabled` | `bool` | — | Whether the parent chain permits input. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_windows.ml2#L129)
