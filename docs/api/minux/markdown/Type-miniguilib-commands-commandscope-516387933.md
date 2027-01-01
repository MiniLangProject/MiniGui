# `MiniGuiLib.commands.CommandScope`

[Home](README.md) · [Source file](File-miniguilib-commands-ml2-600220808.md)

<a id="struct-struct-miniguilib-commands-commandscope-struct-commandscope-miniguilib-commands-ml2-1547181513"></a>
## CommandScope

```ml2
struct CommandScope
```

One level of command resolution.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L16)

## Members

<a id="field-field-miniguilib-commands-commandscope-commands-dynamic-commands-miniguilib-commands-ml2-1824667765"></a>
### commands

```ml2
dynamic commands
```

Commands defined in this scope.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L23)

<a id="field-field-miniguilib-commands-commandscope-context-dynamic-context-miniguilib-commands-ml2-1976070927"></a>
### context

```ml2
dynamic context
```

State for actions at this level.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L21)

<a id="field-field-miniguilib-commands-commandscope-parent-dynamic-parent-miniguilib-commands-ml2-1735706929"></a>
### parent

```ml2
dynamic parent
```

Outer scope or null.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/commands.ml2#L19)
