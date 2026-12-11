[CmdletBinding()]
param(
    [string]$Compiler = $env:MLC,
    [string]$StandardLibrary = $env:MINILANG_STD,
    [switch]$BuildOnly,
    [switch]$DesktopServices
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
    foreach ($Suite in @("input_unicode", "layout_commands", "recording_contract", "clipboard_contract", "composition", "dock_interaction")) {
        $Output = Join-Path $OutputDirectory "$Suite.exe"
        & $Compiler "tests/presentation/$Suite.ml2" $Output --target windows-x64 -DMINIGUI_SYSTEM_ONLY=1 -I $StandardLibrary -I $Root *> (Join-Path $OutputDirectory "$Suite.windows.build.log")
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed for $Suite. See tests/tmp/presentation/." }
        if (!$BuildOnly) {
            if ($Suite -eq "recording_contract") { & $Output (Join-Path $OutputDirectory "recording.svg") }
            else { & $Output }
            if ($LASTEXITCODE -ne 0) { throw "Runtime checks failed for $Suite." }
        }
        Write-Host "Checked $Suite (build only: $BuildOnly)"
    }
    if ($DesktopServices) {
        $Output = Join-Path $OutputDirectory "desktop_windows.exe"
        & $Compiler "tests/presentation/desktop_windows.ml2" $Output --target windows-x64 -I $StandardLibrary -I $Root *> (Join-Path $OutputDirectory "desktop_windows.build.log")
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed for desktop_windows." }
        if (!$BuildOnly) {
            foreach ($Backend in @("minigui_extra.dll", "minigui_desktop.dll")) {
                Copy-Item -LiteralPath (Join-Path $Root "build/native/windows-x64/$Backend") -Destination $OutputDirectory
            }
            $Result = & $Output
            if ($LASTEXITCODE -ne 0 -or !($Result -contains "MiniGui Windows desktop services passed")) {
                throw "Windows desktop integration smoke test failed: $Result"
            }
            Write-Host $Result
        }
    }
} finally { Pop-Location }
