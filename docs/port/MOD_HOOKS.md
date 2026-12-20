# Game functions for the gameplay mods (PoR)

Research for porting the FE10 port's gameplay mods (RD `docs/port/MOD_HOOKS.md`, `MODS.md`
"Level-ups", "Unlock Hard", "Tempo, text, skips and danger zone", "Hidden items",
`port/rvl-extra/gameplay.cpp`) to PoR. Documentation only: nothing here is patched yet.
Addresses are GFEE01. C sources: `src/game/r*/fn_*.c` and `src/fepor/auto/text_*.c` (a function
can appear in several carved `text_*.c` files; the one named after the function or its unit is
the reference); asm: `../decomp/build/GFEE01/asm`.
Confidence: **verified** = read in the code with a consistent picture from several places;
**likely** = strong reading of one function; **lead** = where to look next.

Pad words used below: `lbl_80367240` points to the pad state, +4 held, +8 previous, +0xC
repeat; trigger = `held & (prev ^ held)`. GameCube bits: A 0x100, B 0x200, X 0x400, Y 0x800,
Start 0x1000, Z 0x10, R 0x20, L 0x40, d-pad 1/2/4/8 (left/right/down/up), stick directions
0x01000000/0x02000000/0x04000000/0x08000000 (the code tests `0x01000001` etc.).

## Common pieces

| what | where | notes | confidence |
|---|---|---|---|
| game state ("BMST") | `lbl_80330708` (0x578 bytes, .bss) | +0x10 chapter, **+0x11 phase (army whose turn it is: 0 player, 1 enemy, 2/3 other armies)**, +0x12 turn (u16), +0x1C bonus EXP pool, +0x57 new-game argument (see 2.), **+0x9C..+0xA5 options**, +0xA6 difficulty, +0x51C mode, +0x524 camera x/y. RD equivalent: `lbl_803CAB38` (phase also at +0x11) | verified |
| unit table | `lbl_802B14E4`, 0x9F units × **0x280** bytes, id 1-based (`id ? &tbl[id-1] : 0`, docs/MATCHING.md) | +0x184 next unit in its army list, +0x188 person, +0x18C class, +0x190 army record (**+8 side: 0 player**), +0x194 rescued unit, +0x198 own id, +0x19A level, +0x19B EXP (0xFF = cannot gain), **+0x19E x, +0x19F y** (s8), +0x1A0 u32 flags (0x800 marked, 0x80000000 no battle animation in "Custom", 0x20000 fixed in placement, 0x40 hidden by fog, 1 has acted?), +0x1A4 packed bitfields (status), +0x1B4..+0x1BB growth progress (fixed-growth mode), +0x1BC skill bitset (`fn_80105BC0(unit+0x1BC, id)`), +0x28C item slots. Battle copies (0x2E0 each, in `lbl_80330EAC`) add +0x2D7..+0x2DE level-up gains | verified |
| army lists | `lbl_802CA264`, 0xC per army, head pointer first | army 1 (enemy) head = `*(lbl_802CA264 + 0xC)`; walk with unit+0x184 | verified |
| "is enemy of" | `fn_80015648(side, phase)` == 1 | used by `fn_800284B4` (cursor target class: 0 empty, 2 enemy of the phase, 6 own unit that can act, ...) | verified |
| global flags | `lbl_80367110` (u32) | 1 event skipped (Start), 2 talk skipped, 4 skip not allowed, 0x80 input locked, 0x1000 hide marked area, 0x2000 slow text (talk tutorial?) | likely |
| sound by name | **`fn_801475FC(const char* name, int volume)`**, volume 100 | e.g. `"SFX_SYS_SELECT1"`, `"SFX_SYS_CANCEL1"`, `"SFX_SYS_CURSOR_WINDOW_MOVE2"`, `"SFX_SYS_ENEMY_UNIT_SELECT1"` / `"..._CANCEL1"`, `"SFX_SYS_MISS1"`, `"SFX_SYS_SAVE_ERROR1"`. RD: `fn_80253EE4` | verified |
| message by id | `fn_8000E0E4(const char* id)` returns the text | `"MBM_UNITS"`, `"FM_Q_SELECT_RANK"`, ... | verified |

