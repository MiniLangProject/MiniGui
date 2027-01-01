# Composing workspace views

The desktop integration examples here target Windows and Linux. For MinUX,
see [hosted controls and dialog limits](platforms.md). Its desktop bridge
composites controls into a single surface.

MiniGui can host a native MSON component beside an owner-drawn workspace.
Create the host once per document or tool pane. Keep document state in the
component model. The host can hide its mounted view during tab changes and
release the controls and subscriptions when the document closes.

```csharp
import MiniGuiLib.presentation as presentation;
import MiniGuiLib.view_host as hosts;
import "counter.gui.ml" as CounterView;

dynamic mountCounter(dynamic surfaceWindow)
{
    dynamic host = hosts.fromSurface(surfaceWindow, "counter",
        presentation.Rect(720, 140, 280, 180));
    hosts.attach(host, CounterView.create);
    return host;
}
```

Generate `counter.gui.ml` with `minigui generate counter.mson --component Counter`.
The same host API accepts a native application and container through
`hosts.create(app, parent, id, bounds)`.

Call `hosts.arrange` when the available rectangle changes. All native host
rectangles are in client pixels. Call `hosts.visible` when a mounted view
needs to be temporarily hidden, and `hosts.detach` before closing its parent.
A replacement releases the previous subtree first. The optional fourth
argument to `attach` is a cleanup callback. It receives the third argument
and can remove model subscriptions before the native subtree is destroyed.

On Windows and Linux, `hosts.fromSurface` mounts the component above the
painted workspace. The controls own input inside their native region.
Clicks outside that region reach the painted surface with client-pixel
coordinates. Use the same `surface.poll` loop to receive workspace input and
dispatch callbacks for hosted controls.

Run `tests/presentation/run.ps1 -NativeViewHost` on Windows or
`TEST_NATIVE_VIEW_HOST=1 bash tests/presentation/run.sh` on Linux to check
click routing, moving and hiding a native view, and reopening the surface.
The probe uses Python with Pillow. On Linux it also uses Xvfb, XTest and
`xdotool` to check physical coordinates at normal and double display scaling,
including pointer sampling over a hosted button for auto-hide. It verifies
that a separate classic window retains its callbacks when the surface closes.

## Scheduling and layout

- `MiniGuiLib.dispatcher` provides a bounded FIFO queue. A worker calls
  `post(queue, callback, context, scope, key)`. An optional key replaces pending
  work with the same scope and key. Cancel a document's scope on the GUI
  thread before releasing its controls. Posting returns false when the queue
  is full, stopped or the scope is cancelled.
- Call `surface.pollWithDispatcher(window, queue)` instead of `surface.poll`
  to process a bounded batch before input. A scheduled callback can post
  another callback. Already dequeued work is considered in progress. Stop
  and join producers before disposing of the dispatcher lock.
- `MiniGuiLib.layout` measures content and arranges stacks, a dock panel and
  a single-cell-per-child grid. It uses the existing pixel, Auto and Star
  tracks. `setSplit` clamps a splitter resize to the two panes' minimum
  sizes. Supply a leaf's measurement and arrange callbacks to connect it to
  custom controls. Legacy MSON generation and resize rules continue to work.
- Layout can work in 96-DPI units. Convert rectangles at the native boundary
  with `layout.toPixels` and `layout.fromPixels`. The Windows surface reports
  `dpiChanged` to a host that has enabled per-monitor DPI awareness. The
  application should reflow after a DPI change. The surface does not change
  an application's DPI manifest.

## Model, input and rendering

