$ErrorActionPreference = "Stop"

$ProjectRoot = Split-Path -Parent $PSScriptRoot
$BuildDir = Join-Path $ProjectRoot "build"
try {
    [System.IO.Directory]::CreateDirectory($BuildDir) | Out-Null
} catch {
    $BuildDir = Join-Path $env:TEMP "virtual-linux-shell-build"
    [System.IO.Directory]::CreateDirectory($BuildDir) | Out-Null
    Write-Warning "Could not create a local build folder. Using temporary build folder: $BuildDir"
}

$CommonSources = @(
    (Join-Path $ProjectRoot "src/FileSystemNode.cpp"),
    (Join-Path $ProjectRoot "src/Shell.cpp"),
    (Join-Path $ProjectRoot "src/Utilities.cpp"),
    (Join-Path $ProjectRoot "src/VirtualFileSystem.cpp")
)

$IncludeDir = Join-Path $ProjectRoot "include"
$AppOutput = Join-Path $BuildDir "vshell.exe"
$TestOutput = Join-Path $BuildDir "vshell_smoke_tests.exe"

function Invoke-CheckedCommand {
    param(
        [Parameter(Mandatory = $true)]
        [string] $Command,

        [Parameter(Mandatory = $true)]
        [string[]] $Arguments
    )

    & $Command @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$Command failed with exit code $LASTEXITCODE"
    }
}

$CompilerFlags = @("-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-I", $IncludeDir)
$AppArgs = $CompilerFlags + $CommonSources + @((Join-Path $ProjectRoot "src/main.cpp"), "-o", $AppOutput)
$TestArgs = $CompilerFlags + $CommonSources + @((Join-Path $ProjectRoot "tests/smoke_tests.cpp"), "-o", $TestOutput)

Invoke-CheckedCommand "g++" $AppArgs
Invoke-CheckedCommand "g++" $TestArgs

& $TestOutput

Write-Host "Build complete: $AppOutput"
