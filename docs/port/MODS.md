# Mods: HD textures, sharp font, file overlay

Branch `port-mods` (worktree `decomp-mods`). Same scheme as the FE10 port's mod layer, reduced to
what the HD pack needs. No game data in the repository: the upscale work folder
(`../upscale/`), the mods folder and all PNGs stay outside (tools/guard refuses them).

## User folder

`<user dir>/mods/<mod>/` (user dir `~/Library/Application Support/FE9Port`, `FE9_USER_DIR`;
`FE9_MODS_DIR` overrides the mods folder, `FE9_MODS=off` turns mods off):

```
mod.ini                       [mod] name, description, priority
textures/<category>/tex1_*.png   portraits, illustrations, icons, labels, fonts, other
files/<disc path>             replaces a disc file (DVD overlay, e.g. files/Fonts/talk.gcf)
```

`settings.ini`: `textures.<category> = hd|original`, `mods.<mod> = on|off`. F2 flips all
texture categories between HD and original (saved). `FE9_TEX_FLIP=N,M` flips at frames N, M
(tests).

## Texture keys

Aurora's replacement naming (Dolphin scheme): `tex1_{w}x{h}_{texhash}[_{tluthash}]_{fmt}`,
XXH64 seed 0 over the base level's GX bytes, tluthash over the palette range the image uses.

- `tools/mods/texkeys.py` → `build/mods/texkeys.tsv`: every TPL image found by content (magic,
  also files without extension and entries of `.cmp/.pak` packs) and every font sheet
  (`Fonts/*`, fonts in `system.cmp`). 10,841 images, 7,383 distinct keys. The `png` column
  carries the file extension where two files share a stem (`window_back.cms_0` /
  `window_back.tpl_0`).
- `FE9_TEX_DUMP=DIR` makes Aurora dump every bound texture without a replacement;
  `tools/mods/check_dump.py texkeys.tsv DIR` compares. Result (7 regress scenarios): 517 of 517
  disc textures matched (CI8 192, CMPR 212, I4 50, RGB5A3 46, IA4 9, IA8 4, RGB565 2, RGBA8 1,
  I8 1). Unmatched dumps are runtime textures: I8 304x224/608x448 movie frames, I4 text strips
  and half-written buffers.

## HD pack

Upscale work folder `../upscale` (scripts there, models and venv reused from the FE10 project):
`scripts/extract_keys.py` (one PNG per key) → `scripts/full_run.sh` (4xNomos8kDAT 4x,
`face_ctx.py` for `Face/`) → `scripts/face_post.sh` (fix_face_parts, open_face_holes,
refeather_face_parts, fix_hole_rims, smooth_part_silhouette, match_part_borders, seam_audit)
→ `scripts/make_pack.sh` (`tools/mods/build_pack.py`, symlinks).

Map terrain fixes (2026-12-17, prologue map review), repaired copies in `../upscale/work/hdfix/`:
- `tools/upscale/fix_intensity.py`: GX I4 / I8 textures carry the intensity in R, G, B and A.
  The terrain blends two ground textures with I4 masks whose colour channel is the factor;
  `up_pt.py` bled RGB under alpha 0 like for any sprite, so the mask spread up to 64 source
  pixels past its edge with straight cut-offs (prologue: a second, blurrier ground patch with a
  hard line above the flowers). Repair: R = G = B = A of the existing output (62 terrain keys).
  `up_pt.py` now detects R = G = B = A inputs and writes them that way.
- `tools/upscale/cutout_up.py`: the 64x64 foliage sheets (flowers, tree leaf sprites; 1-bit
  CMPR alpha, drawn with alpha compare >= 128, no blending) came out of DAT as hard crosses and
  high-contrast noise. Now bicubic RGB (bled) mixed with 35 % of the DAT output (flowers: 0 %),
  alpha = bicubic of the original alpha + Gaussian 1.2 px, so the cut-out contour is the round
  shape the original's bilinear filter gave, without stair steps (16 keys). Silhouette edges
  stay aliased per screen pixel: Aurora has no alpha-to-coverage, MSAA does not smooth alpha tests.
