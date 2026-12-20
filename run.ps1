param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Debug"
)

$ErrorActionPreference = "Stop"
$repository = $PSScriptRoot
$executable = Join-Path $repository "x64\$Configuration\Project1.exe"

if (-not (Test-Path $executable)) {
    & (Join-Path $repository "build.ps1") -Configuration $Configuration -Platform x64
}

Set-Location (Join-Path $repository "Project1")
& $executable
