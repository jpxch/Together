[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [ValidateSet(
        "windows-debug",
        "windows-release",
        "windows-clang-debug",
        "windows-benchmark"
    )]
    [string]$Preset,

    [switch]$Test,
    [switch]$Clean
)

$ErrorActionPreference = "Stop"

$repositoryRoot = Split-Path -Parent $PSScriptRoot

function Invoke-NativeCommand
{
    param(
        [string]$Command,
        [string[]]$Arguments
    )

    Write-Host ""
    Write-Host "> $Command $($Arguments -join ' ')" -ForegroundColor Cyan

    & $Command @Arguments

    if ($LASTEXITCODE -ne 0)
    {
        throw "$Command failed with exit code $LASTEXITCODE."
    }
}

Push-Location $repositoryRoot

try
{
    . "$PSScriptRoot/Enter-DevelopmentShell.ps1"

    $buildDirectory = Join-Path $repositoryRoot "build/$Preset"

    if ($Clean -and (Test-Path $buildDirectory))
    {
        Write-Host "Removing build directory: $buildDirectory"
        Remove-Item -LiteralPath $buildDirectory -Recurse -Force
    }

    $ninja = & mise which ninja

    if ($LASTEXITCODE -ne 0 -or -not $ninja)
    {
        throw "Unable to resolve the mise-managed Ninja executable."
    }

    Invoke-NativeCommand "mise" @(
        "exec",
        "--",
        "cmake",
        "--preset",
        $Preset,
        "-DCMAKE_MAKE_PROGRAM:FILEPATH=$ninja"
    )

    Invoke-NativeCommand "mise" @(
        "exec",
        "--",
        "cmake",
        "--build",
        "--preset",
        $Preset
    )

    if ($Test)
    {
        Invoke-NativeCommand "mise" @(
            "exec",
            "--",
            "ctest",
            "--preset",
            $Preset,
            "--output-on-failure",
            "--no-tests=error"
        )
    }

    Write-Host ""
    Write-Host "$Preset completed successfully." -ForegroundColor Green
}
finally
{
    Pop-Location
}
