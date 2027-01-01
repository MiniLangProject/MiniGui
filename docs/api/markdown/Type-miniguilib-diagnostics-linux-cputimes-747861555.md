# `MiniGuiLib.diagnostics_linux.CpuTimes`

[Home](README.md) · [Source file](File-miniguilib-diagnostics-linux-ml2-674076077.md)

<a id="struct-struct-miniguilib-diagnostics-linux-cputimes-struct-cputimes-miniguilib-diagnostics-linux-ml2-1259603987"></a>
## CpuTimes

```ml2
struct CpuTimes
```

Cumulative CPU usage with an identity and lifetime.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L51)

## Members

<a id="field-field-miniguilib-diagnostics-linux-cputimes-created100ns-int-created100ns-miniguilib-diagnostics-linux-ml2-291835396"></a>
### created100ns

```ml2
int created100ns
```

Creation stamp in 100 ns units.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L56)

<a id="field-field-miniguilib-diagnostics-linux-cputimes-id-int-id-miniguilib-diagnostics-linux-ml2-352871826"></a>
### id

```ml2
int id
```

Process or thread ID.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L54)

<a id="field-field-miniguilib-diagnostics-linux-cputimes-kernel100ns-int-kernel100ns-miniguilib-diagnostics-linux-ml2-2044596290"></a>
### kernel100ns

```ml2
int kernel100ns
```

Kernel time in 100 ns units.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L58)

<a id="field-field-miniguilib-diagnostics-linux-cputimes-timestampms-int-timestampms-miniguilib-diagnostics-linux-ml2-1469719346"></a>
### timestampMs

```ml2
int timestampMs
```

Sample clock in milliseconds.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L62)

<a id="field-field-miniguilib-diagnostics-linux-cputimes-user100ns-int-user100ns-miniguilib-diagnostics-linux-ml2-464526630"></a>
### user100ns

```ml2
int user100ns
```

User time in 100 ns units.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/diagnostics_linux.ml2#L60)
