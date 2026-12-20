# P3 late game: Enzo's late saves past chapter 1 (branch port-late)

State (2026-12-03, round 2): with Enzo's late-game Dolphin saves (copied into a scratch card
folder, never into the repository) the Aurora build runs:

* **Save 1, Base slot (Endgame)**: base -> "Leave base?" -> pre-chapter talk (many portraits, the
  event choice menu) -> preparations (unit select, Options, prep menu, "Begin now?") -> map
  opening event -> player phase (units visible after the merges of port) -> End -> **the whole
  enemy phase** (map battles with magic and physical attacks, laguz transform effect at phase
  start, AI decisions) -> turn 2 player phase.
* **Base Save**: Save -> slot -> Yes writes the .gci; FE9_SAVE_SELFTEST passes on the written
  file (block 0 CRC, 8/8 slots, payload blocks, byte-identical round trip); the written card
  loads again. Load + immediate save changes only the expected fields (section "Save fidelity").
* **Suspend** (map menu) writes slot 0x1A000; title -> **Resume Chapter** restores the map.
* **Save 2**: slot list (Endgame Base, Epilogue); both load (base menu; the epilogue events run
  with talks).
* **Full battle animations** (Options: Animation On, enemy phase): the battle scene
  constructor crashes (fn_800D38BC m2c -> fn_800C9ABC strlen(NULL)); the map agent works on the
  constructor (P3_GAME rounds 13-16). Level-up not reached.

## How to run (interactive driver)

`FE9_PAD_CTL=FILE` (pad_dol.cpp, new): lines appended to FILE while the game runs are executed in
order: `a b x y z l r s up down left right` taps (hold 4 reads, release 4), `a*K` K taps, `a N`
hold N reads, `0xMASK`, `a+right`; `wait N`; `shot PATH` (EFB of the current frame, via
`fe9_gfx_request_shot` in gx_aurora.cpp); `mark TEXT`; `quit`. `FILE.pos` holds
`read N idle|busy`. A script that appends a batch plus a `mark`, waits for the mark in the log and
shrinks the shots makes the loop: look at the screen, decide, append.

```
FE9_CARD_DIR=<scratch dir with a copy of the .gci> FE9_CARD_NO_BACKUP=1 FE9_GFX=offscreen \
FE9_AUDIO=null FE9_SPEED=3 FE9_PAD_CTL=<file> FE9_LOG=stderr build/port-gfx/fe9_host ../extracted/files
```

