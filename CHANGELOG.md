# Changelog

## 0.7.1 - 2027-01-01

- Document the classic runtime, MSON generator and Modern modules for Windows,
  Linux and MinUX x64. Include all three MiniDoc 0.5.0 references in the SDK.
- Verify coverage, warnings, file inventory and generated output in CI and
  before packaging. Publish the checked HTML on GitHub Pages.
- Update the platform guides and separate the MSON reference from the quick start.
- Reserve more room for bold chart tooltip titles when recording SVG.

## 0.7.0 - 2026-12-31

- Include the MinUX x64 CLI, native bridge, font notices and rebuild tools.
- Host MiniGui controls and modal dialogs on a MinUX presentation surface.
- Add portable control styling and menus. Improve placement of owned
  windows, dialogs and file choosers on Windows and GTK.

## 0.6.0 - 2026-12-24

- Read Linux process and thread counters on demand from procfs.
- Offer process-local Windows thread snapshots for high-frequency sampling.
- Expose the calling thread's OS ID through the diagnostics API.

## 0.5.0 - 2026-12-23

- Read Windows process, system and thread counters on demand.
- Keep bounded time series and render time plots, sparklines, bars and
  doughnut charts on the native surface or in SVG recordings.
- Batch connected and independent lines on Windows with a single GDI pen.
  See the [API and test guide](docs/MONITORING.md).

## 0.4.0 - 2026-12-17

- Run the native presentation surface on Linux with GTK 3: windows, input,
  focus, DPI, clipboard, native file dialogs, the notification area and the
  X11 floating dock.
- Host native GTK controls in presentation surfaces and expose owner-drawn
  elements through AT-SPI accessibility.
- Edit RichText on Linux with RTF import and export, lists, pictures and
  history.
- Preserve imported RTF right indents when formatting and exporting paragraphs.
- Open native dialogs without a MiniGui application and add the suggested-path
  file dialog on Linux.
- Expose click counts and contextual cursors; fix Windows surface placement,
  maximization with the tray, transient surfaces and resource alpha bitmaps.

## 0.3.0 - 2026-12-11

- Add native workspace content hosts, a UI dispatcher, runtime layout,
  observable bindings, routed commands and canvas overlays.
- Add interactive drag docking, floating panes and timed auto-hide.
- Expose owner-drawn elements through Windows UI Automation.
- Add RTF document and selection editing for the Windows RichTextBox.

## 0.2.2 - 2026-12-11

- Fix Windows bootstrap environment ordering by comparing ASCII-folded UTF-8 bytes.

## 0.2.1 - 2026-12-11

- Accept Modern MiniLang (.ml2) event handlers in MSON applications and
  reusable control factories.
- Validate the two-parameter handler signature across line breaks, comments
  and nested default expressions.

## 0.2.0 - 2026-12-11

- Generate embeddable MiniLang control factories from existing MSON components.
- Support nested component references and diagnose cyclic references.
- Add a reusable control example that combines declarative and programmatic
  instantiation in the same window.

- Add Unicode text clipboard access to the Windows presentation surface, with
  explicit ownership, bounded UTF-16 conversion and native error reporting.
- Add isolated recording clipboard state and 73 headless contract checks.
- Validate the shared presentation suites and clipboard Windows cross-build
  with MiniLang 1.3.22; native Windows clipboard execution remains unverified.

## 0.1.1 - 2026-11-15

- Add the native MinUX desktop bridge and `minux-x64` generator/deployment path.
- Package the MinUX runtime alongside Windows and Linux runtime libraries.
- Verify native GUI controls, events, dialogs and video frames in a MinUX guest.
- Retain explicit unsupported-control errors; document the one-window limit.

## 0.1.0 - 2026-09-05

- Added a GTK 3 Linux backend with native event queuing, controls, dialogs,
  tree/table models, tabs and resource disposal.
- Added RichTextBox, CodeEditor, PropertyGrid, TrayIcon, WebView, DrawingCanvas
  and Chart, plus a shared advanced-controls example.
- Added explicit Windows/Linux target selection, POSIX CLI process/path handling,
  and native-library deployment beside generated executables.
- Added pinned WebView2 SDK builds and GTK native build scripts.
- Added cross-platform MiniLang and native GTK tests; updated release packaging.
- Fixed explicit numeric widths being overridden by default fill alignment.
- Fixed missing notification on the first Windows resize.
- Updated user documentation and generated separate Windows/Linux MiniDoc APIs.
- Fixed the supporting Python compiler's native C-string return copy register
  handling; both compiler projects now cover C-string return regressions.
