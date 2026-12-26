# Releases without game data

A release (Mac app, Linux AppImage, Windows zip) must hold no bytes of the game. Until
2026-12 the data generator (`tools/port/gen_data.py`) compiled every data object of
`main.dol` (about 7,400: strings, tables, event scripts, floats) into the program as
templates. Now the program holds only how to rebuild them:

* **Generator.** For every object it computes the host image (the bytes the game window holds
  at start: host byte order where host code reads natively, 32-bit window addresses in pointer
  words) and splits it into copy ops on `main.dol` (window address, GameCube address, length,
  swap width 1/2/4/8; `dol_ops`) and a residual template (only what `main.dol` does not hold:
  pointer words, zeros). It checks for every object that zeroed memory + template + ops
  gives the host image again, and lists in `data_report.txt` (`data from disc:` line,
  `template data` lines) every nonzero template byte outside pointer words.
* **Program.** `fe9_data_from_disc` (`port/dol-extra/dol_data.cpp`), called right after
  `fe9_host_init`, reads `main.dol` from the disc the player chose (disc image: offset at
  boot.bin 0x420; extracted disc: `sys/main.dol`), checks its SHA-1 and runs the ops.
* `FE9_DATA_EMBED=1` at build time gives the old full templates (for comparisons; such a
  build must never be released).

Check a package before it goes anywhere:

```sh
python3 -I tools/port/check_release.py "dist/Path of Radiance.app"
```

It looks for every 32-byte run of main.dol's data sections (as on disc and byte-swapped) in
every file. Counted apart, not failing:

* text runs: string literals that the decompiled C itself contains (ASCII, and the Japanese
  debug messages in Shift-JIS);
* counting sequences (0, 1, 2, ... in 1-, 2- or 4-byte units);
* library tables listed in `tools/port/release_allow.txt` by the SHA-1 of the run: standard
  tables that the GameCube SDK has and the port's libraries have too (Abseil ASCII case/class
  tables, JPEG zigzag order, GX register ids of Aurora, small Dawn tables) and MusyX constants
  that the decompiled C spells out (pan table, hall delay lengths). `LIB_TABLES` in
  check_release.py names the symbols; after a library update regenerate the list with
  `python3 -I tools/port/check_release.py --make-allowlist build/port-gfx/fe9_host` on a
  data-from-disc build with symbols, and review what changed.

Any other run fails the check. Results 2026-12-20 (Mac, arm64): data-from-disc build 0 binary
runs (190 text, 18 sequences, 34 library-table runs); FE9_DATA_EMBED=1 build 3,014 binary runs.

Not in a release: the mods made from the player's disc (sharp font, button icons, battle
models; HD texture pack). The app builds them from the player's disc: the page "Mods from your
disc" (port/dol-extra/modbuild.cpp). It runs tools/mods/build_all.py with the Python the package
bundles and shows its progress. The HD texture folder (settings.ini `mods.hd_folder`) is any
Dolphin-format pack for this game, read in place, subfolders included. The folder chooser takes a
folder only when at least a tenth of its textures are ones the game loads (port/dol-extra/hdpack.cpp;
table hdpack_keys.inc, made by tools/mods/gen_pack_keys.py), and the page says how many it found.

build_all.py runs the three steps at the same time, each in its own folder below `mods/.building`,
and moves a mod in place when it is complete. build_battle_models.py treats every map folder of a
model as work of its own, the slow ones first (`SLOW`, only the order), and puts the parts together
in a fixed order: the mods do not depend on the number of cores or on which part is ready first.
The fonts of the sharp font are made side by side too. The blur in font_trace.py runs in the C helper
(`fe9_blur` in lz10_fast.c, the same bits as its numpy version, which is used when the helper is
missing). So do the matrices, poses, animation curves, capes and textures of the battle models
(mathfast.c, part of the same library; it works on Python's own objects, mathfast.py hands it the
functions it needs): every C function gives the bits of the Python function it stands for. mathfast.py checks that
on load and else leaves the Python versions in place; the log says "matrices and animations in C". After a change to one of
them, build with and without it (`FE9_MATHFAST=0`) and compare the folders. Python's compiled modules are kept in the
work folder during the build, so that the thirty or so processes start quickly. Only the disc files a step names in `STEPS` are read: a step that needs another one has to
add it there.

The button glyphs in the package are ready-made and free (CC0). The finished icon sheet is not: it is
the game's own `window/icon.tpl` with its weapons and items, so it is put together on the player's
computer.

## First start

`port/dol-extra/setup.cpp`, before any game code runs, in the app's own window (960x640, never
fullscreen), on every platform:

1. "Set up your game", when no usable disc is stored: disc image or extracted folder (the system's
   file dialog, off the main thread), checked as before (GFEE01, SHA-1 of main.dol); what is wrong
   with a choice is shown on the page. On the first start the page also takes the mod folder (optional: an HD
   texture pack, read in place; only a folder with textures of this game). Start stores the disc as settings.ini `disc`.
