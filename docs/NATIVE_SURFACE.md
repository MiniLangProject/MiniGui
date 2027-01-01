# Native presentation surface

This MiniGui extension provides a custom drawing surface for applications that
need a richer, consistent desktop presentation than the basic system controls.
Windows hosts the surface in a MiniGui window and draws with GDI. Linux uses a
GTK window with a Cairo backbuffer and Pango text rendering. MinUX uses
the desktop bridge and a private backbuffer. All three expose events to the
same MiniLang controllers.

On MinUX, install `libminigui_minux.so` in `/lib` and use a single owner
window. The desktop acknowledges each frame before the application can reuse
it. MinUX supports text, clipped shapes and hosted controls. See
[platform limits](platforms.md) for unavailable operations, including bitmaps,
polygons and file picking.

## Build profile

Compile a Windows application with `-DMINIGUI_SYSTEM_ONLY=1` when it does not use
MiniGui's optional native extension controls. The profile keeps MiniGui's native
application/window lifecycle, standard Windows controls and dialogs. Calls to
extension-only controls explicitly return error 701. The default profile still
uses `minigui_extra.dll` for those controls.

The system-only profile is necessary with compilers that emit imports for all
functions in an imported module: an otherwise unused advanced control must not
prevent a basic application from starting because its optional DLL is absent.
The profile was checked in a compiled PE import table. It needs only Windows
system DLLs; there is no CLR/.NET, SDL, Qt or extra application runtime.

`Application.pump(app, wait)` now uses Win32 `GetMessageW`/`PeekMessageW`, rather
than an optional native-extension pump. `Window.installProc` now reports a
failed native procedure installation. `Dialog.fileWithPath` supplies an initial
path, default extension, Unicode filters and `OFN_NOCHANGEDIR`, distinguishes
cancellation from native errors, and accepts Unicode paths up to the supplied
32768-character buffer limit.

Linux implements the same `Dialog.fileWithPath` contract with a GTK file
chooser: an initial folder, file or save name, `Label|pattern;pattern` filters
and a default save extension, without changing the process working directory.
An owner-drawn surface window has no MiniGui `Application`, so its dialogs are
unowned: `Dialog._owner` returns 0 for a missing application instead of
failing, and the dialog is still modal and usable.

## Surface interface

Import `MiniGuiLib/surface.ml2` for native Windows, native Linux and SVG recording.
Ship the Linux application with `libminigui_gtk.so`. Use
`-DMINIGUI_SYSTEM_ONLY=1` on Linux for headless SVG recording without that library.

