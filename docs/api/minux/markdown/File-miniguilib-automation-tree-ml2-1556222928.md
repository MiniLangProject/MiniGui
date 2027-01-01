# `MiniGuiLib/automation_tree.ml2`

[Home](README.md) · [Files](Files.md)

Stable identities and action routing shared by desktop accessibility providers.

Package: [`MiniGuiLib.automation_tree`](Package-miniguilib-automation-tree-162944966.md)

Reachable from entry: **no**

## Imports

- `accessibility.ml2` as `elements` → [MiniGuiLib/accessibility.ml2](File-miniguilib-accessibility-ml2-327834356.md)

## Declarations

<a id="function-function-miniguilib-automation-tree-dispatch-dynamic-dispatch-dynamic-automation-int-id-int-action-dynamic-focus-miniguilib-automation-tree-ml2-813534699"></a>
### dispatch

```ml2
dynamic dispatch(dynamic automation, int id, int action, dynamic focus)
```

Deliver a native action only to an active enabled element.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `id` | `int` | — | Native ID of the action target. |
| `action` | `int` | — | Requested provider operation. |
| `focus` | `dynamic` | — | Callback to focus the native surface. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_tree.ml2#L66)

<a id="function-function-miniguilib-automation-tree-focusid-int-focusid-dynamic-automation-dynamic-root-string-focused-miniguilib-automation-tree-ml2-2079016772"></a>
### focusId

```ml2
int focusId(dynamic automation, dynamic root, string focused)
```

Resolve the enabled focus stop for publication.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `root` | `dynamic` | — | Root of the tree to traverse. |
| `focused` | `string` | — | Identifier of the focused element, or empty for none. |


**Returns:** Numeric focus ID or zero if none qualifies.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_tree.ml2#L25)

<a id="function-function-miniguilib-automation-tree-stableid-int-stableid-dynamic-automation-string-id-miniguilib-automation-tree-ml2-1061351853"></a>
### stableId

```ml2
int stableId(dynamic automation, string id)
```

Assign or reuse the native number for an application element ID.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `id` | `string` | — | Stable application-level element identifier. |


**Returns:** Persistent numeric ID for this provider.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_tree.ml2#L10)

<a id="function-function-miniguilib-automation-tree-stage-dynamic-stage-dynamic-automation-dynamic-staged-dynamic-seen-dynamic-element-int-id-int-parent-bool-enabled-dynamic-append-miniguilib-automation-tree-ml2-223491568"></a>
### stage

```ml2
dynamic stage(dynamic automation, dynamic staged, dynamic seen, dynamic element, int id, int parent, bool enabled, dynamic append)
```

Validate unique IDs and stage up to 8192 nodes with inherited enabled state. Returns true on success, or error 7186.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `staged` | `dynamic` | — | Nodes collected for the next publication. |
| `seen` | `dynamic` | — | Set of IDs already used by this tree. |
| `element` | `dynamic` | — | Node to expose to assistive technology. |
| `id` | `int` | — | Native ID of the staged element. |
| `parent` | `int` | — | Native ID of the parent element. |
| `enabled` | `bool` | — | Whether the parent chain permits input. |
| `append` | `dynamic` | — | Native callback for staging one element. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation_tree.ml2#L43)