## 1. Options record and config menu

The options are not behind a getter: code reads `lbl_80330708 + 0x9C..0xA5` directly (RD:
`fn_80060728(lbl_803CAB38)`). The bytes are packed MWCC bitfields (top bit first); read them
with shifts as below, not through host C bitfields (P6_CARD.md "Open 1"). Saved in the BMST
section (`fn_80199B88` write / `fn_80199A60` read).

| byte | bits | option (`MCFG_*`) | values | menu row |
|---|---|---|---|---|
| 0x9C | 7-6 | ANIM (Attack Animations) | 0 On, 1 Off, 2 Custom (per unit) | 0 |
| 0x9C | 5 | GAMESPEED | 0 Normal, 1 Fast (**only two values**, RD has three) | 2 |
| 0x9C | 4-3 | MESSSPEED | 0 Slow, 1 Normal, 2 Fast, 3 Max | 3 |
| 0x9C | 2 / 1 | TERWIN / UNITWIN | bit clear = the left choice (on) | 5 / 6 |
| 0x9C | 0 | (not in the menu) | | |
| 0x9D | 7-6 | BTLWIN | 0..2 | 7 |
| 0x9D | 5, 4 | (not in the menu) | | |
| 0x9D | 3-2 | CTRLINFO | 0..2 | 8 |
| 0x9D | 1 / 0 | HELP / CAMUD | | 9 / 10 |
| 0x9E | 7 | CAMLR | | 11 |
| 0x9E | 6 | **AUTOCUR** (auto cursor; read by `fn_8002E444`) | | 13 |
| 0x9E | 5 | AUTOTURNEND (`fn_80028C90`) | | 14 |
| 0x9E | 4 | UNITDIR (`fn_8002E780`) | | 15 |
| 0x9E | 3-2 | SND_OUTPUT | 0 mono, 1 stereo, 2 surround | 17 |
| 0x9E | 1 / 0 | RUMBLE (`fn_80025624`) / ACHIEVE | | 20 / 21 |
| 0x9F | 7 | **fixed growth mode** (not an option: set at New Game, read by `fn_8014DA68`) | 0 random, 1 fixed | – |
| 0x9F | 6, 3 | other state flags (`fn_8012689C`; bit 3 = trial/demo map in `fn_8002E0D0`) | | – |
| 0x9F | 5 | TALKSFX (talk blip sound, `fn_80120354`) | | 16 |
| 0x9F | 4 | BTLCAM | | 1 |
| 0xA0 | u8 | GRID opacity 0..100 | | 4 |
| 0xA4 / 0xA5 | u8 | BGM / SE volume 0..100 | | 18 / 19 |
| – | – | ADJUST (screen position, opens a sub-screen) | | 12 |

| what | where | notes | confidence |
|---|---|---|---|
| config menu items | table `lbl_802972C0`: 22 entries × 0xC: u8 visible, u8 ?, u16 ?, `MCFG_*` name, `MCFG_*_EX` help | `fn_801AAE14` (init) sets every entry visible, hides ACHIEVE (entry 21) until the game was cleared once (`fn_801E33F4(lbl_80331FB8)`) | verified |
| config menu proc | script `lbl_802973C8` (name "E_Co…", spawned by `fn_801AA120`) | init `fn_801AAE14` → read `fn_801AB358` (options → menu object +0x5C flags, +0x5E..+0x68 values), input `fn_801AA228` (switch per row), draw `fn_801AB544` / `fn_801AB8A8`, write back `fn_801AB004` (from the destructor `fn_801AA1B0`) | verified |
| apply options | `fn_80199818(lbl_80330708 + 0x9C)`: volumes into `lbl_80367AE8` / `lbl_80367AEA`, sound mode (`fn_80145E9C`, OSGetSoundMode), screen position `fn_801C7C18` | called at boot (`fn_80005D88`, gamemain.cpp) and from `fn_8012684C` (SE volume setter). The menu applies volume and sound mode live while it runs | verified |
| option defaults | `fn_801998B0(opts)` (from New Game `fn_8014D698`), `fn_80126944` | | likely |
| small getters/setters | `fn_80126830` (HELP), `fn_801268D4` (TERWIN), `fn_8012690C` (UNITWIN), `fn_8012687C`/`fn_8012684C` (SE volume) | | verified |

