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

<a id="extern_function-extern-function-miniguilib-process-native-errno-location-extern-ptr-errno-location-from-libc-so-6-miniguilib-process-native-ml2-1936194865"></a>
### __errno_location

```ml2
extern ptr __errno_location() from "libc.so.6"
```

Locate the calling thread's libc error slot.


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L482)

<a id="extern_function-extern-function-miniguilib-process-native-dlsym-extern-ptr-dlsym-ptr-handle-cstr-name-from-libc-so-6-miniguilib-process-native-ml2-1595225984"></a>
### dlsym

```ml2
extern ptr dlsym(ptr handle, cstr name) from "libc.so.6"
```

Resolve a named symbol from a loaded object.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — | Native resource handle. |
| `name` | `cstr` | — | Native name or output buffer for the requested name. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L459)

<a id="extern_function-extern-function-miniguilib-process-native-execve-extern-i32-execve-cstr-path-bytes-arguments-bytes-environment-from-libc-so-6-miniguilib-process-native-ml2-1967132917"></a>
### execve

```ml2
extern i32 execve(cstr path, bytes arguments, bytes environment) from "libc.so.6"
```

Replace this process with a host and an explicit environment.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `cstr` | — | File path for this operation. |
| `arguments` | `bytes` | — | Program argument vector or command line. |
| `environment` | `bytes` | — | Native environment block or vector. |


**Returns:** Signed bridge result from execve.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L478)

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


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L544)

<a id="function-function-miniguilib-process-native-linuxenvironment-dynamic-linuxenvironment-string-prefix-miniguilib-process-native-ml2-1996814114"></a>
### linuxEnvironment

```ml2
dynamic linuxEnvironment(string prefix)
```

Internal helper. Build an environment with the plugin directory first in LD_LIBRARY_PATH. Returns an array of terminated environment entries.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `prefix` | `string` | — | Directory placed first in the library search path. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L497)

<a id="constant-constant-miniguilib-process-native-max-environment-bytes-const-max-environment-bytes-1048576-miniguilib-process-native-ml2-1291253296"></a>
### MAX_ENVIRONMENT_BYTES

```ml2
const MAX_ENVIRONMENT_BYTES = 1048576
```

Upper bound on the copied child environment in bytes.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L15)

<a id="extern_function-extern-function-miniguilib-process-native-memcpy-extern-ptr-memcpy-ptr-output-ptr-source-u64-count-from-libc-so-6-miniguilib-process-native-ml2-1461339783"></a>
### memcpy

```ml2
extern ptr memcpy(ptr output, ptr source, u64 count) from "libc.so.6"
```

Copy a non-overlapping native byte range.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `output` | `ptr` | — | Buffer receiving the native result. |
| `source` | `ptr` | — | Source buffer or device context. |
| `count` | `u64` | — | Number of elements in the input or output buffer. |


**Returns:** Native address, handle or pointer-sized result.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L471)

<a id="function-function-miniguilib-process-native-pointerarray-dynamic-pointerarray-dynamic-buffers-miniguilib-process-native-ml2-1161793815"></a>
### pointerArray

```ml2
dynamic pointerArray(dynamic buffers)
```

Internal helper. Materialize pointers for an exec argument or environment vector. Returns a native pointer vector ending in a null pointer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `buffers` | `dynamic` | — | Terminated byte buffers kept alive during the native call. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L531)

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

<a id="function-function-miniguilib-process-native-readpointer-int-readpointer-dynamic-address-miniguilib-process-native-ml2-1571837180"></a>
### readPointer

```ml2
int readPointer(dynamic address)
```

Internal helper. Read one 64-bit pointer from native memory.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `address` | `dynamic` | — | Starting native address. |


**Returns:** Address stored at the given location.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L487)

<a id="extern_function-extern-function-miniguilib-process-native-strlen-extern-u64-strlen-ptr-text-from-libc-so-6-miniguilib-process-native-ml2-624546531"></a>
### strlen

```ml2
extern u64 strlen(ptr text) from "libc.so.6"
```

Count bytes preceding the first NUL in a native string.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `ptr` | — | Text to transfer or display. |


**Returns:** Native 64-bit identifier or value.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/MiniGuiLib/process_native.ml2#L464)
