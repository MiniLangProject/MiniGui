# `MiniGuiLib/binding.ml2`

[Home](README.md) · [Files](Files.md)

Observable properties, change subscriptions and one-way or two-way view bindings.

Package: [`MiniGuiLib.binding`](Package-miniguilib-binding-973830467.md)

Reachable from entry: **no**

## Imports

- `std/ds/list.ml` as `lists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-binding-bind-dynamic-bind-dynamic-source-dynamic-render-dynamic-context-bool-twoway-false-miniguilib-binding-ml2-678019015"></a>
### bind

```ml2
dynamic bind(dynamic source, dynamic render, dynamic context, bool twoWay = false)
```

Subscribe a target renderer and apply the initial source value. Returns a binding token for updates and teardown.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `source` | `dynamic` | — | Observable property to subscribe to or update. |
| `render` | `dynamic` | — | Callback receiving the target context and new value. |
| `context` | `dynamic` | — | Application state passed to callbacks. |
| `twoWay` | `bool` | <code>false</code> | Allow edits to flow back into the source. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L151)

- [MiniGuiLib.binding.Binding](Type-miniguilib-binding-binding-1088946648.md) — struct
<a id="function-function-miniguilib-binding-finishnotification-bool-finishnotification-dynamic-source-miniguilib-binding-ml2-815185330"></a>
### finishNotification

```ml2
bool finishNotification(dynamic source)
```

Internal helper. Clear the guard after notifying subscribers.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `source` | `dynamic` | — | Observable property to subscribe to or update. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L100)

<a id="function-function-miniguilib-binding-finishwrite-bool-finishwrite-dynamic-binding-miniguilib-binding-ml2-1926385834"></a>
### finishWrite

```ml2
bool finishWrite(dynamic binding)
```

Internal helper. Release the binding's feedback guard.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `binding` | `dynamic` | — | Active source-to-view connection. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L128)

<a id="function-function-miniguilib-binding-instantiate-dynamic-instantiate-dynamic-templates-string-kind-dynamic-model-miniguilib-binding-ml2-1944368388"></a>
### instantiate

```ml2
dynamic instantiate(dynamic templates, string kind, dynamic model)
```

Select a view factory by model kind. Returns constructed view or error 7183 if no template matches.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `templates` | `dynamic` | — | View templates in lookup order. |
| `kind` | `string` | — | Model type selecting the view factory. |
| `model` | `dynamic` | — | Data supplied to the selected factory. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L188)

<a id="function-function-miniguilib-binding-property-dynamic-property-dynamic-initial-dynamic-validate-null-miniguilib-binding-ml2-870007165"></a>
### property

```ml2
dynamic property(dynamic initial, dynamic validate = null)
```

Create a property with optional validation and no listeners. Returns an observable property.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `initial` | `dynamic` | — | Initial property value. |
| `validate` | `dynamic` | <code>null</code> | Optional predicate run before committing a change. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L59)

- [MiniGuiLib.binding.Property](Type-miniguilib-binding-property-1757298982.md) — struct
<a id="function-function-miniguilib-binding-set-dynamic-set-dynamic-source-dynamic-value-miniguilib-binding-ml2-1405701203"></a>
### set

```ml2
dynamic set(dynamic source, dynamic value)
```

Validate a new value before updating the source and notifying its subscribers. Returns true on success, or error 7183 for an invalid update.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `source` | `dynamic` | — | Observable property to subscribe to or update. |
| `value` | `dynamic` | — | Proposed property or target value. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L110)

<a id="function-function-miniguilib-binding-subscribe-dynamic-subscribe-dynamic-source-dynamic-callback-dynamic-context-miniguilib-binding-ml2-105064153"></a>
### subscribe

```ml2
dynamic subscribe(dynamic source, dynamic callback, dynamic context)
```

Register a callback and its context for source changes. Returns a subscription token for unsubscribe.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `source` | `dynamic` | — | Observable property to subscribe to or update. |
| `callback` | `dynamic` | — | Function to invoke with the associated state. |
| `context` | `dynamic` | — | Application state passed to callbacks. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L69)

- [MiniGuiLib.binding.Subscription](Type-miniguilib-binding-subscription-1924200378.md) — struct
<a id="function-function-miniguilib-binding-synctarget-dynamic-synctarget-dynamic-binding-dynamic-value-miniguilib-binding-ml2-1078477467"></a>
### syncTarget

```ml2
dynamic syncTarget(dynamic binding, dynamic value)
```

Render the source value while suppressing recursive writes. Returns the result of the rendering callback.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `binding` | `dynamic` | — | Active source-to-view connection. |
| `value` | `dynamic` | — | Proposed property or target value. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L138)

- [MiniGuiLib.binding.Template](Type-miniguilib-binding-template-134965717.md) — struct
<a id="function-function-miniguilib-binding-unbind-bool-unbind-dynamic-binding-miniguilib-binding-ml2-89424102"></a>
### unbind

```ml2
bool unbind(dynamic binding)
```

Release the subscription associated with a binding.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `binding` | `dynamic` | — | Active source-to-view connection. |


**Returns:** True if a subscription was removed.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L175)

<a id="function-function-miniguilib-binding-unsubscribe-bool-unsubscribe-dynamic-subscription-miniguilib-binding-ml2-1440794376"></a>
### unsubscribe

```ml2
bool unsubscribe(dynamic subscription)
```

Remove an active listener and deactivate its token.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `subscription` | `dynamic` | — | Token returned by subscribe. |


**Returns:** True if a subscription was removed.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L79)

<a id="function-function-miniguilib-binding-updatesource-dynamic-updatesource-dynamic-binding-dynamic-value-miniguilib-binding-ml2-1126546927"></a>
### updateSource

```ml2
dynamic updateSource(dynamic binding, dynamic value)
```

Call from the control's edit event. Renders occurring because of a source update may synchronously fire that event, which is intentionally ignored. Propagate an edit through a two-way binding. Returns the result of the source update or rejection.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `binding` | `dynamic` | — | Active source-to-view connection. |
| `value` | `dynamic` | — | Proposed property or target value. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L165)
