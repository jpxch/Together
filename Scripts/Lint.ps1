[CmdletBinding()]
param()

$ErrorActionPreference = "Stop"

$repositoryRoot = Split-Path -Parent $PSScriptRoot
$buildDirectory = Join-Path $repositoryRoot "build/windows-clang-debug"

Push-Location $repositoryRoot

try
{
    . "$PSScriptRoot/Enter-DevelopmentShell.ps1"

    $database = Join-Path $buildDirectory "compile_commands.json"

    if (-not (Test-Path $database))
    {
        throw "Compilation database not found. Run mise run build:clang first."
    }

    $directories = @(
        "Engine/Aether/src",
        "Engine/Aether/tests",
        "Tools/AetherSandbox"
    )

    $files = @(
        Get-ChildItem `
            -Path $directories `
            -Recurse `
            -File `
            -Filter "*.cpp"
    )

    $failed = $false

    foreach ($file in $files)
    {
        Write-Host ""
        Write-Host "Analyzing $($file.Name)" -ForegroundColor Cyan

        & clang-tidy `
            $file.FullName `
            "-p=$buildDirectory"

        if ($LASTEXITCODE -ne 0)
        {
            $failed = $true
        }
    }

    if ($failed)
    {
        throw "One or more static analysis operations failed."
    }

    Write-Host ""
    Write-Host "Static analysis completed." -ForegroundColor Green
}
finally
{
    Pop-Location
}
