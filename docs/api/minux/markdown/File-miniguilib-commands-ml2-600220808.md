# `MiniGuiLib/commands.ml2`

[Home](README.md) · [Files](Files.md)

Scoped command lookup, keyboard gestures and routed input.

Package: [`MiniGuiLib.commands`](Package-miniguilib-commands-71280852.md)

Reachable from entry: **no**

## Declarations

<a id="function-function-miniguilib-commands-canexecute-bool-canexecute-dynamic-scope-string-id-dynamic-parameter-null-miniguilib-commands-ml2-959798479"></a>
### canExecute

```ml2
bool canExecute(dynamic scope, string id, dynamic parameter = null)
```

Evaluate the nearest matching command's optional predicate.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `scope` | `dynamic` | — | First scope in the parent chain. |
| `id` | `string` | — | Command identifier. |
| `parameter` | `dynamic` | <code>null</code> | Argument passed to the command predicate and action. |


**Returns:** True if the action is available.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L63)

- [MiniGuiLib.commands.Command](Type-miniguilib-commands-command-532014879.md) — struct
- [MiniGuiLib.commands.CommandScope](Type-miniguilib-commands-commandscope-516387933.md) — struct
- [MiniGuiLib.commands.Gesture](Type-miniguilib-commands-gesture-1874128769.md) — struct
<a id="function-function-miniguilib-commands-handlekey-dynamic-handlekey-dynamic-scope-dynamic-gestures-dynamic-event-miniguilib-commands-ml2-849415474"></a>
### handleKey

```ml2
dynamic handleKey(dynamic scope, dynamic gestures, dynamic event)
```

Match command keystrokes while preserving ordinary text input. Returns true if a gesture invoked a command.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `scope` | `dynamic` | — | First scope in the parent chain. |
| `gestures` | `dynamic` | — | Key combinations to match in order. |
| `event` | `dynamic` | — | Normalized input or window event. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L91)

- [MiniGuiLib.commands.InputScope](Type-miniguilib-commands-inputscope-2028382502.md) — struct
<a id="function-function-miniguilib-commands-invoke-dynamic-invoke-dynamic-scope-string-id-dynamic-parameter-null-miniguilib-commands-ml2-708759148"></a>
### invoke

```ml2
dynamic invoke(dynamic scope, string id, dynamic parameter = null)
```

Run a resolved command only if its predicate permits it. Returns true if the action ran.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `scope` | `dynamic` | — | First scope in the parent chain. |
| `id` | `string` | — | Command identifier. |
| `parameter` | `dynamic` | <code>null</code> | Argument passed to the command predicate and action. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L76)

<a id="function-function-miniguilib-commands-previewinput-dynamic-previewinput-dynamic-target-dynamic-event-miniguilib-commands-ml2-317183314"></a>
### previewInput

```ml2
dynamic previewInput(dynamic target, dynamic event)
```

Preview follows root-to-target order, followed by bubbling to the root. Run preview handlers from the root down to the target. Returns true if a handler consumed the event.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `target` | `dynamic` | — | Focused input scope. |
| `event` | `dynamic` | — | Normalized input or window event. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L122)

<a id="function-function-miniguilib-commands-resolve-dynamic-resolve-dynamic-scope-string-id-miniguilib-commands-ml2-1216500756"></a>
### resolve

```ml2
dynamic resolve(dynamic scope, string id)
```

Resolve from the focused control towards the active document and application. Find the nearest command by walking up through parent scopes. Returns the command and owning context, or null.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `scope` | `dynamic` | — | First scope in the parent chain. |
| `id` | `string` | — | Command identifier. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L45)

<a id="function-function-miniguilib-commands-routeinput-dynamic-routeinput-dynamic-target-dynamic-event-miniguilib-commands-ml2-1949261324"></a>
### routeInput

```ml2
dynamic routeInput(dynamic target, dynamic event)
```

Preview input and then bubble unhandled events up the scope tree. Returns true if a handler consumed the event.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `target` | `dynamic` | — | Focused input scope. |
| `event` | `dynamic` | — | Normalized input or window event. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L134)
