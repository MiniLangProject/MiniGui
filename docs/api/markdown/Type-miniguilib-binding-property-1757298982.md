# `MiniGuiLib.binding.Property`

[Home](README.md) · [Source file](File-miniguilib-binding-ml2-1395906817.md)

<a id="struct-struct-miniguilib-binding-property-struct-property-miniguilib-binding-ml2-1844749971"></a>
## Property

```ml2
struct Property
```

Observable source of a bound value.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L7)

## Members

<a id="field-field-miniguilib-binding-property-notifying-bool-notifying-miniguilib-binding-ml2-304859148"></a>
### notifying

```ml2
bool notifying
```

Guard against recursive notification.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L16)

<a id="field-field-miniguilib-binding-property-subscriptions-dynamic-subscriptions-miniguilib-binding-ml2-1051720869"></a>
### subscriptions

```ml2
dynamic subscriptions
```

Registered listeners.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L14)

<a id="field-field-miniguilib-binding-property-validate-dynamic-validate-miniguilib-binding-ml2-1436515915"></a>
### validate

```ml2
dynamic validate
```

Optional validation predicate.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L12)

<a id="field-field-miniguilib-binding-property-value-dynamic-value-miniguilib-binding-ml2-882017873"></a>
### value

```ml2
dynamic value
```

Current value.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/binding.ml2#L10)
