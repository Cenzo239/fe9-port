# Fire Emblem: Path of Radiance – native port

**Playable start to finish**, from the prologue to the ending.

[![Install With Decomp Buddy](https://decompbuddy.com/install-button.svg)](https://decompbuddy.com/games/fire-emblem-path-of-radiance-fe9-port-gamecube?install)

Path of Radiance, running natively on Mac, Linux and Windows. No emulator: the game code comes
from the [Path of Radiance decompilation](https://github.com/Cenzo239/path-of-radiance-decomp)
and is compiled into a regular program, with modern graphics, sound and controller support.

It's the sister project of the Radiant Dawn port
([fe10dc-port](https://github.com/Cenzo239/fe10dc-port)).

## You need your own copy

There is **no game data** in this repository or in the downloads. You need your own
GameCube disc of *Fire Emblem: Path of Radiance* (US version, `GFEE01`) as a disc image
(`.iso`, `.gcm`, `.ciso`, `.gcz`, `.rvz`, `.wia`) or as an extracted disc folder. On the first start the app asks for it and reads the game from it every
time; nothing is copied.

Not affiliated with Nintendo or Intelligent Systems. *Fire Emblem* is a trademark of Nintendo.

## Download

Grab the latest build from the [Releases](../../releases) page:

| | |
|---|---|
| **Mac** (Apple Silicon) | `fepor-macOS-arm64.dmg`: drag the app to Applications. The first time, right-click it and choose *Open*. |
| **Linux** (x86-64) | `fepor-linux-x86_64.AppImage`: make it executable and start it. |
| **Windows** (x64) | `fepor-windows-x64.zip`: unpack it and start `fe9_host.exe`. |

On the first start you pick your disc, then you can build the extras that come from your own
disc (sharper font, controller button icons, battle models on the map) and point the game to an
HD texture pack if you have one. After that the game starts in fullscreen (**F11** toggles).

## What's new compared to the original

Everything is optional and off by default; with it all off, the game plays like the original.
Open the mod menu with **F1**, the controller's **Select**, or by holding **Start**.

- **Rewind** a turn or a single action, with a list of what happened ("Ike defeated Soldier")
- **Speed:** turbo, faster map and battle animations, instant text
- **Mouse control** on the map and in menus
- **PC keyboard controls:** WASD moves the cursor, the arrow keys move the map camera, Enter or
  Space confirms, Escape goes back; every key can be changed in the mod menu (Controls)
- **Danger zone** for enemy ranges
- **Graphics:** higher resolution, MSAA, picture in true 16:9 (the default: more of the scene
  at the sides, HUD at the edges), 4:3 or stretched ("Fill window")
- **HD textures** (any Dolphin-format pack), **sharper font**, **button icons** for
  Xbox / PlayStation / Switch
- **Battle models on the map** instead of the small map models
- Saves use the GameCube memory card format, so Dolphin saves can be copied in and out
  (import and export are in the mod menu)

## Where your files go

- **Windows and Linux:** settings, mods and logs stay in the `Path of Radiance Data` folder next
  to the game. Saves go to your user folder (`%APPDATA%\Path of Radiance` or
  `~/.local/share/Path of Radiance`), so deleting or updating the game never deletes them.
- **Mac:** everything is in `~/Library/Application Support/FE9Port`.

## Building it yourself

You need the extracted disc in `orig/GFEE01/` and the decomp build (`python3 configure.py &&
ninja`), then:

- **Mac:** `tools/port/host_build.sh --aurora /path/to/aurora` and `tools/macos/make_app.sh`
  ([docs/port/P7_APP.md](docs/port/P7_APP.md))
- **Linux:** `tools/linux/build.sh <disc>` and `tools/linux/package.sh --appimage`
  ([docs/port/LINUX.md](docs/port/LINUX.md))
- **Windows:** `tools\windows\build.ps1` and `tools\windows\package.ps1 -Zip`
  ([docs/port/WINDOWS.md](docs/port/WINDOWS.md))

How the release builds are made without game data: [docs/port/RELEASE.md](docs/port/RELEASE.md).
A guard (`tools/guard/`, hooks and CI) keeps game files out of the repository.

## Credits

- The decompilation and everything it builds on ([docs/DECOMP.md](docs/DECOMP.md)):
  decomp-toolkit, dtk-template and objdiff by encounter,
  [persecom/fepor-decomp](https://github.com/persecom/fepor-decomp), and the Dolphin SDK and
  Pikmin 2 decompilations.
- [Aurora](https://github.com/encounter/aurora) by encounter, with Dawn, SDL3 and Dear ImGui
  (licenses in [tools/macos/THIRD_PARTY.txt](tools/macos/THIRD_PARTY.txt)).
- Button icons from Kenney's Input Prompts (CC0).
- A lot of this was written together with AI coding agents and checked against the real game
  in Dolphin.

## License

Our own code is [CC0 1.0](LICENSE). Code from other projects keeps its original license.
