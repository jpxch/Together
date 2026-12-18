[CmdletBinding()]
param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Debug",

    [switch]$ConfigureOnly,

    [switch]$Test,

    [switch]$Clean,

    [string]$Target
)

$ErrorActionPreference = "Stop"

$repositoryRoot = Split-Path -Parent $PSScriptRoot
$preset = "windows-$($Configuration.ToLowerInvariant())"
$buildDirectory = Join-Path $repositoryRoot "build/$preset"

function Invoke-CheckedCommand
{
    param(
        [Parameter(Mandatory)]
        [string]$Executable,

        [Parameter(Mandatory)]
        [string[]]$Arguments
    )

    Write-Host ""
    Write-Host "> $Executable $($Arguments -join ' ')" `
        -ForegroundColor Cyan

    & $Executable @Arguments

    if ($LASTEXITCODE -ne 0)
    {
        throw "Command failed with exit code ${LASTEXITCODE}: $Executable"
    }
}

Push-Location $repositoryRoot

try
{
    . "$PSScriptRoot/Enter-DevelopmentShell.ps1"

    if ($Clean -and (Test-Path $buildDirectory))
    {
        Write-Host "Removing build directory: $buildDirectory" `
            -ForegroundColor Yellow

        Remove-Item $buildDirectory -Recurse -Force
    }

    $ninjaPath = & mise which ninja

    if ($LASTEXITCODE -ne 0 -or -not $ninjaPath)
    {
        throw "Unable to resolve the mise-managed Ninja executable."
    }

    Invoke-CheckedCommand "mise" @(
        "exec",
        "--",
        "cmake",
        "--preset",
        $preset,
        "-DCMAKE_MAKE_PROGRAM:FILEPATH=$ninjaPath"
    )

    if ($ConfigureOnly)
    {
        return
    }

    $buildArguments = @(
        "exec",
        "--",
        "cmake",
        "--build",
        "--preset",
        $preset
    )

    if ($Target)
    {
        $buildArguments += @("--target", $Target)
    }

    Invoke-CheckedCommand "mise" $buildArguments

    if ($Test)
    {
        Invoke-CheckedCommand "mise" @(
            "exec",
            "--",
            "ctest",
            "--preset",
            $preset,
            "--output-on-failure",
            "--no-tests=error"
        )
    }

    Write-Host ""
    Write-Host "Together $Configuration operation completed successfully." `
        -ForegroundColor Green
}
finally
{
    Pop-Location
}
