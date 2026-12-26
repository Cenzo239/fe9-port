# Fire Emblem: Path of Radiance – native port

**Playable start to finish**, from the prologue to the ending.

[![Install With Decomp Buddy](https://decompbuddy.com/install-button.svg)](https://decompbuddy.com/games/fire-emblem-path-of-radiance-fe9-port-gamecube?install)

Path of Radiance, running natively on Mac, Linux and Windows. No emulator: the game code comes
from the [Path of Radiance decompilation](https://github.com/Cenzo239/path-of-radiance-decomp)
and is compiled into a regular program, with modern graphics, sound and controller support.

The game can be updated ingame from the Mod Menu.

It's the sister project of the Radiant Dawn port
([fe10dc-port](https://github.com/Cenzo239/fe10dc-port)).

## You need your own copy

There is **no game data** in this repository or in the downloads. You need your own
GameCube disc of *Fire Emblem: Path of Radiance* (US version, `GFEE01`) as a disc image
(`.iso`, `.gcm`, `.ciso`, `.gcz`, `.rvz`, `.wia`) or as an extracted disc folder. The game asks
for it on the first start and reads from it every time, so keep it where it is.

Not affiliated with Nintendo or Intelligent Systems. *Fire Emblem* is a trademark of Nintendo.

## Download

Grab the latest build from the [Releases](../../releases) page:

| | |
|---|---|
| **Mac** (Apple Silicon, macOS 13 or later) | `fepor-macOS-arm64.dmg`: drag the app to Applications. The first start is blocked because the app isn't signed by Apple: *System Settings* > *Privacy & Security* > *Open Anyway*. |
| **Linux** (x86-64, Vulkan) | `fepor-linux-x86_64.AppImage`: make it executable and start it. |
| **Windows** (x64) | `fepor-windows-x64.zip`: unpack it and start `fe9_host.exe`. On an "unknown publisher" warning: *More info* > *Run anyway*. |

On the first start you pick your disc and, if you have one, a folder with an HD texture pack. HD fonts, HD button icons and battle models for the map are
then made from it, once, which takes only seconds, and the game starts in fullscreen. Each of them can
be turned off in the mod menu, where you can also change the texture folder.

- **Fullscreen or window:** **F11**
- **Mod menu:** **F1** or the controller's **Select**, or hold **Start** on the controller for a
  second. It opens at any time, even during movies.
- **Updates:** from version 0.3.0 on, the game can update itself: mod menu > **Updates**. Saves,
  settings and mods stay.

## What's new compared to the original

Almost everything can be switched in the mod menu (**F1**). On from the start are 16:9, mouse
control, Restart after a Game Over and the extras you built. With everything off, the game plays
like the original.

- **Rewind** a turn or a single action, with a list of what happened ("Ike defeated Soldier") toggleable and customizable in mod menu
- **Checkpoints:** save at any moment of your own phase and load it again later, as many as you like,
  with export and import; F5 saves, F9 loads the newest; switched on in the mod menu (Rewind and Checkpoints)
- **Restart** a chapter from the battle preparations, the base or its beginning, also after a
  Game Over
- **Speed:** turbo, faster battle scenes, enemy phases and level-ups, instant text; in turbo the
  cursor, menus, music, weather and waiting units keep their normal speed, and movies play in full
- **Mouse control** on the map and in menus
- **PC keyboard controls:** WASD moves the cursor, the arrow keys move the map camera, Enter or
  Space confirms, Escape goes back; every key can be changed in the mod menu (Controls)
- **Danger zone** for enemy ranges
- **Graphics:** higher resolution, MSAA, true 16:9 (more of the scene at the sides, HUD at the
  edges), 4:3 or stretched
- **HD textures** (any Dolphin-format pack for this game), **sharper font**, **button icons** for
  Xbox / PlayStation / Switch
- **Battle models on the map** instead of the small map models
- **Level-ups:** random as in the original, average or maximum
- Saves use the GameCube memory card format, so Dolphin saves can be copied in and out
  (import and export are in the mod menu)
- **Updates from the mod menu:** the game goes online only when you check for a new version, or at
  every start if you switch that on

## Where your files go

- **Windows and Linux:** settings, mods and logs stay in the `Path of Radiance Data` folder next
  to the game. Saves go to your user folder (`%APPDATA%\Path of Radiance` or
  `~/.local/share/Path of Radiance`), so deleting or updating the game never deletes them.
- **Mac:** everything is in `~/Library/Application Support/FE9Port`.

## Building it yourself

- **Linux:** `tools/linux/build.sh <disc>` does everything, `tools/linux/package.sh --appimage`
  makes the AppImage ([docs/port/LINUX.md](docs/port/LINUX.md))

On Mac and Windows you first need the extracted disc in `orig/GFEE01/`, the decomp build
(`python3 configure.py && ninja`) and [Aurora](https://github.com/encounter/aurora) at commit
`f77492f` with all patches from `port/aurora/patches/`, on Windows in `deps/aurora`. Then:

- **Mac:** `tools/port/host_build.sh --aurora /path/to/aurora` and `tools/macos/make_app.sh`
  ([docs/port/P7_APP.md](docs/port/P7_APP.md))
- **Windows:** `tools\windows\build.ps1` and `tools\windows\package.ps1 -Zip`
  ([docs/port/WINDOWS.md](docs/port/WINDOWS.md))

How the release builds are made without game data: [docs/port/RELEASE.md](docs/port/RELEASE.md).
A guard (`tools/guard/`, hooks and CI) keeps game files out of the repository.

## Credits

- The decompilation and everything it builds on ([docs/DECOMP.md](docs/DECOMP.md)):
  decomp-toolkit, dtk-template and objdiff by encounter,
  [persecom/fepor-decomp](https://github.com/persecom/fepor-decomp), and the Dolphin SDK and
  Pikmin 2 decompilations.
- [Aurora](https://github.com/encounter/aurora) by encounter, with Dawn, SDL3 and Dear ImGui, and
  [nod](https://github.com/encounter/nod) for compressed discs (licenses in `THIRD_PARTY.txt` for
  [Mac](tools/macos/THIRD_PARTY.txt), [Windows](tools/windows/THIRD_PARTY.txt) and
  [Linux](tools/linux/THIRD_PARTY.txt)).
- Button icons from Kenney's Input Prompts (CC0).
- A lot of this was written together with AI coding agents and checked against the real game
  in Dolphin.

## License

Our own code is [CC0 1.0](LICENSE). Code from other projects keeps its original license.
