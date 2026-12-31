# MiniGui 0.7.0

This SDK includes the MiniGui command-line tools and native bridges for
Windows, Linux and MinUX x64. The three targets share the MiniLang API.

- MinUX can host controls, masked password fields, modal dialogs, menus
  and a drawing canvas on a presentation surface. Dialogs fit the owner
  and retain matching pointer hit areas.
- Proportional labels use bundled Roboto glyphs. Terminal text uses the
  fixed-width MinUX font. Both font notices ship with the bridge.
- Windows and GTK applications gain shared control styling and improved
  placement of owned windows, dialogs and file choosers.

Extract the ZIP and use the tool for your host in `tools`. On Unix-like
hosts grant execute permission after unpacking. For MinUX deploy
`build/native/minux-x64/libminigui_minux.so` to `/lib` and retain the
two adjacent font notices. Launch graphical applications from the desktop.
MinUX supports one independent window per process. Dialogs are drawn in
the owner, the clipboard is window-local, and file prompts take paths.

Built with MiniLang 1.3.49. See the [platform guide](https://github.com/MiniLangProject/MiniGui/blob/v0.7.0/docs/platforms.md)
for build dependencies and platform limits.
