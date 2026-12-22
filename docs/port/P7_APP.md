# P7: the Mac app (input, disc, bundle)

Status (2026-12-02): **`Path of Radiance.app` builds, starts from the player's own disc image or
extracted disc, and reaches the title screen with sound; keyboard and game controllers drive the
game.** Model: the RD port's Mac app (fe10-decomp `docs/port/MAC_APP.md`, `INPUT.md`,
`tools/macos/make_app.sh`, `port/rvl-extra/gamesetup.cpp`, `input.cpp`), reduced to a GameCube
controller and without the mod menu.

## Building

```
tools/port/host_build.sh --aurora "$HOME/Documents/Coding/RD decomp/deps/aurora" -j 8   # build/port-gfx/fe9_host
tools/macos/make_app.sh            # -> dist/Path of Radiance.app (26 MB, ad-hoc signed)
```

`make_app.sh` copies `build/port-gfx/fe9_host` into the bundle, copies the Homebrew libraries it
needs (SDL3, libpng, zstd, FreeType, Abseil, Brotli) into `Contents/Frameworks` and rewrites their
references (`tools/macos/bundle_dylibs.py`), draws the icon (`tools/macos/make_icon.py`, pure
Python, original artwork: a sword in a ring of light, no game assets), writes `Info.plist`
(`NSHighResolutionCapable`, `GCSupportsControllerUserInteraction`) and signs ad hoc. **The bundle
holds no game data.** The executable does contain tables generated from the builder's main.dol
(as every fe9_host build), so a built app is for the builder's own use (THIRD_PARTY.txt says so).
`dist/` is ignored by git.

## First start: the disc (`port/dol-extra/app_mac.cpp`)

Inside an `.app` (executable under `*.app/Contents/MacOS/`) and without a command-line argument,
the files root comes from, in order: `FE9_DISC`, `disc` in `settings.ini`, or a dialog:
"Choose Disc Image…" / "Choose Extracted Folder…" / "Quit" (CFUserNotification + the standard
open panel through osascript). Accepted:

* a GameCube disc image in ISO format (`.iso` / `.gcm`, NKit `.iso` too): read **in place**,
  nothing extracted (`dvd_dol.cpp`: boot.bin, FST at boot.bin 0x424/0x428, files at their disc
  offsets);
* a compressed image (`.ciso`, `.gcz`, `.rvz`, `.wia`): also read in place, through nod
  (`disc_image.cpp`, `port/nod.cmake`). The mod builder gets nod's path from the app (`--nod`,
  `tools/mods/gcdisc.py`). Test: `tools/port/test_disc_formats.py`;
* not an image whose end is missing (an interrupted copy): `DiscImage::open` compares a compressed
  file with the size its header gives, `DiscImage::complete` looks for the end of main.dol and of
  the last file of the FST. An image without the unused end of the disc is fine;
* an extracted disc: the folder with `files/` and `sys/` (Dolphin "Extract Entire Disc"), its
  `files/` folder, or a folder with `DATA/files`.

Checks: game ID `GFEE01` (other regions named in the message) and the SHA-1 of main.dol
(`9d00d7d4…`, the US release this port is built from; in an image the DOL is hashed from
boot.bin 0x420 and its header). The path is stored absolute. If it stops working (moved, deleted),
the dialog comes back with the reason. Automated runs (`FE9_RUN_SECONDS`, `FE9_QUIT_FRAME`,
`FE9_PAD_SCRIPT`, `FE9_INPUT_SIM`, `FE9_SHOT`) never show a dialog: no usable disc -> exit 2.

Note: when the disc lies in `~/Documents` (or Desktop / Downloads), macOS asks once whether
"fe9_host" may access that folder; the player answers it.

Outside a bundle nothing changes: `fe9_host [FILES_DIR | DISC_IMAGE]`, default
`orig/GFEE01/files` (a disc image works there too).

## User directory

`~/Library/Application Support/FE9Port` (`FE9_USER_DIR` overrides):

| file | |
|---|---|
| `settings.ini` | `disc = …`, `fullscreen = 0` (start in a window; default fullscreen) |
| `input.ini` | controls (below), written with the defaults when missing |
| `card_a/` | memory card A, GCI folder (P6_CARD.md; Dolphin saves can be copied in) |
| `fe9.log` | the app's console output (`FE9_LOG=stderr` keeps it on the terminal) |

