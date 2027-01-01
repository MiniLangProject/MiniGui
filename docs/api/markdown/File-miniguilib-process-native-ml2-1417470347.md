# `MiniGuiLib/process_native.ml2`

[Home](README.md) · [Files](Files.md)

Native launcher for an adjacent executable with a private library search directory.

Package: [`MiniGuiLib.process_native`](Package-miniguilib-process-native-1688619615.md)

Reachable from entry: **no**

## Imports

- `std/bytes.ml` as `nativeBytes` → `../MiniLangCompilerML/std/bytes.ml` — external dependency
- `std/ds/list.ml` as `nativeLists` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency
- `std/path.ml` as `nativePaths` → `../MiniLangCompilerML/std/path.ml` — external dependency
- `std/process.ml` as `nativeProcess` → `../MiniLangCompilerML/std/process.ml` — external dependency
- `std/string.ml` as `nativeStrings` → `../MiniLangCompilerML/std/string.ml` — external dependency
- `std/string_builder.ml` as `nativeBuilders` → `../MiniLangCompilerML/std/string_builder.ml` — external dependency

## Declarations

<a id="extern_function-extern-function-miniguilib-process-native-closehandle-extern-bool-closehandle-ptr-handle-from-kernel32-dll-miniguilib-process-native-ml2-451565051"></a>
### CloseHandle

```ml2
extern bool CloseHandle(ptr handle) from "kernel32.dll"
```

Bind CloseHandle from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — | Native resource handle. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L125)

<a id="function-function-miniguilib-process-native-comparefoldedutf8-int-comparefoldedutf8-string-left-string-right-miniguilib-process-native-ml2-1793619460"></a>
### compareFoldedUtf8

```ml2
int compareFoldedUtf8(string left, string right)
```

Internal helper. Compare folded UTF-8 environment entries for sorting.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `left` | `string` | — | First operand. |
| `right` | `string` | — | Second operand. |


**Returns:** Negative, zero or positive ordering indicator.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L312)

<a id="extern_function-extern-function-miniguilib-process-native-createfilew-extern-ptr-createfilew-wstr-name-u32-access-u32-share-ptr-security-u32-creation-u32-attributes-ptr-templatefile-from-kernel32-dll-miniguilib-process-native-ml2-2002084425"></a>
### CreateFileW

```ml2
extern ptr CreateFileW(wstr name, u32 access, u32 share, ptr security, u32 creation, u32 attributes, ptr templateFile) from "kernel32.dll"
```

Bind CreateFileW from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `name` | `wstr` | — | Native name or output buffer for the requested name. |
| `access` | `u32` | — | Requested native access rights. |
| `share` | `u32` | — | File sharing flags. |
| `security` | `ptr` | — | Optional native security attributes. |
| `creation` | `u32` | — | File creation disposition. |
| `attributes` | `u32` | — | Native file attributes. |
| `templateFile` | `ptr` | — | Optional template file handle. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L156)

<a id="extern_function-extern-function-miniguilib-process-native-createprocessw-extern-bool-createprocessw-wstr-application-bytes-command-ptr-processsecurity-ptr-threadsecurity-bool-inherit-u32-flags-bytes-environment-ptr-directory-bytes-startup-bytes-information-from-kernel32-dll-miniguilib-process-native-ml2-1900435022"></a>
### CreateProcessW

```ml2
extern bool CreateProcessW(wstr application, bytes command, ptr processSecurity, ptr threadSecurity, bool inherit, u32 flags, bytes environment, ptr directory, bytes startup, bytes information) from "kernel32.dll"
```

Bind CreateProcessW from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `application` | `wstr` | — | Executable path for the child process. |
| `command` | `bytes` | — | Native operation or child command line. |
| `processSecurity` | `ptr` | — | Optional process security attributes. |
| `threadSecurity` | `ptr` | — | Optional thread security attributes. |
| `inherit` | `bool` | — | Allow inheritance of eligible handles. |
| `flags` | `u32` | — | Option bits defined by this entry point. |
| `environment` | `bytes` | — | Native environment block or vector. |
| `directory` | `ptr` | — | Working or library directory. |
| `startup` | `bytes` | — | Startup information for the new process. |
| `information` | `bytes` | — | Output process handles and identifiers. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L108)