| Module | Operations |
| --- | --- |
| `MiniGuiLib.binding` | Observe property changes, bind a view callback, validate two-way edits, remove subscriptions and select a view factory by field type. |
| `MiniGuiLib.commands` | Resolve a command from a focused scope through its parents. Share its enabled state across menus, shortcuts and Ribbon. Route owner-drawn input with preview and bubble callbacks. |
| `MiniGuiLib.workspace_visuals` | Share a viewport transformation between drawing and hit testing. Paint overlays above normal items and allow noninteractive overlays to pass hits through. |
| `MiniGuiLib.annotations` | Draw clipped, formatted text runs and bitmap blocks in the workspace. Native text extents use the GDI font. SVG uses a deterministic estimate or a measurement callback supplied by the caller. |
| `MiniGuiLib.docking` | Move named panes between docked, auto-hide, floating and closed states. Save and restore placement and selection as plain records for the application's settings serializer. |
| `MiniGuiLib.dock_host` | Mount and remount a native component in a dock area, an auto-hide overlay rectangle or a floating window. |
| `MiniGuiLib.accessibility` | Describe owner-drawn elements with stable IDs, roles, names, bounds, focus order and actions. |

Bind properties and run view callbacks on the GUI thread. Pass model snapshots
from workers through the dispatcher.

## Interactive docking

Pass the shell's title-bar rectangles, drop targets and auto-hide tab rectangles
to `dock_interaction.handleWindow` on each Windows or Linux surface poll. The controller
tracks capture, applies a drag threshold and exposes the current drop target
through `drawPreview`. A drop on a target docks the pane. A drop away from the
targets opens a floating pane through `present`. Wayland uses the client
drop coordinates and the compositor chooses the floating window's position.
Call `pollFloating` for mounted floating panes. On Windows and X11, dragging
the system title bar over a target docks the pane again. Windows requires
`minigui_desktop.dll` and the default build profile for this operation. On
Wayland, drag the **Drag to dock** grip in the floating pane's title bar.
The rest of the title bar moves the window through the compositor.

Use `pin` for a title-bar pin button. Hovering over an unpinned tab reveals its
overlay after 140 ms. Moving away starts a 250 ms dismissal timer. Pass the
overlay's current focus state to `handleWindow` so editing inside it keeps it open.
The application supplies the shell's rectangles and renders its own chrome.

Run `TEST_NATIVE_FLOATING_DOCK=1 bash tests/presentation/run.sh` to check X11
redocking with a real Openbox title bar. The probe uses Python 3, Openbox, Xvfb,
`xdotool`, `xwininfo` and `xprop` at normal and double display scaling. Set
`OPENBOX` to a custom executable path when needed.

Run `TEST_NATIVE_WAYLAND_DOCK=1 bash tests/presentation/run.sh` to check the
Wayland grip and canceled drops in Weston. The probe uses Weston's X11 backend
inside Xvfb, `xdotool`, and Python 3 with Pillow's X11 capture support. Set
`WESTON` to a custom compositor executable when needed.

## Native accessibility

Import `MiniGuiLib.automation` to expose the owner-drawn semantic tree to
Windows UI Automation and Linux AT-SPI. Build and deploy `minigui_desktop.dll`
beside the application on Windows. The existing `MiniGuiLib.automation_windows`
import still works. Linux uses `libminigui_gtk.so` and the desktop's
accessibility bus.

Create a bridge with `automation.create(surfaceWindow, focusChanged, context)`.
Publish the root with `automation.publish(bridge, root, focusedId)` in
client-pixel coordinates whenever its structure, positions or focus change.
Use unique, stable element IDs. Assistive clients can navigate the tree,
read names, roles, descriptions and bounds, invoke actions and request focus.
Native child controls retain their platform accessibility providers.

Call `automation.drain(bridge)` in the UI loop. A focus request calls
`focusChanged(context, elementId)`. Publish again after changing the
application's logical focus. Closing the surface releases its providers.
The custom tree exposes roles, bounds, actions and focus. Custom Text and
Value patterns are outside this API.

On Linux, `TEST_NATIVE_AUTOMATION=1 ./tests/presentation/run.sh` exercises the
published tree from a separate AT-SPI client at display scales 1 and 2. It
requires D-Bus, Xvfb, xdotool, and the Python GI bindings with the AT-SPI 2.0
typelib. On Windows, `tests/presentation/run.ps1 -DesktopServices` checks the
portable facade and the existing desktop integration.

## Rich Text and RTF

