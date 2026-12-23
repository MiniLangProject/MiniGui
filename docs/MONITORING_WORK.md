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
