# `MiniGuiLib.dock_interaction.Interaction`

[Home](README.md) · [Source file](File-miniguilib-dock-interaction-ml2-1721589746.md)

<a id="struct-struct-miniguilib-dock-interaction-interaction-struct-interaction-miniguilib-dock-interaction-ml2-1322321471"></a>
## Interaction

```ml2
struct Interaction
```

State of a dock drag and auto-hide timers.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L71)

## Members

<a id="field-field-miniguilib-dock-interaction-interaction-dragging-bool-dragging-miniguilib-dock-interaction-ml2-822698301"></a>
### dragging

```ml2
bool dragging
```

Whether dragging has started.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L82)

<a id="field-field-miniguilib-dock-interaction-interaction-hideat-int-hideat-miniguilib-dock-interaction-ml2-1260240444"></a>
### hideAt

```ml2
int hideAt
```

Dismissal deadline in milliseconds.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L88)

<a id="field-field-miniguilib-dock-interaction-interaction-hovered-string-hovered-miniguilib-dock-interaction-ml2-851425346"></a>
### hovered

```ml2
string hovered
```

Tab under the pointer.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L90)

<a id="field-field-miniguilib-dock-interaction-interaction-pressed-string-pressed-miniguilib-dock-interaction-ml2-48331916"></a>
### pressed

```ml2
string pressed
```

Pressed header ID.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L76)

<a id="field-field-miniguilib-dock-interaction-interaction-revealat-int-revealat-miniguilib-dock-interaction-ml2-2018131162"></a>
### revealAt

```ml2
int revealAt
```

Hover deadline in milliseconds.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L92)

<a id="field-field-miniguilib-dock-interaction-interaction-revealed-string-revealed-miniguilib-dock-interaction-ml2-1919216066"></a>
### revealed

```ml2
string revealed
```

Expanded pane identifier.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L86)

<a id="field-field-miniguilib-dock-interaction-interaction-startx-int-startx-miniguilib-dock-interaction-ml2-1349012614"></a>
### startX

```ml2
int startX
```

Horizontal press position.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L78)

<a id="field-field-miniguilib-dock-interaction-interaction-starty-int-starty-miniguilib-dock-interaction-ml2-2029208324"></a>
### startY

```ml2
int startY
```

Vertical press position.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L80)

<a id="field-field-miniguilib-dock-interaction-interaction-target-dynamic-target-miniguilib-dock-interaction-ml2-331570940"></a>
### target

```ml2
dynamic target
```

Current drop area.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L84)

<a id="field-field-miniguilib-dock-interaction-interaction-workspace-dynamic-workspace-miniguilib-dock-interaction-ml2-1597124368"></a>
### workspace

```ml2
dynamic workspace
```

Dock model.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dock_interaction.ml2#L74)
