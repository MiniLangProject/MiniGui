# MiniGui 0.3.0

- Mount reusable MSON views in native content hosts.
- Use runtime layout, a UI dispatcher, observable bindings, routed commands
  and drawing overlays to compose workspaces.
- Dock panes by dragging, float them, and pin or auto-hide them.
- Expose owner-drawn elements to Windows UI Automation, including focus and
  the Invoke pattern.
- Edit, import and export Rich Text documents and selections as RTF on Windows.

MSON defines application interfaces. RTF stores rich text documents.

The SDK includes Windows, Linux and MinUX generators. The new Windows
`minigui_desktop.dll` provides UI Automation, RTF and native floating-pane
drag support. See [workspace composition](docs/VIEW_COMPOSITION.md) for
deployment, integration and the Windows smoke test.

The Windows desktop DLL and smoke tests were cross-compiled. Interactive
Windows behavior still needs native execution.
