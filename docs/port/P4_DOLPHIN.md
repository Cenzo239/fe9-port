# P4: the original in Dolphin as the visual reference (tools/port/dolphin_ref.py)

Every port screen is checked against PoR running in Dolphin (/Applications/Dolphin.app, 2609a)
with the same scripted input. No GUI control: Dolphin runs in batch mode with its own user
folder and plays a DTM input movie generated from the port's pad script. Images (game
imagery) and Dolphin dumps stay in `build/dolphin-ref/` and are never committed.

```
tools/port/dolphin_ref.py scen [NAME..] [--only port|dolphin|pair]   # scenarios below
tools/port/dolphin_ref.py dtm  --script S [--repeat P --repeat-until U] | --ctl FILE | --sim SIM
                               --frames N [--frame-map port.log] -o OUT.dtm
tools/port/dolphin_ref.py run  --dtm OUT.dtm --out DIR --frames N --keep A-B,C [--save GCI]
tools/port/dolphin_ref.py port --out DIR --shots A,B [--script S | --ctl F | --sim S] [--save GCI]
tools/port/dolphin_ref.py pair --port P.png --dolphin DIR/frames --near F [--win W] -o OUT.png
```

Output of `scen NAME`: `build/dolphin-ref/NAME/{port,dolphin,pairs}/`, `report.txt` (Dolphin
frame chosen, SSIM / PSNR at 640x480). Composite = port | Dolphin | 4x |difference|.
A scenario takes about 2x its game time (port in real time, then Dolphin at ~60-120 fps).

## Pipeline

* **Dolphin**: `Dolphin -b -u build/dolphin-ref/<scen>/dolphin/user -v Metal -m input.dtm -e <iso>`.
  The user folder is written fresh per run (Enzo's `~/Library/Application Support/Dolphin` is
  never touched): 1x internal resolution, frame dump as PNG at the raw XFB size (608x448,
  `FrameDumpsResolutionType = 2`), unlimited speed, no audio output, no panic dialogs, NKit
  warning off, slot A = GCI folder `GC/USA/Card A` with a *copy* of the save, pad 1 = GC
  controller. Frames outside the wanted windows are deleted while Dolphin runs; the script
  kills only the PID it started (SIGTERM) after the last wanted frame.
* **DTM** (Source/Core/Core/Movie.h): 256-byte header (GFEE01, controller 1, `bSaveConfig` with
  SkipIdle, single core, DSP HLE, fast disc, JIT ARM64, progressive, md5 zero = not checked,
  tick count huge so the movie never ends by ticks), then one 8-byte ControllerState per
  controller poll (is_connected set, sticks centred). The script is the port's: `FE9_PAD_SCRIPT`
  (+ `FE9_PAD_REPEAT[_UNTIL]`), `FE9_PAD_CTL` programs, or `FE9_INPUT_SIM` (default keyboard
  bindings of input.cpp), expanded per game frame (`FE9_PAD_CLOCK=frames`).
* **Timing** (measured): PoR polls the pad 19 times a VI field (`SISetSamplingRate(1)`), and
  Dolphin plays one DTM entry per poll (status commands at boot included: `--lead 171` polls
  aligns a press with the port to one frame on the health warning). Dolphin's clock is VI
  fields, the port's is game frames (VIFlush): movies run at 30 fps and the progressive-mode
  switch waits ~90 fields without a frame. The port run therefore logs
  `VIWaitForRetrace xW, retrace R, VIFlush F` (`FE9_TRACE_FRAMES=1`); W/3 (three game threads
  wait per retrace) counts fields as the console spends them, independent of host stalls, and
  the DTM is laid out per field from that map. With `SkipDuplicateXFBs = False` Dolphin dumps
  one PNG per field, so a port frame F is Dolphin frame `field(F) - 80` (no XFB in the first
  ~80 fields); the pairing searches +-90 frames by SSIM. Long A-mashed runs through movies
  (`newgame`) work better with `dedup` (one dump per new XFB = game frames, Dolphin frame = F).
* **Progressive prompt**: the port asks "Enable Progressive Mode?" at every boot
  (os_dol.cpp: `VIGetDTVStatus` 1, `OSGetProgressiveMode` 1). Dolphin asks only when B is held at
  boot (fn_800DFAE0: DTV and (SRAM flag or B)), so the Dolphin side holds B for frames 0-600
  (`DOLPHIN_BOOT`) and both answer Yes with A at 650: identical timelines from boot, and the
  prompt itself is a pair (`boot/progressive`).