| Operation | Purpose |
| --- | --- |
| `open(title, width, height, centered = false)` | Create a buffered top-level MiniGui window sized in client pixels. Set the optional flag to center it on the monitor under the pointer. |
| `openPlaced(title, placement, workAreaPercent)` | Restore a saved placement or open a normal window centered in the work area on the pointer's monitor. The percentage defaults to 75 and applies to both outer dimensions. |
| `windowPlacement(window)` | Return the position and size of the normal window and whether it is maximized. Return null for recording or unavailable native placement. |
| `openTransient(title, width, height)` | Open a centered, borderless window with no taskbar button. Close it before opening the main surface on the same thread. |
| `close(window)` | Dispose the window and its drawing resources. |
| `poll(window)` | Return one normalized event without blocking. |
| `setPointer(window,shape)` | Select a system cursor for the native client surface. Supported shapes are `arrow`, `text`, `hand`, `cross`, `wait`, `resizeNWSE`, `resizeWE`, `resizeNS` and `pan`. Returns false for a recording target. |
| `clear`, `rect`, `line` | Basic drawing primitives. |
| `textFont(window,x,y,text,color,size,bold,family)` | Draw text at a pixel size with an optional font family. Use `monospace` for the backend's fixed-width font. |
| `textBox(window,x,y,width,height,text,color,size,weight,center,ellipsis)` | Draw one vertically centered line in a clipped rectangle, with optional horizontal centering and ellipsis. |
| `measureText(window,text,size,bold,family)` | Measure text at the same family and size as `textFont`. |
| `focus(window)` | Return keyboard focus to the drawing surface after using a hosted control or modal dialog. |
| `roundRect`, `ellipse`, `polygon` | Filled shapes; polygon points are `[[x,y], ...]`. |
| `clip(window,x,y,width,height)` | Push and intersect a clipping rectangle. |
| `resetClip(window)` | Pop exactly one clipping state. |
| `bitmap(window,x,y,width,height,path)` | Cached BMP loading and native scaling; asset paths also resolve relative to the executable and its parents. |
| `alphaBitmap(window,x,y,width,height,key,bmp,original)` | Draw a bottom-up, 32-bit BI_RGB BMP with premultiplied BGRA pixels. The cache key identifies its content for the window lifetime. SVG recording embeds the original PNG or JPEG bytes. |
| `present(window)` | Copy the backbuffer to the native window. |
| `pickFile(window,saveMode,initialPath)` | Owned native workspace open/save dialog. |
| `enableTray(window,title,restoreLabel,exitLabel)` | Adds a notification-area icon and emits `trayRestore` or `trayExit` events. |
| `trayBackground(window)`, `setTrayBackground(window,hidden)` | Query minimized or hidden state, and hide or restore the window. |
| `trayBalloon(window,title,body,severity,duration)` | Submit a notification with the requested duration in milliseconds. Display and timing depend on the desktop notification service. |
| `getClipboardText(window)` | Read Unicode OS clipboard text as UTF-8 with LF newlines; return an empty string when no text is available. |
| `setClipboardText(window,text)` | Publish Unicode text; return true on success or an explicit error. |
| `setTitle(window,title)` | Update the native top-level title. |
| `openExternal(window,url)` | Open a user-selected link or file with the desktop's default handler. |
| `showError(title,message)` | Display a MiniGui native error dialog, including before a window exists. |
| `traceStartup(message)`, Windows backend `tracePath()` | Record Windows startup stages to `%TEMP%/MiniGui-startup.log`. |

The surface installs a WNDPROC that defers close and paint to the controller and
chains other messages to `Application.windowProc`. Native application state,
backbuffer and callback state exist before `Window.show` may synchronously enter
the callback. Mouse capture preserves drag/release events outside the window.
`WM_CHAR` UTF-16 surrogate pairs are combined into valid UTF-8 input; printable
AltGr text remains separate from command shortcuts. This is not a full IME
composition implementation.

Save the placement as a five-element array with four workspace coordinates
for the normal rectangle and a Boolean for the maximized state. Pass it
back to `openPlaced` unchanged. The backend preserves the normal rectangle
when the window is maximized. Closing a minimized window remembers its most
recent visible mode. Windows relocates a restored window that would lie
entirely off-screen. [Win32 window placement](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setwindowplacement)

For a hosted application, call `Application.setCenterDialogsOnScreen(app, true)`
to center custom dialogs, message boxes and file choosers on the monitor
that contains their owner. For a modeless window, call
`Window.centerOnScreen(window, owner)` before `Window.show(window)`.
Placement uses the full monitor center and shifts the frame as needed to
keep it inside the work area. A Wayland compositor can override the position.

## Pointer buttons

The Windows surface forwards left, middle and right button down/up events as
`mouse` and `mouseup`. The normalized `key`/button value is 1 for left, 2 for
middle and 3 for right; movement uses 0. Coordinates stay client-relative and
Ctrl/Shift/Alt modifier state is preserved. Button down focuses the window.
Windows recognizes double-clicks with its configured time and distance. The
second down is a normal `mouse` event with `clickCount` set to 2. Hosts match
both clicks to the same control when drawing multiple controls on the surface.
The left and right buttons preserve dragging and release outside the client
area through capture. The middle button does not capture.

Linux forwards the same pointer event kinds, physical client coordinates,
button IDs, and wheel direction. GTK uses the desktop's double-click settings
and implicit drag capture. Window positions on Wayland are controlled by the
compositor. Linux window decorations, system dialogs, and text rasterization
follow the desktop settings. Use `view_host.fromSurface` on either target to
place native controls over a painted region. `MiniGuiLib.automation` publishes
the painted elements through UI Automation on Windows and AT-SPI on Linux.
See [composing workspace views](VIEW_COMPOSITION.md) for both APIs.

## Unicode text clipboard

