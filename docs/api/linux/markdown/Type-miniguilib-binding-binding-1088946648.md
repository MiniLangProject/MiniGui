# `MiniGuiLib.binding.Binding`

[Home](README.md) · [Source file](File-miniguilib-binding-ml2-1395906817.md)

<a id="struct-struct-miniguilib-binding-binding-struct-binding-miniguilib-binding-ml2-1448612995"></a>
## Binding

```ml2
struct Binding
```

Connection between a property and a rendered view.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L31)

## Members

<a id="field-field-miniguilib-binding-binding-context-dynamic-context-miniguilib-binding-ml2-959419279"></a>
### context

```ml2
dynamic context
```

Renderer state.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L40)

<a id="field-field-miniguilib-binding-binding-render-dynamic-render-miniguilib-binding-ml2-460598581"></a>
### render

```ml2
dynamic render
```

Target update callback.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L38)

<a id="field-field-miniguilib-binding-binding-source-dynamic-source-miniguilib-binding-ml2-1815647179"></a>
### source

```ml2
dynamic source
```

Observed property.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L34)

<a id="field-field-miniguilib-binding-binding-subscription-dynamic-subscription-miniguilib-binding-ml2-1948956919"></a>
### subscription

```ml2
dynamic subscription
```

Source notification token.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L42)

<a id="field-field-miniguilib-binding-binding-twoway-bool-twoway-miniguilib-binding-ml2-1032388736"></a>
### twoWay

```ml2
bool twoWay
```

Whether the target can edit the source.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L36)

<a id="field-field-miniguilib-binding-binding-writing-bool-writing-miniguilib-binding-ml2-2102633704"></a>
### writing

```ml2
bool writing
```

Guard against feedback during rendering.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L44)