## 2. Game Speed readers

All readers of 0x9C bit 5 (asm scan of every `lbz 0x9c` followed by the bit extract, also
through pointer registers): only the two map unit-move animation steps.

| what | where | notes | confidence |
|---|---|---|---|
| unit move step (walk along the path) | `fn_8018931C(anim, scale)` (src/fepor/auto/text_80198CA4.c) | fast = option bit 5, or (`lbl_80330708[0x57] >= 2` and A held); anim +0x52 & 0x80 forces normal. Fast: step = duration × `lbl_8036AD18` (min `lbl_8036ACF8`) | verified |
| unit move step (variant, 3 reads) | `fn_80189698(self)` (same file) | same rule | verified |
| byte 0x57 | set from the 5th argument of New Game `fn_8014D698` (1 from the file menu `fn_801E1440`) | `>= 2` also enables C-stick camera turning in `fn_8008563C`: looks like a developer level, never 2 in normal play | likely |

PoR difference: Game Speed has no "Manual" setting and no phase-step readers (RD has seven
readers in the phase loop). The cheapest "fast map" switch is to make those two functions see
bit 5 set; everything else (enemy phase tempo, windows) needs the port's clock factor as in
RD (`fe10_gameplay_frame`).

## 3. Battle animation mode

| what | where | notes | confidence |
|---|---|---|---|
| decision | `fn_801A5268(battle, ...)` (real battle) and `fn_801A5008(battle)` (same block, other entry), src/fepor/auto/text_801A4BE0.c | result in the battle record `lbl_80330EAC + 0xCAC`: **bit 0x80000000 = no 3D battle** (map animation), 0x40000000 = BTLCAM option set. Forced off when 0xCAC & 0x1305, when neither side is a player unit (+0x190 → +8 != 0 for both), or when the unit's +0x28C item has flags 0x8000000400. Option 0 On → 3D; 1 Off → map; 2 Custom → 3D unless the player unit's +0x1A0 bit 31 is set | verified |
| consumer | `fn_800285EC` (in the E_AttackSeq script `0x80284810`): bit set → `fn_80098A9C` (map battle), else sets 0x10000000 and `fn_800D5818` starts the 3D battle | | verified |
| 3D battle start | `fn_800D5818(parent)`: prints "BattleEntry", spawns **E_KiriEnt `lbl_80284668`** (its loop runs `fn_800D540C`) with child `lbl_8028DA70` | `fn_80028640()` = "E_KiriEnt alive" | verified |

PoR differences: no "Map Only" value (Off already means map animation) and no separate
effective-mode function like RD `fn_801220A0`; the per-unit setting is unit +0x1A0 bit 31.
A "skip animations" switch can clear/set 0xCAC bit 31 right after `fn_801A5268` (or patch the
option read in both functions).

## 4. Message printer

Talk proc **E_Talk** script `lbl_8028FE50` (talk object: +0x30 text pointer, +0x34..+0x44
windows, +0x48..+0x54 portrait slots, +0x5E speaker, +0x5F step countdown, +0x63 "no wait"
flag, +0x66 blip sound). Flags `lbl_80367A58` (u16): 4 skip requested, 8 B also confirms,
0x10 jump, 0x20 text end, 0x200 confirm pressed this page, 0x400 fast-forward held.

