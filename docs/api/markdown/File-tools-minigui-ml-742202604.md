# `tools/minigui.ml`

[Home](README.md) · [Files](Files.md)

Validates MSON, emits MiniLang source and builds desktop applications.

Package: [`(global)`](Package-global-1952375359.md)

Reachable from entry: **yes**

## Imports

- `std/ds/list.ml` as `list` → `../MiniLangCompilerML/std/ds/list.ml` — external dependency
- `std/fs.ml` as `fs` → `../MiniLangCompilerML/std/fs.ml` — external dependency
- `std/process.ml` as `process` → `../MiniLangCompilerML/std/process.ml` — external dependency
- `std/string.ml` as `str` → `../MiniLangCompilerML/std/string.ml` — external dependency
- `std/string_builder.ml` as `sb` → `../MiniLangCompilerML/std/string_builder.ml` — external dependency

## Declarations

<a id="extern_function-extern-function-closehandle-extern-function-closehandle-handle-as-ptr-from-kernel32-dll-symbol-closehandle-returns-bool-tools-minigui-ml-1373017489"></a>
### _CloseHandle

```ml
extern function _CloseHandle(handle as ptr) from "kernel32.dll" symbol "CloseHandle" returns bool
```

Releases a process or thread handle returned by CreateProcessW.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L27)

<a id="extern_function-extern-function-createprocessw-extern-function-createprocessw-applicationname-as-wstr-commandline-as-wstr-processattributes-as-ptr-threadattributes-as-ptr-inherithandles-as-bool-creationflags-as-u32-environment-as-ptr-currentdirectory-as-ptr-startupinfo-as-bytes-processinformation-as-bytes-from-kernel32-dll-symbol-createprocessw-returns-bool-tools-minigui-ml-561553901"></a>
### _CreateProcessW

```ml
extern function _CreateProcessW(applicationName as wstr, commandLine as wstr, processAttributes as ptr, threadAttributes as ptr, inheritHandles as bool, creationFlags as u32, environment as ptr, currentDirectory as ptr, startupInfo as bytes, processInformation as bytes) from "kernel32.dll" symbol "CreateProcessW" returns bool
```

Starts a child compiler directly, without exposing its arguments to cmd.exe.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `applicationName` | `wstr` | — |  |
| `commandLine` | `wstr` | — |  |
| `processAttributes` | `ptr` | — |  |
| `threadAttributes` | `ptr` | — |  |
| `inheritHandles` | `bool` | — |  |
| `creationFlags` | `u32` | — |  |
| `environment` | `ptr` | — |  |
| `currentDirectory` | `ptr` | — |  |
| `startupInfo` | `bytes` | — |  |
| `processInformation` | `bytes` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L18)

<a id="extern_function-extern-function-getexitcodeprocess-extern-function-getexitcodeprocess-handle-as-ptr-exitcode-as-bytes-from-kernel32-dll-symbol-getexitcodeprocess-returns-bool-tools-minigui-ml-2134860161"></a>
### _GetExitCodeProcess

```ml
extern function _GetExitCodeProcess(handle as ptr, exitCode as bytes) from "kernel32.dll" symbol "GetExitCodeProcess" returns bool
```

Reads the child compiler's process exit code.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — |  |
| `exitCode` | `bytes` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L24)

<a id="extern_function-extern-function-searchpathw-extern-function-searchpathw-path-as-ptr-filename-as-wstr-extension-as-ptr-buffercount-as-u32-output-as-bytes-filepart-as-ptr-from-kernel32-dll-symbol-searchpathw-returns-u32-tools-minigui-ml-1384840070"></a>
### _SearchPathW

```ml
extern function _SearchPathW(path as ptr, fileName as wstr, extension as ptr, bufferCount as u32, output as bytes, filePart as ptr) from "kernel32.dll" symbol "SearchPathW" returns u32
```

Resolves an executable through the Windows search path.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `ptr` | — |  |
| `fileName` | `wstr` | — |  |
| `extension` | `ptr` | — |  |
| `bufferCount` | `u32` | — |  |
| `output` | `bytes` | — |  |
| `filePart` | `ptr` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L30)

<a id="extern_function-extern-function-waitforsingleobject-extern-function-waitforsingleobject-handle-as-ptr-milliseconds-as-u32-from-kernel32-dll-symbol-waitforsingleobject-returns-u32-tools-minigui-ml-1886433076"></a>
### _WaitForSingleObject

```ml
extern function _WaitForSingleObject(handle as ptr, milliseconds as u32) from "kernel32.dll" symbol "WaitForSingleObject" returns u32
```

Waits for a child compiler to terminate.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `handle` | `ptr` | — |  |
| `milliseconds` | `u32` | — |  |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L21)

<a id="extern_function-extern-function-wmkdir-extern-function-wmkdir-path-as-wstr-from-msvcrt-dll-returns-int-tools-minigui-ml-334335994"></a>
### _wmkdir

```ml
extern function _wmkdir(path as wstr) from "msvcrt.dll" returns int
```

Invokes the native _wmkdir entry point used by the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `wstr` | — | Path of the file or directory used by the operation. |


**Returns:** Native int result produced by the call.

[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L15)

