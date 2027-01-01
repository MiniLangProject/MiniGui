# `MiniGuiLib/charts.ml2`

[Home](README.md) · [Files](Files.md)

Immediate-mode plots for caller-owned histories and category values.

Package: [`MiniGuiLib.charts`](Package-miniguilib-charts-181058675.md)

Reachable from entry: **no**

## Imports

- `presentation.ml2` as `layout` → [MiniGuiLib/presentation.ml2](File-miniguilib-presentation-ml2-2052715206.md)
- `std/ds/list.ml` as `lists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency
- `std/math.ml` as `math` → `../MiniLangCompilerML/std/math.ml` — external dependency
- `surface.ml2` as `surface` → [MiniGuiLib/surface.ml2](File-miniguilib-surface-ml2-1836847603.md)
- `timeseries.ml2` as `samples` → [MiniGuiLib/timeseries.ml2](File-miniguilib-timeseries-ml2-191410206.md)

## Declarations

<a id="function-function-miniguilib-charts-areachart-dynamic-areachart-string-label-dynamic-series-int-color-int-fill-miniguilib-charts-ml2-1783321590"></a>
### areaChart

```ml2
dynamic areaChart(string label, dynamic series, int color, int fill)
```

Describe a curve with a solid area below the line. Returns a curve with distinct stroke and fill colors.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `label` | `string` | — | Text to display. |
| `series` | `dynamic` | — | History referenced by the curve. |
| `color` | `int` | — | Packed RGB color. |
| `fill` | `int` | — | RGB fill color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L83)

<a id="function-function-miniguilib-charts-barchart-dynamic-barchart-dynamic-window-dynamic-box-dynamic-parts-dynamic-theme-int-mx-1-int-my-1-miniguilib-charts-ml2-886135062"></a>
### barChart

```ml2
dynamic barChart(dynamic window, dynamic box, dynamic parts, dynamic theme, int mx = -1, int my = -1)
```

Compare category magnitudes in separate bars. Returns whether the chart was painted, or an invalid-data error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `box` | `dynamic` | — | Client rectangle available for the chart. |
| `parts` | `dynamic` | — | Labeled category values and colors. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |
| `mx` | `int` | <code>&#45;1</code> | Horizontal pointer position for hover feedback. |
| `my` | `int` | <code>&#45;1</code> | Vertical pointer position for hover feedback. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L390)

- [MiniGuiLib.charts.Curve](Type-miniguilib-charts-curve-1022868934.md) — struct
<a id="function-function-miniguilib-charts-donutchart-dynamic-donutchart-dynamic-window-dynamic-box-dynamic-parts-dynamic-theme-int-mx-1-int-my-1-miniguilib-charts-ml2-1328717268"></a>
### donutChart

```ml2
dynamic donutChart(dynamic window, dynamic box, dynamic parts, dynamic theme, int mx = -1, int my = -1)
```

Render category shares around a circular opening. Returns the result of rendering the ring.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `box` | `dynamic` | — | Client rectangle available for the chart. |
| `parts` | `dynamic` | — | Labeled category values and colors. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |
| `mx` | `int` | <code>&#45;1</code> | Horizontal pointer position for hover feedback. |
| `my` | `int` | <code>&#45;1</code> | Vertical pointer position for hover feedback. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L527)

<a id="function-function-miniguilib-charts-grid-dynamic-grid-dynamic-window-dynamic-plot-dynamic-theme-int-span-dynamic-low-dynamic-high-miniguilib-charts-ml2-1331318963"></a>
### grid

```ml2
dynamic grid(dynamic window, dynamic plot, dynamic theme, int span, dynamic low, dynamic high)
```

Internal helper. Draw axis subdivisions for the specified time and value ranges.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `plot` | `dynamic` | — | Inner drawing rectangle. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |
| `span` | `int` | — | Visible time span in milliseconds. |
| `low` | `dynamic` | — | Lower bound of the value scale. |
| `high` | `dynamic` | — | Upper bound of the value scale. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L175)

<a id="function-function-miniguilib-charts-hover-void-hover-dynamic-window-dynamic-plot-dynamic-curves-int-startms-int-endms-dynamic-low-dynamic-high-dynamic-theme-int-mx-int-my-miniguilib-charts-ml2-707602978"></a>
### hover

```ml2
void hover(dynamic window, dynamic plot, dynamic curves, int startMs, int endMs, dynamic low, dynamic high, dynamic theme, int mx, int my)
```

Pick the nearest timestamp in each visible series, then the closest plotted point. Look up original samples, including those omitted by pixel reduction. Internal helper. Display the nearest samples under the pointer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `plot` | `dynamic` | — | Inner drawing rectangle. |
| `curves` | `dynamic` | — | Curves sharing the visible time interval. |
| `startMs` | `int` | — | Inclusive start time in milliseconds. |
| `endMs` | `int` | — | Inclusive end time in milliseconds. |
| `low` | `dynamic` | — | Lower bound of the value scale. |
| `high` | `dynamic` | — | Upper bound of the value scale. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |
| `mx` | `int` | — | Horizontal pointer position for hover feedback. |
| `my` | `int` | — | Vertical pointer position for hover feedback. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L240)

<a id="function-function-miniguilib-charts-labelvalue-string-labelvalue-dynamic-value-dynamic-theme-miniguilib-charts-ml2-1925218323"></a>
### labelValue

```ml2
string labelValue(dynamic value, dynamic theme)
```

Internal helper. Round ordinary fractional values and append the display unit.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Numeric measurement in the chosen display unit. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |


**Returns:** Formatted axis or tooltip text.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L90)

<a id="function-function-miniguilib-charts-legend-void-legend-dynamic-window-dynamic-box-dynamic-entries-dynamic-theme-miniguilib-charts-ml2-450913570"></a>
### legend

```ml2
void legend(dynamic window, dynamic box, dynamic entries, dynamic theme)
```

Internal helper. Lay out colored series labels inside the chart.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `box` | `dynamic` | — | Client rectangle available for the chart. |
| `entries` | `dynamic` | — | Labeled series or categories. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L110)

<a id="function-function-miniguilib-charts-linechart-dynamic-linechart-string-label-dynamic-series-int-color-miniguilib-charts-ml2-1140790500"></a>
### lineChart

```ml2
dynamic lineChart(string label, dynamic series, int color)
```

Describe an unfilled curve without copying samples. Returns a curve referencing the supplied series.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `label` | `string` | — | Text to display. |
| `series` | `dynamic` | — | History referenced by the curve. |
| `color` | `int` | — | Packed RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L74)

<a id="function-function-miniguilib-charts-makepath-dynamic-makepath-dynamic-series-dynamic-indices-dynamic-plot-int-startms-int-endms-dynamic-low-dynamic-high-miniguilib-charts-ml2-847015782"></a>
### makePath

```ml2
dynamic makePath(dynamic series, dynamic indices, dynamic plot, int startMs, int endMs, dynamic low, dynamic high)
```

Internal helper. Transform selected history samples into plot coordinates. Returns an ordered array of point pairs.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `series` | `dynamic` | — | History referenced by the curve. |
| `indices` | `dynamic` | — | Logical sample indices in drawing order. |
| `plot` | `dynamic` | — | Inner drawing rectangle. |
| `startMs` | `int` | — | Inclusive start time in milliseconds. |
| `endMs` | `int` | — | Inclusive end time in milliseconds. |
| `low` | `dynamic` | — | Lower bound of the value scale. |
| `high` | `dynamic` | — | Upper bound of the value scale. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L215)

<a id="function-function-miniguilib-charts-ordinate-int-ordinate-dynamic-box-dynamic-value-dynamic-low-dynamic-high-miniguilib-charts-ml2-321185881"></a>
### ordinate

```ml2
int ordinate(dynamic box, dynamic value, dynamic low, dynamic high)
```

Internal helper. Map a numeric sample to the inverted vertical plot axis.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `box` | `dynamic` | — | Client rectangle available for the chart. |
| `value` | `dynamic` | — | Numeric measurement in the chosen display unit. |
| `low` | `dynamic` | — | Lower bound of the value scale. |
| `high` | `dynamic` | — | Upper bound of the value scale. |


**Returns:** Client Y coordinate in pixels.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L150)

- [MiniGuiLib.charts.Part](Type-miniguilib-charts-part-1903330042.md) — struct
<a id="function-function-miniguilib-charts-proportions-dynamic-proportions-dynamic-window-dynamic-box-dynamic-parts-dynamic-theme-bool-donut-int-mx-int-my-miniguilib-charts-ml2-521751138"></a>
### proportions

```ml2
dynamic proportions(dynamic window, dynamic box, dynamic parts, dynamic theme, bool donut, int mx, int my)
```

The same cumulative fractions determine boundaries and pointer hit tests. Internal helper. Lay out category shares as a ring or a horizontal stack. Returns whether the shares were drawn.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `box` | `dynamic` | — | Client rectangle available for the chart. |
| `parts` | `dynamic` | — | Labeled category values and colors. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |
| `donut` | `bool` | — | Draw a ring instead of a stacked bar. |
| `mx` | `int` | — | Horizontal pointer position for hover feedback. |
| `my` | `int` | — | Vertical pointer position for hover feedback. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L435)

<a id="function-function-miniguilib-charts-sparkline-dynamic-sparkline-dynamic-window-dynamic-box-dynamic-series-int-startms-int-endms-int-color-int-background-miniguilib-charts-ml2-1115472000"></a>
### sparkline

```ml2
dynamic sparkline(dynamic window, dynamic box, dynamic series, int startMs, int endMs, int color, int background)
```

Render a compact history without labels or axes. Returns the result of drawing the single-curve plot.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `box` | `dynamic` | — | Client rectangle available for the chart. |
| `series` | `dynamic` | — | History referenced by the curve. |
| `startMs` | `int` | — | Inclusive start time in milliseconds. |
| `endMs` | `int` | — | Inclusive end time in milliseconds. |
| `color` | `int` | — | Packed RGB color. |
| `background` | `int` | — | Background RGB color. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L358)

<a id="function-function-miniguilib-charts-stackedbarchart-dynamic-stackedbarchart-dynamic-window-dynamic-box-dynamic-parts-dynamic-theme-int-mx-1-int-my-1-miniguilib-charts-ml2-1712622838"></a>
### stackedBarChart

```ml2
dynamic stackedBarChart(dynamic window, dynamic box, dynamic parts, dynamic theme, int mx = -1, int my = -1)
```

Draw one horizontal bar partitioned by category value. Returns the result of rendering the stacked proportions.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `box` | `dynamic` | — | Client rectangle available for the chart. |
| `parts` | `dynamic` | — | Labeled category values and colors. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |
| `mx` | `int` | <code>&#45;1</code> | Horizontal pointer position for hover feedback. |
| `my` | `int` | <code>&#45;1</code> | Vertical pointer position for hover feedback. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L516)

<a id="function-function-miniguilib-charts-style-dynamic-style-bool-dark-false-miniguilib-charts-ml2-1284305071"></a>
### style

```ml2
dynamic style(bool dark = false)
```

Construct mutable chart colors, axis options and automatic range limits. Returns a fresh light or dark style.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `dark` | `bool` | <code>false</code> | Start with a dark background and light labels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L63)

- [MiniGuiLib.charts.Style](Type-miniguilib-charts-style-1011712920.md) — struct
<a id="function-function-miniguilib-charts-timelabel-string-timelabel-int-elapsed-miniguilib-charts-ml2-1754786868"></a>
### timeLabel

```ml2
string timeLabel(int elapsed)
```

Internal helper. Format an offset relative to the newest edge of the plot.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `elapsed` | `int` | — | Distance from the time origin in milliseconds. |


**Returns:** Relative time in seconds or milliseconds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L160)

<a id="function-function-miniguilib-charts-timeplot-dynamic-timeplot-dynamic-window-dynamic-box-dynamic-curves-int-startms-int-endms-dynamic-theme-int-mousex-1-int-mousey-1-miniguilib-charts-ml2-645893681"></a>
### timePlot

```ml2
dynamic timePlot(dynamic window, dynamic box, dynamic curves, int startMs, int endMs, dynamic theme, int mouseX = -1, int mouseY = -1)
```

Draw multiple curves over an inclusive time interval with optional hover feedback. Returns true on completion, false for an undrawable plot, or a range error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `box` | `dynamic` | — | Client rectangle available for the chart. |
| `curves` | `dynamic` | — | Curves sharing the visible time interval. |
| `startMs` | `int` | — | Inclusive start time in milliseconds. |
| `endMs` | `int` | — | Inclusive end time in milliseconds. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |
| `mouseX` | `int` | <code>&#45;1</code> | Horizontal pointer position for hover feedback. |
| `mouseY` | `int` | <code>&#45;1</code> | Vertical pointer position for hover feedback. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L284)

<a id="function-function-miniguilib-charts-tooltip-void-tooltip-dynamic-window-dynamic-box-int-x-int-y-string-label-dynamic-theme-miniguilib-charts-ml2-344530375"></a>
### tooltip

```ml2
void tooltip(dynamic window, dynamic box, int x, int y, string label, dynamic theme)
```

Internal helper. Position a hover label within the chart bounds.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `dynamic` | — | Target surface on the UI thread. |
| `box` | `dynamic` | — | Client rectangle available for the chart. |
| `x` | `int` | — | Horizontal client coordinate in pixels. |
| `y` | `int` | — | Vertical client coordinate in pixels. |
| `label` | `string` | — | Text to display. |
| `theme` | `dynamic` | — | Plot style and optional scale overrides. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L131)

<a id="function-function-miniguilib-charts-totalvalue-dynamic-totalvalue-dynamic-parts-miniguilib-charts-ml2-1594615634"></a>
### totalValue

```ml2
dynamic totalValue(dynamic parts)
```

Internal helper. Sum nonnegative categories within the supported numeric range. Returns the combined value or error 7194.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `parts` | `dynamic` | — | Labeled category values and colors. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L369)

<a id="function-function-miniguilib-charts-validbox-bool-validbox-dynamic-box-miniguilib-charts-ml2-2126593734"></a>
### validBox

```ml2
bool validBox(dynamic box)
```

Internal helper. Check that both plot extents are between 2 and 16384 pixels.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `box` | `dynamic` | — | Client rectangle available for the chart. |


**Returns:** True for a drawable box.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/charts.ml2#L100)