2. "Preparing your game", when settings.ini `mods.setup` is unset: the battle models on the map, the HD
   sharp font and the HD button icons are built at once, without a question.
   All of it is about 140 MB and took 3 seconds on an M3 Max
   Mac, 9 seconds on a Windows PC (i7-13700) and 12 seconds on a Linux laptop (i7-1165G7) (2026-12-26).
   Then the game starts with them, without a restart. Skip stops the build and starts the game at once, without the mods
   that were not ready; after a failure the page offers Start Game and Try Again. Each mod can be switched
   off, or built later, in the mod menu, where the mod folder can be changed too. Closing the window during a build stops the builder, and it begins again at the next start.

3. In place of 2, after an update that builds a mod differently: "A mod should be rebuilt" (MODS.md
   "Versions of the built mods").

Then the window becomes the game's: fullscreen unless settings.ini has `fullscreen = 0`. F11 (also
Alt+Return, Cmd+F on the Mac) switches and the choice is kept (Escape is "back" in the
game, P7_APP.md). Later starts go straight to the game. The mod menu opens "Mods from your disc", with a choice of the mods and the mod folder, as a window in the game
(Mods > Generate Battle Models or Build HD Sharp Font and HD Button Icons; Mods > Set Mod Folder opens only
the folder chooser), with "Restart Now" afterwards.

Automated runs (FE9_RUN_SECONDS, FE9_QUIT_FRAME, FE9_PAD_SCRIPT, FE9_INPUT_SIM, FE9_SHOT) show no
pages (exit code 2 without a disc) and stay in a window. FE9_NO_MODS_SETUP=1 leaves page 2 out.
FE9_MODBUILD_AUTO presses buttons for tests and screenshots (words in port/include/fe9/setup.h),
FE9_MODBUILD_AUTO_DELAY says after how many frames.

A crash shows an alert with the reason and a report folder in the user directory instead of
the window just vanishing (docs/port/CRASH.md); the mod menu's Saves page exports and imports
the memory card save (docs/port/SAVE_TRANSFER.md).

The text uses a system font (Arial on the Mac and Windows, Liberation Sans, Noto Sans or DejaVu Sans on Linux), else the package's
fonts/jp.otf.

Players get later versions from the mod menu: [UPDATE.md](UPDATE.md), with what a release must keep
to (`port/version.txt`, tag, file names, notes).

## macOS package

```sh
FE9_RELEASE_PYTHON=<python-build-standalone install_only CPython 3.11, aarch64-apple-darwin> \
FE9_RELEASE_SITE=<site-packages with Pillow 13 + numpy 2.4 for it> \
FE9_RELEASE_GLYPHS=<prerender_glyphs.py output> \
tools/macos/make_app.sh -r
```

`-r` refuses a build whose data is embedded (hostgen/data_mode.txt, `fe9_dol_ops`) and the
local FE9_APP_ICON, bundles `Contents/Resources/modbuilder/` (python/, the builder scripts under
tools/, prebuilt liblz10 / libxxh64 helpers so nothing is compiled on the player's Mac, glyphs/
with Kenney's CC0 license), runs check_release.py on the whole app (the Homebrew dylibs and the
bundled Python count as third-party: their standard tables, e.g. powers of two or
days-per-month, equal some SDK tables of main.dol) and writes
dist/fepor-macOS-arm64.dmg (the app and an Applications link). Without
FE9_RELEASE_PYTHON / FE9_RELEASE_SITE it downloads the pinned python-build-standalone archive
(PBS_URL, checked against PBS_SHA256 from the release's SHA256SUMS) and pip-installs the pinned Pillow / numpy.

Results 2026-12-20 (Mac, arm64): app 116 MB, .dmg 43 MB; check_release: no binary data of
main.dol (13 runs in third-party libraries). Installed from the .dmg with a fresh user folder:
disc dialog, data from disc, mods window on first start, all three mods built with the bundled
Python (PATH without Homebrew), Restart Now, the HD folder (22 textures two folders deep)
loaded. A file under ~/Documents, ~/Desktop or ~/Downloads (disc image, HD pack or links into
them) makes macOS ask the player once for access to that folder.

No folders of the build machine either: a release strips fe9_host's debug map (`strip -S`, the
symbol table stays for the crash dialog), links the two helpers without debug map and with an
`@loader_path` install name, drops the bytecode and console scripts that the build's Python runs
leave behind, and then runs tools/windows/check_paths.py on the app with the checkout and $HOME
(as package.ps1 and package.sh do). A uv-managed Python as FE9_RELEASE_PYTHON fails that check
(uv writes its install folder into libpython and sysconfig); use the pinned python-build-standalone
archive. Rebuilt 2026-12-20 that way: .dmg 42 MB, no build paths, 600 frames from the disc ok.

## Linux package (AppImage)