<a id="function-function-adderror-function-adderror-result-path-message-tools-minigui-ml-2077416824"></a>
### addError

```ml
function addError(result, path, message)
```

Adds error to the state managed by the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L255)

<a id="function-function-addgeneratednode-function-addgeneratednode-lines-fields-result-path-node-parentvar-parenttype-x-y-width-height-tools-minigui-ml-525139880"></a>
### addGeneratedNode

```ml
function addGeneratedNode(lines, fields, result, path, node, parentVar, parentType, x, y, width, height)
```

Adds generated node to the state managed by the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `lines` | `dynamic` | — | lines value consumed by this operation. |
| `fields` | `dynamic` | — | fields value consumed by this operation. |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `parentVar` | `dynamic` | — | parentVar value consumed by this operation. |
| `parentType` | `dynamic` | — | parentType value consumed by this operation. |
| `x` | `dynamic` | — | Horizontal coordinate used by the operation. |
| `y` | `dynamic` | — | Vertical coordinate used by the operation. |
| `width` | `dynamic` | — | Width in the coordinate or storage units used by the caller. |
| `height` | `dynamic` | — | Height in the coordinate or storage units used by the caller. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2277)

<a id="function-function-allowedcontrolevents-function-allowedcontrolevents-typ-tools-minigui-ml-649350264"></a>
### allowedControlEvents

```ml
function allowedControlEvents(typ)
```

Performs the allowedControlEvents operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `typ` | `dynamic` | — | typ value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1498)

<a id="function-function-allowedcontrolprops-function-allowedcontrolprops-typ-tools-minigui-ml-1407366198"></a>
### allowedControlProps

```ml
function allowedControlProps(typ)
```

Performs the allowedControlProps operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `typ` | `dynamic` | — | typ value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1519)

<a id="function-function-arritems-function-arritems-v-tools-minigui-ml-1899234739"></a>
### arrItems

```ml
function arrItems(v)
```

Performs the arrItems operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L343)

<a id="function-function-asbool-function-asbool-v-fallback-tools-minigui-ml-1812786413"></a>
### asBool

```ml
function asBool(v, fallback)
```

Performs the asBool operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L329)

<a id="function-function-asint-function-asint-v-fallback-tools-minigui-ml-416818299"></a>
### asInt

```ml
function asInt(v, fallback)
```

Performs the asInt operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L302)

<a id="function-function-asstring-function-asstring-v-fallback-tools-minigui-ml-75689085"></a>
### asString

```ml
function asString(v, fallback)
```

Performs the asString operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L294)

<a id="function-function-basenamenoext-function-basenamenoext-path-tools-minigui-ml-1247929144"></a>
### basenameNoExt

```ml
function basenameNoExt(path)
```

Performs the basenameNoExt operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L781)

<a id="function-function-boolprop-function-boolprop-result-path-node-name-fallback-tools-minigui-ml-812731956"></a>
### boolProp

```ml
function boolProp(result, path, node, name, fallback)
```

Performs the boolProp operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2084)

<a id="function-function-charat-inline-function-charat-text-i-tools-minigui-ml-1061914298"></a>
### charAt

```ml
inline function charAt(text, i)
```

Performs the charAt operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `dynamic` | — | Text consumed by the operation. |
| `i` | `dynamic` | — | i value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L352)

<a id="function-function-clampdimension-function-clampdimension-result-path-node-axis-value-tools-minigui-ml-1785762353"></a>
### clampDimension

```ml
function clampDimension(result, path, node, axis, value)
```

Performs the clampDimension operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `axis` | `dynamic` | — | axis value consumed by this operation. |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2045)

<a id="function-function-clonejson-function-clonejson-v-tools-minigui-ml-1085644649"></a>
### cloneJson

```ml
function cloneJson(v)
```

Performs the cloneJson operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1378)

<a id="function-function-codepointutf8-function-codepointutf8-cp-tools-minigui-ml-1085701668"></a>
### codePointUtf8

```ml
function codePointUtf8(cp)
```

Encodes one Unicode scalar value as a UTF-8 string.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `cp` | `dynamic` | — | Unicode scalar value to encode. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L425)

<a id="function-function-collecttreeitemliterals-function-collecttreeitemliterals-result-path-parts-item-level-tools-minigui-ml-990768546"></a>
### collectTreeItemLiterals

```ml
function collectTreeItemLiterals(result, path, parts, item, level)
```

Collects tree item literals for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `parts` | `dynamic` | — | parts value consumed by this operation. |
| `item` | `dynamic` | — | item value consumed by this operation. |
| `level` | `dynamic` | — | level value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2151)

<a id="function-function-commoncontrolprops-function-commoncontrolprops-tools-minigui-ml-437269975"></a>
### commonControlProps

```ml
function commonControlProps()
```

Performs the commonControlProps operation for the minigui module.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1513)

<a id="function-function-componentbyname-function-componentbyname-result-name-tools-minigui-ml-488755799"></a>
### componentByName

```ml
function componentByName(result, name)
```

Performs the componentByName operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `name` | `dynamic` | — | Name of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1303)

- [ComponentEntry](Type-componententry-375624820.md) — struct
<a id="function-function-contains-function-contains-arr-value-tools-minigui-ml-1677896927"></a>
### contains

