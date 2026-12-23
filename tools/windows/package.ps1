<#
Puts the built game into a self-contained Windows x64 folder (docs/port/WINDOWS.md "Packaging";
the RD Windows port's package.ps1).

    powershell -ExecutionPolicy Bypass -File tools\windows\package.ps1 [-OutDir DIR] [-Mods DIR] [-Llvm DIR] [-Zip]
    powershell -ExecutionPolicy Bypass -File tools\windows\package.ps1 -Release [-Kenney DIR] [-Glyphs DIR] [-Python EXE]

OutDir (default dist\Path of Radiance): fe9_host.exe (debug info stripped), its DLLs, LICENSE,
THIRD_PARTY.txt, README.txt and, with -Mods, the mods of DIR (every folder with a mod.ini) in
mods\ except the HD texture pack (hd-textures, several GB: it belongs in the user's mods folder).
-Zip also writes OutDir.zip. -Llvm: the LLVM-MinGW folder (llvm-strip; default FE9_LLVM_MINGW).

Without -Release the package is for your own use only: bundled mods are made from your game files
(and an FE9_DATA_EMBED=1 build holds tables of your main.dol). Do not share it.

-Release (docs/port/RELEASE.md, like tools/linux/package.sh --release): a package without game data
that can be shared. Refuses a build with embedded data (hostgen\data_mode.txt, fe9_dol_ops) and
-Mods; bundles the mod builder in modbuilder\ (python.org's embeddable CPython, Pillow, numpy, the
builder scripts, prebuilt lz10.dll / xxh64.dll, pre-rendered button glyphs, the fonts for the sharp
font, each with its license); runs tools/port/check_release.py over the folder, looks for paths of
this machine, and writes dist\fepor-windows-x64.zip. Downloads (pinned URLs, SHA-256 checked) are
kept in build\release-dl.
  -Kenney DIR  the unpacked Kenney Input Prompts folder (FE9_RELEASE_KENNEY), rendered with resvg, or
  -Glyphs DIR  glyphs already rendered by prerender_glyphs.py (FE9_RELEASE_GLYPHS)
  -Python EXE  Python for check_release.py / check_paths.py (default FE9_PYTHON, else python)
  -Dol FILE    main.dol for check_release.py (default orig\GFEE01\sys\main.dol)
#>
param(
    [string]$BuildDir = 'build\port-gfx',
    [string]$OutDir = 'dist\Path of Radiance',
    [string]$Mods = '',
    [string]$Llvm = $env:FE9_LLVM_MINGW,
    [switch]$Zip,
    [switch]$Release,
    [string]$Kenney = $env:FE9_RELEASE_KENNEY,
    [string]$Glyphs = $env:FE9_RELEASE_GLYPHS,
    [string]$Python = $env:FE9_PYTHON,
    [string]$Dol = 'orig\GFEE01\sys\main.dol'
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

# pinned inputs of the release's mod builder: name, SHA-256, URL (numpy / Pillow / fonts: the
# versions of the macOS and Linux releases; python.org has no embeddable 3.11 after 3.11.9)
$Pins = @{
    python = 'python-3.13.17-embed-amd64.zip', '9e35319bffedab8b36ad44d8f377cb4f1733bcec257a0b6d04d94f01486ddb38',
        'https://www.python.org/ftp/python/3.13.17/python-3.13.17-embed-amd64.zip'
    numpy = 'numpy-2.4.6-cp313-cp313-win_amd64.whl', 'c4fc99836233ea196540b17ab0983aff60ed07941751930f5f4d05bc3b3b7359',
        'https://files.pythonhosted.org/packages/b5/cd/9cc4dc876fb065d5c220aae4d5e14826b2715331bb7618ce1fb07a679d99/numpy-2.4.6-cp313-cp313-win_amd64.whl'
    pillow = 'pillow-13.0.0-cp313-cp313-win_amd64.whl', '9dda0788a9932776a75d8bcc020076edc308ce2508b51f6739a45e3158b3fc42',
        'https://files.pythonhosted.org/packages/d7/ed/1b16fb66a37e1b9e41370b93b2c614c7da761a5b2a41dc333f7af4639962/pillow-13.0.0-cp313-cp313-win_amd64.whl'
    latin = 'pagella.zip', 'e16078d19860d68a54bcaedc00e35c2a81b396cdc36842700f1d556f89cf8ef2',
        'https://www.gust.org.pl/projects/e-foundry/tex-gyre/pagella/qpl2_501otf.zip'
    latinLicense = 'latin-LICENSE.txt', '5eb61bb836bb1845ef668717cb15b382e997748ce2629e4388cc5e4c3fa4e433',
        'https://www.gust.org.pl/projects/e-foundry/licenses/GUST-FONT-LICENSE.txt'
    jp = 'jp.otf', 'dff723ba59d57d136764a04b9b2d03205544f7cd785a711442d6d2d085ac5073',
        'https://raw.githubusercontent.com/notofonts/noto-cjk/Sans2.004/Sans/SubsetOTF/JP/NotoSansJP-Regular.otf'
    jpLicense = 'jp-LICENSE.txt', '6a73f9541c2de74158c0e7cf6b0a58ef774f5a780bf191f2d7ec9cc53efe2bf2',
        'https://raw.githubusercontent.com/notofonts/noto-cjk/Sans2.004/LICENSE'
    resvg = 'resvg-win-x86_64-0.51.0.zip', 'a8cf69ee6452141d1014db2474de27bdcbcc7c2c3f0985c30006282bce580762',
        'https://github.com/linebender/resvg/releases/download/v0.51.0/resvg-win-x86_64.zip'
}
$DlDir = Join-Path $Root 'build\release-dl'
function Get-Pinned([string]$what) {
    $name, $sha, $url = $Pins[$what]
    $f = Join-Path $DlDir $name
    if (-not (Test-Path -LiteralPath $f)) {
        New-Item -ItemType Directory -Force -Path $DlDir | Out-Null
        & "$env:SystemRoot\System32\curl.exe" -fsSL --retry 3 -o "$f.part" $url
        if ($LASTEXITCODE) { throw "download failed: $url" }
        Move-Item -LiteralPath "$f.part" -Destination $f
    }
    $have = (Get-FileHash -LiteralPath $f -Algorithm SHA256).Hash
    if ($have -ne $sha) { throw "SHA-256 of $f differs from the pinned one" }
    $f
}
$tar = "$env:SystemRoot\System32\tar.exe"    # bsdtar: unpacks zip / whl, writes zip
function Expand-To([string]$archive, [string]$dir) {
    New-Item -ItemType Directory -Force -Path $dir | Out-Null
    & $tar -xf $archive -C $dir
    if ($LASTEXITCODE) { throw "cannot unpack $archive" }
}

if ($Release) {
    if ($Mods) { throw '-Mods: mods are made from the game, not for a release' }
    $stamp = Join-Path $BuildDir 'hostgen\data_mode.txt'
    if (-not (Test-Path -LiteralPath $stamp) -or (Get-Content -LiteralPath $stamp -Raw).Trim() -ne 'disc') {
        throw "$exe is not a data-from-disc build ($stamp; build without FE9_DATA_EMBED)"
    }
    if (-not (& (Join-Path $Llvm 'bin\llvm-nm.exe') $exe | Select-String -CaseSensitive ' [RrDd] fe9_dol_ops$')) {
        throw "$exe has no data-from-disc ops"
    }
    if (-not $Python) { $Python = (Get-Command python -ErrorAction Stop).Source }
    $Dol = Resolve-InRoot $Dol
    if (-not (Test-Path -LiteralPath $Dol)) { throw "no main.dol for check_release.py ($Dol; -Dol FILE)" }
    if (-not $Glyphs -and -not $Kenney) { throw 'button glyphs: -Kenney DIR or -Glyphs DIR' }
}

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

if ($Release) {
    # --- the mod builder (modbuild.cpp looks for modbuilder\ next to fe9_host.exe) -------------
    $mb = Join-Path $OutDir 'modbuilder'
    $site = Join-Path $mb 'python\Lib\site-packages'
    Expand-To (Get-Pinned python) (Join-Path $mb 'python')
    Expand-To (Get-Pinned numpy) $site
    Expand-To (Get-Pinned pillow) $site
    # the embeddable Python takes its module path from this file only
    $pth = Get-ChildItem -LiteralPath (Join-Path $mb 'python') -Filter 'python3*._pth' | Select-Object -First 1
    [IO.File]::WriteAllText($pth.FullName, "$($pth.BaseName).zip`r`n.`r`nLib\site-packages`r`n")
    $pyb = Join-Path $mb 'python\python.exe'
    & $pyb -B -I -c "import sys, PIL, PIL.Image, PIL.ImageFont, numpy; print('mod builder Python', sys.version.split()[0], 'Pillow', PIL.__version__, 'numpy', numpy.__version__)"
    if ($LASTEXITCODE) { throw 'the bundled Python does not start' }

    # scripts (only what tools/mods/build_all.py runs) and the updater (docs/port/UPDATE.md)
    $tm = Join-Path $mb 'tools\mods'; $tf = Join-Path $mb 'tools\formats'
    New-Item -ItemType Directory -Force -Path "$tm\battle_models", "$tm\button_icons\glyphs", $tf, "$mb\fonts" | Out-Null
    foreach ($n in 'build_all', 'gcdisc', 'font_build', 'font_trace', 'pack_replace', 'texkeys', 'decode_tpls', 'app_update') { Copy-Item "$Root\tools\mods\$n.py" $tm }
    Copy-Item "$Root\tools\mods\mod_versions.tsv" $tm
    Copy-Item "$Root\tools\mods\battle_models\*.py" "$tm\battle_models"
    foreach ($n in 'build_button_icons.py', 'mapping.tsv', 'styles.tsv', 'LICENSE.txt') { Copy-Item "$Root\tools\mods\button_icons\$n" "$tm\button_icons" }
    Copy-Item "$Root\tools\mods\button_icons\glyphs\*.svg" "$tm\button_icons\glyphs"
    Copy-Item "$Root\tools\formats\*.py", "$Root\tools\formats\lz10_fast.c" $tf

    # prebuilt helpers (the player needs no compiler)
    $clang = Join-Path $Llvm 'bin\clang.exe'
    $tmp = Join-Path $Root 'build\release-tmp'
    if (Test-Path -LiteralPath $tmp) { Remove-Item -LiteralPath $tmp -Recurse -Force }
    New-Item -ItemType Directory -Force -Path $tmp | Out-Null
    & $clang -O2 -shared -s -o "$tf\lz10.dll" "$Root\tools\formats\lz10_fast.c"
    if ($LASTEXITCODE) { throw 'lz10.dll failed' }
    $cache = Get-Content -LiteralPath (Join-Path $BuildDir 'CMakeCache.txt')
    $xxh = @($cache | Select-String '^FETCHCONTENT_SOURCE_DIR_XXHASH:PATH=(.+)$' | ForEach-Object { $_.Matches[0].Groups[1].Value }) +
        "$BuildDir\_deps\xxhash-src" | Where-Object { Test-Path -LiteralPath (Join-Path $_ 'xxhash.h') } | Select-Object -First 1
    if (-not $xxh) { throw 'no xxhash.h in the dependencies of the build' }
    [IO.File]::WriteAllText("$tmp\xxh64.c", "#include <stddef.h>`n#define XXH_INLINE_ALL`n#include `"xxhash.h`"`n" +
        "__declspec(dllexport) unsigned long long fe9_xxh64(const void* p, size_t n) { return XXH64(p, n, 0); }`n")
    & $clang -O2 -shared -s -I $xxh -o "$tm\xxh64.dll" "$tmp\xxh64.c"
    if ($LASTEXITCODE) { throw 'xxh64.dll failed' }

    # button glyphs (Kenney Input Prompts, CC0)
    if ($Glyphs) { Copy-Item -LiteralPath $Glyphs -Destination "$mb\glyphs" -Recurse }
    else {
        Expand-To (Get-Pinned resvg) "$tmp\resvg"
        $oldPath = $env:Path
        $env:Path = "$tmp\resvg;$oldPath"
        & $pyb -B -I "$Root\tools\mods\button_icons\prerender_glyphs.py" --kenney $Kenney --out "$mb\glyphs"
        $rc = $LASTEXITCODE
        $env:Path = $oldPath
        if ($rc) { throw 'prerender_glyphs.py failed' }
    }
    if (-not (Test-Path -LiteralPath "$mb\glyphs\LICENSE.txt")) { throw 'no Kenney license in the glyphs' }

    # vector fonts for the sharp font
    Expand-To (Get-Pinned latin) "$tmp\pagella"
    Copy-Item -LiteralPath "$tmp\pagella\qpl2_501otf\texgyrepagella-regular.otf" -Destination "$mb\fonts\latin.otf"
    foreach ($n in 'latinLicense', 'jp', 'jpLicense') { Copy-Item -LiteralPath (Get-Pinned $n) -Destination "$mb\fonts" }
    @'
Fonts for the "Sharp font" mod the game builds from your disc:
  latin.otf  TeX Gyre Pagella Regular 2.501 (GUST e-foundry), GUST Font License: latin-LICENSE.txt
  jp.otf     Noto Sans JP Regular (Noto CJK Sans 2.004, Adobe/Google), SIL Open Font License 1.1: jp-LICENSE.txt
'@ | Set-Content -LiteralPath "$mb\fonts\README.txt" -Encoding ASCII
    Remove-Item -LiteralPath $tmp -Recurse -Force
}

$origin = if ($Release) { @'
The game's data is read from your own disc at every start; this package holds none of it.

Mods from your disc
  On the first start, before the game, a page offers to build three mods from your disc: a sharp
  font, Xbox / PlayStation / Switch button icons, and battle models on the map. The game starts
  when they are ready; Skip starts it without them. "Choose Folder..." on the same page takes an
  HD texture pack in Dolphin's format (tex1_ files). Both are in the mod menu (F1) later too.

Windows may warn about an unknown publisher (the program is not signed): More info > Run anyway.
'@ } else { @'
This is a local build, for its builder's own use only.
'@ }

$data = if ($Release) { @'
Where things are
  Save files: %APPDATA%\Path of Radiance\card_a. They stay when you delete or update the game.
  Everything else (settings, controls, mods, log, shader cache): the folder "Path of Radiance
  Data" next to fe9_host.exe. Updates from the mod menu (F1, Updates) keep it. When you update by
  hand, put it next to the new fe9_host.exe, or the game
  asks for your disc and offers to build the mods again. Where the game cannot write there (or
  the folder is missing) it uses %APPDATA%\Path of Radiance for this too.
'@ } else { @'
User folder (settings, saves, mods, logs):
  %APPDATA%\Path of Radiance
A folder named "Path of Radiance Data" next to fe9_host.exe is used instead (portable mode).
Put mods (for example the HD texture pack) into its mods folder.
'@ }

@'
Fire Emblem: Path of Radiance (native PC port, Windows x64)
==========================================================

This folder does NOT contain the game. You need your own copy of Fire Emblem: Path of Radiance
(GameCube, USA, GFEE01).

How to start
  1. Run fe9_host.exe.
  2. On first start it asks for your disc image (.iso, .gcm, .ciso, .gcz, .rvz, .wia) or an extracted disc folder
     (the one with sys\ and files\). Later starts go straight to the game.

The game starts in fullscreen. F11 (or Alt+Return) switches between fullscreen and a window, and
the game remembers it.

'@ + "`r`n" + $data + "`r`n`r`n" + $origin | Set-Content -LiteralPath (Join-Path $OutDir 'README.txt') -Encoding UTF8

if ($Release) {
    # portable by default: settings, mods and caches stay in this folder next to the game
    New-Item -ItemType Directory -Path (Join-Path $OutDir 'Path of Radiance Data') | Out-Null
    # no bytes of the game in anything that goes out (DLLs next to the game and the bundled Python
    # are unmodified third-party files)
    $leaf = [regex]::Escape((Split-Path $OutDir -Leaf))
    & $Python -I "$Root\tools\port\check_release.py" --dol $Dol --third-party "[\\/]$leaf[\\/][^\\/]+\.dll$" --third-party '[\\/]modbuilder[\\/]python[\\/]' $OutDir
    if ($LASTEXITCODE) { throw "check_release.py found game data in ${OutDir}: not packaged" }
    # nor the name or folders of the machine it was built on
    & $Python -I "$Root\tools\windows\check_paths.py" $OutDir $Root $env:USERPROFILE $Llvm
    if ($LASTEXITCODE) { throw "paths of this machine in ${OutDir}: not packaged" }
    $z = Join-Path (Split-Path $OutDir -Parent) 'fepor-windows-x64.zip'
    if (Test-Path -LiteralPath $z) { Remove-Item -LiteralPath $z -Force }
    & $tar -a -c -f $z -C (Split-Path $OutDir -Parent) (Split-Path $OutDir -Leaf)
    if ($LASTEXITCODE) { throw 'writing the zip failed' }
    Write-Host ("zip: {0} ({1:N1} MB)`nSHA-256: {2}" -f $z, ((Get-Item -LiteralPath $z).Length / 1MB), (Get-FileHash -LiteralPath $z -Algorithm SHA256).Hash.ToLower())
}
elseif ($Zip) {
    $z = "$OutDir.zip"
    if (Test-Path -LiteralPath $z) { Remove-Item -LiteralPath $z -Force }
    Compress-Archive -Path (Join-Path $OutDir '*') -DestinationPath $z
    Write-Host "zip: $z"
}
Write-Host "package: $OutDir"
