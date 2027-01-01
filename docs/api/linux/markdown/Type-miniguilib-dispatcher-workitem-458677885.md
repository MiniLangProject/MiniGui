# `MiniGuiLib.dispatcher.WorkItem`

[Home](README.md) · [Source file](File-miniguilib-dispatcher-ml2-261638303.md)

<a id="struct-struct-miniguilib-dispatcher-workitem-struct-workitem-miniguilib-dispatcher-ml2-437586275"></a>
## WorkItem

```ml2
struct WorkItem
```

One pending UI callback.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L49)

## Members

<a id="field-field-miniguilib-dispatcher-workitem-callback-dynamic-callback-miniguilib-dispatcher-ml2-1085522808"></a>
### callback

```ml2
dynamic callback
```

Function run on the owner thread.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L56)

<a id="field-field-miniguilib-dispatcher-workitem-key-string-key-miniguilib-dispatcher-ml2-1458687948"></a>
### key

```ml2
string key
```

Replacement key or empty string.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L54)

<a id="field-field-miniguilib-dispatcher-workitem-scope-dynamic-scope-miniguilib-dispatcher-ml2-750422332"></a>
### scope

```ml2
dynamic scope
```

Optional cancellation group.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L52)

<a id="field-field-miniguilib-dispatcher-workitem-state-dynamic-state-miniguilib-dispatcher-ml2-2130274960"></a>
### state

```ml2
dynamic state
```

Callback argument.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L58)