| what | where | notes | confidence |
|---|---|---|---|
| per-frame step (RD `fn_80148D44`) | **`fn_80120354(talk)`** (src/game/r801101D0/fn_80120354.c), called by `fn_80120304` (the E_Talk loop) | characters per step = 1, or 0xFFFF when Message Speed is 3 (Max) or when A was pressed / down+A held; frames between steps (+0x5F): option 0 → 10, 1 → 4, 2 → 1, 3 → 1; `lbl_80367110 & 0x2000` forces 1 char / 5 frames. Each character: `fn_8011E12C` (returns 3 = printed) | verified |
| control codes | `fn_8011E4B8(talk, &text)` (EXACT, r801101D0) | `$K` key wait, `$P` page close, `$w<n>` pause, `$W…` windows, `$c/$d/$s` speakers, `$B` background, `$Y` yield; returns 0 end, 1 continue, 2 wait, 3 normal character | verified |
| [W] pause (RD `fn_80151DE8`) | **`fn_80122170(talk, parent, frames)`** from `$w<n>` (frames = 1 << n) | spawns the wait proc `lbl_802902D8` (+0x28 = frames; loop `fn_801221E4` ends on confirm or skip) unless confirm was already pressed or the talk is skipped; **no pause at Message Speed 3** | verified |
| [A] wait (RD `fn_80151AA0`) | **`fn_80122450(window, parent, pageFlag)`** from `$K` | spawns **E_TalkKeyWait2 `lbl_802902AC`**; its loop **`fn_80122524`** (RD `fn_801519B8`) ends when `fn_80120C2C()` (A, down+A, or B with flag 8, or skip) is true or skip flag 4 is set; Z calls `fn_80121630` | verified |
| page end | `fn_801225D4(window, parent)` from `$P`: scroll proc `lbl_80290298` | | verified |
| confirm check | `fn_80120C2C()` | sets 0x200 (and 0x400 for down+A) | verified |
| talk start (RD `fn_8014BC80`/`fn_8014BED4`) | **`fn_8011DA48(text, parent)`** and the inline copy in `fn_8011D908`: spawn E_Talk with the text at +0x30 | | likely |
| new text in a running talk (RD `fn_8014C148`) | `fn_8011D6F4(text)`, `fn_8011D79C(msgId)`, `fn_8011D87C(msgId)` (find E_Talk with `fn_8000C0C0(lbl_8028FE50)`, set +0x30) | | likely |
| talk end (RD `fn_80148B90`) | `fn_8011D4C8()` (kill E_Talk), destructor `fn_8011DDCC`; "skip to end" step `fn_8011DED8` | | likely |
| skip button check (RD `fn_8014D220`) | **`fn_80120CFC(&lbl_80367A58)`** (called every frame by the talk loops) | B (trigger) when no blocking "E_Fa…" proc and at least 3 steps printed → flags \|= 4. `fn_80120354` then spawns **E_TalkAway `lbl_8028FE30`** (fade out, skip). `fn_80120F0C()` sets `lbl_80367110 \|= 2` (talk skipped) | verified |
| event skip (Start) | `fn_800C0A60(proc)`: Start (trigger) and not `lbl_80367110 & 0x84` → spawn E_EventCancelFadeOut `lbl_8028D4D0`, which calls `fn_800C0BD8` (`lbl_80367110 \|= 1`) | | verified |

Plan: instant text = report Max to `fn_80120354` and `fn_80122170`. Auto-advance = end the
E_TalkKeyWait2 proc after a delay (set flags 0x200, then `fn_8000C188(proc)` as `fn_80122524`
does). Skip-read = request the skip like `fn_80120CFC` (flags \|= 4) at talk start.

## 5. Level-ups

