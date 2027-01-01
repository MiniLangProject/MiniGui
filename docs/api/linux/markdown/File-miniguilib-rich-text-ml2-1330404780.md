# `MiniGuiLib/rich_text.ml2`

[Home](README.md) · [Files](Files.md)

RichTextBox selection, formatting and bounded RTF exchange on Windows and GTK.

Package: [`MiniGuiLib.rich_text`](Package-miniguilib-rich-text-252650874.md)

Reachable from entry: **no**

## Imports

- `std/bytes.ml` as `bin` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `std/fs.ml` as `fs` → `../MiniLangCompilerML/std/fs.ml` — external dependency

## Declarations

<a id="function-function-miniguilib-rich-text-copy-bool-copy-dynamic-control-miniguilib-rich-text-ml2-157665508"></a>
### copy

```ml2
bool copy(dynamic control)
```

Copy the current selection to the clipboard.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L231)

<a id="function-function-miniguilib-rich-text-cut-bool-cut-dynamic-control-miniguilib-rich-text-ml2-1659555804"></a>
### cut

```ml2
bool cut(dynamic control)
```

Copy the selected content to the clipboard and remove it.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L227)

<a id="function-function-miniguilib-rich-text-formatparagraph-bool-formatparagraph-dynamic-control-int-alignment-0-int-indent-1-int-hanging-1-int-spacingafter-1-int-numbering-1-miniguilib-rich-text-ml2-1594645137"></a>
### formatParagraph

```ml2
bool formatParagraph(dynamic control, int alignment = 0, int indent = -1, int hanging = -1, int spacingAfter = -1, int numbering = -1)
```

Update paragraph alignment, indents, spacing and list style.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `alignment` | `int` | <code>0</code> | Paragraph alignment code. |
| `indent` | `int` | <code>&#45;1</code> | Paragraph indentation in twips. |
| `hanging` | `int` | <code>&#45;1</code> | Offset of the first line in twips. |
| `spacingAfter` | `int` | <code>&#45;1</code> | Space below a paragraph in twips. |
| `numbering` | `int` | <code>&#45;1</code> | List numbering mode. |


**Returns:** Whether the editor accepted the paragraph settings.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L205)

<a id="function-function-miniguilib-rich-text-formatselection-bool-formatselection-dynamic-control-string-font-int-twips-0-int-foreground-1-int-background-1-int-mask-0-int-effects-0-miniguilib-rich-text-ml2-1530538999"></a>
### formatSelection

```ml2
bool formatSelection(dynamic control, string font = "", int twips = 0, int foreground = -1, int background = -1, int mask = 0, int effects = 0)
```

Bold 1, italic 2, underline 4, strikethrough 8. Apply selected character attributes to the current range.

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

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L191)

<a id="function-function-miniguilib-rich-text-loadrtf-dynamic-loadrtf-dynamic-control-dynamic-document-bool-selectiononly-false-miniguilib-rich-text-ml2-1510114463"></a>
### loadRtf

```ml2
dynamic loadRtf(dynamic control, dynamic document, bool selectionOnly = false)
```

Import at most 16 MiB of RTF into a control or its selection. Returns true on success, or error 7185 for invalid or rejected input.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `document` | `dynamic` | — | RTF bytes, up to 16 MiB. |
| `selectionOnly` | `bool` | <code>false</code> | Operate on the current range instead of the full document. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L119)

<a id="extern_function-extern-function-miniguilib-rich-text-mg-rtf-character-extern-i32-mg-rtf-character-ptr-control-cstr-font-i32-twips-i32-foreground-i32-background-i32-mask-i32-effects-from-origin-libminigui-gtk-so-miniguilib-rich-text-ml2-1638398942"></a>
### mg_rtf_character

```ml2
extern i32 mg_rtf_character(ptr control, cstr font, i32 twips, i32 foreground, i32 background, i32 mask, i32 effects) from "$ORIGIN/libminigui_gtk.so"
```