```ml
function contains(arr, value)
```

Returns whether the supplied data contains contains.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `arr` | `dynamic` | — | arr value consumed by this operation. |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1093)

<a id="function-function-controldefaultheight-function-controldefaultheight-typ-tools-minigui-ml-948488736"></a>
### controlDefaultHeight

```ml
function controlDefaultHeight(typ)
```

Performs the controlDefaultHeight operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `typ` | `dynamic` | — | typ value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1974)

<a id="function-function-controltext-function-controltext-result-path-node-tools-minigui-ml-1407743509"></a>
### controlText

```ml
function controlText(result, path, node)
```

Performs the controlText operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2094)

<a id="function-function-copynodewithprefix-function-copynodewithprefix-node-prefix-tools-minigui-ml-1311712071"></a>
### copyNodeWithPrefix

```ml
function copyNodeWithPrefix(node, prefix)
```

Performs the copyNodeWithPrefix operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `prefix` | `dynamic` | — | prefix value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1422)

<a id="function-function-createcallfor-function-createcallfor-typ-tools-minigui-ml-270679294"></a>
### createCallFor

```ml
function createCallFor(typ)
```

Creates call for for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `typ` | `dynamic` | — | typ value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2222)

<a id="function-function-dimensionprop-function-dimensionprop-result-path-node-name-fallback-tools-minigui-ml-2039256594"></a>
### dimensionProp

```ml
function dimensionProp(result, path, node, name, fallback)
```

Performs the dimensionProp operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2031)

<a id="function-function-dirname-function-dirname-path-tools-minigui-ml-438074904"></a>
### dirname

```ml
function dirname(path)
```

Performs the dirname operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L755)

- [DocEntry](Type-docentry-423808419.md) — struct
<a id="function-function-documentloaded-function-documentloaded-result-path-tools-minigui-ml-1222007481"></a>
### documentLoaded

```ml
function documentLoaded(result, path)
```

Returns whether a normalized MSON path has already been loaded.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object whose document graph is inspected. |
| `path` | `dynamic` | — | Normalized path to find. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1288)

<a id="function-function-emiteventwrappers-function-emiteventwrappers-lines-wrappers-behindalias-codebehind-tools-minigui-ml-2125710998"></a>
### emitEventWrappers

```ml
function emitEventWrappers(lines, wrappers, behindAlias = "CodeBehind")
```

Write the generated adapter functions for code-behind callbacks.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `lines` | `dynamic` | — | Output buffer for generated MiniLang declarations. |
| `wrappers` | `dynamic` | — | Wrappers for code-behind callbacks. |
| `behindAlias` | `dynamic` | <code>&#34;CodeBehind&#34;</code> | Generated import alias for the handler module. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2700)

<a id="function-function-ensuredir-function-ensuredir-path-tools-minigui-ml-1685454382"></a>
### ensureDir

```ml
function ensureDir(path)
```

Ensures dir is available to the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L916)

- [EventEntry](Type-evententry-1878163913.md) — struct
<a id="function-function-expandcomponents-function-expandcomponents-result-path-node-componentstack-tools-minigui-ml-2072548125"></a>
### expandComponents

```ml
function expandComponents(result, path, node, componentStack = [])
```

Expand a component recursively while tracking references to detect cycles.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Parsed document and accumulated diagnostics. |
| `path` | `dynamic` | — | File path for this operation. |
| `node` | `dynamic` | — | MSON node being expanded. |
| `componentStack` | `dynamic` | <code>&#91;&#93;</code> | Active expansion chain used to detect recursive components. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1442)

<a id="function-function-findfunctionarity-function-findfunctionarity-text-name-tools-minigui-ml-296480199"></a>
### findFunctionArity

```ml
function findFunctionArity(text, name)
```

Finds function arity used by the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `dynamic` | — | Text consumed by the operation. |
| `name` | `dynamic` | — | Name of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1708)

<a id="function-function-findmodernhandlerarity-function-findmodernhandlerarity-tokens-name-tools-minigui-ml-1670516050"></a>
### findModernHandlerArity

```ml
function findModernHandlerArity(tokens, name)
```

Count arguments of a top-level Modern handler with a function body.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tokens` | `dynamic` | — | Lexed Modern source tokens. |
| `name` | `dynamic` | — | Name to resolve. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1768)

<a id="function-function-generatecode-function-generatecode-result-outputpath-tools-minigui-ml-1604091608"></a>
### generateCode

```ml
function generateCode(result, outputPath)
```

Generates code for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `outputPath` | `dynamic` | — | Path associated with output. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2767)

<a id="function-function-generatecomponent-function-generatecomponent-result-name-outputpath-tools-minigui-ml-123145599"></a>
### generateComponent

```ml
function generateComponent(result, name, outputPath)
```

Write an importable control factory for the named component.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Parsed document and accumulated diagnostics. |
| `name` | `dynamic` | — | Name to resolve. |
| `outputPath` | `dynamic` | — | Destination for the generated MiniLang module. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2710)

<a id="function-function-generateeventbindings-function-generateeventbindings-body-events-tools-minigui-ml-1163074504"></a>
### generateEventBindings

```ml
function generateEventBindings(body, events)
```

Append event bindings and collect the handler wrappers they require.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `body` | `dynamic` | — | Output buffer for event binding statements. |
| `events` | `dynamic` | — | Event descriptors gathered from the view. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2665)

<a id="function-function-hasprop-function-hasprop-obj-name-tools-minigui-ml-1849741609"></a>
### hasProp

```ml
function hasProp(obj, name)
```

Returns whether prop is available.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `obj` | `dynamic` | — | obj value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L281)

<a id="function-function-hasvalue-function-hasvalue-v-tools-minigui-ml-496209791"></a>
### hasValue

```ml
function hasValue(v)
```

Returns whether value is available.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L261)

<a id="function-function-hexval-function-hexval-ch-tools-minigui-ml-1410832352"></a>
### hexVal

```ml
function hexVal(ch)
```

Performs the hexVal operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ch` | `dynamic` | — | ch value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L415)

