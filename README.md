# MiniGui

Build native desktop applications in MiniLang for **Windows, Linux and MinUX x64**.
Describe windows and controls in JSON (`.mson`), handle events in MiniLang (`.ml`),
or draw an interactive workspace with the presentation modules (`.ml2`).

[![Documentation](https://github.com/MiniLangProject/MiniGui/actions/workflows/docs.yml/badge.svg)](https://github.com/MiniLangProject/MiniGui/actions/workflows/docs.yml)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)

[API browser](https://minilangproject.github.io/MiniGui/) ·
[User guide](docs/minigui.md) · [MSON reference](docs/mson-reference.md) ·
[Platform guide](docs/platforms.md) · [Latest published SDK](https://github.com/MiniLangProject/MiniGui/releases/latest)

[**MiniGui 0.7.1**](RELEASE_NOTES_0.7.1.md) includes complete API documentation
for all three targets. [Download the SDK](https://github.com/MiniLangProject/MiniGui/releases/download/v0.7.1/MiniGui-0.7.1.zip)
and verify its [SHA-256 checksum](https://github.com/MiniLangProject/MiniGui/releases/download/v0.7.1/MiniGui-0.7.1.zip.sha256).
The examples below use MiniLang **1.3.49**.

![MiniGui on Linux showing a ribbon, docked panes and a counter](docs/images/presentation-linux.png)

[Run this example](examples/presentation-surface/main.ml2) on a GTK desktop
or use the [presentation guide](docs/PRESENTATION.md) to build it for Windows.
The same controller also runs on the MinUX desktop.

## Run your first window

Extract the SDK, open its root directory and install a
[MiniLang 1.3.49 compiler](https://github.com/MiniLangProject/MiniLangCompilerML/releases/tag/v1.3.49)
with its matching `std/` directory. Set `$mlc` to the compiler executable.
On Windows, run the supplied generator in PowerShell.

```powershell
$mlc = (Resolve-Path ../MiniLangCompilerML/build/mlc_win64.exe).Path
./tools/minigui.exe validate examples/hello-gui/app.mson
./tools/minigui.exe generate examples/hello-gui/app.mson --output build/hello.gui.ml
./tools/minigui.exe build examples/hello-gui/app.mson --output build/hello.exe --target windows-x64 --compiler $mlc --library-dir .
./build/hello.exe
```

![Hello window before the click](docs/images/hello-gui-start.png)
![Hello window after the click](docs/images/hello-gui-greeting.png)

Edit [app.mson](examples/hello-gui/app.mson) to change the layout and
[app.ml](examples/hello-gui/app.ml) to change the button handler. On Linux,
install the [GTK dependencies](docs/platforms.md#native-dependencies), then run
the following commands with `MLC` set to the absolute path of the Linux compiler.

```sh
chmod +x tools/minigui
./tools/minigui build examples/hello-gui/app.mson --target linux-x64 --compiler "$MLC" --library-dir . --output build/hello
./build/hello
```

For a source checkout, [build the bridges and CLI](docs/platforms.md) first.
The ZIP contains the generators and bridge libraries. Supply the compiler and
system runtimes separately.

## Choose a target

| Target | SDK tool | Deployment and capabilities |
| --- | --- | --- |
| `windows-x64` | `tools/minigui.exe` | Win32, GDI, Unicode clipboard. Ship `minigui_extra.dll` for the default profile and `minigui_desktop.dll` for desktop services that require it. |
| `linux-x64` | `tools/minigui` | GTK 3, Cairo, Pango and the GTK clipboard. Place `libminigui_gtk.so` beside the executable. |
| `minux-x64` | `tools/minigui-minux` | Install `libminigui_minux.so` in `/lib` and keep both font notices. Launch through the desktop. One independent window per process, in-window dialogs, local clipboard and path prompts. |

[Platform limits](docs/platforms.md) include differences in WebView, tray,
editors and file picking. Cross-compile with `--target` and deploy the bridge
for the destination.

![The presentation example running on the MinUX desktop](docs/images/presentation-minux.png)

## Build a larger application

- [Customer form](examples/customer-form/) uses imports, resources and reusable components.
- [Control gallery](examples/control-gallery/) demonstrates layouts and event binding.
  See the [illustrated control reference](docs/mson-reference.md#control-screenshot-gallery)
  and [JSON schema](schemas/minigui.schema.json).
- [Advanced controls](docs/advanced-controls.md) covers editors, browser hosting,
  tray menus and drawing. [Reusable control](examples/reusable-control/) shows
  a component with its own code-behind.
- [Native surfaces](docs/NATIVE_SURFACE.md) and [view composition](docs/VIEW_COMPOSITION.md)
  cover custom drawing, docking, keyboard input and embedded controls.
- [Monitoring and charts](docs/MONITORING.md) explains bounded histories,
  process counters and the [chart gallery](tests/presentation/chart_gallery.ml2).
- [Architecture](docs/minigui-architecture.md) and [native launcher](docs/NATIVE_PROCESS.md)
  describe the build pipeline and deployment.

![Chart gallery rendered from a MiniGui SVG recording](docs/images/charts.png)

## API reference and quality checks

MiniDoc **0.5.0** preprocesses the runtime, generator and presentation modules
for each target. The SDK includes searchable HTML and repository Markdown.
Open `index.html` in the corresponding HTML directory for offline use.

| API reference | Offline HTML directory | Documented items | Warnings |
| --- | --- | ---: | ---: |
| [Windows](docs/api/markdown/README.md) | `docs/api/html/` | [5,339 / 5,339](docs/api/markdown/Metrics.md) | [0](docs/api/markdown/Diagnostics.md) |
| [Linux](docs/api/linux/markdown/README.md) | `docs/api/linux/html/` | [4,267 / 4,267](docs/api/linux/markdown/Metrics.md) | [0](docs/api/linux/markdown/Diagnostics.md) |
| [MinUX](docs/api/minux/markdown/README.md) | `docs/api/minux/html/` | [4,128 / 4,128](docs/api/minux/markdown/Metrics.md) | [0](docs/api/minux/markdown/Diagnostics.md) |

See [documentation and release checks](docs/documentation.md) to regenerate
the reference, verify **100%** coverage on each target, run tests and build
the SDK. [Changelog](CHANGELOG.md) · [Apache 2.0 license](LICENSE)