- Upscaled CMPR textures (`..._14.png`) carry alpha noise around the original's 1-bit values:
  1..5 where it is 0 (most cut-outs are drawn with alpha compare > 0, so the holes were filled:
  Ike's frayed cape hem in battle became smooth) and 240..254 where it is 255 (speckles). About a
  fifth of the pack's `_14` textures have cut-outs, nearly all of them with this noise (all 147 of
  the battle models'). Aurora
  sets alpha < 32 to 0 and >= 240 to 255 when it loads such a replacement
  (`port/aurora/patches/0008-cmpr-replacement-alpha.patch`); the pack stays as it is.

PoR portraits: base 0 with alpha-0 holes, mouth 1-6, eyes 7-9 and 10-12, 13 = 64x64 mini
portrait (not in `L_` files). `face_ctx.py` detects this layout.

Hand-picked sets come first: `tools/mods/textgfx.py` with `textgfx_labels.json` (70 English
labels re-set with system fonts; written by `label_spec.py`), the icon sheets
`window/icon.tpl` through 4x-Fatality-MK2.

Result: 7,334 of 7,383 keys (portraits 4,135, other 2,953, illustrations 174, labels 70,
icons 2). Missing: the 49 font sheet keys (Fonts/ and the fonts in system.cmp): the sharp
font mod replaces the font files instead (`fe_font.gcf`: its sheets).

## Sharp font

`tools/mods/build_font_mod.sh` → `build/mods/sharp-font` (link it into the mods folder):
`talk.gcf` (dialogue, vector spacing), `alpha.gcf`, `bigkana.gcf`, `system.cms` (UI:
`--keep-advance`, spaces, digits and signs keep their original advance so status columns stay)
in Palatino / Hiragino, 4x sheets as texture replacements; `system.cmp` rebuilt with
`pack_replace.py`. Packs and `.cms` files are LZ10-compressed (`lz10.compress`): the game
allocates by packed size, a literal-only `system.cmp` (+1 MB) crashed the loader thread.

`fe_font.gcf` holds the script of the Ancient Language (the herons and whoever speaks with them:
message text between `#F01` and `#F02`, chapters 15, 17, 18, 22, 25, 29 and the endgame). No
vector font has these shapes, so `tools/mods/font_trace.py` traces the game's own 66 glyphs and
writes one 8x sheet for each of the three 128x128 sheets; the font file and its metrics stay. The
FE10 port fits each glyph to two samplings (4:3 and 16:9); PoR has one, but its 26 capitals share
a large stroke at different sub-pixel positions, which is fitted to all of them together.

## Versions of the built mods

`tools/mods/mod_versions.tsv` lists the mods made from the disc with a version each. build_all.py
writes it into the mod's `mod.ini` (`version`; none = 1, built by 0.2.0 or older). When a built mod
has a lower version than the table of the running game, the game suggests to build it again: once
on a page before the game ("Rebuild Now" / "Later"; only mods that are switched on; `mods.<mod>.later`
remembers the answer for that version) and as an entry on the Mods page for as long as it is old.
This also works after an update by hand. HD packs and mods from elsewhere are never mentioned.

Raise a version only when the built files changed, not with every release. To find out, build all
three mods with the Linux release package (no HD texture folder) and run

    python3 -I tools/mods/check_mod_versions.py "<...>/Path of Radiance Data/mods"

It compares them with the digests in the table. For a changed mod raise the version, write in its
note what is new (the player reads it), and store the new digests with `--write`. Sharp font 2 =
with the Ancient Language script; battle models 2 = Sephiran keeps his map model,
5 = fights on the map with the motions of the map models.

## Checks

`FE9_REGRESS_GFX=offscreen=2560x1920 FE9_MODS_DIR=... tools/port/regress.sh --only hd_tour`
(title, file menu, talk, map, battle, level-up), `save_status`, `late_enemy`; `FE9_MODS=off`
for the original.

## Mod menu and gameplay mods (branch `port-gamemods`, 2026-12-15)

The FE10 port's mod set, ported to PoR. Mod menu **F1** (controller Back / Guide) or the map
menu entry **Mods**: drawn in the game's own style with its window art, font, glyphs and sounds,
controller first ([MOD_MENU.md](MOD_MENU.md), branch `port-modmenu`); the Dear ImGui window
below stays as its **Advanced View** (with a window only; headless builds have no menu but the
settings still apply). Every switch is a `settings.ini` key (flat `section.key = value`, saved
on change); every game hook returns the original behaviour while its switch is off. Code:
`port/dol-extra/mods.cpp` (menu, graphics, badge, rewind overlay), `gameplay.cpp` (game hooks),
`rewind.cpp`, `input.cpp` (turbo, menu and rewind actions), `os_dol.cpp` (turbo clock). Game
functions behind each hook and the research: [MOD_HOOKS.md](MOD_HOOKS.md).

The pages below are those of the Advanced View; the game-styled menu has the same settings
(Textures there is split into Textures and Mods, Battle Models Settings has its own page).

| menu page | settings.ini | default | what |
|---|---|---|---|
| Graphics | `graphics.resolution` window \| 1..4, `graphics.aspect` 16:9 (WIDESCREEN.md) \| 4:3 \| stretch ("Fill window"), `graphics.side_pattern` on \| off (16:9: ornament beside painted pictures), `graphics.msaa` 1 \| 4, `graphics.anisotropy` 16 \| 4 \| 1, `graphics.vsync` | window, 16:9, on, 1, 16, on (window only) | internal resolution (`VISetFrameBufferScale`), aspect, MSAA / filter (restart) |
| Textures | `textures.<category>`, `mods.<mod>`, `mods.<mod>.variant`, `mods.hd_folder` | hd, on | HD categories (F2 flips all), mod variants (`mod.ini variants = a, b` → `<mod>/<variant>/textures`; `categories = ignore`: not switched by the categories or F2); also the texture mods: sharp font and button icons |
| Mods | `mods.<mod>` | on | the other mods on / off (not the HD texture packs: Textures switches them). With the `battle-models` mod: "Battle models on the map" and, indented below it, "Battle Model Settings" and "Regenerate Battle Models"; without it the switch greyed out (Off) and "Generate Battle Models" indented below it (the mod builder with only the battle step, `fe9_modbuild_build`). "Build HD Sharp Font and HD Button Icons" (one package, both built) while `sharp-font` or `button-icons` is not in the mods folder. "Set Mod Folder..." (folder chooser for `mods.hd_folder`, an HD texture pack used in place as the mod "hd-folder"; a folder without textures of this game is not taken, with a note below the entry). "Show Mod Folder in Finder" (Explorer, the file manager) opens the mods folder. |
| | `map.danger_zone`, `map.danger_color` yellow \| green \| pink \| white \| original | off, yellow | every enemy counts as marked (`fn_8001F140`), colour of marked areas (`fn_80049E24`); redrawn on the next free cursor. In game the `danger` action of input.ini (default **V**, controller L1 / LB / L) switches it on and off |
| Speed | `speed.turbo_factor` 2..8, `speed.turbo_mode` toggle \| hold | 3, toggle | turbo key **Tab** / right stick button: console clock × factor (`fe9_os_set_turbo`), paused while a game control is held, vsync off meanwhile; ⏩ badge |
| | `speed.battle` 1 \| 1.5 \| 2 \| 3 | 1 | clock factor while the battle scene (`E_KiriEnt`) runs |
| | `speed.enemy` 1 \| 2 \| 3 \| 5 | 1 | clock factor for the other armies' phases |
| | `speed.windows` 1 \| 1.5 \| 2 \| 2.5 \| 3 | 1 | "Exp and Level up animation": EXP bar and level-up window |
| | `text.instant` | off | Message Speed reported as Max: whole pages, no `[W]` pauses (`fn_80120354`, `fn_80122170`) |
| | `text.auto` off \| slow \| normal \| fast | off | a page waiting for A turns itself after 75/45/20 frames + 5/4/2 per character (`fn_80122524`) |
| Game rules | `rules.levelups` original \| fixed \| max | original | level-up gains rewritten after the rolls (`fn_80034130`): fixed = growth × level rounded (Blossom: 1−(1−p)²), max = every stat with growth > 0; caps stay |
| Rewind | `rewind.enabled`, `rewind.per_chapter` 1 \| 3 \| 5 \| 10 \| 0, `rewind.rng` same \| new | off, 3, same | see below |
| Checkpoints | `checkpoints.enabled` | off | on the page "Rewind and Checkpoints", with export / import; see "Checkpoints" below |
| Restart Chapter | `restart.gameover` | on | see "Restart chapter" below |
| Controls | `input.ini` | | bindings incl. `turbo`, `menu`, `rewind`, `danger`; changed on the Controls page (P7_APP.md "Changing keys") |
| | `input.arrows` camera \| cursor | camera | what the arrow keys do on the map |

Removed from the menu (Enzo, 2026-12-20): `speed.map`, `battle.anims`, `text.skip_read`. Their hooks stay in
`gameplay.cpp`, but an old value in settings.ini no longer counts (the game's own options decide).
Level-ups "Random" reads "Random (original)".

With turbo or a scene factor, units standing on the map (motions `wait` and `ready`, map and battle
models) keep their normal animation speed (`fe9_idle_anim_rate`, `fn_8004DF20`).
Decoration does too (`port/include/fe9/calm.h`): map cursor, hand pointer, pulsing selections and
arrows, window borders, looping map props and endless effects, the rings under the units, standing
models in lists. Unchanged at full speed: walking, attacks, the 3D battle, windows opening and
closing, EXP, everything the game waits for. `fe9_calm_step` only slows motions that loop.
The arrow that waits for a key under a text (E_TalkKeyWait2, `fn_80122524`) as well.
The weather too: sandstorm, snow, rain, clouds and the water wave on the map, and the falling snow of
the bases (`CALM_SPEED`). The tempo is measured once per step of the game (`fe9_game_frame` in
`fn_80006754`), not per picture: when a picture is late the game runs a step without drawing.

Movies always run at normal speed (`fe9_input_set_movie`, player process `lbl_8028C678`): the player
counts game frames until the end, picture and sound do not get faster. Turbo goes on afterwards.

Scene factors apply only while no conversation runs and multiply with turbo. Enemy phase =
`lbl_80330708 + 0x11 != 0` while `E_BMapMain` runs.

### Rewind

On the free map cursor of the player phase: **R** (keyboard) or the left stick button opens a
small window: up / down chooses a point ("Turn 3, start", "Turn 3, after action 2"), Confirm
rewinds there, Cancel closes. Also "Rewind now..." in the menu. One rewind = one use, however
far back. Points: every player phase start and every action, taken when the units (record bytes
`+0x188..+0x280` without the marked / fog bits), the turn or the phase changed and stayed so for 8
frames. Snapshot = the game's in-memory chapter stream of the tutorial demo (`fn_801E38E0` write,
`fn_801E3654` read; BMST, units, map, convoy, weapons, talk, map battle state) plus the RNG.
Restore: `fn_800162B8` (unit map models away), read, options bytes kept, `fn_80016358` (models
back), `fn_8002297C` (map layers), the opacity of the map models (`fn_8005F7B0`: `fn_8004EB14` loads a
model transparent, so units that had fallen came back invisible until 2026-12-24). Points are dropped when the chapter changes or the turn goes
back without a rewind (chapter restart). Test: regress `natural_ch11_rewind`, FE9_PAD_CTL
`rewind N`, `FE9_TRACE_MODS=rewind`.
Map menu entry **Rewind** between Suspend and Mods / End (opens the same window; greyed with nothing
to rewind or no use left, hidden while rewind is off): a copy of End's vtable with four slots on
host functions (`fe9_fn_register`, os_min.cpp: odd code addresses inside .text that no game
function has), inserted into a new entry list of `lbl_8036737C`. The mod menu's entry **Mods**
is a second such copy, after Rewind ([MOD_MENU.md](MOD_MENU.md)).

The window is drawn in the mod menu's style (`fe9_gamemenu_picker`, gamemenu.cpp: the game's window art, selection bar, gauntlet, help line, button hints; also offscreen, so screenshots show it). It takes the GameCube pad as the mod menu reads it (`fe9_gamemenu_pad_actions`: keyboard,
any controller, FE9_PAD_CTL); before 2026-12-20 it read Dear ImGui keys, which see no controller
without ImGui's gamepad navigation, and opening it also opened the game-styled mod menu under it
(`fe9_mods_settings_open` counted the window), which took A / B: B "closed" that menu by toggling
it, i.e. opened the mod menu.

