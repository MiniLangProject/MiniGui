# Monitoring work log

This file records past validation milestones. See the [current monitoring
guide](MONITORING.md) and [documentation checks](documentation.md) for 0.7.1.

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

## Windows verification of c2306f8
All ten default system-only tests passed on Windows x64 with the MiniCrypTool2
pin of MiniLangCompilerPy 1.3.37 (c5568e97). The 100000 integer append test
counted zero allocation requests. This run measured 563 ms vs 31 ms in the
offscreen GDI test. The gallery parses as XML and its percent axis runs from
zero to 100. No Linux, interactive desktop or application overhead claim.
Next, pin the documented revision in MiniCrypTool2 and test its native DLLs.
For local reproduction use ./tests/presentation/run.ps1 -Compiler $mlc -StandardLibrary $m.
Keep full-frame present until a window benchmark justifies partial presentation.

## 0.5.0 source checkpoint
Prepared version metadata and release notes. The SDK now includes the
presentation tests and gallery referenced from the monitoring guide.
Windows system-only tests and the MiniCrypTool2 DLL integration previously
passed for the library sources in 67b9b0a. The release package and its new
contents have not yet been built or tested. No packaging failure observed.
Next, in a clean checkout of this commit, run ./native/windows/build.ps1,
wsl.exe -d Ubuntu --exec bash native/linux/build.sh and
./tools/package-release.ps1 -Compiler $mlc -IncludeLinux. Verify both
generators and the manifest from an extracted archive before publication.

## Process-local snapshots, 2026-12-24

Added an optional Windows 8.1+ x64 PSS thread query with Toolhelp fallback.
Checked signatures and structure offsets against the installed 10.0.26100.0
Windows SDK. New code untested. Next run the contract with the pinned compiler
and std directory in PowerShell, then compare counter costs.

```powershell
python $mlc tests/presentation/thread_snapshot_contract.ml2 tests/tmp/presentation/thread_snapshot_contract.exe --target windows-x64 -DMINIGUI_SYSTEM_ONLY=1 -I $m -I .
./tests/tmp/presentation/thread_snapshot_contract.exe --measure
```

### Windows validation

On Windows 11 Pro x64, MiniLangCompilerPy 1.3.37 built and ran all eleven
programs in `./tests/presentation/run.ps1 -Compiler $mlc -StandardLibrary $m`
at 194c553. The new native contract checked ownership, a live worker and
its disappearance. Three further runs of the microbenchmark above used
30 Toolhelp count calls and 1,000 PSS count calls each. Dividing the CPU
totals by the repeat counts gave 18.75–21.88 ms per Toolhelp count and
0.0625 ms per process-local count. The time counter advances in coarse
increments. These measurements do not predict the CPU cost on other hosts.
The query-failure fallback and older versions of Windows were not exercised.

## Linux procfs diagnostics

Added bounded self-only reads for process and thread counters on Linux x64.
Private commit and stack ranges report unavailable. Extended the diagnostics
contract to check Linux thread identities and unsupported fields.
Source reviewed. Untested. Next compile and run counters_contract.ml2
with the pinned compiler and --target linux-x64 under Ubuntu.

The first Linux compile rejected int(string). Parse the unsigned decimal
fields directly. The worker now reports its OS identity from inside its
entry point. Reviewed source. Retry counters_contract on Linux.

The native counters contract passed on Ubuntu under WSL2 and on Windows x64
at caa6679. The Ubuntu test read real procfs CPU, resident memory and I/O
counters and identified both the caller and a live worker. To repeat, use
`--target linux-x64` with the counters_contract compile above. App-level
timings belong in MiniCrypTool2's Task Manager documentation.

## 0.6.0 release checkpoint

Updated the SDK version and release notes. The new archive is untested.
Next build `native/linux/build.sh`, run
`tools/package-release.ps1 -Compiler $mlc -IncludeLinux` and check both CLI
tools and the diagnosis contracts in an extracted copy of the archive.

The first archive passed the Windows presentation suite and Linux
diagnostics contract, but the Linux snapshot test expected unsupported
status even though the portable wrapper delegates to procfs. Updated
that test. The SDK runtime sources and app dependency are unchanged.
Rebuild the archive and rerun the extracted checks before publishing.

Published [MiniGui 0.6.0](https://github.com/MiniLangProject/MiniGui/releases/tag/v0.6.0)
from 6366e84 after verifying both packaged command-line tools, eleven
Windows presentation programs and the Linux diagnostics, snapshot,
history and chart programs from an extracted SDK. Verified all runtime
hashes in BUILD_INFO.json and both uploaded asset digests. The ZIP
SHA-256 is fbbc94a8c6a02ebf007ee779a254bb2a200eeeadef6b70de92f3b6640bab8a4b.
The chart program takes an output SVG path as its argument.