`getClipboardText(window)` and `setClipboardText(window,text)` are intended for
focused text editors, search fields and application forms. The host chooses
which text or selection to copy, cut or replace. MiniGui does not intercept
Ctrl+C/X/V or replace an application's internal object/graph clipboard. For a
cut operation, delete the source selection only after the setter succeeds.

The Windows backend uses `CF_UNICODETEXT`. It validates UTF-8 and rejects embedded
NUL before changing the clipboard, converts line endings to CRLF on write, and
returns LF on read. Supplementary Unicode characters use UTF-16 surrogate pairs;
isolated incoming surrogates become U+FFFD using the same conversion policy as
keyboard input. Allocation bounds and a complete NUL terminator are checked
before incoming content is accepted. The maximum native allocation is 16 MiB,
including the terminator. Oversized data is rejected instead of truncated.

Clipboard reads use an OS-owned handle and copy its contents before unlocking
it. Writes allocate movable global memory and transfer ownership only after
`SetClipboardData` succeeds. The native clipboard closes on success and handled
failure. Busy clipboard access fails promptly; the UI is not blocked by a retry
loop. Errors use 7116 for native access/ownership operations, 7117 for malformed
text, and 7118 for size limits. If publication fails after Windows has accepted
`EmptyClipboard`, the previous OS clipboard contents cannot be restored by this
API. A reported close failure after publication likewise does not undo the copy.

The MinUX clipboard is local to the window. Closing the window discards it.
The Linux backend uses the GTK clipboard selection. It shares the Windows
UTF-8 validation, LF newline conversion and size limit. Recording has a
clipboard per recording window and keeps its contents in memory. A failed
recording write preserves the previous value.

In the original clipboard validation, the [clipboard contract suite](../tests/presentation/clipboard_contract.ml2)
passed 73 checks with the native MiniLang 1.3.22 compiler on Linux. Its Windows
executable was cross-compiled and its clipboard imports inspected; native
clipboard contention, external applications and ownership behavior still need
a Windows run. Reproduction and source identities are recorded in
[clipboard-provenance.json](clipboard-provenance.json).

References: Microsoft [SetClipboardData](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setclipboarddata),
[GetClipboardData](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getclipboarddata),
and [standard clipboard formats](https://learn.microsoft.com/en-us/windows/win32/dataxchg/standard-clipboard-formats).

## Windows startup diagnosis

The log records application entry (when the host calls it), native application
initialization, top-level creation, backbuffer allocation, show completion and
first-frame presentation. It is truncated once per process on its first trace
call. Error reporting also appends its message. File-system failures while
writing this diagnostic do not abort the application.

### Historical Windows input investigation

Compilation and PE import inspection were performed on a Linux build host. The
build host has no Wine or native Windows session, so actual Windows window,
font, bitmap and dialog execution remains a separate validation gate. The
reported symptom was clarified as a visible window that does not respond.
The earlier application backend used Win32's `STATIC` label class with style
`0x00CF0000` (no `SS_NOTIFY`) and forwarded `WM_NCHITTEST` to its original static
procedure. Microsoft's documented behavior for that class returns
`HTTRANSPARENT` without `SS_NOTIFY`; static controls also lack a keyboard
interface. This is a source-proven input defect consistent with the symptom.
The new MiniGui top-level window removes that static-control path. Actual
Windows execution is still required to establish that no other freeze remains.

The native surface now performs a real synchronous `WM_NCHITTEST` request on a
client coordinate after creation, records its class name and focus state, and
requires `HTCLIENT` before continuing. This check is executed on the Windows
user's system; the cross-build host cannot run it. The message pump records its
first pointer movement/action and one summary heartbeat per five seconds,
including mouse/key/wheel counters. Consuming an OS-only message no longer
pretends the queue is empty: polling drains a bounded batch before yielding.

Reference: [Microsoft — About Static Controls](https://learn.microsoft.com/en-us/windows/win32/controls/about-static-controls),
particularly “Static Control Default Message Processing”, and
[Microsoft — WM_NCHITTEST](https://learn.microsoft.com/en-us/windows/win32/inputdev/wm-nchittest).

A diagnostic-only Linux ABI bridge exercised nested Win64-style synchronous
MiniLang callbacks, explicit collection, nested native calls and a concurrent
collector worker successfully. It did not establish callback/GC reentry as the
cause of the reported hang. That bridge is not shipped with the application.
