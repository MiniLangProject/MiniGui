[CmdletBinding()]
param(
    [string]$Compiler = $env:MLC,
    [string]$StandardLibrary = $env:MINILANG_STD
)
Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"
$Root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot "../.."))
if ([string]::IsNullOrWhiteSpace($Compiler)) { $Compiler = Join-Path $Root "../MiniLangCompilerML/build/mlc_win64.exe" }
if ([string]::IsNullOrWhiteSpace($StandardLibrary)) { $StandardLibrary = Join-Path $Root "../MiniLangCompilerML" }
$Compiler = [IO.Path]::GetFullPath($Compiler)
$StandardLibrary = [IO.Path]::GetFullPath($StandardLibrary)
if (!(Test-Path -LiteralPath $Compiler -PathType Leaf) -or !(Test-Path -LiteralPath (Join-Path $StandardLibrary "std") -PathType Container)) {
    throw "Set Compiler/MLC to a native MiniLang 1.3.21+ compiler and StandardLibrary/MINILANG_STD to the directory containing std/."
}
$OutputDirectory = Join-Path $PSScriptRoot "build"
New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null
$Output = Join-Path $OutputDirectory "presentation-surface.exe"
Push-Location $Root
try {
    & $Compiler "examples/presentation-surface/main.ml2" $Output --target windows-x64 --subsystem windows -DMINIGUI_SYSTEM_ONLY=1 -I $StandardLibrary -I $Root *> (Join-Path $OutputDirectory "windows-x64.log")
    if ($LASTEXITCODE -ne 0) { throw "MiniLang compilation failed. See examples/presentation-surface/build/windows-x64.log." }
} finally { Pop-Location }
Write-Host "Built $Output"
