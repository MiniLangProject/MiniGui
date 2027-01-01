# Native bootstrap process backend

This launcher guide covers the Windows and Linux implementations.
For MinUX application deployment use the [desktop channel](platforms.md).

`MiniGuiLib/process_native.ml2` is a small standalone native backend for an
application that deploys shared libraries in an adjacent plugin directory.
It imports standard-library facilities only, so a launcher may compile this
module directly before application DLLs can be resolved.

`launchAdjacent(hostName, arguments, pluginsDirectory)` launches a named host
beside the current executable. Callers pass all three arguments. The public
launcher and private host are separate native executables.

Linux uses `execve` with copied argument/environment vectors and an explicit
`LD_LIBRARY_PATH` prefix. Other environment entries remain original bytes.
Windows uses a writable Unicode command line, a copied Unicode environment,
inheritable duplicates of standard handles, `CreateProcessW`, and the child's
exit code. Its PATH prefix and inherited `SetDllDirectoryW` search directory
locate root libraries and adjacent plugin DLLs before host initialization.
The caller's working directory and environment are preserved. No command shell
is involved. Argument quoting preserves empty strings, Unicode, quotes and
backslashes, including trailing backslashes.

The backend is intended for a fresh bootstrap process. It waits for the host
on Windows and replaces itself on Linux. It does not expose process management,
sandboxing, privilege changes or application DLL loading/unloading.

Primary Windows references:

- https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createprocessw
- https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-setdlldirectoryw
- https://learn.microsoft.com/en-us/windows/win32/procthread/inheritance

Validation during the MiniCrypTool2 reconstruction (2026-12-10):

- Native Linux quoting suite: 10 checks passed.
- Public Linux bootstrap launched an adjacent native echo host from a directory
  containing spaces. Empty arguments, spaces, Unicode, embedded quotes,
  trailing backslashes and shell metacharacters remained exact. The caller's
  working directory, environment, stdin and child exit code 17 were preserved.
- Linux ELF and Windows PE imports contain no application libraries.
- Both platform bootstraps and the full consumer bundle cross-compiled with
  MiniLangCompilerPy ee02d4c5c76934a1b7085e4dd0c95dd3c58a0522.

The reproducible echo fixture and process driver are in MiniCrypTool2 under
`tests/fixtures/launcher_echo.ml2` and
`docs/validation-tools/check_native_bootstrap.py`. A native Windows runtime was
not available; argument/handle/environment behavior on Windows remains
unverified by execution.
On Windows, `systemExecutable` resolves a tool in the OS system directory.
`runWindowsTool` starts an absolute executable without a shell or visible
console and returns its exit code. `registryString` reads a string from the
64-bit Windows registry. `openWindowsExecutable` asks the shell to start an
absolute executable so that Windows can handle its elevation requirements.
