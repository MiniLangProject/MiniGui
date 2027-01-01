# `MiniGuiLib/diagnostics.ml2`

[Home](README.md) · [Files](Files.md)

On-demand CPU, memory, I/O and thread counters for the current process.

Package: [`MiniGuiLib.diagnostics`](Package-miniguilib-diagnostics-854349622.md)

Reachable from entry: **no**

## Declarations

<a id="function-function-miniguilib-diagnostics-available-bool-available-miniguilib-diagnostics-ml2-2128558670"></a>
### available

```ml2
bool available()
```

Test whether this target implements process diagnostics.


**Returns:** True on Windows and Linux.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L56)

<a id="function-function-miniguilib-diagnostics-cpupercent-dynamic-cpupercent-dynamic-before-dynamic-after-int-processors-1-miniguilib-diagnostics-ml2-1086168204"></a>
### cpuPercent

```ml2
dynamic cpuPercent(dynamic before, dynamic after, int processors = 1)
```

100% = one logical processor by default. Pass processorCount() for machine share. Compare CPU samples from the same lifetime over a positive elapsed interval. Returns percent of one processor by default, or error 7192 for incompatible samples.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `before` | `dynamic` | — | Earlier sample for the same lifetime. |
| `after` | `dynamic` | — | Later sample for the same lifetime. |
| `processors` | `int` | <code>1</code> | Number of logical CPUs used as the denominator. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L99)

<a id="function-function-miniguilib-diagnostics-currentthreadid-int-currentthreadid-miniguilib-diagnostics-ml2-2027533947"></a>
### currentThreadId

```ml2
int currentThreadId()
```

Read the calling thread's operating system identity.


**Returns:** Native thread ID or -1 on unsupported systems.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L62)

<a id="function-function-miniguilib-diagnostics-processcputimes-dynamic-processcputimes-miniguilib-diagnostics-ml2-695798683"></a>
### processCpuTimes

```ml2
dynamic processCpuTimes()
```

Sample cumulative kernel and user time for this process. Returns error 7190 on unsupported targets.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L80)

<a id="function-function-miniguilib-diagnostics-processio-dynamic-processio-miniguilib-diagnostics-ml2-1226760135"></a>
### processIo

```ml2
dynamic processIo()
```

Read cumulative I/O byte counters for this process. Returns error 7190 on unsupported targets.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L71)

<a id="function-function-miniguilib-diagnostics-processmemory-dynamic-processmemory-miniguilib-diagnostics-ml2-2021415843"></a>
### processMemory

```ml2
dynamic processMemory()
```

Query resident and peak memory of this process in bytes. Returns error 7190 on unsupported targets.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L65)

<a id="function-function-miniguilib-diagnostics-processorcount-dynamic-processorcount-miniguilib-diagnostics-ml2-860800495"></a>
### processorCount

```ml2
dynamic processorCount()
```

Count the active logical processors for CPU normalization. Returns error 7190 on unsupported targets.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L74)

<a id="function-function-miniguilib-diagnostics-processthreadcount-dynamic-processthreadcount-miniguilib-diagnostics-ml2-492019693"></a>
### processThreadCount

```ml2
dynamic processThreadCount()
```

Count threads in the current process without retaining a snapshot. Returns error 7190 on unsupported targets.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L87)

<a id="function-function-miniguilib-diagnostics-processthreads-dynamic-processthreads-miniguilib-diagnostics-ml2-1397341633"></a>
### processThreads

```ml2
dynamic processThreads()
```

Enumerate the current process's live threads. Returns error 7190 on unsupported targets.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L90)

<a id="function-function-miniguilib-diagnostics-systemmemory-dynamic-systemmemory-miniguilib-diagnostics-ml2-1335829817"></a>
### systemMemory

```ml2
dynamic systemMemory()
```

Sample total and available physical memory in bytes. Returns error 7190 on unsupported targets.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L68)

<a id="function-function-miniguilib-diagnostics-threadcputimes-dynamic-threadcputimes-int-id-miniguilib-diagnostics-ml2-697410919"></a>
### threadCpuTimes

```ml2
dynamic threadCpuTimes(int id)
```

Read cumulative CPU time for a thread belonging to this process. Returns error 7190 on unsupported targets.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `id` | `int` | — | Native thread ID belonging to this process. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L84)

<a id="function-function-miniguilib-diagnostics-threadstacklimits-dynamic-threadstacklimits-miniguilib-diagnostics-ml2-804683567"></a>
### threadStackLimits

```ml2
dynamic threadStackLimits()
```

Report the absence of thread stack bounds on this platform. Returns error 7190 on unsupported targets.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L77)

<a id="function-function-miniguilib-diagnostics-unsupported-dynamic-unsupported-miniguilib-diagnostics-ml2-562439031"></a>
### unsupported

```ml2
dynamic unsupported()
```

Internal helper. Report a request for unavailable process counters. Returns error 7190.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics.ml2#L59)
