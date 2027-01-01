# `MiniGuiLib/clipboard_text.ml2`

[Home](README.md) · [Files](Files.md)

Bounded conversion between UTF-8 application text and Unicode clipboard payloads.

Package: [`MiniGuiLib.clipboard_text`](Package-miniguilib-clipboard-text-2072211310.md)

Reachable from entry: **no**

## Imports

- `std/string_builder.ml` as `builders` → `../MiniLangCompilerML/std/string_builder.ml` — external dependency
- `surface_types.ml2` as `characters` → [MiniGuiLib/surface_types.ml2](File-miniguilib-surface-types-ml2-316870317.md)

## Declarations

<a id="function-function-miniguilib-clipboard-text-checklimit-dynamic-checklimit-int-limit-miniguilib-clipboard-text-ml2-2020924171"></a>
### checkLimit

```ml2
dynamic checkLimit(int limit)
```

Validate the caller's budget including the UTF-16 terminator. Returns true for 2 through 16777216 bytes, otherwise error 7118.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `limit` | `int` | — | Maximum number of bytes including the terminator. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_text.ml2#L16)

<a id="function-function-miniguilib-clipboard-text-decodeutf16-dynamic-decodeutf16-dynamic-source-int-limit-16777216-miniguilib-clipboard-text-ml2-705660397"></a>
### decodeUtf16

```ml2
dynamic decodeUtf16(dynamic source, int limit = 16777216)
```

The native allocation size can include padding. Stop at a complete UTF-16 NUL within the bounded allocation; never scan beyond the supplied bytes. Isolated surrogates use the same U+FFFD policy as WM_CHAR input. Decode a bounded Unicode clipboard buffer and normalize line endings. Returns UTF-8 text with LF line breaks.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `source` | `dynamic` | — | UTF-16LE bytes with a terminating NUL. |
| `limit` | `int` | <code>16777216</code> | Maximum number of bytes including the terminator. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_text.ml2#L113)

<a id="function-function-miniguilib-clipboard-text-encode-dynamic-encode-dynamic-text-int-limit-16777216-miniguilib-clipboard-text-ml2-1080261397"></a>
### encode

```ml2
dynamic encode(dynamic text, int limit = 16777216)
```

Convert application text to a bounded Unicode clipboard buffer. Returns terminated UTF-16LE payload or a conversion error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `dynamic` | — | Text to transfer or display. |
| `limit` | `int` | <code>16777216</code> | Maximum number of bytes including the terminator. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_text.ml2#L100)

<a id="function-function-miniguilib-clipboard-text-encodeutf8-dynamic-encodeutf8-dynamic-source-int-limit-16777216-miniguilib-clipboard-text-ml2-1998743181"></a>
### encodeUtf8

```ml2
dynamic encodeUtf8(dynamic source, int limit = 16777216)
```

Accept bytes here so malformed UTF-8 can be checked without relying on a platform string decoder. Two passes allocate exactly the required buffer. Validate raw UTF-8 and normalize line breaks before encoding. Returns NUL-terminated UTF-16LE bytes with CRLF line breaks.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `source` | `dynamic` | — | Raw UTF-8 bytes without a terminator. |
| `limit` | `int` | <code>16777216</code> | Maximum number of bytes including the terminator. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_text.ml2#L29)

<a id="function-function-miniguilib-clipboard-text-maximumbytes-int-maximumbytes-miniguilib-clipboard-text-ml2-1260365611"></a>
### maximumBytes

```ml2
int maximumBytes()
```

Report the hard limit for clipboard transfers.


**Returns:** Maximum payload size in bytes.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/clipboard_text.ml2#L11)
