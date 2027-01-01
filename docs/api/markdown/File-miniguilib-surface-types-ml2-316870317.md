# `MiniGuiLib/surface_types.ml2`

[Home](README.md) · [Files](Files.md)

Normalized input records, Unicode composition, wheel and key translation.

Package: [`MiniGuiLib.surface_types`](Package-miniguilib-surface-types-1531930511.md)

Reachable from entry: **no**

## Declarations

<a id="function-function-miniguilib-surface-types-codepointtext-string-codepointtext-int-value-miniguilib-surface-types-ml2-127675919"></a>
### codepointText

```ml2
string codepointText(int value)
```

UTF-8 output for Windows WM_CHAR UTF-16 code units. Surrogates are joined across messages; isolated surrogates become U+FFFD rather than invalid UTF-8. Encode a Unicode scalar as application text.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `int` | — | Unicode scalar value. |


**Returns:** UTF-8 string for the character.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_types.ml2#L126)

<a id="function-function-miniguilib-surface-types-event-dynamic-event-string-kind-string-text-int-key-0-int-x-0-int-y-0-int-width-0-int-height-0-bool-ctrl-false-bool-shift-false-bool-alt-false-int-clickcount-1-miniguilib-surface-types-ml2-1356289374"></a>
### event

```ml2
dynamic event(string kind, string text = "", int key = 0, int x = 0, int y = 0, int width = 0, int height = 0, bool ctrl = false, bool shift = false, bool alt = false, int clickCount = 1)
```

Construct an input record with neutral defaults for unused fields. Returns a UiEvent for the controller.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `kind` | `string` | — | Normalized event name. |
| `text` | `string` | <code>&#34;&#34;</code> | Text to transfer or display. |
| `key` | `int` | <code>0</code> | Virtual key code or pointer action. |
| `x` | `int` | <code>0</code> | Horizontal client coordinate in pixels. |
| `y` | `int` | <code>0</code> | Vertical client coordinate in pixels. |
| `width` | `int` | <code>0</code> | Horizontal extent in pixels. |
| `height` | `int` | <code>0</code> | Vertical extent in pixels. |
| `ctrl` | `bool` | <code>false</code> | Whether Control is down. |
| `shift` | `bool` | <code>false</code> | Whether Shift is down. |
| `alt` | `bool` | <code>false</code> | Whether Alt is down. |
| `clickCount` | `int` | <code>1</code> | Consecutive clicks for this event. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_types.ml2#L46)

<a id="function-function-miniguilib-surface-types-functionkey-bool-functionkey-int-key-miniguilib-surface-types-ml2-1819953206"></a>
### functionKey

```ml2
bool functionKey(int key)
```

Win32 virtual-key values are already uppercase for letter commands. They must not pass through ASCII lowercase folding: VK_F1..VK_F11 overlap the ASCII range p..z (for example VK_F5=116 would otherwise become 'T'=84). Recognize the virtual-key range F1 through F24.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `key` | `int` | — | Virtual key code or pointer action. |


**Returns:** True for a function key.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_types.ml2#L180)

<a id="function-function-miniguilib-surface-types-keyevent-dynamic-keyevent-int-key-string-text-bool-ctrl-false-bool-shift-false-bool-alt-false-bool-altgr-false-miniguilib-surface-types-ml2-1394537516"></a>
### keyEvent

```ml2
dynamic keyEvent(int key, string text = "", bool ctrl = false, bool shift = false, bool alt = false, bool altGr = false)
```

Text and command keys are separate. AltGr may produce ordinary text while Ctrl+RightAlt is reported; command dispatch must require ctrl && !alt. Separate command keystrokes from text and preserve AltGr input. Returns a normalized key event.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `key` | `int` | — | Virtual key code or pointer action. |
| `text` | `string` | <code>&#34;&#34;</code> | Text to transfer or display. |
| `ctrl` | `bool` | <code>false</code> | Whether Control is down. |
| `shift` | `bool` | <code>false</code> | Whether Shift is down. |
| `alt` | `bool` | <code>false</code> | Whether Alt is down. |
| `altGr` | `bool` | <code>false</code> | Preserve printable text produced by AltGr. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_types.ml2#L63)

<a id="function-function-miniguilib-surface-types-navigationkey-bool-navigationkey-int-key-miniguilib-surface-types-ml2-506219678"></a>
### navigationKey

```ml2
bool navigationKey(int key)
```

Test for cursor movement, editing and traversal keys.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `key` | `int` | — | Virtual key code or pointer action. |


**Returns:** True for a recognized navigation key.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_types.ml2#L101)

- [MiniGuiLib.surface_types.UiEvent](Type-miniguilib-surface-types-uievent-1200978907.md) — struct
<a id="function-function-miniguilib-surface-types-utf16input-dynamic-utf16input-int-pendinghigh-int-unit-miniguilib-surface-types-ml2-1345717196"></a>
### utf16Input

```ml2
dynamic utf16Input(int pendingHigh, int unit)
```

Combine a Windows UTF-16 unit with any pending high surrogate. Returns the next pending surrogate and emitted text.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `pendingHigh` | `int` | — | High surrogate from a preceding event, or zero. |
| `unit` | `int` | — | Next UTF-16 code unit. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_types.ml2#L152)

<a id="function-function-miniguilib-surface-types-wheeldelta-dynamic-wheeldelta-int-remainder-int-delta-miniguilib-surface-types-ml2-249107376"></a>
### wheelDelta

```ml2
dynamic wheelDelta(int remainder, int delta)
```

Win32 wheels may send less than WHEEL_DELTA (120). Retain the fraction; negative partial notches must not be rounded down to an entire step. Accumulate partial wheel rotations in 120-unit steps. Returns whole steps followed by the remaining delta.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `remainder` | `int` | — | Unconsumed wheel units from the previous event. |
| `delta` | `int` | — | Signed wheel movement in native units. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_types.ml2#L113)

<a id="function-function-miniguilib-surface-types-windowscommandkey-dynamic-windowscommandkey-int-key-bool-ctrl-false-bool-shift-false-bool-alt-false-miniguilib-surface-types-ml2-1081972333"></a>
### windowsCommandKey

```ml2
dynamic windowsCommandKey(int key, bool ctrl = false, bool shift = false, bool alt = false)
```

Translate a Windows command key without producing printable text. Returns a normalized command event.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `key` | `int` | — | Virtual key code or pointer action. |
| `ctrl` | `bool` | <code>false</code> | Whether Control is down. |
| `shift` | `bool` | <code>false</code> | Whether Shift is down. |
| `alt` | `bool` | <code>false</code> | Whether Alt is down. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_types.ml2#L188)

<a id="function-function-miniguilib-surface-types-x11keycode-int-x11keycode-int-key-miniguilib-surface-types-ml2-1339587193"></a>
### x11KeyCode

```ml2
int x11KeyCode(int key)
```

X11 keysyms for the navigation keys supported by this application. Shift+Tab has a separate keysym even though it remains the same key with a modifier. Map supported X11 navigation keysyms to shared key values.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `key` | `int` | — | X11 keysym to translate. |


**Returns:** Portable key code or the original keysym.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/surface_types.ml2#L79)