**Labels**: each point names what happened since the one before ("Turn 2: Ike defeated Bandit", "moved", "attacked", "healed", "shoved", "rescued" / "dropped" (carry bits 0x2 / 0x4 of +0x1A0), "used an item", "waited"): the unit whose "has acted" bit (+0x1A0 bit 0) came on, and HP (+0x1A8) changes of the others; names by the person's MPID (`fn_8000E0E4`).

**Music** (`restoreMusic`): the 4 BGM players (`lbl_8032FF08`, 0x30 each) are not in the stream.
Slot 0 (map theme) is kept by the map's music keeper `fn_8002DA30` from the chapter state;
slots 1..3 hold phase jingles and the death / event themes scripts start. A point keeps the labels
playing; a restore fades out (`fn_80148980`, 500 ms) what the point did not have and starts again
(`fn_8014832C`) the death / event themes it had (never `BGM_PHASE*` / `BGM_MAP_WIN*`).
`FE9_TRACE_MUSIC=1` logs the slots on every change.

**Game Over** (`fe9_rewind_gameover`, hook in `fn_800BE2F4`, the map's flag check after actions
and phase steps): with rewind on, `rewind.gameover` (default on), a point and a use left,
`gf_gameover` is cleared, every unit of the army whose phase runs is marked as having acted
(+0x1A0 bit 0, so the enemies stop moving) and the newest point comes back on the next free cursor
(one use). Test: `FE9_REWIND_TEST_GAMEOVER=N` sets the flag in the N-th frame of the next enemy
phase.

### Checkpoints

Save any moment of the own phase and load it again later, also after the game was closed
(`checkpoints.enabled`, default off; `checkpoints.cpp`, windows in `checkpointmenu.cpp`). Rewind
goes back a few actions and is counted; checkpoints are files, as many as wanted.

- **Map menu entry Checkpoints** (after Rewind; hidden while the switch is off, on the free map cursor
  of the player phase): a list with "Save New Checkpoint" and the checkpoints, newest first, each with
  the newest action of its turn as Rewind names it ("Ch.12, Turn 6: Ike defeated Soldier", "Turn 7, start";
  `fe9_last_action`, rewind.cpp, also with rewind off), the time, the chapter's
  name and a small picture of the map. One of them opens Load / Overwrite / Delete with a larger picture; the
  last two ask No / Yes. There is no limit: every checkpoint is a file of its own.
- **Mod menu page Rewind and Checkpoints**: the switch; while it is on "Save New Checkpoint" (on the map),
  "Load Checkpoint..." (opens the list; possible at any time in a chapter, on the title screen and in the file menu's main
  list; saving only in the own phase), "Export Checkpoints..." (all of them, into a
  new folder "Path of Radiance Checkpoints <date>") and "Import Checkpoints..." (several files; own
  checkpoints are never replaced, one that is already there is not added twice, damaged files are
  named) and "Delete All Checkpoints..." (asks No / Yes). Also in the Advanced View.
- **Shortcuts** (`checkpoints.keys`, default on while Checkpoints is on): F5 saves a new checkpoint, F9 loads the
  newest at once, without asking (input.ini `checkpoint_save`, `checkpoint_load`; no controller button by default, as
  none is free). Changed on the page Controls or from the checkpoint page. A line at the top says for 3 s what
  happened, or that it is not possible now (`fe9_gamemenu_notice`). Tests: FE9_PAD_CTL `key F5`, `key F9`.
- **What is saved**: the game's own suspend slot (`fn_801E047C`), written into a card file in memory
  that never reaches the card; the memory card and the one Suspend on it stay as they are. Beside it
  the random numbers (put back unless `rewind.rng` = new). Slot and header are in the memory card's
  byte order and refer to units, items and chapters as a save does, so a checkpoint works on Mac,
  Windows and Linux and after an update. File layout: head of `checkpoints.cpp`.
