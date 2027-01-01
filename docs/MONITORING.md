# Process diagnostics and charts

The counters use Windows APIs or Linux procfs. On MinUX,
`diagnostics.available()` returns `false`. Supply your own samples to the
history and chart modules. The [gallery image](images/charts.png) was rendered
from the [SVG recording test](../tests/presentation/chart_gallery.ml2).

All entry points use MiniLang Modern. The presentation surface works in
the Windows system-only build. No extension-control DLL, timer, sampler
thread, global history or change to the event loop is required.

## Example

```text
import MiniGuiLib.diagnostics as diag;
import MiniGuiLib.timeseries as history;
import MiniGuiLib.charts as charts;
import MiniGuiLib.presentation as layout;

dynamic createView()
{
    dynamic theme = charts.style();
    theme.minimum = 0;
    theme.unit = " MiB";
    dynamic series = history.create(300);
    return [series,theme,[charts.areaChart("Working set",series,0x1767BF,0xE2F0FF)]];
}

dynamic sample(dynamic view, int nowMs)
{
    dynamic reading = diag.processMemory();
    return history.append(view[0],nowMs,reading.workingSet/1048576);
}

dynamic paint(dynamic window, dynamic view, int nowMs, int x, int y)
{
    int first = nowMs-60000;
    if (first < 0) { first = 0; }
    if (nowMs <= first) { return false; }
    return charts.timePlot(window,layout.Rect(10,10,480,220),view[2],
        first,nowMs,view[1],x,y);
}
```

Create a view once. Sample only while visible, for example once a second.
Use the same monotonic clock for appends and painting. A history belongs to
one thread. For slow queries, send the last result through the dispatcher
and append it on the UI thread. Discard stale results after closing the view.
Do not enumerate system threads during paint or hold application locks during
OS calls. Skip failed readings and display unavailable metrics explicitly.

## Linux x64 diagnostics

The same diagnostics API reads the calling process through procfs on Linux.
Process CPU and thread count come from `/proc/self/stat`. Thread IDs and
per-thread CPU come from `/proc/self/task`. The kernel start time allows
`cpuPercent` to reject deltas for reused IDs. Use `currentThreadId()` to
identify the calling Linux thread in a snapshot.

The memory counters read resident and peak resident bytes from
`/proc/self/status`. Private commit is unavailable and returns −1.
`systemMemory()` reads `MemTotal` and `MemAvailable`. Process I/O reports
`rchar` and `wchar`, which include cached and non-disk I/O. Stack ranges
are unavailable. All reads are bounded and snapshot races can make an
individual thread reading unavailable.

## Windows x64 diagnostics

`MiniGuiLib.diagnostics` provides the following synchronous queries.
`diagnostics_windows.ml2` owns the native imports. `available()` reports
backend support. Unsupported targets return error 7190 for OS calls. Query
errors use 7191 or 7192. Catch errors with `try(...)` at the sample boundary.

| Call | Result |
| --- | --- |
| `processMemory()` | Current and peak working set and private commit in bytes (`workingSet`, `peakWorkingSet`, `privateBytes`). |
| `systemMemory()` | Physical `totalBytes` and `availableBytes`. |
| `processIo()` | Cumulative `readBytes`, `writtenBytes` and `otherBytes` across process I/O. |
| `processorCount()` | Active logical processors across all Windows processor groups. |
| `processCpuTimes()`, `threadCpuTimes(id)` | `id`, creation time `created100ns`, CPU times `kernel100ns` and `user100ns`, and monotonic sample time `timestampMs`. |
| `cpuPercent(before,after,processors=1)` | Percentage of one CPU by default. Pass the processor count for system share. Aligned sample types and a positive elapsed interval are required. |
| `processThreadCount()` | Thread count from the process list. |
| `processThreads()` | Native ID array filtered to the caller's PID from a system-wide Toolhelp thread snapshot. Query sparingly. |
| `threadStackLimits()` | Low and high stack addresses of the **calling thread** on Windows 8 and later. They give no exact measure of current stack consumption. |

