# MiniGui 0.5.0

MiniGui can now plot live measurements on its buffered presentation surface.
The host chooses when to sample and redraw. Importing the modules starts no
background thread or timer.

## What changed

- Read Windows process memory, CPU time, I/O, system memory and thread IDs on
  demand. Inspect CPU time for a thread in the calling process and the stack
  bounds of the current thread. Stack bounds do not measure heap ownership.
- Keep fixed-capacity histories, query time ranges and retain peaks and dips
  when several samples fall in a single pixel column.
- Draw line and filled area plots, sparklines, bars, stacked bars and doughnut
  charts. Use light or dark themes, axes, legends and pointer readouts.
- Batch connected lines and independent segments on Windows. The same
  drawing operations work in SVG recordings and the system-only profile.

## Getting started

The SDK ZIP includes the MiniLang sources, Windows and Linux x64 generators,
native backends, examples, presentation tests and documentation. Use MiniLang
Compiler 1.3.37. The matching SHA-256 file covers the ZIP. `BUILD_INFO.json`
records the source revision, compiler version and hashes of the native backends.

On Linux, grant execute permission with `chmod +x tools/minigui` after
extraction. The charts and histories are portable. OS counter queries
currently require Windows x64 and report unsupported status elsewhere.

See the [monitoring guide](https://github.com/MiniLangProject/MiniGui/blob/v0.5.0/docs/MONITORING.md)
and [runnable gallery](https://github.com/MiniLangProject/MiniGui/blob/v0.5.0/tests/presentation/chart_gallery.ml2).
