# `MiniGuiLib/diagnostics_linux.ml2`

[Home](README.md) · [Files](Files.md)

Linux implementation. On-demand CPU, memory, I/O and thread counters for the current process.

Package: [`MiniGuiLib.diagnostics_linux`](Package-miniguilib-diagnostics-linux-1278347595.md)

Reachable from entry: **no**

## Imports

- `std/ds/list.ml` as `lists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency
- `std/fs.ml` as `fs` → `../MiniLangCompilerML/std/fs.ml` — external dependency
- `std/io/file.ml` as `files` → `../MiniLangCompilerML/std/io/file.ml` — external dependency
- `std/process.ml` as `process` → `../MiniLangCompilerML/std/process.ml` — external dependency
- `std/string.ml` as `strings` → `../MiniLangCompilerML/std/string.ml` — external dependency
- `std/time.ml` as `clock` → `../MiniLangCompilerML/std/time.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-diagnostics-linux-cputimes-dynamic-cputimes-string-path-int-id-miniguilib-diagnostics-linux-ml2-591255009"></a>
### cpuTimes

```ml2
dynamic cpuTimes(string path, int id)
```

Internal helper. Linux backend. Convert Linux scheduler ticks to 100 ns units. Returns a timestamped CPU sample.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `string` | — | File path for this operation. |
| `id` | `int` | — | Native thread ID belonging to this process. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L121)

- [MiniGuiLib.diagnostics_linux.CpuTimes](Type-miniguilib-diagnostics-linux-cputimes-747861555.md) — struct
<a id="function-function-miniguilib-diagnostics-linux-decimal-int-decimal-string-field-miniguilib-diagnostics-linux-ml2-1753886488"></a>
### decimal

```ml2
int decimal(string field)
```

Internal helper. Linux backend. Parse a decimal procfs counter.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `field` | `string` | — | Decimal field from procfs. |


**Returns:** Parsed counter or error 7191 for invalid input.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L68)

<a id="function-function-miniguilib-diagnostics-linux-field-int-field-dynamic-lines-string-key-miniguilib-diagnostics-linux-ml2-1401229225"></a>
### field

```ml2
int field(dynamic lines, string key)
```

Internal helper. Linux backend. Extract the first numeric value following a named procfs label.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `lines` | `dynamic` | — | Lines from the relevant procfs file. |
| `key` | `string` | — | Field prefix including its delimiter. |


**Returns:** Field value or -1 when missing.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L172)

<a id="extern_function-extern-function-miniguilib-diagnostics-linux-gettid-extern-i32-gettid-from-libc-so-6-miniguilib-diagnostics-linux-ml2-1490283181"></a>
### gettid

```ml2
extern i32 gettid() from "libc.so.6"
```

Read the current kernel thread ID.


**Returns:** Signed bridge result from gettid.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L20)

- [MiniGuiLib.diagnostics_linux.IoCounters](Type-miniguilib-diagnostics-linux-iocounters-1251363390.md) — struct
<a id="function-function-miniguilib-diagnostics-linux-processcputimes-dynamic-processcputimes-miniguilib-diagnostics-linux-ml2-929650081"></a>
### processCpuTimes

```ml2
dynamic processCpuTimes()
```

Linux backend. Sample cumulative kernel and user time for this process. Returns a timestamped CpuTimes record or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L133)

<a id="function-function-miniguilib-diagnostics-linux-processio-dynamic-processio-miniguilib-diagnostics-linux-ml2-1809128461"></a>
### processIo

```ml2
dynamic processIo()
```

Linux backend. Read cumulative I/O byte counters for this process. Returns an IoCounters sample or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L215)

<a id="function-function-miniguilib-diagnostics-linux-processmemory-dynamic-processmemory-miniguilib-diagnostics-linux-ml2-1501809121"></a>
### processMemory

```ml2
dynamic processMemory()
```

Linux backend. Query resident and peak memory of this process in bytes. Returns a ProcessMemory sample or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L187)

- [MiniGuiLib.diagnostics_linux.ProcessMemory](Type-miniguilib-diagnostics-linux-processmemory-4598895.md) — struct
<a id="function-function-miniguilib-diagnostics-linux-processorcount-dynamic-processorcount-miniguilib-diagnostics-linux-ml2-2134619841"></a>
### processorCount

```ml2
dynamic processorCount()
```

Linux backend. Count the active logical processors for CPU normalization. Returns a positive processor count or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L226)

<a id="function-function-miniguilib-diagnostics-linux-processthreadcount-dynamic-processthreadcount-miniguilib-diagnostics-linux-ml2-430614183"></a>
### processThreadCount

```ml2
dynamic processThreadCount()
```

Linux backend. Count threads in the current process without retaining a snapshot. Returns a thread count or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L147)

<a id="function-function-miniguilib-diagnostics-linux-processthreads-dynamic-processthreads-miniguilib-diagnostics-linux-ml2-1969712219"></a>
### processThreads

```ml2
dynamic processThreads()
```

Linux backend. Enumerate the current process's live threads. Returns an array of native thread IDs valid at sample time.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L155)

<a id="function-function-miniguilib-diagnostics-linux-readproc-dynamic-readproc-string-path-miniguilib-diagnostics-linux-ml2-663898703"></a>
### readProc

```ml2
dynamic readProc(string path)
```

Internal helper. Linux backend. Read a bounded procfs file as bytes. Returns file contents or a diagnostic error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L85)

<a id="function-function-miniguilib-diagnostics-linux-statfields-dynamic-statfields-string-path-miniguilib-diagnostics-linux-ml2-328770549"></a>
### statFields

```ml2
dynamic statFields(string path)
```

Internal helper. Linux backend. Isolate stat fields after the parenthesized process name. Returns the remaining fields in kernel order.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L104)

<a id="extern_function-extern-function-miniguilib-diagnostics-linux-sysconf-extern-i64-sysconf-i32-name-from-libc-so-6-miniguilib-diagnostics-linux-ml2-876507071"></a>
### sysconf

```ml2
extern i64 sysconf(i32 name) from "libc.so.6"
```

Query a numeric host configuration setting.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `name` | `i32` | — | Native name or output buffer for the requested name. |


**Returns:** Native result from sysconf.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L16)

<a id="function-function-miniguilib-diagnostics-linux-systemmemory-dynamic-systemmemory-miniguilib-diagnostics-linux-ml2-599760943"></a>
### systemMemory

```ml2
dynamic systemMemory()
```

Linux backend. Sample total and available physical memory in bytes. Returns a SystemMemory sample or a counter error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L204)

- [MiniGuiLib.diagnostics_linux.SystemMemory](Type-miniguilib-diagnostics-linux-systemmemory-1172075705.md) — struct
<a id="function-function-miniguilib-diagnostics-linux-threadcputimes-dynamic-threadcputimes-int-id-miniguilib-diagnostics-linux-ml2-368945025"></a>
### threadCpuTimes

```ml2
dynamic threadCpuTimes(int id)
```

Linux backend. Read cumulative CPU time for a thread belonging to this process. Returns a CpuTimes sample, or an error if the thread is unavailable.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `id` | `int` | — | Native thread ID belonging to this process. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L138)

<a id="function-function-miniguilib-diagnostics-linux-threadstacklimits-dynamic-threadstacklimits-miniguilib-diagnostics-linux-ml2-2091663125"></a>
### threadStackLimits

```ml2
dynamic threadStackLimits()
```

Linux does not expose a portable stack range through procfs. Returns error 7190.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L235)
