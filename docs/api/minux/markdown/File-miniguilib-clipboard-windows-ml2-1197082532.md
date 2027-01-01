# `MiniGuiLib/clipboard_windows.ml2`

[Home](README.md) · [Files](Files.md)

Windows Unicode clipboard transfers and ownership of movable global memory.

Package: [`MiniGuiLib.clipboard_windows`](Package-miniguilib-clipboard-windows-2144252922.md)

Reachable from entry: **no**

## Imports

- `clipboard_text.ml2` as `textCodec` → [MiniGuiLib/clipboard_text.ml2](File-miniguilib-clipboard-text-ml2-601017038.md)

## Declarations

<a id="extern_function-extern-function-miniguilib-clipboard-windows-closeclipboard-extern-bool-closeclipboard-from-user32-dll-miniguilib-clipboard-windows-ml2-278626619"></a>
### CloseClipboard

```ml2
extern bool CloseClipboard() from "user32.dll"
```

Bind CloseClipboard from user32.dll for clipboard windows.


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L20)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-emptyclipboard-extern-bool-emptyclipboard-from-user32-dll-miniguilib-clipboard-windows-ml2-834214697"></a>
### EmptyClipboard

```ml2
extern bool EmptyClipboard() from "user32.dll"
```

Bind EmptyClipboard from user32.dll for clipboard windows.


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L24)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-getclipboarddata-extern-ptr-getclipboarddata-u32-format-from-user32-dll-miniguilib-clipboard-windows-ml2-736785466"></a>
### GetClipboardData

```ml2
extern ptr GetClipboardData(u32 format) from "user32.dll"
```

Bind GetClipboardData from user32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `format` | `u32` | — | Native clipboard format identifier. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L34)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-getlasterror-extern-u32-getlasterror-from-kernel32-dll-miniguilib-clipboard-windows-ml2-624709625"></a>
### GetLastError

```ml2
extern u32 GetLastError() from "kernel32.dll"
```

Bind GetLastError from kernel32.dll for clipboard windows.


**Returns:** Unsigned status, identifier or count from GetLastError.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L70)

<a id="function-function-miniguilib-clipboard-windows-gettext-dynamic-gettext-dynamic-owner-miniguilib-clipboard-windows-ml2-1171354535"></a>
### getText

```ml2
dynamic getText(dynamic owner)
```

Open the clipboard for a bounded Unicode read and close it afterward. Returns text, an empty string when absent, or a native error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `dynamic` | — | Native window handle for the clipboard operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L117)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-globalalloc-extern-ptr-globalalloc-u32-flags-u64-size-from-kernel32-dll-miniguilib-clipboard-windows-ml2-1382197548"></a>
### GlobalAlloc

```ml2
extern ptr GlobalAlloc(u32 flags, u64 size) from "kernel32.dll"
```

Bind GlobalAlloc from kernel32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `flags` | `u32` | — | Option bits defined by this entry point. |
| `size` | `u64` | — | Buffer or structure size as defined by the native call. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L46)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-globalfree-extern-ptr-globalfree-ptr-memory-from-kernel32-dll-miniguilib-clipboard-windows-ml2-565165892"></a>
### GlobalFree

```ml2
extern ptr GlobalFree(ptr memory) from "kernel32.dll"
```

Bind GlobalFree from kernel32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `memory` | `ptr` | — | Global allocation for Unicode text. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L51)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-globallock-extern-ptr-globallock-ptr-memory-from-kernel32-dll-miniguilib-clipboard-windows-ml2-828854124"></a>
### GlobalLock

```ml2
extern ptr GlobalLock(ptr memory) from "kernel32.dll"
```

Bind GlobalLock from kernel32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `memory` | `ptr` | — | Global allocation for Unicode text. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L56)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-globalsize-extern-u64-globalsize-ptr-memory-from-kernel32-dll-miniguilib-clipboard-windows-ml2-896506359"></a>
### GlobalSize

```ml2
extern u64 GlobalSize(ptr memory) from "kernel32.dll"
```

Bind GlobalSize from kernel32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `memory` | `ptr` | — | Global allocation for Unicode text. |


**Returns:** Native 64-bit identifier or value.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L66)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-globalunlock-extern-bool-globalunlock-ptr-memory-from-kernel32-dll-miniguilib-clipboard-windows-ml2-1994278546"></a>
### GlobalUnlock

```ml2
extern bool GlobalUnlock(ptr memory) from "kernel32.dll"
```