Update character attributes under the requested format mask.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `ptr` | — | Native editor or widget handle. |
| `font` | `cstr` | — | Font face name. |
| `twips` | `i32` | — | Font size in twentieths of a point. |
| `foreground` | `i32` | — | Foreground RGB color. |
| `background` | `i32` | — | Background RGB color. |
| `mask` | `i32` | — | Character attributes to modify. |
| `effects` | `i32` | — | Effects enabled within the mask. |


**Returns:** Signed bridge result from mg_rtf_character.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L93)

<a id="extern_function-extern-function-miniguilib-rich-text-mg-rtf-edit-extern-i32-mg-rtf-edit-ptr-control-i32-action-cstr-text-from-origin-libminigui-gtk-so-miniguilib-rich-text-ml2-1072518864"></a>
### mg_rtf_edit

```ml2
extern i32 mg_rtf_edit(ptr control, i32 action, cstr text) from "$ORIGIN/libminigui_gtk.so"
```

Execute a selection edit or undo command.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `ptr` | — | Native editor or widget handle. |
| `action` | `i32` | — | Native edit command. |
| `text` | `cstr` | — | Text to transfer or display. |


**Returns:** Signed bridge result from mg_rtf_edit.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L110)

<a id="extern_function-extern-function-miniguilib-rich-text-mg-rtf-load-extern-i32-mg-rtf-load-ptr-control-bytes-document-i32-size-bool-selection-from-origin-libminigui-gtk-so-miniguilib-rich-text-ml2-784594822"></a>
### mg_rtf_load

```ml2
extern i32 mg_rtf_load(ptr control, bytes document, i32 size, bool selection) from "$ORIGIN/libminigui_gtk.so"
```

Import RichTextBox data from the given byte range.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `ptr` | — | Native editor or widget handle. |
| `document` | `bytes` | — | RTF bytes, up to 16 MiB. |
| `size` | `i32` | — | Buffer or structure size as defined by the native call. |
| `selection` | `bool` | — | Restrict the operation to the current text range. |


**Returns:** Signed bridge result from mg_rtf_load.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L67)

<a id="extern_function-extern-function-miniguilib-rich-text-mg-rtf-paragraph-extern-i32-mg-rtf-paragraph-ptr-control-i32-alignment-i32-indent-i32-hanging-i32-spacing-i32-numbering-from-origin-libminigui-gtk-so-miniguilib-rich-text-ml2-1532223280"></a>
### mg_rtf_paragraph

```ml2
extern i32 mg_rtf_paragraph(ptr control, i32 alignment, i32 indent, i32 hanging, i32 spacing, i32 numbering) from "$ORIGIN/libminigui_gtk.so"
```

Apply paragraph indents, spacing and list options.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `ptr` | — | Native editor or widget handle. |
| `alignment` | `i32` | — | Paragraph alignment code. |
| `indent` | `i32` | — | Paragraph indentation in twips. |
| `hanging` | `i32` | — | Offset of the first line in twips. |
| `spacing` | `i32` | — | Space following the paragraph. |
| `numbering` | `i32` | — | List numbering mode. |


**Returns:** Signed bridge result from mg_rtf_paragraph.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L103)

<a id="extern_function-extern-function-miniguilib-rich-text-mg-rtf-save-extern-i32-mg-rtf-save-ptr-control-ptr-output-i32-capacity-bool-selection-from-origin-libminigui-gtk-so-miniguilib-rich-text-ml2-141841742"></a>
### mg_rtf_save

```ml2
extern i32 mg_rtf_save(ptr control, ptr output, i32 capacity, bool selection) from "$ORIGIN/libminigui_gtk.so"
```

Query the encoded size or copy RTF into the supplied buffer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `ptr` | — | Native editor or widget handle. |
| `output` | `ptr` | — | Buffer receiving the native result. |
| `capacity` | `i32` | — | Maximum available output capacity. |
| `selection` | `bool` | — | Restrict the operation to the current text range. |


