# `MiniGuiLib/accessibility.ml2`

[Home](README.md) · [Files](Files.md)

Focus traversal and invocation for owner-drawn accessibility trees.

Package: [`MiniGuiLib.accessibility`](Package-miniguilib-accessibility-2122473014.md)

Reachable from entry: **no**

## Declarations

- [MiniGuiLib.accessibility.Element](Type-miniguilib-accessibility-element-460493712.md) — struct
<a id="function-function-miniguilib-accessibility-find-dynamic-find-dynamic-root-string-id-bool-requireenabled-false-miniguilib-accessibility-ml2-1398981970"></a>
### find

```ml2
dynamic find(dynamic root, string id, bool requireEnabled = false)
```

Search depth first, optionally skipping disabled subtrees. Returns the matching element or null.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `root` | `dynamic` | — | Root of the tree to traverse. |
| `id` | `string` | — | Stable identifier used for lookup. |
| `requireEnabled` | `bool` | <code>false</code> | Exclude disabled elements and their descendants. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/accessibility.ml2#L35)

<a id="function-function-miniguilib-accessibility-focusorder-dynamic-focusorder-dynamic-root-miniguilib-accessibility-ml2-1812738066"></a>
### focusOrder

```ml2
dynamic focusOrder(dynamic root)
```

Collect enabled focus stops in tree order. Returns focusable elements in traversal order.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `root` | `dynamic` | — | Root of the tree to traverse. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/accessibility.ml2#L50)

<a id="function-function-miniguilib-accessibility-invoke-dynamic-invoke-dynamic-root-string-id-miniguilib-accessibility-ml2-880909396"></a>
### invoke

```ml2
dynamic invoke(dynamic root, string id)
```

Run the selected element's action with its context. Returns true if an enabled action was called.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `root` | `dynamic` | — | Root of the tree to traverse. |
| `id` | `string` | — | Stable identifier used for lookup. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/accessibility.ml2#L83)

<a id="function-function-miniguilib-accessibility-nextfocus-dynamic-nextfocus-dynamic-root-string-current-bool-reverse-false-miniguilib-accessibility-ml2-1397905090"></a>
### nextFocus

```ml2
dynamic nextFocus(dynamic root, string current, bool reverse = false)
```

Move forward or backward through the circular focus order. Returns the next focus stop, or null for an empty order.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `root` | `dynamic` | — | Root of the tree to traverse. |
| `current` | `string` | — | Identifier that currently has focus. |
| `reverse` | `bool` | <code>false</code> | Traverse in reverse order. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/accessibility.ml2#L64)