`FE9_SPEED=3` worked for the whole path (3x faster runs); `FE9_MOVIES=0` keeps movies out of the
timing. Open-loop A-press batches are fragile (the talk length in reads varies, e.g. with the
message speed option): check with a shot before the next step. Run the binary under its own name
(a copy, e.g. `lt_<run>`): a copy made over a running binary is killed by code signing, and other
agents' `pkill fe9_host` reached these runs (logged as "window closed"). Menu path from boot (reads): `wait 700,
s, wait 900, s, wait 500, s, wait 200, a` (file menu "Restart Chapter"), `wait 200`, down to the
slot, `a` -> base (about 2800 reads at speed 3). Base: `up, a` on "End", `a` on "Yes", then ~220
`a` (wait 40 each) through the talk into unit select; `b`, down x8 to "Fight", `a`, `a` ("Begin
now?") -> map; ~40 more `a` through the opening event -> player phase. Map menu: A on an empty
tile; End = 5th item.

## Fixes (all TARGET_PC / host only; main.dol: OK)

| where | what |
|---|---|
| snd_output.cpp | **AI interrupts posted one at a time** (`aiOwe` / `aiChain`): when the output thread owed several AI interrupts (catch-up after a long disc read) they sat in one delivery batch; MusyX's sound frame queued ARAM uploads whose ARQ completions waited behind the next AI interrupt, its 16-entry ARQ ring (fn_802625F8) filled and the game thread spun forever inside the handler (hang at random points of the pre-chapter talk). |
| text_802002F0.c + 7 fepor units | FaceResMan refcount / delay arrays `lbl_80339328` / `lbl_80339338` (s16[8], inside the .bss object lbl_80339308) were private `static` copies per TU (host_tu's static-bss rule only knows labels listed in symbols.txt): releases never reached the cache, which was full after 8 portraits -> null face texture, crash in fn_8007C04C. Now `extern` (one definition, src/game/r801FC634). |
| Ui_MenuWork.c fn_8006F10C | event choice menu: the console's bss block lbl_80311CA8 is built by the global constructor fn_80072408 (32-bit vptrs / pointers); the host's C arrays had other sizes. The menu definition (+0x80), entry list (+0x6C) and items (+0x4C) are written in the window at the console addresses. |
| fn_800B8A28.c (fn_800B8E5C), fn_800BA8F8.c | drafts call fn_8006F10C() / fn_8003DFB8() without arguments; the console passes r3 / r4 through. |
| fn_8011A184.cpp | phase-start unit list walk: `Unit *x184` and list heads 8-byte on the host (x1a0 read at 0x1A4) -> ptr32. |
| text_800AA134.c fn_800AA3C0 | controller state `{stick *, u32 buttons}` read as an 8-byte pointer + buttons at +8 (crash when a button was held). |
| host_tu.py slotfn | `*fn_80037BBC(u, i)` (item slot accessor declared `T **`) is a 32-bit slot read (enemy-phase scoring fn_800FE904 read slots i and i+1 as one pointer). 16 sites in 10 TUs. |
| text_80098D30.c fn_80098D30 | map battle magic: the object at +0x38 is a slot holding a slot; fn_8000D354 gets fn_80055204's r3 (port's version kept at the merge). |
| text_80058D84.c | the trail draw declared its own `GXWGFifo : 0xCC008000`; the host_tu address drop made it a host global: 0 bytes per vertex, FIFO desync ("indexed XF load from unmapped array 24"). Now the pipe. |
| formats.cpp `.ga` slot 0 | **animation event keys** {u16 frame, u16 n, u16 id[n]} converted (they stayed big-endian: no event fired, the map battle waited for the hit event 2 and repeated the attack forever). |
| text_8005902C.c fn_8005906C | E_FrameWaitAnyKey ends itself via fn_8000C188(r3 = the process): the draft called it without the argument. |
| text_80036834.c fn_80036A24 | support table pointer at obj+0x50 read 32-bit (volatile pointer read 8 bytes; crash in the chapter-start support pass after a8959cf1 made the partner count right). |
| text_800F2ED8.c fn_800F3BA4 | AI cost cell address without the `(u32)` truncation (raw address, rebase failed). |
| text_800FB2DC.c, text_80022748.c | AI hot paths without per-access fault rebases (allegiance relation of fn_800FB5C8 / FB60C, cost stores of fn_800227D0: millions of rebases per enemy decision, the enemy phase looked hung). |
| ai_data.cpp (new), data_layouts.txt | **AI sequence tables** `SEQ_*` (0x1C-byte records {op, 4 x s32, 2 pointers}, end op 0x3E9; labels starting with op -2; the 8-byte SEQ_ HP-threshold labels are left alone), the default sequence lbl_80272FC8 and the opcode table lbl_80273000 (keys) in host order: the AI stepped through its records forever. |
| host_tu.py pglob | 4-byte data objects declared `T **` (`extern ptr32<T> *lbl_X`) -> `ptr32<ptr32<T>>` (lbl_80367500, the battle unit pointer, read 8 bytes wide). |
| host_tu.py slotfn | also fn_800984FC (battle unit item slot). |
| save_fmt.cpp | block 0 CRC (0x1C00 / 0x1C04, native u32 pair written by fn_800EA8F4, checked by fn_800E378C, which rewrites block 0 on a mismatch) big-endian on the card; slot header 0x58 play time as one u64. |
| text_80006798.c, text_801E38E0.c | frame delta from the two native-u64 timestamps of fn_80006754 (the halves were swapped: the play time grew ~2^32 times too fast and was saved so); fn_801E3A60 reads the header play time as a u64. |

## Patterns for other owners

* **Calls without arguments to functions that take them** (m2c drafts where MWCC passed r3/r4
  through): 75 callees / 226 call sites in the generated TUs (scan: definitions with parameters vs
  `fn_X();` calls; e.g. fn_800EC1F8 x39, fn_80007124 x29, fn_8000C188 x14, fn_801403F0 x12).
  Each needs the asm to see which register value is meant.
* **Labels inside a symbols.txt .bss object** (not listed themselves) declared `static` in
  fepor units stay private copies (static-bss rule). lbl_80339328/38 fixed by hand; a rule for
  "address inside a listed .bss object" needs gen_data to emit inner aliases.
* **`*(T **)lbl_80367240`** (pad state pointer, then the stick pointer) reads 8 bytes: 66 sites
  (text_800CF5B8, 800DFAE0, 800D8030, 801EB294, 8001980C, ...); crashes as soon as a button is held
  while the stick is read.
* Bss blocks built by global constructors with GameCube layout (fn_80072408 style drafts with
  host-size `Pair { void *, void * }`) give wrong objects on the host.

## Chapter 1 check of the AI tables (2026-12-03)

In the prologue Boyd's AI is ActionAI `SEQ_NOATTACK` {-2, -1, op 0x66 (fn_800FAA50, no-op), 0x3E9}
and MoveAI `SEQ_NOMOVE` {-2, -1, op 0xCA, 0x3E9}: he stays and taunts ("Hurry up, will you? Or
are you afraid of me?"); Ike has to attack him (move next to him, Attack). With the tables left
big-endian the lookups went wrong (end opcode never found, default sequence lbl_80272FC8 taken),
which is where the earlier "Boyd attacks Ike" came from. Ike's attack starts the training battle;
it stops in the battle scene constructor (fn_800CD79C -> fn_801167BC -> fn_800DDAA4), the same
frontier as the late-save battle.

## Every chapter (2026-12-03, round 3)

Method (scratch only, nothing committed): a copy of save 1 with one slot replaced (scratchpad
`tools/mkchap.py`): the Base slot (kind 3) or the preparations slot (kind 0) with the chapter
byte (BMST +0x10, slot +0xCC) and the map name (BMST 0x504) changed and the slot CRC recomputed.
*base* = load -> base -> End -> pre-chapter talk -> preparations -> Fight -> map opening event ->
player phase -> Z (map menu) -> End -> enemy phase; *prep* = load straight into preparations of
that map (the pre-chapter talk is skipped; the player units keep the save's positions, some
off-map). Driver: `FE9_PAD_CTL` programs (scratchpad `tools/chapctl.py`, `batch.sh`, `batchp.sh`),
`FE9_SPEED=3`, 3 runs in parallel, a screenshot at every step. Chapters before the first base
(C02-C08) crash or stall in the base path (no base exists there in the game: leaving it runs map
processes without a map), so they use *prep*. Prologue C01: the regression scenario
newgame_enemy (and round 2's chapter 1 check).

| script | path | furthest point | crash / blocker (owner) |
|---|---|---|---|
| C01 (prologue) | new game | won (Animation Off): Boyd, Greil, exp, level-up screen, chapter end, save prompt, C02 | with animations: battle scene, crash in fn_800C9400 from fn_80115AF0 (String at o+0x160 with a garbage data pointer; map agent) |
| C02-C08 | prep | enemy phase (map battles in C08) | - |
| C09-C13, C15-C18 | base | enemy phase (map battles in C10, C13, C16) | - |
| C14 | base | enemy phase (map battles) | - (round 5: the script taps A through the end-of-turn talk) |
| C19-C23 | base | enemy phase | - (round 4: Prim2D arena overrun, see below) |
| C24-C27, C31 | base | enemy phase with map battles | - |
| C28 | base | enemy phase | - (round 4: region list overrun, see below) |
| C29, C30 | prep | enemy phase (map battle in C30) | base path of C29: event fn_801A0298 -> fn_80023B80 with no map (no base before C29 in the game) |

Round 4 (static search + watch): C19-C23 and C28 were two host overruns, not one.
* **C28**: the only writer of the opcode group table lbl_802ADAFC is fn_8000A440 (install of
  groups 1 / 2 at init), and logging it showed no foreign value; a host thread polling the word
  caught the region flood fill fn_80046424 (script command fn_8019ED7C and its siblings in
  text_80198CA4.c, `s32 linked[10]`): it stored 8-byte pointers into the 4-byte list and ran
  past it. Fix: the list holds 32-bit game pointers (text_80046424.c).
* **C19-C23**: the falling snow of these bases (fn_801FDA70 / fn_801FDED8, three Prim2D quads
  per process) goes through the Prim2D state cache of fn_80007898 (hash + byte compare of the
  0x70-byte draw state, texture object included). fn_8006ECCC initialised the texture object
  into a stack slot each call; the GX shim gives every init its own handle and generation, so
  no particle ever hit the cache, each took a new 0x80-byte entry and the 64 KiB Prim2D arena
  (fn_8000A2A8(0xFFE0), no bound check, reset per frame by fn_80008B94) ran into the MusyX voice
  blocks (crash in fn_8025A3A4; the dvd read error with a garbage name and the C22 / C23 sort
  count were the same overrun). Fix: fn_8006ECCC keeps one object per distinct sheet entry and
  hands out copies, which compare equal as on the console (text_8006ECCC.c).
* **C20** was then slow (~13 frames a second in the base map): the base particle draw
  fn_80125388 / fn_801258E4 writes the GX pipe through `GXRegs_8036A30C[-0x2000]`, which the
  round 3 hw-address rewrite made a literal 0xCC008000 store, i.e. a store fault per vertex
  component. host_tu.py (hw-wgpipe) now rewrites those to pipe stores the wgpipe-call pass turns
  into fe9_wgp_* calls (text_80125388.c, text_801258E4.c).

Fixed on the way (round 3): event choice menus with 3 / 4 entries (C11: fn_800B8DE4 ->
fn_8006F09C), host_tu hw-address (the ~50 fepor units that write the GX pipe through
`GXRegs_8036A30C[-0x2000]`: C16 base effects and others drew into a host global), the sprite
sort list entries (C21 base), animation handle reads in fn_80065484 / 80065634 / 800653C8
(C27 magic), MSL itoa fn_8023108C (C27 text; it was a strict stub). Round 3b: AI / map hook
function tables as 32-bit code slots (C08: fn_8018D7FC, fn_800F58DC / fn_800F5A8C), the animation
key table slot in fn_80065484 (C27), the sprite list count clamped to the linked nodes (C22 / C23).
Scripts (outside git): `port-dev-scripts/late/` (mkchap.py, chapctl.py, batch.sh, batchp.sh,
summ.sh and the driver scripts).

## Round 5 (2026-12-03): chapter loop, level-up, conditions screen

New game (Normal, tutorials declined) -> prologue won on the map (Options -> Animation Off):
Boyd (turns 2-3), Mist's vulnerary, Greil (turns 4-5), exp bar, level-up screen, chapter-end talk,
"Would you like to save?" (Yes writes slot 1; the self-test is the regress base_save one), the
Chapter 1 opening. Suspend / Resume Chapter in the prologue work. Fixed on the way:

| where | fix |
|---|---|
| host_tu.py abi | `Item8 fn_8001C690(Item8 *)` against `void *fn_8001C690(void *dst, void *src)`: a definition returning the slot pointer is an sret too (crash when Mist hands Ike the vulnerary: null src). |
| data_layouts.txt | lbl_8026E408 as disc bytes: its "FID_L_" prefix (declared u16) was swapped, fn_800A88E0 asked for "IF_D_L..." and the talk / level-up portraits showed Face/DUMMY ("under construction"); the language name pools likewise. lbl_80297928 `10*4,20*2,12*1`: the level-up stat labels / values were drawn at x ~5000 (empty panel). |
| text_801B484C.c | level-up header (class, Lv) drawn for scale >= 0.15 (cror eq, gt, eq; the draft had `<`). |
| text_8016C3C8.c | Conditions -> commanders page: the unit's item slot read 32-bit, fn_8001D2C8 gets the slot (crash on C09 / C11). |

Regress: `newgame_levelup` (new game -> prologue won on the map -> level-up screen -> Chapter 1
script; need EID_LEVELUP, Face/L_IKE, C02.cmb; Face/DUMMY forbidden), `chap14_base`; the chapter
scenarios tap A through the enemy phase (end-of-turn talks), C19 / C21 are normal scenarios now.
The phase banners (EID_PHASEPLAYER / ENEMY) are cached after their first load, so `tap .. until
eid_phase*` only works for the first phase of a run.

Open: the chapter-end funds report is not part of the prologue (needs a won late chapter); the
item window's weapon-type circle draws as a black disc and the Conditions page's right panel (and
a full-screen transition frame after End) as noise (EFB-copy textures: graphics); in the Chapter 1
opening talk a few huge green terrain triangles cross the screen (graphics).

Checked, not bugs: C15 Conditions -> A crashes in fn_8016BBB8 only on the *prep* test path (the
prep slot of another chapter's map has no units: the commander list holds just its header node and
the page dereferences NULL + 0x2C); on the base path the same page shows Peddler / Ike and works.
C29's base path against Dolphin (tools/port/dolphin_ref.py dtm / run, the same mkchap save, file
menu row 1 -> base -> End -> Leave base? Yes): Dolphin plays the soldier / Ike talk on a black
screen and then stays black for 6000+ frames, where the port crashes in fn_80023B80 (no map): the
game itself cannot leave a base before C29, the base path is a test artifact.

Chapter clear with Enzo's endgame saves (round 6): C13 (Ch.12) from the mkchap base slot,
Elincia flown next to the boss and attacking Seeker: Seeker dies (death quote, unit gone) but the
chapter does not end, and Dolphin (dolphin_ref.py run with the same suspend save, same inputs)
does exactly the same; C15 (Ch.14) likewise after the Peddler. The edited endgame state does not
clear chapters, so the chapter report (MESS_REPO_* strings of fn_801DE474, window/report.tpl) and
the fn_80010B78 text-width fix need a natural mid-game save (or Chapter 1 won from a new game).
Round 7 (Chapter 1 won from a new game, Animation Off, played interactively with unit dumps):
newgame_levelup -> B taps through the Chapter 1 opening -> 6 turns (Titania / Boyd / Oscar / Ike
kill 5 bandits, Titania kills Zawana on turn 6, Ike moves to the gate (8,5) -> Seize -> "Seize and
clear map?" Yes) -> chapter-end talk -> Save Data: Yes writes the slot ("Ch. 1: The Battle Begins
Clear") -> Chapter 2 (Scripts/C03.cmb) opening talk. No crash. No chapter report screen appeared
between the clear and the save (window/report.tpl is loaded with each chapter script; the
MESS_REPO_* report of fn_801DE474 is still unseen: probably later chapters or the base). The whole
session is port-dev-scripts/late/chapter1_seize_session.ctl (interactive c.sh appends; the read
counts drift, so it is a record, not a replayable script). Moves (map x right, y down): turn 2
Titania (11,16) x bandit (12,16), Boyd (10,17) x (9,17), Ike -> (9,16) x (9,17); turn 3 Titania
-> (10,11), Oscar -> (10,13), Ike -> (9,14), Boyd -> (10,15); turn 4 Titania -> (8,11) x (7,11),
Oscar -> (9,10), Ike -> (9,12), Boyd -> (10,12); turn 5 Titania x (8,12), Oscar x (9,9), Boyd
-> (8,9) x (9,9), Ike -> (9,9); turn 6 Titania -> (8,6) x Zawana (8,5), Ike -> (8,5) Seize.
Next: turn this into a state-tied regress scenario (newgame_chapter1: positions from unit dumps
are deterministic, enemy AI moves are), and look for the report screen in Chapter 2+ / the base.
Regress `newgame_chapter1` (round 8): the moves above as a state-tied FE9_PAD_CTL program (one
cursor walk per unit from the cell list, End turn = Z / End + B taps); passes in 1234 s at real
speed even though level-up gains differ from the recorded game (the bandits move the same way):
seize -> chapter-end talk -> Save Data (Yes; the slot shows "Ch. 1 ... Clear", play time counts)
-> Scripts/C03.cmb.

The chapter report: fn_801DE474 is a draw method of the BasesReportProc panel (vtable
lbl_80299D90, process lbl_802999D0, string "BasesReportProc"). gamemain starts it on arrival at the
base after a chapter, gated by fn_801D3124: only when the chapter id lbl_80330708[0x10] >= 10 (it
resets the per-chapter stats otherwise). So the report first shows on the base after game
Ch.9 (C10), from a natural playthrough; it is not reachable from the prologue / Chapter 1, and the
edited endgame saves never clear a chapter. (Debug menu entry fn_80103BA4 "BasesReportProxyDesc"
also starts it.)
Round 9: why the edited saves never clear, not found. C13 with the base slot edited further
(mkvar.py in port-dev-scripts/late: BMST bytes 0xbc-0xc6, 0x130-0x150 and the chapter records
0x170-0x2b0 zeroed; the SYSF flag words 0x74-0xb8 copied from the natural Chapter 1 clear save;
both together): Seeker dies, no clear in any variant (copying the whole BMST header crashed the
port in fn_800616A0: inconsistent data). Fallback (c): FE9_PAD_CTL `debug-report` calls the
developer menu's "Pre-Base Infomation" entry (fn_80103BA4) on the map. The report then crashed in
fn_801DE474 (wip draft built for the host): fn_800152F8 needs the allegiance mask buffer as its
9th (stack) argument, which the draft dropped -> fixed (TARGET_PC). The report now draws: Soren's
"Ike, here's a summary of our last battle." with Earned / Spent / Current (204443 G) / Combat
Exp / Bonus Exp / MVP / New Ally / Fallen, the numbers right-aligned (fn_80010B78 widths). No
Dolphin pair (Dolphin has no way into the developer entry with these inputs).
Round 10 (natural playthrough from our own new game, Animation Off): Chapter 2 (Rout) won turn 6,
Chapter 3 (first preparations screen, Defeat Boss: Havetti) won, Chapter 4 preparations saved. No
port bug on the way. Checkpoint cards (never committed) in port-dev-scripts/late/chap-saves/natural/
(ch01_clear, ch02_clear, ch02_t6_suspend, ch04_prep) with the session ctl / log and NOTES next to
them. Regress `natural_ch04` (skipped when FE9_REGRESS_NATURAL / that folder is missing): Restart
Chapter -> Chapter 4 preparations -> Fight -> player phase -> End -> enemy phase. Note for scripts:
yes / no prompts (save, drop item) default to No; the "pack full" prompt can come at chapter start.
Round 11 (assisted playthrough, PAUSED): FE9_PAD_CTL test aids `debug-weaken` (enemies to 1 HP) and
`debug-shield` (player units to 99 HP), `phase P [T] [KEY]` (wait for the next map phase; reads the phase
byte lbl_80330708[0x11]). Chapter 4 won assisted (the clear prompt was answered No: the file menu reads
chap_nodata.cms too, which play.sh now treats as game over), Chapter 5 preparations saved as
chap-saves/natural/ch05_prep_assisted. Chapter 5 ("Flight!", defend 6 turns, defeat if an enemy seizes
the location): 3 attempts ended in GAME OVER around turn 6 (DEFEND mode = only End turn; the enemies
reach the location; with debug-shield the last one too). Next: guard the seize tile (the throne at the
top of the map, see the Conditions mini-map) with a shielded unit, then continue to C10 for the real
chapter report (debug-report already shows it, fn_801DE474 fixed).
newgame_chapter1 drift (coordinator report: no seize on the latest port): an attempt with `phase 0 12000 b`
after End turn timed out at turns 3 -> 4 and 5 -> 6 (the End turn menu was not reached: a move's menu was
still open), so the regress change was not committed. Next: make each unit move state-tied (cursor
position via unit dump / a ctl `cursor X Y` reading the map cursor) before the End turn.
Scratch tools for this (port-dev-scripts/late): mv.py (cursor moves between map cells), unitdump_dbg.cpp (FE9_UNITDUMP=FILE: touch FILE
to print every unit's FID, x / y, HP, flags, allegiance), condctl.py / condbatch.sh.
newgame_chapter1 fixed (port-ch1): the drift was combat RNG seeded from the clock (the enemies
moved differently each run), not timing. The scenario now runs with `FE9_RNG_SEED=1` and state-tied
map commands in pad_dol.cpp (`cursor`, `mapidle`, `mapstate`, `expect-unit`, `units`, `peek`,
`memdump`; REGRESS.md, Map play); `_unit_move` in regress.py builds one move (select, cursor walk,
Attack / Wait, Canto) with an `expect-unit` check after it. The plan was replayed with seed 1
(port-dev-scripts/ch1): prologue unchanged (the moves that end a player phase use '+end'); Chapter 1
turn 4 Titania (5,11) x bandit (4,11), Oscar (4,12) x (3,12), Ike (6,12), Boyd (7,13); turn 5 Titania
(4,7) x (5,7), Oscar (6,8), Ike (6,10), Boyd (7,10); turn 6 Titania (8,6) x Zawana (8,5) (Canto to
(9,7)), Oscar (11,6) x (12,6), Ike (7,8), Boyd (8,9); turn 7 Ike (8,5) Seize -> clear -> save ->
C03.cmb. No test aids (debug-weaken / debug-shield) used.
Round 12 (2026-12-13, branch port-play2): the natural playthrough continued from Chapter 5 to the
base before Chapter 10, where the real chapter report shows. `FE9_RNG_SEED=1`, Animation Off,
`FE9_SPEED=3`; scratch drivers in port-dev-scripts/late/play2 (go.sh / reach.sh read the move range
from the cost grid lbl_802CA518+0x610E, hold.sh / hold2.sh / turn2.sh one turn each).
- Ch.5 "Flight!" won with no test aids: Ike on the defend tile, Oscar rescues Rhys on turn 2.
- Ch.6 / Ch.7 won assisted: debug-shield + debug-weaken at every player phase start.
- Ch.8 "Despair and Hope" (defend 8 turns): Ike's and Soren's deaths both end the game. Five GAME OVERs
  (play, not port: the ring around the location still takes 3-5 ranged hits per enemy phase, and
  debug-shield's 99 HP is cut to the maximum when a battle starts, so it heals once, it does not
  protect). Won with Titania carrying Ike, Oscar carrying Soren, Mia on the location, and
  debug-shield every 60 reads during the enemy phases (hold2.sh). Rhys fell on turn 8; Ilyana
  (enemy side here, the same in Dolphin) can be recruited by Ike's Talk but was not.
- Ch.9 "Gallia" (seize) won assisted (both aids at each turn and in the enemy phases).
- Bug fixed (364fc323): the enemy AI's healing-item pass fn_8010BEB8 read the unit item slots
  (fn_80037BD0) as 8-byte host pointers: empty slot + use count 1 = 0x1_00000000 -> SIGSEGV at
  0x1_00000012 in a Ch.8 enemy phase. Same 8-byte read in three copies of the inline
  CountUnitItemReferences.
- Open 1: the same crash once more after the fix (Ch.8 turn 1 enemy phase): x22, which holds
  &fe9_img_lo32 in fn_8010BEB8, held 0x1_04d00e13 (an image address, not set by that function), so
  fe9_p32(0) took the image-alias branch. A replay of the same ctl passed: something restores x22
  from a clobbered stack slot (a callee's save area overwritten), not reproduced yet; the ASan build
  (build/port-host-san) stops at start on an alignment report for global fn_801C1824.
  -> Fixed in P3_STUBS round 18: fn_8018D864 (the map visitor of fn_8018D7A4) stores the cell
  x / y at obj+0xC / +0xD, past the 12-byte host object, into the save slot of the caller's x22
  (0x0e13 = y 14, x 19).
- Open 2: after about an hour in one process (Ch.8 and Ch.9), the Ch.9 seize gate (6,23) left the
  move range of every unit (cost grid 0xFFFF; its terrain 0x26 costs 1, edge flags 0xF, no unit on
  it), although Oscar's range had it on turn 6. Suspend + Resume in a new process: Ike reaches it
  and gets Seize; Dolphin from the same suspend card shows it in Ike's range too -> state corrupted
  in the long-running process (maybe the same cause as open 1).
  -> P3_STUBS round 18: the session log itself has the gate in range whenever a unit stood next
  to it (Ike (6,24): cost 1); the 0xFFFF dumps are from Ike at (12,24), out of reach.
- The chapter report (BasesReportProc, fn_801DE474) on arrival at the base (Scripts/C11.cmb), from
  the natural suspend card: matches Dolphin from the same card and inputs (dolphin_ref pair: SSIM
  0.91; same numbers: Earned 20000 G, Spent 0 G, Current 27500 G, Combat Exp 308 P, Bonus Exp 495 P,
  MVP Oscar, New Ally Lethe, Mordecai, Mist, Rolf, Fallen ----; the same right alignment
  (fn_80010B78 widths)). B on Soren's "here's a summary" line skips the panel, in Dolphin too.
  Regress `natural_ch09_report` (skipped without the natural-saves folder).
- Cards (never committed) in port-dev-scripts/late/chap-saves/natural: ch05_clear, ch06_prep,
  ch06_clear, ch07_prep, ch07_clear, ch08_base, ch08_prep, ch09_base, ch09_prep, ch09_t9_suspend,
  ch09_clear, ch10_base, with the session ctl / log files and ch05-10_NOTES.txt.

Round 13 (2026-12-13, branch port-play3): the natural playthrough continued from the base before
Chapter 10 to Chapter 15 (prep). Same settings; drivers in the round's scratch copy of play2 (go.sh
now ranks cells by a path distance over every cell any move range showed, `RUN.known`; sr.sh =
Suspend, copy the card, kill, Resume in a new process; every process stayed under ~40 min).
- Base before Ch.10: Skills screen, Award Exp level ups, Ike-Titania support C, Volke's hire menu,
  the Info talks (one gives a Laguzslayer; "pack is full" -> convoy works) all fine.
- Ch.10 "Prisoner Release" (escape: Sanctuary (6,2) / (7,2)), Ch.11 "Blood Runs Red" (arrive:
  gangplank (6,7)), Ch.12 "A Strange Land" (rout; Jill joins), Ch.13 "A Guiding Wind" (defend 10
  turns), Ch.14 "Training" (boss): all won assisted (debug-shield + debug-weaken at every player
  phase start; Ch.13 also debug-shield every 60 reads in the enemy phases, hold2.sh).
- One GAME OVER, play not port: Ch.13 turn 2 "enemy seizes location" (the location is the green
  tile (31,29) on the middle, Begnion, ship; the units stayed on Ike's ship). Won from the prep card
  with Jill / Oscar on the tile.
- Bug fixed (f5b8aa77, 1e552890): the class change (Award Exp -> Oscar Paladin) drew the unit as a
  red translucent ghost, without the light pillar, the sparkles or the scene dimming. Three causes:
  the .ga animation sub-block 8 (particle groups, GParticle) was left big-endian, so its 0x12345678
  check failed (formats.cpp ga_particles: groups, entries, records, curves, keys); fn_8014E864
  (draft) drew a group only when model flag 0x400000 and group flag 0x800 were both set (the asm
  skips only flag set + group flag clear); lbl_8036B7A4..B4 (tint start / end, read byte by byte by
  fn_801EE0C8 and the light fade fn_801C7210) were emitted in host order by the dtk 4byte hint
  (data_layouts.txt `1`). Dolphin pair on the sparkle frame: SSIM 0.75 -> 0.89.
- Checked against Dolphin, no difference: the Ch.15 desert (pale, flat) in View Map from the prep
  card. The items "pack is full" list shows only the item half of the inventory (weapons apart), as
  the status screen does.
- No long-run corruption symptoms (no process ran over ~40 min).
- Cards (never committed) in port-dev-scripts/late/chap-saves/natural: ch10_base_lv, ch10_prep,
  ch10_t3_suspend, ch10_t3b_suspend, ch10_t10_suspend, ch10_clear, ch11_base, ch11_prep,
  ch11_t1_suspend, ch11_t8_suspend, ch11_clear, ch12_base, ch12_prep, ch12_t6_suspend, ch13_base,
  ch13_prep, ch14_base, ch14_prep, ch14_clear, ch15_base, ch15_prep, with session ctl / log files
  and ch10-_NOTES.txt.

Round 14 (2026-12-13, branch port-play4, PAUSED): the natural playthrough continued from Chapter 15
preparations to Chapter 17 turn 5. Same settings; drivers in port-dev-scripts/late/play4 (reach.sh scans
64x64 cells for maps taller than 32 rows, as Ch.17; auto.sh shields in the enemy phases; tm.sh marks a stuck
menu). No new port fix of this round.
- Ch.15 "The Feral Frontier" won assisted (aids every turn). The laguz transformation (gauge, pink
  pillar, grey tigers, green Muarim) matches Dolphin from the same prep card (End turn 1).
- Crash met: SIGSEGV 0x1_00000012 in fn_8010BEB8, Ch.15 turn 2 enemy phase, ~10 min uptime, x22 =
  &fe9_img_lo32 + 0xC0 (round 12 open 1). Not reproduced by a replay. Fixed on port by the long-run work
  (13fff0ff, P3_STUBS round 18); played on with that fix.
- Ch.16 "The Atonement" (seize the throne (14,6); "Seize and clear map?" defaults to No) won assisted;
  Reyson's ancient-language talk follows. Base before Ch.17 and Ch.17 "Day Breaks" (rout, night forest)
  preparations fine; Ch.17 suspended at turn 5.
- Script gap: an enemy-phase B tap skips the clear Save screen (no ch15_clear); an item-drop prompt in a
  player phase cannot be closed with B (one Ch.15 run lost).
- Open, unverified: Ike's max HP stays 24 from Lv 16 to 20 while his other stats grow normally (HP growth
  75, cap 40; the fn_80034130 draft matches the asm on the HP roll and cap). It may come from debug-shield
  (99 HP above the maximum when the level-up happens). Check a natural battle level-up against Dolphin.
- Cards (never committed) in chap-saves/natural: ch16_base, ch16_prep, ch16_t12_suspend, ch16_clear,
  ch17_base, ch17_prep, ch17_t5_suspend (resume here), with session ctl / log files and ch15-_NOTES.txt.
  Next: resume ch17_t5_suspend, rout Ch.17, and save at each clear explicitly (tap a until filemenu).

Round 15 (2026-12-15, branch port-play5): the natural playthrough continued from Ch.17 turn 5 through
Ch.17 parts 1 and 2 (no aids) to the start of part 3. Drivers in port-dev-scripts/late/play5 (turn4.sh:
one no-aid turn toward a goal; bgo.sh / wo.sh run a turn detached and wait in < 3 min slices; surv.sh: a
"survive" turn with logged aids). `units` of FE9_PAD_CTL now prints level, exp, max HP, gains and the unit
address; `units all` adds off-map units (579404d9).
- Bug fixed (4c124bf2): the class change process fn_801EE0C8 hung in state 6 after the stat window when no
  weapon rank of the new class is '*' (the draft broke out of the case; the asm skips only the weapon-rank
  proc and goes on). Met at Jill's level-20 auto promotion to Wyvern Lord (Ch.17 part 2): the screen stays
  on the promoted unit for good. Card ch17b_t7_prejill_suspend reproduces it (move Jill to (11,9)).
- Ike's max HP 24 from Lv 16 to 20: not a port bug. An instrumented fn_80034130 reads HP growth 75 and cap
  40 for Ike and gives HP points in scratch level-ups, also at 99 HP from debug-shield (the battle copy is cut
  to the maximum, the cap test uses the maximum); Award Exp from the same base card behaves the same in
  Dolphin and on port (rolls differ: a base card does not carry the RNG). Bad luck under the fixed seed.
- Checked against Dolphin, same as the console: a wyvern cannot stop on Tree tiles in its move range.
- Ch.17 part 2 ("Arrive") clears with the unit command Arrive on the Target tile, then "Enter and clear
  map?" (defaults to No) and the Save screen. GAME OVER once in part 2 (Ike left in front at 24 HP): play.
- Self-inflicted crash (not a port bug): a test-aid poke at unit+0xAB (meant +0x1AB) corrupted a pointer;
  SIGBUS in fn_8006CAD4 at the next unit draw. Unit fields are relative to the address `units` prints.
- Cards (never committed) in chap-saves/natural: ch17_t8_suspend, ch17b_t5_suspend,
  ch17b_t7_prejill_suspend, ch17b_t8_suspend, ch17b_t13_suspend, ch17b_clear (resume here: part 3, "10 Turns
  Survive", Ike carrying Leanne, 25-30 enemies around six units), with ch17-_NOTES.txt.

Round 16 (2026-12-15, branch port-play6, no code change): Ch.17 parts 3 and 4 played to the base before
Ch.18 (card ch18_base). No crash, stall, wrong screen or OOM met. Drivers in port-dev-scripts/late/play6
(ep.sh, surv2.sh, adv.sh, advl.sh).
- Part 3 ("10 Turns Survive") without aids ends in GAME OVER on turn 3 (play: Ike, 31 HP, carries Leanne and
  has no Give command; the mages reach him over the ring of units). Won with a logged test aid: Ike's current HP
  (unit 0x802B14E4 + 0x1A8) held at his maximum by a poke every 60 reads through each enemy phase.
- Parts 3 -> 4 have no Save screen. Part 4 ("Defeat Boss", Oliver at (33,33)) won with debug-weaken every
  player phase plus the HP hold; trees close x = 41 on rows 32-37, the way west is rows 38-40.
- Natural mechanics seen working: Seraph Robe (+7 max HP), trade, mounted Rescue command offered, laguz units,
  boss defeat -> events -> base.

Round 17 (2026-12-16, branch port-play7): Ch.18 and Ch.19 cleared, Ch.20 reached (cards up to ch20_prep in
port-dev-scripts/late/chap-saves/natural, notes in ch18-_NOTES.txt, drivers and aids log in late/play7).
- **Fixed: crash in the Ch.19 -> Ch.20 opening** (signal 11 at 0x2 in fn_8006ECCC, from fn_80009F90 <-
  fn_801FCA78, world map before Shiharam's portrait). The fade effects E_S2D and E_C2D share the sheet
  lbl_80368418; E_S2D's end proc fn_801FDE64 frees it while E_C2D still draws, so fn_8006ECCC gets a NULL sheet.
  The loads at NULL+8 / +0x21 / +0x22 go through the null-page emulation, the u16 at NULL+2 is below it.
  fn_80009F90 now uses a zeroed texture object for a NULL sheet under TARGET_PC (as fn_8000A03C does) and
  reports it once. Replayed Ch.19 turns 6-8 from the suspend: the transition passed, base reached.
- Natural mechanics seen working: Reyson's Chant (target window, ring effect, Ike refreshed); Tanith's Reinforce
  ("Call for help?", 3 Begnion pegasus knights in an ally phase; she keeps her move, only Wait after it, the
  menu check fn_80077214 allows it before moving only); enemy item drops with "Your pack is full. Send which
  item to the convoy?"; Rescue by a laguz unit; Arrive chapter conditions screen.
- Driver: `phase P T KEY ADDR HEX` (pad_dol) writes a byte on every read while it waits (the logged Ike HP hold;
  the address is checked with a peek against `units` first). ep.sh / adv.sh never end an extra turn when the
  last unit's action ends the turn by itself.
- GAME OVERs, all play: Ch.19 t6 (three units into Naesala's counters), Ch.20 t15 twice (first try misread
  "Arrive 15 turns" as survive; second try took the cliff route, the way to the target at (24,7) is south
  then up the east side). Test aids only in Ch.20 try 2 (debug-weaken t5-t8, HP hold t7-t12).

Round 18 (2026-12-16, branch port-play8, no code change): Ch.20 cleared, Ch.21 base reached (cards ch20_clear,
ch21_base; drivers and aids log in late/play8). No crash, stall, wrong screen or OOM met.
- Ch.20 ("Arrive 15 turns", target (24,7) inside Talrega's walls): fliers cannot cross the fort walls either; the
  only way in is 22,7 -> 23,7 from the south yard. Try 3 (Tanith carries Ike over the cliffs, canto after Rescue,
  drop at 21,7: the dropped unit cannot act that turn) stalls because an enemy refills 22,7 every enemy phase.
  Try 4 won on turn 10: whole army on foot along the south route, with logged test aids every turn
  (debug-weaken, Ike HP hold). Losses (play): Janaff.
- Correction to round 17: Reinforce is offered after Tanith has moved too (Attack, Drop, Reinforce, ...), so
  fn_80077214's check of +0x12 is not "has moved".
- Natural mechanics seen working: Rescue / canto / Drop with a carried lord, Arrive command and "Enter and
  clear map?", floodgate ending event, long Begnion senate dialogue into the Ch.21 base.

Round 19 (2026-12-16, branch port-play9): Ch.21 and Ch.22 cleared, Ch.23 prep reached (cards ch21_prep,
ch21_clear, ch22_base, ch22_prep, ch22_clear, ch23_base, ch23_prep; notes in ch18-_NOTES.txt).
- **Fixed: Ch.23 opening hung on a black screen** after the Ch.22 save (C24: world map, GMapPenDrawWait). With
  FE9_DUMP_PROCS, E_PenDrawWait and E_GMapDisp stayed alive: E_GMapDisp (fn_801CF99C) waits until gmap.tpl and
  the slot's own tpl (slot +0x12C) are loaded, and that name was "". fn_801CFAB8 picks it from the u16 map type
  at +4 of the gmap definition table lbl_802997CC (22 x 0x10: name pointer, u16 type, u16, two pointer words),
  which was emitted big-endian: type 5 read 0x500, no case matched. So every world map but the zentai one was
  missing (the Ch.20-23 openings showed only the backdrop), and the openings that wait for the pen route (C24,
  C27) hung. Fix: data_layouts.txt `lbl_802997CC 4,2,2,4,4`. Checked from ch22_clear: gmap_dayne2.tpl is read,
  the Daein map is drawn, the opening reaches the Ch.23 base.
- Ch.21 (Seize, start pocket opens east only; route north along x 27-28, west on row 7, down the east side of
  the throne ring, in from the south) won on turn 23; Ch.22 (Defeat boss up the central aisle) on turn 4. Both
  with logged test aids every player phase (debug-weaken, Ike HP hold). Losses (play): Tauroneo (1 HP from the
  weaken, killed by a counter, never recruited), Tanith (left alone with 11 HP).
- Natural mechanics seen working: Seize command, armory purchase from the base Outfit menu (Silver Lance ->
  Oscar / Titania), item Use (Vulnerary) on the map, Ena leaving the map, Ranulf joining.
- Checks: MWCC main.dol OK, regress 23/23 PASS (-j 2, no HD mods), guard clean.

Round 20 (2026-12-16, branch port-play9, no code change): Ch.23 and Ch.24 cleared (cards ch23_clear, ch24_base,
ch24_prep, ch24_clear). No crash, stall, wrong screen or OOM met.
- The Ch.23 opening plays with the Daein world map since the gmap table fix; Ch.23 ("The Great Bridge", Seize the
  west gate 15,7) won on turn 12: debris on the bridge leaves 3-6 tiles of movement a turn.
- Ch.24 ("Battle Reunion", Arrive 15 turns at 13,10) won on turn 10 with Ike alone: the north plateau ends in
  Cliff tiles at x 19-21; the way to the gate goes down to the field (20,15) and back up. Green (other army)
  units can be passed through. Ike's Talk with Geoffrey does not end his action; Arrive follows on the same turn.
- Test aids every player phase in both (debug-weaken, Ike HP hold, logged). No losses.

Round 21 (2026-12-16, branches port-play9/port-play10, no code change): Ch.25, Ch.26 and Ch.27 cleared (cards
ch25_clear, ch26_base, ch26_prep, ch26_suspend_t9, ch26_clear, ch27_base, ch27_prep, ch27_suspend_t12,
ch27_clear). No crash, stall, wrong screen or OOM met; no GAME OVER.
- Ch.25 ("Strange Lands", Rout) won on turn 21: the last two enemies sat on the east trail, reached from the south.
- Ch.26 ("Clash!", Seize): paused with an in-map Suspend on turn 9 (build of port 8fd9ec57..917505cf) and resumed
  with Resume Chapter on the build of 00d67b57 (rounds 35-40 merged): the suspend card stays valid across the
  merge. The throne 11,10 is only reached from 11,11; seized on turn 14 (Titania carried Ike, Drop on the throne).
- Ch.27 ("Moment of Fate", Arrive): castle doors are opened with Break (Strength 25, two hits); Arrive at 16,3 on
  turn 24, then the Ike / Black Knight part (Ragnell equipped from the Items menu), then the Save screen. A second
  suspend / process restart / Resume Chapter mid-chapter worked.
- Natural mechanics seen working: in-map Suspend and Resume Chapter, Drop (rescue), Break on doors, prep convoy
  Give/Take with tab switching, base Info talks, enemy item drops with the "pack is full" convoy prompt. Sound
  streams (map, battle, event, phase) and the map camera showed no regression after the rounds 35-40 merge.
- Test aids (logged): debug-weaken and Ike HP hold every player phase, debug-shield on several turns (Elincia escort
  in Ch.27 after she was left alone on turn 1; play). Losses (play): Lucia (Ch.25).
- Checks on port ede56882 (port-gamemods merged) + this round: MWCC main.dol OK, guard clean, regress (-j 2,
  default settings, no HD pack / mods) 23 of 25 PASS. hd_tour failed with "no screenshot levelup": its ctl ended
  `shot levelup`, `mark levelup`, `mark ens`, `quit`, and the shot is written on the next frame, after the quit;
  fixed in regress.py (`wait 30` before the quit, as every other scenario has), PASS on rerun. chap21_base timed out
  at 600 s three times (2 VIFlush/s from the base screen on, the machine at load 12 with other agents' game
  instances); the round-20 binary (port 8fd9ec57 + gmap fix), which passed in 310 s then, times out the same way
  now, so it is load, not the merge. The other base scenarios passed at 1.5-2x their round-20 times.

Round 22 (2026-12-17, branch port-play10): Ch.28 and the Endgame cleared, the game played to the end (cards
ch28_base, ch28_prep, ch28_suspend_t5, ch28_clear, ch29_base, ch29_prep, ch29_suspend_t5,
ch29_suspend_ashnard_t16, ch29_clear). One port bug, in the ending.
- **Staff roll (ending) crash**: fn_801FA534 read the END_STAFFROLL_LINES word of ending/staffroll*.bin natively.
  The module's pointer words are relocated in host order, its other words stay big-endian: 137 lines became
  0x89000000, the staff roll ran at ~0.4 VIFlush/s and fn_801FA5DC walked the line table into unmapped memory
  (SIGBUS at window 0x82801e58, during the ending song). Fixed with fe9_ld32 (TARGET_PC), in text_801FA534.c and the
  overlapping text_801F196C.c; the ending then plays through the staff roll to the title screen.
- Ch.28 ("Twisted Tower", Seize): the Seize tile is the tower gate 8,7 (a soldier on it), the boss on the stairs 8,8;
  seized on turn 10. Suspend / restart / Resume Chapter on turn 5 worked. Losses (play): Mordecai, Bastian.
- Endgame ("Repatriation", defeat Ashnard; defeat if Ike or Elincia dies; 50 enemies): GAME OVER 1 on turn 2 was
  play (the script charged the centre with Elincia escorted next to Ike; the Ike HP hold capped him at 40); retried
  from ch29_prep. Turn 2 asks which laguz king to call (Tibarn chosen, joins as a player unit). Ashnard never moves;
  on foot his platform is reached only by the north-east stairs (36,20 -> 42,21 -> 37,19 -> 32,18). Boss
  conversation, battle, death quote, save screen, epilogue and coronation scenes, staff roll, ending song.
- Test aids (logged): debug-weaken every player phase with Ashnard's HP byte peeked before and poked back after
  (he kept his real HP for the screenshots), debug-shield, Ike HP hold at 99 in the enemy phase, debug-weaken
  including Ashnard for the final blow (Ike's Ragnell does 4 damage against his Def 35). A debug-shielded 99 HP unit
  shows 80 in the battle HP bar (value above max, aid artefact).

## Save fidelity (save 1, Base slot loaded from 0xA000, saved again into 0xE000)

Only these differ from the loaded slot: save counter (0x48), CRC, play time (+ the game time of the
run), SYSF u16 at 0x80 (0 -> 0x0701), one flag bit at 0xA4, BMST +0x52 (0x0A06 -> 0). UNIP, SOKO,
FWEP are byte-identical. Block 0 (banner, icons, palettes) is not rewritten for a Dolphin save
any more; its last palette copy (0x1A00, 0x200 bytes) holds 0x40 bytes of palette and then
whatever follows in memory (on the console too: TPL image headers with memory pointers), which no
code reads; the CRC covers it. No Dolphin run with a port-written card yet (Dolphin.app exists;
the check is code level: every field the game reads natively in block 0 and the slot header is
big-endian on the card).

## Base menus (2026-12-17, branch port-base)

Every base command tested from the natural Chapter 27 base card (port-dev-scripts/late/chap-saves/natural/ch27_base),
no mods, most screens paired with Dolphin (tools/port/dolphin_ref.py scenarios: outfit, skills, bexp, save, forge).

Works: Outfit (equip, unequip, trade, convoy give / take, List with owner tabs, Give All, Drop; Use is
greyed for everyone on this card, also in Dolphin), Armory buy / sell, Skills assign / remove (removal
destroys the scroll, as in Dolphin), Award EXP (2 points per EXP, level-up screen), Support and Info
conversations, Save (card written, reloads), Forge from stats to "Thank you. Please come again." with a
renamed, recoloured weapon given to Ike.

Fixed (all TARGET_PC / host only):
- fn_80093DA8 / fn_800939FC / fn_8009326C (item usable): the item data's 64-bit flag word at +0x38 is a
  native host u64; the big-endian hi / lo split swapped the halves, so every weapon counted as unusable
  (unit item panels all grey in Outfit, unit list, List).
- fn_80137024 Award EXP weapon-rank grid: lbl_8036A608..614 are s16 x / y pairs (data_layouts.txt);
  as words the x halves swapped and a single rank was drawn in the right slot.
- fn_80080698 status weapon-rank grid: the coordinate arrays advance only per drawn rank.
- Forge: fn_801902A8 projection is a Mtx44 (C_MTXPerspective wrote past a 3x4, stack smash);
  fn_801406B0 / fn_80143B24 call MWCC pointers-to-member through fe9_ptmf_call; fe9_ptmf_decode
  takes only the adjust word's low 32 bits (fn_8014017C copies the 12-byte constant as a Vec, the 4th
  word is garbage); fn_801CD480 (name-entry letter table) reads 32-bit slots; fn_801B0C70 read the
  name slot through `void * volatile *` (8 bytes), which the dptr pass now also rewrites (host_tu.py
  DP_TYPE: `T * volatile *`, the volatile drops; 41 such casts in the tree).
- fn_8001BC18 returned its own stack slot (the default weapon colour); a static copy on the host.

Open (cosmetic, Dolphin differs): the forge's 3D weapon preview draws the blade dark green (Dolphin:
silver; the colour callback fn_8008CE28 runs with 80 80 80, so TEV / lighting, not the colour); the
name-entry field misses the weapon-type icon left of the name.

Test gotcha: a worktree without build/GFEE01/asm (or a retthis.txt cache written while it was
incomplete) builds without the constructor-returns-this wrappers: List then crashed in fn_8013FE0C on
the vtable lbl_80295160. Delete build/port-host/tu/retthis.txt after restoring the asm.

Follow-up (all-items card, 2026-12-17): a test card with 999,999 gold and all 189 items in the
convoy (pokes at the base, then the game's own Save). Convoy tabs, item use (stat boosters, Arms
Scroll), equip, Armory / Shop buy and Antiques sell checked; convoy screens match Dolphin. Fixed:
`fn_801436AC` (list: remove the row holding an item) compared the row's slot, converted to a host
window pointer, with the item's 32-bit address, so no row ever matched: the convoy Take list kept
an empty row for every item taken (Dolphin closes the gap). It now compares the 32-bit values.

Follow-up 2 (Enzo's picks 1/3/6/7, 2026-12-17): the Skills stock list showed only skills a unit
held (Provoke), never a scroll in the convoy. fn_801058C4 -> fn_80037960 asks fn_800C388C whether
the IID is in the convoy; its inline compared the 32-bit slot (ptr32 -> host pointer) with the raw
game address from the id lookup, so it never matched. fn_800C388C and fn_800C39A4 now compare the low
32 bits (this also fixes event conditions on an IID in the convoy). Checked against Dolphin: the list
(Renewal, Celerity, Resolve, ...; the raw name of one skill is the original's), assigning from the
convoy, save / reload (gold, bonus EXP, levels, skills, convoy), prep screens, ~190 item help texts
(three staves show raw MH_I_* ids in the original too), equipping every weapon type, Bonus EXP to
level 20 and the max level message.

## Next blockers

1. **Battle scene constructor** with full animations (late save, Options -> Animation On, enemy
   phase): fn_800D540C -> fn_800D38BC (m2c draft) -> fn_800C9ABC: strlen(NULL) (a String built
   from a null name). Same path as P3_GAME rounds 13-16 (map agent); repro: save 1 Base slot,
   prep Options -> Animation On, Fight, End turn.
2. Level-up screen (needs a player attack with experience; the late units are level 20).
3. UI: the yes/no message boxes ("Would you like to save?", "Suspend?" notice) draw their text
   hugely oversized; base "Support" greyed for the original save with the current binary
   (it was enabled before a8959cf1), to compare with Dolphin.
4. Patterns above (no-argument calls, `*(T **)lbl_80367240`, bss blocks from constructors).

Screenshots (scratch, not committed) of each step were taken; none are kept in the tree.