<a id="extern_function-extern-function-miniguilib-process-native-duplicatehandle-extern-bool-duplicatehandle-ptr-sourceprocess-ptr-source-ptr-targetprocess-bytes-output-u32-access-bool-inherit-u32-options-from-kernel32-dll-miniguilib-process-native-ml2-650830805"></a>
### DuplicateHandle

```ml2
extern bool DuplicateHandle(ptr sourceProcess, ptr source, ptr targetProcess, bytes output, u32 access, bool inherit, u32 options) from "kernel32.dll"
```

Bind DuplicateHandle from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `sourceProcess` | `ptr` | — | Owner of the source handle. |
| `source` | `ptr` | — | Source buffer or device context. |
| `targetProcess` | `ptr` | — | Recipient of the duplicated handle. |
| `output` | `bytes` | — | Buffer receiving the native result. |
| `access` | `u32` | — | Requested native access rights. |
| `inherit` | `bool` | — | Allow inheritance of eligible handles. |
| `options` | `u32` | — | Native option mask. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L145)

<a id="function-function-miniguilib-process-native-duplicatestandard-dynamic-duplicatestandard-int-kind-bool-input-miniguilib-process-native-ml2-605851644"></a>
### duplicateStandard

```ml2
dynamic duplicateStandard(int kind, bool input)
```

Internal helper. Duplicate a standard stream for inheritance by the child. Returns an inheritable handle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `kind` | `int` | — | Standard stream selector. |
| `input` | `bool` | — | Select the standard input stream. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L385)

<a id="extern_function-extern-function-miniguilib-process-native-freeenvironmentstringsw-extern-bool-freeenvironmentstringsw-ptr-environment-from-kernel32-dll-miniguilib-process-native-ml2-1133164206"></a>
### FreeEnvironmentStringsW

```ml2
extern bool FreeEnvironmentStringsW(ptr environment) from "kernel32.dll"
```

Bind FreeEnvironmentStringsW from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `environment` | `ptr` | — | Native environment block or vector. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L83)

<a id="extern_function-extern-function-miniguilib-process-native-getcurrentprocess-extern-ptr-getcurrentprocess-from-kernel32-dll-miniguilib-process-native-ml2-1456811881"></a>
### GetCurrentProcess

```ml2
extern ptr GetCurrentProcess() from "kernel32.dll"
```

Bind GetCurrentProcess from kernel32.dll for process native.


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L134)

<a id="extern_function-extern-function-miniguilib-process-native-getenvironmentstringsw-extern-ptr-getenvironmentstringsw-from-kernel32-dll-miniguilib-process-native-ml2-2029327801"></a>
### GetEnvironmentStringsW

```ml2
extern ptr GetEnvironmentStringsW() from "kernel32.dll"
```

Bind GetEnvironmentStringsW from kernel32.dll for process native.


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L78)

<a id="extern_function-extern-function-miniguilib-process-native-getexitcodeprocess-extern-bool-getexitcodeprocess-ptr-handle-bytes-code-from-kernel32-dll-miniguilib-process-native-ml2-1637390107"></a>
### GetExitCodeProcess

```ml2
extern bool GetExitCodeProcess(ptr handle, bytes code) from "kernel32.dll"
```

Bind GetExitCodeProcess from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — | Native resource handle. |
| `code` | `bytes` | — | Native error or hook status code. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L120)

<a id="function-function-miniguilib-process-native-getinteger-int-getinteger-dynamic-buffer-int-offset-int-width-miniguilib-process-native-ml2-410334467"></a>
### getInteger

```ml2
int getInteger(dynamic buffer, int offset, int width)
```

Internal helper. Read an unsigned little-endian field.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `buffer` | `dynamic` | — | Native structure bytes. |
| `offset` | `int` | — | Starting byte offset. |
| `width` | `int` | — | Size of the integer in bytes. |


**Returns:** Decoded integer.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L33)

