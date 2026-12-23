# Monitoring work log

## Windows counters
Added pull-only Win64 process, thread, stack and system diagnostics and a MiniLang smoke test.
Source reviewed. Not compiled or tested yet. No runtime failure observed.
Next, with $mlc pointing to the pinned mlc_win64.py and $m to its parent, run

```powershell
New-Item -ItemType Directory -Force tests/tmp/presentation
python $mlc tests/presentation/diagnostics.ml2 tests/tmp/presentation/diagnostics.exe --target windows-x64 -DMINIGUI_SYSTEM_ONLY=1 -I $m -I .
./tests/tmp/presentation/diagnostics.exe
```

## Fixed histories
Added fixed rings, interval stats, nearest lookup and chronological per-pixel extrema.
The first diagnostic test used unsupported member increment syntax and the history
test hit a reserved identifier. Both corrected. Individual Win64 smoke runs passed
using the compiler command above with diagnostics and timeseries. 100000 integer
appends reported zero allocation requests. Millisecond ticks were too coarse for timing.
Next, add batched rendering and run tests/presentation/run.ps1.

## Batched drawing
Added polyline, endpoint pairs and baseline fills to the surface, GDI batching
and matching SVG commands. Source reviewed, new drawing code untested.
Next, build recording_contract.ml2 with the command above and pass
tests/tmp/presentation/recording.svg to the resulting program.

## Charts
Recorded paths passed 26 Windows recording assertions. Added chart renderers,
themes, pointer readouts, test gallery and runner entries. New charts untested.
Next run ./tests/presentation/run.ps1 -Compiler $mlc -StandardLibrary $m
and review tests/tmp/presentation/charts.svg.

## Import resolution
The Windows runner passed counters and history then stopped on an ambiguous
timeseries.ml2 import. Renamed the three tests to counters_contract,
history_contract and chart_gallery to separate test and public module names.
The runner updates are untested. Next run ./tests/presentation/run.ps1 -Compiler $mlc -StandardLibrary $m.

## Axis regression and native coverage
All nine system-only Windows programs passed. Inspecting charts.svg revealed a
zero minimum was interpreted as auto scale. Added explicit bound tests and shorter
time labels, plus an offscreen Windows GDI pixel test and comparative timing probe.
Corrections untested. Next run ./tests/presentation/run.ps1 -Compiler $mlc -StandardLibrary $m.

## Worker and edge coverage
The corrected SVG passed the gallery assertions and visual inspection. Offscreen
GDI colors and gaps passed. The first 500 x 300 point stroke probe took 782 ms
separately and 47 ms batched. The new live worker smoke passed in isolation.
Extended flat-series scaling and rounded bar hit tests, added empty and zero
fixtures. Those changes are untested. Next run
./tests/presentation/run.ps1 -Compiler $mlc -StandardLibrary $m.
