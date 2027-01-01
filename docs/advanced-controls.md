# Advanced controls

This guide covers Windows and GTK. On MinUX, see the
[platform guide](platforms.md). WebView, tray and advanced editor controls
are unavailable there.

The `examples/advanced-controls` application demonstrates the new controls.
All use the usual `app, parent, id, text, x, y, width, height` constructor
parameters unless stated otherwise. They also accept common MSON sizing,
visibility and layout properties.

## RichTextBox and CodeEditor

`RichTextBox` is a multiline rich-text editor. Use `Control.getText`,
`Control.setText`, `Control.setReadOnly` and `RichTextBox.formatRange`:

```ml
Gui.RichTextBox.formatRange(ui.richText, 0, 7, "#3867d6", true, false)
```

The last two arguments select bold and italic. Both runtimes use UTF-16
positions with an exclusive range end. Plain-text get/set uses UTF-8.
Use [`MiniGuiLib.rich_text`](VIEW_COMPOSITION.md#rich-text-and-rtf) for RTF
import and export, selection, clipboard editing, and paragraph formatting.

`CodeEditor` adds a monospace editing surface and syntax coloring. Its `language`
property accepts `minilang`, `python`, `json`, `c`, `cpp` or an empty string.
Windows uses a lightweight keyword/string/comment highlighter over RichEdit.
Linux uses GtkSourceView with a MiniLang highlighter. Both editors display line
numbers in the gutter, including the first number in an empty document.
Click a line number to move the caret to the start of its line. Ctrl+click or
double-click selects that line, and Shift+click extends the selection to it.
Both editors preserve leading whitespace on Enter, up to the caret when it is
inside the indentation. The change callback receives the completed edit once.
Completion, diagnostics and debugging are not implemented.

JSON mode colors keys, strings, numbers, Boolean values, `null`, and escapes
using the Classic scheme on both targets. Set the language to an empty string
to clear syntax colors. Both targets use a red background for unexpected
tokens in `{"value": ++1}` and invalid escapes such as `"bad\q"`. GtkSourceView
also uses bold text for these marks. Windows applies language-specific rules
for Python, C, and C++, using the Classic colors for keywords, types, comments,
strings, escapes, numbers and preprocessor directives. GtkSourceView supplies
the Linux grammars. Token coverage can still differ in nested constructs.

Run `tests/presentation/run.ps1 -NativeCodeEditor` on Windows or
`TEST_NATIVE_CODE_EDITOR=1 bash tests/presentation/run.sh` on Linux to test
native keys, change callbacks, line-number rendering, gutter clicks and syntax
colors in JSON, Python, C, and C++.

Tab inserts a tab at the caret or replaces a partial selection on one line.
It indents the selection by one level when it covers a whole line or crosses
a line break. Shift+Tab removes one level from the affected lines. When a
selection ends at the start of a line, the edit excludes that line. A block
edit takes one undo or redo and delivers one change callback.

## PropertyGrid

`PropertyGrid.create(..., items)` accepts property/value rows:

```json
{
  "id": "properties",
  "type": "PropertyGrid",
  "properties": {
    "items": [["Name", "Ada"], ["Language", "MiniLang"]],
    "width": 320,
    "height": 160
  }
}
```

Use `PropertyGrid.getValue(control, row)` and
`PropertyGrid.setValue(control, row, value)`. It is an editable two-column
DataGrid; values are strings. This first version does not infer custom editors
or validation rules from an object model.

## WebView

`WebView` embeds WebView2 on Windows and WebKitGTK on Linux. Use either `url`
or `html` in MSON. If both are specified, HTML is applied last.
Linux requests Arial for the generic sans-serif family to match the usual
Windows metrics. Page styles and the installed fallback fonts still determine
the final text layout.

```ml
Gui.WebView.navigate(ui.browser, "https://example.org")
Gui.WebView.loadHtml(ui.browser, "<h1>Hello MiniGui</h1>")
status = Gui.WebView.getStatus(ui.browser)
```

Status is `0` during initialization/loading, `1` when usable, and `-1` for a
reported initialization failure. Initialization is asynchronous: the application
must process native messages. A successful navigation request is not proof that
a remote server loaded successfully. The API currently provides no JavaScript
bridge or navigation-completed event. Web content runs with the browser engine's
normal behavior; only load content appropriate for the application.

## TrayIcon

`TrayIcon` is a non-layout desktop entry. Set its `items` to context-menu labels.
A click handler receives the selected zero-based menu index in `event.newValue`.
It receives `-1` for direct activation. Linux direct activation requires a
desktop that forwards StatusNotifier activation with Ayatana 0.6.1 or later.
An X11 tray with XEmbed also supports direct activation when the runtime
Ayatana class layout matches the build headers.

```json
{
  "id": "tray",
  "type": "TrayIcon",
  "properties": {"text": "My application", "items": ["Show", "Exit"]},
  "events": {"click": "onTray"}
}
```

`TrayIcon.setIcon` accepts an ICO file on Windows and an icon name/path on Linux.
Pass an empty string to restore the generic application icon. Linux visibility
depends on desktop tray support. Closing/disposal removes the tray resources.

## DrawingCanvas and Chart

`DrawingCanvas` retains drawing commands and repaints them after exposure:

```ml
Gui.DrawingCanvas.clear(ui.drawing)
Gui.DrawingCanvas.fillRect(ui.drawing, 10, 10, 120, 55, "#3867d6")
Gui.DrawingCanvas.line(ui.drawing, 10, 80, 230, 30, "#cc5544")
Gui.DrawingCanvas.drawText(ui.drawing, 10, 105, "MiniGui", "#202020")
```

`Chart` accepts a `values` array, `chartType` (`bar` or `line`) and `color`.
MSON validates nonnegative integer values. In code use
`Chart.setValues(control, values, chartType, color)`. Charts use the control size
at the time values are assigned; call it again after resizing to recompute the
plot. Axes, legends, negative values and interactive chart navigation are not
implemented.