<a id="constant-constant-host-compiler-const-host-compiler-minilangcompilerml-build-mlc-win64-exe-tools-minigui-ml-1300677306"></a>
### HOST_COMPILER

```ml
const HOST_COMPILER = "..\\MiniLangCompilerML\\build\\mlc_win64.exe"
```

Default compiler for a Windows host.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L69)

<a id="constant-constant-host-target-const-host-target-windows-x64-tools-minigui-ml-2074303410"></a>
### HOST_TARGET

```ml
const HOST_TARGET = "windows-x64"
```

Default target triple selected for this CLI build.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L67)

<a id="function-function-identok-function-identok-value-tools-minigui-ml-187081004"></a>
### identOk

```ml
function identOk(value)
```

Performs the identOk operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1114)

<a id="function-function-idseen-function-idseen-ids-id-tools-minigui-ml-1221354970"></a>
### idSeen

```ml
function idSeen(ids, id)
```

Performs the idSeen operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ids` | `dynamic` | — | ids value consumed by this operation. |
| `id` | `dynamic` | — | Stable identifier of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1646)

<a id="constant-constant-infinite-const-infinite-4294967295-tools-minigui-ml-1216919397"></a>
### INFINITE

```ml
const INFINITE = 4294967295
```

Infinite timeout value used while waiting for the compiler process.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L90)

<a id="function-function-intarrayliteral-function-intarrayliteral-result-path-node-name-tools-minigui-ml-44682596"></a>
### intArrayLiteral

```ml
function intArrayLiteral(result, path, node, name)
```

Performs the intArrayLiteral operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2133)

<a id="function-function-intpart-function-intpart-value-tools-minigui-ml-410095164"></a>
### intPart

```ml
function intPart(value)
```

Performs the intPart operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L309)

<a id="function-function-intprop-function-intprop-result-path-node-name-fallback-tools-minigui-ml-1005362488"></a>
### intProp

```ml
function intProp(result, path, node, name, fallback)
```

Performs the intProp operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2019)

<a id="function-function-iscontainercontrol-function-iscontainercontrol-typ-tools-minigui-ml-303566540"></a>
### isContainerControl

```ml
function isContainerControl(typ)
```

Returns whether container control satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `typ` | `dynamic` | — | typ value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1555)

<a id="function-function-iscontrol-function-iscontrol-typ-tools-minigui-ml-1570622166"></a>
### isControl

```ml
function isControl(typ)
```

Returns whether control satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `typ` | `dynamic` | — | typ value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1548)

<a id="function-function-isdigit-inline-function-isdigit-ch-tools-minigui-ml-2042969611"></a>
### isDigit

```ml
inline function isDigit(ch)
```

Returns whether digit satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ch` | `dynamic` | — | ch value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L366)

<a id="function-function-isidentchar-inline-function-isidentchar-ch-tools-minigui-ml-191393507"></a>
### isIdentChar

```ml
inline function isIdentChar(ch)
```

Returns whether ident char satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ch` | `dynamic` | — | ch value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L386)

<a id="function-function-isidentstart-inline-function-isidentstart-ch-tools-minigui-ml-1729391301"></a>
### isIdentStart

```ml
inline function isIdentStart(ch)
```

Returns whether ident start satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ch` | `dynamic` | — | ch value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L380)

<a id="function-function-islayout-function-islayout-typ-tools-minigui-ml-1837265796"></a>
### isLayout

```ml
function isLayout(typ)
```

Returns whether layout satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `typ` | `dynamic` | — | typ value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1561)

<a id="function-function-isletter-inline-function-isletter-ch-tools-minigui-ml-1421752045"></a>
### isLetter

```ml
inline function isLetter(ch)
```

Returns whether letter satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ch` | `dynamic` | — | ch value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L373)

<a id="function-function-isnull-function-isnull-v-tools-minigui-ml-261926343"></a>
### isNull

```ml
function isNull(v)
```

Returns whether null satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L336)

<a id="function-function-isrooted-function-isrooted-p-tools-minigui-ml-1820017"></a>
### isRooted

```ml
function isRooted(p)
```

Returns whether rooted satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L742)

<a id="function-function-isws-inline-function-isws-ch-tools-minigui-ml-1721750953"></a>
### isWs

```ml
inline function isWs(ch)
```

Returns whether ws satisfies the required condition.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ch` | `dynamic` | — | ch value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L392)

