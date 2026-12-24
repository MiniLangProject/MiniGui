[CmdletBinding()]
param(
    [string]$Compiler = $env:MLC,
    [string]$StandardLibrary = $env:MINILANG_STD,
    [switch]$BuildOnly,
    [switch]$DesktopServices,
    [switch]$NativeViewHost,
    [switch]$NativeRichTextVisual,
    [switch]$NativeCodeEditor,
    [switch]$NativeActionBars
)
Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"
$Root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot "../.."))
if ([string]::IsNullOrWhiteSpace($Compiler)) { $Compiler = Join-Path $Root "../MiniLangCompilerML/build/mlc_win64.exe" }
if ([string]::IsNullOrWhiteSpace($StandardLibrary)) { $StandardLibrary = Join-Path $Root "../MiniLangCompilerML" }
$Compiler = [IO.Path]::GetFullPath($Compiler)
$StandardLibrary = [IO.Path]::GetFullPath($StandardLibrary)
if (!(Test-Path -LiteralPath $Compiler -PathType Leaf) -or !(Test-Path -LiteralPath (Join-Path $StandardLibrary "std") -PathType Container)) {
    throw "Set Compiler/MLC and StandardLibrary/MINILANG_STD to the native MiniLang toolchain."
}
$OutputDirectory = Join-Path $Root "tests/tmp/presentation"
New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null
Push-Location $Root
try {
    foreach ($Suite in @("counters_contract", "thread_snapshot_contract", "history_contract", "chart_gallery", "chart_windows", "input_unicode", "layout_commands", "recording_contract", "clipboard_contract", "composition", "dock_interaction")) {
        $Output = Join-Path $OutputDirectory "$Suite.exe"
        $CompilerCommand = $Compiler
        $Arguments = @("tests/presentation/$Suite.ml2", $Output, "--target", "windows-x64", "-DMINIGUI_SYSTEM_ONLY=1", "-I", $StandardLibrary, "-I", $Root)
        if ($Compiler.EndsWith('.py')) { $CompilerCommand = "python"; $Arguments = @($Compiler) + $Arguments }
        & $CompilerCommand @Arguments *> (Join-Path $OutputDirectory "$Suite.windows.build.log")
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed for $Suite. See tests/tmp/presentation/." }
        if (!$BuildOnly) {
            if ($Suite -eq "recording_contract") { & $Output (Join-Path $OutputDirectory "recording.svg") }
            elseif ($Suite -eq "chart_gallery") { & $Output (Join-Path $OutputDirectory "charts.svg") }
            else { & $Output }
            if ($LASTEXITCODE -ne 0) { throw "Runtime checks failed for $Suite." }
        }
        Write-Host "Checked $Suite (build only: $BuildOnly)"
    }
    if ($DesktopServices) {
        $Output = Join-Path $OutputDirectory "desktop_windows.exe"
        & $Compiler "tests/presentation/desktop_windows.ml2" $Output --target windows-x64 -I $StandardLibrary -I $Root *> (Join-Path $OutputDirectory "desktop_windows.build.log")
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed for desktop_windows." }
        $AutomationOutput = Join-Path $OutputDirectory "automation_surface_smoke.exe"
        & $Compiler "tests/presentation/automation_surface_smoke.ml2" $AutomationOutput --target windows-x64 -DMINIGUI_SYSTEM_ONLY=1 -I $StandardLibrary -I $Root *> (Join-Path $OutputDirectory "automation_surface_smoke.build.log")
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed for automation_surface_smoke." }
        $RichTextOutput = Join-Path $OutputDirectory "rich_text_roundtrip.exe"
        & $Compiler "tests/presentation/rich_text_roundtrip.ml2" $RichTextOutput --target windows-x64 -I $StandardLibrary -I $Root *> (Join-Path $OutputDirectory "rich_text_roundtrip.build.log")
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed for rich_text_roundtrip." }
        if (!$BuildOnly) {
            foreach ($Backend in @("minigui_extra.dll", "minigui_desktop.dll")) {
                Copy-Item -LiteralPath (Join-Path $Root "build/native/windows-x64/$Backend") -Destination $OutputDirectory
            }
            $Result = & $Output
            if ($LASTEXITCODE -ne 0 -or !($Result -contains "MiniGui Windows desktop services passed")) {
                throw "Windows desktop integration smoke test failed: $Result"
            }
            Write-Host $Result
            $Result = & $AutomationOutput
            if ($LASTEXITCODE -ne 0 -or !($Result -contains "Accessibility ready")) {
                throw "Windows portable accessibility smoke test failed: $Result"
            }
            Write-Host $Result
            $Result = & $RichTextOutput (Join-Path $OutputDirectory "rich-text-roundtrip.rtf")
            if ($LASTEXITCODE -ne 0 -or !($Result -contains "MiniGui native RTF round-trip passed")) {
                throw "Windows native RTF round-trip test failed: $Result"
            }
            Write-Host $Result
        }
    }
    if ($NativeViewHost) {
        $Output = Join-Path $OutputDirectory "native_view_host_smoke.exe"
        & $Compiler "tests/presentation/native_view_host_smoke.ml2" $Output --target windows-x64 -DMINIGUI_SYSTEM_ONLY=1 -I $StandardLibrary -I $Root *> (Join-Path $OutputDirectory "native_view_host_smoke.build.log")
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed for native_view_host_smoke." }
        if (!$BuildOnly) {
            & python "tests/presentation/native_view_host_smoke.py" $Output
            if ($LASTEXITCODE -ne 0) { throw "Native view host integration failed." }
        }
    }
    if ($NativeActionBars) {
        $Output = Join-Path $OutputDirectory "action_bar_smoke.exe"
        & $Compiler "tests/presentation/action_bar_smoke.ml2" $Output --target windows-x64 -DMINIGUI_SYSTEM_ONLY=1 -I $StandardLibrary -I $Root *> (Join-Path $OutputDirectory "action_bar_smoke.build.log")
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed for action_bar_smoke." }
        if (!$BuildOnly) {
            & python "tests/presentation/action_bar_smoke.py" $Output
            if ($LASTEXITCODE -ne 0) { throw "Native action bar integration failed." }
        }
    }
    $EditorSuites = @()
    if ($NativeRichTextVisual) { $EditorSuites += "rich_text_list_smoke" }
    if ($NativeCodeEditor) { $EditorSuites += @("code_editor_indent", "code_editor_gutter", "code_editor_json", "code_editor_languages") }
    foreach ($Suite in $EditorSuites) {
        $Output = Join-Path $OutputDirectory "$Suite.exe"
        & $Compiler "tests/presentation/$Suite.ml2" $Output --target windows-x64 -I $StandardLibrary -I $Root *> (Join-Path $OutputDirectory "$Suite.build.log")
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed for $Suite." }
        if (!$BuildOnly) {
            foreach ($Backend in @("minigui_extra.dll", "minigui_desktop.dll")) {
                Copy-Item -LiteralPath (Join-Path $Root "build/native/windows-x64/$Backend") -Destination $OutputDirectory
            }
            & python "tests/presentation/$Suite.py" $Output
            if ($LASTEXITCODE -ne 0) { throw "Native test failed for $Suite." }
        }
    }
} finally { Pop-Location }
