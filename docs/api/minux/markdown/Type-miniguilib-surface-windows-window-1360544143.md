# `MiniGuiLib.surface_windows.Window`

[Home](README.md) · [Source file](File-miniguilib-surface-windows-ml2-1960709565.md)

<a id="struct-struct-miniguilib-surface-windows-window-struct-window-miniguilib-surface-windows-ml2-1769539715"></a>
## Window

```ml2
struct Window
```

GDI presentation window.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L581)

## Members

<a id="field-field-miniguilib-surface-windows-window-application-dynamic-application-miniguilib-surface-windows-ml2-277180742"></a>
### application

```ml2
dynamic application
```

MiniGui application.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L604)

<a id="field-field-miniguilib-surface-windows-window-backbuffer-dynamic-backbuffer-miniguilib-surface-windows-ml2-1547967506"></a>
### backbuffer

```ml2
dynamic backbuffer
```

Offscreen image.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L590)

<a id="field-field-miniguilib-surface-windows-window-clipdepth-int-clipdepth-miniguilib-surface-windows-ml2-1094342870"></a>
### clipDepth

```ml2
int clipDepth
```

Number of saved clip contexts.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L612)

<a id="field-field-miniguilib-surface-windows-window-closed-bool-closed-miniguilib-surface-windows-ml2-1376114131"></a>
### closed

```ml2
bool closed
```

Whether resources were released.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L600)

<a id="field-field-miniguilib-surface-windows-window-dc-dynamic-dc-miniguilib-surface-windows-ml2-803661410"></a>
### dc

```ml2
dynamic dc
```

Memory drawing context.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L586)

<a id="field-field-miniguilib-surface-windows-window-dpi-int-dpi-miniguilib-surface-windows-ml2-1414269566"></a>
### dpi

```ml2
int dpi
```

Windows dots per inch.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L618)

<a id="field-field-miniguilib-surface-windows-window-firstpresent-bool-firstpresent-miniguilib-surface-windows-ml2-1076657295"></a>
### firstPresent

```ml2
bool firstPresent
```

First presentation state.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L616)

<a id="field-field-miniguilib-surface-windows-window-fonts-dynamic-fonts-miniguilib-surface-windows-ml2-1555011258"></a>
### fonts

```ml2
dynamic fonts
```

Font cache.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L608)

<a id="field-field-miniguilib-surface-windows-window-handle-dynamic-handle-miniguilib-surface-windows-ml2-451642524"></a>
### handle

```ml2
dynamic handle
```

Top-level HWND.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L584)

<a id="field-field-miniguilib-surface-windows-window-height-int-height-miniguilib-surface-windows-ml2-496163570"></a>
### height

```ml2
int height
```

Windows client height.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L598)

<a id="field-field-miniguilib-surface-windows-window-images-dynamic-images-miniguilib-surface-windows-ml2-871511200"></a>
### images

```ml2
dynamic images
```

Image cache.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L610)

<a id="field-field-miniguilib-surface-windows-window-nativewindow-dynamic-nativewindow-miniguilib-surface-windows-ml2-650546726"></a>
### nativeWindow

```ml2
dynamic nativeWindow
```

Parent for child controls.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L606)

<a id="field-field-miniguilib-surface-windows-window-oldbitmap-dynamic-oldbitmap-miniguilib-surface-windows-ml2-1252902266"></a>
### oldBitmap

```ml2
dynamic oldBitmap
```

Bitmap restored on release.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L592)

<a id="field-field-miniguilib-surface-windows-window-oldfont-dynamic-oldfont-miniguilib-surface-windows-ml2-48596962"></a>
### oldFont

```ml2
dynamic oldFont
```

Font restored on release.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L594)

<a id="field-field-miniguilib-surface-windows-window-pendinghighsurrogate-int-pendinghighsurrogate-miniguilib-surface-windows-ml2-45056226"></a>
### pendingHighSurrogate

```ml2
int pendingHighSurrogate
```

Unpaired UTF-16 high surrogate.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L614)

<a id="field-field-miniguilib-surface-windows-window-tray-dynamic-tray-miniguilib-surface-windows-ml2-1262858572"></a>
### tray

```ml2
dynamic tray
```

Optional notification icon state.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L620)

<a id="field-field-miniguilib-surface-windows-window-wheelremainder-int-wheelremainder-miniguilib-surface-windows-ml2-504598332"></a>
### wheelRemainder

```ml2
int wheelRemainder
```

Unconsumed wheel units.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L602)

<a id="field-field-miniguilib-surface-windows-window-width-int-width-miniguilib-surface-windows-ml2-920843354"></a>
### width

```ml2
int width
```

Windows client width.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L596)

<a id="field-field-miniguilib-surface-windows-window-windowdc-dynamic-windowdc-miniguilib-surface-windows-ml2-832030394"></a>
### windowDc

```ml2
dynamic windowDc
```

Client drawing context.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_windows.ml2#L588)