## RAM oracle (tools/port/oracle/dolphin_gdb.py)

From RD's oracle (stdlib only, through Dolphin's GDB stub). `dolphin_ref.py run --gdb PORT
--gdb-cmds FILE [--debug]` writes `GDBPort` into the run's own Dolphin.ini (Dolphin then waits
for the debugger before the first instruction), starts dolphin_gdb.py on DIR/gdb.cmd (FILE
with `{frames}` = Dolphin's frame dump folder and `{out}` = DIR substituted) and logs to
DIR/gdb.log. `--debug` starts Dolphin with `-d`, needed for breakpoints (trace / hook / watch);
dumps work without it. Commands (see the script's docstring): `cont`, `brk`, `waitframe DIR N`
(with `--dedup` a dump index is a game frame), `dump 80000000 1800000 PATH` (MEM1, 0.7 s),
`read`, `write`, `trace OUT [nMAX] [@N] ADDR...` (pc lr r3..r10 f1..f8 per hit), `hook DIR
[nMAX] [@N] ADDR rN:LEN...` (memory at a register's entry value, at entry and return), `watch`.
Example (newgame DTM, dedup):

    cont
    waitframe {frames} 14727
    brk
    dump 80000000 1800000 {out}/mem1_moverange.raw
    hook {out}/hook_80062920 n400 80062920 r3:100 r5:80 r6:60
    cont

Port side: `FE9_MEMDUMP=N:PATH[,N:PATH]` (pad_dol.cpp) writes the window's MEM1 range
(0x80000000..0x81800000, host byte order) at pad clock N; the arena is the original's
(0x8037E540..0x81700000), so heap objects tend to sit at the same addresses as on Dolphin.
Statics are host globals outside that range: `FE9_MEMDUMP_SYMS=sym:len,...` adds them to
PATH.syms. `FE9_TRACE_NODEMTX=FLAGS[,..]` (text_80062920.c) prints the node matrices that
fn_80062920 computes, for comparison with a Dolphin `hook` of it.
port-dev-scripts/dolphin-ref/cam.py prints the 3D camera (lbl_803672F8, 0x190 bytes:
+0xD4 eye, +0xE0 target, +0xEC up, +0xA4 view, +0x24 projection, +0x180 near / far / aspect /
fovy) from either kind of dump.

## Scenarios (SCEN in the script)

| scen | path | shots |
|---|---|---|
| boot | warning, progressive prompt, opening movie, title | progressive, movie, title |
| newgame | NEWGAME_TAIL: A every 30 frames through the prologue talks and the tutorial, then Ike's turn (Y status, select, stay, Items, back, Wait), enemy phase, Boyd's talk, Anna's attack demonstration (A every 60 frames) | filemenu, newgame, talk_prologue, talk_boyd, tutorial, moverange_tut, ike_cursor, ike_status, moverange, unitmenu, itemmenu, wait_menu, enemyphase, enemy_talk, enemy_1-4, demo_1-5 |
| base_status | Enzo's save (file menu slot 4) -> base -> Manage -> Award Exp -> Status 1-3 | base, manage, awardexp, status1-3 |
| base_unitlist / base_outfit / base_support | same base, X unit list / Outfit / Support | unitlist, outfit_menu, outfit, support, support2 |
| base_save | base -> Save -> slot -> "Would you like to save?" | savemenu, slots, confirm |

Battle scene pairs (round 6): `anim` = the regress program `newgame_anim` (prologue with
Animation On, movies on) run on the port with `FE9_PAD_LOG` (pad_dol.cpp: every change of
controller 1's buttons), then replayed on Dolphin from that log (`dolphin_ref.py dtm --padlog`,
frame map from the same run, B held for the first 600 frames, `run --dedup`). Dolphin was
300-430 frames later at each battle; `pair --near` absorbs it. Pairs in
build/dolphin-ref/anim/pairs/: Boyd b_15840..b_16560, Greil / level-up g_29580..g_30300.
Differences (sent to the graphics agent): close-up battle camera draws a flat grey floor and
white / grey sky (Dolphin: grass, forest, hills); Ike missing in the Boyd close-ups; the blue
HP panel has a dark background, two rows of bar segments and a cut frame; Boyd's name plate
missing; level-up header plate truncated, "+1" digits missing, green vertical streaks.

Not covered yet: a battle scene with animations (the tutorial demonstration fights on the map;
needs the late save with Animation On, regress late_enemy's path).

**Determinism caveat**: the port's frame clock is not deterministic under CPU load (DVD
completions are paced on wall time and per game-thread yield, dvd_dol.cpp), so a port run in
parallel with builds or other runs can drift by hundreds of frames (one newgame run was still
in the tutorial at 14520 while an idle one had Ike's status open). Run the port side alone.
A frame-tied DVD pacing switch was considered; the pacing thread also has to deliver while the
main thread blocks without flushing frames (loads), so it needs the OS layer's idle state and was
left for the OS/DVD owner.

## Differences (ranked), round 7: 2026-12-03, port 58038d47

All pairs re-run on the current port (Dolphin frames unchanged, except boot). Paths are
`build/dolphin-ref/<scen>/pairs/<shot>.png`; battle pairs in build/dolphin-ref/anim2/pairs/
(new port run of the same pad.ctl: b_15900..b_16740 Boyd, g_30120..g_30840 Greil / level-up).

Fixed since round 6 (by the graphics / UI agents; checked by eye here): talk and tutorial box
fills, unit header font and colours (status, outfit, item menu), save slot text colours, the
Status 2 capacity disc, the unit list panel, the "Ally" window colour, the stippled stat panel.
The base menus now match Dolphin (SSIM 0.80-0.95; the rest is the animated background and the
map sprite's animation phase).

1. **Battle close-up scene** (anim2/b_16380..b_16740, g_30240..g_30600): the close-up camera
   draws a flat grey floor and a grey / white sky where Dolphin has grass, forest and hills; the
   wide shots draw the forest but darker and without the lit dirt path. In the Boyd close-ups
   Ike (the defender) is not drawn at all; Boyd holds a sword-like shaft instead of the Practice
   Axe (weapon model or its attachment node). Owner: battle / graphics.
2. **Prologue ground black + event camera** (newgame/talk_prologue): unchanged. Ground black
   (trees, flowers, units drawn). Round 8: the 3D and event cameras are identical to Dolphin's
   there (RAM oracle) and the view bounds were fixed, so this is the terrain's own draw /
   culling. talk_boyd: the port's
   camera is over an empty slope with only Mist in view, Dolphin's is over the four units: the
   event camera's target differs, not only its distance. Script side checked: the C01 commands
   reach the registered handlers (fn_80013AE8 table in text_8019DB28.c: SetMapCamera
   fn_801A0060, InstantSetMapCamera fn_8019FFBC, CreateEventCamera fn_8019FE2C,
   SetEventCameraAt / Rot fn_8019FD40 / fn_8019FCD0 -> fn_80017840) and those convert the
   script's integer arguments the way the original does (fn_80017840 checked against the asm:
   ms / 16.666666 frames, point at 0x40 + n*0x14). The event camera's update / interpolation
   functions fn_80017C1C, fn_800180F4, fn_80018594, fn_80018B24, fn_80018E0C, fn_80018F08 are
   m2c drafts that do not match; they are the next suspects (ppcdiff them; run it with nothing
   else running). Owner: map.
3. **Map cursor corners** (newgame/moverange, ike_cursor, enemy_3): unchanged. Round 8: the
   corner animation drives the Y-rotation key instead of scale / translation (see round 8). Dolphin: four
   mirrored L corners tight around the tile; port: four top-left corners, spread wider. Also the
   yellow selection arrow above the unit is turned the wrong way (port: a flat triangle facing the
   camera; Dolphin: a narrow upright diamond, i.e. seen edge-on while it spins): same model /
   animation path (etc/curb.*). ppcdiff: the key evaluators fn_80063614..fn_8006555C, the
   sampler fn_80061A08 (draft, with its GQR helpers) and fn_80060060 behave as the original
   (20/20 each). fn_80062920 (node matrix: rotation order switch at node+0xEE, quaternion if
   flags & 2, scale/translation) is hand-written and matched, so the remaining suspects are the
   host data: the .g node flags / rotation order / scale fields after fe9_g_to_host, and the
   curve -> channel mapping (which curve feeds scale vs rotation) in fe9_ga_to_host. Owner:
   map/battle (formats.cpp).
4. **Battle HP panels** (anim2/b_15900, b_16500): the ally (blue) panel is still missing: only
   two rows of green bar segments on a dark strip; Dolphin draws the blue plate with name and
   weapon. Owner: battle UI.
5. **Name plates under talk windows missing or dim** (newgame/tutorial "Anna", anim2/b_16140
   "Mist"; talk_boyd's "Mist" plate is fine): the plate is drawn faint / without its fill in some
   windows. Owner: UI.
6. **Level-up screen** (anim2/g_30720, g_30840): the header plate ("Ranger  Lv 1") is cut after
   the class name (Dolphin: one plate to the right edge with Lv); the stat window matches.
   Owner: battle UI.
7. **Ike's model without his cape** on the map (newgame/talk_prologue, moverange, itemmenu;
   Dolphin: red cape). In battle scenes his cape is drawn. Owner: map (model / node visibility).
8. **Item menu wheel**: still a black disc where Dolphin draws the item icon wheel
   (newgame/itemmenu). Owner: UI.
9. **Ike's ring under the cursor**: the port keeps the blue unit ring when the cursor sits on
   Ike (ike_cursor, moverange); Dolphin hides it there. Minor.
10. **Support** (base_support): still on the base menu; moved to the map agent (see round 6
   notes below).
11. **Forecast Hit** (newgame/demo_3, demo_4): the RNG-seeded biorhythm phase, not a port bug
   (see round 3 note below; `FE9_RNG_SEED`).
12. Boot: progressive prompt, opening movie, title (see the boot pairs). The movie pair needs a
   Dolphin run made with the current frame map: the old Dolphin frames ended the movie earlier
   than the port's current map predicts (re-captured in round 7).

### Round 10: Support screen handover (2026-12-08)

State of the Support screen work (base_support pairs: support 0.84, support2 0.70). Open:
map sprites of the unit list in a row at the top (x/y look swapped: the row step lands in x),
"no units" box top-left and pink (Dolphin: x ~20..430, y ~170..250 of 608x448, tan), scroll bar
black (Dolphin green), "Conv left" 5 (Dolphin 0), "Select a unit." header missing.

* Fixed: faction gradient colours lbl_8036A9EC..lbl_8036AA28 (c568539a; alpha was 0). Not the
  visible Support difference (pairs unchanged).
* Dolphin MEM1 dumps (decomp-dolphin/build/dolphin-ref/oracle/support/, base_support DTM,
  non-dedup dump index): mem1_support_list.raw at 3040 (unit list), mem1_support_nounits.raw
  at 3250 ("no units" box). Command file: oracle/support/cmds.txt.
* Dolphin trace of fn_8017D9D8 (animated UI sprite, oracle/support_tr/trace_8017D9D8.txt):
  only two sprites per frame, x 82 y 264 and x -3 y 248 (decorations), so the unit map sprites
  are not drawn through it. The graphics agent's trace (P4_GFX round 13) lists the console's
  Support draw functions: fn_8001019C text, fn_80152010 rows (x 0xA, y 0x18 + 0x20 k, w 0xCA),
  fn_8005A79C affinity icons (x 0x10, y 3 + 0x20 k), fn_8010A998 sprites, fn_80154138 /
  fn_80153190 window (from fn_8016533C).
* A search of mem1_support_nounits.raw for the box rect as s16 (x,y,w,h) / (x0,y0,x1,y1) in the
  expected ranges found nothing: the window object stores it differently (floats, or relative
  to a parent).
* ppcdiff of the Support drafts (fn_80180624, fn_80180928, fn_80180AC8, fn_80181354,
  fn_80181454, fn_80181840, fn_80181DF0) was started but stopped before it reported (it runs
  > 30 min); run it again alone. Earlier: fn_80180624 / fn_80180928 match, fn_80181454 writes
  different floats.

Next steps: (1) port FE9_MEMDUMP at the same Support frames (base_support script, port frames
2750 / 3050) and diff the heap objects against the two Dolphin dumps (cursor/list/window objects
tend to sit at the same or nearby addresses; compare s16/f32 fields); (2) `trace fn_8010A998` and
`hook fn_80153190 r3:80` on Dolphin at frames 3030..3045 / 3245..3255 (Dolphin -d) for the sprite
rects and the window's args, and print the same on the port (TARGET_PC printf like
FE9_TRACE_NODEMTX); (3) "Conv left": the count comes from the support data; dump the
unit's support block on both sides.

### Round 9: after the sampler and billboard fixes, merged port (2026-12-04)

Fixed this round (here): the animation sampler fn_80061A08 handed fn_80063614 a garbage s16
frame on the host (its GQR helpers had no TARGET_PC body; 33fd667f); the node draw drafts
fn_8006A930 / fn_8006B39C compared the billboard bits against an unsigned literal, so plain
nodes took the Y-billboard path (bc81373d). Map cursor corners now mirrored and tight around the
tile like Dolphin's (anim4/pairs/b_15900); the selection arrow spins like Dolphin's.
Fixed by others and checked: prologue ground (talk_prologue SSIM 0.90), Ike's cape, talk_boyd camera (0.89),
battle scenes (ground, forest, both units, the axe; b_15900 0.88, b_16140 0.90), right HP panel,
level-up header (g_30740), Support screen opens (base_support 0.84).

Truth check (build/dolphin-ref/awardexp: the regress program save_awardexp replayed on Dolphin
from its FE9_PAD_LOG): the preparation list's stats page 2 is identical on both (Elincia Def 27,
Nasir 30 25 30 32 40 35 35, Tauroneo 29 20 27 24 40 30 25); the older regress reference with
+5 rows was wrong. Regress screens changed by this round's fixes and checked by eye as
improvements: newgame_enemy talk (ground drawn), late_enemy enemyphase (blue unit rings,
mirrored corners), save_outfit (base map seen from above like Dolphin's base view).

Ranked open differences (pairs: newgame/, base_*/, anim4/):
1. **Battle close-up framing** (anim4/b_16380..b_16740): the close-up camera frames Ike alone
   (Boyd off screen) where Dolphin frames both; consistent with the map agent's `_cam_` /
   charaAtk node finding. "Level Up!" text drawn about twice as large (g_30620).
2. **Support screen** (base_support/support, support2): the map sprites of the unit list are
   drawn in a row at the top of the screen instead of beside the names; "Conv left 5" where
   Dolphin shows 0; the list scroll bar black (Dolphin green); the "no units" message box sits
   top-left in pink (Dolphin: centred, brown).
3. **Name plates under talk windows** faint / without the brown plate ("Mist" b_16140, "Anna"
   tutorial); "Boyd" fine in talk_boyd.
4. **Tutorial "Ally" window** missing at the first cursor step (tutorial; timing to be checked).
5. Item wheel black disc (itemmenu; graphics agent: black in Dolphin too behind the icons).
6. newgame timeline: on this run the port reached the tutorial's end ~4800 frames later than
   Dolphin with the same input (A-mash then fixed presses), so the pairs after moverange_tut
   compare different scenes. Port determinism under load (other agents' fe9_host runs), or a
   slower dialog; the state-tied anim program (FE9_PAD_CTL + FE9_PAD_LOG) is the reliable pair
   source for the map part.

### Round 8: RAM oracle findings (2026-12-04)

Dolphin MEM1 dumps (build/dolphin-ref/oracle/: newgame/mem1_talk_prologue.raw at dump 5343,
mem1_moverange.raw at 14727, anim/mem1_boyd_wide.raw at 16302, mem1_boyd_closeup.raw at
16687; port counterparts in oracle/port_newgame/ via FE9_MEMDUMP) and hooks:

* **Map view bounds (FIXED, data conversion)**: the map camera's +0x28 / +0x34 (min / max of
  the ground area in view, fn_800193D8, a camera callback registered by fn_80018B24) were
  min = max = the camera target on the port (Dolphin: -7.87,-4.30 .. 10.02,12.77 at
  talk_prologue). The screen corners it unprojects, lbl_802682C8 (4 x {x,y,z}, +-1), are copied
  with lwz and read with lfs; gen_data had left them as disc bytes, so they read as ~0 and every
  corner unprojected to the screen centre. `lbl_802682C8 4` (and the 3D camera's default
  eye / target / up `lbl_8026B720 4`) in data_layouts.txt; a scan of host_data.c for other raw
  objects that look like f32 tables found no more. With the fix the port's bounds equal
  Dolphin's to 4 digits (`FE9_TRACE_VIEWBOUNDS=1`, text_800193D8.c). The prologue ground is
  still black, so the bounds were not its cause (or not the only one).
* **Prologue camera**: the 3D camera (lbl_803672F8: eye 13.22,13.61,-7.46, target 4.5,7.5,0,
  fovy 30, near 1, far 200, view and projection) and the event camera 0 (lbl_802CA2C8: angles
  -55 / 55, distance 13, target 4.5,7.5) are identical on both sides at talk_prologue: the
  camera is not what differs there; the black ground is a draw / culling difference of the
  terrain itself. In talk_boyd the port's view is still elsewhere (to check with a dump there).
* **Cursor corners (map/battle: animation channel mapping)**: hook of fn_80062920 at
  moverange (oracle/newgame/hook_80062920, 400 calls) against `FE9_TRACE_NODEMTX=0x3c,0x1ac`
  on the port. The corner model (8 instances, node 1, arg1 flags 0x1ac: scale + translation,
  no rotation) gets keys scale (1.12, 1, 1.12), translation (-0.136, 0, 0.364) on Dolphin
  (node matrix: scale 1.12, translation -0.323, 0, 0.239). On the port the same node keeps its
  rest values scale (1, 1, 1), translation (0, 0, 0.5), and the animated value lands in the Y
  rotation key (keys[4], 0 -> 98 over the loop), which flags 0x1ac never apply. So the
  animation drives the wrong channel: the curve -> channel index of etc/curb.ga (sampler
  fn_80061A08 and the evaluators match the original under ppcdiff, so the converted .ga data
  is the suspect: a channel id byte / bit field read from a swapped word). The selection
  arrow (flags 0x3c: scale 3, Y rotation spinning, translation y) animates the same on both.
* **Battle close-up camera** (anim/mem1_boyd_closeup.raw, `cam.py`): eye 7.25,15.66,34.64,
  target -17.72,7.00,0.047, up 0,1,0, fovy 30, near 10, far 5000 (the map camera has near 1,
  far 200). Port dump of the same frame to follow.
* **HUD quads**: `trace fn_8000770C` over the Boyd battle (frames 16300..16750) hit only 30
  times, all from fn_8005AA8C (two 24x24 quads: (10,38,24,72,24,24) and (10,235,48,96,24,24)):
  the HP panels do not go through fn_8000770C on the console either; their quads are built
  elsewhere.
* **ppcdiff of the event camera drafts**: fn_80017840, fn_80018B24 (39 run, 61 skipped),
  fn_80018E0C, fn_80018F08 match; fn_80017C1C (path interpolation) and fn_80018594 differ on
  random inputs (100/100, 98/100), fn_800180F4 skipped all. The end-of-path branch of
  fn_80017C1C was checked against the asm (same pointer use); the rest is open.
* **Boot**: the port plays the opening movie right after the progressive prompt (title at
  ~3400); in the Dolphin run the prompt does not appear and the title shows from field ~700,
  with the movie after ~2500 fields of title. The movie itself matches (SSIM 0.97, port 2000 vs
  Dolphin 4485, boot/pairs/movie_content.png): only the boot path differs between the runs.

### Earlier rounds (history)

Round 1-6 list (port a3956704 + fixes):

Paths are `build/dolphin-ref/<scen>/pairs/<shot>.png`.

1. **GXColor constants byte-reversed (FIXED, data conversion)**. MWCC keeps `const GXColor`
   initialisers in .sdata2 and copies them with lwz/stw; gen_data's dtk access hint emitted
   them as host-order words, so every byte reader got A,B,G,R. The save box fill
   (`lbl_8036B624` 19 1e 28 cd, dark slate at 80 %) became a 10 % red: the "oversized / odd"
   yes/no box (base_save/confirm). Fix: 85 such constants in `tools/port/data_layouts.txt` as
   `1` (bytes as on disc): the ones handed to GXSet*Color, fn_800072B0 (4-corner gradients),
   fn_80007668, fn_8004A864, fn_80049CB4/fn_80049174, fn_801FE84C/fn_80200A7C (window fills
   1a1e28cc), fn_801C6CBC (fades) ... except the THP K colours (text_800A5334.c already builds
   them from the host words; listing them turned movies green). After the fix the yes/no box
   matches Dolphin. The scan is pattern-based (`x = lbl; f(&x)` and direct arguments): other
   colour constants copied indirectly (like `lbl_8036B620` via a pointer) may remain.
   Runtime colour globals in .sbss2 (`lbl_8036C400..C518`: fog, copy clear, gradients) are
   written by game code; where that is a u32 store the bytes are reversed too (owner: game).
2. **Map cursor corners** (newgame/moverange, ike_cursor; Enzo's report). Dolphin: four large
   white L corners, mirrored (top-left, top-right, bottom-left, bottom-right), tight around the
   unit tile. Port: four smaller corners all in the top-left orientation, spread wider. Not GX
   state (all corner draws reach Aurora): the per-corner transform loses its negative scale and
   its size, i.e. the cursor model's node/joint scale (or its animation's scale keys) is not
   applied. Likely the model / animation conversion or the CPU transform path (owner:
   map/battle agent, formats.cpp / model code). The cursor is the model etc/curb.gs with its
   node file etc/curb.g (2 nodes, converted by fe9_g_to_host) and animation etc/curb.ga
   (flags 0x11, s16 keys, 4 curves with shift 14/15; two curves have negative values, e.g.
   0xcb2a, the likely mirror / offset terms; fe9_ga_to_host converts them); none of its draws go
   through GXBegin (all display lists). The key evaluator drafts (src/game/r8005F84C/wip
   fn_80063C2C & co., "does not match") are the next suspects (signed values / shift).
3. **Talk and tutorial box fill missing** (newgame/talk_prologue, talk_boyd, tutorial,
   moverange_tut). Dolphin: teal translucent (talk) and opaque dark green (Anna's tutorial)
   fills; port: only the frame, transparent. Same symptom as item 1 (a colour whose alpha
   lands in red), but the fill is not one of the fixed constants: likely a colour from
   fukidasi_en.cms / a runtime u32 colour store. Also the tutorial's "Anna" name plate is
   missing. Owner: graphics/UI (trace with FE9_TRACE_BEGIN + a pipe dump, see below).
4. **Terrain missing in the prologue event map** (newgame/talk_prologue): ground black, only
   trees / flowers / units drawn, and the event camera is farther away (talk_boyd: port zoomed
   out with a grey block, Dolphin close over the grass). The chapter map later draws its ground.
   Likely the event-map terrain model (display list / texture) or camera parameters (owner:
   map agent). Checked: same draw paths as the chapter map (57 vs 56 model display lists from
   fn_8006C2A4, one grid list from fn_800449C8, no terrain through GXBegin), same channel
   colours (ambient 738c6900 / acd29d00, material white) and fog (PERSP_LIN 31..60, colour
   9191b0, near 1 far 200), copy clear black: the ground mesh is drawn (or culled) but ends up
   the clear colour. Next: the camera of the event (distance) and the terrain mesh's culling /
   texture in that scene.
5. **Wrong unit colours / factions** (newgame/ike_cursor, moverange, tutorial): Ike's ring is
   green / cyan (Dolphin blue), the tutorial "Ally" window orange (Dolphin blue-violet), a dark
   3x3 tile square under the selected unit (Dolphin: invisible). Text colours: save slot "Adv"
   brown / "Base" pink vs gold (base_save/confirm), "Soldier" purple vs gold (status2),
   play-time digits orange vs dark. Probably the same byte-order class (colours chosen from
   tables / unit flags read as words) or a faction bitfield read wrongly; check after item 1
   with the pipe dump (owner: map / UI).
6. **Unit header font** (base_outfit/outfit, base_status/status1-3, newgame/itemmenu): "Lord /
   Lv 20 / HP 60/60" smaller, thinner and red-orange in the port, larger dark text in Dolphin.
   Font scale / colour of that text path (owner: UI).
7. **Portrait variant (FIXED, a3ade2af)**: fn_8003A064 / fn_8003A114 choose FID_IKE2 /
   FID_L_IKE2 (and Volke's) when unit bit 2 (unit+0x1BC) is set, comparing the unit's person
   with `(void*)fn_80019E8C("PID_IKE")`; fn_80019E8C returns a 32-bit game address (s32), so the
   cast never equalled the window pointer. Now `fe9_i2p((u32)...)` under TARGET_PC; the base
   loads IKE2.cms like Dolphin (outfit SSIM 0.89 -> 0.93).
8. **Status 2 capacity disc** empty gold in the port, filled cyan in Dolphin (status2); unit
   list panel teal / see-through in the port, solid blue in Dolphin (unitlist); stippled
   horizontal lines over the Atk/Hit/Avo panel (status1). Fill colours / alpha (UI; item 1
   class first).
9. **Support** (base_support): the port stays on the base menu with Support highlighted where
   Dolphin opens the Support unit list with the same input. With `FE9_TRACE_BASEMENU=1`
   (round 4): the base menu (definition lbl_802941E4) has its own A handler fn_8016A9D4; the
   items in order are handlers 80368120 (Outfit, vtable lbl_8029431C, select fn_8016ADE8 ->
   goto 0xD), 80368118 (Manage, lbl_8029436C, fn_8016AE7C opens a submenu), **80368104
   (Support, lbl_8029440C, select fn_8016B538 -> goto 9)**, 8036810C (Info, lbl_802943BC,
   fn_8016B25C -> goto 0xA), 80368128, 80368130 (Save -> 0xC, End). On A the Support select
   runs with state 0, finds BasesProc (proc 6) and calls fn_8000C070(proc, 9); label 9 is
   fn_80169E50 (fade), fn_80169BB4 -> fn_8017FB80 (creates the support screen process
   lbl_802955A8), wait, fn_80169BF4, fn_80169E2C, goto 3. Nothing appears (no fade by frame
   2600) and the 10 s process dumps show BasesProc back at its menu loop: label 9 either does
   not run or the support screen ends at once. Outfit (0xD) and Save (0xC) use the same goto
   and work. fn_80180624 / fn_80180928 (support screen drafts) match the original (ppcdiff);
   fn_80181454 (support screen draw, draft) writes different floats.
   Round 6 (traces, patch decomp-dolphin/build/dolphin-ref/support_trace_wip.patch): label 9 does
   run (fn_80169BB4, fn_80169BF4), but **fn_8017FB80 gets NULL from fn_8000CAA0**: the new
   support process (code lbl_802955A8, parent BasesProc 0x802A6978, slot 0x802A6B38) has its
   code word 0 right after fn_8000CAF0, with pc still at the script start and no func set, so it
   was freed before running a single command (fn_801812A0 / fn_801812CC / fn_80180F84 never
   run). Next: fn_8000CAF0's immediate run (`if (p->code && ...)`, the opcode table
   lbl_80283828) and fn_8000C540 (slot allocation): who clears the new slot; compare with Outfit's
   child creation, which works.
10. **Item menu**: black disc where Dolphin draws the item icon wheel (newgame/itemmenu);
    "Plain" terrain name missing in the terrain window (moverange). Atk / Hit / Avo 16/168/20
    vs 11/173/25: FIXED (a3ade2af): the biorhythm bonus table lbl_80277888 (fn_80165E90, 5 rows
    of {s8 x5}, copied with word loads) was a dtk-hint word swap; `lbl_80277888 1` in
    data_layouts.txt. Of the 203 hint-swapped objects it is the only one declared as bytes only.
    Still different in the attack demonstration's combat window (newgame/demo_3, demo_4): ally
    Hit 96 vs 91, enemy Hit 96 vs 100 (the weapon window's 9/100/4 matches): another term of the
    forecast. Analysed (round 3): most likely not a port bug. fn_801A8F80 (combat stats),
    the biorhythm functions and fn_801A80D8 behave as the original (ppcdiff); the gaps fit the
    ally's biorhythm row differing by +5 Hit / +5 Avoid (the enemy's 101 capped to 100 on
    Dolphin). The phase comes from person +0x58, and FE8Data leaves it 0 for most persons (283
    of 340 by our reading), in which case the loader (text_8001AC18.c) draws it from
    fn_8000CEE4, an RNG seeded from OSGetTick() in fn_80014790: random per boot on both sides.
    `FE9_RNG_SEED=N` (text_80014790.c, TARGET_PC) fixes both generators' seed on the port; to
    match Dolphin one would still need the tick value the DTM run reaches at that call.
11. Small: "Demonstration" banner text bright in the port, dimmed in Dolphin (tutorial); Ike's
    prologue model without his cape (talk_prologue).
12. Matches: title (SSIM 0.98), opening movie (0.97 at 1x), file menu / New Game (0.83, the
    rest is the animated background), progressive prompt, save menu, base menu (0.94),
    yes/no box after the fix. Geometry: the port's 640x480 output is the 608x448 EFB stretched
    to 4:3, like Dolphin's default window; at `FE9_GFX=offscreen=608x448` the port letterboxes
    to 597x448.

Not a port bug: the port's progressive prompt (Dolphin default has none); a Mac port could
return `VIGetDTVStatus` 0 to skip it (app decision).

## Debugging aid

A pipe dump helped find item 1: in gx_aurora.cpp, collect the `fe9_wgpipe_write` values after
each traced GXBegin (`FE9_TRACE_PIPE=F` together with `FE9_TRACE_BEGIN=F`) and print them with
the begin line; colours show up as `rrggbbaa` words next to the positions. The patch was not
committed (gx_aurora.cpp belongs to the graphics agent); it is a ~15-line change.