```sh
FE9_RELEASE_KENNEY=<kenney_input-prompts_1.5.zip or the unpacked folder> \
tools/linux/package.sh --release
```

`--release` does on Linux what `make_app.sh -r` does on the Mac: it refuses a build with
embedded data (hostgen/data_mode.txt, `fe9_dol_ops`), `--mods` and `--icon` (the release has
the drawn icon, no game artwork), and bundles `usr/share/fe9/modbuilder/` (found by
modbuild.cpp through `$APPDIR`; AppRun sets APPDIR for the unpacked folder too):

* `python/`: python-build-standalone CPython 3.11.16 x86_64-unknown-linux-gnu install_only
  (release 20260901, SHA-256 `faa07585...` from its SHA256SUMS, checked), with the manylinux
  wheels Pillow 13.0.0 and numpy 2.4.6 (pip, binary only); no Tk, tests, headers or pip;
* `tools/`: the builder scripts, liblz10.so and libxxh64.so prebuilt (no compiler needed);
* `glyphs/`: the button glyphs pre-rendered from Kenney's Input Prompts (CC0, LICENSE.txt;
  `prerender_glyphs.py` uses rsvg-convert or resvg on Linux);
* `fonts/`: latin.otf = TeX Gyre Pagella Regular 2.501 (GUST Font License), jp.otf = Noto Sans
  JP Regular (Noto CJK Sans 2.004, OFL 1.1), each downloaded from a pinned URL and checked by
  SHA-256 (or FE9_RELEASE_FONTS), with their licenses.

Then it runs check_release.py over the AppDir (the bundled system libraries in usr/lib and the
bundled Python count as third-party) and writes dist/fepor-linux-x86_64.AppImage. The Linux
build of fe9_host has one Abseil table more than the Mac list held (the cumulative days before
each month, an unnamed compiler-made table; two runs, added to release_allow.txt).

Results 2026-12-20 (Linux x86-64, Garuda, RTX 4080): AppImage 79 MB (mod builder 205 MB
unpacked); check_release: no binary data of main.dol (25 runs in third-party libraries: SDL3,
the bundled Python, numpy, Pillow's libavif / libzstd). The disc build rebuilt byte-identically;
FE9_DUMP_DATA of an FE9_DATA_EMBED=1 build and the disc build differ only in 4 host code
pointers; regression 33/33 (disc build). From the AppImage with a fresh XDG_DATA_HOME and only
/usr/bin:/bin in PATH (no system Pillow): disc dialog (zenity), data from the NKit disc image,
mods window on the first start, all three mods built with the bundled Python, Restart Now
(the AppImage again, 3 mods active), an HD folder (7,334 textures) loaded, both mod menu
entries open the window; regression cases boot_nomovies, newgame_ui, save_status, late_enemy,
base_buy pass with the AppImage (FE9_REGRESS_BIN, FE9_NO_MODS_SETUP=1, the disc image).

## Windows package

```powershell
$env:FE9_RELEASE_KENNEY = "<kenney_input-prompts_1.5 folder>"
powershell -ExecutionPolicy Bypass -File tools\windows\package.ps1 -Release
```

`-Release` refuses a build with embedded data and `-Mods`, and bundles `modbuilder\` next to
fe9_host.exe: the embeddable CPython 3.13.17 from python.org (3.11 has no embeddable package after
3.11.9) with the wheels Pillow 13.0.0 and numpy 2.4.6, the builder scripts, lz10.dll and xxh64.dll
prebuilt, the button glyphs rendered from Kenney's Input Prompts (resvg) and the fonts of the Linux
package. Every download has a pinned SHA-256. Then check_release.py and check_paths.py (no paths of
the build machine) run over the folder, and dist\fepor-windows-x64.zip is written with one top
folder "Path of Radiance".

The zip ships the empty folder "Path of Radiance Data" next to fe9_host.exe: portable is the
default on Windows and Linux (Enzo, 2026-12-20), the Mac keeps ~/Library/Application Support.
Settings, mods, log and shader cache stay in it. The saves do not: `card_a` is always in the
user's profile (%APPDATA%\Path of Radiance, Linux: XDG; `fe9_save_dir`, app_mac.cpp), so that
deleting or replacing the game's folder never takes them along; saves from an earlier portable
start are moved there once, never over existing ones. If the folder cannot be written to (say, under
Program Files) the game uses %APPDATA%\Path of Radiance (Linux: XDG). An AppImage is a single file:
it makes the folder next to itself at the first start, unless `settings.ini` of an earlier version
is in the XDG folder (then everything stays there).

The builder runs without a console window in a job object, so Cancel and the end of the game stop
all its processes. fe9_host.exe has a manifest (UTF-8 code page, long paths): folders with
umlauts work. The game's fixed addresses are reserved first thing in main(), before a file dialog
loads DLLs there. release_allow.txt got 9 more runs, all reviewed: float literals that the
decompiled C spells out (text_8002FC64.c, text_8012B488.c) and the MusyX hall delay lengths.
