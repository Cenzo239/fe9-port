<#
Puts the built game into a self-contained Windows x64 folder (docs/port/WINDOWS.md "Packaging";
the RD Windows port's package.ps1).

    powershell -ExecutionPolicy Bypass -File tools\windows\package.ps1 [-OutDir DIR] [-Mods DIR] [-Llvm DIR] [-Zip]

OutDir (default dist\Path of Radiance): fe9_host.exe (debug info stripped), its DLLs, LICENSE,
THIRD_PARTY.txt, README.txt and, with -Mods, the mods of DIR (every folder with a mod.ini) in
mods\ except the HD texture pack (hd-textures, several GB: it belongs in the user's mods folder).
-Zip also writes OutDir.zip. -Llvm: the LLVM-MinGW folder (llvm-strip; default FE9_LLVM_MINGW).

The package holds fe9_host.exe, whose data tables were generated from YOUR main.dol, and the
bundled mods are made from your game files: it is for your own use only. Do not share it.
It never contains game data, saves or the disc.
#>
param(
    [string]$BuildDir = 'build\port-gfx',
    [string]$OutDir = 'dist\Path of Radiance',
    [string]$Mods = '',
    [string]$Llvm = $env:FE9_LLVM_MINGW,
    [switch]$Zip
)
$ErrorActionPreference = 'Stop'
$Root = (Resolve-Path "$PSScriptRoot\..\..").Path
function Resolve-InRoot([string]$p) { if ([IO.Path]::IsPathRooted($p)) { $p } else { Join-Path $Root $p } }
$BuildDir = Resolve-InRoot $BuildDir
$OutDir = Resolve-InRoot $OutDir

$exe = Join-Path $BuildDir 'fe9_host.exe'
if (-not (Test-Path -LiteralPath $exe)) { throw "fe9_host.exe not found in $BuildDir (tools\windows\build.ps1 first)" }
if (-not $Llvm) { throw 'LLVM-MinGW folder: -Llvm DIR or FE9_LLVM_MINGW (for llvm-strip)' }
$strip = Join-Path $Llvm 'bin\llvm-strip.exe'

if (Test-Path -LiteralPath $OutDir) { Remove-Item -LiteralPath $OutDir -Recurse -Force }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
# without debug info: smaller, and no build paths of this machine in the file
& $strip --strip-debug -o (Join-Path $OutDir 'fe9_host.exe') $exe
if ($LASTEXITCODE) { throw "llvm-strip failed ($LASTEXITCODE)" }
Get-ChildItem -LiteralPath $BuildDir -Filter *.dll -File | ForEach-Object { Copy-Item -LiteralPath $_.FullName -Destination $OutDir }
# webgpu_dawn.dll / dxcompiler.dll use the VC++ runtime: app-local copies from this system
foreach ($n in 'vcruntime140.dll', 'vcruntime140_1.dll', 'msvcp140.dll') {
    $src = Join-Path $env:SystemRoot "System32\$n"
    if (Test-Path -LiteralPath $src) { Copy-Item -LiteralPath $src -Destination $OutDir }
    else { Write-Warning "$n not in System32: install the VC++ 2015-2022 x64 redistributable" }
}
Copy-Item -LiteralPath (Join-Path $Root 'LICENSE') -Destination $OutDir
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'THIRD_PARTY.txt') -Destination $OutDir

if ($Mods) {
    $md = Join-Path $OutDir 'mods'
    New-Item -ItemType Directory -Force -Path $md | Out-Null
    Get-ChildItem -LiteralPath $Mods -Directory | Where-Object { $_.Name -ne 'hd-textures' -and (Test-Path (Join-Path $_.FullName 'mod.ini')) } |
        ForEach-Object { Copy-Item -LiteralPath $_.FullName -Destination $md -Recurse; Write-Host "mod: $($_.Name)" }
}

@'
Fire Emblem: Path of Radiance (native PC port, Windows x64)
==========================================================

This folder does NOT contain the game. You need your own copy of Fire Emblem: Path of Radiance
(GameCube, USA, GFEE01).

How to start
  1. Run fe9_host.exe.
  2. On first start it asks for your disc image (.iso / .gcm) or an extracted disc folder
     (the one with sys\ and files\). Later starts go straight to the game.

User folder (settings, saves, mods, logs):
  %APPDATA%\Path of Radiance
A folder named "Path of Radiance Data" next to fe9_host.exe is used instead (portable mode).
Put mods (for example the HD texture pack) into its mods folder.

This build contains tables generated from its builder's own copy of the game: for that
person's own use only.
'@ | Set-Content -LiteralPath (Join-Path $OutDir 'README.txt') -Encoding UTF8

if ($Zip) {
    $z = "$OutDir.zip"
    if (Test-Path -LiteralPath $z) { Remove-Item -LiteralPath $z -Force }
    Compress-Archive -Path (Join-Path $OutDir '*') -DestinationPath $z
    Write-Host "zip: $z"
}
Write-Host "package: $OutDir"
