# `MiniGuiLib.dispatcher.Dispatcher`

[Home](README.md) · [Source file](File-miniguilib-dispatcher-ml2-261638303.md)

<a id="struct-struct-miniguilib-dispatcher-dispatcher-struct-dispatcher-miniguilib-dispatcher-ml2-1001221735"></a>
## Dispatcher

```ml2
struct Dispatcher
```

Queue owned by one UI thread.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L25)

## Members

<a id="field-field-miniguilib-dispatcher-dispatcher-draining-bool-draining-miniguilib-dispatcher-ml2-565505326"></a>
### draining

```ml2
bool draining
```

Guard against recursive drains.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L38)

<a id="field-field-miniguilib-dispatcher-dispatcher-gate-dynamic-gate-miniguilib-dispatcher-ml2-96257767"></a>
### gate

```ml2
dynamic gate
```

Lock guarding queued work.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L28)

<a id="field-field-miniguilib-dispatcher-dispatcher-limit-int-limit-miniguilib-dispatcher-ml2-426727623"></a>
### limit

```ml2
int limit
```

Maximum pending entries.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L32)

<a id="field-field-miniguilib-dispatcher-dispatcher-owner-dynamic-owner-miniguilib-dispatcher-ml2-1268005367"></a>
### owner

```ml2
dynamic owner
```

Creating thread identity.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L34)

<a id="field-field-miniguilib-dispatcher-dispatcher-queue-dynamic-queue-miniguilib-dispatcher-ml2-669231031"></a>
### queue

```ml2
dynamic queue
```

Pending FIFO entries.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L30)

<a id="field-field-miniguilib-dispatcher-dispatcher-stopped-bool-stopped-miniguilib-dispatcher-ml2-1967757276"></a>
### stopped

```ml2
bool stopped
```

Whether new posts are rejected.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/dispatcher.ml2#L36)