- **Loading** leaves the map as Restart does and runs the loader of the title's "Resume Chapter": any
  chapter and playthrough, with the options and the difficulty of the checkpoint. From the title screen the
  game gets a Start press and skips the file menu, from the file menu it goes on as after "Resume Chapter" (`fe9_restart_title_slot`,
  restart.cpp). Rewind starts again with one point. Restart works if this computer has the images of
  that chapter's start, otherwise it is grey until the next base or preparations.
- **Loading at any time** (`fe9_restart_tick`, called from the game's main loop between two rounds of the processes): in
  another army's phase, attacks, talks and events, with any window open, in the base and in the preparations. The screen
  goes black, a 3D battle or a movie is skipped with Start and A until its process is gone, disc reads and memory card
  writes are waited for. Then every process except the game script, the faders and the face loader is ended, the event
  script engine is left as its `ret` does (`unwindScript`; without it the next script went on with the old one and the
  game crashed), and the map goes as at the end of E_BMapMain. Not possible while a chapter's map is not in memory
  (between chapters, the chapter save menu, the ending): a line at the top says so.
- **Tutorial demonstrations** (after "Use the tutorials?" and from the map menu's Guide) run on a map, units and an
  event script of their own, the chapter's script sleeps behind it. Leaving one also drops that script and wakes the
  chapter's (`endDemo`, restart.cpp); without it the script list ran in circles and the game hung at the next event.
  The demonstration's own free cursor counts for nothing: no checkpoint, rewind point or restart from it
  (`fe9_tutorial_demo`).
- The map stayed black after a load when frames were left out (busy computer): the fader ignored the fade-in while the
  fade to black still ran. The map now waits for it, and loading a slot ends it (`endFadeOut`, restart.cpp).
- The page shows the settings of Rewind only while Rewind is on; "Random numbers" stays while either is on.
- **Files**: `<card folder>_checkpoints/<date>-<time> Ch.N Turn T.checkpoint`, 25 KB and about 100 KB for the picture.
- **Picture**: the frame after saving, read back without the menu windows (`fe9_gfx_request_picture`,
  gx_aurora.cpp), made small (up to 256 x 144) and turned into a PNG on a thread of its own, then added to the
  end of the file. Files without one stay valid; the list shows an empty frame.
- **Tests**: regress `natural_ch12_checkpoint`; FE9_PAD_CTL `checkpoint save`, `checkpoint load N`
  (0 = newest), `procs` (live processes and heaps); `FE9_TRACE_MODS=checkpoints,restart`;
  `FE9_CHECKPOINTS_AT=FRAME:export:FOLDER|FRAME:import:FILE` (`;` between several) without the dialogs.

### Restart chapter

Map menu entry **Restart** (between Rewind / Checkpoints and Mods; greyed for a save without images), mod menu page
**Restart Chapter** (both on the free map cursor of the player phase) and a list on the **Game Over**
screen (`restart.gameover`, default on; B there only moves to "Back to the title screen"). Choices:
"From battle preparations", "From the base"; without either (prologue) "From the start of the chapter";
on a later map of a chapter (e.g. Ch.17) "From the start of this map". The preparations' own "Go Back"
already leads to the base. Code: `port/dol-extra/restart.cpp`.

- **Images**: the game's own save slot (0x4000 bytes, `fn_801E1CB4`) written to memory each time the
  base menu (`fn_80169AF0`) or the preparations menu (`fn_8011A470`) is up, at the chapter start
  (`fn_801F87C4`) and at the start of a later map (`fn_8002D3A0`). Base and preparations therefore
  come back as the player last left them (shopping, line-up).
- **Restart**: the map ends as for Suspend (`fn_8002D780(6)`) or as after a Game Over; at the end of
  `fn_8002D4B8` the image becomes the chosen slot and the game script continues at label 0x1D, the
  slot loader of the title's "Restart Chapter" (`fn_80005F04`). The memory card is neither read nor
  written. The game options stay as set now; the rewind points start again.
- **Suspend / quit**: the images of a written slot are kept in `<user dir>/restart/<hash>.img`,
  `index.txt` maps the slot's CRC to them (300 slots at most, unused images removed). A slot from
  before this feature has none: the page says so until the next base or preparations.
- **Tests**: regress `natural_ch12_restart`; FE9_PAD_CTL `restart start|base|prep`,
  `FE9_TRACE_MODS=restart`, Game Over with `FE9_REWIND_TEST_GAMEOVER=N`.

### Button icons

`tools/mods/button_icons/build.sh KENNEY_DIR` → `build/mods/button-icons` (link or copy into
the mods folder): the GameCube glyphs in `window/icon.tpl` image 0 (row 1: A, B, C-stick, Y, X,
stick, L, R, d-pad, Start, Z, stick directions) as Xbox / PlayStation / Switch glyphs (Kenney
Input Prompts, CC0), 4x, pasted into the HD pack's icon sheet when it is there. Variant switch
under Textures. SVGs are rendered with a tiny AppKit tool (`svg2png.swift`), no cairo needed.
The roles follow the default bindings (A = south, B = east, X = west, Y = north, Z = shoulders,
L / R = triggers). Also `fe9menu_back.png` / `fe9menu_start.png` (whole glyphs, found by name) for the port's own
prompts: the title screen's mod menu hint shows Select and Start with them (GameCube has no
Select; without the mod the hint says "Select" and shows the GameCube Start glyph).

### Not ported

Hidden treasure (PoR has none), Wii Remote pointer / touch.

### Battle models on the map

Every humanoid unit and every transformed laguz on the map is drawn with its battle model;
humanoid units hold their equipped weapon. They stand and walk like map units (their map
motions, retargeted onto the battle skeleton) and fight with the battle motions.

PoR's model files have the FE10 formats (.g scene, .gs mesh with envelope skinning, .ga
motions, pack archives); the FE10 port's readers parse them (copied here: `tools/formats/gmodel.py`,
`isbin.py`, `fe10data.py`, so the mod builds without the FE10 checkout).
Map models: `ymu/<folder>/pack.cmp` (skeleton.g, body.gs, tex_0.tpl, wait/move motions) plus
loose motions and army textures. Battle models: `zu/<model>/<model>_<weapon>.pak` (mesh,
skeleton, all battle motions) and textures `zu/<model>/*.tpl`. Weapons: `xwp/<id>/<id>.cmp`.