| what | where | notes | confidence |
|---|---|---|---|
| EXP gain | `fn_800351FC(unit, exp, partner, out)` (src/fepor/auto/text_80034FF0.c) | random mode: exp += current, >= 100 → level+1, gains via `fn_80034130`; level > 20 sets unit +0x1A0 0x40000 (max level) | verified |
| **random level-up (RD `fn_8006D380`)** | **`fn_80034130(unit, out)`** (src/fepor/auto/text_80034130.c) | growth per stat = **person +0x25..+0x2C** (HP Str Mag Skl Spd Lck Def Res) **+ item growth bonus +0x2A..+0x31** of the slot from `fn_80037C20(unit)` (bands); no class growths. Each stat: +1 per 100 of growth, then one roll `fn_8000CE68(rest)`, **two rolls (either hits) with skill 0x4B** (Blossom, guess). Caps: class +0x4C.. (Lck: fixed 40), gains clamped to room left. Gains go to unit +0x2D7..+0x2DE and are queued with `fn_80034068(out, 0x2A+i, n)`. **No "at least one stat" rule, no separate per-stat function** (RD `fn_8006D2C8`): the roll is inline | verified |
| fixed-growth level-up | `fn_80034BA8(unit, out)` with `fn_80034FF0(unit, deltas)`: rates (person + class growths of the partner, items, scaled by EXP) accumulate in +0x1B4..+0x1BB, a stat rises at 100 (90 with skill 0x4B) | used when `fn_8014DA68()` (0x9F bit 7) is set | verified |
| BEXP | `fn_801BCCC4` (base): spends `lbl_80330708 + 0x1C`, gives EXP through `fn_80034A8C` → `fn_800351FC` | **PoR has no three-stat BEXP rule in this code**: BEXP levels use the same random roll | verified |
| other EXP paths | `fn_80036150` (staff), `fn_80036248` (battle), `fn_80034A8C` (generic award) | | verified |
| auto-level of enemies / recruits | lead: callers of `fn_8000CEE4` in the unit loaders (`fn_8003C830` reads saved units) | | lead |

Plan: fixed/average level-ups = replace `fn_80034130` in port code (same inputs, same caps
and `fn_80034068` queueing); "original" keeps calling it.

## 6. RNG

| what | where | notes | confidence |
|---|---|---|---|
| state | `lbl_80367150` (3 × u16) | same 48-bit shift generator as RD (`x = (s1<<11) + (s0>>5); s2 = s2<<1 \| s1>>15; x ^= s2; shift`) | verified |
| 1 roll, percent | `fn_8000CE68(pct)`: `x*100/65536 < pct` | RD `fn_80089D68` | verified |
| 2 rolls averaged (hit) | `fn_8000CD88(pct)` | | verified |
| 0..n-1 | `fn_8000CEE4(n)` | RD `fn_80089C88` | verified |
| seed | `fn_8000CF4C(seed)` (table `lbl_80267D30`) | port: `FE9_RNG_SEED` exists | likely |
| second generator | `fn_8000CD60()` / `fn_8000CD80(seed)`, state `lbl_80367158` (LCG, effects) | | likely |

## 7. Difficulty on New Game

**US PoR locks no difficulty.** The rank window (`"FM_Q_SELECT_RANK"`) offers three choices,
cursor 0..2, all selectable.

