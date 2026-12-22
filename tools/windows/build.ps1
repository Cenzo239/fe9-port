# tools/windows/build.ps1: builds fe9_host.exe on Windows x64 with LLVM-MinGW (docs/port/WINDOWS.md).
#
#   powershell -ExecutionPolicy Bypass -File tools\windows\build.ps1 [-Llvm DIR] [-Python EXE] [-SkipTu] [-Jobs N]
#
# Steps: host TUs (tools/port/host_tu.py), source list with the Win64 ABI copies
# (tools/port/host_sources.py, tools/port/win64_abi.py), CMake + Ninja in build/port-gfx, then the
# runtime DLLs next to the executable. Needs the extracted disc in orig/GFEE01 and a configured
# decomp build (python configure.py; ninja) for build/GFEE01.
param(
    [string]$Llvm = $env:FE9_LLVM_MINGW,
    [string]$Python = $env:FE9_PYTHON,
    [string]$AuroraDeps = $env:FE9_AURORA_DEPS,
    [switch]$SkipTu,
    [int]$Jobs = [Environment]::ProcessorCount
)
$ErrorActionPreference = 'Stop'
$Root = (Resolve-Path "$PSScriptRoot\..\..").Path
Set-Location $Root
if (-not $Llvm) { throw 'LLVM-MinGW folder: -Llvm DIR or FE9_LLVM_MINGW (the folder with bin\clang.exe)' }
if (-not $Python) { $Python = (Get-Command python -ErrorAction Stop).Source }
$env:Path = "$Llvm\bin;" + $env:Path
$B = 'build/port-gfx'
# for win64_abi.py (source list): in a new build folder there is no CMakeCache.txt to read it from
$env:FE9_AURORA_DIR = "$Root\deps\aurora" -replace '\\', '/'
New-Item -ItemType Directory -Force $B | Out-Null

function Invoke-Step($what, [scriptblock]$cmd) {
    Write-Host "== $what"
    & $cmd
    if ($LASTEXITCODE) { throw "$what failed ($LASTEXITCODE)" }
}

# which C file holds a non-exact function (host_link.py, win64_abi.py); without it they pick others
Invoke-Step 'C coverage' { & $Python -I tools/c_coverage.py }
if (-not $SkipTu) {
    Invoke-Step 'host TUs' { & $Python -I tools/port/host_tu.py check -j $Jobs }
}
Invoke-Step 'source list' { & $Python -I tools/port/host_sources.py --out "$B/sources.cmake" -j $Jobs }

$L = ($Llvm -replace '\\', '/')
$R = ($Root -replace '\\', '/')
$cargs = @('-S', 'port', '-B', $B, '-G', 'Ninja', "-DCMAKE_C_COMPILER=$L/bin/clang.exe", "-DCMAKE_CXX_COMPILER=$L/bin/clang++.exe",
          "-DPython3_EXECUTABLE=$($Python -replace '\\', '/')", '-DFE9_HOST=ON', "-DFE9_HOST_SOURCES_FILE=$R/$B/sources.cmake",
          "-DFE9_AURORA_DIR=$R/deps/aurora")
if ($AuroraDeps) { $cargs += "-DFE9_AURORA_DEPS=$($AuroraDeps -replace '\\', '/')" }
Invoke-Step 'configure' { cmake @cargs }
Invoke-Step 'build' { ninja -C $B fe9_host }

# runtime DLLs: SDL3, Dawn (+ DXC), libpng / zlib of the Aurora build, the LLVM-MinGW C++ runtime
$dlls = @()
$deps = if ($AuroraDeps) { $AuroraDeps } else { "$B/_deps" }
foreach ($n in 'SDL3.dll', 'webgpu_dawn.dll', 'dxcompiler.dll', 'dxil.dll') {   # DXC: Dawn's D3D12 shader compiler
    $f = Get-ChildItem -Recurse $deps, "$B/_deps" -Filter $n -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($f) { $dlls += $f.FullName } else { Write-Warning "$n not found" }
}
$dlls += Get-ChildItem -Recurse "$B/_deps" -Include libpng16.dll, libzlib1.dll -ErrorAction SilentlyContinue | ForEach-Object FullName
$dlls += Get-ChildItem -Recurse "$B/_deps" -Filter nod.dll -ErrorAction SilentlyContinue | Select-Object -First 1 | ForEach-Object FullName   # compressed disc images
foreach ($n in 'libc++.dll', 'libunwind.dll', 'libwinpthread-1.dll') { $dlls += "$Llvm\x86_64-w64-mingw32\bin\$n" }
foreach ($d in $dlls) { Copy-Item $d $B -Force }
Write-Host "== done: $B/fe9_host.exe"
