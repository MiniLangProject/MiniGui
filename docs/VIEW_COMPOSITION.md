# Composing workspace views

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

For painted components use the owner-drawn surface and workspace primitives.
Native child windows have a separate painting and clipping region. The
Windows surface forwards their input and paint messages to Win32.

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
from workers through the dispatcher. ## Interactive docking

Pass the shell's title-bar rectangles, drop targets and auto-hide tab rectangles
to `dock_interaction.handleWindow` on each Windows surface poll. The controller
tracks capture, applies a drag threshold and exposes the current drop target
through `drawPreview`. A drop on a target docks the pane. A drop away from the
targets opens a floating pane through `present`. From the same loop, call
`pollFloating` for mounted floating panes. Dragging their native title bars
back over a target docks them again.

Use `pin` for a title-bar pin button. Hovering over an unpinned tab reveals its
overlay after 140 ms. Moving away starts a 250 ms dismissal timer. Pass the
overlay's current focus state to `handleWindow` so editing inside it keeps it open.
The application supplies the shell's rectangles and renders its own chrome.

## Windows UI Automation

Build `native/windows/build.ps1` and deploy `minigui_desktop.dll` beside the
application. Import `MiniGuiLib.automation_windows` in the Windows host, create
an automation bridge for the surface, and publish the accessibility tree in
client-pixel coordinates whenever its structure, positions or focus change.
IDs must be unique within the tree and stable across updates. UI Automation
clients can enumerate elements, navigate between relatives, inspect roles and
bounds, set focus, and use the Invoke pattern on actionable elements.

Call `automation.drain` from the UI loop to deliver actions to MiniLang.
The native provider handles WM_GETOBJECT, owns the published snapshot, and
posts actions back to the window. Native child HWNDs continue to use Windows'
own providers. The custom provider covers the owner-drawn semantic tree with
Invoke and focus. Text and Value patterns for custom nodes are outside this API.

## Rich Text and RTF

Place a standard `RichTextBox` in MSON. From Windows code-behind, import
`MiniGuiLib.rich_text_windows` and pass the resulting control to `openFile`
or `loadRtf`. Use `saveFile` or `saveRtf` for export. The document functions
keep RTF bytes and support streams for the whole document or the selection.
`RichTextBox` uses the Windows Rich Edit engine.

The editor API exposes selection and replacement, undo and redo, clipboard,
font, colors, bold, italics, underline, strikethrough, paragraph alignment,
indentation, spacing and numbering. Selection offsets are native UTF-16
positions. Font sizes and paragraph distances are in twips. These operations
can be bound to the app's toolbar or workspace commands. RTF inputs and outputs
are limited to 16 MiB. The drawing-surface annotations are independent of this
editor and retain their formatted-run and BMP presentation API.

Run `tests/presentation/run.ps1 -DesktopServices` on Windows after building the
native backends to include the UI Automation registration and RTF round-trip
smoke test.