| what | where | notes | confidence |
|---|---|---|---|
| file / new-game menu | `fn_801D3D3C` (src/game/r801CCED4, EXACT) | no-card path states 9/0xA/0xB, card path 0x74..0x77 | verified |
| rank → difficulty | state 0xB / 0x77: choice 0 → 3, 1 → 0, 2 → 1 (`fn_801DE360()` returns 1 in this build; the 0/1/2 mapping is the other region's) | stored at `lbl_80330708 + 0xA6`: **3 Easy, 0 Normal, 1 Hard** (2 is not reachable from this menu; many `== 2` checks: lead, JP Maniac?) | likely |
| getters | `fn_800B7938()` (value), `fn_800B78F0()` (== 1), `fn_800B78D4()` (== 2) | | verified |
| **the locked choice** | `"FM_Q_SELECT_EXP"` (state 0x75/0x76): **fixed growth on/off**, asked only when `fn_801E33F4(lbl_80331FB8)` (system data +0x10 bit 0 = game cleared once); otherwise random (x19 = 0) | this is PoR's counterpart of RD's "Unlock Hard". Patch the check in state 0x74 only: `fn_801E33F4` also gates ACHIEVE and the extras | verified |
| new game init | `fn_801E1440(menu, difficulty, fixedGrowth)` → `fn_8014D698(state, 0, difficulty, fixedGrowth, 1)` (+0xA6, 0x9F bit 7, +0x57) | another path `fn_801E14F4` → `fn_801E1540` | verified |
| clear flags | `fn_801E3400(sys, chapter)` on a clear: Hard sets sys+0x10 bits 4\|2\|1, Normal 2\|1, Easy 1; system data `lbl_80331FB8` (0x48 bytes, +0x12 cleared chapters) | | verified |

## 8. Proc system and the scripts the mods need

| what | where | notes | confidence |
|---|---|---|---|
| pool | `lbl_802A66D8`: **0x100 entries × 0x70 bytes** (RD: 0xB0) | +0 script start (0 = free), +4 script PC, +8 destructor, +0xC post, +0x10 per-frame function (0 ends a `0x201A` loop: `fn_8000C188`), +0x14 name, +0x18 parent, +0x1C child, +0x20/+0x24 siblings, +0x28 s16 timer, +0x2C flags (0x10 ended); include/fepor/process.h | verified |
| find by script | `fn_8000C0C0(script)` returns the first entry or NULL | by name: `Process_FindName` inline (compares +0x14) | verified |
| spawn | `fn_8000CAF0(script, parent)` (parent < 8 = root list `lbl_802ADADC[parent]`), `fn_8000CAA0` (blocking: parent waits), `fn_8000CA64` (parent 0 → root 3) | kill tree `fn_8000C60C`, goto label `fn_8000C070(proc, n)` | verified |
| script words | `0x2003` name, `0x200F` call once, `0x201A` call every frame until it ends, `0x2012` call (yielding), `0x100A` yield, `0xNNNN1001` label N, `0xNNNN100C` goto N, `0x2004` destructor, `0x1104` wait for children | | likely |

| proc | script | notes |
|---|---|---|
| map main (RD E_BMapMain) | **E_BMapMain `0x80284E78`** | verified |
| player phase (RD free cursor) | **E_BMapPlph `0x80284AC8`**; free-cursor input `fn_800291D8` (A/B mark, X next unit, Y info, Z/Start menus) | verified |
| map menu | E_BMapMenuSeq `0x80286860` (unit command menu, `MMM_*`); the map menu itself is an **E_Menu `0x80284548`** built from `lbl_8036737C` (see 10.) | verified |
| 3D battle scene (RD E_BMainSeq2) | **E_KiriEnt `0x80284668`** (loop `fn_800D540C`); E_BattleMainPreview `0x8028DA48`, E_BattleSubProc `0x802981D4` | likely |
| map battle sequence | E_AttackSeq `0x80284810`, E_FragSeq `0x80284898`, E_RodSeq `0x80284760`, E_StealSeq `0x80284798` | verified |
| EXP bar window | **E_ExpWindow `0x80297AC8`** | verified |
| level-up window | **E_LevelUp `0x80297984`** | verified |
| talk | E_Talk `0x8028FE50`, E_TalkWindow `0x80290288`, E_TalkKeyWait2 `0x802902AC`, E_TalkAway `0x8028FE30` | verified |
| events | E_Event `0x8028D4FC`, E_EventCancelFadeOut `0x8028D4D0` | verified |
| marked-area draw gate | E_BMapVisualize `0x8028CDF0` (`fn_800AA188`: alive and +0x60 == 0) | verified |
| new game / load | E_CreateSeq `0x80299DC8`, E_OpenSeq `0x80299DE8` | verified |

Whose phase: `lbl_80330708[0x11]` (0 player). Another army's phase on the map =
`[0x11] != 0 && fn_8000C0C0(0x80284E78)`.

Full list of named scripts: scan `../decomp/build/GFEE01/asm/auto_07_*.s` for a `0x00002003`
word followed by the label of an `E_*` string (178 scripts).

## 9. Danger zone

**PoR has "mark enemy range" (RD unit flag 0x800 too).** On the player phase free cursor A on
an enemy marks it, B on a marked enemy unmarks it, B on an empty tile clears all marks
(`fn_800291D8`; the sally screen `fn_80118C84`/`fn_80119884` does the same).

| what | where | notes | confidence |
|---|---|---|---|
| map grids | `lbl_802CA518` (0x24EF0 bytes) | +0 width, +4 height (s32), byte layers 64 wide: 0 +0xD unit ids, 1 +0x100D, 2 +0x200D vision (fog), 3 +0x300D; u16 layers: 5 +0x608E (current-layer view +0x610E), 6 +0x810E (+0x818E), 7 +0xA18E, 8 +0xC18E (range), **9 +0x1218E (marked area: 0x2000 + edge bits)**; 11 = current u16 layer pointer +0x14190. Fill: **`fn_80022DAC(map, layer, value)`** (RD `fn_80114B44`), select: `fn_80022FD8(map, 5\|6)` | verified |
| per-change rebuild (RD `fn_80114D00`) | **`fn_8002297C(lbl_802CA518)`**: clears layers 0/2/3, re-enters units with fog/vision, then `fn_8010FAA8` (map objects) and **`fn_8001F140(map)`** | called after marking, moving, phase change (31 callers) | verified |
| marked area (RD `fn_80117A84`) | **`fn_8001F140(map)`**: for each unit of army 1 (`*(lbl_802CA264+0xC)`, next +0x184) with +0x1A0 & 0x800 and not 0x010000DC: `fn_800AACDC(unit)` (move + attack range into layer 8), then tiles with layer 8 != 0 and byte +0xE18E == 0 get 0x2000 in layer 9; second pass packs edge bits for the outline | **only army 1 (enemy) is walked** | verified |
| unit range (RD selected-unit range) | `fn_800AACDC(unit)`: `fn_800213D0(map, x, y, move = fn_8003A398(unit), 0, 0)` flood fill (RD `fn_80115764`), weapon ranges, ballista tiles (skill 0x4F), `fn_800AA89C` | overwrites layers 5/6/8: same caveat as RD (rebuild only on the free cursor) | likely |
| marked area draw (RD `fn_8013F3D8`) | **`fn_80049E24()`**: tiles with layer 9 & 0x2000, colour `lbl_80368F80` (sdata2 u32), only when `fn_800AA188()` and not `lbl_80367110 & 0x1000` | | verified |

Plan: global danger zone = set 0x800 on every unit of army 1 and call
`fn_8002297C(lbl_802CA518)` while E_BMapPlph's free cursor is up (phase 0, no talk, no
E_BMapMenuSeq / E_Menu / E_KiriEnt); clear it the same way. Other armies (2/3) need a copy of
the `fn_8001F140` loop. Colour: patch the read of `lbl_80368F80` in `fn_80049E24`.

