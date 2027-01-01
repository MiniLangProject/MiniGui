# `MiniGuiLib/dispatcher.ml2`

[Home](README.md) · [Files](Files.md)

Bounded thread-safe work queue drained by its creating UI thread.

Package: [`MiniGuiLib.dispatcher`](Package-miniguilib-dispatcher-758068351.md)

Reachable from entry: **no**

## Imports

- `std/ds/list.ml` as `lists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency
- `std/threading.ml` as `threading` → `../MiniLangCompilerML/std/threading.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-dispatcher-cancel-bool-cancel-dynamic-scope-miniguilib-dispatcher-ml2-1127143685"></a>
### cancel

```ml2
bool cancel(dynamic scope)
```

Prevent new posts and discard queued work for a scope.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `scope` | `dynamic` | — | Optional cancellation group associated with this queue. |


**Returns:** True when the lock was acquired and the scope cancelled.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L118)

<a id="function-function-miniguilib-dispatcher-create-dynamic-create-int-capacity-256-miniguilib-dispatcher-ml2-258808414"></a>
### create

```ml2
dynamic create(int capacity = 256)
```

Bind a bounded FIFO queue to the calling thread. Returns a dispatcher, or error 7180 for a nonpositive capacity.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `capacity` | `int` | <code>256</code> | Maximum number of retained entries. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L75)

- [MiniGuiLib.dispatcher.Dispatcher](Type-miniguilib-dispatcher-dispatcher-855035122.md) — struct
<a id="function-function-miniguilib-dispatcher-dispose-bool-dispose-dynamic-dispatcher-miniguilib-dispatcher-ml2-3899136"></a>
### dispose

```ml2
bool dispose(dynamic dispatcher)
```

The owner disposes after all producers have joined. Close the queue lock on the owner thread after producers have stopped.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dispatcher` | `dynamic` | — | Queue owned by the UI thread. |


**Returns:** False on the wrong thread or during a drain.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L191)

<a id="function-function-miniguilib-dispatcher-drain-dynamic-drain-dynamic-dispatcher-int-budget-32-miniguilib-dispatcher-ml2-1882939767"></a>
### drain

```ml2
dynamic drain(dynamic dispatcher, int budget = 32)
```

Worker threads post only. The GUI thread calls drain before polling input. Run callbacks on the owner thread, ignoring nested drains. Returns the number processed, or error 7180 on a foreign thread.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dispatcher` | `dynamic` | — | Queue owned by the UI thread. |
| `budget` | `int` | <code>32</code> | Maximum number of callbacks to process this pass. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L149)

<a id="function-function-miniguilib-dispatcher-finishdrain-bool-finishdrain-dynamic-dispatcher-miniguilib-dispatcher-ml2-1304644120"></a>
### finishDrain

```ml2
bool finishDrain(dynamic dispatcher)
```

Internal helper. Clear the active drain guard after callback processing.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dispatcher` | `dynamic` | — | Queue owned by the UI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L169)

<a id="extern_function-extern-function-miniguilib-dispatcher-getcurrentthreadid-extern-u32-getcurrentthreadid-from-kernel32-dll-miniguilib-dispatcher-ml2-388555613"></a>
### GetCurrentThreadId

```ml2
extern u32 GetCurrentThreadId() from "kernel32.dll"
```

Identify the Windows thread that owns or drains the dispatcher.


**Returns:** Unsigned status, identifier or count from GetCurrentThreadId.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L11)

<a id="function-function-miniguilib-dispatcher-post-dynamic-post-dynamic-dispatcher-dynamic-callback-dynamic-state-dynamic-scope-null-string-key-miniguilib-dispatcher-ml2-19132685"></a>
### post

```ml2
dynamic post(dynamic dispatcher, dynamic callback, dynamic state, dynamic scope = null, string key = "")
```

Enqueue work or replace a pending item with the same scope and nonempty key. Returns false if stopped, full, locked out or given an invalid scope.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dispatcher` | `dynamic` | — | Queue owned by the UI thread. |
| `callback` | `dynamic` | — | Function to invoke with the associated state. |
| `state` | `dynamic` | — | Argument passed to the posted callback. |
| `scope` | `dynamic` | <code>null</code> | Optional cancellation group associated with this queue. |
| `key` | `string` | <code>&#34;&#34;</code> | Nonempty replacement key, or empty for a separate item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L93)

<a id="function-function-miniguilib-dispatcher-scope-dynamic-scope-dynamic-dispatcher-miniguilib-dispatcher-ml2-70597821"></a>
### scope

```ml2
dynamic scope(dynamic dispatcher)
```

Create a cancellable group for queued work. Returns a new scope associated with this dispatcher.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dispatcher` | `dynamic` | — | Queue owned by the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L84)

<a id="function-function-miniguilib-dispatcher-stop-bool-stop-dynamic-dispatcher-miniguilib-dispatcher-ml2-1439789038"></a>
### stop

```ml2
bool stop(dynamic dispatcher)
```

Reject further work and clear the pending queue.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dispatcher` | `dynamic` | — | Queue owned by the UI thread. |


**Returns:** True when the dispatcher was stopped.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L178)

<a id="function-function-miniguilib-dispatcher-take-dynamic-take-dynamic-dispatcher-miniguilib-dispatcher-ml2-207969133"></a>
### take

```ml2
dynamic take(dynamic dispatcher)
```

Remove the oldest queued callback under the dispatcher lock. Returns a work item or null if none can be taken.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dispatcher` | `dynamic` | — | Queue owned by the UI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L136)

<a id="function-function-miniguilib-dispatcher-threadidentity-dynamic-threadidentity-miniguilib-dispatcher-ml2-405230421"></a>
### threadIdentity

```ml2
dynamic threadIdentity()
```

Read the platform identity of the current thread. Returns identity suitable for owner comparisons.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L63)

- [MiniGuiLib.dispatcher.WorkItem](Type-miniguilib-dispatcher-workitem-458677885.md) — struct
- [MiniGuiLib.dispatcher.WorkScope](Type-miniguilib-dispatcher-workscope-1450218714.md) — struct
