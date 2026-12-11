# MiniGui 0.2.1

MSON now accepts Modern MiniLang (`.ml2`) code-behind for generated windows
and reusable control factories. Handlers use the same two arguments as Classic
MiniLang: `ui` and `event`. The generator validates multiline declarations and
default expressions, then lets the MiniLang compiler check the code.

This release also includes the [reusable MSON control factories introduced in
0.2.0](RELEASE_NOTES_0.2.0.md). A host can import and call them from either
MiniLang syntax.

The SDK includes Windows x64, Linux x64 and MinUX x64 generators built with
MiniLang CompilerPy 1.3.25. It reuses the unchanged 0.1.1 native bridges and
records the hashes of all six binaries in `BUILD_INFO.json`.
