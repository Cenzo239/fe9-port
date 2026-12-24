# Mod menu in the game's style (branch `port-modmenu`, 2026-12-17)

The F1 mod menu ([MODS.md](MODS.md) "Mod menu and gameplay mods") is drawn like one of Path of
Radiance's own menus: the map menu's window, the gauntlet pointer, the game's font, button glyphs
and sounds, and it is fully usable with a controller. It opens from the map menu (entry **Mods**,
next to Rewind). The Dear ImGui window stays available as **Advanced View** (last entry of the
main page; `menu.style = classic` in settings.ini opens it first; its "Game-style menu" button
goes back). Model: the FE10 port's `port/rvl-extra/gamemenu.cpp` (RD repo, branch `port-plan`,
`docs/port/MOD_MENU.md`).

Code: `port/dol-extra/gamemenu.cpp` (drawing, art, font, navigation, controller), the pages'
rows next to their settings (`fe9_rows_*` in `mods.cpp` and `input.cpp`, row types in
`port/include/fe9/gamemenu.h`), the map menu entry in `rewind.cpp`, the controller hook in
`pad_dol.cpp`, screenshot compositing in `gx_aurora.cpp`, disc reads `fe9_dvd_read_disc`
(`dvd_dol.cpp`). Only port code; no game source changed.

## Opening it

| Where | How |
|---|---|
| map menu (player phase, free cursor, **Z**) | entry **Mods** between Restart and End |
| anywhere (title, map, talks, movies) | **F1**, the controller's Back / View / Select button (input.ini `menu = F1, back`), or **Start held 1 s** on the controller (a short Start reaches the game on release); again to close. No Guide / Share: on Windows they open the Xbox Game Bar (2026-12-20) |
| title screen's file menu (main list) | a line at the bottom right, "Mod Settings: Press Select or hold Start (F1) anywhere"; a click on it opens the menu (`fe9_title_menu_tick` from `fn_801D3D3C`, drawn by `gamemenu.cpp` `titleHint`; not in scripted runs unless `FE9_TITLE_HINT=1`). The file list has room for 6 entries only, so no real entry (Enzo, 2026-12-20) |
| FE9_PAD_CTL | `modmenu` (toggles, like F1) |

- **Name "Mods", not "Mod Settings"**: the map menu window has a fixed width (window style 0 of
  `fn_8008C1D8` takes the width of its fill texture, about 120 units, not the definition's
  `+0x50` width slot), and "Mod Settings" ran over its border. The help line of the entry and the
  menu's title say "Mod Settings".
- **No Select+Start hold** (as in the RD port): the GameCube controller has no Select, and the
  layout of input.ini leaves the modern controllers' Back/View/Select button unbound for the game,
  so it toggles the menu on its own (single press, as F1). Start stays the game's.
- The map menu entry uses the Rewind mechanism (MODS.md "Rewind"): a second copy of End's vtable
  (`lbl_8028706C`, 0x54 bytes) with name / help / state / select on host functions
  (`fe9_fn_register`), inserted before End in the new entry list of `lbl_8036737C`. The list is
  now `Unit, Guide, Options, Suspend, Rewind (hidden while rewind is off), Checkpoints (hidden
  while checkpoints are off), Restart, Mods, End`. Select
  returns 5 (close the map menu); the mod menu opens on the next frame, and the map is back at
  the free cursor when it closes. The entry is hidden (state 3) in a build without the menu.

## Look

Everything is the game's own art, read from the disc through the DVD layer (so a mod's overlay
file wins) and looked up as a texture-pack key first (`fe9_mods_find_texture`, mods.cpp: the
enabled mods by priority, honouring the texture category switches and F2), so the HD pack's 4x
images are used. The pieces were found with `FE9_TEX_DUMP` (the textures Aurora binds when the
map menu opens) and the keys mapped back to files with `tools/mods/texkeys.py`.

