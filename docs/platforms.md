# Windows, Linux and MinUX builds

MiniGui uses one MSON format and one public MiniLang API. The compiler selects
the runtime with `--target windows-x64`, `--target linux-x64` or
`--target minux-x64`. Generated source contains conditional callback
wiring and can be reused across targets.

The 0.7.1 SDK includes the native MinUX desktop bridge.
To rebuild on Linux or WSL run `python3 -B tools/build_minux_native.py --minux-root ../../MinUX`.
The output is `build/native/minux-x64/libminigui_minux.so`. Install it into
MinUX `/lib` and launch the ELF through the native desktop app channel. The CLI
also accepts MinUX as a host target and bundles the library beside cross-built
applications for deployment to `/lib`.

For the surface renderer the build also needs Python Pillow and the Roboto
Regular and Medium fonts (Debian packages python3-pil and fonts-roboto-unhinted).
Ship Roboto-NOTICE.txt and LICENSE-MinUX-Interface.txt with the library.

MiniGuiLib.surface on MinUX supports a single owner-drawn window with
clipped shapes, proportional labels, fixed-width terminal text and input
from the desktop. The bridge composites MiniGui controls and modal panels
over the application's pixels and presents a private backbuffer over the
shared or inline MinUX paint protocol. It waits for the matching acknowledgement
before reusing a frame. The clipboard is window-local. Surface bitmaps,
polygons, the tray, external links and native file picking are unavailable.