**Building the mod.** `tools/mods/battle_models/build_battle_models.py ../extracted/files
build/mods` writes the mod `battle-models` (about 80 MB of game data: keep it out of the
repository). It reads the battle scene's own tables in `zdbx.cmp`: `zdbx/jobList.dbx` says
which battle model a class, a class + person or an animation set uses, and
`zu/<model>_prm.dbx` which texture each army and some persons get (the army order is the
battle scene's own: player, enemy, neutral, ally, as fn_80113030 reads lbl_8028F6B8). Every
model with a right hand node `_r_hand_` is kept, and so are the transformed laguz (cats,
tigers, lion, hawks, ravens, herons, dragons). For each one it writes a folder `files/ymu/bm_<model>/` (skeleton and mesh in
`pack.cmp`, the battle textures, every battle motion) and the decisions in `units.txt`.
Classes that never walk in a battle (archers, mages, clerics, ...) get the run of another
battle model of the same kind (foot, horse, ...), copied over by joint name.

**Standing and walking.** The battle idle is a combat stance (weapon raised), so for standing
and walking the builder retargets the map's own motions (wait, move, move2, event; the fighting ones below)
onto the battle skeleton (`tools/mods/battle_models/retarget_map.py`, which uses the FE10
port's `battle_retarget.Retarget`, copied as `tools/mods/battle_models/battle_retarget.py`). PoR's map skeletons are mostly rigid parts with
unhelpful names, so their joints are found from the structure: the sole markers `_s1_` /
`_s2_` give the legs, the hand nodes (or the weapon markers `_sw1_`, ...) give the arms,
their common ancestors the hips and chest. Transformed laguz use fixed joint lists per body
(cat, tiger / lion, bird, dragon). For every battle model and map folder a unit can meet
(from FE8Anim and the class / person tables) it writes
`files/ymu/bm_<model>/<map folder>/<motion>.ga` and an `F` line in units.txt; the laguz forms
also get their size from the hip heights. `retarget_map.py FILES MAPFOLDER MODEL --sheet
x.png` draws a check sheet. Map folders it cannot map (some odd skeletons) keep the battle
motions.

Mounted units (knight, paladin, Titania, pegasus and falcon knights, wyvern riders, Ashnard)
are retargeted as rider + mount. On the map they are one rigid skeleton; the retarget
splits it: the weapon marker's arm leads to the rider's torso and hips, everything else is
the mount, whose legs, wings, neck and tail are told apart by where they are in the rest
pose. The battle model has two skeletons side by side (`Horse_*`, `prefix_*` for pegasi
and wyverns, `*2` for Titania's horse), so the mount's joints go to those and the rider's
to the plain names. Both hips start from the battle idle's riding pose and follow the map.
Some battle joints (wyvern hips and neck) have a rotate axis on top of the joint orient;
both are taken out of the written rotation, otherwise the wyvern stands on its tail. The
rider's seat is kept from the battle idle: the offset of the rider's hips from the mount's
hips (or spine) is turned with that mount part, so the rider stays on the mount while it
moves.

Weapon angle: the arm copy fixes where the hand is, not where the weapon points. The weapon
model the port puts on `_r_hand_` (see below) and the map model's own weapon part (the
parent of `_sw1_`, `_ax1_`, `_sp1_`, `_ha1_`, `_ja1_`) both lie along +z, so in every frame
the battle hand is turned by the shortest arc that puts the weapon's +z on the map part's
+z. The roll about the weapon's axis stays the battle grip's: taking the map part's whole
frame turned the wrists by about 90 degrees (the map parts' roll does not match the xwp
models'), Mia's hand looked inside out. A `_r_hand_` the battle idle turns itself
(fighters: -90 about z) is taken into account. Bows are left as they are. The direction is
the map weapon mesh's own long axis: most lie along +z of their part, the wyvern riders'
lances (ymu/dragon, dragon2) along +x, so Jill's lance pointed out sideways (Enzo). The direction is
taken exactly from the mesh (in the part's bind pose), so weapons are held like on the map
models (Enzo): the lord's, generals' and armours' swords and lances are tilted 22 degrees
off z (the boss's lance now stands upright over his head), the knights' lances 7. Swords and
axes point to the far end from the grip; lances, held in the middle, to the wider end (the
spearhead). A short or wide mesh keeps +z.

Head and free hand (round 21, Enzo: Ike's hero model had his chin in his chest and his free
hand stuck out as a stiff fist): the map models' head and hands are rigid parts whose rest
pose does not line up with the battle skeleton, so copying their turn bent the battle head
30 to 60 degrees and the left hand up to 90 degrees away from the battle idle. Now, only for
Ike's promoted model (battle model heri on the map folder lord2; round 22, Enzo: every other
model, Ike's first model included, looked right as it was and stays unchanged), the head keeps the battle idle's pose against the chest and is then raised
until its face points 25 degrees above level (the battle idles look down into the fight,
and from the map camera above a level head still hid the face under the hair); it still turns
with the chest. The free left hand keeps the battle idle's pose against the forearm (the arm
still swings like the map's). Bow users and models with a shield keep the copied left hand.
The builder switches: `BM_KEEP_HEAD=0`, `BM_KEEP_LHAND=0`, `BM_HEAD_PITCH=<degrees>` or
`off` (head from the idle, not raised). The sword hand is unchanged: the hand holds the
weapon model at its origin, which on every xwp sword is the grip's end (the guard is one
unit further on), as in the battle scenes; long-gripped swords like the Regal Sword show more
handle above the fist than the map model's sword.

Round 25 (Enzo): for promoted Ike, the walk is changed too: it leaned 27 degrees forward and the head hung down. In the walk
(move motions only) his chest is turned 15 degrees back towards upright (Enzo picked this over
25), and the face points 10 degrees above level, so he looks straight ahead. His
stand stays as it was. Normal Ike (battle model reng on the map folder lord; Enzo, round 28) gets the head rule
too, the head only, raised to 15 degrees above level: from behind (the usual map view) his
head was hidden behind the cape's high collar, now it shows above it; his hand and cape are
as before. Switches: `BM_RENG_HEAD_PITCH` (15), `BM_WALK_UPRIGHT` (15),
`BM_WALK_PITCH` (10).

Legs: some map skeletons have a hip helper above the thigh (sworder, general_bl,
bird_crne); the middle joint of their leg chain is the thigh, so the battle knee got the
thigh's turn and the myrmidons' legs folded up under their skirts. The knee is now the
joint nearest half the leg's height.

Horses: the map's hind leg is thigh -> hock -> hoof, the battle horse's has the stifle in
between. The map hock now drives the battle hock (Foot) and the hoof the fetlock (ToeBase);
the stifle keeps the battle idle's bend (the cavaliers' hind legs bent the wrong way).

The Daein soldiers' small red shield and shoulder pads are on the map model only: the
battle model (zu/som1) has no shield mesh or node and xwp has no shield, so it is not drawn.

Capes and skirts (retarget_map.py `cloth_units`): cloth joints (names with mant, cape,
cloak, robe, skirt, hire, coat, cloth) have no map joint, so they keep the battle idle's pose
while the legs take the map stance and walk. Ike's cape then hung into his legs (Enzo); so
did Soren's robe. Each cloth chain below the hips (the three chains of a cape, a skirt flap)
is turned about its root, away from the body (a cape hanging from the chest: backwards, the
body's front being where the toes point; a skirt flap: away from the hips), until its tip is
10 degrees beyond the legs seen from the side, at most 70 degrees. Riders are different (Titania's and
Oscar's capes, Enzo): their capes and skirt flaps keep the battle idle's angle to the mount
(the horse's hips or spine), so they lie over the horse's back as in the battle scene. A
rider without a cape (Titania's battle model has none: the red / blue cloth is her skirt,
flaps lb/rb/lf/rf/mf_hireN1..5 under her hips) gets the skirt flaps behind her hips laid back
over the croup, where the map model has its cape: joint by joint they go backwards and turn
down as far as they can while staying 0.5 above the horse's skin, so they follow the croup
and fall down behind it. The skin is the horse's mesh with its blue caparison (not the
tail), in the frame of the horse's hips, gathered over the battle idle and every retargeted
stand / walk motion (the flaps are laid a second time after the first pass); the flaps are
checked 0.9 to each side as well. With only the idle body and 0.15 the caparison poked
through the big skirt triangles (Enzo). Her braid (bandana1..5 from the head) is turned back
about its root, each frame, until it lies 0.3 above those flaps (it went through them).
Ranger Ike's stand (`bm_reng/lord/wait_sw.ga`): the cape borrowed from the Hero sways as in the
Hero's battle idle (`CAPE_SWAY`, three rounds of the stand) and stays over the shoulder pad
(`CAPE_TURN`).

Order of the tracks: every motion we write has its tracks in the skeleton's order, like all files
of the disc (`write_ga`, `retarget`). The game blends two motions joint by joint and expects
that; out of order the pose goes astray during the blend and jumps at its end (Jill's arms,
Ashnard's cape after a walk).

The mount's own caparison (chains named *cape* on the horse: Titania's blue one, the paladin
horses') is held in the battle idle too, while the map's walk swings the horse's legs: the
thighs came through its back. It gets the skirt rule against the horse's legs (joints taken
0.9 thick) and the horse's skin (the rump and thighs, kept 0.3 inside): each panel is turned
out / back until all of them are 10 degrees inside it. The caparison flares out a bit more
than before in the walk. A chain that is clear already is left as it is. Ike
in his walk: the cape swings out behind like the map model's cape.

**In the game** (port/dol-extra/battlemodels.cpp):
* The `bm_<model>` folders exist only in the mod. The disc layer adds files of a mod that
  are not on the disc as extra entries, found by path (dvd_dol.cpp).
* Whenever the map code looks up a unit's motion record (FE8Anim, "AID_<set>_<weapon>"), the
  port hands it a copy whose folder is `bm_<model>/` and whose army texture numbers point at
  the battle textures (`fe9_bm_record`, called from each copy of the record resolver). The
  model is chosen per unit: animation set first, then class + person, then class. So generic
  units of one class share a model, and named units get their own one where the battle does.
* The motion file name (fn_8004AFD4): wait, move, ready, move2 and event use the retargeted
  map motion of the unit's map folder when the mod has it (`map.battle_models_map_motions =
  off` turns this off); otherwise the matching battle motion: wait = idle, move = run, attack = attack 1 (bows / javelins / hand axes: the ranged throw or shot), critical,
  damage, death, dodge. A missing motion falls back to the "no weapon" set, then to the idle.
  Map-only battles (Animation Off) play these: checked through the whole prologue (Ike and
  Greil against Boyd, his death, level-up).
* Map battles wait for events of the attack motion: 1 (the foe dodges) and 0 (the hit) of a blow,
  a shot or a throw, 2 when a spell is cast. The battle motions of bows, javelins and hand axes
  only have 2 (the arrow flies off in the battle scene), so the map repeated these attacks up to
  ten times (Ch. 26, 17 s for one arrow). The builder adds what is missing (`map_events`), so
  every attack motion in the mod has 0, 1 and 2.
* 29 of the 90 models are siblings whose motion files carry the shared skeleton's name (Mia is
  `smf2`, her files `smf1_at1_sw`). The port looks for the model's own name first, then for the
  sibling's; up to 0.4.0 it took the first file of the folder for attack, hit, dodge and death.
* Every unit fights on the map with the motions of its map model, played on the battle model:
  attack, critical, hit, dodge, death, magic, staff, shove and the guard between the blows
  ("ready"). Standing and walking stay as chosen (below). The motions of the battle scene do not
  look good enough on the map yet, and the leaps of the laguz were too wild (Enzo 2026-12-25).
  The builder carries them over like the walk, in a pass of their own (`FIGHT` and `fight=True` in
  retarget_map.py), with the map's length, events and sounds (`with_events`):
  - none of the corrections for standing (arms, stance, cape) and no shield or axe parts;
  - the weapon points where the map weapon does, in every frame: lances and swords from the grip
    marker `_sp2_` to the tip `_sp1_`, hand axes the same way (`along_haft`), bows by their two
    limbs (`map_bow`; the map's `_bw1_` marks the arrow);
  - a flyer moves as far as the map model (`travel`), pegasi keep beating their wings;
  - a hand axe or javelin leaves the hand while it flies: the map model scales it to 0 then, the
    builder stores those frames before the event slots (`thrown`), `readPose` reads them. Before
    that it is seen flying for one to three frames: the builder stores where (`flight`);
  - the coloured trail behind a swung or thrown weapon hangs on two markers of the map model's
    weapon, which the battle models do not have: `fe9_bm_trail` gives the game's trail
    (fn_80058A0C, fn_80058C6C) two points on the blade of the drawn weapon (`trailPoints`);
  - a key every second frame (laguz: every frame), the game goes straight between them.
  These files carry the marker byte 0xB2 (`readPose`): the lance arm of the flyers is not turned.
  Without them the port plays the battle motions.
  17 persons and 24 models fight with the motions of the battle scene instead (`B` lines in
  units.txt, `FIGHT_PERSON` / `FIGHT_MODEL` in the builder; Enzo's choice after films of 46 persons
  and 52 classes with both, 2026-12-26): a line names a PID or a model and the weapons it holds for
  (generals only with the sword, riders only with the bow). The person's line goes before the
  model's, so Boyd keeps the map's motions while other fighters do not. Without a line: the map's.
* Arrow: the battle models have none, the port draws xwp/arrow in the right hand
  (`map.battle_models_arrow`, on). The motion says from when to when: events 0x0E and 2 in the
  battle scene's attacks, 0x17 and 0 in the map's. On the string it points at the bow's grip, and
  where the map's motion draws further than the arrow reaches it slides forward to its nock.
* Size: battle models are smaller than map models; the unit matrix (fn_8004E040) gets the
  model's size from units.txt (foot 1.8, mounted 1.15, wyvern 1.0) times
  `map.battle_models_scale` / 1.8. Mounted units (horse, pegasus, wyvern and rider) are
  also multiplied by `map.battle_models_mount_scale` (default 1.1, 0.5..3.0; picked by Enzo).
* Menus (status screen, unit lists, ...) draw a clone of the map actor through fn_80069F04, not
  the unit, so size, rider scale, hidden parts and the hand weapon are applied there again
  (`fe9_bm_ui_begin` / `fe9_bm_ui_end`; the clone's parent pointer leads back to the unit).
  The game poses these clones for the next frame right after drawing them, before the frame
  boundary and into the vertex buffers just drawn from, while Aurora reads the buffers a little
  later on its own thread. On a busy CPU it got the plain pose: riders in the unit lists jumped
  between their size and the unscaled one (tester's video, 2026-12-23, Choose Units with Elincia
  and Mist). So the skinning (fn_8006D378) first waits for this frame's draws from the buffer
  (`fe9_gfx_skin_write`, gx_aurora.cpp; about 0.2 ms a frame in the list, no waits on the map).
  To see it again: a sleep of 300 us before each step of Aurora's FIFO worker (lib/gx/fifo.cpp)
  makes it happen in every frame without the wait.
* Rider size: `map.battle_models_rider_scale` (default 1.3, 0.5..3.0; picked by Enzo) makes the rider of a
  mounted unit bigger or smaller than the mount. The unit's joint matrices are posed when it
  is queued for drawing and the meshes are drawn from them later, so right after queuing the
  matrices of the rider's joints (units.txt `S` line: the battle "Hips" and everything below)
  are scaled about the rider's hips, so the rider stays in the saddle. The weapon in the
  rider's hand is scaled back by 1 / rider scale: it keeps the size of an infantry unit's
  weapon (Enzo; only the mount scale applies to it, like to the whole unit). The rider's capes and skirt flaps (units.txt `C` lines) move with the bigger rider but
  keep their size, so they still lie on the horse instead of reaching into it.
  The skinned (envelope) meshes, which are most of a rider, were already skinned at that
  point from the world x inverse bind matrices (unit +0x64, fn_800609DC): those matrices get
  the same change and the skin is done again (fn_8006D378). Until round 14 only the rigid
  parts and the weapon's hand joint grew, the body did not, so the weapon floated beside the
  hand (Enzo). Riders are now really 1.5 times bigger than before. Joints are looked up by their
  exact name first: Titania's and Jill's models have a mesh node "head" before the joint
  "Head", so the head joint was not scaled and the head sat inside the bigger body.
* Weapon: after the unit is queued for drawing (fn_8004D3A4) the equipped item's
  `xwp/<id>/<id>.cmp` is loaded into its own model and put on the hand node (`_r_hand_`, bows
  `_l_hand_`) the way the class change scene does it (unit matrix x hand matrix x joint orient
  correction, fn_801EEDB4). It is reloaded when the equipped item changes and freed with the
  unit model. When its unit is greyed out (moved, unit+0x1A0 bit 0) the weapon is drawn
  at half brightness (the unit's own grey callback fn_8004B3DC needs the army texture atlas,
  which a weapon model has not). `map.battle_models_weapons = off` hides weapons.
  `map.battle_models_weapon_scale` (default 1.0, 0.5..3.0) scales the weapon about the grip:
  battle weapons are much smaller than the map models' weapons.
  Generals are 1.15 times as big as other foot units, knights 1.07, Brom as a knight 1.12 (`SIZE_FIX`, `PERSON_SIZE`), their
  weapons keep the normal size (`W` lines, Enzo 2026-12-26).
* How wyvern and pegasus riders hold their weapon (Enzo picked 3, the default):
  `map.battle_models_wyvern_lance` (wyvern riders and lords) and
  `map.battle_models_pegasus_lance` (pegasus and falcon knights). The grip stays in the hand,
  only the weapon's direction changes. 0 = as the map model holds it (the lance can be hidden
  behind Jill's body and the wing), 1 = upright at the rider's right side, tip up,
  2 = couched forward along the neck, tip slightly down, 3 = out to the rider's right at
  about 45 degrees, 4 = the direction it has in the battle scene's idle pose (measured per
  model with `FE9_TRACE_BM=1` and `map.battle_models_map_motions = off`; drk1, drk2, drm1 and
  fak1 so far, other models use Jill's or Tanith's). The direction is fixed relative to the
  mount, it does not follow the arm. 5 = back over the rider's right shoulder, tip up and out,
  6 = low, tip forward-down and out (both mainly for the arm settings below).
* The rider's lance arm (default 2, Enzo picked variant V2): `map.battle_models_wyvern_arm` and
  `map.battle_models_pegasus_arm`. 0 = the arm of the retargeted map motion, the weapon turned
  in the hand to the lance setting (as before). 1 = the arm of the battle scene's idle (the
  right arm's joints relative to their parents in the idle's first frame, units.txt `A` lines
  written by the builder), the weapon as that hand holds it. 2 = that battle arm, turned about
  the shoulder so the lance points the lance setting's way. 3 = the map arm turned the same
  way. With 2 and 3 the weapon is not turned in the hand: the fist stays round the shaft and
  the arm aims. The skinned meshes get the same change (world x inverse bind) and are skinned
  again.
* Wyvern saddle: `map.battle_models_wyvern_saddle` (default on) puts the rider of a wyvern on
  its saddle, the gold (Jill) / dark (Daein) part on the neck. With the retargeted map motions
  the rider's hips had sunk into the neck in front of the saddle (Enzo). The saddle is found in
  the battle model: the body mesh's triangles in the saddle's texture island, skinned to the
  `prefix_Neck` joint (same shape for Jill's wyvern, the Daein wyvern rider and the wyvern
  lord). Every frame the middle of its top (between the back and front edges) is taken
  through the neck's skin matrix, so it follows the neck in all wait and move frames, and the
  rider's hips are put where they are in the battle scene's idle relative to it (0.69 above,
  0.24 behind, times the rider scale). The legs were checked against the wyvern's mesh at
  the saddle: thighs, knees and feet stay outside the neck, so they are not moved.
  With the saddle on, the seat setting below is not used.
* Wyvern seat (only with `map.battle_models_wyvern_saddle = off`): `map.battle_models_wyvern_seat` (default 0, 0..2) moves the rider of a wyvern
  back along the wyvern's spine. 0 is the battle model's own seat, on the neck in front of the
  wings; 1 puts the rider's hips above the wing roots, 2 about as far again (above the wyvern's hips). The height follows the wyvern's spine and
  neck joints (straight lines between them) plus the thickness of the back: at the neck the
  rider straddles it (hips below the neck joints), at the wing roots the back is as high as the
  wing root joints, and behind them it keeps that thickness. So the rider stays on the back and
  does not sink into it (a first try that only followed the spine joints did). The rider, the
  weapon and the rider's capes all move together; the move is done together with the rider
  scale, so it also works with `map.battle_models_rider_scale = 1`.

* Memory: battle models are much bigger than map models (skeletons of 50-150 joints, larger
  meshes and textures). On a big map (Ch.15, about 35 units) the map unit heap BMAP_MEM ran
  out, then the file heap. With the mod the game's arena is 16 MB bigger (the port commits
  16 MB of window above the 24 MB of MEM1, OSGetArenaHi asks fe9_mod_arena_extra) and
  BMAP_MEM is four times its size (fe9_bm_map_heap where a map creates it). Without the mod
  nothing changes.

Settings: `mods.battle-models` (restart), `map.battle_models_scale`, `map.battle_models_weapons`,
`map.battle_models_weapon_scale`, `map.battle_models_mount_scale`,
`map.battle_models_rider_scale`, `map.battle_models_map_motions`,
`map.battle_models_battle_motions`, `map.battle_models_return`, `map.battle_models_arrow`,
`map.battle_models_wyvern_lance`, `map.battle_models_pegasus_lance`,
`map.battle_models_wyvern_saddle`, `map.battle_models_wyvern_seat`,
`map.battle_models_wyvern_arm`, `map.battle_models_pegasus_arm`.
`FE9_TRACE_BM=1` prints the model, motion and weapon choices.

**Way back after a blow**: the battle scene's attacks end up to 2.6 body heights from the guard,
the map blends back to the guard over only 4 frames, so the figure jumped back after each blow.
`map.battle_models_return` (default 24, in frames; 0 = as the game does it) makes this one blend
longer (`fe9_bm_blend`, called from fn_8018C9CC, the process that counts the blend up). The
fight waits for that process only as long as for the game's own (`fe9_bm_blend_waits`, asked by
fn_80183974), so hits, damage and timing stay the same. Blows with the
retargeted map motions are not changed. A dodge blends in over 8 frames instead of 2 to 4,
and the builder shortens it (`short_dodge`): in the battle scene it goes up to 14 units back, more
than a field of the map, and the figure slid home standing; now at most 3 (mounted, flying and
laguz 4.5), as the map's own dodges.

**Battle motions on the map**: each unit stands and walks with the battle motions themselves or
with the retargeted map motions, as Enzo chose for every unit on 2026-12-25 (`PICK` in
build_battle_models.py, the `U` lines of units.txt: three letters for standing with a weapon in
hand, standing without and walking; `b` battle, `m` map; `*` = the model, a PID = one person).
`map.battle_models_battle_motions` = 1 (default) plays that choice, 0 the map motions for all, 2
the battle motions for all; it can be switched while the game runs. The builder leaves out the map
motions that the choice never asks for (`map_motions_needed()`: they took most of the time), so 0 needs a mod built with
`build_battle_models.py --all-motions`; without it the units chosen as `b` have no map motion and play the battle's. Standing plays
`*_poi_<weapon|no>`, walking the model's own run
from the `N` lines of units.txt (`own_runs()`: only `*_mov_*` that loop in place at the map's
pace). Without such a run the unit walks with the map motion: archers, snipers, most mages,
priests and bishops, Mist as a cleric, all untransformed laguz, birds, dragons, Astrid's first class, and pegasus and
wyvern riders and Elincia, whose battle "run" is a single take-off. While a battle motion plays
(marker byte 0xB1 in the header of the .ga file, `readPose`), the corrections made for the map
pose are left out: lance arm, axe and lance grip turn, and the map model's shield, which would
sit wrongly on the arm. A unit that stands in the battle idle also walks and fights without that
shield, though the fight's motions are the map's (`UnitState::battleStand`).

What the builder changes in the motions for this: battle idles that stand turned away from the
map model's stance are turned (`POI_TURN`: Volke), pegasi and wyverns beat their wings as in
the battle idle (`WING_BEAT`), the hawk and raven laguz in human form take the map model's wing
beat (`HUMAN_WINGS`, `WING_CHAINS`), Tibarn, Ulki, Janaff, Naesala and Reyson with the whole wing and its flat
side as on the map model (`WING_FLAT`), Soren's arms swing in the mage's walk
(`ARM_SWING`), in his run as a sage the right arm and sleeve swing like the left ones half a cycle
later, and the other sages' left arm swings back less, because it came through the cape
(`RUN_ARMS`), Rhys' staff stays in his hand (`HAND_PROP`), Oliver takes shorter steps and his cape
is not lifted (`STRIDE`, `CAPE_TUNE`, `SKIRT_TUNE`).

**Model gallery** (test aid, 2026-12-18): every playable unit in all its versions (join
class, promotion, transformed laguz) with a standard weapon, from 8 sides, standing and
walking, as contact sheets per unit. `tools/mods/battle_models/gallery.py list FE8Data.bin`
writes the list (one version per page: the iron weapon of the type the person, else the class,
is best at; thieves a knife; laguz none), `gallery.py ctl` the FE9_PAD_CTL program,
`gallery.py sheet` the sheets (Pillow + numpy). In the game (`FE9_BM_GALLERY=<list>`,
battlemodels.cpp): `bmpage N` turns the first player unit on the map into page N's version
(person, class with its status bits as fn_8003C6BC / fn_8003BE50 do, item in slot 1 equipped,
not greyed out; the model is reloaded with fn_800951D0 / fn_8004E9D8 / fn_80050C90) and puts
it at the map cursor + `bmshift` with fn_80050C50; every other unit goes to the map's corner
and is drawn out of sight. `bmyaw` turns the page's units (fn_8004E040 hook
fe9_bm_gallery_xform), `bmwalk 1` plays the move motion in place, `bmslide PACE FRAMES` moves it along its
facing (tiles per frame, then from the start again), `bmhud 0` hides the 2D windows, `bmshot W H FOOT
PATH` writes a cut-out that follows the unit, `bmscale` draws them bigger
(the sheets: 2, mounted 1.6, birds / tigers / wyverns 1.5, dragons 1). Each page gets its own
background shot (the empty page) and the sheet cuts the model out by the difference to it.
A fourth value on an `E` line sets the army (0 player, 1 enemy, 2 neutral, 3 ally): textures and
ring as that side has them. The real unit records are changed: never save after `bmpage`. Run: Ch.2 suspend (natural
ch02_t6_suspend), Resume, `cursor 14 22`, `bmshift 2.5 0.6`, 1920x1440 offscreen; 78
versions in two parallel instances take about 6 minutes. Screenshots and sheets are game
graphics: keep them out of the repository.

Still missing: magic tomes and staves are not drawn (the battle data has no models for them:
none in xwp, no tome or staff nodes in zu; the battle scene shows only spell effects).
Bow string and arrow: the stand and walk motions never draw the bow, so nothing is missing
there; in battle the game copies the unit's bow joints (BW001..BW007) into the bow model and
moves the bow model's string ends (`_ar1_` / `_ar2_`) with BW007 / BW004 (fn_80198CA4). Doing the same on the map would only show
in map-only attacks, which still use the battle attack motion. Borrowed runs may look stiff
on models with very different proportions.