## 10. State save/restore (rewind) and the map menu

| what | where | notes | confidence |
|---|---|---|---|
| **in-memory snapshot (RD tutorial demo `fn_8009999C`/`fn_80099A90`)** | **`fn_800B72CC()`**: `lbl_80367840 = MemAlloc(0xA000)`, `fn_801E38E0(tmp, lbl_80367840)`, then resets the state for a demo; **`fn_800B727C()`**: `fn_801E3654(tmp, lbl_80367840)`, free | event-script commands (r800AE5A8) | verified |
| suspend stream write (RD `fn_8024C2B4`) | **`fn_801E38E0(unused, buf)`**: writes sections into `buf` (limit 0x100000): BMST `fn_8014C39C(lbl_80330708)`, units `fn_80048C5C`, `fn_80016A3C`, `fn_800C33C0(lbl_803200AC)`, FWEP `fn_800C2980(lbl_803206EC)`, "T" `fn_8010FBA8(lbl_8032BB58)`, map battle state `fn_80025DCC(lbl_802EF4C8)` | pure memory, no card; section tags via `fn_8017A38C` | verified |
| suspend stream read (RD `fn_8024C434`) | **`fn_801E3654(unused, buf)`**: the same sections back (`fn_8014C1B8`, `fn_80048A90`, `fn_80016628`, `fn_800C3364`, `fn_800C2930`, `fn_8010FB7C`, `fn_80025C5C`) | after a read the map must be rebuilt as `fn_800B72CC` does after its reset: `fn_800162B8`, `fn_801A7CDC(lbl_80330EAC)`, `fn_80016DE0`, `fn_8002297C`, `fn_800BDED8(lbl_80330708+0xB4)`, `fn_8010FF90`, `fn_800C341C`, `fn_800C32A4` (lead: the models/scene need the suspend-load path) | likely |
| chapter-start save / load | `fn_801E047C`, `fn_801E1CB4` (write), `fn_801E379C` (read, no map battle state) | | verified |
| map menu | menu definition object **`lbl_8036737C`** (8 bytes): +0 entry list `lbl_80286F40` (NULL-terminated pointers: `lbl_80367360`, `…64`, `…6C`, `…68`, `…70` = Units, Options, Suspend, Tutorial, End, names `MBM_UNITS`, `MBM_ENV`, `MBM_INTR`, `MBM_TUT`, `MBM_TEND`), +4 vtable `lbl_80286590`; opened by `fn_80072900` → `fn_80024398(def, parent, 0)` (spawns E_Menu) | set up by the static ctor `fn_800732BC` | verified |
| menu definition vtable | vptr at +4, slot n at +8+4n; slot 15 (`fn_800255A8`) = entry i (`list[i]`) | `Ui_BuildMenuItems` in text_80024398.c | verified |
| menu entry | 4-byte object = vtable pointer only (e.g. `lbl_80367360` → `lbl_802871BC`); slot 1 name (`fn_800737DC` → `fn_8000E0E4("MBM_…")`), slot 2 help, select handler returns 5 = close (`fn_80073834`); one slot returns the state (3 hidden, 1 preselected) | exact slot numbers of state/select: lead | likely |