**Returns:** Signed bridge result from mg_rtf_save.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L75)

<a id="extern_function-extern-function-miniguilib-rich-text-mg-rtf-selection-extern-i32-mg-rtf-selection-ptr-control-bytes-positions-i32-write-from-origin-libminigui-gtk-so-miniguilib-rich-text-ml2-957411233"></a>
### mg_rtf_selection

```ml2
extern i32 mg_rtf_selection(ptr control, bytes positions, i32 write) from "$ORIGIN/libminigui_gtk.so"
```

Read or write the editor selection endpoints.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `ptr` | — | Native editor or widget handle. |
| `positions` | `bytes` | — | Start and end character positions. |
| `write` | `i32` | — | Write new positions rather than reading the selection. |


**Returns:** Signed bridge result from mg_rtf_selection.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L82)

<a id="function-function-miniguilib-rich-text-openfile-dynamic-openfile-dynamic-control-string-path-miniguilib-rich-text-ml2-982048945"></a>
### openFile

```ml2
dynamic openFile(dynamic control, string path)
```

Load an RTF file into the entire document after checking its size. Returns the import result or file error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L146)

<a id="function-function-miniguilib-rich-text-paste-bool-paste-dynamic-control-miniguilib-rich-text-ml2-1895300970"></a>
### paste

```ml2
bool paste(dynamic control)
```

Insert clipboard contents at the current selection.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L235)

<a id="function-function-miniguilib-rich-text-redo-bool-redo-dynamic-control-miniguilib-rich-text-ml2-1457774444"></a>
### redo

```ml2
bool redo(dynamic control)
```

Reapply an undone edit.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L223)

<a id="function-function-miniguilib-rich-text-replace-bool-replace-dynamic-control-string-text-miniguilib-rich-text-ml2-984406332"></a>
### replace

```ml2
bool replace(dynamic control, string text)
```

Replace the current range with plain text.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `text` | `string` | — | Text to transfer or display. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L215)

<a id="function-function-miniguilib-rich-text-savefile-dynamic-savefile-dynamic-control-string-path-miniguilib-rich-text-ml2-1886156951"></a>
### saveFile

```ml2
dynamic saveFile(dynamic control, string path)
```

Write a complete RTF document including formatting. Returns the file write result.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `path` | `string` | — | File path for this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L156)

<a id="function-function-miniguilib-rich-text-savertf-dynamic-savertf-dynamic-control-bool-selectiononly-false-miniguilib-rich-text-ml2-1594703849"></a>
### saveRtf

```ml2
dynamic saveRtf(dynamic control, bool selectionOnly = false)
```

Export the document or selection with formatting intact. Returns RTF bytes or error 7185 if export fails.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `selectionOnly` | `bool` | <code>false</code> | Operate on the current range instead of the full document. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L132)

<a id="function-function-miniguilib-rich-text-select-bool-select-dynamic-control-int-start-int-finish-miniguilib-rich-text-ml2-371532321"></a>
### select

```ml2
bool select(dynamic control, int start, int finish)
```

Set the editor range or collapse it to a caret.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |
| `start` | `int` | — | First character position. |
| `finish` | `int` | — | End character position. |


**Returns:** Whether the selection was applied.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L173)

<a id="function-function-miniguilib-rich-text-selection-dynamic-selection-dynamic-control-miniguilib-rich-text-ml2-364295973"></a>
### selection

```ml2
dynamic selection(dynamic control)
```

Read the editor's current range. Returns start and end positions.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L161)

<a id="function-function-miniguilib-rich-text-undo-bool-undo-dynamic-control-miniguilib-rich-text-ml2-1798287568"></a>
### undo

```ml2
bool undo(dynamic control)
```

Reverse the last available edit.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `control` | `dynamic` | — | Live control owned by the GUI thread. |


**Returns:** True when the operation succeeds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/rich_text.ml2#L219)
