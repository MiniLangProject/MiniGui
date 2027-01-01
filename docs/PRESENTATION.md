# Presentation and layout

Use the same MiniLang controller for a Win32, GTK or MinUX surface. The
layout helpers support declaration-ordered docking, `LastChildFill` and
pixel/Auto/Star grid tracks. MiniGui draws ribbon groups, document tabs and
dock headers. These concepts follow a subset of WPF layout conventions.
Applications run natively without XAML or a WPF runtime.

See the [Windows](api/markdown/README.md), [Linux](api/linux/markdown/README.md)
and [MinUX](api/minux/markdown/README.md) API references for MiniGui 0.7.1.

## Modules

| Module | Responsibility |
| --- | --- |
| `MiniGuiLib/presentation.ml2` | Dock and grid-track layout, ribbon and document-tab regions, hit testing, shared drawing helpers. |
| `MiniGuiLib/surface.ml2` | Public drawing/input interface and explicit recording selection. |
| `MiniGuiLib/surface_windows.ml2` | Actual MiniGui window/application/dialog lifecycle, buffered GDI drawing, native input and startup diagnostics. |
| `MiniGuiLib/surface_linux.ml2` | GTK window, Cairo drawing, Pango text and desktop clipboard. |
| `MiniGuiLib/surface_minux.ml2` | Desktop frames, input, hosted controls and window-local clipboard. |
| `MiniGuiLib/surface_types.ml2` | Normalized input records, Unicode composition helpers and key/wheel normalization. |
| `MiniGuiLib/clipboard_text.ml2` | Bounded UTF-8/UTF-16 conversion and the shared clipboard text contract. |
| `MiniGuiLib/clipboard_windows.ml2` | Native Unicode clipboard access and Win32 memory ownership. |
| `MiniGuiLib/recording.ml2` | SVG output and isolated clipboard state for deterministic controller tests. |

Colors are `0xRRGGBB` integers. Surface coordinates and text sizes are pixels.
There is no complete WPF device-independent-unit or per-monitor DPI model yet.

## Dock layout

`arrangeDock(x,y,width,height,children,lastChildFill=true)` returns `Region`
records containing a stable child ID and a `Rect`. A `DockChild` has:

```minilang
DockChild(id, dock, width, height, visible)
```

Supported edges are `left`, `right`, `top`, `bottom`, and explicit `fill`.
Children are consumed in declaration order. Invisible children consume no
space. The last visible child fills the remainder when `lastChildFill` is true.
Widths and heights are bounded by the remaining available space, preventing
negative child rectangles in a small window. This bounding policy is a deliberate
native adaptation rather than the complete WPF measure/arrange algorithm.

```minilang
dynamic children = [
    presentation.DockChild("ribbon", "top", 0, 116, true),
    presentation.DockChild("status", "bottom", 0, 22, true),
    presentation.DockChild("navigation", "left", 210, 0, true),
    presentation.DockChild("details", "right", 240, 0, true),
    presentation.DockChild("document", "fill", 0, 0, true)
];
dynamic regions = presentation.arrangeDock(0, 0, 1100, 720, children);
dynamic document = presentation.region(regions, "document");
```

`region(regions,id)` returns the corresponding rectangle, or an empty rectangle
when the ID is absent. `contains(rect,x,y)` includes the top/left edges and
excludes the bottom/right edges, keeping adjacent controls from sharing a hit.

## GridLength-style tracks

A `Track(unit,value,desired)` describes one bounded row or column allocation:

| Unit | Meaning |
| --- | --- |
| `pixel` | Use `value` pixels, bounded by the remaining space. |
| `auto` | Use the caller-provided `desired` measurement, bounded by the remaining space. |
| `star` | Divide the remaining space by nonnegative `value` weights. |

`measureTracks(tracks,available)` returns integer sizes. It conserves the
available remainder across positive Star tracks, distributing rounding
predictably. A zero-weight track receives no share; when every Star weight is
zero, the unused space remains unassigned. Unknown units and negative Star
weights produce errors. Automatic measurement of arbitrary controls, min/max
constraints, shared-size groups and a complete visual-tree layout pass are not
implemented here.

```minilang
dynamic sizes = presentation.measureTracks([
    presentation.Track("pixel", 100, 0),
    presentation.Track("auto", 0, 50),
    presentation.Track("star", 1, 0),
    presentation.Track("star", 2, 0)
], 600);
// sizes: [100, 50, 150, 300]
```

## Ribbon

Create commands with `command(id,label,image,width=64,horizontal=false)`, then
group them into `RibbonGroup(id,label,commands,right)` records and
`RibbonTab(id,label,groups)` records. `createRibbon(tabs)` creates selection,
hover and overflow state.

A command exposes `enabled`, `isChecked`, and `tooltip` properties. Command IDs
belong to the application. The library produces hit results; it does not execute
application commands or invent document behavior.

```minilang
dynamic increment = presentation.command("increment", "Increment", "", 90);
dynamic home = presentation.RibbonTab("home", "Home", [
    presentation.RibbonGroup("actions", "Actions", [increment], false)
]);
dynamic ribbon = presentation.createRibbon([home]);
```

The rendering and input sequence is:

