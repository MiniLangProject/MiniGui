# `MiniGuiLib/diagnostics_windows.ml2`

[Home](README.md) · [Files](Files.md)

Windows implementation. On-demand CPU, memory, I/O and thread counters for the current process.

Package: [`MiniGuiLib.diagnostics_windows`](Package-miniguilib-diagnostics-windows-423718944.md)

Reachable from entry: **no**

## Imports

- `std/bytes.ml` as `raw` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `std/ds/list.ml` as `lists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency
- `std/process.ml` as `process` → `../MiniLangCompilerML/std/process.ml` — external dependency
- `std/time.ml` as `clock` → `../MiniLangCompilerML/std/time.ml` — external dependency

## Declarations

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-closehandle-extern-bool-closehandle-ptr-handle-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-1235485797"></a>
### CloseHandle

```ml2
extern bool CloseHandle(ptr handle) from "kernel32.dll"
```

Bind CloseHandle from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — | Native resource handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L81)

- [MiniGuiLib.diagnostics_windows.CpuTimes](Type-miniguilib-diagnostics-windows-cputimes-1736367242.md) — struct
<a id="extern_function-extern-function-miniguilib-diagnostics-windows-createtoolhelp32snapshot-extern-ptr-createtoolhelp32snapshot-u32-flags-u32-pid-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-223565065"></a>
### CreateToolhelp32Snapshot

```ml2
extern ptr CreateToolhelp32Snapshot(u32 flags, u32 pid) from "kernel32.dll"
```

Bind CreateToolhelp32Snapshot from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `flags` | `u32` | — | Option bits defined by this entry point. |
| `pid` | `u32` | — | Native process identifier. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L87)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-getactiveprocessorcount-extern-u32-getactiveprocessorcount-u32-group-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-2129375476"></a>
### GetActiveProcessorCount

```ml2
extern u32 GetActiveProcessorCount(u32 group) from "kernel32.dll"
```

Win64 passes WORD in the low bits of the first integer argument. Bind GetActiveProcessorCount from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `group` | `u32` | — | Processor group to count. |


**Returns:** Unsigned status, identifier or count from GetActiveProcessorCount.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L41)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-getcurrentprocess-extern-ptr-getcurrentprocess-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-1836210773"></a>
### GetCurrentProcess

```ml2
extern ptr GetCurrentProcess() from "kernel32.dll"
```

Bind GetCurrentProcess from kernel32.dll for diagnostics windows.


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L13)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-getcurrentthreadid-extern-u32-getcurrentthreadid-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-1223668069"></a>
### GetCurrentThreadId

```ml2
extern u32 GetCurrentThreadId() from "kernel32.dll"
```

Identify the calling Windows thread for CPU sampling.


**Returns:** Unsigned status, identifier or count from GetCurrentThreadId.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L17)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-getcurrentthreadstacklimits-extern-void-getcurrentthreadstacklimits-bytes-low-bytes-high-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-1927389977"></a>
### GetCurrentThreadStackLimits

```ml2
extern void GetCurrentThreadStackLimits(bytes low, bytes high) from "kernel32.dll"
```

Bind GetCurrentThreadStackLimits from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `low` | `bytes` | — | Output lower address of the stack. |
| `high` | `bytes` | — | Output upper address of the stack. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L46)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-getlasterror-extern-u32-getlasterror-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-20905493"></a>
### GetLastError

```ml2
extern u32 GetLastError() from "kernel32.dll"
```

Bind GetLastError from kernel32.dll for diagnostics windows.


**Returns:** Unsigned status, identifier or count from GetLastError.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L115)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-getprocessidofthread-extern-u32-getprocessidofthread-ptr-handle-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-1698332961"></a>
### GetProcessIdOfThread

```ml2
extern u32 GetProcessIdOfThread(ptr handle) from "kernel32.dll"
```

Bind GetProcessIdOfThread from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — | Native resource handle. |


**Returns:** Unsigned status, identifier or count from GetProcessIdOfThread.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L76)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-getprocessiocounters-extern-bool-getprocessiocounters-ptr-owner-bytes-data-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-701315775"></a>
### GetProcessIoCounters

```ml2
extern bool GetProcessIoCounters(ptr owner, bytes data) from "kernel32.dll"
```

Bind GetProcessIoCounters from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — | Native owner handle. |
| `data` | `bytes` | — | Native structure for the requested operation. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L35)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-getprocesstimes-extern-bool-getprocesstimes-ptr-owner-bytes-created-bytes-exited-bytes-kernel-bytes-user-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-1192680563"></a>
### GetProcessTimes

```ml2
extern bool GetProcessTimes(ptr owner, bytes created, bytes exited, bytes kernel, bytes user) from "kernel32.dll"
```

Bind GetProcessTimes from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — | Native owner handle. |
| `created` | `bytes` | — | Output creation time. |
| `exited` | `bytes` | — | Output exit time. |
| `kernel` | `bytes` | — | Output kernel time in 100 ns units. |
| `user` | `bytes` | — | Output user-mode time in 100 ns units. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L55)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-getthreadtimes-extern-bool-getthreadtimes-ptr-handle-bytes-created-bytes-exited-bytes-kernel-bytes-user-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-683260182"></a>
### GetThreadTimes

```ml2
extern bool GetThreadTimes(ptr handle, bytes created, bytes exited, bytes kernel, bytes user) from "kernel32.dll"
```

Bind GetThreadTimes from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — | Native resource handle. |
| `created` | `bytes` | — | Output creation time. |
| `exited` | `bytes` | — | Output exit time. |
| `kernel` | `bytes` | — | Output kernel time in 100 ns units. |
| `user` | `bytes` | — | Output user-mode time in 100 ns units. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L64)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-globalmemorystatusex-extern-bool-globalmemorystatusex-bytes-data-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-444848742"></a>
### GlobalMemoryStatusEx

```ml2
extern bool GlobalMemoryStatusEx(bytes data) from "kernel32.dll"
```

Bind GlobalMemoryStatusEx from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `data` | `bytes` | — | Native structure for the requested operation. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L29)

- [MiniGuiLib.diagnostics_windows.IoCounters](Type-miniguilib-diagnostics-windows-iocounters-1171940419.md) — struct
<a id="extern_function-extern-function-miniguilib-diagnostics-windows-k32getprocessmemoryinfo-extern-bool-k32getprocessmemoryinfo-ptr-owner-bytes-data-u32-size-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-67787632"></a>
### K32GetProcessMemoryInfo

```ml2
extern bool K32GetProcessMemoryInfo(ptr owner, bytes data, u32 size) from "kernel32.dll"
```

Bind K32GetProcessMemoryInfo from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — | Native owner handle. |
| `data` | `bytes` | — | Native structure for the requested operation. |
| `size` | `u32` | — | Buffer or structure size as defined by the native call. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L24)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-openthread-extern-ptr-openthread-u32-access-bool-inherit-u32-id-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-205282521"></a>
### OpenThread

```ml2
extern ptr OpenThread(u32 access, bool inherit, u32 id) from "kernel32.dll"
```

Bind OpenThread from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `access` | `u32` | — | Requested native access rights. |
| `inherit` | `bool` | — | Allow inheritance of eligible handles. |
| `id` | `u32` | — | Stable identifier used for lookup. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L71)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-process32firstw-extern-bool-process32firstw-ptr-snapshot-bytes-data-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-427833886"></a>
### Process32FirstW

```ml2
extern bool Process32FirstW(ptr snapshot, bytes data) from "kernel32.dll"
```

Bind Process32FirstW from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `snapshot` | `ptr` | — | Open process snapshot. |
| `data` | `bytes` | — | Native structure for the requested operation. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L93)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-process32nextw-extern-bool-process32nextw-ptr-snapshot-bytes-data-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-819828698"></a>
### Process32NextW

```ml2
extern bool Process32NextW(ptr snapshot, bytes data) from "kernel32.dll"
```

Bind Process32NextW from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `snapshot` | `ptr` | — | Open process snapshot. |
| `data` | `bytes` | — | Native structure for the requested operation. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L99)

<a id="function-function-miniguilib-diagnostics-windows-processcputimes-dynamic-processcputimes-miniguilib-diagnostics-windows-ml2-390349079"></a>
### processCpuTimes

```ml2
dynamic processCpuTimes()
```

Windows backend. Sample cumulative kernel and user time for this process. Returns a timestamped CpuTimes record or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L238)

<a id="function-function-miniguilib-diagnostics-windows-processio-dynamic-processio-miniguilib-diagnostics-windows-ml2-1312272587"></a>
### processIo

```ml2
dynamic processIo()
```

Windows backend. Read cumulative I/O byte counters for this process. Returns an IoCounters sample or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L192)

<a id="function-function-miniguilib-diagnostics-windows-processmemory-dynamic-processmemory-miniguilib-diagnostics-windows-ml2-1115566551"></a>
### processMemory

```ml2
dynamic processMemory()
```

Windows backend. Query resident and peak memory of this process in bytes. Returns a ProcessMemory sample or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L170)

- [MiniGuiLib.diagnostics_windows.ProcessMemory](Type-miniguilib-diagnostics-windows-processmemory-1321298416.md) — struct
<a id="function-function-miniguilib-diagnostics-windows-processorcount-dynamic-processorcount-miniguilib-diagnostics-windows-ml2-234771603"></a>
### processorCount

```ml2
dynamic processorCount()
```

Windows backend. Count the active logical processors for CPU normalization. Returns a positive processor count or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L201)

<a id="function-function-miniguilib-diagnostics-windows-processthreadcount-dynamic-processthreadcount-miniguilib-diagnostics-windows-ml2-1257532081"></a>
### processThreadCount

```ml2
dynamic processThreadCount()
```

TH32CS_SNAPPROCESS supplies cntThreads without enumerating system threads. Windows backend. Count threads in the current process without retaining a snapshot. Returns a thread count or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L257)

<a id="function-function-miniguilib-diagnostics-windows-processthreads-dynamic-processthreads-miniguilib-diagnostics-windows-ml2-1780095957"></a>
### processThreads

```ml2
dynamic processThreads()
```

TH32CS_SNAPTHREAD is system-wide. Filter before returning any identifiers. Windows backend. Enumerate the current process's live threads. Returns an array of native thread IDs valid at sample time.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L277)

<a id="function-function-miniguilib-diagnostics-windows-readtimes-dynamic-readtimes-dynamic-handle-int-id-bool-thread-miniguilib-diagnostics-windows-ml2-1532402084"></a>
### readTimes

```ml2
dynamic readTimes(dynamic handle, int id, bool thread)
```

Internal helper. Windows backend. Unpack process or thread FILETIME counters for one native handle. Returns a CpuTimes with a creation stamp for lifetime checks.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `dynamic` | — | Native resource handle. |
| `id` | `int` | — | Native thread ID belonging to this process. |
| `thread` | `bool` | — | Select thread counters instead of process counters. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L223)

- [MiniGuiLib.diagnostics_windows.StackLimits](Type-miniguilib-diagnostics-windows-stacklimits-129593710.md) — struct
<a id="function-function-miniguilib-diagnostics-windows-systemmemory-dynamic-systemmemory-miniguilib-diagnostics-windows-ml2-57775005"></a>
### systemMemory

```ml2
dynamic systemMemory()
```

Windows backend. Sample total and available physical memory in bytes. Returns a SystemMemory sample or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L182)

- [MiniGuiLib.diagnostics_windows.SystemMemory](Type-miniguilib-diagnostics-windows-systemmemory-285349644.md) — struct
<a id="extern_function-extern-function-miniguilib-diagnostics-windows-thread32first-extern-bool-thread32first-ptr-snapshot-bytes-data-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-833449874"></a>
### Thread32First

```ml2
extern bool Thread32First(ptr snapshot, bytes data) from "kernel32.dll"
```

Bind Thread32First from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `snapshot` | `ptr` | — | Open process snapshot. |
| `data` | `bytes` | — | Native structure for the requested operation. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L105)

<a id="extern_function-extern-function-miniguilib-diagnostics-windows-thread32next-extern-bool-thread32next-ptr-snapshot-bytes-data-from-kernel32-dll-miniguilib-diagnostics-windows-ml2-1360727402"></a>
### Thread32Next

```ml2
extern bool Thread32Next(ptr snapshot, bytes data) from "kernel32.dll"
```

Bind Thread32Next from kernel32.dll for diagnostics windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `snapshot` | `ptr` | — | Open process snapshot. |
| `data` | `bytes` | — | Native structure for the requested operation. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L111)

<a id="function-function-miniguilib-diagnostics-windows-threadcputimes-dynamic-threadcputimes-int-id-miniguilib-diagnostics-windows-ml2-821231567"></a>
### threadCpuTimes

```ml2
dynamic threadCpuTimes(int id)
```

Windows backend. Read cumulative CPU time for a thread belonging to this process. Returns a CpuTimes sample, or an error if the thread is unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `id` | `int` | — | Native thread ID belonging to this process. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L243)

<a id="function-function-miniguilib-diagnostics-windows-threadstacklimits-dynamic-threadstacklimits-miniguilib-diagnostics-windows-ml2-1525400163"></a>
### threadStackLimits

```ml2
dynamic threadStackLimits()
```

Windows backend. Query the calling thread's Windows stack bounds. Returns a StackLimits record or an unsupported-platform error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_windows.ml2#L210)
