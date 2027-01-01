# `MiniGuiLib/automation_linux.ml2`

[Home](README.md) · [Files](Files.md)

Linux implementation. Publish accessible controls to UI Automation or AT-SPI on the surface thread.

Package: [`MiniGuiLib.automation_linux`](Package-miniguilib-automation-linux-1603791584.md)

Reachable from entry: **no**

## Imports

- `automation_tree.ml2` as `automationTree` → [MiniGuiLib/automation_tree.ml2](File-miniguilib-automation-tree-ml2-1556222928.md)
- `std/bytes.ml` as `bin` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `std/ds/hashmap.ml` as `maps` → `../MiniLangCompilerML/std/ds/hashmap.ml` — external dependency
- `std/ds/list.ml` as `lists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency
- `surface_linux.ml2` as `gtkSurfaceTypes` → [MiniGuiLib/surface_linux.ml2](File-miniguilib-surface-linux-ml2-832065190.md)

## Declarations

<a id="function-function-miniguilib-automation-linux-add-bool-add-dynamic-automation-int-id-int-parent-dynamic-element-int-flags-miniguilib-automation-linux-ml2-803723608"></a>
### add

```ml2
bool add(dynamic automation, int id, int parent, dynamic element, int flags)
```

Internal helper. Linux backend. Append one element to the native provider's staged tree.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `id` | `int` | — | Numeric provider ID for this element. |
| `parent` | `int` | — | Native ID of the containing element. |
| `element` | `dynamic` | — | Node to expose to assistive technology. |
| `flags` | `int` | — | Native option bits. |


**Returns:** True when the provider accepted the node.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L85)

- [MiniGuiLib.automation_linux.Automation](Type-miniguilib-automation-linux-automation-519663205.md) — struct
<a id="function-function-miniguilib-automation-linux-create-dynamic-create-dynamic-surfacewindow-dynamic-focuschanged-null-dynamic-context-null-miniguilib-automation-linux-ml2-455943110"></a>
### create

```ml2
dynamic create(dynamic surfaceWindow, dynamic focusChanged = null, dynamic context = null)
```

Linux backend. Connect an open surface to its native accessibility provider. Returns provider state or error 7186 when unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `surfaceWindow` | `dynamic` | — | Open native presentation window. |
| `focusChanged` | `dynamic` | <code>null</code> | Callback notified when the accessibility focus changes. |
| `context` | `dynamic` | <code>null</code> | Application state passed to callbacks. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L71)

<a id="function-function-miniguilib-automation-linux-drain-int-drain-dynamic-automation-int-budget-32-miniguilib-automation-linux-ml2-1417593303"></a>
### drain

```ml2
int drain(dynamic automation, int budget = 32)
```

AT-SPI queues requests in GTK. Application callbacks still run in the surface loop. Linux backend. Dispatch a bounded batch of native focus and invoke requests.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `budget` | `int` | <code>32</code> | Maximum number of callbacks to process this pass. |


**Returns:** Number of requests processed.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L122)

<a id="function-function-miniguilib-automation-linux-grabfocus-dynamic-grabfocus-dynamic-automation-miniguilib-automation-linux-ml2-1410309055"></a>
### grabFocus

```ml2
dynamic grabFocus(dynamic automation)
```

Linux backend. Give the native surface keyboard focus.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L111)

<a id="extern_function-extern-function-miniguilib-automation-linux-mgs-atk-add-extern-i32-mgs-atk-add-ptr-surfacewindow-i32-id-i32-parent-cstr-role-cstr-name-cstr-description-cstr-accessibleid-i32-x-i32-y-i32-width-i32-height-u32-flags-from-origin-libminigui-gtk-so-miniguilib-automation-linux-ml2-547547377"></a>
### mgs_atk_add

```ml2
extern i32 mgs_atk_add(ptr surfaceWindow, i32 id, i32 parent, cstr role, cstr name, cstr description, cstr accessibleId, i32 x, i32 y, i32 width, i32 height, u32 flags) from "$ORIGIN/libminigui_gtk.so"
```

Add one node to the pending accessibility tree.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `surfaceWindow` | `ptr` | — | Native presentation surface handle. |
| `id` | `i32` | — | Stable identifier used for lookup. |
| `parent` | `i32` | — | Native parent or parent identifier. |
| `role` | `cstr` | — | Native accessibility role. |
| `name` | `cstr` | — | Native name or output buffer for the requested name. |
| `description` | `cstr` | — | Native description or accessible help text. |
| `accessibleId` | `cstr` | — | Stable name for assistive clients. |
| `x` | `i32` | — | Horizontal client coordinate in pixels. |
| `y` | `i32` | — | Vertical client coordinate in pixels. |
| `width` | `i32` | — | Horizontal extent in pixels. |
| `height` | `i32` | — | Vertical extent in pixels. |
| `flags` | `u32` | — | Option bits defined by this entry point. |


**Returns:** Signed bridge result from mgs_atk_add.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L31)

<a id="extern_function-extern-function-miniguilib-automation-linux-mgs-atk-begin-extern-i32-mgs-atk-begin-ptr-surfacewindow-i32-focused-from-origin-libminigui-gtk-so-miniguilib-automation-linux-ml2-811376838"></a>
### mgs_atk_begin

```ml2
extern i32 mgs_atk_begin(ptr surfaceWindow, i32 focused) from "$ORIGIN/libminigui_gtk.so"
```

Start a new accessibility tree publication.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `surfaceWindow` | `ptr` | — | Native presentation surface handle. |
| `focused` | `i32` | — | Numeric identity of the focused element. |


**Returns:** Signed bridge result from mgs_atk_begin.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L15)

<a id="extern_function-extern-function-miniguilib-automation-linux-mgs-atk-commit-extern-i32-mgs-atk-commit-ptr-surfacewindow-from-origin-libminigui-gtk-so-miniguilib-automation-linux-ml2-2114119025"></a>
### mgs_atk_commit

```ml2
extern i32 mgs_atk_commit(ptr surfaceWindow) from "$ORIGIN/libminigui_gtk.so"
```

Expose the staged accessibility tree.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `surfaceWindow` | `ptr` | — | Native presentation surface handle. |


**Returns:** Signed bridge result from mgs_atk_commit.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L37)

<a id="extern_function-extern-function-miniguilib-automation-linux-mgs-atk-focus-extern-void-mgs-atk-focus-ptr-surfacewindow-from-origin-libminigui-gtk-so-miniguilib-automation-linux-ml2-1162400207"></a>
### mgs_atk_focus

```ml2
extern void mgs_atk_focus(ptr surfaceWindow) from "$ORIGIN/libminigui_gtk.so"
```

Focus the accessible surface.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `surfaceWindow` | `ptr` | — | Native presentation surface handle. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L47)

<a id="extern_function-extern-function-miniguilib-automation-linux-mgs-atk-poll-extern-i32-mgs-atk-poll-ptr-surfacewindow-bytes-output-from-origin-libminigui-gtk-so-miniguilib-automation-linux-ml2-288347413"></a>
### mgs_atk_poll

```ml2
extern i32 mgs_atk_poll(ptr surfaceWindow, bytes output) from "$ORIGIN/libminigui_gtk.so"
```

Read a pending accessibility provider action.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `surfaceWindow` | `ptr` | — | Native presentation surface handle. |
| `output` | `bytes` | — | Buffer receiving the native result. |


**Returns:** Signed bridge result from mgs_atk_poll.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L43)

<a id="function-function-miniguilib-automation-linux-publish-dynamic-publish-dynamic-automation-dynamic-root-string-focused-miniguilib-automation-linux-ml2-770772681"></a>
### publish

```ml2
dynamic publish(dynamic automation, dynamic root, string focused = "")
```

Linux backend. Replace the accessible tree and identify the focused element. Returns true after committing the tree, or error 7186.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `root` | `dynamic` | — | Root of the tree to traverse. |
| `focused` | `string` | <code>&#34;&#34;</code> | Identifier of the focused element, or empty for none. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_linux.ml2#L97)
