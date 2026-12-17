# MiniGui 0.4.0

- Run the native presentation surface on Linux through GTK 3: windows,
  transient and placed windows, input, focus, DPI, clipboard, native file
  dialogs, the notification area and the X11 floating dock.
- Host native GTK controls inside presentation surfaces and expose owner-drawn
  elements to AT-SPI accessibility.
- Edit RichText on Linux: RTF import and export, lists, pictures and history,
  with aligned list markers on both platforms.
- Preserve imported RTF right indents (`\ri`) when formatting and saving
  paragraphs.
- Open native dialogs without a MiniGui application and add the suggested-path
  file dialog on Linux.
- Expose click counts and contextual cursors, and restore Windows surface
  placement, maximization with the tray, transient surfaces, resource alpha
  bitmaps and notification-area behaviour.
- Keep native library import aliases distinct from application packages.

Verification for this release:

- WSL Ubuntu 24.04 with GTK 3.24: presentation suites, native surface smoke,
  RichText round trip and the RichText list visual regression at `GDK_SCALE`
  1 and 2 under Xvfb/X11.
- MiniCrypTool2 vendors pinned revision `1ec7ef5` from this series and runs
  its desktop application on Linux against it: 96 native tests (95 passed, one
  documented skip), the Startcenter and a Caesar workspace open as GTK
  windows, and the CLI and SVG exports succeed.
- The Windows DLLs are compiled from the same sources. Interactive Windows
  window, dialog and clipboard sessions are not part of this verification.

Native Wayland sessions remain unverified; the Linux desktop surface is
validated with `GDK_BACKEND=x11` under Xvfb. See
[platforms](docs/platforms.md) for the remaining platform limits.