Native controls and modals use snapshot/command records. There is one independent
window per process. Standalone path and color dialogs use text entry.
WebView, tray and editor controls remain unsupported. Widgets retain native limits and
UI-thread affinity. Stdout is reserved for frames. See the compiler's
[MinUX guide](https://github.com/MiniLangProject/MiniLangCompilerPy/blob/v1.3.49/docs/MINUX.md) for native libraries,
WAV/AVI output and guest acceptance checks.

Use MiniLang **1.3.49** with the corresponding `std` sources. The examples
assume sibling compiler checkouts. Pass the path to your compiler explicitly
when the layout differs. A prebuilt SDK already includes the bridge binaries.

## Native dependencies

Windows uses Win32 common controls plus `minigui_extra.dll` for RichEdit,
retained drawing, the tray and WebView2. Building this DLL needs Visual Studio C++
x64 tools. The build script downloads the pinned Microsoft.Web.WebView2 NuGet SDK
1.0.3537.50 on first use. Browser controls need the installed WebView2 Runtime.
The SDK is a build dependency; it is not copied into application packages.
The statically linked WebView2 loader's license and notices are included under
`native/windows/third-party` in the SDK and must accompany redistributions.

Linux uses GTK 3, GtkSourceView 4, WebKitGTK 4.1 and Ayatana AppIndicator. This
backend uses GTK 3 because the current tree, table, menu, editor and tray APIs
map directly to that toolkit. GTK 4 is not required.

On Ubuntu 24.04, install the build/test prerequisites:

```sh
sudo apt-get install build-essential pkg-config libgtk-3-dev \
  libgtksourceview-4-dev libwebkit2gtk-4.1-dev \
  libayatana-appindicator3-dev xvfb
```

Build each native backend once, from the MiniGui directory:

```powershell
pwsh ./native/windows/build.ps1
# Optional: build the Linux library in an installed WSL Ubuntu distribution.
wsl -d Ubuntu --cd (Get-Location).Path -- bash native/linux/build.sh
```

Or on Linux:

```sh
bash native/linux/build.sh
```

Outputs include `build/native/windows-x64/minigui_extra.dll`,
`build/native/windows-x64/minigui_desktop.dll` and
`build/native/linux-x64/libminigui_gtk.so`.

## Build from Windows

```powershell
py -3.14 ../MiniLangCompilerPy/mlc_win64.py tools/minigui.ml tools/minigui.exe -I . -I ../MiniLangCompilerPy

./tools/minigui.exe build examples/advanced-controls/app.mson --target windows-x64 --compiler ../MiniLangCompilerPy/mlc_win64.py --library-dir . --output build/advanced.exe
./tools/minigui.exe build examples/advanced-controls/app.mson --target linux-x64 --compiler ../MiniLangCompilerPy/mlc_win64.py --library-dir . --output build/advanced-linux
```

The Linux application can be cross-compiled on Windows. Building the GTK shared
library itself happens on Linux/WSL or on a Linux build agent.

## Build from Linux

```sh
python3 ../MiniLangCompilerPy/mlc_win64.py tools/minigui.ml build/minigui --target linux-x64 -I . -I ../MiniLangCompilerPy
build/minigui build examples/advanced-controls/app.mson --target linux-x64 --compiler ../MiniLangCompilerPy/mlc_win64.py --library-dir . --output build/advanced
./build/advanced
```

The CLI now handles POSIX paths case-sensitively and starts compilers with an
argument vector, without a shell. A Python compiler on Linux can also emit a
Windows application when the Windows native DLL has already been built and
placed under `build/native/windows-x64`. Building that DLL requires Windows C++
tools or a separately prepared Windows artifact.

## Deployment

The 0.7.1 SDK contains generator executables for all three hosts, native
bridges, sources, examples and documentation. After extracting the ZIP on Linux,
run `chmod +x tools/minigui`. The SDK does not bundle the compiler or the system
GTK/WebView runtime dependencies.

On MinUX the CLI is `tools/minigui-minux`. For cross-compilation, select
`--target minux-x64` on the build host and install the library as described
above. The [release checklist](documentation.md#prepare-the-sdk) covers all
three bridges and the `dist/MiniGui-0.7.1.zip` archive.

`minigui build` copies the selected native library next to the output executable.
It fails with an actionable path if that library has not been built.

For [Windows desktop services](VIEW_COMPOSITION.md) such as Rich Edit and
UI Automation, deploy `minigui_desktop.dll` beside the executable as needed.
Ship `app.exe` with `minigui_extra.dll` on Windows. WebView2 applications also
require Microsoft's WebView2 Runtime on the destination machine.

Ship the ELF executable with `libminigui_gtk.so` on Linux, and install the GTK,
GtkSourceView and AppIndicator runtime packages on the destination. Applications
that create a WebView also need WebKitGTK 4.1. The bridge loads WebKitGTK when
the application creates its first WebView.
The ELF imports the bridge using `$ORIGIN/libminigui_gtk.so`, so launching from a
different working directory does not require `LD_LIBRARY_PATH`. Preserve the
executable permission when copying the application.

Linux applications require a graphical desktop session. GTK supports X11 and
Wayland; the automated tests here exercise X11 through Xvfb. Wayland and desktop
tray integration still need testing on the intended desktop environments.
A tray entry appears when the desktop provides a StatusNotifier/AppIndicator or
XEmbed tray. Tray menu choices use a zero-based callback value on both targets.
Direct activation reports `-1`. On Linux it works when using Ayatana 0.6.1
or later with a desktop that forwards StatusNotifier activation. XEmbed also
supports direct activation when the Ayatana runtime matches the build headers.
Menu callbacks remain available on older StatusNotifier setups.

## Portable control behavior on Windows and GTK

- `Window.show` runs each registered `load` handler when the window is shown.
  Custom modal dialogs hold input until they close.
- `Dialog.fileWithPath` suggests an initial folder, file or save name and
  appends the default extension on save. Windows keeps the process working
  directory; GTK canonicalizes the suggestion without changing it. Cancellation
  returns an empty string on both targets.
- A click dispatches both `click` and `clicked` bindings. Image controls load
  PNG, BMP and JPEG and display their label when a source cannot be loaded.
  The `stretch` modes are `none`, `fill`, `uniform` and `uniformToFill`.
  Link labels can be reached with Tab and activated with Enter or Space.
  The handler can choose how to open the URL. Disabled links are skipped
  during keyboard navigation. Windows exposes the control to MSAA clients
  as a named button with a default action.
- `submit` runs after successful validation on Enter in a single-line input or
  Ctrl+Enter in a multiline input. `validating` can set `event.cancel` to skip
  `validated` and `submit`. Focus loss also runs validation.
- Single-line inputs count interactive edits in UTF-16 units for `maxLength`.
  Changing the limit leaves existing text intact. `Control.setText` can set
  text longer than the interactive limit.
- A confirmed DataGrid edit emits a change callback only when the cell value
  changes. Replacing table columns clears rows and selection. Selecting the
  first row after repopulating the table emits a selection change.
- DatePicker and Calendar read and write `YYYY-MM-DD`. TimePicker uses
  `HH:MM:SS` in 24-hour time, and DateTimePicker uses
  `YYYY-MM-DD HH:MM:SS`. Invalid values leave the current value in place.
- ScrollViewer supports both axes and emits the same scroll callback values.
  Its value API addresses the vertical axis when enabled and the horizontal
  axis otherwise. Programmatic position changes update the value silently.
- `WebView.getStatus` reports controller initialization on both targets.
  `0` means pending, `1` means ready and `-1` means initialization failed.

## Verification and documentation

```powershell
pwsh ./tests/minigui/run_minigui_tests.ps1
pwsh ./tests/minigui/run_cross_platform_tests.ps1 -LinuxDistro Ubuntu
pwsh ./tools/generate_minidoc.ps1 -Target all -Check
```

```sh
bash tests/minigui/run_linux_tests.sh
```

The Windows suite covers generator parity, actual control interaction, callbacks,
Unicode, resizing, resources, validation and release packaging. The Linux suite
covers native signals and models, all new controls through MiniLang, and native
build/startup of all four examples. Browser checks verify initialization and
HTML loading; they are not a full browser conformance suite.

The [Windows](api/markdown/README.md), [Linux](api/linux/markdown/README.md)
and [MinUX](api/minux/markdown/README.md) references are generated separately.
Set up [MiniDoc 0.5.0](documentation.md) before running the checks or packaging
the SDK. The full regression runners require a source checkout.

### Client-area comparison

The GUI probe uses Python with Pillow. On Linux it also uses X11, XTest and
`xdotool`. Run the following from the MiniGui directory after building the
Windows hello example:

```powershell
python tests/minigui/gui_parity.py capture examples/hello-gui/build/hello-gui.exe "MiniGui Hello" tests/tmp/parity/windows --ready-box 14 14 150 38 --click 42 95 --response-box 14 118 250 142
```

After running the Linux suite, capture the same states in its Linux build:

```sh
xvfb-run -a -s '-screen 0 1280x1024x24 -dpi 96' env GDK_BACKEND=x11 \
  python3 tests/minigui/gui_parity.py capture tests/tmp/cross-platform/hello-gui \
  'MiniGui Hello' tests/tmp/parity/linux --ready-box 14 14 150 38 \
  --click 42 95 --response-box 14 118 250 142
```

Use the same display scaling and comparable theme and font settings. The probe
captures the initial state and the label after the greeting button click.
Compare either pair of PNGs pixel by pixel:

```sh
python3 tests/minigui/gui_parity.py compare tests/tmp/parity/windows-initial.png \
  tests/tmp/parity/linux-initial.png --diff tests/tmp/parity/initial-diff.png
```

The comparison requires identical pixels by default. Pass `--min-match 95`
to accept a pixel match of at least 95 percent. Whole-window comparisons
also require matching client dimensions. Each capture writes startup and
input-to-response timings for five launches by default.
Windows samples the client area with Win32 PrintWindow and Linux samples X11
pixels, so the timings include different capture and presentation paths. Using
native desktop sessions on the same hardware provides more representative
performance measurements than comparing Windows with Xvfb under WSL.

## Scope and remaining limitations

Targets are x86-64 Windows, glibc-based Linux and MinUX. ARM, macOS and static Linux
bundles are not supplied. Raw Win32 functions exposed by the original runtime
remain Windows-only; portable code should use the control classes.

On Linux, MiniGui converts the requested decorated window size using the
96 DPI Windows reference frame, so the client layout gets the same starting
dimensions. A borderless tool window created with `transient = true` uses the
requested dimensions directly and leaves the startup window selection to
regular windows. MiniGui requests the initial window position on X11. On
Wayland the compositor places top-level windows. GTK paints child controls
above the window surface with either `clipChildren` setting.
MiniGui positions children at integer bounds and uses the Windows light
palette for its GTK window, tab, input and list surfaces in light themes.
DrawingCanvas and Chart use the Windows pixel rules for lines and filled
rectangles.

GTK, WebKitGTK and the desktop still render their native controls, browser
content, font glyphs, dialogs and window decorations. Their output and
interactions depend on the platform, theme, fonts, and display scaling. The
client-area comparison covers the tested windows and states. It excludes
desktop decorations.