App defaults: `FE9_GFX=metal` (window), CoreAudio output (`FE9_AUDIO` as before); every
`FE9_*` variable still works for tests.

## Window

* Size: the largest half-step multiple of 640x480 that fits 90 % of the main display's usable
  area (1440x900 -> 960x720 points, 1920x1080 -> 1280x960). Aurora renders at the Retina pixel
  size (960x720 points -> EFB 1920x1440, sharp text).
* Aspect: `VILockAspectRatio(4, 3)` + `AuroraSetViewportPolicy(AURORA_VIEWPORT_FIT)`: the content
  framebuffer stays 4:3 and is letterboxed in any window or display shape (checked: a 1280x720
  surface gives a 960x720 picture, not a stretched one).
* Fullscreen is the default (2026-12-20); Cmd+F, Cmd+Return or F11 toggle and `settings.ini
  fullscreen` keeps the choice (Alt+Return too outside macOS). Escape is B since 2026-12-22 and
  no longer leaves fullscreen. Closing the window quits. The setup
  pages of the first start are never fullscreen (RELEASE.md).
* Title "Fire Emblem: Path of Radiance" (`(fe9_host)` outside the app).

## Input (`port/dol-extra/input.cpp`, `pad_dol.cpp`)

Keyboard and every connected controller (SDL3 gamepads: Xbox, PlayStation, Switch Pro, MFi, …)
drive GameCube controller 1 together; 2-4 are unplugged. SDL state is read on the main thread
after every `aurora_update` into a snapshot; `PADRead` (game thread) turns it into a `PADStatus`
with the bindings. Hot-plug: new controllers are opened on the next tick.

GameCube layout: A, B, X, Y, Z, Start, d-pad as buttons; L/R analog (0..210 raw, the SDK's
`PADClamp` makes it 0..150) with the digital click above 90 % travel; main stick and C-stick
analog (raw +-87 / +-74, clamped by the game's own `PADClamp` call, which is now the SDK's
algorithm instead of a no-op).

| GameCube | keyboard (since 2026-12-22) | controller (by letter) |
|---|---|---|
| A | X, Space, Return, keypad Enter | south (Xbox A) |
| B | Z, Backspace, Escape | east (Xbox B) |
| X / Y | C / E | west / north |
| Z | M | right shoulder button |
| L / R | Q / 3 | left / right trigger (analog) |
| Start | P | Start / Menu |
| main stick | W A S D; off the map the arrow keys too | left stick |
| map camera (port) | arrow keys | - |
| C-stick | I J K L | right stick |
| d-pad | T F G H | d-pad |

**Camera keys** (`cam_up` ... `cam_right`, the arrow keys): while the player moves the map cursor
(free cursor, move target) they move the camera target in the screen's directions
(`fe9_mouse_pan`, `fe9_mouse_cursor_after`) and the cursor stays. When the cursor changes its cell
the game's camera takes over again; a button pressed while the cursor is out of the picture brings
the view back to it. If the mouse placed the cursor last, the cursor follows the tile under the
resting pointer. In menus, in target choice and everywhere else they are the control stick, and with
`settings.ini input.arrows = cursor` (Controls page "Arrow keys (map)") on the map as well.

**Changing keys**: mod menu, page Controls: one row per control, Confirm opens "Change Control"
(remove an input, add one by pressing it, default). An input belongs to one control: adding it takes
it from the other. The last key of A, B, the cursor directions and the mod menu cannot be taken
away; Escape, a click or 8 s without input cancel the waiting. Keys are shown as printed on the
player's keyboard layout and stored by position (SDL scancode names).

**Older files**: a file without `layout = 2` is from before the WASD layout. If its keys are the old
defaults it gets the new ones (controller and mouse parts stay; the old file is kept as
`input.ini.old`). If any key was changed, all keys stay and only Escape is added to B when free.

Nintendo-layout controllers count by label (`pad_labels = label`, default): the button printed
A is A wherever it sits (Switch Pro: the right face button). `pad_labels = position` turns that off.

