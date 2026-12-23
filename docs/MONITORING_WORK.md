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
