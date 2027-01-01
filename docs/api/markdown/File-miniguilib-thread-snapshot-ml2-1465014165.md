# `MiniGuiLib/thread_snapshot.ml2`

[Home](README.md) · [Files](Files.md)

Process-local Windows thread counts and identifiers from bounded snapshots.

Package: [`MiniGuiLib.thread_snapshot`](Package-miniguilib-thread-snapshot-1457324087.md)

Reachable from entry: **no**

## Imports

- `diagnostics.ml2` as `diag` → [MiniGuiLib/diagnostics.ml2](File-miniguilib-diagnostics-ml2-2104064636.md)
- `diagnostics_windows.ml2` as `win` → [MiniGuiLib/diagnostics_windows.ml2](File-miniguilib-diagnostics-windows-ml2-909776978.md)
- `std/bytes.ml` as `raw` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `std/process.ml` as `process` → `../MiniLangCompilerML/std/process.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-thread-snapshot-capture-dynamic-capture-bool-ids-miniguilib-thread-snapshot-ml2-907436191"></a>
### capture

```ml2
dynamic capture(bool ids)
```

Query a process snapshot and release its walk resources. Returns a thread count or an array of IDs as requested.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ids` | `bool` | — | Collect identifiers as well as a count. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/thread_snapshot.ml2#L58)

<a id="function-function-miniguilib-thread-snapshot-processthreadcount-dynamic-processthreadcount-miniguilib-thread-snapshot-ml2-1409980315"></a>
### processThreadCount

```ml2
dynamic processThreadCount()
```

Keep the existing Toolhelp implementation as a fallback on query errors. Count threads using the Windows snapshot API. Returns the number of threads in the process.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/thread_snapshot.ml2#L91)

<a id="function-function-miniguilib-thread-snapshot-processthreads-dynamic-processthreads-miniguilib-thread-snapshot-ml2-1317398815"></a>
### processThreads

```ml2
dynamic processThreads()
```

Enumerate threads from one Windows process snapshot. Returns an array of process-local thread IDs.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/thread_snapshot.ml2#L102)

<a id="extern_function-extern-function-miniguilib-thread-snapshot-psscapturesnapshot-extern-u32-psscapturesnapshot-ptr-owner-u32-flags-u32-context-bytes-result-from-kernel32-dll-miniguilib-thread-snapshot-ml2-99710186"></a>
### PssCaptureSnapshot

```ml2
extern u32 PssCaptureSnapshot(ptr owner, u32 flags, u32 context, bytes result) from "kernel32.dll"
```

Bind PssCaptureSnapshot from kernel32.dll for thread snapshot.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — | Native owner handle. |
| `flags` | `u32` | — | Option bits defined by this entry point. |
| `context` | `u32` | — | Context flags for thread capture. |
| `result` | `bytes` | — | Output buffer for the native response. |


**Returns:** Unsigned status, identifier or count from PssCaptureSnapshot.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/thread_snapshot.ml2#L19)

<a id="extern_function-extern-function-miniguilib-thread-snapshot-pssfreesnapshot-extern-u32-pssfreesnapshot-ptr-owner-ptr-snapshot-from-kernel32-dll-miniguilib-thread-snapshot-ml2-1881339566"></a>
### PssFreeSnapshot

```ml2
extern u32 PssFreeSnapshot(ptr owner, ptr snapshot) from "kernel32.dll"
```

Bind PssFreeSnapshot from kernel32.dll for thread snapshot.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — | Native owner handle. |
| `snapshot` | `ptr` | — | Open process snapshot. |


**Returns:** Unsigned status, identifier or count from PssFreeSnapshot.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/thread_snapshot.ml2#L25)

<a id="extern_function-extern-function-miniguilib-thread-snapshot-pssquerysnapshot-extern-u32-pssquerysnapshot-ptr-snapshot-u32-kind-bytes-info-u32-size-from-kernel32-dll-miniguilib-thread-snapshot-ml2-759313521"></a>
### PssQuerySnapshot

```ml2
extern u32 PssQuerySnapshot(ptr snapshot, u32 kind, bytes info, u32 size) from "kernel32.dll"
```

Bind PssQuerySnapshot from kernel32.dll for thread snapshot.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `snapshot` | `ptr` | — | Open process snapshot. |
| `kind` | `u32` | — | Type or operation discriminator. |
| `info` | `bytes` | — | Native information structure. |
| `size` | `u32` | — | Buffer or structure size as defined by the native call. |


**Returns:** Unsigned status, identifier or count from PssQuerySnapshot.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/thread_snapshot.ml2#L33)

<a id="extern_function-extern-function-miniguilib-thread-snapshot-psswalkmarkercreate-extern-u32-psswalkmarkercreate-ptr-allocator-bytes-result-from-kernel32-dll-miniguilib-thread-snapshot-ml2-163429268"></a>
### PssWalkMarkerCreate

```ml2
extern u32 PssWalkMarkerCreate(ptr allocator, bytes result) from "kernel32.dll"
```

Bind PssWalkMarkerCreate from kernel32.dll for thread snapshot.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `allocator` | `ptr` | — | Optional snapshot marker allocator. |
| `result` | `bytes` | — | Output buffer for the native response. |


**Returns:** Unsigned status, identifier or count from PssWalkMarkerCreate.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/thread_snapshot.ml2#L39)

<a id="extern_function-extern-function-miniguilib-thread-snapshot-psswalkmarkerfree-extern-u32-psswalkmarkerfree-ptr-marker-from-kernel32-dll-miniguilib-thread-snapshot-ml2-1557089507"></a>
### PssWalkMarkerFree

```ml2
extern u32 PssWalkMarkerFree(ptr marker) from "kernel32.dll"
```

Bind PssWalkMarkerFree from kernel32.dll for thread snapshot.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `marker` | `ptr` | — | Cursor for walking a process snapshot. |


**Returns:** Unsigned status, identifier or count from PssWalkMarkerFree.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/thread_snapshot.ml2#L44)

<a id="extern_function-extern-function-miniguilib-thread-snapshot-psswalksnapshot-extern-u32-psswalksnapshot-ptr-snapshot-u32-kind-ptr-marker-bytes-entry-u32-size-from-kernel32-dll-miniguilib-thread-snapshot-ml2-1127212845"></a>
### PssWalkSnapshot

```ml2
extern u32 PssWalkSnapshot(ptr snapshot, u32 kind, ptr marker, bytes entry, u32 size) from "kernel32.dll"
```

Bind PssWalkSnapshot from kernel32.dll for thread snapshot.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `snapshot` | `ptr` | — | Open process snapshot. |
| `kind` | `u32` | — | Type or operation discriminator. |
| `marker` | `ptr` | — | Cursor for walking a process snapshot. |
| `entry` | `bytes` | — | Buffer receiving one snapshot entry. |
| `size` | `u32` | — | Buffer or structure size as defined by the native call. |


**Returns:** Unsigned status, identifier or count from PssWalkSnapshot.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/thread_snapshot.ml2#L53)
