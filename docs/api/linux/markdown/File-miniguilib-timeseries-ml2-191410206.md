# `MiniGuiLib/timeseries.ml2`

[Home](README.md) · [Files](Files.md)

Bounded chronological samples indexed from the oldest retained observation.

Package: [`MiniGuiLib.timeseries`](Package-miniguilib-timeseries-579998478.md)

Reachable from entry: **no**

## Imports

- `std/ds/list.ml` as `lists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-timeseries-append-dynamic-append-dynamic-series-int-ms-dynamic-value-miniguilib-timeseries-ml2-1522015522"></a>
### append

```ml2
dynamic append(dynamic series, int ms, dynamic value)
```

Replace the latest equal-time sample or append and evict the oldest when full. Returns true or error 7193 for out-of-order or invalid data.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `series` | `dynamic` | — | Single-owner history to inspect or update. |
| `ms` | `int` | — | Millisecond timestamp on the series timeline. |
| `value` | `dynamic` | — | Numeric sample in the range from -2^58 through 2^58. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L57)

<a id="function-function-miniguilib-timeseries-column-int-column-int-ms-int-startms-int-endms-int-width-miniguilib-timeseries-ml2-687568600"></a>
### column

```ml2
int column(int ms, int startMs, int endMs, int width)
```

Internal helper. Map a timestamp to a horizontal pixel position.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ms` | `int` | — | Millisecond timestamp on the series timeline. |
| `startMs` | `int` | — | Inclusive start time in milliseconds. |
| `endMs` | `int` | — | Inclusive end time in milliseconds. |
| `width` | `int` | — | Horizontal extent in pixels. |


**Returns:** Pixel column within the plot.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L164)

<a id="function-function-miniguilib-timeseries-create-dynamic-create-int-capacity-miniguilib-timeseries-ml2-382346228"></a>
### create

```ml2
dynamic create(int capacity)
```

Allocate fixed storage for a single-owner history. Returns a series or error 7193 outside the supported capacity.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `capacity` | `int` | — | Number of samples to retain, from 1 through 1048576. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L37)

<a id="function-function-miniguilib-timeseries-lowerbound-int-lowerbound-dynamic-series-int-ms-miniguilib-timeseries-ml2-1954494156"></a>
### lowerBound

```ml2
int lowerBound(dynamic series, int ms)
```

Search the sorted logical timeline for the first sample at or after a time.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `series` | `dynamic` | — | Single-owner history to inspect or update. |
| `ms` | `int` | — | Millisecond timestamp on the series timeline. |


**Returns:** Logical index, or the series size past the end.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L101)

<a id="function-function-miniguilib-timeseries-nearest-int-nearest-dynamic-series-int-ms-miniguilib-timeseries-ml2-1253687612"></a>
### nearest

```ml2
int nearest(dynamic series, int ms)
```

Choose the closest timestamp, favoring the earlier sample on ties.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `series` | `dynamic` | — | Single-owner history to inspect or update. |
| `ms` | `int` | — | Millisecond timestamp on the series timeline. |


**Returns:** Logical index or -1 for an empty history.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L118)

- [MiniGuiLib.timeseries.Series](Type-miniguilib-timeseries-series-267746205.md) — struct
<a id="function-function-miniguilib-timeseries-slot-dynamic-slot-dynamic-series-int-index-miniguilib-timeseries-ml2-720110014"></a>
### slot

```ml2
dynamic slot(dynamic series, int index)
```

Internal helper. Translate a logical sample index to a physical ring position. Returns storage index or error 7193 for an invalid index.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `series` | `dynamic` | — | Single-owner history to inspect or update. |
| `index` | `int` | — | Zero-based logical index. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L80)

<a id="function-function-miniguilib-timeseries-statistics-dynamic-statistics-dynamic-series-int-startms-int-endms-miniguilib-timeseries-ml2-308959276"></a>
### statistics

```ml2
dynamic statistics(dynamic series, int startMs, int endMs)
```

Compute sample count, extrema and running mean over an inclusive interval. Returns statistics with null aggregates when empty, or error 7193.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `series` | `dynamic` | — | Single-owner history to inspect or update. |
| `startMs` | `int` | — | Inclusive start time in milliseconds. |
| `endMs` | `int` | — | Inclusive end time in milliseconds. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L139)

- [MiniGuiLib.timeseries.Statistics](Type-miniguilib-timeseries-statistics-1429726699.md) — struct
<a id="function-function-miniguilib-timeseries-timestamp-int-timestamp-dynamic-series-int-index-miniguilib-timeseries-ml2-582868352"></a>
### timestamp

```ml2
int timestamp(dynamic series, int index)
```

Look up a retained sample's time.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `series` | `dynamic` | — | Single-owner history to inspect or update. |
| `index` | `int` | — | Zero-based logical index. |


**Returns:** Timestamp in milliseconds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L90)

<a id="function-function-miniguilib-timeseries-validrange-bool-validrange-int-startms-int-endms-miniguilib-timeseries-ml2-320850451"></a>
### validRange

```ml2
bool validRange(int startMs, int endMs)
```

Internal helper. Check chronological order and timestamp limits.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `startMs` | `int` | — | Inclusive start time in milliseconds. |
| `endMs` | `int` | — | Inclusive end time in milliseconds. |


**Returns:** True for an accepted inclusive interval.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L131)

<a id="function-function-miniguilib-timeseries-validvalue-bool-validvalue-dynamic-value-miniguilib-timeseries-ml2-1080037230"></a>
### validValue

```ml2
bool validValue(dynamic value)
```

Internal helper. Check that a sample is numeric and within the supported magnitude.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Numeric sample in the range from -2^58 through 2^58. |


**Returns:** True for finite values in the accepted range.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L46)

<a id="function-function-miniguilib-timeseries-valueat-dynamic-valueat-dynamic-series-int-index-miniguilib-timeseries-ml2-1451437172"></a>
### valueAt

```ml2
dynamic valueAt(dynamic series, int index)
```

Look up a retained sample's measurement. Returns the numeric sample value.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `series` | `dynamic` | — | Single-owner history to inspect or update. |
| `index` | `int` | — | Zero-based logical index. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L95)

<a id="function-function-miniguilib-timeseries-visible-dynamic-visible-dynamic-series-int-startms-int-endms-int-width-miniguilib-timeseries-ml2-1691153631"></a>
### visible

```ml2
dynamic visible(dynamic series, int startMs, int endMs, int width)
```

Preserve first, extrema in chronological order, and last in each pixel. Store only logical indexes. No sample arrays proportional to history length. Select representative sample indices for each visible pixel column. Returns chronological indices preserving local extrema.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `series` | `dynamic` | — | Single-owner history to inspect or update. |
| `startMs` | `int` | — | Inclusive start time in milliseconds. |
| `endMs` | `int` | — | Inclusive end time in milliseconds. |
| `width` | `int` | — | Horizontal extent in pixels. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L178)
