$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
New-Item -ItemType Directory -Force -Path (Join-Path $root 'Source') | Out-Null
if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) { throw 'CMake is required. Install CMake and Visual Studio 2022 C++ tools.' }
Write-Host 'XR Saturate project ready.'
Write-Host 'Run .\build.ps1 to configure and build the VST3.'