<a id="extern_function-extern-function-miniguilib-process-native-getlasterror-extern-u32-getlasterror-from-kernel32-dll-miniguilib-process-native-ml2-965340485"></a>
### GetLastError

```ml2
extern u32 GetLastError() from "kernel32.dll"
```

Bind GetLastError from kernel32.dll for process native.


**Returns:** Unsigned status, identifier or count from GetLastError.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L160)

<a id="extern_function-extern-function-miniguilib-process-native-getstdhandle-extern-ptr-getstdhandle-u32-kind-from-kernel32-dll-miniguilib-process-native-ml2-2086994893"></a>
### GetStdHandle

```ml2
extern ptr GetStdHandle(u32 kind) from "kernel32.dll"
```

Bind GetStdHandle from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `kind` | `u32` | — | Type or operation discriminator. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L130)

<a id="extern_function-extern-function-miniguilib-process-native-getsystemdirectoryw-extern-u32-getsystemdirectoryw-bytes-output-u32-units-from-kernel32-dll-miniguilib-process-native-ml2-1187976844"></a>
### GetSystemDirectoryW

```ml2
extern u32 GetSystemDirectoryW(bytes output,u32 units) from "kernel32.dll"
```

Bind GetSystemDirectoryW from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `output` | `bytes` | — | Buffer receiving the native result. |
| `units` | `u32` | — | Capacity measured in UTF-16 code units. |


**Returns:** Unsigned status, identifier or count from GetSystemDirectoryW.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L166)

<a id="function-function-miniguilib-process-native-launchadjacent-dynamic-launchadjacent-string-hostname-dynamic-arguments-string-pluginsdirectory-miniguilib-process-native-ml2-1693672564"></a>
### launchAdjacent

```ml2
dynamic launchAdjacent(string hostName, dynamic arguments, string pluginsDirectory)
```

Start a sibling host with its plugin directory first in the library path. Returns the child exit code on Windows. Linux replaces the current process on success.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `hostName` | `string` | — | File name beside the running executable. |
| `arguments` | `dynamic` | — | Argument list without the program name. |
| `pluginsDirectory` | `string` | — | Directory containing the host's shared libraries. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L572)

<a id="function-function-miniguilib-process-native-launchplatform-dynamic-launchplatform-string-host-dynamic-args-string-directory-string-plugins-miniguilib-process-native-ml2-815562481"></a>
### launchPlatform

```ml2
dynamic launchPlatform(string host, dynamic args, string directory, string plugins)
```

Internal helper. Dispatch the adjacent host using native process services. Returns the child exit status on Windows, or an error on failure.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `host` | `string` | — | Absolute path of the adjacent program. |
| `args` | `dynamic` | — | Arguments forwarded to the child. |
| `directory` | `string` | — | Host working directory. |
| `plugins` | `string` | — | Resolved plugin directory. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L411)

<a id="constant-constant-miniguilib-process-native-max-environment-bytes-const-max-environment-bytes-1048576-miniguilib-process-native-ml2-1291253296"></a>
### MAX_ENVIRONMENT_BYTES

```ml2
const MAX_ENVIRONMENT_BYTES = 1048576
```

Upper bound on the copied child environment in bytes.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L15)

<a id="extern_function-extern-function-miniguilib-process-native-multibytetowidechar-extern-int-multibytetowidechar-u32-page-u32-flags-cstr-text-i32-length-ptr-output-i32-count-from-kernel32-dll-miniguilib-process-native-ml2-1355744153"></a>
### MultiByteToWideChar

```ml2
extern int MultiByteToWideChar(u32 page, u32 flags, cstr text, i32 length, ptr output, i32 count) from "kernel32.dll"
```

Bind MultiByteToWideChar from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `page` | `u32` | — | Code page used for conversion. |
| `flags` | `u32` | — | Option bits defined by this entry point. |
| `text` | `cstr` | — | Text to transfer or display. |
| `length` | `i32` | — | Number of input units or available output units. |
| `output` | `ptr` | — | Buffer receiving the native result. |
| `count` | `i32` | — | Number of elements in the input or output buffer. |


**Returns:** Native status or value from MultiByteToWideChar.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L74)

