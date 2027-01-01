# `MiniGuiLib.layout.Element`

[Home](README.md) · [Source file](File-miniguilib-layout-ml2-78725780.md)

<a id="struct-struct-miniguilib-layout-element-struct-element-miniguilib-layout-ml2-1926864411"></a>
## Element

```ml2
struct Element
```

One node in the measure and arrange tree.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L15)

## Members

<a id="field-field-miniguilib-layout-element-applybounds-dynamic-applybounds-miniguilib-layout-ml2-1948095328"></a>
### applyBounds

```ml2
dynamic applyBounds
```

Callback receiving arranged bounds.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L24)

<a id="field-field-miniguilib-layout-element-bounds-dynamic-bounds-miniguilib-layout-ml2-231178748"></a>
### bounds

```ml2
dynamic bounds
```

Rectangle from the most recent arrangement.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L54)

<a id="field-field-miniguilib-layout-element-children-dynamic-children-miniguilib-layout-ml2-722629224"></a>
### children

```ml2
dynamic children
```

Child elements in layout order.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L20)

<a id="field-field-miniguilib-layout-element-column-int-column-miniguilib-layout-ml2-881732698"></a>
### column

```ml2
int column
```

Zero-based grid column.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L46)

<a id="field-field-miniguilib-layout-element-columns-dynamic-columns-miniguilib-layout-ml2-83587040"></a>
### columns

```ml2
dynamic columns
```

Column track specifications.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L50)

<a id="field-field-miniguilib-layout-element-context-dynamic-context-miniguilib-layout-ml2-1493338760"></a>
### context

```ml2
dynamic context
```

State passed to both callbacks.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L26)

<a id="field-field-miniguilib-layout-element-desired-dynamic-desired-miniguilib-layout-ml2-757096244"></a>
### desired

```ml2
dynamic desired
```

Size from the most recent measure pass.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L52)

<a id="field-field-miniguilib-layout-element-dock-string-dock-miniguilib-layout-ml2-338301386"></a>
### dock

```ml2
string dock
```

Requested edge within a dock.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L42)

<a id="field-field-miniguilib-layout-element-gap-int-gap-miniguilib-layout-ml2-702067940"></a>
### gap

```ml2
int gap
```

Space between siblings.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L36)

<a id="field-field-miniguilib-layout-element-kind-string-kind-miniguilib-layout-ml2-703478866"></a>
### kind

```ml2
string kind
```

Layout algorithm or leaf kind.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L18)

<a id="field-field-miniguilib-layout-element-maxheight-int-maxheight-miniguilib-layout-ml2-390410936"></a>
### maxHeight

```ml2
int maxHeight
```

Maximum height.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L34)

<a id="field-field-miniguilib-layout-element-maxwidth-int-maxwidth-miniguilib-layout-ml2-642510702"></a>
### maxWidth

```ml2
int maxWidth
```

Maximum width.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L32)

<a id="field-field-miniguilib-layout-element-measurecontent-dynamic-measurecontent-miniguilib-layout-ml2-542748604"></a>
### measureContent

```ml2
dynamic measureContent
```

Callback returning the desired Size.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L22)

<a id="field-field-miniguilib-layout-element-minheight-int-minheight-miniguilib-layout-ml2-1345940432"></a>
### minHeight

```ml2
int minHeight
```

Minimum height.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L30)

<a id="field-field-miniguilib-layout-element-minwidth-int-minwidth-miniguilib-layout-ml2-443180386"></a>
### minWidth

```ml2
int minWidth
```

Minimum width.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L28)

<a id="field-field-miniguilib-layout-element-padding-int-padding-miniguilib-layout-ml2-1098689348"></a>
### padding

```ml2
int padding
```

Inset around content.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L38)

<a id="field-field-miniguilib-layout-element-row-int-row-miniguilib-layout-ml2-1561936328"></a>
### row

```ml2
int row
```

Zero-based grid row.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L44)

<a id="field-field-miniguilib-layout-element-rows-dynamic-rows-miniguilib-layout-ml2-2090596180"></a>
### rows

```ml2
dynamic rows
```

Row track specifications.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L48)

<a id="field-field-miniguilib-layout-element-visible-bool-visible-miniguilib-layout-ml2-441516389"></a>
### visible

```ml2
bool visible
```

Whether this node participates in layout.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/layout.ml2#L40)
