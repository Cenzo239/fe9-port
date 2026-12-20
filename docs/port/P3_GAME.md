# P3 round 3: from the title screen into chapter 1

State (2026-12-02, branch `port`): headless and Aurora builds run the warning screen, the IS
logo, the **title screen** (rendered correctly), "Press START", the file menu (**New Game**
slot list, menu text readable), the difficulty select, the progressive-mode message box
(readable text from `mess/common.m`), then **New Game -> chapter 1**: `Scripts/C01.cmb`,
`Mess/c01.m`, the chapter title card, the map pack `zmap/bmap01/map.cmp` (terrain model,
props, texpack) and the unit placement are loaded and the event script runs into the map
setup. Run:

    FE9_CARD_DIR=<empty dir> FE9_PAD_SCRIPT=700:1000 FE9_PAD_REPEAT=120 FE9_AUDIO=off \
      FE9_RUN_SECONDS=150 build/port-host/fe9_host ../extracted/files
    # graphics: build/port-gfx/fe9_host with FE9_GFX=offscreen FE9_SHOT=1500,2100 FE9_SHOT_DIR=...

(Use an empty `FE9_CARD_DIR`: New Game creates the save file.) The repeated A press walks the
menus: frame ~1500 title, ~2100 file menu, then difficulty, chapter 1.

## Fixes by kind

### Per-label IS container converters (`port/include/fe9/isbin.h`, `formats.cpp`)

`fn_8003F87C` (container loader) converts header, relocation table, labels and relocated
pointer words, then calls `fe9_isbin_to_host`. That walks the labels: a registered pattern
(prefix, or whole label with `$`) gets a walker that converts records with layout strings
(`b` byte, `h` 16-bit, `w` 32-bit, `p` pointer word skipped, `x` skip 4; count suffix);
pointer words (relocation bitmap) are never touched, every halfword converts once per load.
Other port sources register their own layouts with `fe9_isbin_register("LABEL$", walker)`
(the audio thread registers `ENVTable` / `REVTable` / `SFXTable` of `Sound/gcfesnd.bin` in
`musyx_data.cpp`). Built in:

| label | layout | reader |
|---|---|---|
| `RID_*` (s/rect.bin, window/Rect*.bin, ending/RectFinale*.bin) | header {ptr, u8 n, u8, u16, f32, u8 x4, u32, ptr[n]}, elements by type 1..6 (sprite, window, text, list, colour rect, gradient sprite) | fn_80109F88 & the element vtables |
| `TUT_DATA` | u32 count | fn_8014D698 |
| `mapcapacity`, `mapextra`, `uniquepanel*`, `panelindex*` (zmap map.bin) | s16 x4 / 8 bytes + s32 / {s16 x4, ptr} / u16 arrays | fn_80041514, fn_80044450 |
| `.gs` models (container data + 4 = 0x20040723) | RD's fmt_gs layout: header, envelope header, materials, layers, groups, meshes | fn_8006CCBC & the renderer |

Fields the game reads with its big-endian stream readers (`fn_8001B84C` f32, `fn_8001B8E0` /
`fn_8001B894` u32) stay big-endian; those readers now return relocated pointer words in host
order (`fe9_isbin_word_is_ptr`: per-container pointer maps kept after each load).
Also: `.g` (`fe9_g_to_host`, from fn_80065F48) and `.ga` (`fe9_ga_to_host` replaces the
relocation fn_80063A14: header, tracks, curves, keys, sub-block slots) after RD's converters;
the font header's sheet format / width / height (0x18..0x20: text was one white quad).
`zmap/always/dispos.cmp` is a pack handed to fn_8003F87C (the console only stamps its first
entry name): the host conversion skips packs.

### host_tu.py (generic)

* **vptrm**: pointer data members of the classes vconv converts (virtual interfaces) become
  32-bit slots too (wstruct skipped classes with `virtual`; e.g. the BGM entry table read
  `names` 8 bytes wide). 214 classes.
* `T **` members: `ptr32<ptr32<T>>` (was `ptr32<T *>`, an 8-byte inner read).
* **m2c vtable-slot calls** `M2C_FIELD(.., T (**)(), off)(args)`: `fe9_anyfn<T>`, a 32-bit
  slot called with the argument types of the call (`(...)` would put them on the stack on
  Apple arm64).
* **stack-args**: declarations of functions whose definition passes arguments on the stack
  (>8 integer-class or >8 float parameters) get the definition's types for those parameters
  (Apple arm64 packs stack arguments by size): 372 declarations in 312 TUs.
* casts for "incompatible pointer types assigning", MTX / quaternion / libm prototypes (m2c
  calls `atan(x, f2)`: lenient prototypes): failing TUs 87 -> 60, game stubs 233 -> 222.

### Game sources (TARGET_PC only, main.dol: OK)

| file | what |
|---|---|
| text_80105284.c, text_80105474.c | glyph binary search: the comparator gets the window pointer (79k rebases / 10 s) |
| text_801E2014.c | save buffer slot `lbl_803682F0` as a 32-bit slot, `fe9_slot` for `T **` callees |
| text_80019558.c | the four 0x78/0x7C objects at 0x802CA2C8 are one block (others address `+0x78`, `+0x16C`) |
| text_8003F87C.c, text_80065F48.c, fn_80063A14.c | converter hooks (above) |
| text_8001B84C.c | stream readers: relocated pointer words in host order |
| text_80040B78.c | ENV cue list as 32-bit slots (fn_80145F58 fills ptr32) |
| text_800A5BB4.c | chapter title texture slot starts empty (a skip freed a stale word) |
| wip/fn_800661A8.c | GX colours by value as zero-extended words (a 4-byte struct left the upper half undefined; the shim took it as an address) |
| 7 files (text_80015ED4, _800169A8, _800294E8, _8004C148, _800ADEB0, _8014BEE0, _8014D204, wip/fn_8014BC10) | `fn_80015320` writes 8 mask bytes; the 4-byte buffers smashed saved registers |
| wip/fn_80068D84.c | material callback slots and fn_80069354 arguments |
| wip/fn_801D8E80.c | compiles as C++ (was a stub) |

### Runtime

* `FE9_TRACE_REBASE=count`: rebases per code site and caller, top 12 with every 10 s line.
* Rebase of "two slots read as one pointer" (both halves MEM1 addresses: `T **` parameters
  pointing at a 32-bit slot pair, e.g. the save object): the low word is used (reads only).
* card_dol.cpp: `time()` binds to the game's data object `time` (0x80368760): clock_gettime.

## Round 4 (2026-12-02, branch port-game -> port): chapter 1 map, units, opening talk

The headless run now gets through the whole map setup, loads every unit model of chapter 1
(`ymu/lord`, `troubador`, `greil`, `fighter` packs, `move2_N.ga`), runs the opening event
(scripted unit moves) and opens the first talk window (`window/talk2.tpl`, `Face/MIST.cms`) at
~45 s; it stops in the talk text processing (next blockers, 1).

### Fixes