Place a standard `RichTextBox` in MSON and import `MiniGuiLib.rich_text`
from Windows or Linux code-behind. Pass the control to `openFile` or
`loadRtf`. Use `saveFile` or `saveRtf` to export. The stream functions
accept RTF bytes and work on the whole document or the current selection.
Windows uses the Rich Edit engine and requires `minigui_desktop.dll`.
Linux uses the GTK text editor in `libminigui_gtk.so`. The existing
`MiniGuiLib.rich_text_windows` import remains available on Windows.

The editor API exposes selection and replacement, clipboard,
font, colors, bold, italics, underline, strikethrough, paragraph alignment,
indentation, spacing and numbering. Selection offsets are native UTF-16
positions. Font sizes and paragraph distances are in twips. These operations
can be bound to the app's toolbar or workspace commands. RTF inputs and outputs
are limited to 16 MiB. The drawing-surface annotations are independent of this
editor and retain their formatted-run and BMP presentation API.

Undo and redo restore text, formatting and selection for replacements,
formatted insertions, and character and paragraph formatting. Loading an
entire RTF document or setting the entire text through `Control.setText`
clears the editing history.

The GTK editor renders bullets and numbering beside the paragraph text.
Markers appear in exported RTF as paragraph formatting and leave the text
and UTF-16 offsets intact.

Inline PNG and JPEG pictures survive RTF import, export, clipboard transfers,
and undo and redo. Each picture occupies one UTF-16 position and appears as a
space in plain-text reads. GTK loads the saved result of an embedded object
as static content, such as a picture preview. OLE activation and metafile
rendering require platform support outside the GTK editor.

When inserting an RTF stream, unspecified character formatting follows the
selection or the text immediately before the caret. Explicit RTF character
formatting takes precedence.

In single-line list items, both editors center the marker and text together.
With right alignment, the marker sits to the left of the text, and the text
ends at the same right edge as unnumbered text. The native visual test covers
`formatParagraph` with alignment `2` and `3`, bullet and decimal numbering,
changing alignment, and reopening the saved RTF.
Both editors scroll horizontally when a line is too long to fit. Imported RTF
right indents (`\ri`) are preserved when formatting and saving paragraphs.

At the end of the document, Enter in a numbered item starts a numbered empty
paragraph. Enter again while that paragraph is empty exits the list.
`formatParagraph` can set the final empty item's format, including the
marker's alignment. Whole-document RTF streams preserve it. In a GTK empty
final paragraph, the caret uses the native empty-line position until text
is entered. Rich Edit places the caret after the marker.

Run `tests/presentation/run.ps1 -DesktopServices` on Windows after building the
native backends, or `TEST_NATIVE_RICH_TEXT=1 bash tests/presentation/run.sh` on
Linux. The RTF round-trip test covers Unicode selections, styles, file I/O and
undo/redo of text and formatting. The Linux runner checks clipboard editing
inside Xvfb.

Run `tests/presentation/run.ps1 -NativeRichTextVisual` on Windows or
`TEST_NATIVE_RICH_TEXT_VISUAL=1 bash tests/presentation/run.sh` on Linux to
check list markers in captured client pixels. The probe verifies imported
bullets, consecutive decimal labels, restarting after a plain paragraph,
native editing of a final list item, empty marker alignment after reopening
an RTF stream, and repainting after undo and redo. It
uses Python 3 with Pillow. The Linux run uses Xvfb, XTest and `xdotool` at
normal and double display scaling.

## Owned dialogs with native controls

Use the application's surface root or the current dialog's window as the owner
of a custom modal. `Dialog.createCustom` can accept client dimensions and
create a borderless window. `Dialog.showModal` accepts an owner, an optional
idle callback and context, and an initial focus control. Set an optional native
default button with `Dialog.setDefault`. Dispose short-lived dialogs with
`Dialog.disposeCustom` after reading their result.

`Dialog.chooseMenu` opens a native popup at the pointer. Pass rows of
`[id, label, checked]`. ID zero inserts a separator and is returned on
dismissal. Button palettes and list-only combo palettes change appearance
while retaining the native controls' hit testing and event handling.