<a id="function-function-miniguilib-process-native-openwindowsexecutable-dynamic-openwindowsexecutable-string-executable-dynamic-arguments-miniguilib-process-native-ml2-1687088513"></a>
### openWindowsExecutable

```ml2
dynamic openWindowsExecutable(string executable,dynamic arguments)
```

Internal helper. Ask the Windows shell to start a program without waiting.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `executable` | `string` | — | Application file to run. |
| `arguments` | `dynamic` | — | Argument list without the program name. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L249)

<a id="constant-constant-miniguilib-process-native-process-error-const-process-error-7130-miniguilib-process-native-ml2-1279643688"></a>
### PROCESS_ERROR

```ml2
const PROCESS_ERROR = 7130
```

Error code for native host startup and environment failures.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L13)

<a id="function-function-miniguilib-process-native-putinteger-dynamic-putinteger-dynamic-buffer-int-offset-int-value-int-width-miniguilib-process-native-ml2-1829905051"></a>
### putInteger

```ml2
dynamic putInteger(dynamic buffer, int offset, int value, int width)
```

Internal helper. Write a little-endian integer into a native structure.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `buffer` | `dynamic` | — | Native structure bytes. |
| `offset` | `int` | — | Starting byte offset. |
| `value` | `int` | — | Integer field or text to encode. |
| `width` | `int` | — | Size of the integer in bytes. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L22)

<a id="function-function-miniguilib-process-native-quotewindowsargument-string-quotewindowsargument-string-value-miniguilib-process-native-ml2-677008739"></a>
### quoteWindowsArgument

```ml2
string quoteWindowsArgument(string value)
```

Internal helper. Escape backslashes and quotes for one Windows command-line argument.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `string` | — | Integer field or text to encode. |


**Returns:** Quoted argument or error 7130 for an embedded NUL.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L43)

<a id="function-function-miniguilib-process-native-readwindowsenvironment-dynamic-readwindowsenvironment-dynamic-address-miniguilib-process-native-ml2-41583290"></a>
### readWindowsEnvironment

```ml2
dynamic readWindowsEnvironment(dynamic address)
```

Internal helper. Copy the wide environment block with a one MiB bound. Returns an array of environment entries.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `address` | `dynamic` | — | Starting native address. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L286)

<a id="extern_function-extern-function-miniguilib-process-native-reggetvaluew-extern-i32-reggetvaluew-ptr-root-wstr-subkey-wstr-name-u32-flags-ptr-kind-bytes-output-bytes-size-from-advapi32-dll-miniguilib-process-native-ml2-1976976610"></a>
### RegGetValueW

```ml2
extern i32 RegGetValueW(ptr root,wstr subkey,wstr name,u32 flags,ptr kind,bytes output,bytes size) from "advapi32.dll"
```

Bind RegGetValueW from advapi32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `root` | `ptr` | — | Native root handle. |
| `subkey` | `wstr` | — | Registry path beneath the selected hive. |
| `name` | `wstr` | — | Native name or output buffer for the requested name. |
| `flags` | `u32` | — | Option bits defined by this entry point. |
| `kind` | `ptr` | — | Type or operation discriminator. |
| `output` | `bytes` | — | Buffer receiving the native result. |
| `size` | `bytes` | — | Buffer or structure size as defined by the native call. |


**Returns:** Signed bridge result from RegGetValueW.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L177)

<a id="function-function-miniguilib-process-native-registrystring-dynamic-registrystring-bool-machine-string-key-string-name-miniguilib-process-native-ml2-177407714"></a>
### registryString

```ml2
dynamic registryString(bool machine,string key,string name)
```

Internal helper. Read a string value from the selected Windows registry hive. Returns the decoded value or a registry error.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `machine` | `bool` | — | Select the machine-wide registry hive. |
| `key` | `string` | — | Registry subkey path. |
| `name` | `string` | — | Name to resolve. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L207)

<a id="extern_function-extern-function-miniguilib-process-native-rtlmovememory-extern-void-rtlmovememory-ptr-destination-ptr-source-u64-size-from-kernel32-dll-miniguilib-process-native-ml2-2009954364"></a>
### RtlMoveMemory

