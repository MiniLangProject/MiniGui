# MiniGui 0.6.0

- Linux x64 apps can read process and per-thread CPU time, resident
  memory, system memory, I/O and thread IDs from procfs.
- Windows x64 apps can opt into process-local thread snapshots for
  frequent polling. The new module requires Windows 8.1 or later.
- The diagnostics API exposes the calling thread's native OS ID.

The SDK includes MiniLang sources, examples and the Windows and Linux
backends. Use MiniLang Compiler 1.3.37. The diagnostics API leaves the
sampling schedule to the host. Linux private commit and stack ranges
are unavailable. See the [monitoring guide](docs/MONITORING.md).