<a id="function-function-jarray-function-jarray-items-tools-minigui-ml-1237117185"></a>
### jArray

```ml
function jArray(items)
```

Performs the jArray operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `items` | `dynamic` | — | Items consumed or updated by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L230)

<a id="function-function-jbool-function-jbool-v-tools-minigui-ml-1513999911"></a>
### jBool

```ml
function jBool(v)
```

Performs the jBool operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L217)

<a id="function-function-jnull-function-jnull-tools-minigui-ml-2071308925"></a>
### jNull

```ml
function jNull()
```

Performs the jNull operation for the minigui module.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L199)

<a id="function-function-jnumber-function-jnumber-v-tools-minigui-ml-1998167665"></a>
### jNumber

```ml
function jNumber(v)
```

Performs the jNumber operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L211)

<a id="function-function-jobject-function-jobject-keys-values-tools-minigui-ml-835191647"></a>
### jObject

```ml
function jObject(keys, values)
```

Performs the jObject operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `keys` | `dynamic` | — | keys value consumed by this operation. |
| `values` | `dynamic` | — | values value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L224)

<a id="function-function-joinpath-function-joinpath-a-b-tools-minigui-ml-1892060280"></a>
### joinPath

```ml
function joinPath(a, b)
```

Joins path for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `a` | `dynamic` | — | a value consumed by this operation. |
| `b` | `dynamic` | — | b value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L812)

<a id="function-function-jsonparseerror-function-jsonparseerror-message-tools-minigui-ml-1780629814"></a>
### jsonParseError

```ml
function jsonParseError(message)
```

Performs the jsonParseError operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L242)

<a id="function-function-jsonparseok-function-jsonparseok-value-tools-minigui-ml-947883754"></a>
### jsonParseOk

```ml
function jsonParseOk(value)
```

Performs the jsonParseOk operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L236)

- [JsonParseResult](Type-jsonparseresult-342564927.md) — struct
<a id="function-function-jsonscalartostring-function-jsonscalartostring-v-tools-minigui-ml-754868791"></a>
### jsonScalarToString

```ml
function jsonScalarToString(v)
```

Performs the jsonScalarToString operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1200)

- [JsonValue](Type-jsonvalue-1775147072.md) — struct
<a id="function-function-jstring-function-jstring-v-tools-minigui-ml-633572521"></a>
### jString

```ml
function jString(v)
```

Performs the jString operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `v` | `dynamic` | — | v value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L205)

<a id="function-function-layoutint-function-layoutint-node-name-fallback-tools-minigui-ml-1807816104"></a>
### layoutInt

```ml
function layoutInt(node, name, fallback)
```

Performs the layoutInt operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2072)

<a id="function-function-listcontains-function-listcontains-values-value-tools-minigui-ml-1809151114"></a>
### listContains

```ml
function listContains(values, value)
```

Returns whether a growable list contains the supplied value.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `values` | `dynamic` | — | Growable list to inspect. |
| `value` | `dynamic` | — | Value to find. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1104)

<a id="function-function-loadgraph-function-loadgraph-result-path-includedirs-stack-tools-minigui-ml-1958220261"></a>
### loadGraph

```ml
function loadGraph(result, path, includeDirs, stack)
```

Loads graph for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `includeDirs` | `dynamic` | — | includeDirs value consumed by this operation. |
| `stack` | `dynamic` | — | stack value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1316)

<a id="function-function-main-function-main-args-tools-minigui-ml-1464915318"></a>
### main

```ml
function main(args)
```

Performs the main operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `args` | `dynamic` | — | Command-line or caller-supplied arguments. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2917)

<a id="constant-constant-max-mson-bytes-const-max-mson-bytes-16777216-tools-minigui-ml-1688875265"></a>
### MAX_MSON_BYTES

```ml
const MAX_MSON_BYTES = 16777216
```

Maximum accepted UTF-8 document size in bytes.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L84)

<a id="constant-constant-max-mson-depth-const-max-mson-depth-128-tools-minigui-ml-728260393"></a>
### MAX_MSON_DEPTH

```ml
const MAX_MSON_DEPTH = 128
```

Maximum JSON container nesting accepted by the MSON parser.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L86)

<a id="constant-constant-max-mson-documents-const-max-mson-documents-4096-tools-minigui-ml-1697145171"></a>
### MAX_MSON_DOCUMENTS

```ml
const MAX_MSON_DOCUMENTS = 4096
```

Maximum number of distinct files in one MSON import graph.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L88)

<a id="constant-constant-max-windows-path-chars-const-max-windows-path-chars-32768-tools-minigui-ml-113210618"></a>
### MAX_WINDOWS_PATH_CHARS

```ml
const MAX_WINDOWS_PATH_CHARS = 32768
```

Maximum UTF-16 path capacity used for executable resolution.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L92)

<a id="function-function-miniguitypename-function-miniguitypename-ns-tools-minigui-ml-542183962"></a>
### miniGuiTypeName

```ml
function miniGuiTypeName(ns)
```

