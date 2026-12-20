# Fire Emblem: Path of Radiance – native port

An unofficial native PC port of *Fire Emblem: Path of Radiance* (GameCube, US release
`GFEE01`). The game code comes from the
[Path of Radiance decompilation](https://github.com/Cenzo239/path-of-radiance-decomp), compiled
with clang and linked into one native program. Graphics go through
[Aurora](https://github.com/encounter/aurora) sound through a native mixer, input through SDL3 (keyboard, mouse, Xbox/PlayStation/Switch controllers). Saves
use the GameCube memory card format, so Dolphin saves can be copied in and out.

It is the sister project of the Radiant Dawn port
([fe10dc-port](https://github.com/Cenzo239/fe10dc-port)) and is built the same way.

**Platforms:**

- **macOS on Apple Silicon** (Metal): builds into an app bundle with a first-start setup. The
  game has been played from the prologue through the final chapter and the ending on it.
- **Linux x86-64** (Vulkan): runs, AppImage (see Linux below).
- **Windows x64** (Direct3D 12, Vulkan as fallback): runs, built with LLVM-MinGW (see Windows
  below).

On top of the original game there is an in-game mod menu with optional extras: rewind, turbo
and per-scene speed, mouse control, HD texture packs, a sharper font, controller button icons,
battle models on the map and more (see [Features](#features)).

## Bring your own game – no game data included

This repository contains **source code only**: no disc image, no `main.dol`, no textures,
models, audio, video, game script or saves. To build and play it you need **your
own, legally obtained copy** of *Fire Emblem: Path of Radiance* for the GameCube (US version,
game ID `GFEE01`), the build and the app check the game ID and the SHA-1 of `main.dol`
(`9d00d7d407750b82cb1cfccc56f8aa8a89cc8851`).

A game-data guard (`tools/guard/`, local commit and push hooks plus a GitHub
workflow) refuses disc files, Nintendo container formats, media files, binaries and anything
identical to a local game file.

This project is not affiliated with, endorsed or sponsored by Nintendo or Intelligent Systems.
*Fire Emblem* is a trademark of Nintendo.

## Download

Ready-made builds are on the [Releases](../../releases) page:

| | |
|---|---|
| `fepor-macOS-arm64.dmg` | macOS on Apple Silicon: open it and drag *Path of Radiance* to Applications |
| `fepor-linux-x86_64.AppImage` | Linux x86-64: make it executable (`chmod +x`) and start it |

They contain **no game data**. On the first start the app asks for your own disc of the game
(a GameCube `.iso`, or an extracted disc folder) and reads the game's data from it at every
start; nothing is copied. Then a window offers to build the extras that are made from your
disc (sharp font, controller button icons, battle models on the map) and lets you choose a
folder with an HD texture pack in Dolphin format. Both are also in the mod menu later.

The builds are not signed by Apple: on the first start, right-click the app and choose
*Open*. Details: [docs/port/RELEASE.md](docs/port/RELEASE.md).

## Features

All extras are off or neutral by default and are switched in the mod menu (or in
`settings.ini`); with everything off the game behaves like the original.

- **Mod menu** in the game's own style (its window frame, pointer, font, sounds): from the map
  menu entry **Mods**, with **F1**, or the controller's Back/Select button.
  [docs/port/MOD_MENU.md](docs/port/MOD_MENU.md)
- **Graphics:** internal resolution up to 4x, 4:3 or stretched, MSAA, anisotropic filtering,
  vsync, fullscreen (Cmd+F / F11).
- **Speed:** turbo key (Tab / right stick), fast map movement, battle, enemy-phase, EXP-bar and
  level-up window speed.
- **Text and battles:** instant text, auto-advance, skip already-read conversations, force
  battle scenes or map animations.
- **Rewind:** go back to the start of a turn or to before an action (R, or the map menu entry
  **Rewind**), a set number of times per chapter.
- **Map and rules:** danger zone with a choice of colour, fixed or maximum level-ups.
- **Mouse control:** the map cursor follows the mouse, click to select and confirm, right click
  to cancel, point and click in menus and lists, wheel to scroll.
- **Mods from your own copy** (built locally, never part of the repository):
  - HD texture packs (Dolphin-style `tex1_…` keys), switchable per category, **F2** flips HD
    on and off;
  - a sharper font rendered from the game's own font;
  - controller button icons for Xbox / PlayStation / Switch (built from the CC0 Kenney Input
    Prompts);
  - battle models on the map: units stand and walk on the map with their battle models and
    weapons.

  [docs/port/MODS.md](docs/port/MODS.md)

## macOS

### Requirements

- A Mac with Apple Silicon (tested on macOS 26).
- Xcode Command Line Tools (`xcode-select --install`) and [Homebrew](https://brew.sh):

  ```sh
  brew install cmake ninja pkg-config python sdl3 libpng freetype zstd abseil
  ```

- An [Aurora](https://github.com/encounter/aurora) checkout at commit `f77492f` with the
  patches in [port/aurora/patches](port/aurora/patches) applied
  (`git apply port/aurora/patches/*.patch` inside the Aurora checkout).
- The extracted disc of your copy: Dolphin, right-click the game, *Properties*, *Filesystem*,
  *Extract Entire Disc*, into `orig/GFEE01/` (so that `orig/GFEE01/sys/main.dol` and
  `orig/GFEE01/files/` exist).

### Building

There is no one-step build script yet; these are the steps the scripts run today:

```sh
python3 configure.py && ninja        # splits main.dol with decomp-toolkit (needs build/GFEE01/asm)
python3 tools/c_coverage.py          # build/c_coverage.json, used to pick the C for each function
tools/port/host_build.sh --aurora /path/to/aurora -j 8   # build/port-gfx/fe9_host
tools/macos/make_app.sh              # dist/Path of Radiance.app
```

`ninja` also builds the original `main.dol` with the CodeWarrior compilers (downloaded into
`build/`, run through wibo) and checks it byte for byte; the port itself only needs the split.
`make_app.sh` copies the Homebrew libraries into the bundle and signs it ad hoc for your own
Mac. Details: [docs/port/P7_APP.md](docs/port/P7_APP.md),
[docs/port/P4_GFX.md](docs/port/P4_GFX.md).

### First start

The app holds no game data. On its first start it asks for your copy of the game: a GameCube
`.iso` (read in place, nothing is extracted) or an extracted disc folder with `files/` and
`sys/`. Compressed formats (`.rvz`, `.gcz`, `.ciso`) are refused; convert them to ISO in
Dolphin first.

Everything the game writes goes to `~/Library/Application Support/FE9Port`:

| | |
|---|---|
| `settings.ini` | the disc path and every mod-menu setting |
| `input.ini` | keyboard and controller bindings |
| `card_a/` | memory card A as GCI files (Dolphin saves can be copied in) |
| `mods/` | mods, one folder each (`hd-textures/`, `sharp-font/`, …) |
| `fe9.log` | the console output |

## Linux

Native x86-64 build on Vulkan (Dawn) with SDL3 sound. Needs clang + lld, ninja, python3, git,
pkg-config, the SDL3 development files, a Vulkan driver and a CPU with AVX (2011 on).

```
tools/linux/build.sh "/path/to/Fire Emblem - Path of Radiance (USA).iso"   # also an NKit .iso or an extracted disc
tools/linux/package.sh --appimage --mods /path/to/mods                      # dist/Path_of_Radiance-x86_64.AppImage
tools/linux/install_desktop.sh                                               # menu entry with icon
```

- First start: the game asks for your disc image (zenity / kdialog) and reads it in place.
- User folder: `~/.local/share/Path of Radiance` (settings.ini, input.ini, `card_a/` memory card,
  `mods/`, fe9.log); portable mode with a folder `Path of Radiance Data` next to the AppImage.
- Mods: battle models, button icons and the sharp font can be bundled (`--mods`); the HD texture
  pack goes into the user folder's `mods/`.
- Fullscreen: F11 or Alt+Return.
- The game's data is read from your disc at start; mods bundled with `--mods` are made from your
  disc: such a package is for your own use only. `--release` makes the package without mods
  (docs/port/RELEASE.md).

Design and test results: docs/port/LINUX.md.

## Windows

Native x64 build with LLVM-MinGW (clang, UCRT), CMake and Ninja; graphics on Dawn with Direct3D 12
first, then Vulkan. Needs the extracted disc in `orig/GFEE01` and the decomp build
(`python configure.py`, `ninja`).

```powershell
$env:FE9_LLVM_MINGW = "C:\path\to\llvm-mingw-<version>-ucrt-x86_64"
powershell -ExecutionPolicy Bypass -File tools\windows\build.ps1            # build\port-gfx\fe9_host.exe
powershell -ExecutionPolicy Bypass -File tools\windows\package.ps1 -Zip     # dist\Path of Radiance
```

- User folder: `%APPDATA%\Path of Radiance`; portable mode with a folder `Path of Radiance Data`
  next to the executable.
- Windows is not yet tested with the game data read from the disc at start (docs/port/RELEASE.md).

Design and test results: docs/port/WINDOWS.md.

## Repository layout

| | |
|---|---|
| `src/`, `include/` | the decompiled game (C/C++), also used for the matching build |
| `port/` | the native layer: OS, DVD, CARD, audio, GX on Aurora, input, mods, the app |
| `tools/port/` | host build, data generator, regression runner (`regress.py`) |
| `tools/mods/`, `tools/upscale/` | builders for the mods made from your own copy |
| `tools/macos/` | app bundle |
| `tools/linux/` | Linux build, package (AppImage), desktop entry |
| `tools/windows/` | Windows build and package |
| `docs/port/` | design notes and test results for every part of the port |
| `docs/DECOMP.md` | the decompilation's own README (matching build, status, credits) |

## Credits

- The decompilation this port is built from, and everything it credits
  ([docs/DECOMP.md](docs/DECOMP.md)): decomp-toolkit, dtk-template and objdiff by encounter,
  [persecom/fepor-decomp](https://github.com/persecom/fepor-decomp), the Dolphin SDK and
  Pikmin 2 decompilations.
- [Aurora](https://github.com/encounter/aurora) by encounter (MIT), with Dawn, SDL3 and Dear
  ImGui; library licenses in [tools/macos/THIRD_PARTY.txt](tools/macos/THIRD_PARTY.txt).
- Much of the port was written with the help of AI coding agents and checked against the
  original game running in Dolphin.

## License

The project's own code is released under [CC0 1.0](LICENSE). Code taken from other projects
keeps the license of the project it comes from.