Bind GlobalUnlock from kernel32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `memory` | `ptr` | — | Global allocation for Unicode text. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L61)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-isclipboardformatavailable-extern-bool-isclipboardformatavailable-u32-format-from-user32-dll-miniguilib-clipboard-windows-ml2-1686398770"></a>
### IsClipboardFormatAvailable

```ml2
extern bool IsClipboardFormatAvailable(u32 format) from "user32.dll"
```

Bind IsClipboardFormatAvailable from user32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `format` | `u32` | — | Native clipboard format identifier. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L29)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-iswindow-extern-bool-iswindow-ptr-window-from-user32-dll-miniguilib-clipboard-windows-ml2-956095345"></a>
### IsWindow

```ml2
extern bool IsWindow(ptr window) from "user32.dll"
```

Bind IsWindow from user32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `window` | `ptr` | — | Native window handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L11)

<a id="function-function-miniguilib-clipboard-windows-nativeerror-dynamic-nativeerror-string-operation-int-code-miniguilib-clipboard-windows-ml2-92605485"></a>
### nativeError

```ml2
dynamic nativeError(string operation, int code)
```

Internal helper. Attach the Windows error code to a clipboard failure. Returns a MiniGui clipboard error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `operation` | `string` | — | Native operation that failed. |
| `code` | `int` | — | Native error or hook status code. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L86)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-openclipboard-extern-bool-openclipboard-ptr-owner-from-user32-dll-miniguilib-clipboard-windows-ml2-730711428"></a>
### OpenClipboard

```ml2
extern bool OpenClipboard(ptr owner) from "user32.dll"
```

Bind OpenClipboard from user32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — | Native owner handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L16)

<a id="function-function-miniguilib-clipboard-windows-publishopenedtext-dynamic-publishopenedtext-dynamic-memory-miniguilib-clipboard-windows-ml2-2101890631"></a>
### publishOpenedText

```ml2
dynamic publishOpenedText(dynamic memory)
```

A successful return is the sole ownership-transfer point. The caller frees the allocation on failure, but never after SetClipboardData succeeds. Internal helper. Transfer the allocated Unicode buffer to the open clipboard.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `memory` | `dynamic` | — | Global allocation for Unicode text. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L133)

<a id="function-function-miniguilib-clipboard-windows-readopenedtext-dynamic-readopenedtext-miniguilib-clipboard-windows-ml2-2087104433"></a>
### readOpenedText

```ml2
dynamic readOpenedText()
```

Caller always closes the clipboard, including when allocation or decoding raises a MiniLang error. The OS owns the returned HGLOBAL; never free it. Internal helper. Copy and decode Unicode data while the clipboard is open. Returns copied text or a clipboard error.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L95)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-rtlmovememory-extern-void-rtlmovememory-ptr-destination-ptr-source-u64-count-from-kernel32-dll-miniguilib-clipboard-windows-ml2-38273382"></a>
### RtlMoveMemory

```ml2
extern void RtlMoveMemory(ptr destination, ptr source, u64 count) from "kernel32.dll"
```

Bind RtlMoveMemory from kernel32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `destination` | `ptr` | — | Output address or target drawing context. |
| `source` | `ptr` | — | Source buffer or device context. |
| `count` | `u64` | — | Number of elements in the input or output buffer. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L80)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-setclipboarddata-extern-ptr-setclipboarddata-u32-format-ptr-memory-from-user32-dll-miniguilib-clipboard-windows-ml2-1597757439"></a>
### SetClipboardData

```ml2
extern ptr SetClipboardData(u32 format, ptr memory) from "user32.dll"
```

Bind SetClipboardData from user32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `format` | `u32` | — | Native clipboard format identifier. |
| `memory` | `ptr` | — | Global allocation for Unicode text. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L40)

<a id="extern_function-extern-function-miniguilib-clipboard-windows-setlasterror-extern-void-setlasterror-u32-code-from-kernel32-dll-miniguilib-clipboard-windows-ml2-917161588"></a>
### SetLastError

```ml2
extern void SetLastError(u32 code) from "kernel32.dll"
```

Bind SetLastError from kernel32.dll for clipboard windows.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `code` | `u32` | — | Native error or hook status code. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L74)

<a id="function-function-miniguilib-clipboard-windows-settext-dynamic-settext-dynamic-owner-string-text-miniguilib-clipboard-windows-ml2-583211841"></a>
### setText

```ml2
dynamic setText(dynamic owner, string text)
```

Convert text before replacing the native clipboard contents.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `dynamic` | — | Native window handle for the clipboard operation. |
| `text` | `string` | — | Text to transfer or display. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_windows.ml2#L143)