1. `drawRibbon(window,state)` paints the ribbon and current tab's groups.
2. Paint the application's docked content and document area.
3. `drawRibbonOverlay(window,state)` paints an open overflow menu above content.
4. On a mouse action, call `ribbonHit(state,width,x,y)` and dispatch its result.

| Hit result | Meaning |
| --- | --- |
| Command ID | An enabled command was activated. |
| `disabled:ID` | A disabled command was hit; do not execute it. |
| `tab:ID` | The selected ribbon tab changed. |
| `ribbon:overflow` | Overflow opened, closed or scrolled; repaint. |
| Empty string | No ribbon action. |

At narrow widths, whole groups that do not fit move into a reachable overflow
menu. Long overflow lists have previous/next actions. Widening the window clears
the obsolete popup. `ribbonRegions(state,width)` exposes the same command bounds
used by drawing and hit testing. The caller can set `state.hover` after pointer
movement. Keyboard navigation, key tips, tooltip popups, contextual tabs, fully
custom themes, and UI Automation accessibility are separate future work.

## Document tabs and dock headers

`DocumentTab(id,title,image,dirty,closable)` separates application identity from
the displayed title. `drawTabs(window,tabs,selected,offset=0)` paints the tab
strip. `tabHit(tabs,width,x,y,offset=0)` returns `select:ID`, `close:ID`, or an
empty string. Nonclosable tabs never return a close action. A dirty tab gets a
visual marker, but the application must own save/discard confirmation and the
actual document collection. Offset-based region selection supports a caller's
tab-scrolling controls.

`dockHeader(window,bounds,title,active=false)` paints a dock caption, and
`button(window,bounds,label,enabled=true,selected=false)` paints a shared command
style. These are drawing helpers, not an automatic docking manager. Applications
must handle their corresponding hit regions and state changes. Floating/detached
windows, arbitrary panel dragging, persisted docking layouts, and splitter
policies are not implicitly supplied by these helpers.

## Native surface and recording

Use `surface.open(title,width,height)`, `poll(window)` and `close(window)` on
Windows, Linux and MinUX. Draw into the backbuffer and call `present(window)`. The API
includes filled shapes, lines, text and clipping. Bitmap support and other
drawing operations depend on the [target](platforms.md). MinUX uses one
independent window and composites controls and dialogs over its backbuffer.

The Windows surface uses the existing MiniGui `Application`, `Window`, and
`Dialog` classes. Build with **`-DMINIGUI_SYSTEM_ONLY=1`** when optional extension
controls are not needed. This removes a mandatory `minigui_extra.dll` loader
dependency from applications using only standard Windows facilities. An attempt
to use an unavailable extension control returns error 701. The default MiniGui
profile retains those extension controls and their normal native DLL dependency.
On Linux, package `libminigui_gtk.so` alongside the executable. Define
`MINIGUI_SYSTEM_ONLY` on Linux to build an executable for SVG recording without
the GTK bridge.

`beginRecording(width,height)` explicitly redirects the same draw calls into an
SVG document. Call `clear` first and `finishRecording(window,path)` last. Recording
is process-wide and intended for one surface at a time. Font rendering, window
decorations, focus and input delivery are properties of the native target.

See [Native surface](NATIVE_SURFACE.md) for all primitives, diagnostics,
file-dialog behavior, Unicode input/clipboard access, and native validation boundaries.

## Working example and reproduction

The [presentation-surface example](../examples/presentation-surface/main.ml2)
uses these modules directly. Its ribbon, counter action, document-tab selection,
closable sample tab, Details pane and F5 shortcut have actual handlers. The
example has no CrypTool dependency or image files.

From the MiniGui repository on Windows:

```powershell
$env:MLC = "C:\MiniLangCompilerML\build\mlc_win64.exe"
$env:MINILANG_STD = "C:\MiniLangCompilerML"
.\examples\presentation-surface\build.ps1
.\examples\presentation-surface\build\presentation-surface.exe
.\tests\presentation\run.ps1
```

On a Linux build host, set the same two variables to the native compiler and its
standard-library root, then:

```bash
./tests/presentation/run.sh
TEST_NATIVE_SURFACE=1 ./tests/presentation/run.sh
./examples/presentation-surface/build.sh windows-x64
./examples/presentation-surface/build.sh linux-x64
./examples/presentation-surface/build/presentation-surface
./examples/presentation-surface/build/presentation-surface \
    --render examples/presentation-surface/build/presentation.svg
```

For MinUX, cross-compile the same example with the native compiler and
standard library. Run these commands from the project root on a Linux host.

```sh
mkdir -p build
"$MLC" examples/presentation-surface/main.ml2 build/presentation-minux \
    --target minux-x64 -I "$MINILANG_STD" -I . --pack
```

Install the [MinUX bridge](platforms.md) and launch the executable through
the desktop. The [first frame](images/presentation-minux.png) shows the
counter at zero.

For a recording-only Linux host, prefix the example build command with
`MINIGUI_SYSTEM_ONLY=1`. Installation requirements for a native Linux build
are listed in the [platform guide](platforms.md). The initial presentation and
clipboard milestones have separate [presentation](presentation-provenance.json)
and [clipboard](clipboard-provenance.json) validation records.
