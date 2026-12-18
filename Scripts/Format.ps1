[CmdletBinding()]
param(
    [switch]$Check
)

$ErrorActionPreference = "Stop"

$repositoryRoot = Split-Path -Parent $PSScriptRoot

Push-Location $repositoryRoot

try
{
    . "$PSScriptRoot/Enter-DevelopmentShell.ps1"

    $sourceDirectories = @(
        "Engine/Aether/include",
        "Engine/Aether/src",
        "Engine/Aether/tests",
        "Tools/AetherSandbox"
    )

    $extensions = @(
        ".cpp",
        ".hpp",
        ".h",
        ".cc",
        ".cxx",
        ".ixx",
        ".cppm"
    )

    $files = @(
        Get-ChildItem `
            -Path $sourceDirectories `
            -Recurse `
            -File |
        Where-Object {
            $_.Extension -in $extensions
        }
    )

    if ($files.Count -eq 0)
    {
        throw "No first-party C++ source files were found."
    }

    $failed = $false

    foreach ($file in $files)
    {
        if ($Check)
        {
            & clang-format `
                --dry-run `
                --Werror `
                $file.FullName
        }
        else
        {
            & clang-format `
                -i `
                $file.FullName
        }

        if ($LASTEXITCODE -ne 0)
        {
            $failed = $true
        }
    }

    if ($failed)
    {
        throw "One or more formatting operations failed."
    }

    Write-Host ""
    Write-Host "Processed $($files.Count) C++ files." `
        -ForegroundColor Green
}
finally
{
    Pop-Location
}
