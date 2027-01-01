# `MiniGuiLib/thread_snapshot.ml2`

[Home](README.md) · [Files](Files.md)

Process-local Windows thread counts and identifiers from bounded snapshots.

Package: [`MiniGuiLib.thread_snapshot`](Package-miniguilib-thread-snapshot-1457324087.md)

Reachable from entry: **no**

## Imports

- `diagnostics.ml2` as `diag` → [MiniGuiLib/diagnostics.ml2](File-miniguilib-diagnostics-ml2-2104064636.md)

## Declarations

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