| piece | source | key |
|---|---|---|
| window top | `window/xinfo.tpl` image 43, 120x24 CMPR: silver ornament with the side lines; split at x 24/36/84/96, the straight double line between stretches, the centre piece keeps its size | `tex1_120x24_2c9d318c22dda387_14` |
| window bottom | image 44 (split 28/32/84/92) | `tex1_120x24_11ba2f7e1baa7fb0_14` |
| sides | image 45, 8x8 (mirrored for the right side) | `tex1_8x8_da62a797925558c8_14` |
| fill | image 46, 112x8 dark red with lighter ends: the 40 units at each end keep their size, the middle stretches; alpha 0xE0 (the game's window uses 0xB3, but over a whole-screen panel the map's own windows then show through the text), picture behind dimmed | `tex1_112x8_517b45ed8897f3de_14` |
| selected row | images 67 (40x24 I4 bar end, mirrored) and 68 (8x24 middle), tinted like the map menu's bar | `tex1_40x24_2a6ac432fa1119ae_0`, `tex1_8x24_18ebb9d14c7d66e2_0` |
| pointer | `window/route.tpl` image 19, the gauntlet (40x40), bobbing | `tex1_40x40_6f5019ff74d08490_14` |
| text | `Fonts/system.cms` (the map menu's font, line 21): with the sharp-font mod on its file and 4x sheets. ASCII only (UTF-8 punctuation mapped) | font sheets |
| button hints | `window/icon.tpl` image 0, row 1 (24-px cells: A 7, B 8, stick with up/down arrows 21, with left/right arrows 22). CI8, the key includes the palette hash, so the button-icons mod's glyphs show | `tex1_768x216_2c83cf274a7665cf_7d2db2e06e5d7d35_9` |
| sounds | `fn_801475FC(name, 100)`: SFX_SYS_WINDOW_OPEN1 / _CLOSE1, _CURSOR_WINDOW_MOVE1, _SELECT1, _CANCEL1, _MISS1 (names copied into game memory) | |

Changing a texture switch or a mod reloads the art at once (signature of the `textures.*` and
`mods.*` settings). Sizes are in picture units (the 4:3 picture is 448 units high, as the
GameCube's 608x448); the panel is at most 500 x 420 units, centred in the picture (letterbox
or the stretched picture with `graphics.aspect = stretch`).

Drawing: every frame the menu records its draw commands. With a window they go to Dear ImGui's
foreground draw list (RGBA textures uploaded through Aurora). The commands of the frame are also
kept for screenshots: the EFB read-back (FE9_PAD_CTL `shot`, FE9_SHOT) has no ImGui layer, so
`gx_aurora.cpp` hands them to the PNG writer thread, which paints them onto the picture on the
CPU (`fe9_overlay_composite`). Offscreen runs (`FE9_GFX=offscreen=WxH`, no ImGui at all) draw
the menu the same way, so it can be tested and screenshotted without a window.

## Pages and navigation

Main page "Mod Settings": Graphics, Textures (categories, sharp font, button
icons), Mods (Battle Model Settings and Regenerate Battle Models indented below their switch, or the switch greyed out with Generate Battle Models below it; Danger zone and its colour; Set Mod Folder (HD texture pack folder); Build HD Sharp Font and HD Button Icons while missing; Show Mod Folder),
Speed (turbo, scene speeds, instant text, auto-advance), Rewind and Checkpoints (with "Rewind Now" during the
player phase; MODS.md "Checkpoints"), Restart Chapter (MODS.md "Restart chapter"), Game Rules, Controls (every control with its keys, changed on the page "Change Control", P7_APP.md; "Reload input.ini";
Nintendo layout by label), Saves (export / import, docs/port/SAVE_TRANSFER.md), Updates (UPDATE.md; its release notes are Info rows with `scroll`, which can be selected so that they scroll), Advanced View. Each page is a list of rows (Section, Toggle, Choice,
Action, Info) built every frame by the file that owns the setting, so values are always current
and every change is saved to settings.ini at once (as in the ImGui window).

Controller (as PADRead builds it, so keyboard, controllers and FE9_PAD_CTL presses alike):
up/down (d-pad or stick) select with repeat, left/right change a value, A confirms / steps /
opens, B goes back, on the main page closes. The game gets no input while the menu (or the
Advanced View, or the rewind window) is open, and after it closes none until every button is
released: the B that closed the menu never reaches the game (`fe9_gamemenu_pad`, called from
PADRead after the scripted presses are added; this replaced the blanking in
`input.cpp fe9_input_pad`).

Mouse (game-styled menu; `gamemenu.cpp drawAndHandle`): while it is open the window's mouse
events go to `mouse.cpp`'s menu queue (`fe9_mouse_take_menu`), not to Dear ImGui and not to the
game (`fe9_gamemenu_blocking`). Hover selects the row under the pointer; a click on a row opens
it / toggles / steps it like A; a click on the value's left or right arrow changes it by one step
in that direction; a click outside the window goes back (on the main page: closes); clicks on
the scroll marks scroll; the wheel moves the selection; right click = back (B). The Advanced
View and the rewind window keep the ImGui mouse (`fe9_mods_gamemenu_mouse` is 0 there).

Test switches: `FE9_TRACE_MENU=1` (page / row changes, the art's keys and whether HD or disc,
the rows of every page once), `FE9_MENU_PAGE=<title>` (open on a page).

Page changes draw the new page in the same frame (`fe9_gamemenu_frame` runs `drawAndHandle`
a second time without input): before, the frame of an open / back had no draw commands and the
whole menu vanished for one frame, a visible flicker on every page change.

## Regression programs

`tools/port/regress.py` reached End in the map menu with `down*4` (Unit, Guide, Options,
Suspend, End; Rewind is hidden while rewind is off). With Mods before End they now use `up`
(the map menu wraps to its last entry, End), which works whatever is inserted.

## Tests (2026-12-17, offscreen 1280x960)

| Test | Result |
|---|---|
| map menu, no mods (`FE9_MODS=off`) | Unit, Guide, Options, Suspend, Restart, Mods, End; Mods opens the menu (disc art) |
| main page -> Graphics -> back -> Map -> Danger zone On -> B, B | `map.danger_zone = on` saved, map back at the free cursor, map menu works again |
| `modmenu` (F1 path) -> B | opens and closes; the B does not reach the game |
| with the user's mods (HD pack, sharp font, battle models; FE9_MODS_DIR read only) | window art, gauntlet, font and glyphs HD; Textures -> Other = Original switches the menu's own art to the disc images at once, back to HD |
| Mods page, Speed page | rows and values as in settings.ini |
| `regress.sh -j 2` without mods (ref from `port`) | 24/24: 23 PASS, late_enemy FLAKY (first run: enemy phase screenshot 16.4 off, rerun passes; it is one of the programs whose map menu path changed to `up`) |
| `ninja`, host build, `host_tu.py check` | main.dol OK; 0 errors; 950 + 2619 ok, 0 fail |

## Open points

- The mouse was checked offscreen through the test commands (`mouse`, `click`, `wheel`,
  `rclick`), not with a real pointer: hover on the Speed row, click opened the page, wheel, two
  clicks on the right arrow (Battle animations: Game option -> Always on -> Always map), clicks
  outside back and close (screenshots mm_*).
- Base / preparation menus have no entry (F1 / Back work there).
- The help area holds two lines; longer help texts are cut.
- The font has only ASCII glyphs loaded (all texts of the menu are English ASCII).
