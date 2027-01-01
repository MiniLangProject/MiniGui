# `MiniGuiLib/automation.ml2`

[Home](README.md) · [Files](Files.md)

Publish accessible controls to UI Automation or AT-SPI on the surface thread.

Package: [`MiniGuiLib.automation`](Package-miniguilib-automation-1198682865.md)

Reachable from entry: **no**

## Imports

- `automation_windows.ml2` as `automationBackend` → [MiniGuiLib/automation_windows.ml2](File-miniguilib-automation-windows-ml2-1315873907.md)

## Declarations

<a id="function-function-miniguilib-automation-create-dynamic-create-dynamic-surfacewindow-dynamic-focuschanged-null-dynamic-context-null-miniguilib-automation-ml2-544004466"></a>
### create

```ml2
dynamic create(dynamic surfaceWindow, dynamic focusChanged = null, dynamic context = null)
```

Connect an open surface to its native accessibility provider. Returns provider state or error 7186 when unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `surfaceWindow` | `dynamic` | — | Open native presentation window. |
| `focusChanged` | `dynamic` | <code>null</code> | Callback notified when the accessibility focus changes. |
| `context` | `dynamic` | <code>null</code> | Application state passed to callbacks. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation.ml2#L17)

<a id="function-function-miniguilib-automation-drain-int-drain-dynamic-automation-int-budget-32-miniguilib-automation-ml2-554329957"></a>
### drain

```ml2
int drain(dynamic automation, int budget = 32)
```

Dispatch a bounded batch of native focus and invoke requests.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `budget` | `int` | <code>32</code> | Maximum number of callbacks to process this pass. |


**Returns:** Number of requests processed.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation.ml2#L44)

<a id="function-function-miniguilib-automation-publish-dynamic-publish-dynamic-automation-dynamic-root-string-focused-miniguilib-automation-ml2-490224459"></a>
### publish

```ml2
dynamic publish(dynamic automation, dynamic root, string focused = "")
```

Replace the accessible tree and identify the focused element. Returns true after committing the tree, or error 7186.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `automation` | `dynamic` | — | Accessibility provider for the target surface. |
| `root` | `dynamic` | — | Root of the tree to traverse. |
| `focused` | `string` | <code>&#34;&#34;</code> | Identifier of the focused element, or empty for none. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/automation.ml2#L31)
