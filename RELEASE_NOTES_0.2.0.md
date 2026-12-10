# MiniGui 0.2.0

A named MSON component can now be reused as a declarative control or
generated as an importable MiniLang factory. The factory mounts a fresh native
control tree in the caller's MiniGui container and returns its root control.
Nested components, instance-scoped IDs, and code-behind event handlers are
supported.

```sh
minigui generate counter.mson --component Counter --output counter.gui.ml
```

The [reusable-control example](examples/reusable-control/) demonstrates both
uses in one window. See [Imports and Components](README.md#imports-and-components)
for the factory contract.

The release SDK includes new Windows x64, Linux x64 and MinUX x64 generators,
built with MiniLang CompilerPy 1.3.25 and its matching standard library.
The native bridge sources are unchanged from 0.1.1. The release ZIP reuses
those published binaries and records their SHA-256 hashes in `BUILD_INFO.json`.