Plan: a "Rewind" entry = a new entry object with its own vtable copied from an existing one,
and a new NULL-terminated list in `lbl_8036737C + 0`.

## 11. Button icons

| what | where | notes | confidence |
|---|---|---|---|
| icon sheet | **`window/icon.tpl` image 0** (768×216 CI8, 24-px cells; same image inside `system.cmp` as `window/icon.tpl`), key `tex1_768x216_2c83cf274a7665cf_7d2db2e06e5d7d35_9` (texkeys.tsv) | second row (y 24..47): A (green), B (red), C-stick (yellow), control stick, L, R, d-pad, Z, from about x 168 to 432. Image 1 (1024×96) = skill/weapon-rank icons. RD: `window/icon.cms` image 0 | likely (cell positions to measure) |
| controller pictures | `window/ctrlinfo.cms` (images 0..9) | | lead |

## 12. Sound

`fn_801475FC(name, 100)` (section "Common pieces"). Talk blips: `lbl_80274BB0 + 0xFA/0x107/
0x114/0x121` in `fn_80120354`. Verified.

## 13. Hidden items

PoR has no buried treasure: no `埋宝` flag name in `Scripts/`, and no "stand on a tile to dig"
code was found (the tile state names in the sally string pool, `Hide`, `TBoxOpened`, … are
map objects). The RD "Hidden items" mod has no PoR target. Likely.

## Differences from RD in short

* Options: bytes at `lbl_80330708 + 0x9C`, no getter; Game Speed is two-valued; Attack
  Animations 0 On / 1 Off / 2 Custom; Message Speed as in RD (Max = whole page).
* No effective-animation function: the decision is written into `lbl_80330EAC + 0xCAC` bit 31.
* Level-up roll inline in `fn_80034130` (personal + band growths, no class growths, no
  "at least one", no BEXP three-stat rule); hidden fixed-growth mode (0x9F bit 7).
* No difficulty lock in the US build; the "after a clear" gate is the fixed-growth question.
* Proc pool 0x70 per entry; phase byte at the same offset (+0x11).
* Mark enemy range exists (A/B on the free cursor), only for army 1; global danger zone =
  mark all + `fn_8002297C`.
* In-memory snapshot/restore pair exists (`fn_800B72CC` / `fn_800B727C`) on top of the suspend
  stream `fn_801E38E0` / `fn_801E3654`.