For frequent sampling on **Windows x64 8.1 or later**, import
`MiniGuiLib.thread_snapshot`. Its `processThreadCount()` and `processThreads()`
use [PssCaptureSnapshot](https://learn.microsoft.com/en-us/windows/win32/api/processsnapshot/nf-processsnapshot-psscapturesnapshot)
with [PSS_CAPTURE_THREADS](https://learn.microsoft.com/en-us/windows/win32/api/processsnapshot/ne-processsnapshot-pss_capture_flags)
for the caller only. They request IDs without cloning memory or capturing
registers. Query errors fall back to the diagnostics functions above.
The optional module loads the PSS entry points directly and requires them
at startup. Importing diagnostics alone retains the older backend.

Each query has its own sample time. IDs can disappear or be recycled. The
thread-time reader checks ownership after opening the handle. CPU deltas
check ID and creation time. The enumeration can already be stale when the
call returns. The backend closes every temporary thread and snapshot handle.
Heap attribution and workspace identities remain with the runtime and host.

## Bounded histories

`timeseries.create(capacity)` accepts 1 through 1,048,576 entries.
`append(series,ms,value)` accepts chronological integer milliseconds in
0..35,184,372,088,831 and finite numeric samples within ±2^58. Equal timestamps
replace the last value. At capacity the oldest slot is reused. No new sample
object is created. Integer appends are covered by an allocation-counter test.

- `timestamp(series,i)` and `valueAt(series,i)` use oldest-first indexes.
- `nearest(series,ms)` picks the earlier timestamp on ties and returns -1 when empty.
- `statistics(series,startMs,endMs)` gives count, minimum, maximum and
  arithmetic average over the inclusive interval. Empty statistics have
  count zero and null values.
- `visible(series,startMs,endMs,width)` returns at most four indexes per
  column, preserving first, low, high and last in time order. It finds window
  boundaries by binary search and scans the visible data once. Indexes
  expire when the history changes. Plot widths range from 1 through 16,384.

## Owner-drawn charts

Use `presentation.Rect` in surface pixels. `charts.style(dark=false)`
creates a mutable theme. Set `axes`, `legend`, `rows`, `columns`,
`background`, `text`, `grid`, `cursor` and `unit` before drawing.
Rows and columns are limited to 0..64. Zero hides that grid dimension.
Time plots automatically scale over all visible curves unless you set
`minimum` or `maximum`. Explicit zero is supported. Values outside fixed
bounds are clamped to the plot edge. Time labels are relative to the right edge.

- `timePlot(window,box,curves,startMs,endMs,theme,mouseX,mouseY)` draws
  any combination of `lineChart(label,series,color)` and
  `areaChart(label,series,color,fill)`. Use a positive window duration.
  Fills are opaque, drawn in array order, then grid and strokes.
- `sparkline(window,box,series,startMs,endMs,color,background)` omits labels.
- `barChart`, `stackedBarChart` and `donutChart` take
  `(window,box,parts,theme,mouseX,mouseY)`. Use an array of
  `Part(label,value,color)` with nonnegative values and a total up to 2^58.
  A zero total leaves the neutral track visible.
- Pointer coordinates are optional. Pass surface coordinates to show the
  nearest original time sample or hovered category. The caller handles
  input and decides when to redraw. Keep labels short enough for the box.

The surface provides `polyline(window,points,color)` for a connected path,
`drawLines(window,points,color)` for independent endpoint pairs and
`fillArea(window,points,baseline,color)` for a time-ordered path closed to
a horizontal baseline. Use 2..65,536 integer [x,y] pairs. Area polygons
are split to stay within the native 4096-point limit. GDI draws each stroke
batch with one pen. GTK draws the same segments using its existing line API.
SVG recordings preserve path separation. Full-frame presentation is unchanged.

## Verification

Run the system-only suite from the repository root with a matching compiler
and standard library. The Windows runner accepts a native compiler or
`mlc_win64.py` for the default suite.

```powershell
./tests/presentation/run.ps1 -Compiler $mlc -StandardLibrary $m
```

Inspect `tests/tmp/presentation/charts.svg` from
[the example and checks](../tests/presentation/chart_gallery.ml2).
The data is synthetic. The native GDI test reads pixels from its own bitmap
and prints a 500-curve comparison. Timings depend on the machine and other
work. The probe does not measure overhead in a host application.
