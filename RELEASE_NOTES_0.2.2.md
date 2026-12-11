# MiniGui 0.2.2

This patch fixes environment sorting in the Windows native bootstrap. The
sort compares ASCII-folded UTF-8 byte values before the bootstrap passes its
copied environment to the adjacent host.

The SDK includes Windows x64, Linux x64 and MinUX x64 generators built with
MiniLang CompilerPy 1.3.25. It reuses the unchanged 0.1.1 native bridges and
records the hashes of all six binaries in `BUILD_INFO.json`.
