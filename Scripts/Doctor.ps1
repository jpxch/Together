[CmdletBinding()]
param()

$ErrorActionPreference = "Stop"

$repositoryRoot = Split-Path -Parent $PSScriptRoot

function Write-Section
{
    param([string]$Title)

    Write-Host ""
    Write-Host "===== $Title =====" -ForegroundColor Cyan
}

function Show-Tool
{
    param(
        [string]$Name,
        [string[]]$Arguments = @("--version")
    )

    $command = Get-Command $Name -ErrorAction SilentlyContinue

    if (-not $command)
    {
        Write-Host "$Name : Not available" -ForegroundColor Yellow
        return
    }

    Write-Host "$Name : $($command.Source)"

    & $Name @Arguments

    if ($LASTEXITCODE -ne 0)
    {
        Write-Host "Version command returned exit code $LASTEXITCODE" `
            -ForegroundColor Yellow
    }
}

Push-Location $repositoryRoot

try
{
    Write-Section "PROJECT"

    Write-Host "Repository: $repositoryRoot"
    Write-Host "PowerShell: $($PSVersionTable.PSVersion)"
    Write-Host "Operating system: $([Environment]::OSVersion)"

    Write-Section "MISE"

    Show-Tool "mise"
    mise ls

    Write-Section "NATIVE TOOLCHAIN"

    . "$PSScriptRoot/Enter-DevelopmentShell.ps1"

    Write-Host "Host architecture: $env:VSCMD_ARG_HOST_ARCH"
    Write-Host "Target architecture: $env:VSCMD_ARG_TGT_ARCH"
    Write-Host "MSVC installation: $env:VCToolsInstallDir"
    Write-Host "Windows SDK: $env:WindowsSdkDir"

    $compiler = Get-Command cl.exe -ErrorAction Stop
    $compilerVersion = (Get-Item $compiler.Source).VersionInfo

    Write-Host "Compiler: $($compiler.Source)"
    Write-Host "Compiler version: $($compilerVersion.ProductVersion)"
    Write-Host "Compiler file version: $($compilerVersion.FileVersion)"

    Write-Section "MANAGED BUILD TOOLS"

    mise which cmake
    mise exec -- cmake --version

    mise which ninja
    mise exec -- ninja --version

    mise which ctest
    mise exec -- ctest --version

    Write-Section "LLVM"

    Show-Tool "clang"
    Show-Tool "clang-cl"
    Show-Tool "clang-format"
    Show-Tool "clang-tidy"

    Write-Section "VCPKG"

    if ($env:VCPKG_ROOT)
    {
        Write-Host "VCPKG_ROOT: $env:VCPKG_ROOT"

        $vcpkg = Join-Path $env:VCPKG_ROOT "vcpkg.exe"

        if (Test-Path $vcpkg)
        {
            & $vcpkg version
            git -C $env:VCPKG_ROOT rev-parse HEAD
        }
        else
        {
            Write-Host "vcpkg executable was not found." `
                -ForegroundColor Yellow
        }
    }
    else
    {
        Write-Host "VCPKG_ROOT is not configured." `
            -ForegroundColor Yellow
    }

    Write-Section "GIT"

    git --version
    git status --short
    git log -3 --oneline

    Write-Section "CMAKE PRESETS"

    mise exec -- cmake --list-presets
}
finally
{
    Pop-Location
}