```ml2
extern void RtlMoveMemory(ptr destination, ptr source, u64 size) from "kernel32.dll"
```

Bind RtlMoveMemory from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `destination` | `ptr` | — | Output address or target drawing context. |
| `source` | `ptr` | — | Source buffer or device context. |
| `size` | `u64` | — | Buffer or structure size as defined by the native call. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L89)

<a id="function-function-miniguilib-process-native-runwindowstool-int-runwindowstool-string-executable-dynamic-arguments-miniguilib-process-native-ml2-1261707755"></a>
### runWindowsTool

```ml2
int runWindowsTool(string executable,dynamic arguments)
```

Internal helper. Launch a Windows tool with separate arguments and wait for completion.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `executable` | `string` | — | Application file to run. |
| `arguments` | `dynamic` | — | Argument list without the program name. |


**Returns:** Tool exit code or a process error.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L224)

<a id="extern_function-extern-function-miniguilib-process-native-setdlldirectoryw-extern-bool-setdlldirectoryw-wstr-directory-from-kernel32-dll-miniguilib-process-native-ml2-134386374"></a>
### SetDllDirectoryW

```ml2
extern bool SetDllDirectoryW(wstr directory) from "kernel32.dll"
```

Bind SetDllDirectoryW from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `directory` | `wstr` | — | Working or library directory. |


**Returns:** True when the native call succeeds or the queried condition holds.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L94)

<a id="extern_function-extern-function-miniguilib-process-native-shellexecutew-extern-ptr-shellexecutew-ptr-owner-wstr-operation-wstr-file-wstr-arguments-ptr-directory-i32-show-from-shell32-dll-miniguilib-process-native-ml2-837428554"></a>
### ShellExecuteW

```ml2
extern ptr ShellExecuteW(ptr owner,wstr operation,wstr file,wstr arguments,ptr directory,i32 show) from "shell32.dll"
```

Bind ShellExecuteW from shell32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `owner` | `ptr` | — | Native owner handle. |
| `operation` | `wstr` | — | Shell verb or raster operation. |
| `file` | `wstr` | — | File or URI passed to the shell. |
| `arguments` | `wstr` | — | Program argument vector or command line. |
| `directory` | `ptr` | — | Working or library directory. |
| `show` | `i32` | — | Initial window display command. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L187)

<a id="function-function-miniguilib-process-native-systemexecutable-string-systemexecutable-string-name-miniguilib-process-native-ml2-1481491335"></a>
### systemExecutable

```ml2
string systemExecutable(string name)
```

Internal helper. Resolve a program in the Windows system directory.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `name` | `string` | — | Name to resolve. |


**Returns:** Absolute file path or a lookup error.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L192)

<a id="extern_function-extern-function-miniguilib-process-native-waitforsingleobject-extern-u32-waitforsingleobject-ptr-handle-u32-milliseconds-from-kernel32-dll-miniguilib-process-native-ml2-1989874955"></a>
### WaitForSingleObject

```ml2
extern u32 WaitForSingleObject(ptr handle, u32 milliseconds) from "kernel32.dll"
```

Bind WaitForSingleObject from kernel32.dll for process native.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — | Native resource handle. |
| `milliseconds` | `u32` | — | Wait timeout in milliseconds. |


**Returns:** Unsigned status, identifier or count from WaitForSingleObject.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L114)

<a id="function-function-miniguilib-process-native-wide-dynamic-wide-string-value-miniguilib-process-native-ml2-1674764971"></a>
### wide

```ml2
dynamic wide(string value)
```

Internal helper. Convert launch text to Windows wide characters. Returns terminated UTF-16 buffer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `string` | — | Integer field or text to encode. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L272)

<a id="function-function-miniguilib-process-native-windowsenvironment-dynamic-windowsenvironment-string-prefix-miniguilib-process-native-ml2-1477204444"></a>
### windowsEnvironment

```ml2
dynamic windowsEnvironment(string prefix)
```

Internal helper. Prepare a child environment with the library path prepended. Returns terminated wide environment block.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `prefix` | `string` | — | Directory placed first in the library search path. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L331)