`input.ini` (`FE9_INPUT_CONFIG` overrides the path): one line per control (`a b x y z l r start
dpad_up dpad_down dpad_left dpad_right stick_up stick_down stick_left stick_right c_up c_down
c_left c_right fullscreen turbo menu rewind danger cam_up cam_down cam_left cam_right`), comma-separated alternatives: SDL key names (`X`, `Space`, `Left
Shift`, `F11`), controller positions (`south east west north back guide start leftstick rightstick
leftshoulder rightshoulder dpup dpdown dpleft dpright misc1 paddle1-4 touchpad`), axes (`leftx+
leftx- lefty+ lefty- rightx+ rightx- righty+ righty- lefttrigger righttrigger`); `deadzone = 0.25`.
Cmd+key never reaches the game (macOS shortcuts).

`FE9_PAD_SCRIPT` / `FE9_PAD_REPEAT` keep working unchanged (ORed into channel 0; headless builds
have no devices).

### Mouse (`port/dol-extra/mouse.cpp`)

Modelled on the FE10 port's mouse (RD `docs/port/INPUT.md` "Mouse"), with PoR's functions.
Positions are taken in the 4:3 picture (Aurora's letterbox removed); the menus' 2D space and the
map's pixels are the frame buffer (608x448 in PoR), stretched over the picture.

* **Map**: the map cursor follows the tile under the mouse; a left click puts it there and gives
  A one frame later, a right click is B. The tile pass of the marked-area draw (`fn_80049E24`)
  leaves its view matrix and the GX projection; the cursor tick (`fn_800F2174`: free cursor,
  move target, target choice) asks for a tile: each tile quad at its corner heights
  (`fn_8002300C`) is projected and hit-tested. While the mouse placed the cursor the camera stays
  where it was and slides only when the cursor nears the edge of the picture; the d-pad / stick
  hands it back to the game. A click off the map does nothing.
* **Target choice** (Attack, staves, Trade, Steal, ...: `fn_8002F0D0` with the candidate list
  `lbl_802EF4E0`): only candidate tiles take the cursor; a click on another tile is dropped.
* **E_Menu menus** (unit commands, item lists and their action menus, the map menu, any other
  E_Menu; `fn_80024DE4` moves their cursor): hover selects the entry under the mouse, a click selects and
  confirms it, a click beside the entries is dropped. An entry is the highlight `fn_80025068`
  draws on it: its node's y, the definition's row height (`v20`), the menu's width.
* **Other screens with the menu gauntlet** (`fn_8008BF68`): the gauntlet chase of the FE10 port:
  d-pad steps until the gauntlet points at the row under the mouse (row height / column width
  learnt from its steps), then the click is given as A. A click beside the gauntlet's row is a
  left / right chase (Yes / No prompts; on Configuration one value step toward the click per
  click). A step that does not move the gauntlet stops the chase; that step is not tried again
  (a click that would need it is a plain A) until the gauntlet moves.
* **Screens with their own cursor** (2026-12-17): the screen tells `mouse.cpp` where its entries
  are, and the mouse moves the game's own cursor there (hover) or there and then A (click); a click
  beside the entries of such a screen does nothing. Three ways:
  - *target sets* (`fe9_mouse_targets`, helpers `fe9_mouse_rows` / `fe9_mouse_cells` /
    `fe9_mouse_emenu`): the draw function reports one rectangle per entry and the cursor index;
    `tsteer()` presses one d-pad step at a time toward the entry (direction from the rectangles,
    along the list when the entry is scrolled out), then gives the click as A. Used by: the
    base command menus of the window classes (`fn_8013DD90`), the Outfit command menu (two
    columns, `fn_80176BB4`), scrolling item lists (shops, convoy, List: `fn_80142C00`), unit
    inventories (`fn_80163728`), support partners (`fn_80181454`), Info conversations
    (`fn_801D1F28`), skill grids (`fn_80135AC0`), Choose Units (`fn_801302F4`), Award Exp / skill
    lists (`fn_8017AC8C`), Yes / No and other choice prompts (`fn_8013C600`: every label), forge
    stat cells and OK (`fn_80133230`), map Trade (both sides' eight slots, `fn_800ACD18`).
  - *direct pointing* (`fe9_mouse_at_win` + `fe9_mouse_grid` + `fe9_mouse_pick`): unit / item
    grids of the base and preparations (`fn_80139E88`: Outfit, Award Exp, Support, Items units)
    set their cursor straight to the cell under the mouse (window matrix from `fn_8013F3D0`).
  - *steering* (`fe9_mouse_at` + `fe9_mouse_steer`): the file menu's lists, save slots and
    questions with choices side by side (difficulty, random / fixed growth, the chapter choice;
    `fn_801D3D3C`; an entry is its whole frame, also when New Game is the only one, 2026-12-20),
    Configuration (`fn_801AA228`: rows; a click on a value steps the cursor to
    that value, left / right as needed; the three volume bars are set to the clicked point).
* **Status screen** (`fn_800888A4` / help `fn_80088300`): a click left / right at the picture
  edge turns the page, the wheel shows the previous / next unit, a click on an entry (stat, item,
  skill, weapon rank, class, ...: the game's help table `lbl_80288FE8`) opens its help; while
  the help is open, hover / click move it to the entry under the mouse; right click (B) or middle
  click (Y) close it. (The help table was read as big-endian floats on the host: the help box and
  its gauntlet sat in the top left corner; `tools/port/data_layouts.txt` now swaps it.)
* **Mod menu (F1, game-styled)**: see MOD_MENU.md "Mouse".
* **Wheel**: one d-pad step up / down per notch in menus and lists (not on the map cursor);
  number entries that count with up / down (Award Exp amount, shop counts) count with the wheel.
  A click near the left / right edge of the picture on a screen where nothing takes the mouse
  presses left / right (pages of the status screen).
* **Tutorial demonstrations** (`lbl_80367110 & 0x20`: E_PadActor `fn_80127700` plays the pad):
  the mouse points at nothing and a click is a plain A, which the game wipes like the pad. With
  the map's input lock (`& 0x80`, also on under screens above the map) the map cursor does not
  follow the mouse. (The FE10 port's prologue tutorial hung when the mouse moved
  the cursor during such a demonstration.)
* **Buttons** (mouse alone from the title to the end): left = A after pointing, right = B,
  middle = Y (map: status screen of the unit under the cursor; status screen: help), back side
  button = X (map: next unit), forward side button = Z (map menu; a click on an empty tile opens
  it too), right button held 0.6 s = Start (skip scenes and movies, prep: Begin now?, map:
  Start's menu). Talk and scenes advance by left clicks (A). L / R have no mouse default (the
  keyboard's Q / 3); `input.ini` can bind any of them: `Mouse Left`, `Mouse Middle`, `Mouse
  Right`, `Mouse Back`, `Mouse Forward`, `Mouse Hold Right`. An input.ini that does not name a
  mouse button gets its default above (old files keep working and gain the new buttons).
* Settings: `settings.ini` `input.mouse = on|off` (off: no pointing at all; the mouse buttons
  are then only what `input.ini` binds them to),
  `input.mouse_hover = on|off` (off: only clicks move cursors); both on the Controls page of the
  mod menu (F1). While the mod menu is open the mouse belongs to it.
* `FE9_TRACE_MOUSE=1`: picks, menu hits, target sets, the gauntlet chase.

| mouse | game |
|---|---|
| move | map cursor to the tile; menus / lists / grids: cursor to the entry (hover) |
| left click | there, then A; on no entry of a pointing screen: nothing; picture edge on pagers: left / right |
| right click | B |
| hold right 0.6 s | Start |
| middle click | Y |
| back / forward side button | X / Z |
| wheel | up / down (lists, unit switch on the status screen, counts) |

Test commands (`FE9_PAD_CTL`, positions in pixels of a 640x480 picture): `mouse X Y`,
`mousetile X Y | NAME` (onto a map cell / living unit, where the map camera shows it; NAME as
`FID_IKE`), `click [X Y]`, `clicktile X Y | NAME`, `rclick`, `mbutton N [HOLD]` (2 middle, 3
right, 4 back, 5 forward; `mbutton 3 60` = hold right), `wheel N`. `FE9_MOUSE_SDL=1` (window
runs) sends them as SDL events through the window (`fe9_input_push_mouse`): the whole path
aurora_update -> `fe9_input_event` -> letterbox -> mouse.cpp.

Checked (2026-12-17, offscreen 640x480, prologue, `FE9_PAD_CTL`): hover moves the map cursor
(camera stays; near the edge it slides), a click on Ike selects him, a click on a move target
moves him, hover / click / wheel on the unit menu (Attack / Shove / Items / Wait), a click on an
item opens its action menu, right clicks back out to the free cursor, Attack on Boyd by clicks
with only the candidate tile taking the cursor (hover and clicks elsewhere dropped), map menu by
a click on an empty tile, "Use the tutorials?" and "Suspend?" answered by clicks; the prologue
tutorial (Yes) with ~90 random mouse moves and clicks: the demonstrations ignored the mouse and
the chapter went on.

Checked (2026-12-17, second pass, offscreen 1280x960; screenshots looked at): file menu hover
(Extras / Delete File), click Restart Chapter, save slot hover; mod menu (above); base (Enzo's
late save): base menu, Manage submenu, Outfit unit grid hover (Zihark) and click (Mia), Outfit
command menu (hover Equip, click List), List rows hover / wheel, Support unit grid, Info list
hover, Award Exp unit grid (click on a unit; click below the grid dropped), Award Exp amount by
the wheel (ch10_base); preparations (ch04_prep): menu clicks, Choose Units hover / click (toggle)
/ wheel, Items unit grid, held right -> Start -> "Begin now?" with Yes / No as a target set;
map (ch04_t1_suspend): map menu -> Options by click, Configuration hover on rows, click on a
value (Game Speed Normal / Fast, Animation Off), middle click on Ike -> status screen, click on
Str / hover over the items -> their help with the gauntlet on the entry, edge click -> page 2,
click on Capacity -> its help, wheel -> next unit (Titania).
SDL path (`GFX=metal`, `FE9_MOUSE_SDL=1`, a real window): motion, left / right / middle button
down and up and the wheel pushed with SDL_PushEvent arrive through `fe9_input_event` with the
same picture positions (title -> file menu by click, wheel on the prompt, right click back).
Prologue again with the tutorials (Yes; `FE9_RNG_SEED=1`) and 110 random moves / clicks / right
clicks / wheel notches: eight demonstration segments ran with the mouse ignored, the chapter
went on to the next player phase.
Checks on this state: `ninja` main.dol OK, host build 0 errors, `host_tu.py check` 950 + 2619
ok / 0 fail, `regress.sh -j 2` without mods 24/24 PASS (save_status unchanged: the help box is
not opened there), with the user's mods (HD pack, FE9_MODS_DIR read only): map menu -> Mods by
click, hover / click / wheel / right click in the mod menu, the mouse back on the map after it.
Not done: Award Exp / shop amount arrows by click (the wheel counts; a click is OK), forge name
entry by mouse (keyboard grid: chase only), the battle forecast's weapon arrows (the forecast
takes left / right from the edge clicks), the world map / Guide / Extras by pointing (clicks are
A, wheel, chase). Not tried with a real window and trackpad.

### Test hooks

* `FE9_PAD_CTL` `key NAME [N]`: the same from a running program; `cam` logs cursor and camera.
* `FE9_INPUT_SIM="F:NAME[:N];..."`: input NAME (binding syntax) held from PADRead F for N reads.
* `FE9_VPAD=xbox|switch` + `FE9_VPAD_PRESS="F:POS[:N];..."`: an SDL virtual controller with that
  controller's USB ids, pressing physical positions (the whole controller path: hot-plug, labels,
  bindings).
* `FE9_TRACE_INPUT=1`: hot-plug and every change of the controller state.

## Verification (2026-12-02)

* App: `FE9_DISC=<NKit .iso> FE9_INPUT_SIM=700:Return FE9_SHOT=2500 FE9_QUIT_FRAME=2520
  "dist/Path of Radiance.app/Contents/MacOS/fe9_host"` (window, Metal): disc accepted (ID + DOL
  hash), title screen at frame 2500 rendered at 1920x1440 (Retina 2x of 960x720), WAV: game SFX
  at ~18 s (peak 10413), title ambience from ~36 s (peak 7921), no clipping.
* Disc image backend: every one of the 4077 files read from the NKit image equals the extracted
  file; a headless run from the image boots like one from the folder.
* Input: `FE9_INPUT_SIM` Return / `start` / Space drive warning -> title -> Start -> the memory-card
  file creation; virtual Xbox controller: south = A (0x0100), east = B (0x0200), left stick =
  -87, right trigger = 210 + R click; virtual Switch Pro: south (printed B) = B, east (printed A) =
  A; remapping `start = P, north` in input.ini: P gives Start, Return no longer does.
* Disc checks: a non-disc file and a folder without files/sys are refused with the message;
  `../extracted` and `../extracted/files` are accepted.

## Open

* The first-start dialog was not clicked through in a test (it needs a person); its parts
  (osascript panel, CFUserNotification, the checks) are the RD app's, the checks are tested
  through `FE9_DISC`.
* Fullscreen was toggled by code only; on screen it shows in its own Space, which the test's
  screen capture does not see. The letterbox is checked on an offscreen 16:9 surface.
* No rumble (`PADControlMotor` is a no-op).

## Round 2 (2026-12-02, paused): end-to-end check of the app, frame pacing

Test (scratchpad `bin/apptest.sh ng`): `dist/Path of Radiance.app` from the current `port`, disc
from the NKit `.iso` via `FE9_DISC`, own user dir (`FE9_USER_DIR`, `FE9_CARD_DIR`), Metal window,
CoreAudio with `FE9_AUDIO_TAP=<wav>`, `FE9_FRAME_STATS=1`, new game to the chapter 1 player phase
by pad script (A every 30 reads), quit at frame 8600; `/usr/bin/time -l` around it. The app log
goes to `<user dir>/fe9.log`, not to stderr.

* Before: 24-50 fps (600-frame means 23.8-51.9), CPU ~105-110 %. `sample` of the game thread:
  half of it in `_sigtramp`: the literal GX pipe stores `*(volatile f32 *)0xCC008000 = x;`
  (182 files, e.g. 180 in the text renderer `fn_8000E7FC`) went through the store fault of
  os_min.cpp one vertex component at a time.
* Fix: host_tu.py prepass `wgpipe-call` rewrites them to `fe9_wgp_1/2/4/f(x)` (fe9/wgpipe.h ->
  `fe9_wgpipe_write`); the sprite list head of `fn_80009008` converted once; hot `getenv`
  calls in gx_aurora.cpp cached (`FE9_ENV_ONCE`).
* After: 59.1-59.7 fps for every 600-frame window from frame 1200 to 8600 (frame time
  histogram per window: ~70 % 14-18 ms, ~25 % 18-22 ms, one 65-68 ms frame about every 10 s,
  no 22-50 ms frames); CPU 113-118 % of one core (user 39 s, sys 131 s over 147 s: the sys
  share is fault rebases and the OS layer's thread hand-offs). Audio: device underruns 0, game
  underruns 9 (1440 frames, all at the start), WAV tap 146 s, peak 28420, no clipping.
* New tools: `FE9_FRAME_STATS=1` (gx_aurora.cpp: histogram + CPU per 600 frames and at
  FE9_QUIT_FRAME), `FE9_AUDIO_TAP=<wav>` with CoreAudio and an underrun summary at exit
  (snd_output.cpp; FE9_QUIT_FRAME now stops the audio output so the WAV is complete),
  make_app.sh warns when the binary is older than the last commit or the last build failed.

Next: the save-load path in the app (`apptest.sh load`: base menus, Status) was not run yet;
the periodic ~66 ms frame (every ~10 s); the 18-22 ms share (59.94 Hz VI alarm against the
60 Hz display); the high sys time (rebases on the map, see P4_GFX round 9); the first-run
dialog still needs a person.

### Round 3 (2026-12-02): save-load in the app, the periodic long frame, CPU

* Save-load path in the packaged app (`apptest.sh load`: a copy of a save in a scratch card dir,
  title -> Load -> base menus -> Manage -> Status pages 1-3; quit at frame 6600): runs through,
  59.9 fps in every 600-frame window after the load, device underruns 0.
* The ~66 ms frame every ~10 s (round 2) was the test hook: `FE9_SHOT` encodes the PNG on the
  game thread two frames after each shot (the long frames were exactly shot + 2, every 300 /
  500 frames). Without `FE9_SHOT` the app has none (worst frame 20-21 ms after the load).
  `FE9_FRAME_STATS=1` now also logs every frame over 45 ms by number.
* CPU / sys time: two game worker threads (`fn_800B47F0`, `fn_800B50E4`, prio 16 like the main
  thread) loop around `OSYieldThread` and yield to each other while the main thread waits for
  the retrace; every yield was a pair of pthread hand-offs. `OSYieldThread` now waits up to
  250 us (CPU lock released, interrupts still polled) after 64 yields without an interrupt
  delivery or wakeup. Title 110 % -> 17 % CPU, chapter 1 map 115 % -> 28-35 %, same frames
  and screenshots (A/B with `FE9_NO_YIELD_IDLE=1`). Fault rebases: see P4_GFX round 11.
* Frames now use the game's 608x448 EFB (P4_GFX round 11): no black bands right / bottom.
* 20-minute soak (scratchpad `bin/soak.sh 20`): packaged app at fa459cad, movies on, new game
  with A every 30 reads (opening, s01 and chapter movies play, prologue, chapter 1 talk, player
  phase; it ends up toggling Equip in an item menu for the second half). 72000 frames in
  1265 s: 0 device underruns, 62 game underruns (9920 frames). Most 600-frame windows run at
  59-60 fps, the movie windows at 30 fps, and the long frames are the FE9_SHOT frames plus
  loads. RSS 1.0 GB at 6 min, 1.8 GB at 19.5 min (peak 2.2 GB max resident, 2.9 GB peak
  footprint), still rising while it sat in a menu: a leak to find (Aurora texture handles /
  per-frame allocations are the first suspects).
* Base menu: "Support" (and "Info") now pulse between dim and bright green (colour 0x13,
  `fn_8018D900`) when a conversation is available. In a still screenshot they can look greyed
  out. Before a8959cf1 the partner count read as 0, so no support was ever found and the
  label stayed plain white.

### Round 4 (2026-12-03): memory, underruns, texture binding

* Memory growth: the GXTexObj / GXTlutObj host tables (gx_aurora.cpp) gained an entry for every
  copy or re-init of a stack or draw-node object, about 6000 a second (1.3 M entries, a 128 MB+
  block after 3 minutes). Now there is one entry per game object address, and an entry that is
  replaced is retired for two frames before reuse (queued draws may still name it; overwriting
  in place lost the item window panel on the map). The tables are deques (stable pointers), and
  the bound texture objects are kept by value (the fe9_GXLoadTlut crash). 20-minute soak at
  48a1517c: RSS flat at about 450 MB (was 1.0 -> 1.8 GB).
* Game underruns: the soak's underruns followed the FE9_SHOT frames (PNG encoding on the game
  thread); PNGs are now encoded on their own thread, and the AI lead is at least 6 blocks
  (30 ms). Packaged app, 8 minutes without screenshots, movies on: 13 underrun events, all in the
  first seconds (start-up) and at the opening movie start (the THP 48 kHz rate switch restarts
  the FIFO); none during play.
* The base "Would you like to save?" box was drawn at scale 2 (found with a vertex trace: local
  box coordinates fine, node matrix scale 2.0 from fn_80009D74 called by fn_801DCD3C): the drafts
  fn_801DCD3C and fn_801D15D4 called fn_800067BC (mode, start, end, time, duration) with stray
  int arguments (registers r4.. on the console, ignored there), which shifted the floats on the
  host. Fixed in a3956704; regress base_save reference re-accepted.
* Load-time underruns: during loads the game thread faults constantly (fault rebase), so the
  preemption signal (SIGUSR2) mostly landed inside the SIGSEGV handler and was declined
  (FE9_TRACE_PREEMPT=1: 729 of 800 declines in _sigtramp on the save load); the AI / ARQ
  interrupts waited for the whole 1.7 s load frame (7040 silent frames). Now the rebase
  handler polls when the timer asked for it and the faulting pc is game code (SIGSEGV / SIGBUS
  unblocked meanwhile), and a declined preemption retries after 0.3 ms (07ac1ca2). That let
  the Restart Chapter burst of DVD completions overflow the file cache ring again (stall), so
  dvd_dol.cpp now hands out at most one completion per game-thread yield / blocking wait
  (514ffc5c). App, save load with movies on (Restart Chapter path): 3 underrun events / 480
  frames (was 7 / 7040), 59.9 fps; new game 4 minutes: 3 short events; regress.sh all 9 pass.
* Start / rate switch: the audio output waits for two queued frames after boot and after the
  THP 48 kHz switch (bca92d33): no start-up underruns.
