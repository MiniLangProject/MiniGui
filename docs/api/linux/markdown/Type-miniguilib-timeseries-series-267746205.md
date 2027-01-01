# `MiniGuiLib.timeseries.Series`

[Home](README.md) · [Source file](File-miniguilib-timeseries-ml2-191410206.md)

<a id="struct-struct-miniguilib-timeseries-series-struct-series-miniguilib-timeseries-ml2-2101505997"></a>
## Series

```ml2
struct Series
```

Fixed-capacity history backed by a ring.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L8)

## Members

<a id="field-field-miniguilib-timeseries-series-capacity-int-capacity-miniguilib-timeseries-ml2-933859443"></a>
### capacity

```ml2
int capacity
```

Allocated sample count.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L15)

<a id="field-field-miniguilib-timeseries-series-head-int-head-miniguilib-timeseries-ml2-1401216815"></a>
### head

```ml2
int head
```

Physical slot of the oldest sample.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L17)

<a id="field-field-miniguilib-timeseries-series-size-int-size-miniguilib-timeseries-ml2-1684067265"></a>
### size

```ml2
int size
```

Number of retained samples.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L19)

<a id="field-field-miniguilib-timeseries-series-times-dynamic-times-miniguilib-timeseries-ml2-2002795733"></a>
### times

```ml2
dynamic times
```

Physical timestamp slots.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L11)

<a id="field-field-miniguilib-timeseries-series-values-dynamic-values-miniguilib-timeseries-ml2-1181745275"></a>
### values

```ml2
dynamic values
```

Corresponding measurements.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/timeseries.ml2#L13)
