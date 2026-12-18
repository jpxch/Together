[CmdletBinding()]
param()

$ErrorActionPreference = "Stop"

$repositoryRoot = Split-Path -Parent $PSScriptRoot

$vswhere = Join-Path "${env:ProgramFiles(x86)}" `
    "Microsoft Visual Studio\Installer\vswhere.exe"

if (-not (Test-Path $vswhere))
{
    throw "Visual Studio discovery utility was not found."
}

$installationPath = & $vswhere `
    -latest `
    -products '*' `
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
    -property installationPath

if ($LASTEXITCODE -ne 0 -or -not $installationPath)
{
    throw "No compatible Visual Studio installation was found."
}

$developerShell = Join-Path $installationPath `
    "Common7\Tools\Launch-VsDevShell.ps1"

if (-not (Test-Path $developerShell))
{
    throw "Visual Studio developer shell was not found."
}

$environmentReady = (
    $env:VSCMD_ARG_HOST_ARCH -eq "x64" -and
    $env:VSCMD_ARG_TGT_ARCH -eq "x64" -and
    (Get-Command cl.exe -ErrorAction SilentlyContinue)
)

if (-not $environmentReady)
{
    & $developerShell `
        -Arch amd64 `
        -HostArch amd64 `
        -SkipAutomaticLocation
}

if ($env:VSCMD_ARG_HOST_ARCH -ne "x64")
{
    throw "The compiler host architecture must be x64."
}

if ($env:VSCMD_ARG_TGT_ARCH -ne "x64")
{
    throw "The compiler target architecture must be x64."
}

$invalidLibraryPaths = @(
    $env:LIB -split ';' |
        Where-Object { $_ -match '\\x86\\?$' }
)

if ($invalidLibraryPaths.Count -gt 0)
{
    throw "The development environment contains x86 library paths. Start a clean PowerShell session."
}

$requiredTools = @(
    "git",
    "mise",
    "cl.exe",
    "link.exe"
)

foreach ($tool in $requiredTools)
{
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue))
    {
        throw "Required development tool was not found: $tool"
    }
}

Set-Location $repositoryRoot

Write-Host "Together native development environment ready." `
    -ForegroundColor Green
