# Native bootstrap process backend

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

Reconstruction checkpoint: source has not yet been compiled or runtime-tested.
Do not treat this document as a Windows runtime validation report.