Performs the miniGuiTypeName operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ns` | `dynamic` | — | ns value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1164)

<a id="function-function-miniident-function-miniident-value-tools-minigui-ml-1758439038"></a>
### miniIdent

```ml
function miniIdent(value)
```

Performs the miniIdent operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1128)

<a id="function-function-mlstring-function-mlstring-value-tools-minigui-ml-1647320920"></a>
### mlString

```ml
function mlString(value)
```

Performs the mlString operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1179)

<a id="function-function-modernhandlersignature-function-modernhandlersignature-tokens-pos-tools-minigui-ml-1371384577"></a>
### modernHandlerSignature

```ml
function modernHandlerSignature(tokens, pos)
```

Read a Modern parameter list while skipping nested default expressions.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `tokens` | `dynamic` | — | Lexed Modern source tokens. |
| `pos` | `dynamic` | — | Starting token index. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1794)

<a id="function-function-modernhandlertokens-function-modernhandlertokens-text-tools-minigui-ml-1589224590"></a>
### modernHandlerTokens

```ml
function modernHandlerTokens(text)
```

Tokenize Modern source for event signature checks.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `dynamic` | — | Source text or initial control label. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1722)

<a id="function-function-newresult-function-newresult-tools-minigui-ml-831753929"></a>
### newResult

```ml
function newResult()
```

Creates result for the minigui module.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L247)

<a id="function-function-normalizepath-function-normalizepath-p-tools-minigui-ml-264733573"></a>
### normalizePath

```ml
function normalizePath(p)
```

Normalizes path for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L830)

<a id="function-function-opt-function-opt-opts-name-tools-minigui-ml-1308232944"></a>
### opt

```ml
function opt(opts, name)
```

Performs the opt operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `opts` | `dynamic` | — | opts value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2859)

<a id="function-function-ord-inline-function-ord-ch-tools-minigui-ml-2135024287"></a>
### ord

```ml
inline function ord(ch)
```

Performs the ord operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `ch` | `dynamic` | — | ch value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L359)

<a id="function-function-parsearray-function-parsearray-p-depth-tools-minigui-ml-1285011962"></a>
### parseArray

```ml
function parseArray(p, depth)
```

Parses array for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | Parser state consumed by this operation. |
| `depth` | `dynamic` | — | Current JSON container nesting depth. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L667)

<a id="function-function-parsejson-function-parsejson-text-tools-minigui-ml-1607346182"></a>
### parseJson

```ml
function parseJson(text)
```

Parses json for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `dynamic` | — | Text consumed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L695)

<a id="function-function-parsejsonstring-function-parsejsonstring-p-tools-minigui-ml-1528965317"></a>
### parseJsonString

```ml
function parseJsonString(p)
```

Parses json string for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L436)

<a id="function-function-parsenumber-function-parsenumber-p-tools-minigui-ml-1693595001"></a>
### parseNumber

```ml
function parseNumber(p)
```

Parses number for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L525)

<a id="function-function-parseobject-function-parseobject-p-depth-tools-minigui-ml-900807734"></a>
### parseObject

```ml
function parseObject(p, depth)
```

Parses object for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | Parser state consumed by this operation. |
| `depth` | `dynamic` | — | Current JSON container nesting depth. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L623)

<a id="function-function-parseoptions-function-parseoptions-args-start-tools-minigui-ml-1906956410"></a>
### parseOptions

```ml
function parseOptions(args, start)
```

Parses options for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `args` | `dynamic` | — | Command-line or caller-supplied arguments. |
| `start` | `dynamic` | — | start value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2823)

- [Parser](Type-parser-895089114.md) — struct
<a id="function-function-parsererror-function-parsererror-p-message-tools-minigui-ml-2136624246"></a>
### parserError

```ml
function parserError(p, message)
```

Performs the parserError operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |
| `message` | `dynamic` | — | Human-readable message associated with the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L407)

<a id="function-function-parsevalue-function-parsevalue-p-depth-tools-minigui-ml-1072134"></a>
### parseValue

```ml
function parseValue(p, depth)
```

Parses value for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | Parser state consumed by this operation. |
| `depth` | `dynamic` | — | Current JSON container nesting depth. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L591)

<a id="function-function-pathslash-function-pathslash-p-tools-minigui-ml-253320005"></a>
### pathSlash

```ml
function pathSlash(p)
```

Performs the pathSlash operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L708)

<a id="function-function-pathunslash-function-pathunslash-p-tools-minigui-ml-1813826991"></a>
### pathUnslash

```ml
function pathUnslash(p)
```

Performs the pathUnslash operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L718)

<a id="function-function-prop-function-prop-obj-name-tools-minigui-ml-1706235939"></a>
### prop

```ml
function prop(obj, name)
```

Performs the prop operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `obj` | `dynamic` | — | obj value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L268)

<a id="function-function-quoteprocessargument-function-quoteprocessargument-value-tools-minigui-ml-1320489556"></a>
### quoteProcessArgument

```ml
function quoteProcessArgument(value)
```

Quotes one argument according to the Windows CRT command-line rules. CreateProcessW receives a command-line string, so quotes and the backslashes preceding them must be encoded exactly.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `value` | `dynamic` | — | Argument value to quote. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L943)

<a id="function-function-readhandle-inline-function-readhandle-data-offset-tools-minigui-ml-1826800037"></a>
### readHandle

```ml
inline function readHandle(data, offset)
```

Reads a native 64-bit handle from a PROCESS_INFORMATION buffer.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `data` | `dynamic` | — | Byte buffer to inspect. |
| `offset` | `dynamic` | — | Zero-based byte offset. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L985)

<a id="function-function-readmson-function-readmson-result-path-tools-minigui-ml-1878109801"></a>
### readMson

```ml
function readMson(result, path)
```

Reads mson for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1234)

<a id="function-function-readu32-inline-function-readu32-data-offset-tools-minigui-ml-1298041247"></a>
### readU32

```ml
inline function readU32(data, offset)
```

Reads an unsigned little-endian 32-bit value.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `data` | `dynamic` | — | Byte buffer to inspect. |
| `offset` | `dynamic` | — | Zero-based byte offset. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L978)

<a id="function-function-relativepath-function-relativepath-fromdir-topath-tools-minigui-ml-163985424"></a>
### relativePath

```ml
function relativePath(fromDir, toPath)
```

Performs the relativePath operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `fromDir` | `dynamic` | — | fromDir value consumed by this operation. |
| `toPath` | `dynamic` | — | Path associated with to. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L892)

<a id="function-function-resolveexecutable-function-resolveexecutable-name-tools-minigui-ml-1443494832"></a>
### resolveExecutable

```ml
function resolveExecutable(name)
```

Resolves a named executable without invoking a command shell.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `name` | `dynamic` | — | Executable name, including its extension. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1048)

<a id="function-function-resolvemsonpath-function-resolvemsonpath-importpath-basedir-includedirs-tools-minigui-ml-1322876553"></a>
### resolveMsonPath

```ml
function resolveMsonPath(importPath, baseDir, includeDirs)
```

Resolves mson path for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `importPath` | `dynamic` | — | Path associated with import. |
| `baseDir` | `dynamic` | — | baseDir value consumed by this operation. |
| `includeDirs` | `dynamic` | — | includeDirs value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1252)

<a id="function-function-resolvepythoninterpreter-function-resolvepythoninterpreter-tools-minigui-ml-1673945279"></a>
### resolvePythonInterpreter

```ml
function resolvePythonInterpreter()
```

Resolves the preferred Python interpreter for the Python MiniLang compiler.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1072)

<a id="function-function-resourcevalue-function-resourcevalue-result-path-value-tools-minigui-ml-1226194412"></a>
### resourceValue

```ml
function resourceValue(result, path, value)
```

Performs the resourceValue operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1214)

- [Result](Type-result-1347088452.md) — struct
<a id="function-function-runcompiler-function-runcompiler-compiler-generated-outexe-librarydir-target-tools-minigui-ml-929809828"></a>
### runCompiler

```ml
function runCompiler(compiler, generated, outExe, libraryDir, target)
```

Runs the selected MiniLang compiler without involving a command shell.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `compiler` | `dynamic` | — | compiler value consumed by this operation. |
| `generated` | `dynamic` | — | generated value consumed by this operation. |
| `outExe` | `dynamic` | — | outExe value consumed by this operation. |
| `libraryDir` | `dynamic` | — | libraryDir value consumed by this operation. |
| `target` | `dynamic` | — | Target executable platform, windows-x64, linux-x64 or minux-x64. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2881)

<a id="function-function-runprocess-function-runprocess-executable-args-tools-minigui-ml-483406938"></a>
### runProcess

```ml
function runProcess(executable, args)
```

Runs a child process directly and returns its exit code.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `executable` | `dynamic` | — | Executable passed to CreateProcessW. |
| `args` | `dynamic` | — | Exact argv values supplied to the child process. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L996)

<a id="function-function-setprop-function-setprop-obj-name-value-tools-minigui-ml-1048961806"></a>
### setProp

```ml
function setProp(obj, name, value)
```

Updates prop maintained by the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `obj` | `dynamic` | — | obj value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |
| `value` | `dynamic` | — | Value consumed or transformed by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1404)

<a id="function-function-skipws-function-skipws-p-tools-minigui-ml-988267521"></a>
### skipWs

```ml
function skipWs(p)
```

Performs the skipWs operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L398)

<a id="function-function-splitpathparts-function-splitpathparts-p-tools-minigui-ml-1541148269"></a>
### splitPathParts

```ml
function splitPathParts(p)
```

Splits path parts for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L879)

<a id="function-function-stackhas-function-stackhas-stack-path-tools-minigui-ml-22166058"></a>
### stackHas

```ml
function stackHas(stack, path)
```

Performs the stackHas operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `stack` | `dynamic` | — | stack value consumed by this operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1273)

<a id="function-function-stackslotwidth-function-stackslotwidth-result-path-node-fallback-tools-minigui-ml-597787999"></a>
### stackSlotWidth

```ml
function stackSlotWidth(result, path, node, fallback)
```

Performs the stackSlotWidth operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2064)

<a id="function-function-startsat-function-startsat-text-pos-needle-tools-minigui-ml-253439729"></a>
### startsAt

```ml
function startsAt(text, pos, needle)
```

Performs the startsAt operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `text` | `dynamic` | — | Text consumed by the operation. |
| `pos` | `dynamic` | — | pos value consumed by this operation. |
| `needle` | `dynamic` | — | needle value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L583)

<a id="function-function-stringarrayliteral-function-stringarrayliteral-result-path-node-name-tools-minigui-ml-306204374"></a>
### stringArrayLiteral

```ml
function stringArrayLiteral(result, path, node, name)
```

Performs the stringArrayLiteral operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2117)

<a id="function-function-stringprop-function-stringprop-result-path-node-name-fallback-tools-minigui-ml-160719356"></a>
### stringProp

```ml
function stringProp(result, path, node, name, fallback)
```

Performs the stringProp operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |
| `fallback` | `dynamic` | — | Value returned when no explicit result is available. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2106)

<a id="function-function-tablearrayliteral-function-tablearrayliteral-result-path-node-name-tools-minigui-ml-936250814"></a>
### tableArrayLiteral

```ml
function tableArrayLiteral(result, path, node, name)
```

Performs the tableArrayLiteral operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2198)

<a id="function-function-testcontrolproperties-function-testcontrolproperties-result-path-typ-properties-tools-minigui-ml-101126771"></a>
### testControlProperties

```ml
function testControlProperties(result, path, typ, properties)
```

Performs the testControlProperties operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `typ` | `dynamic` | — | typ value consumed by this operation. |
| `properties` | `dynamic` | — | properties value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1570)

<a id="function-function-testlayoutnode-function-testlayoutnode-result-path-node-ids-tools-minigui-ml-783250001"></a>
### testLayoutNode

```ml
function testLayoutNode(result, path, node, ids)
```

Performs the testLayoutNode operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `ids` | `dynamic` | — | ids value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1655)

<a id="function-function-testpropertynames-function-testpropertynames-result-path-obj-allowed-context-tools-minigui-ml-1413846259"></a>
### testPropertyNames

```ml
function testPropertyNames(result, path, obj, allowed, context)
```

Performs the testPropertyNames operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `obj` | `dynamic` | — | obj value consumed by this operation. |
| `allowed` | `dynamic` | — | allowed value consumed by this operation. |
| `context` | `dynamic` | — | Context that carries state for the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1485)

<a id="function-function-treearrayliteral-function-treearrayliteral-result-path-node-name-tools-minigui-ml-113288346"></a>
### treeArrayLiteral

```ml
function treeArrayLiteral(result, path, node, name)
```

Performs the treeArrayLiteral operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `node` | `dynamic` | — | node value consumed by this operation. |
| `name` | `dynamic` | — | Name of the affected item. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2181)

<a id="function-function-trimdotslash-function-trimdotslash-p-tools-minigui-ml-1643536593"></a>
### trimDotSlash

```ml
function trimDotSlash(p)
```

Performs the trimDotSlash operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `p` | `dynamic` | — | p value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L724)

<a id="function-function-upperfirst-function-upperfirst-s0-tools-minigui-ml-509576888"></a>
### upperFirst

```ml
function upperFirst(s0)
```

Performs the upperFirst operation for the minigui module.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `s0` | `dynamic` | — | s0 value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1149)

<a id="function-function-usage-function-usage-tools-minigui-ml-654463161"></a>
### usage

```ml
function usage()
```

Performs the usage operation for the minigui module.


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2867)

<a id="function-function-validatecodebehind-function-validatecodebehind-result-path-cb-required-tools-minigui-ml-1553085893"></a>
### validateCodeBehind

```ml
function validateCodeBehind(result, path, cb, required)
```

Resolve a handler module and check each event signature.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Parsed document and accumulated diagnostics. |
| `path` | `dynamic` | — | File path for this operation. |
| `cb` | `dynamic` | — | Resolved code-behind file. |
| `required` | `dynamic` | — | Required event handler signatures. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1823)

<a id="function-function-validatecomponent-function-validatecomponent-path-includedirs-name-codebehindoverride-tools-minigui-ml-1137024120"></a>
### validateComponent

```ml
function validateComponent(path, includeDirs, name, codeBehindOverride)
```

Validate a named component as an embeddable control factory.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `dynamic` | — | File path for this operation. |
| `includeDirs` | `dynamic` | — | Additional import search directories. |
| `name` | `dynamic` | — | Name to resolve. |
| `codeBehindOverride` | `dynamic` | — | Explicit source file overriding the MSON declaration. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1864)

<a id="function-function-validatemson-function-validatemson-path-includedirs-codebehindoverride-tools-minigui-ml-115174509"></a>
### validateMson

```ml
function validateMson(path, includeDirs, codeBehindOverride)
```

Validates mson for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `path` | `dynamic` | — | Path of the file or directory used by the operation. |
| `includeDirs` | `dynamic` | — | includeDirs value consumed by this operation. |
| `codeBehindOverride` | `dynamic` | — | codeBehindOverride value consumed by this operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L1916)

- [WindowEntry](Type-windowentry-778171323.md) — struct
<a id="function-function-writevalidation-function-writevalidation-result-tools-minigui-ml-1716886486"></a>
### writeValidation

```ml
function writeValidation(result)
```

Writes validation for the minigui workflow.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `result` | `dynamic` | — | Result object populated or inspected by the operation. |


[View source](https://github.com/MiniLangProject/MiniGui/blob/main/tools/minigui.ml#L2905)
