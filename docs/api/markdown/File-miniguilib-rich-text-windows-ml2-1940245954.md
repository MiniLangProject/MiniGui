# `MiniGuiLib/rich_text_windows.ml2`

[Home](README.md) · [Files](Files.md)

Windows implementation. RichTextBox selection, formatting and bounded RTF exchange on Windows and GTK.

Package: [`MiniGuiLib.rich_text_windows`](Package-miniguilib-rich-text-windows-356748548.md)

Reachable from entry: **no**

## Imports

- `rich_text.ml2` as `richTextBackend` → [MiniGuiLib/rich_text.ml2](File-miniguilib-rich-text-ml2-1330404780.md)

## Declarations

<a id="function-function-miniguilib-rich-text-windows-copy-bool-copy-dynamic-control-miniguilib-rich-text-windows-ml2-935409400"></a>
### copy

```ml2
bool copy(dynamic control)
```

Windows backend. Copy the current selection to the clipboard.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L91)

<a id="function-function-miniguilib-rich-text-windows-cut-bool-cut-dynamic-control-miniguilib-rich-text-windows-ml2-890035128"></a>
### cut

```ml2
bool cut(dynamic control)
```

Windows backend. Copy the selected content to the clipboard and remove it.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L87)

<a id="function-function-miniguilib-rich-text-windows-formatparagraph-bool-formatparagraph-dynamic-control-int-alignment-0-int-indent-1-int-hanging-1-int-spacingafter-1-int-numbering-1-miniguilib-rich-text-windows-ml2-283073873"></a>
### formatParagraph

```ml2
bool formatParagraph(dynamic control, int alignment = 0, int indent = -1, int hanging = -1, int spacingAfter = -1, int numbering = -1)
```

Windows backend. Update paragraph alignment, indents, spacing and list style.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `alignment` | `int` | <code>0</code> | Paragraph alignment code. |
| `indent` | `int` | <code>&#45;1</code> | Paragraph indentation in twips. |
| `hanging` | `int` | <code>&#45;1</code> | Offset of the first line in twips. |
| `spacingAfter` | `int` | <code>&#45;1</code> | Space below a paragraph in twips. |
| `numbering` | `int` | <code>&#45;1</code> | List numbering mode. |


**Returns:** Whether the editor accepted the paragraph settings.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L65)

<a id="function-function-miniguilib-rich-text-windows-formatselection-bool-formatselection-dynamic-control-string-font-int-twips-0-int-foreground-1-int-background-1-int-mask-0-int-effects-0-miniguilib-rich-text-windows-ml2-2097144599"></a>
### formatSelection

```ml2
bool formatSelection(dynamic control, string font = "", int twips = 0, int foreground = -1, int background = -1, int mask = 0, int effects = 0)
```

Windows backend. Apply selected character attributes to the current range.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `font` | `string` | <code>&#34;&#34;</code> | Font face name. |
| `twips` | `int` | <code>0</code> | Font size in twentieths of a point. |
| `foreground` | `int` | <code>&#45;1</code> | Foreground RGB color. |
| `background` | `int` | <code>&#45;1</code> | Background RGB color. |
| `mask` | `int` | <code>0</code> | Character attributes to modify. |
| `effects` | `int` | <code>0</code> | Effects enabled within the mask. |


**Returns:** Whether the editor accepted the format.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L51)

<a id="function-function-miniguilib-rich-text-windows-loadrtf-dynamic-loadrtf-dynamic-control-dynamic-document-bool-selectiononly-false-miniguilib-rich-text-windows-ml2-849811903"></a>
### loadRtf

```ml2
dynamic loadRtf(dynamic control, dynamic document, bool selectionOnly = false)
```

Windows backend. Import at most 16 MiB of RTF into a control or its selection. Returns true on success, or error 7185 for invalid or rejected input.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `document` | `dynamic` | — | RTF bytes, up to 16 MiB. |
| `selectionOnly` | `bool` | <code>false</code> | Operate on the current range instead of the full document. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L13)

<a id="function-function-miniguilib-rich-text-windows-openfile-dynamic-openfile-dynamic-control-string-path-miniguilib-rich-text-windows-ml2-1199723725"></a>
### openFile

```ml2
dynamic openFile(dynamic control, string path)
```

Windows backend. Load an RTF file into the entire document after checking its size. Returns the import result or file error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L25)

<a id="function-function-miniguilib-rich-text-windows-paste-bool-paste-dynamic-control-miniguilib-rich-text-windows-ml2-709578238"></a>
### paste

```ml2
bool paste(dynamic control)
```

Windows backend. Insert clipboard contents at the current selection.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L95)

<a id="function-function-miniguilib-rich-text-windows-redo-bool-redo-dynamic-control-miniguilib-rich-text-windows-ml2-1658785480"></a>
### redo

```ml2
bool redo(dynamic control)
```

Windows backend. Reapply an undone edit.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L83)

<a id="function-function-miniguilib-rich-text-windows-replace-bool-replace-dynamic-control-string-text-miniguilib-rich-text-windows-ml2-455178332"></a>
### replace

```ml2
bool replace(dynamic control, string text)
```

Windows backend. Replace the current range with plain text.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `text` | `string` | — | Text to transfer or display. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L75)

<a id="function-function-miniguilib-rich-text-windows-savefile-dynamic-savefile-dynamic-control-string-path-miniguilib-rich-text-windows-ml2-1029570219"></a>
### saveFile

```ml2
dynamic saveFile(dynamic control, string path)
```

Windows backend. Write a complete RTF document including formatting. Returns the file write result.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L30)

<a id="function-function-miniguilib-rich-text-windows-savertf-dynamic-savertf-dynamic-control-bool-selectiononly-false-miniguilib-rich-text-windows-ml2-442014949"></a>
### saveRtf

```ml2
dynamic saveRtf(dynamic control, bool selectionOnly = false)
```

Windows backend. Export the document or selection with formatting intact. Returns RTF bytes or error 7185 if export fails.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `selectionOnly` | `bool` | <code>false</code> | Operate on the current range instead of the full document. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L20)

<a id="function-function-miniguilib-rich-text-windows-select-bool-select-dynamic-control-int-start-int-finish-miniguilib-rich-text-windows-ml2-1289275249"></a>
### select

```ml2
bool select(dynamic control, int start, int finish)
```

Windows backend. Set the editor range or collapse it to a caret.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `start` | `int` | — | First character position. |
| `finish` | `int` | — | End character position. |


**Returns:** Whether the selection was applied.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L40)

<a id="function-function-miniguilib-rich-text-windows-selection-dynamic-selection-dynamic-control-miniguilib-rich-text-windows-ml2-477331733"></a>
### selection

```ml2
dynamic selection(dynamic control)
```

Windows backend. Read the editor's current range. Returns start and end positions.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L34)

<a id="function-function-miniguilib-rich-text-windows-undo-bool-undo-dynamic-control-miniguilib-rich-text-windows-ml2-1245773148"></a>
### undo

```ml2
bool undo(dynamic control)
```

Windows backend. Reverse the last available edit.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text_windows.ml2#L79)
