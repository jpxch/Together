[CmdletBinding()]
param()

$ErrorActionPreference = "Stop"

$repositoryRoot = Split-Path -Parent $PSScriptRoot
$outputDirectory = Join-Path $repositoryRoot "build/probes"
$sourceFile = Join-Path $PSScriptRoot "Probes/LanguageFeatures.cpp"

function Invoke-LanguageProbe
{
    param(
        [string]$Name,
        [string]$Compiler,
        [string]$Standard
    )

    $executable = Join-Path $outputDirectory "$Name.exe"
    $objectFile = Join-Path $outputDirectory "$Name.obj"

    Write-Host ""
    Write-Host "===== $Name =====" -ForegroundColor Cyan

    if (Test-Path $executable)
    {
        Remove-Item $executable -Force
    }

    & $Compiler `
        /nologo `
        $Standard `
        /EHsc `
        /W4 `
        /Zc:__cplusplus `
        "/Fo$objectFile" `
        "/Fe$executable" `
        $sourceFile

    if ($LASTEXITCODE -ne 0)
    {
        Write-Warning "$Name compilation failed."
        return
    }

    & $executable

    if ($LASTEXITCODE -ne 0)
    {
        Write-Warning "$Name execution failed."
    }
}

Push-Location $repositoryRoot

try
{
    . "$PSScriptRoot/Enter-DevelopmentShell.ps1"

    New-Item `
        -ItemType Directory `
        -Force `
        -Path $outputDirectory | Out-Null

    Invoke-LanguageProbe `
        -Name "MSVC-Cpp23" `
        -Compiler "cl.exe" `
        -Standard "/std:c++23"

    Invoke-LanguageProbe `
        -Name "MSVC-Latest" `
        -Compiler "cl.exe" `
        -Standard "/std:c++latest"

    Invoke-LanguageProbe `
        -Name "Clang-Cpp23" `
        -Compiler "clang-cl.exe" `
        -Standard "/clang:-std=c++23"

    Invoke-LanguageProbe `
        -Name "Clang-Cpp26" `
        -Compiler "clang-cl.exe" `
        -Standard "/clang:-std=c++2c"
}
finally
{
    Pop-Location
}