| where | what |
|---|---|
| formats.cpp (map.bin) | `maplink` / `maplinkAt` / `maplinkAbs` counts (s16, read natively by fn_80045604: the big-endian count made it write tile flags far outside the map, garbage terrain ids, the fn_80023B80 crash), `mapcapacityB` / `mapextraB` |
| formats.cpp (`.g`) | node +0xEC is two halfwords (s16 index from fn_80065F48, u16 rotation order read by fn_80062920 / fn_800656C8: GPoseGetMtx "abnormal type" error) |
| formats.cpp (`.ga`) | sub-block key sets bounded by the next set and by the file size (file cache lbl_802F04E0 +0x38 data / +0x3C size): slot 0 of the unit animations has sets 6 bytes apart, converting them swapped the halfwords of the following model and of the next heap block header (free-list corruption, crash in fn_800C53B0). `FE9_TRACE_GA=1` lists every converted `.ga`. |
| host_tu.py **bitfix** | MWCC bit-field order for game TUs: each run of bit-fields of one storage type is redeclared unit by unit in reverse order (clang allocates from bit 0, MWCC from the top), a partial unit gets an unnamed filler in its low bits; structs where MWCC could pack a following member into the free bytes, unions and unknown types are left alone. 1165 structs. Value semantics (same bits of the unit's value); byte views of u16/u32 units still differ on the little-endian host (unit +0x1A4 is read as u16 and as u8 by the save code: open). MusyX / libraries (>= 0x80230000) and r800AE5A8 are excluded (port/dol-extra sound code shares their structs). |
| host_tu.py **larr** | block-scope arrays of pointers `T *a[N]` -> `ptr32<T> a[N]` (m2c search keys like `search[12..13]` in fn_80183D7C are read by callbacks at +0x30 / +0x34). 40 functions. |
| text_8006D378.c | **CPU skinning in C** (fn_8006D378 replaces the locked-cache pipeline and the paired-single kernels fn_8006D828 / D54C / D66C): per envelope batch (0x18 bytes, big-endian: u16 matrix[4], u8 weight[4], s32 offset, u16 size, u8 vertex offset, u8 n, u16 count2, u16 count4) the palette matrices are blended (GQR7 u8/256 weights; one matrix used as is), the block is copied, units of a position + 1 or 3 directions are transformed through GQR6 (big-endian quantized s16) and stored at the same offset of the output array |
| text_80106DC8, text_8004ABD4, text_80198CA4 (event script unit), text_8019EA48, wip fn_8011E4B8 | compile as C++ host TUs (were C fallbacks with 8-byte pointer slots, or stubs): one C type per function (`FE9_ARG3_8019D51C`), declarations of undeclared callees, `FE9_U32_NULL` for `(u32)NULL` compared with pointers, fn_8011FFE0 gets the object still in r3 |
| text_8004EB14.c | `M2C_FIELD((short)arg0, ...)` (matching hack truncating the pointer) |
| text_8018DDA8.c | texture table entries {tex, palette} as two 32-bit slots (`ptr32<void> *fn_8006EDD8`) |
| wip fn_80061A08.c | `sp30` is an array of 32-bit pointer slots; the track pointer steps 0x10 bytes (the draft stepped 0x40) |
| text_8005B010.c | the game's fatal error screen reports file, line and message through OSReport / OSPanic |
| text_80007898.c | draw-node callback +0x1C and its argument +0x20 are 32-bit slots (`FE9_NODE_CB`, 12 sites) |
| 7 TUs with `TalkUi` | `cond ? NULL : self->slots[i]` is ambiguous with ptr32 slots: the struct conversion was dropped, slots stayed 8 bytes |
| text_80122998.c | fn_80122A2C: the line buffer cursor (+0x40) is a 32-bit slot |

Lessons: `#if TARGET_PC` copies of a line that opens a brace (`if (...) {`) confuse host_tu's
alias scopes (the alias rename ran past the function end): use a macro defined once at the
top instead. A source TU and a "whole unit" copy (text_80198CA4 = all of 0x801833E8..
0x801A2AB4) both define many functions; check which one the link keeps before editing.

Quick loop used this round: regenerate one TU with `host_tu.py gen SRC DST` into
`build/port-host/tu/gen/SRC(.cpp)`, mark it `ok` in `tu/status.tsv`, then
`tools/port/host_build.sh --no-tu` (seconds instead of 4 minutes).

## Round 5 (2026-12-02): opening dialogue, training battle setup, player phase

Headless with `FE9_PAD_REPEAT=30` (A every 0.5 s) the chapter 1 opening dialogue runs to the
end (faces MIST, GREIL, BOLE, event BGM), the training battle data loads (fighter battle
animations), the player phase starts (`yme/EID_PHASEPLAYER.cmp`, `gcfe_bgm_fase_pl01`) and
the map processes run (E_BMapVisualiz, E_UnitInfo, E_TerInfo, E_CtrlInfo, E_MapWeather,
E_MapShader). `FE9_DUMP_PROCS=1` lists them.

| where | what |
|---|---|
| wip fn_8011FB58 | the talk face slots at +0x48 are 32-bit (`s8 **slot` stored 8 bytes into the next slot: the 0x5000 "upper half of a host pointer" seen in round 4) |
| text_8001E71C | item kind flags written with `*(u32 *)(item + 0x3C) \|=`: the low word of a native u64 is at +0x38 on the host (`FE9_ITEM_FLAGS_LO`). Ike's sword went to the inventory slots (0x1EC) instead of the weapon slots (0x1CC); the equip event read a null item |
| text_8000AEB4 fn_8000B1C0 | script command 0x12 calls its function with the process in r3 (the draft called it with no arguments: E_PhaseChange got a script pointer as its parent) |
| text_800651FC | the animation handle is a chain of two 32-bit slots |
| text_8006D378 | a model without envelope block is skipped (player phase effect model 0x80b3cce0; the console would read through null) |
| os_dol.cpp `fe9_vformat` | sprintf / vsprintf / OSReport take %s arguments that are 32-bit window addresses (stack slots with an undefined upper half) |
| host_tu.py **va-decl** | declarations of sprintf / printf / snprintf / ConsolePrintf / OSReport / OSPanic with extra named parameters (`sprintf(void *, void *, void *, ...)`) keep only the standard ones: on Apple arm64 named arguments are in registers, variadic ones on the stack |
| host_tu.py **abi** | file-scope declarations taking a struct by value whose definition takes a pointer (PPC EABI), or returning a struct whose definition returns void with a leading out pointer (MWCC hidden pointer), become `f__abi(...) __asm__("_f")` + a static inline shim with the C++ signature (13 TUs; fixes fn_800AEA74's GXColor fade colours). Definitions of struct-returning functions are not converted (only 25 functions mix the two forms; the save agent fixed fn_8013FCE0 / FC68 / 80144E34 by hand) |
| text_800535B0, text_8009A514, text_800A022C, text_80093154 | compile as C++ host TUs (declarations of implicitly declared callees); failing TUs 58 -> 45 |

Debug aid: `fn_8005B010` prints the game's own fatal error (file:line, message). Find a stray
store: put the `OSReport` checks in the generated TU (build/port-host/tu/gen), rebuild with
ninja, restore (lldb attached to a running fe9_host stalls the game thread; launching under
lldb is unusable with the rebase faults).

## Round 6 (2026-12-02 late): past the player-phase start

The headless run now reaches ~90 s: the player phase starts, the map UI processes run
(E_UnitInfo status panel, E_TerInfo, E_CtrlInfo) and the first model (re)loads for the map
units go through fn_800F2E70 -> fn_800616A0 -> fn_8006CC6C. Fixes:

* allegiance masks: `u8 allegMask` with `fn_80015320(0, &allegMask)` (8 bytes written) in the
  E_Bless / turn-token units (text_800AD24C, _800AD724, _800AD9C8, _800AE0D4): this was the
  "clobbered x26" crash in fe9_game_main. Found with a `-fstack-protector-all` build
  (`cmake -S port -B build/port-host -DCMAKE_C_FLAGS=-fstack-protector-all
  -DCMAKE_CXX_FLAGS=-fstack-protector-all`, then reset to ""): os_dol.cpp's
  `__stack_chk_fail` prints the caller (the function right before the return address).
* host_tu.py m2c-vslot: vtable slots `T (**)(A..)` / `T *(**)(A)` (not only `T (**)()`) are
  32-bit slots (fe9_anyfn<T>, which also tests as bool) -- fn_8006F9F4 and 338 others.
  This commit (4f7427bd) is on port-game only: decomp-port has uncommitted changes to
  port/include/fe9/endian.h.
* host_tu.py: unnamed-struct assignment casts after a `case N:` label (text_80126A60,
  text_801042A8 compile as C++).
* gen_data.py: data_layouts.txt applies to mixed objects (with pointer words) too;
  lbl_80279900 (unit status panel: icon ids u16, positions f32) in host order.

## Round 7 (2026-12-02 night, paused): the tutorial on the first map

Headless (`FE9_PAD_REPEAT=30`, 400 s) the game now gets past the player-phase start into the
chapter 1 tutorial: `Scripts/C80.cmb`, `Mess/tut.m`, the marking effect `yme/EID_MARKING2.cmp`,
the terrain / balloon windows, the talk window with Anna's face (`Face/ANNA.cms`), then
`Face/GMERCENARYS.cms` (~100 s), and stops in the face drawing (blocker 1 below). Fixes:

* the fn_80068558 blocker: `etc/curb.gs` (map cursor model) has version 0x20031201 with the
  same header layout; formats.cpp converted only 0x20040723 models (its material table read
  big-endian); both versions are converted now, the version word is kept.
* fn_80013C78: a CM script's entry list as 32-bit slots.
* host_tu.py static-bss: `static T lbl_X[N];` (no initializer) of a GameCube .bss object
  becomes `extern` (gen_data defines it at its address). fn_800C2750 had private copies of
  the CM script contexts lbl_80320040/60/80, so the tutorial ran on an uninitialised context
  (null script stack); the FaceResMan tables lbl_803392E8 & co. are shared now too.
* fn_8011E4B8: `*M2C_FIELD(x, s8 ***, 0x34)` (slot holding a slot) via `FE9_SLOT34`.
* fn_8005AC24: the vtable call passes its GXColor by reference (PPC EABI), as fn_8005A79C
  expects.
* formats.cpp: `FID_*` face records (header {ptr x3, s16 x6, u16, u16 sheet index at +0x1A,
  u8 x4}, then 0x1C-byte parts {ptr x3, s16 x8}) converted on load.
* host_tu.py m2c-vslot for slots with parameter lists / pointer returns (fn_8006F9F4).
* gen_data.py: data_layouts.txt for mixed objects; lbl_80279900 (unit status panel).

Debug helpers used this round (scratch, not in the tree): regenerate one TU with
`host_tu.py gen` into build/port-host/tu/gen and `host_build.sh --no-tu`; symbolize frames in
the window image alias (`0x5000xxxxxxxx`) by mapping them to `0x1xxxxxxxx` minus the slide of
a named frame; temporary `OSReport` checks in the generated TU.

## Round 8 (2026-12-03, paused): the first map menu

Headless (`FE9_PAD_REPEAT=30`, 400 s) the tutorial now runs through the mercenary portrait
(~100 s) and the A presses open the **map menu** (fn_80024398 building the items, ~120 s).
Fixes:

* face/facedata.bin (loaded by fn_8007C408 via fn_8003FCCC: a container without labels,
  count + 0x20-byte records) -> its s16/u16 fields to host order in fn_8007C408 (the face sheet
  index read 256). The FID_ label walker of round 7 never ran and is removed.
* host_tu static-bss: tentative pointer-array definitions (`void *lbl_X[8];`, C common
  symbols) of .bss objects become extern 32-bit slots (FaceResMan cache lbl_803392E8).
* host_tu wstruct: `T *volatile m` members are 32-bit slots too (the map menu record of
  fn_80073E70 had an 8-byte `table`: the menu definition lbl_80367414 had no vptr).
* fn_8000B344 (script command 0x0F) passes the command address in r4 like the original;
  fn_8001FB04 (path walk) without the sign-extending (s32) pointer cast; map menu item checks
  fn_8002B2E8 / B758 / B89C get the selected unit (r3) from fn_800777D4's drafts.

## Round 9 (2026-12-03): tutorial map, back to chapter 1, training battle setup

Headless (`FE9_PAD_REPEAT=30`): the tutorial event switches to the tutorial map
(`zmap/T1/map.cmp`, event context lbl_80320080), returns to chapter 1 (`zmap/bmap01/map.cmp`
reloaded, context lbl_80320040 with its script restored) and the training battle preparation
runs (battle unit setup fn_801A981C); then the main event context crashes (~140 s).
Fixes:

* text_80077574 / text_800776A0 compile as C++: MWCC returns the `Flags` byte struct through
  a hidden pointer (fn_8009233C(out, unit), vtable slot +0x5C (out, this)); written as such.
* gen_data.py: `D_XXXXXXXX` (m2c names) are absolute aliases of `lbl_XXXXXXXX`
  (D_802EF4C8 had been a zero stub the map menu wrote into).
* host_tu wstruct converts `T *volatile` members; fn_801A949C's `*(void * volatile *)` reads
  as 32-bit slots; fn_8006FE44 vtable slots as 32-bit words; script command 0x0F passes r4;
  map menu item checks get the unit in r3.

## Round 10 (2026-12-03): the event-context crash was FE9_AUDIO=off

The ~140 s crash (E_Event running a context whose pc is 0) is not a context-sharing bug.
Analysis (asm of fn_800C068C / fn_800C0750 / fn_801270A4 / fn_800C054C):

* fn_800C0750 (tutorial start) saves the pcs of E_BMapMain / E_BMapPlph, kills "E_Event" and
  switches the default context to lbl_80320080; fn_800C068C (tutorial end) restores them,
  switches back to lbl_80320040 and starts an E_Event that resumes the saved C01 script
  (label 0: no reset). It parents that E_Event under fn_801270A4(): the last unlocked
  (lock 0, flag 2) process in the E_BMapPlph / E_BMapMain subtree, so that it blocks the map
  sequence until the resumed script ends.
* With FE9_AUDIO=off MusyX never runs a frame, so the BGM slot of BGM_PHASE_PL1 stays
  "playing" and E_BMapBGMWaitOpening (fn_8002D854: waits until no phase BGM plays) never
  ends. fn_801270A4 then picks that process instead of E_BMapMain; E_BMapMain is not blocked,
  starts E_BMapPlph, whose event check (fn_800BF574, type 0xF events) starts a second E_Event
  on the same context while the first waits in isFading. The second one's script ends (pc 0)
  and the first then runs a dead context.
* With FE9_AUDIO=null (no device, MusyX paced in real time) the run passes: the resumed script
  finishes (Fade / isFading / TalkEvent), chapter 1's player phase starts (~read 7300,
  t = 140 s) and runs past 420 s without a crash. **Headless test runs must use
  FE9_AUDIO=null (or wav:), not off**, once they go past the opening.

Fixes: fn_8000C60C passes the process to fn_8000C6AC (the draft called it with no argument;
r3 holds it on the console). pad_dol: FE9_PAD_REPEAT_UNTIL=U (A presses from read 0 to U,
then the FE9_PAD_SCRIPT presses), FE9_TRACE_PAD logs every 600th read.

## Round 11 (2026-12-03): the 3D map draws

The drawables reached the model draw (fn_8006C2A4) but were culled (fn_80047B00 projects each
object's box with the camera matrix lbl_803672F8+0x64: NaN corners) or drawn with an infinite
projection. Three causes, all game side:

* tanf / sinf / cosf / sqrt (src/game/r801FC634/tanf.c) were `(void)` passthrough drafts: on
  the host tan(garbage) = 0, cot = inf, C_MTXPerspective gave inf in [0][0] / [1][1].
* fn_80023068 (map height at a point) reads lbl_80268CE8's f32 corner vectors as native words;
  the object is mixed (7 string pointers first), so gen_data left the floats big-endian: zero
  normal, height -inf, camera eye / target z -inf. data_layouts.txt `lbl_80268CE8 31*4`.
* fn_8014CAD4 called fn_80023068(map) with the position left in f1/f2; the lenient host
  prototype passed (0, 0).

Note: the headless build's mtx / vec functions are inert stubs (C_MTXPerspective,
PSVECCrossProduct, PSMTX44Concat), so camera / culling math can only be checked in the Aurora
build. Screenshots: the chapter 1 opening talk over the forest map, Anna's tutorial over the
grid, Ike's Items menu over the map (scratchpad shots7).

## Round 12 (2026-12-03, paused): unit control on the chapter 1 map

Aurora, `FE9_AUDIO=null`, pad script (`FE9_PAD_REPEAT_UNTIL=8400`, then B x4 to close menus,
A on Ike, right x5, up, A, down, A): the player phase is controllable. Ike is selected, his
move range and the movement path arrow draw, the cursor moves him to (8,8), and the Items /
Wait menu opens with Wait selected (scratchpad shots12: shot_6925 move mode, shot_7150 path,
shot_7350 menu). Positions (headless unit-map dump): Ike (3,9), Mist (5,2), Greil (6,2),
Boyd (9,7); Ike's 6 moves do not reach Boyd on turn 1, so Wait -> enemy phase -> Boyd attacks.

Fixes this round:

* host_tu slot32: `((T **)fe9_p32(*(uint32_t *)E))` dereferenced / indexed read 8-byte
  elements; the element type is now ptr32<T> (124 sites, 39 TUs).
* host_tu dptr fallback `pp32<T>` (fe9/endian.h): functions whose `T **` -> `ptr32<T> *`
  conversion broke the compile (568, mostly item-slot cursors `void **slot =
  fn_80037BBC(unit, i); *slot`) get pp32<T>, which converts to and from T ** for calls
  (422 functions). The dptr scan no longer takes products (`a * *p`) for declarations.
  No TU status change (3582 TUs).
* fn_801007A0 (Wait command): item slots as 32-bit pointers (TARGET_PC).
* fn_800FCF48: map table indexed through a pointer instead of a 32-bit integer (the truncated
  address landed in an index register, which the fault-time rebase cannot repair). Committed
  with main.dol: OK; not yet run (the pause came first).

Open findings:

* Unit and map-cursor models do not draw (terrain, trees, grid, UI, path arrows do). At frame
  6900 the draw lists hold 44 model draws (fn_8006CAB0 / CA8C / CA68 -> fn_8006C2A4); which
  of them are the units (ymu/* packs, skinned through fn_8006D378) was not identified yet.
  Next: log per fn_8006C2A4 call (instance, model, meshes, `flags & 2` skinned meshes that go
  through fn_8006B39C, culled by fn_80068D84) at one map frame in the Aurora build.
* The move-range tiles draw as long blue / orange spikes (overlay quads, fn_80049E24 and
  relatives: per-corner heights from fn_8002300C, or the GX vertex format).
* `host_tu.py check FILE` (one file) rewrites status.tsv with that file only; the next
  `host_build.sh --no-tu` then builds stubs for every other TU. Run the full check after it.

## Round 13 (2026-12-03): enemy phase, battle scene construction

The pad script of round 12 now gets through Wait and the enemy phase: Boyd moves next to Ike
and the battle starts (fn_800D540C -> battle scene constructor -> fn_800D0C5C). Fixes:

* host_tu **i32ret** pass: 128 functions defined returning s32 / u32 (a Wii address) but
  declared returning a pointer in other TUs (2803 declarations in 1456 TUs) return
  `i32ret<T>` (fe9/endian.h, fe9_i2p on use); the `T **` form (item slot getters
  fn_80037BBC / fn_80037BD0) reads 32-bit slots (`*fn_80037BBC(u, i)` in the AI).
* host_tu **segment trim**: the eight segment files that hold their whole unit (cut-down
  source did not compile with MWCC; text_800C40F4, 32k lines) compile only their own .text
  range (other fn_ bodies become prototypes): text_800DFAE0 / 800E378C / 800E81A0 /
  80101F0C compile now (their battle functions were stubs).
* Enemy AI drafts: r4 passthroughs fn_8009339C(unit, item), fn_800951D0(unit, slot);
  fn_800FCF48 map table through a pointer.
* text_800CF5B8 compiles (fn_800D0C5C, the battle start, was a stub): block-scope prototypes
  of fn_800D0C5C_body.inc conflicting with the TU's are skipped there.
* **fn_800D38BC** (battle scene constructor, 0x1A3C bytes) is `return arg0;` in the decomp:
  TARGET_PC now runs its m2c draft (tools/m2c_draft.py + m2c_frame.py --fix; prototypes
  from the definitions with default arguments; r3 / f1 passthroughs and
  allocate-then-construct calls checked against the asm).
* fn_800CB90C: the String copy constructor gets its source (r4) and a 12-byte temporary.
* data_layouts: four more mixed objects with f32 constants (lbl_8026AA98, lbl_80272C00,
  lbl_80274EE0, lbl_8027D540).

Unit models: the four unit instances (unit table 0x802B14E4 + 0x1C) are in the draw lists and
issue their display lists (skinned meshes, `flags & 2`, through fn_8006B39C), yet nothing is
visible; next: the bone matrices fn_8006B39C loads (GXLoadPosMtxImm) for one unit mesh.

`tuone.sh` (scratchpad) checks a few TUs into a scratch dir and merges gen + status
(`host_tu.py check FILE` alone rewrites status.tsv with that file only).

## Round 14 (2026-12-03): battle constructor, frame-clocked pad scripts

* `FE9_PAD_CLOCK=frames` (pad_dol): the pad script counts game frames (VIFlush), not
  PADReads; under host load the read-clocked script landed in other game states. The battle
  script (frames): `550:1000,6420:0200,6450:0200,6480:0200,6510:0200,6880:0100,6925:0002,
  6955:0002,6985:0002,7015:0002,7045:0002,7075:0008,7120:0100,7230:0004,7280:0100`, then A
  every 60 frames from 7500; `FE9_PAD_REPEAT_UNTIL=6400 REP=30`.
* With the stubs agent's text_800C7F10 (fn_800C8A9C) the battle scene constructor runs
  further: fn_800E8504 -> fn_800E82D8 crashes calling v11 / v5 of its object: the word at
  +0x10 (taken as the vptr by the draft's struct) holds a GameCube code address, so the
  "vtable" is read from host code bytes. Next: the object layout of fn_800E8504 (vptr
  offset) against the asm.
* Unit models: fn_8006B39C's per-bone matrices are sane in object space (scale 0.2, tile
  translation, e.g. (8, 14, 0.2)) but the final matrix after `PSMTXConcat(fn_80067FDC(), m)`
  keeps that translation (the view applied carries no translation): the matrix the skinned
  path takes from fn_80067FDC at that point is not the map camera's view.

## Round 15 (2026-12-03): fn_800E82D8 vtable is right; saved register clobbered in v5

Logged in fn_800E82D8 (battle scene: XML layer list): the object's vptr (+0x10) is the
vtable lbl_8028E200, slot 0x1C = fn_800E81A0, slot 0x34 = fn_800E6E5C, and fe9_vslot
returns the host functions; v11 (fn_800E6E5C) returns a valid "Layer" object. The crash is
after v5 (fn_800E81A0) returns: fn_800E82D8's callee-saved x21 comes back as 0x1_00000000
(two u32 words 0 / 1), so fn_800E81A0 or a callee (fn_800DF700 / fn_800DF6DC String copies,
Owner v2 = slot 0x10 of the layer owner, Child v4, fn_800DC018 / fn_800DC010,
fn_800DFFB8) overwrites its own saved registers: a stack local smaller than what is written
into it. Next: -fstack-protector-all on text_800E81A0 / the callees (the method of round 4)
or log the frame before / after each call.

## Round 16 (2026-12-03, paused): the stack smash in the battle constructor

`-fstack-protector-all` on the callees of fn_800E82D8 (objects recompiled by hand, then
host_link + link) caught it: fn_800C8DCC (XML attribute lookup) stores a 0x20-byte value;
fn_800E6E5C (v11 of the layer list) gave it a 12-byte `String sp28` and lost its saved
registers (fn_800E82D8 then dispatched v5 through a zeroed constant: the window-address jump
and the x21 / x22 symptoms of rounds 14-15). Fixed (TARGET_PC, all copies). Other
fn_800C8DCC callers pass 0x20-byte values (u32 v[8], LocalXmlValue); a 12-byte destination
elsewhere would show the same way. Not run yet after the fix (pause).

Battle script: FE9_PAD_CLOCK=frames, FE9_PAD_REPEAT_UNTIL=6400, REP=30, PAD as in round 14
(scratchpad battle_pad.txt), FE9_AUDIO=null, Aurora offscreen; the battle starts ~frame 7800.

## Round 17 (2026-12-04): unit models visible; battle scene constructor runs

* Battle script re-timed after the stubs agent's VIFlush fix (VIFlush ~ retraces):
  scratchpad battle_pad2.txt (`550:1000,9050:0200,...,9700:0100`, then A every 60 frames from
  9900), `FE9_PAD_CLOCK=frames FE9_PAD_REPEAT_UNTIL=9000 REP=30`; the enemy phase starts the
  Boyd battle at ~frame 10200.
* fn_800DFC2C (v0 of the layer list: stable sort by fn_800DF6B0) passed the sort the guest
  begin / end as sign-extended `(void *)(s32)`; the element pointers came back rebased into the
  window, so `hole > begin` never stopped and the insertion sort read before the list (crash in
  fn_800DF6B0 at window 0x2b). Fixed (fe9_p32).
* Unit / cursor models: the view matrix (fn_80067FDC) was right all along; the bone palette was
  NaN. fn_80063614 (animation sampler, hand-written draft) dequantises key values with psq_l
  through GQR5, and its SetGQR5 / LoadQ5 helpers were no-ops on the host (uninitialised
  results). Now through fe9/gekko.h (fe9_gqr, fe9_psq_l); same for fn_8006CF60's morph helpers
  (GQR_LOAD returned 0). Units and the map cursor draw (shots169/shot_10200).
* Battle hang after zdbx.cmp ("DVD path -> -1", game waiting in fn_8005D474 under
  fn_800C91EC): fn_800E8154 passes r4 (the layer file name String) through to v12 =
  fn_800E82D8; the draft called v12() without it. Fixed (TARGET_PC signature with arg1; the
  fe9_800D38BC_m2c prototype was `(void * = 0, ...)`: on arm64 Apple variadic arguments go on
  the stack, so extra arguments through a `...` prototype never reach a register parameter).

## Round 18 (2026-12-04): battle scene constructor through, unit models load

Fixes (all TARGET_PC; main.dol: OK):
* fe_string.h String keeps the 12-byte layout (`ptr32<char> data`): SVec element arithmetic
  in the C++ units stepped 0x10 against the 0xC of fn_800CA18C (2 GB allocation).
* fn_800CBF24 (const char * + String): 12-byte temporary; fn_801CA1DC: r4 passthrough (the
  window) to fn_801CB280 and a 12-byte name String; fn_8011CAAC: full-width positions.
* data_layouts: lbl_8027B620/30/40 (battle unit setup templates, copied by words and read by
  bytes): the set-terrain flag read 0, no terrain, lbl_80330EAC + 0xCB0 NULL.
* fn_800CC10C keeps the battle object full width (its name map is a tree whose end node is
  the header; a truncated header address never matched).
* fn_800D59CC (map<String,String>::operator[]): the draft compared the found node with an
  unset slot as its size; every lookup inserted an empty entry ("zu//_sw.cmp").
* String-returning functions from the C++ units: MWCC passes the result slot as the first
  argument, clang uses x8 / registers. fe_string.h shims (fn_800CBF24, fn_800CB90C,
  fn_800CB8A4, fn_800D5D04, fn_80199318, fn_801134EC, fn_801165B4) and slot-first entries
  for the two C++ definitions.

With these the battle scene loads its units (zu/fig1, zu/reng), weapons, background and
camera. Since the late agent's AI tables (5b3d20e1) Boyd only moves next to Ike in the
prologue enemy phase and does not attack, so the Boyd battle no longer starts (reported). The
tutorial Demonstration (C80) attack forecast then crashes in fe9_GXLoadTlut: gBound[] points
into std::vector gTex, which reallocates (reported to the gfx agent).

Runs: FE9_MOVIES=0; scratchpad bin/battle.sh (PADF battle_pad3.txt = A every 60 frames up
to 18000, QF / QF1, RUNSEC); never pkill fe9_host (other agents' runs).

## Round 19 (2026-12-04): the Ike vs Boyd battle plays through

Path: in the prologue Boyd only taunts (SEQ_NOATTACK / SEQ_NOMOVE, as on the console), so the
battle comes from the player phase: after the tutorial Demonstration, Ike moves next to Boyd,
Attack, weapon, target, A (scratchpad pad5.txt / pad6.txt with bin/battle.sh, FE9_MOVIES=0;
FE9_PAD_SCRIPT takes up to 512 presses now). The battle scene runs both rounds (HP 18 -> 9
-> 0 and 19 -> 11), the Exp bar (63) and returns to the map (Boyd's post-battle talk).

Fixes (TARGET_PC; main.dol: OK):
* MWCC returns structs through a hidden first argument. fe9/vcall.h: virtuals returning any
  class but the scalar wrappers (ptr32, pp32, i32ret, be32 ...) pass the slot first (an
  8-byte Vec2 getter wrote its result over the object, a Vec3 one read registers);
  fn_801136EC / fn_800E4E7C slot-first; host_tu abi pass also for `extern "C"` declarations;
  fn_80114AF0 / fn_80114124 call fn_801134EC slot-first.
* host_tu pastes `#include "X.inc"` bodies into the unit (fn_800D0C5C_body.inc was compiled
  raw: 8-byte reads of 32-bit slots, host vtables); its two hand-written vtable calls go
  through fe9_vslot.
* Pointer width: fn_800DDAA4 (map at +0x58 with the full-width object, typed
  fn_800DE73C call), fe9_800D38BC_m2c (lbl_80330EAC as u8[]: the round stream at +0x8A0 and
  the units at +0x28C / +0x56C / +0x84C), fn_800D5DB0 / fn_800DD87C (s32 positions rebuilt as
  window pointers; the erase dropped the last element and kept freed children), fn_800DE9FC
  (masked parent link), fn_800DEF00 and the layer list helpers (`T **` members that had
  become 8-byte host pointers), fn_80065484 (event entry select), fn_800FFC58 (AI item slots).
* Passthroughs / drafts: fn_800E4688 passes r3-r5 to its base constructor; the layer find
  wrappers (fn_800E7DA4 ...) return the object found; fn_800D5DB0 set its source pointer only
  in the in-place branch (first round record = stack garbage); fn_800CDFFC (round dump with
  printf of 32-bit strings) skipped; itoa fn_80238ABC written out (MSL fn_8023108C missing).

Regress (tools/port/regress.sh) passed 9/9 before landing the vcall / host_tu changes.
Battle HUD visuals (grey ground under the floor, right HP panel, glyph rows) are with the
graphics agent.

## Round 20 (2026-12-04, paused): Animation On prologue and chapter 1

* newgame_anim (regress): new game with Animation On through the prologue battle scenes,
  the in-scene level-up and the C02 cutscene to Chapter 1 (PASS, ~590 s). The reported
  fn_800C9400 <- fn_80115AF0 crash no longer reproduces (gone with the fn_800D5DB0 srcp fix).
* newgame_chap1 (regress): the same plus Chapter 1, five player turns with enemy phases
  (bandit battles with helg / fig1 / reng models; PASS, 1149 s, 66027 frames).
* Crash fixed: fn_80151D50 (battle effect `new Effect(..., Vec pos, Vec dir, 0)` from
  fn_801146BC / fn_80114840 / fn_80111AE8) read its Vec parameters through f32 pointers
  (MWCC passes by-value structs through a pointer to a copy) while clang passed the
  trivially copyable Vec {f32 x,y,z} as an HFA in s0-s5: NULL position. TARGET_PC Vec copy
  ctor makes clang pass it indirectly. Same class: Col {u8 r,g,b,a} by value to
  fn_801FE84C / fn_80200A7C (read s32 *): TARGET_PC passes &copy.
* Pad scripts are coarse: c1turn5.png ends in the Base Data unit list (Ike Lv3, Oscar Lv3,
  Boyd Lv2), so the turn inputs do not drive targeted attacks yet.

## Round 21 (2026-12-04): base Support screen opens; battle close-ups investigated

Support (port d348d59b, 971ee3b8, bfdbb99e; regress 18/19, save_status refs refreshed):
* gen_data.proc_script_prefix never counted commands, so a process script followed by a table
  (Support lbl_802955A8 + its {0,-1,fn} member pointers; lbl_8028C6D8, lbl_80296700,
  lbl_80297144) kept big-endian command words: the support process ended on its first command.
* host_tu dptr: block-scope `extern T **lbl_X` became an 8-byte `ptr32<T> *` host pointer
  (process free stack lbl_80367148 and four more); now `ptr32<ptr32<T>>`.
* fn_80180AC8 calls MWCC member pointers from script data (fe9_mwcc_pmf); fn_80181DF0 (MSL
  list sort, partners) as collect / stable sort / relink; the RelianceData partner count at
  +4 is big-endian (fn_80036E48 and seven inline counts, fe9_ld32).
* Result: Support list and partner list (order, A / B levels) match Dolphin; A on Ike gives
  the same "no units" message. Still different: the map sprites of the left list are drawn in
  a row at the top (x = row y?), the message box is at the top instead of the middle, the
  scroll bar, "Conv left" 5 vs Dolphin 0.

Battle close-ups (no fix yet): the close-ups lose the ground / trees (and Ike when he is the
near unit); the wide shots are fine. Findings: the map-camera perspective functions
(fn_80067984 / fn_80067DA4 / fn_8006826C) never run in battle (trace: port-dev-scripts/
cam_trace.patch); the battle background comes from zbg/map01_woods/bf.cmp via fn_800CC5xx
(text_800E81A0: fn_800DE4F0 sky, fn_800E6418 model, Widget v11 position from
lbl_80368278+0x24). Removing gx_aurora's array cut aborts Aurora (push_indices overflow), so
the cut cannot simply go; a trace of the cuts (port-dev-scripts/arrcut_trace.patch,
FE9_TRACE_ARRCUT) shows stride-12 position arrays at 0x80e78720 cut to 0x28de4..0x3eff4 by
small arrays set inside them in the same frame. Next: compare the close-up draw list with
Dolphin (which meshes are submitted), check the bf.cmp scene records for big-endian s16 /
f32 fields read natively (RD ce514352), and an exact extent for the skinned buffers (RD
b5f2cd3f).

## Round 22 (2026-12-09, paused): battle close-ups, Level Up!, Support screen

Fixed (TARGET_PC; main.dol: OK; regress 19-20/21: newgame_chapter1 = the known seize-input
failure, save_awardexp at times just over its threshold from fade timing):
* host_tu slot32: `*((T **) E)` normalised to `*(T **)(E)` first (fn_80099094 8-byte read of
  two slots, cmpHost abort in Chapter 1; 34751594).
* Battle unit moves (vtable +0x40 -> fn_80116F84 -> fn_800DB7A4): fn_80115C0C / fn_80114124 /
  fn_80114AF0 passed stale registers as speed / accel; the attacker flew ~110 units off and the
  close-up camera followed it (bd85a032). Close-ups match Dolphin (with 187b0b1a).
* fn_80061A08: the sample frame converted once with GQR5 = s16 scale 0 like the asm; in the loop
  it went through the last channel's shift and saturated (quantised animations on their last key:
  "Level Up!" 2x; 31a689eb). Found with the Dolphin RAM oracle (dolphin_ref.py run --gdb,
  anim/input.dtm, Dolphin frame 30392).
* fn_800661A8: every GXSetFog passes the colour as a 64-bit word (7b93c6c2).
* Support screen, all items of the handover now match Dolphin's base_support pairs:
  - unit-list sprites: fn_80139084 had x/y offsets crossed, the row height missing from y and a
    2-float buffer for fn_8004BD1C's 3 floats (zeroed the matrix x scale) (bac67795);
  - "Conv left": fn_80036A24 read the big-endian partner count natively (cc7dadb4);
  - "no units" box: fn_80180624 assigned a 12-byte PairBig through the 4-byte sp30 (9d395782);
  - scroll bar: fn_8013FC28 (MWCC result through a hidden slot: callers pass dst, a, b) returned
    a 4-byte struct in a register on the host, and fn_8013FBDC / fn_8013FBC8 returned nothing
    where callers use r3; fn_8013F748 lost the parent offset of nested windows (b69f92d6).
  - header "Select a unit." and the box colour were already right after the earlier fixes.
  Method: draw-call trace (fe9_GX quads by caller) to find the scroll bar widget (vtable
  lbl_802921B0, fn_8013EBD8), then the window position (fn_8013F3D0 -> fn_8013F748).

## Round 23 (2026-12-09): matching round 20 merged into the port

Source: main's Round 20 (c3f81c1c) and PR #3 (`__ptmf_scall4`, 010546db) as published
(`public-main` 6ca48bb1), applied as the tree diff 9f981efc..6ca48bb1 (35 files). 20 functions
newly exact. MWCC: `build/GFEE01/main.dol: OK`. Port TARGET_PC fixes checked per function:

* kept as they were (same code, the patch applied around them): fn_8006C2A4 (`FE9_A` on the
  s32 material address, moved with the file out of wip/), text_8018DDA8's texture table slot
  pairs (not in fn_8018DE24 itself), text_80014790's FIFO / FE9_RNG_SEED blocks (fn_80014790's
  new exact code also passes fn_801FB5D8's floats in the right order now), fn_800CF5B8's
  block-scope prototype guards (one re-added in the rewritten fn_800D06BC), wip/fn_8014127C.
* dropped: fn_80047B00's 0x40-byte bufF8 + Mtx44 row 3: the exact code declares `f32[4][4]`
  and sets row 3 itself.
* re-applied in a new form: fn_8006EDE8 (TPL loader, now an exact struct version whose
  pointer members host_tu turns into ptr32): host TPLBind under TARGET_PC with
  `fe9_tpl_to_host` and 32-bit adds on the offset words (as the old draft did).
* new: fn_800D06BC (exact C++): `getPos()` returns a Vec3 by value, vconv already dispatches
  that through the hidden result slot (fn_801136EC's form); `fn_800E9020(handle, mid, 0)` passes
  the Vec3 by value, MWCC by address of a copy -> TARGET_PC call with `&copy` (the callee
  takes `f32 *`).
* `__ptmf_scall4` (src/Runtime/ptmf.c, not built on the host): TARGET_PC C form with the
  PTMF as an explicit argument, resolved through fe9/ptmf.h.
* the others (fn_80120354, fn_801446C4, fn_800B1720, fn_801208BC, fn_8013F54C, fn_801DB5B4,
  fn_801DC588, fn_801AB8A8, fn_800832C0, fn_80048518, fn_80056B0C, fn_801025BC, fn_8014A70C,
  fn_8014DA88) had no port fixes and need none (host_tu covers their slots). fn_801446C4 no
  longer passes a 7th argument to the 6-parameter fn_8013692C; fn_8013F54C reads the s16 at
  0xA instead of an s32.
* wip/fn_80081E68.c is gone upstream; the host build no longer lists it.

host_tu 3578 ok / 2 fail (the same two; one file fewer: wip/fn_80081E68.c). Regress 20/21:
newgame_chapter1 fails as known (seize); save_awardexp's reference re-taken (the old one was
mid-fade, 14.2; the new frame is fully faded in, same stats as before; 0.1 after).

## Round 24 (2026-12-09): matching round 21 and PR #5 merged into the port

Source: main's Round 21 (bf19d77d, c755ddc6, c9eeee86) and PR #5 (0d9827c5, data placement
for 292 linked units) as published (`public-main` bf990158), applied as the tree diff
6ca48bb1..bf990158 (39 files). MWCC: `build/GFEE01/main.dol: OK`.

* PR #5 needs nothing on the host: no symbol renames or kind changes (symbols.txt only gains
  `scope:global` on pool literals); the units' .data/.rodata/.bss now come in their own dtk asm
  files (build/GFEE01/asm/<unit>.s), which gen_data.py reads like the auto_ files (it globs
  the whole asm tree). Same data counts (7372 objects, 24 defined in C); narrowread.py output
  identical to Round 20 (2083 objects, 46 flagged). place_data.py / elf_pool.py are MWCC-only.
* fn_8003A778, fn_8003AA40, fn_8003AFA0, fn_8003B2D0 (exact now): the class pointer is held in
  an `s32 cls` and dereferenced as `*(u8 *)(cls + off)`; on the host that truncated the
  pointer (a rebase fault per call). TARGET_PC: `intptr_t cls = (intptr_t)(u8 *)o->x18c`.
* fn_8004C148: the port's `mask[8]` (fn_80015320 clears 8 bytes) dropped, the exact code
  declares `u8 mask[8]` itself.
* fn_80253F6C (synth macro interpreter, tightened): the u64 time copy and
  `*(u64 *)(v + 0x114) |= 0x10000ULL` are now host-correct as written (two TARGET_PC blocks
  dropped); the other cFlags half-word blocks and the macro-step byte 5 kept.
* no port fixes and none needed: fn_801BEF90 (XML values through the explicit result
  pointer, as before), fn_801AA228, fn_8003ACF8, fn_800ACBD8; kept as they were in the
  tightened drafts: fn_800AB75C, fn_80180624 / fn_80180AC8, fn_801E85A4.

host_tu 3578 ok / 2 fail (the same two). Host builds (port-host, port-gfx) 0 errors.
Regress 21/21.

## Round 25 (2026-12-12): matching rounds 22-34, PR #7 and PR #8 merged into the port

Source: main at bde8dc6 (rounds 22-34, PR #7, PR #8 "TARGET_PC C models for our asm functions")
as published, applied as the tree diff bf990158..bde8dc6 (482 files; 132 wip/ drafts removed,
121 region files added). MWCC: `build/GFEE01/main.dol: OK`.

* PR #8 against the port's own models, one implementation each:
  - `__ptmf_scall4`: upstream's C model kept; the port's Round 20 C form in ptmf.c dropped.
  - fn_80261398 (cos): upstream's `sinf(x + pi/2)` kept, the port's cosf blocks in
    text_80261344.c / text_80256000.c dropped; fn_80261344 (sqrt, asm) got a TARGET_PC model.
  - fn_8026423C (stereo mix rounding): upstream's lrintf model kept (same results); the
    musyx_fx.cpp mixer with the crossTalk fix stays the one the host runs.
  - skinning (skin_pc.h, fn_8006D52C..fn_8006D828): upstream's models compile but are not
    reached on the host; the port's fe9_skin_xf path in fn_8006D378 (big-endian matrices, the
    n == 1 special case) stays and takes upstream's GQR6/7 setup into fe9_gqr.
  No symbol is defined twice in the host link (duplicates `__fe9b`-weakened as before).
* Deleted wip/ drafts with port fixes: the fixes moved to the new region files (20 files,
  TARGET_PC only), e.g. fn_800B4C20 / fn_800B412C (sound: TU statics alias the game's .bss
  so the VI callback and the stream thread see one SoundSys; callback members are 32-bit
  slots), fn_80018F08 (camera reset by MWCC offsets from &lbl_802CA2C8), fn_8011E12C (TalkUi
  keeps the GameCube layout), fn_801CDB74 (32-bit list slots).
* MWCC ABI at block scope (the new region files declare callees inside functions):
  host_tu's abi pass now also shims block-scope declarations with by-value struct
  parameters (fn_8015A2D8 -> fn_80007668 UiColor). By hand: fn_800983E0 (Word3 result) and
  fn_80147548 (Word3 / Vec3 by reference; its C++ definition takes a pointer on the host,
  which also fixes the 24 pointer callers) in fn_8009933C, which wrote the sound position
  into the unit and lost the battle's combatants (enemy-phase crash in fn_80096418);
  fn_80198F8C's String result (fe_string.h shim) and fn_80151D50's Vec arguments.
* fn_800D38BC (battle scene constructor) is decompiled upstream: the port's m2c draft is
  gone; `F(T *, off)` members are 32-bit slots on the host (an 8-byte store at 0x1FC broke
  the round list at 0x200: Animation On crashed in fn_800CEB6C).
* Balanced braces: TARGET_PC def headers now end before `#endif` with a shared `{`; two
  headers with `{` broke host_tu's brace depth in mixed C/C++ files and C++-mangled
  fn_8013432C / fn_801343F8 / fn_80048A3C into stubs (0 game stubs now, 2 before).
* Data: 7372 objects, 24 defined in C, unchanged; narrowread.py identical (2083 / 46).
* Open, unchanged since round 21: fn_80251DEC / fn_80251E88 set `flags |= 0x2000` on a u64
  at Voice+0x110 (P5_AUDIO: the host bit is in the u32 at +0x118). Block-scope by-value struct
  declarations whose definitions host_tu cannot read (fn_8017D52C, fn_80193C3C, fn_801C1824,
  fn_8013BA08 iterators, same as round 21) are not shimmed.

host_tu 3569 ok / 0 fail (3578 / 2 before: 11 files fewer, the two failures removed
upstream). Host builds (port-host, port-gfx) 0 errors. Regress: 20/21 in the full run, with
late_enemy's playerphase compare at 14.0 (limit 14.0, the same frame up to the cursor
animation); alone it passes (13.9, 13.9 / 14.2 then 13.9). The round 21 binary scores
13.7-13.9 against the same reference.

## Round 26 (2026-12-12): sound pan flag, late_enemy reference

* fn_80251DEC / fn_80251E88 (MusyX macro commands PANNING 0x0E / SPANNING 0x15; split units
  and the merged copy in text_80249DD0.c) set bit 0x2000 in the high half of cFlags (console:
  `ori` on the u32 at +0x114) through a u64 at Voice+0x110. On the host that write hit the u32
  at +0x110, the voice age that fn_8024946C counts down into the DSP voice priority
  (fn_8026171C). `#if TARGET_PC` now sets the u32 at +0x118 (P5_AUDIO table). fn_8024946C tests
  that half (the round 1 audio fix) and then computes pan / surround pan (+0x164 / +0x168) from
  +0x174 / +0x178 for fn_80261E6C, the DSP voice entry the AX HLE mixes. musyx_fx.cpp and
  dsp_ax.cpp never read cFlags. No other code writes cFlags through +0x110: the other +0x110
  accesses are u32 (age). The bug had no effect in play: no macro in gcfesnd / _etc / _magic
  .pool uses opcode 0x0E or 0x15 (a scan of every macro's steps), and a debug print logged no
  call in a boot run or the late_enemy / newgame_enemy programs. To check the path anyway, a temporary debug
  build ran both commands with time 0 and pans 0x10..0x60 on the first six macro waits
  (FE9_TEST_SFX=0x46, FE9_AUDIO=null). Every injected pan came out of fn_8024946C as
  +0x164 = pan << 16, the bit was cleared there, and the age stayed 0x75300000. Debug code
  removed.
* late_enemy playerphase: the reference in build/regress/ref was from 2026-12-03. It still had
  the old portrait colours, green unit rings, the old font and Ike's Hit/Avo 5 too high
  (174/96; the +5 stats Dolphin disproved for awardexp, P4_DOLPHIN). Any current build scored
  13.6-14.2 against it. Current builds agree with each other within 0.3-1.8, so the cursor
  animation was never the problem and no mask is needed. The reference is re-taken from a
  current run (Hit 169, Avo 91, blue rings, like the enemyphase reference re-taken 2026-12-08).

main.dol: OK; host_tu 3569 ok / 0 fail. Regress, two full runs: 21/21 (playerphase 0.9, then 1.2).
In the first run chap19 / chap21 / chap26 needed the automatic retry (FLAKY): they missed late
marks while another worktree was building. The second run passed all 21 on the first try.

## Round 27 (2026-12-16): matching rounds 35-40 and PR #18 merged into the port

Source: main at 77d9bf5 (rounds 35-39, PR #18 "round 40: port preparation") as published,
applied as the tree diff bde8dc6..77d9bf5 (331 files, nothing excluded; fetched into this repo
as refs/heads/public-r40). MWCC: `build/GFEE01/main.dol: OK`. New upstream docs:
docs/PORT_HACKS.md (matching devices vs natural C), docs/ORIGINAL_BUGS.md, and the pilot header
include/game/protos.h.

* Conflicts (65 files, 90 hunks): almost all are implicit-argument calls that the port had
  already fixed under `#if TARGET_PC` (`__pt` aliases, `fe9_i2p` / `fe9_c32`, the CRC-table
  argument of fn_800EC1F8 in the save units) and that upstream now writes with explicit
  arguments. The host branch stays, the `#else` branch is upstream's call. fn_8005E12C's
  TARGET_PC fix for the endless retry loop (three copies) is dropped: upstream removed the loop.
* Rewritten upstream (drafts -> struct views / C++), taken as upstream and checked:
  - fn_8006CF60 (vertex morph): host GQR models again (fe9_psq_l / fe9_psq_st through a
    temporary, fe9_gqr[2..4] for the mtspr).
  - fn_80144B60 (list sort): the port's collect / insertion sort / relink stays the host path
    (the new C++ recursion links a temporary List on the host stack into 32-bit node links).
  - fn_8006FE44, fn_80070084, fn_801D28A8, fn_80201778: vconv / wstruct / parg handle the new
    C++ (the port's raw vptr macros and prototypes are gone with the m2c text);
    fn_8013F3D0's point is one struct now (the port's `s16 pt[2]` fix is upstream's);
    fn_80143784: host_tu's abi pass shims fn_80144E34 / fn_80144EAC (result slot first, as
    the host definition fn_80144E34.cpp expects).
  - TU-private static blocks: two rewritten units now declare the game's .bss objects as
    `static` with their own names (MWCC pools them at the right addresses; host_tu's static-bss
    pass only turns `static lbl_*` into externs). On the host they were private copies:
    fn_800B47F0 (the sound stream thread) polled an empty sQueueA / sQueueB, so no stream was
    ever read (no music, regress scenarios stalled after the title); text_80033080.c's
    constructor set up private copies of lbl_802EFCB8 / lbl_802EFCC4. Both now name the game
    addresses under TARGET_PC (fe9_p32, as fn_800B412C.c since round 32). No other changed unit
    has file-scope statics outside the lbl_ form.
  - host_tu conversions that the new code defeats (new `wstruct-skip` entries in status.tsv
    against the round-26 tree): fn_80017C1C (camera keys) passes `&data->posKeys` to an inline
    helper, so CamTrackData kept 8-byte pointers and tgtKeys was read at the wrong offset
    (crash after the prologue map, 12 regress scenarios); the helper takes the key pointer by
    value on the host. fn_8006555C's `void ***` walk and fn_800E069C's `void **` lower_bound
    (round 40 made the locals parameters) read 32-bit slots as 8-byte pointers: explicit u32
    slot reads under TARGET_PC. The other two (fn_801FF190 / fn_802013C0, the vtable array
    lbl_8029B69C / lbl_8029B864 whose address alone is stored, through fe9_c32) are harmless.
  - abiscan DEF (definitions with a register-passed struct): new are fn_80058970 (Rgba) and
    fn_8014433C (GXColor4), 4-byte structs that MWCC passes as the address of a copy and the
    C callers pass as a pointer; on the host they take `const T *` now. fn_80144B60's SortComp
    is not used by the host path.
  - fn_80111740 (new C++): `&String(S_51)` (address of a temporary, clang error) becomes a
    local, and fn_80151D50's Vec3 arguments go by reference (as fn_80110228).
* PORT_PREP round 40 lists 10 draft logic fixes. fn_8005E644, fn_8005EC18, fn_801B484C,
  fn_801F3E60, fn_800C8328 (the host links text_800C7F10.c's copy), fn_8025A3A4 (text_8025A3A4.c)
  and fn_80256054 (text_80256054.c; the text_80256000.c copy already had the top byte) had no
  port version: the fixes reach the host as they are. fn_8005E12C: the port's own fix replaced
  by upstream's. fn_80181DF0 / fn_8018212C: the host runs the port's own sort (TARGET_PC
  collect / insertion sort / relink with the support comparator, round 22), which never calls
  fn_8018212C; the upstream fixes change only the console path.
* PORT_HACKS.md, checked against the host:
  - 4a, implicit arguments. Round 40 made 99 calls explicit. Where host_tu's zarg pass had
    passed an integer for a pointer parameter through fe9_parg, upstream's explicit
    `(T *)int` would be a raw 32-bit address on the host: 27 calls in 20 places now pass
    `fe9_parg(x).p` under TARGET_PC (fn_8014C6B8 group, fn_80118388 / fn_80118404,
    text_801EAE68, text_801A0100, ...). Of the 55 calls left implicit (50 caller/callee pairs):
    40 pairs already had port hand fixes, 3 are zarg's (fn_80011EDC, fn_80257998,
    fn_8004084C), 2 are fn_800F8328's u64 macro (round 1); new host fixes for the other 5:
    fn_800E6058 / fn_800E9464 -> fn_800DBBE4 (owner and XML node in r4 / r5),
    fn_80102F18 -> fn_800BE968 (x, y in r4 / r5), fn_800271C8 -> fn_80053AE8 (parent process
    in r4, two calls) and fn_80181D88, whose definition was too short (PORT_HACKS 3a): the
    callers' rect (0x20, 0x6C, 0x120, 0x1F4) now reaches the base constructor fn_8016915C.
  - 1 (floats-first prototypes): AAPCS64 numbers integer and float registers separately like
    the PPC ABI, so the reordered declarations pass the same registers (fn_8000E7FC's colour
    structs go by reference since round 25). 2: fn_8019F2D0's `long long` and fn_8017A4CC's u64
    were checked in the P3_STUBS u64 scan; fn_8004BDA8's short call is in a merged copy that is
    not linked. 3 (extra arguments): ignored by the callee; the struct-return ones are host_tu's
    abi pass / abiscan. 5 volatile: clang keeps it. 6-8, 10: codegen only. `-fno-strict-aliasing`
    was already set. Not reproduced: `#pragma fp_contract` (clang fuses a*b+c by default on
    arm64); only matters for bit-identical float results.
* include/game/protos.h: used by 8 src/game units; compiles as is on the host (C++, extern "C").
  None of its 21 functions had zarg or parg entries in those units before or after.
* docs/ORIGINAL_BUGS.md: noted, nothing changed (e.g. fn_80143784's RemoveUnit erases the
  node it is walking; the port behaves like the console there, since the freed node stays in
  the game heap).

Regress: save_outfit's reference (camera at floor level in the C31 base view) was a port bug of
the old m2c draft of fn_80017C1C: it copied the interpolated vector through `&sp68 + 4` /
`+ 8`, which on the host are not the neighbouring stack slots, so the camera's y / z were 0
(found by bisecting the 328 changed files, then logging both versions: old pos (28.5, 0, 0),
new (28.5, 43.5, -1)). Upstream's C++ version gives the real base overview; the reference
was accepted again (build/regress/ref/save_outfit, like the other refs not in git).

host_tu 3569 ok / 0 fail; port-gfx 0 errors, 0 game stubs (fn_80006258 unreferenced as
before); data unchanged (7372 objects, 24 in C). abiscan --check: BAD 2 (fn_801EA248's
recursion in the unlinked merged copy text_801E4540.c) and ZARG 2 (fn_8024C84C, dead
parameter), both as before the merge; the DEF / IND lists are the round-26 ones plus
fn_80058970 / fn_8014433C (fixed above, the scan predates the fix) and fn_80144B60.
Regress (-j 2, no HD mods) 23/23 after the save_outfit re-accept (first full run: 22/23 with
only that shot different); monkey 8 runs x 5 min (-j 2, seed 9600): 0 crashes / stalls.
Not reproduced on the host: MWCC's `#pragma fp_contract` (PORT_HACKS 7); clang's default
contraction on arm64 can change float results in the last bit.

## Round 28 (2026-12-16): matching round 41 (PR #19) merged into the port

Source: main at e57a861 (round 41, "port round"), applied as the tree diff 77d9bf5..e57a861
(672 files, nothing excluded; fetched as refs/heads/public-r41) on top of port ede56882 (with
port-gamemods). MWCC: `build/GFEE01/main.dol: OK`.

* Conflicts (9 files): all were host fixes that upstream now writes itself, so upstream's form
  is kept and only the host-only parts stay under TARGET_PC:
  - void -> result: the six child lookups of text_800E7C80.c (fn_800E7DA4 .. fn_800E8008),
    fn_80134280 and fn_8013FBDC (operator+=) return their value now; the port's TARGET_PC copies
    are gone. retthis no longer touches fn_8013FBDC / fn_8017A7D4 / fn_80174998 (it only
    rewrites `void` definitions).
  - struct by value -> pointer: fn_8014433C takes `const GXColor4 *` (round 27's host
    definition, now upstream's), fn_80008C24 -> fn_8014B388, fn_8008F4BC -> fn_800072B0 /
    fn_80007668, fn_801FF480 / fn_802016EC -> fn_801FE84C / fn_80200A7C pass `&tmp`. Kept on
    the host: fn_80008C24's fe9_st32 colour stores, fn_8008F4BC's palette slot macro, and the
    fe9_r4 passthrough of fn_801FF480 / fn_802016EC (monkey campaign 9).
  - fn_80116F84 names the f1 / f2 it forwards to fn_800DB7A4 (the port's TARGET_PC copy did
    the same).
* PORT_HACKS 11 (the three by-value cases left for the port), all already handled:
  - fn_80110228 -> fn_800DB67C (`Vec` by value, 4 calls): host_tu's abi pass makes the caller
    a shim that passes the address of a copy (fn_800DB67C__abi); the definition takes
    `const f32 *`.
  - fn_800D06BC -> fn_800E9020 (`Vec3` by value plus a fake third argument): the TARGET_PC
    call in text_800CF5B8.c passes `&copy` (earlier round).
  - SortIterator by value (fn_800E0728, fn_800E0C44): the class has a user-defined copy
    constructor, so AArch64 passes it indirectly (address of a copy) like MWCC; abiscan
    finds no mismatch.
* fn_80124E58 (8.8 velocity, GQR5 0x08070807): plain C through the host GQR model
  (fn_80124E58_SetGQR5 -> fe9_gqr[5]); fn_8012497C dequantises with the same model, so the fix
  reaches the host as is. fn_80256054's removed parameters: the selected copy is upstream's;
  no host or gamemods code calls it.
* Passes against round 27: abi shims -17 (explicit pointers), retthis -3, parg +6 (integer
  arguments to the new pointer results of the text_800E7C80 lookups), no new wstruct-skip, no
  zarg change. No port/ or gamemods code calls a function whose prototype changed.

host_tu 3569 ok / 0 fail; port-gfx 0 errors; abiscan --check: the round-27 entries minus the
DEF of fn_80058970 / fn_8014433C (BAD 2 fn_801EA248, ZARG 2 fn_8024C84C, as before).
Runtime (machine shared with other agents' jobs, load average 13 to 25): full regress -j 2 with
default settings, no mods: 18 PASS at once; chap12/14/19/21/26_base hit the 600 s timeout at a
fifth of the usual frame rate (time spent in the fault path of the GX FIFO writes, e.g.
fn_80009008, unchanged code). The same timeout hit chap19_base with the ede56882 sources rebuilt
(baseline, same load). Rerun alone with the chapter timeout raised in a scratch copy of
regress.py: all five PASS (chap12 965 s, chap14 1024 s, chap26 1225 s, chap19 1702 s, chap21
2051 s; frames 14441 to 15056 as usual): 23 / 23. hd_tour (new with gamemods, run with an HD pack,
not one of the 23) misses its levelup screenshot: the shot is taken right before quit, and the
same miss shows in decomp-base / decomp-gamemods / decomp-mods (pre-existing; port ad496964
makes hd_tour wait a frame before quit). monkey 8 x 5 min
-j 2 seed 9700: 0 crashes / stalls. MWCC main.dol OK; game-data guard clean.

Addendum (port-base): 89dea6c7 (base menu fixes: forge crashes, item usability colours,
award-exp ranks, fn_8001BC18 dangling stack return) cherry-picked onto round 41 without
conflicts. Round 41 touched only text_8007F844.c of its files, and in fn_8007F844 (the
fn_800072B0 pointer call), not fn_80080698; none of its functions is covered upstream, so the
port fixes stay as they are. The host_tu dptr change (`T * volatile *`) moves a few rewrites from
slot32 / ptrsub to dptr in 15 TUs (all ok). host_tu 3569 ok / 0 fail, port-gfx 0 errors,
abiscan --check identical before / after the pick, main.dol OK, guard clean. Regress on a quiet
machine (other jobs stopped): 24 / 24 incl. hd_tour; the six chapter-base scenarios also pass
with the committed 600 s timeout (171 to 281 s). monkey 8 x 5 min -j 2 seed 9800: 0 crashes / stalls.

## Next blockers (ranked)

1. Chapter 1 / 2 with Animation On, targeted: script real attacks (bow, magic when a mage
   joins), healing (Rhys, vulneraries) and battle-scene level-ups; clear Chapter 1 into 2.
   The newgame_chap1 turn inputs (_C1_TURN in tools/port/regress.py) need per-unit moves.
2. Other by-value structs passed to callees that read pointers: a host_tu check for C-linkage
   declarations with trivially copyable struct parameters (Vec / Col found by hand).
3. Remaining `T **` struct members that became 8-byte `ptr32<T> *` (host_tu dptr rewrote them
   where wstruct's `ptr32<ptr32<T>>` did not compile): text_801F1848, text_8004B8F8,
   text_800DF7A0, text_800DFC68, text_800DFAE0.
4. ~4200 declarations of 576 functions take fewer parameters than the definition (scan in
   round 13 notes): r3..r10 / f1 passthrough drafts; fix per call site against the asm.
