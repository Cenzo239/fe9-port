# P3 stubs: the last game stubs and C++-failing host TUs

State (2026-12-02, branch `port-stubs` -> `port`): **0 game functions are stubs** and only 2
host TUs fail on purpose (both have a working replacement). Before this round (port +
port-game): 36 failing TUs, 36-60 game stubs (most of them on the battle path), plus ~25
functions linked from C fallbacks (failed TUs compiled as plain C: 8-byte pointer slots, no
host_tu rewrites).

| | before | after |
|---|---:|---:|
| host TUs failing (`build/port-host/tu/status.tsv`) | 36 | 2 |
| game function stubs (`host_build.sh`: groups `game`) | 36 | 0 |
| functions linked from a C fallback of a failed TU | ~25 | 1 (fn_800B412C) |

The two left on purpose:

* `src/game/r8005F84C/fn_8006D828.c`: MWCC `asm` (paired-single skinning kernel); the host
  runs the CPU skinning in C (fn_8006D378, P3_GAME round 4).
* `src/game/r800AE5A8/wip/fn_800B412C.c` (sound system init): calls `fn_8024BA38` with 8 of 9
  arguments and `OSCreateThread` unprototyped; its C fallback is what the audio work was
  tested with, so it stays as it is.

## What was fixed (TARGET_PC only, main.dol: OK)

Prioritized by play path (callers found in the asm: `bl` sites and process / vtable tables).

| path | TUs | what |
|---|---|---|
| battle scene construction (fn_800D38BC -> fn_800E8504 -> fn_800C91EC) | text_800C7F10 | `volatile Val32` stack copies: C++ has no copy assignment for volatile structs (macro `FE9_VOL_VAL32`, empty on the host) |
| battle (E_BattleSubProc, battle unit setup fn_800D35A4 / fn_800D52F8 / fn_800DAB50) | text_801C7598 | `GXSetCopyClear` colour by address (the GX shim takes either) |
| battle (fn_801C4564 / 4584) | text_801C45A4 | volatile `Position` copies (`FE9_VOL_POS`) |
| battle footprints (E_FootProc) | text_801C60E8 | the pool at process +0x44 is built in the console layout (u32 data / table / cur, 32-bit table entries) that fn_801C6234 / fn_801C6044 read |
| battle (E_OnBtSeq) | text_80097970 | one element type for `lbl_80330EAC` in the TU |
| battle animation / effects (r801101D0, called from the scene constructor) | fn_80113030.cpp, fn_8011A184.cpp, fn_801181D0, drafts fn_80110228, fn_80114124, fn_80114AF0, fn_80115C0C, fn_80116FE8, fn_8011AE6C | prototypes from the definitions for `M2C_UNK f();` calls; drafts' leftover register arguments (r4 / r6 before a float) kept out of the way; `fn_801134EC` (C++, returns `String` by value: x8) called MWCC style through a shim; no address of a temporary `String`; `Max` template in `extern "C++"` |
| enemy AI | text_800F5B14 | `fn_800F8328(unit, u64 mask)`: PPC passes the u64 in r5:r6 (r4 skipped), the definition takes (unit, unused, hi, lo) |
| sort used by the battle/event code (fn_800DFC2C) | text_800E01EC | host version of the stable sort by fn_800DF6B0 (insertion sort, same order); the MSL temporary-buffer iterators keep a stack address in a 32-bit word |
| map weather (E_MapSandStorm) | text_8012497C | GQR writes / `psq_l` through `fe9/gekko.h` |
| scene viewer (E_SceViewer) | text_8012C21C | 32-bit slots (+0x3C table, +0x44 / +0x48, lbl_80367A88) |
| menu name formatting (lbl_8029115C / lbl_80291180 vtables) | text_80130A40 | one element type for `lbl_80275AC0` |
| events | text_800DE73C (K&R implicit int), text_801E4540 (struct defined in a parameter list) | |
| sound list (r80143784 drafts) | fn_80143784, fn_80144F78, fn_801490C8 | typed GameCube-vtable calls (`fe9_anyfn`), pointer comparisons of one type |
| misc | text_8022BFE8 (size_t), fn_800B7938, fn_800BA9BC, fn_8014ADF0, fn_8014B314, fn_8022B4AC, drafts fn_80142ED0, fn_801CEC68, fn_801D28A8, fn_801D3D3C, fn_80201778 | prototypes from the definitions |

## Patterns for host_tu.py (not changed here)

1. **Definitions in `.cpp` files are not in `defs.tsv`** (`def_index()` scans `src/**/*.c`
   only): 114 of 715 `extern "C"` definitions are missing (fn_80113298, fn_801134EC,
   fn_801455B8, fn_80147FA8, fn_80148980, fn_8013FF00, fn_800E77A0, ...), plus plain C++
   definitions like `fn_80006160` / `fn_80006220` in gamemain.cpp. `unproto` then cannot
   supply a prototype for `M2C_UNK f();` calls with arguments ("no matching function for
   call"): that was the first error of 17 of the 36 failing TUs.
2. **volatile struct copies** (`volatile T x; x = y;` / `y = x;`, m2c stack temporaries): no
   implicit copy assignment in C++; 2 TUs (text_800C7F10, text_801C45A4). Generic fix: drop
   `volatile` from block-scope struct variables in host TUs.
3. **`.cpp` game files are wrapped in `extern "C"`**: templates fail ("templates must have C++
   linkage"); 1 file (fn_8011A184.cpp), wrapped in `extern "C++"` in the source.
4. **block-scope `extern T lbl_X[]` with different element types** in one TU (u8 / u16 /
   char): an error in C++; 2 TUs. A rewrite to the first declaration's type plus casts would
   cover it.
5. **draft calls with leftover register arguments** (m2c passes r4 / r6 that the callee does
   not take, e.g. `fn_800E77A0(obj, 0, 0x3C, lbl, f)` for (obj, s32, s32, f32)): unproto
   refuses on the count mismatch. These need a per-site look; on arm64 a pointer placeholder
   before the float keeps the float in s0.
6. **u64 arguments**: PPC aligns a u64 to an odd/even register pair (r5:r6 after one pointer);
   definitions written as (…, s32 unused, u32 hi, u32 lo) disagree with `u64` callers on the
   host. Found once (fn_800F8328); a scan of definitions with an `unused` int before two u32
   would find the rest.

## Next blocker seen (battle)

The pad script of P3_GAME round 12 (+ A presses after the enemy-phase talk) now gets through
the battle scene constructor past fn_800C8A9C and stops in fn_800E82D8 (+384, the `v5`
virtual call through the GameCube vtable, fe9_vcall_vt slot 0x1C): the call goes to window
address 0x800E81A0 (= fn_800E81A0 as a data address, SIGBUS) instead of the host function.
fn_800E81A0 is in `fe9_fn_table`; whether the slot word or the dispatch is wrong is open.

## Verification

* `ninja` (MWCC) -> `build/GFEE01/main.dol: OK` before each commit.
* `tools/port/host_build.sh`: 3,579 / 3,581 TUs, game stubs 0, link OK.
* Headless `FE9_AUDIO=null FE9_PAD_REPEAT=30` new game: title, chapter 1 opening, tutorial
  map, back to chapter 1, player phase (200 s, no crash).
* Battle script (P3_GAME round 12 + A presses): player phase, Ike Wait, enemy phase, Boyd's
  talk, battle data (`zdbx.cmp`), battle scene construction up to the blocker above.
* `FE9_AUDIO=wav:` 90 s from boot: title / menu music present (peaks 6k-28k after 15 s).

## Round 2 (2026-12-02, paused): generic host_tu rules

Committed on `port-stubs` (c4369b73, 960b49cf; the first also on `port` as f5a8de43):

* **def_index reads the .cpp game files** (extern "C" and plain C++ definitions of fn_ names,
  `.c` definitions win; C++ reference parameters reduce to `void *`).
* **fix_volatile_struct**: `volatile` dropped from block-scope struct variables when clang
  reports a missing copy assignment.
* **try_groups lookahead**: up to three rounds of every fixer after a group that adds up to 8
  errors (aliases of block-scope extern arrays with another element type now compile).
* **libm-double**: libm prototypes with f32 parameters / result (`f64 sin(f32);`) take double
  (20 declarations in 16 TUs; the host passed s0, libm reads d0).
* **int-slot**: `(T *)lbl_X` where every declaration of lbl_X in the TU is an integer becomes
  `(T *)fe9_i2p((u32)lbl_X)` (1,018 casts in 343 TUs). Battle-script run: rebased pointers at
  t = 160 s 8.64 M -> 7.55 M, same progress.

State: 3,579 / 3,581 TUs ok (the two intentional failures), game stubs 0; both commits are
on `port` (f5a8de43, 15d92113).

u64 register-pair scan (all declarations / definitions with 64-bit by-value parameters):
only fn_800F8328 disagreed (fixed in round 1); fn_8017A4CC / fn_8019F2D0 callers are
consistent.

### Next steps (not started in the tree)

1. **Register passthroughs** (`scratchpad/passthru.py`, uses build/port-host gen TUs, the asm
   split and defs.tsv): 78 call sites pass fewer arguments than the definition while the
   callee reads the missing register; origin at the console call: 47 caller's own incoming
   register, 38 result of the previous call (r3 / f1), 18 set right before the `bl`.
   About 55 are real and clear (e.g. fn_8007F7F8 -> fn_8007F410(arg0), fn_80108718 ->
   fn_800D7254(arg0..arg3), fn_80154A74 -> fn_8015C674(x, y, w, a, b, flags),
   fn_80169514 -> fn_8000A408(fn_8000BCA4(..)), fn_801A6FB4 -> fn_8001D580(fn_801A7FF4(..)),
   fn_800CD53C -> fn_801519C0(v3 result)). A prepared fix table (`scratchpad/ptfix.py`:
   per site a TARGET_PC call through `fn_X__pt(...) __asm__("_fn_X")` with the definition's
   prototype) was not applied yet. False positives to drop: struct-return callees (hidden
   r3), sites already fixed under TARGET_PC (fn_8014CAD4, fn_800CB90C), the scanner walking
   across `bctrl` or branches (fn_800A9B38, fn_801836D4, fn_800769EC, fn_800B870C), deeper
   chains (fn_80116F84 f1/f2), MusyX (fn_80245518).
2. **Non-game stubs** in the Aurora build (32): reachable in play are THP (`THPInit` is called;
   it returns 0, so the movies `Movie/opening.thp`, `chapter.thp`, `s01..s08.thp` are skipped:
   a THP decoder (JPEG baseline frames + ADPCM audio) is needed to play them) and the MSL
   `fprintf` stand-in fn_80232058 (String error paths; forward to host vfprintf). GBA, TRK,
   DVD low-level and the m2c skinning helpers are not reached. The headless build's 117 GX /
   35 MTX inert stubs are by design (Aurora provides them).
3. Battle blocker: fn_800E82D8 -> fn_800E81A0 (P3_GAME round 15: saved register clobbered in
   fn_800E81A0; map agent).

## Round 3 (2026-12-02): passthroughs, MSL fprintf, THP movies

* **Register passthroughs** (6f65cae9): 60 call sites from `passthru.py` (asm origin checked
  per site) call through `fn_X__pt(...) __asm__("_fn_X")` aliases with the definition's
  prototype under TARGET_PC. Left out: struct-return callees, sites fixed earlier,
  bctrl / branch artefacts of the scan, fn_80116F84 (f1/f2 from two levels up), MusyX.
  A/B check: the battle script reaches the same point with and without them (battle data
  `zdbx.cmp`, then a hang in the file cache wait fn_8005D474 <- fn_800C91EC <- fn_800E82D8:
  pre-existing, map agent).
* **fn_80232058** (MSL fprintf) -> port/dol-extra/msl_host.cpp (stderr via fe9_vformat).
* **THP movies play** (port/dol-extra/thp_host.cpp, port/tools/thp_test.cpp): own decoder
  behind THPInit / THPVideoDecode / THPAudioDecode (baseline JPEG 4:2:0 without byte stuffing,
  GX I8 tile output like the SDK; DSP-ADPCM audio). Game side (TARGET_PC): the player
  (fn_800A4CD8 open, fn_800A46F4 / fn_800A4878 frame reads) turns the big-endian THP header,
  component info and frame header words into host order after each read; fn_800A5334 builds
  the YUV->RGB TEV constants (GXColorS10 {-90, 0, -114, 135}, K colours) from the host-order
  .sdata2 words (a word copy reversed the bytes: green / red frames). Verified in the Aurora
  build: the opening movie plays after the title idles (screenshots: misty forest, Ike in the
  field) with its sound (WAV envelope correlates with the decoded opening.thp audio, r = 0.66;
  movie start t = 35 s). New Game also plays the prologue movie (~95 s, START skips).
  `FE9_MOVIES=0` keeps the old behaviour (THPInit fails, movies skipped) for pad scripts timed
  without them; the standard headless runs use it.
  Open: the movie frame is 608x448 at the top-left of the 640x480 output (the game renders
  into a 608x448 EFB region; VI centring is the GX/VI layer's).

## Round 4 (2026-12-02): audit of the linked m2c drafts against the asm

523 game functions link their m2c draft (`tsv-file-draft`). `tools/port/draftdiff.py OUTDIR`
compares each draft **as compiled by MWCC** (the build's NonMatching objects; wip drafts are
compiled into OUTDIR with the game flags) with the original asm by feature multisets: call
targets, non-stack loads / stores (width + offset), compare immediates (signed / unsigned), `li`
immediates, symbol references. A second pass (scratchpad `draftaudit.py`, not committed) checked
the draft C text directly: calls present, field widths of `M2C_FIELD` / `*(T *)(p + off)`
against the asm access widths, literal call arguments by position, compare constants.

Result for the play paths (unit stats / level-up caps fn_8003712C & co., items fn_800951D0 /
fn_8009542C / fn_80096418, battle-side fn_801A3F14 / fn_801A64F8 / fn_801A8F80 / fn_801AF6BC,
AI fn_800F2174 ... fn_800FD774, map fn_80041514 / fn_80045604): feature differences are 0-0.17
of the original's features and the remaining ones were checked by hand: addressing-mode
differences (base + 0xC then +4 vs +0x10), switch lowering (`x < 3` vs `x <= 2`, jump tables),
byte-wise vs word copies, tail-merged stores, string literals instead of `lbl_ + off`,
signed / unsigned compares on small non-negative values. **No new semantic bug was found in this
pass**; the bugs of this kind found earlier (dropped register arguments, struct returns, u64
pairs) are covered by the passthrough fixes (round 3) and the map agent's per-site fixes.

Not covered by the tool (needs execution-level checks): wrong operand order inside an
expression, wrong branch sense with the same constant, arithmetic on the wrong field of equal
width. Remaining review backlog by draftdiff score (largest first, excluding fn_800D38BC /
fn_800D0C5C which run their TARGET_PC m2c bodies): fn_8006D54C / D66C (replaced by CPU
skinning), fn_80256974, fn_8006F020, fn_8026423C, fn_801DC454, fn_80261398, fn_800B47F0,
fn_8000CC88, fn_80072408, fn_80073E70, fn_80017840, fn_8014042C, fn_8024ADFC, fn_801E3CA8.

`tools/port/passthru.py` (round 3's scan) is committed too.

## Round 5 (2026-12-02): execution-level differential tests (tools/port/ppcdiff.py)

`tools/port/ppcdiff.py FN...` runs a function twice in a small PowerPC interpreter (Gekko
integer / FPU / paired-single subset, big-endian memory, stdlib Python only): **A** the original
code from main.dol, **B** the game C the port links for it (draft / equiv), compiled for ppc32
big-endian with Homebrew clang (`/opt/homebrew/opt/llvm@22`, `tools/port/ppc/ppc_compat.h`:
the MWCC view, TARGET_PC 0, host_tu's syntax fixes only). Calls from both go to the original
callees, so only the function under test differs. Memory: main.dol loaded (bss zeroed first),
every other page filled with bytes derived from (seed, page), the stack zeroed; arguments by
parameter type (heap pointers, small integers, floats). Compared: r3 / r4 / f1 by the definition's
return type and every byte written outside the stack. A mutation check (a changed divisor in
fn_80038A48) is caught.

Run on all 150 draft / equiv functions of 0x8003xxxx (unit stats, level-up caps, items), 0x8009
(items / inventory), 0x800F-0x8010 (AI), 0x801A (battle side), 30-40 seeds each: 135 ran, 108
identical on every seed. The rest are explained, no real mismatch on the combat / level-up /
item paths:

* noise: C++ virtual calls (clang's Itanium vtable offsets vs MWCC's +8 header: fn_801ADFCC),
  uninitialized locals returned on some paths (fn_8009542C `result`, the original returns the
  caller's r31), stack addresses stored by callees, timeouts on random linked lists (both),
  functions that only run on garbage (fn_8003FED8 & co.: all seeds skipped).
* fn_80101530 / fn_80101960 (AI): `int` functions that fall off the end in a C++ TU; clang ppc
  treats that as unreachable. Apple clang arm64 returns normally there (checked), so the host
  is not affected.
* open for review: fn_800F18A4 (map: terrain-aligned objects, float matrix stores differ),
  fn_8009D95C (2D draw, three bytes per 0x2C record), fn_800F3860 / fn_800FDF38 / fn_800900F4
  / fn_801AB8A8 / fn_8009A970 (1-3 seeds of 30).
* not compiled for B: text_800F5B14 (the MWCC view has two declarations of fn_800F8328 that
  conflict in C++), text_8010C504 / 8010CACC / 8010D384 / 8010EF74 (a TARGET_PC-only type
  leaks into the MWCC view: `uint32_t`).

The combat formulas and the level-up roll themselves (fn_80034BA8 & co.) are `exact` (MWCC
matches the C), so they need no draft check; the drafts that feed them (stat caps fn_8003712C,
fn_80038A48 / F28 / 9408, fn_8003A778 / AA40 / AFA0, items fn_800951D0 / fn_80096418) agree on
every seed.

## Round 6 (2026-12-02): ppcdiff game-wide

All 1,017 draft / equiv functions: 1,001 tested (958 ran, 43 could not be compiled / linked for the
PPC side), 30-40 seeds each, instruction limit 0.3-1 M. **651 identical on every seed that ran**,
213 only skipped seeds (both sides time out on random linked lists or run on garbage), 94 with
differences, triaged by hand (call sequences with `ppccalls` / `ppcwho`, scratchpad):

**Real bugs fixed (TARGET_PC only, main.dol: OK):**
* fn_800F18A4 (four terrain-aligned map objects, lbl_8032AC58): x / y were read through the
  per-object pointer (+4 per object) instead of the block start; only the height steps.
* fn_800AB75C (list cursor, lbl_80312ACC grid): the upward search for an occupied row did not
  stop below row 0 (ran into the previous column's rows when the column was empty).

**Harness fixes found on the way** (they caused most early "differences"): the DOL's bss range
covers .sdata / .sdata2 (it zeroed the float constants), sprintf & co. must run (stubbed they left
stack buffers uninitialized), the stack is zeroed and callee frames are cleared on each call
(A and B call from different depths), float returns compare with 1e-5 relative tolerance,
clang's 64-bit division helpers (`__divdi3` & co.) run as Python stand-ins, the host_tu fix loop
sees the MWCC view (TARGET_PC 0) and the slot rewrites' `uint32_t`.

**Remaining differences, classified as noise** (no change): C++ virtual calls (clang's Itanium
vtable offsets vs MWCC's: most of the 0x8013-0x801E UI classes, fn_800EBACC / EBD78 save stream,
fn_801ADFCC); uninitialized locals / results the original also leaves undefined (fn_8009542C,
fn_801E4A60 default branch, fn_8005CF6C `int` without a value); null-pointer paths clang folds
(fn_8002EB54); NaN payload bits (fn_80052FB0); fn_80080698 (status page 2 grid: the original
reads 8 entries of two 4-entry stack copies; the graphics agent's host fix covers it);
A slower than B at the instruction limit (fn_800FDF38 / fn_800F3860: identical with a 3 M
limit). The MusyX DSP drafts fn_8026xxxx are replaced on the host (reverb / chorus in C).

**The 43 not tested in round 6** (round 7, 2026-12-03, after the fix_stack_args race, the host
view fallback ppc_compat_pc.h for TARGET_PC-only C++ fixes, the `BSearch` -> fn_802612A0 alias and
zero stand-ins for fe9_* helpers): 36 now run. 20 identical on every seed that ran, 10 only skipped
seeds, 6 with differences:
* fn_801429E0: **real bug fixed** (TARGET_PC): the item count at `arg0 + n * 0xC + 0x90` is a
  word (`lwzx` + `extsh.`), the draft read its first byte (always 0 for counts < 0x1000000, so
  the list cursor reset every frame). The remaining differences (17/100) are seeds whose null
  `arg0` sends the virtual call at vtable +0x30 into random code.
* fn_8013F3D0 / fn_8013F54C (4/30): only a 2-byte store through a near-null pointer inside the
  DOL callees; the draft's call arguments were checked against the asm (f1-f8, r3-r5). Noise.
* fn_8011AE6C (10/30): the s16 at +0x5C from a random distance (A saturates to 0x7fffffff via
  fctiwz, B gets a finite value); the first half (fn_80023430 with f1 = +0x34, f2 = +0x38) was
  checked against the asm. Not resolved, low priority (map cursor height).
* fn_80124E58 (6/30), fn_800E01EC (14/30): GQR stand-in / undefined `int` return in the host view.

Still not run (7): fn_8006D54C / fn_8006D66C (m2c helper; replaced on the host by CPU skinning),
fn_8002DA30 (abstract class in the host view), fn_8000E7FC (`vsnprintf`), fn_801D8E80
(`__floatdisf`), fn_800B412C (OSCreateThread prototype), fn_80110128 (not in its object).

## Round 8 (2026-12-03): base-load stalls and crashes under load

`tools/port/regress.sh --only '^save_' --repeat 4 -j 16` (16 base loads of Enzo's save at once)
reproduced the flaky failures reliably: 3 SIGBUS (fn_80011D20 / fn_80018B24 / fn_800B26B0, garbage
pointers) and 6 stalls at VIFlush ~4032 out of 16. `sample` / `lldb -p` on a stalled process: the
main thread waits in fn_8005D474 for a file-cache entry's done flag (0x2000), the cache thread
fn_8005BE48 sleeps with an empty ring. A dump of the cache table (0x802F04E0, 0x400 x 0x7C) showed
exactly 64 entries (unit packs and faces) read (cbstate 0) but never processed, and the ring
indices equal: 64 pushes into the 64-slot ring wrapped it to "empty". Fixed (all host side or
TARGET_PC):

* **DVD completions one per delivery** (port/dol-extra/dvd_dol.cpp): the pacing thread posted
  completions on a wall-clock schedule; while the running thread did not poll (host load) they
  piled up and one interrupt delivery ran them all before the cache thread (priority 16, same as
  the main thread) got the CPU. Like the drive, the next transfer now starts only after the
  previous completion has been delivered.
* **Lost wakeup in the cache thread** (fn_8005BE48, and the same pattern in the decompression
  thread fn_80006388): test of the ring and OSSleepThread ran with interrupts on; a completion
  delivered in between (poll point or preemption) woke nobody. Test and sleep now run with
  interrupts disabled (the SDK pattern). The console has the same few-instruction window.
* **DVDCancel** (dvd_dol.cpp): the file cache's Release cancels an in-flight prefetch, frees the
  buffer and clears the entry; the host DVDCancel only set the state, and the paced completion
  later ran the success callback, queueing the cleared / reused entry. It now takes the request
  out and calls the callback with DVD_RESULT_CANCELED (-3), as DVDCancelAsync does for a waiting
  or busy block (fn_8005E070 then only closes the file).

After these: no stalls in 60+ loaded base loads. **Still open**: a crash in FindSeq
(fn_800B26B0, sound sequence list lbl_80317338+0xEC) in about 1 of 10 heavily loaded base
loads, always the same bad pointer 0xe4010804/6, and rarer the event script VM fn_80011D20
(the original report's other crash; probably the same family). Instrumented runs (heap alloc/free logging in
fn_800C5A48 / fn_800C53B0, a list check after every cache item): the list head (a MemAlloc
node at 0x80509360) has `next` = 0x80b400c0, which no MemAlloc block covers; it is the base of
the decompressed `ymu/lord2/pack.cmp` (0x80b3d920) + 0x27A0, i.e. a sub-file pointer as the pack
registration (fn_8005D9A8) makes them, and the list breaks right when lord2's pack is
decompressed again at the base reload. Who stores the pack pointer into the node is not found
yet (the only writer of the list in the C is the slib loader in text_800B2928).

fn_8011AE6C (round 7 item): the s16 at +0x5C is `fctiwz` + `sth`; the draft's direct
`(s16) float` cast is undefined out of range and clang folded the clamp against 0x30 on it. Now
`(s16) (s32)` under TARGET_PC: ppcdiff 10/30 -> 5/100 differences, the rest NaN payloads.

Merged with port 514ffc5c (graphics agent: at most one DVD completion per game-thread yield /
blocking wait); both gates are kept (delivered + yielded). 24 loaded base loads after the merge:
no crash, no stall (before it: 3 crashes in 24, FindSeq / fn_80011D20). The FindSeq pointer into
lord2's pack is thus most likely the same ring-overrun family (a stale ring item processed for a
reused entry), not separately fixed.

## Round 9 (2026-12-03): the FindSeq / get_4F128_resource boot-load crash (heap shrink)

A short stress test (boot -> chapter base -> quit, 24 runs per batch at -j 16, chapter saves made by
regress.py) crashed in about 1 of 96 runs on port after the texture-memo revert (7 of 96 with the
memo): SIGBUS at 0xe4010806 in FindSeq (fn_800B26B0, sound sequence list) or at 0x3f800000 in
get_4F128_resource (fn_8004EB14).

Instrumented runs (sound-list nodes tracked from the slib loader text_800B2928; every heap
alloc / free / fn_800C4664 checked against them; the thread of every allocation made while a
heap is extended): the sound re-init (fn_80146F0C / fn_8014702C) extends the main heap
(0x80488540) by "15 MB minus the largest free block" (fn_800C4664(+X)), builds MusyX's data,
and shrinks it by the same amount (fn_800C4664(-X)), assuming the tail is still free. The file
cache thread (fn_8005BE48: decompression buffers fn_8005DE84 -> fn_800C4604) and the main thread
allocate from that heap inside the window (30-40 such allocations per 24 runs). When a block
stays in the temporary tail, the shrink leaves the heap describing memory past its new end;
the heaps placed after it (Heap_GetFreeStart) then overlap live blocks: a unit pack decompressed
over the sound list, or over unit data. On the console the drive is slow enough that the cache
thread has nothing to do in that window.

Fix (TARGET_PC, fn_800C4664 in text_800C44F4.c): a shrink gives back only the free tail (the
last free node, when it ends at the heap end, minus 0x40); a block in the tail stays inside the
heap and the next heaps start after it ("fe9: heap ... shrinks by X of Y" when that happens).
A first try that made other threads' allocations wait for the window deadlocked the boot (the
extending thread depends on them). Result: 0 crashes in 192 runs, the partial shrink taken in 8
of them (each one a run that could have crashed), no stall.

## Round 10 (2026-12-03): monkey testing (tools/port/monkey.py, docs/port/MONKEY.md)

48 runs x 5 min of weighted-random pad input per campaign (-j 12), starts: new game, Enzo's base,
the late save's base / map, chapter saves C05 / C12 / C19 / C26 / C26 map / C28. Crash / stall
signatures are deduplicated and ranked in build/monkey/summary.txt.

| campaign | crashing runs | top signatures |
|---|---|---|
| 1 (port 1c9a274f) | 27 / 48 | fn_8013BA08+1200 (10), fn_80144B60+2104 (9), fn_8000CAF0+36 (2), vsnprintf in fn_8001019C (1), fn_801E85A4 / fn_801E8D34 / fn_801EA248 (3), fn_800616A0 (1), stub via cmpHost in fn_80144B60 (1) |
| 2 (fn_8013BA08, varargs) | 19 / 48 | fn_80144B60+1848 (9), fn_80193C3C+864 (2), heap (fn_800C55B0, DLExtract_C55, fn_800616A0) (3), fn_80006388 null callback (1), fn_80151D50 (1), fn_801E85A4 / 8D34 / EA248 (3) |
| 3 (fn_80144B60 rewrite) | 21 / 48 | fn_8013FE0C+744 (6, new: reachable now that window destructors work), STALL (6, base_late / chap12), stub_inert (3: a broken edit of text_80198CA4, reverted), fn_80174B10+1120 (2), fn_80151D50+928, fn_801EA248, fn_801E85A4 |
| 4 (all below) | 18 / 48 | fn_80142ED0+2908 <- fn_8013FE0C (5), fn_8013FE0C+744 (3), stub via cmpHost (2), fn_80174B10+1120 (2), fn_8000CAF0+36, fn_801E85A4+184, fn_80151D50+928; STALLs: fn_80143784 < fn_80174CF4 (main loop), MusyX in ARQ / aux fx (audio, 2) |

Fixed (TARGET_PC only; main.dol: OK):
* fn_8013BA08, fn_80193C3C, fn_801C1824, fn_80144D84 (list erase): MWCC passes the iterator
  structs by reference and every caller passes pointers; the by-value definitions read a stack
  address as the first node (fn_80136F2C had been fixed the same way before).
* fn_80144B60 (MSL list sort, comparator inlined): collect / sort / relink with 32-bit links
  (the draft mixed 4- and 8-byte link accesses).
* host_tu pass `varargs` (tools/port/varargs.py): declarations of variadic functions get the
  definition's number of named parameters (arm64 passes variadic arguments on the stack).
* fn_801E85A4 / fn_801E8D34: the window object arrives as an s32 (upper half garbage): widened.
* fn_80151D50: a task without its sub-object (+0x30) no longer writes the callbacks to address 0
  (harmless low-memory writes on the console).
* fn_800065B0: decompression requests are queued with interrupts off (two producers preempted
  between index read and bump left an empty slot; fn_80006388 called its NULL callback).

Open (next steps):
* fn_8013FE0C+744 / fn_80142ED0+2908 (window draw list: 8 of 48 in campaign 4, null node at window 0x10): a child window freed while its
  parent's child list still links it; appeared once the window destructors stopped crashing.
* STALLs on base_late / chap12 (main-thread stack now in the signature, monkey.py).
* fn_80174B10+1120, fn_801EA248+1472 (an 8-byte read of a 32-bit slot), fn_8000CAF0+36 (the
  process free stack lbl_80367148 is declared as a host pointer for a 4-byte global: gen_data
  layout, map agent), fn_80193C3C+864 (re-check after the by-reference fix).
* Battle animations on / off are not varied yet (MONKEY.md).

## Round 11 (2026-12-03/04): monkey round 3

| campaign | crashing runs | top signatures |
|---|---|---|
| 5 (port merged, anim toggling) | 25 / 48 | fn_80006388+148 (4, prelude: NULL decompression buffer), fn_80142ED0+2908 (4), fn_8013FE0C+744 (4), fn_801E8D34+452 (2), fn_8000CAF0+36 (2), STALLs (6: fn_80143784 and "audio") |
| 6 (a5d56c19, fixes below) | 15 / 48 | fn_8000CAF0+36 (7, map agent), fn_8013FF00+464 <- fn_801927DC (3) / fn_8017369C (1), fn_801E85A4+184 (2, map starts), stub via cmpHost (1), fn_8005A79C+88 <- fn_8002FC64 (1); no STALL, no heap or window-draw crash |

Root causes (TARGET_PC only; main.dol: OK). The "window draw list freed child" was none:
* MWCC pointer-to-member constants: the drafts' PTMF macros (fn_80142ED0, fn_80142C00,
  fn_801D2118, fn_80140830, fn_8014042C) read the 32-bit vptr and vtable slots as 8-byte words
  (the refcount became the vptr's upper half: 0x1802921c8), and clang member pointers
  (`(o->*pm)(..)`) were used on the raw 12-byte constants (fn_80142934, fn_801356D0, fn_8013577C
  x2, fn_80139E88: a jump to 0x2400000000000000) or got 12 of their 16 bytes (fn_801BADB0).
  New port/include/fe9/ptmf.h: fe9_ptmf_fn / fe9_ptmf_call / fe9_ptmf_store decode a constant
  in host order, big-endian (gen_data without an access hint) or gen_data's host form {fn, adj}.
* host_tu vconv: classes with dummy inline virtual bodies (`virtual void v1() {}`,
  `{ return 0; }`) were left native; clang devirtualized `self->sub1.v1()` to the empty body, so
  fn_8017992C's sub-panels never loaded their texture (fn_8017D9D8 read NULL+8). Converted like
  declarations now (5 TUs).
* host_tu pass `retthis` (tools/port/retthis.py): MWCC constructors return `this` in r3 and the
  callers use it; their `void` C definitions returned garbage (fn_80174998: the trade panel's
  help object was the vtable address, fn_80174B10+1120). The set comes from the asm (every blr
  returns the incoming r3: 861 functions); each `void` definition of one gets a wrapper that
  leaves x0 = arg0 (275 TUs). fn_80134280 returns fn_80019E04's result (tail call).
* fn_80143784 (wip draft): `var + 0x94` / `var += 3` on an `s8 **` (byte offsets meant): the
  circular list never met its sentinel. This was every STALL (the "MusyX ARQ / aux fx" ones
  were the audio interrupts sampled on top of the spinning main thread).
* Heap: fn_800C4664's temporary extension (sound re-init on its loader thread, system.cmp)
  -- other threads (the main loop: MemAlloc from fn_8006DA98) took best-fit blocks in the
  temporary tail; the partial shrink then left the heaps after it short (fn_80006388 wrote into
  a NULL decompression buffer). fn_800C5A48 (fe9_heap_best): while the window is open, an
  allocation by another thread only counts the part of a free block below the original end.
* os_min.cpp emulateHw: null-page emulation (RD 2585fb0e): loads from [4, 0x10000), raw or
  window-relative, read 0, stores are dropped, reported once per site ("fe9: null-page ...");
  FE9_NO_NULLPAGE=1 turns it off.
* monkey.py: animations toggled on map starts (odd seeds), STALL signatures skip interrupt
  subtrees, sample.txt kept, `--repro` takes several runs.

Open after campaign 6:
* fn_8013FF00+464 (4): the window child-list walk meets a node pointer with garbage upper bits
  (0x190127880a93464): the parent comes from fn_801927DC+4364 (unit item panel, list at
  self+0x38) / fn_8017369C; an 8-byte store into that list's slots is the suspect.
* fn_801E85A4+184 (map starts, 0x1802a6dbc: again a 32-bit word with the next word as the
  upper half), fn_8005A79C+88 <- fn_8002FC64, stub via cmpHost.
* Class worth a scan: pointer arithmetic on `T **` in m2c drafts (`p += 3` meaning 12 bytes,
  fn_80143784); needs a clang-AST check of the host TUs, a regex scan is too noisy.

## Round 12 (2026-12-04): monkey round 4 (pointer strides)

* tools/port/ptrstride.py: clang AST scan of every host TU (`-Xclang -ast-dump`) for pointer
  arithmetic on `T **` (`+`, `-`, `+=`, `-=`, `++`, `--`) and subscripts of an lvalue `T **`
  (not array decay): 9 + 51 hits. Real ones fixed:
  * text_801C45A4 (9x `*(u8 ***)(list + 8) += 1`): an 8-byte read-modify-write of a 32-bit
    free-stack pointer stepping 8 instead of 4 -> `*(u32 *)(list + 8) += 4` (TARGET_PC).
  * `((void **)p)[i]` list splices (text_80181DF0, text_801E4540, text_801EA514, text_801F196C):
    the `next` word landed in `value`. New host_tu pass `ptrsub` (tools/port/ptrsub.py):
    `((T **)p)[i]` -> `((pp32<T>)(T **)(void *)p)[i]`, compile-checked (19 sites). This was
    fn_8013FF00+464 (window child list with a garbage node) and fn_8000CAF0+36 (a process
    created with a function address as parent: same corrupted list) in the repros.
  * `*(void *volatile *)&p->x` on a wstruct 32-bit slot (fn_801E8920, called by fn_801E85A4):
    an 8-byte read -> `((void *)(p->x))` (ptrsub, compile-checked).
  * The scan also lists `*p` reads / writes of a `T **` lvalue through a `T ***` (6):
    text_800FC2C4 stored a pointer into the AI's 32-bit cursor slot (ai+0x218) with 8 bytes
    (fixed); fn_801D2FE4 (wip) read its by-reference iterator (a caller's s32) as 8 bytes and
    linked the node with 8-byte stores (fe9_c32 abort <- fn_801D2C30: rewritten with 32-bit
    links). fn_8013BAD4 / fn_801FB2EC / fn_8006555C get host pointer variables and stay.
  The remaining hits are host arrays (`arg2[i]` collectors over a caller's local array,
  lbl_80367B00 widened by gen_data, GetTbl) and stay.
* Campaign 7 (seed 7000, 1fca7817): 17 / 48. fn_8013FF00+464 (5) was a second cause:
  fn_8013FC68 / fn_80144E34 (list erase, C++) read their by-reference iterator as an 8-byte
  `Node *` (the C++ Iter keeps a host pointer: wstruct skips classes with constructors) while
  the callers pass 4-byte iterators; now 32-bit reads / writes. fn_80006388+148 (5) is back
  under the campaign's load: the partial shrink again (same amount every time); fn_800C4664
  now prints the blocks left in the tail with the thread and callers that allocated them
  (fe9_heap_tail_note in fn_800C5A48 / fn_800C55B0) for the next campaign. Also open:
  fn_8000CAF0+36 (3), fn_801D28A8+236 (NULL event-flag name, 2), fn_8019914C <- fn_80113A24
  (2, map, animations toggled).
* Campaign 8 (seed 8000, e3056a42): 10 / 48. fn_8000CAF0+36 (7), fn_8019914C+1144 <-
  fn_80113A24+952 (2, chap*_map), fn_80006388+148 (1, prelude). No fn_8013FF00 any more.
  * The partial shrink of that run printed no allocated block in the tail: the tail was free,
    but fn_800C4664 resized the free list's *last* node, which need not be the node at the heap's
    end. 06d92a8c (port acb5a705) extends / shrinks the free node that ends at the heap's end.
    Not yet confirmed by a campaign.

### State at pause (2026-12-08)

Everything is committed on port-stubs (06d92a8c) and cherry-picked onto port (up to acb5a705);
main.dol: OK on that tree. No processes of mine are running.

Next steps:
1. fn_8000CAF0+36 (top signature, 7 / 48). Reproduces 3 of 4 times with
   `tools/port/monkey.py --repro 8001 base_enzo 8018 chap19 8020 chap26_map 8023 chap28 -j 4`
   (5 min, build/monkey_repro). fn_8000C540 pops a process from the free stack lbl_80367148
   (256 entries at lbl_802AD6D8) and gets garbage (0xb9400128 / 0x5299e028, which look like
   arm64 instruction words), so a bad value was pushed or the stack ran past its end. It comes
   two ways: fn_8019BE54 (process script) and fn_80143F64 <- fn_8014402C <- fn_80142934 (window
   cursor). Next: a check in fn_8000C52C / fn_8000C540 / fn_8000C60C (TARGET_PC) that reports the
   pushed value and the stack depth when the value is not a process-table entry
   (lbl_802A66D8 + k*0x70).
2. fn_80006388+148 (heap): confirm 06d92a8c with a campaign. On any further partial shrink,
   the new report lists the free nodes and the allocated blocks in the tail with their callers.
3. fn_801D28A8+236: fn_800BDD08 is given a NULL event-flag name (a read at address 0, which the
   null-page emulation does not cover).
4. fn_8019914C+1144 <- fn_80113A24+952: map starts with animations toggled.
5. Class follow-up: C++ structs that wstruct skips (constructors / methods) but that hold
   pointers to game memory (Iter in fn_8013FC68 / fn_80144E34): a scan for such structs
   accessed through `T *` parameters of extern "C" functions.
Campaigns: use -j 6 or lower when other agents are building (MWCC/wibo hung in state U at load ~20).

## Round 13 (2026-12-08): matching round 19 merged into the port

Source: main's Round 16-19 work as published (`public-main` = GitHub main 9f981efc, PRs #1 and
#2; independent history, so applied as the tree diff 60a68841..public-main with `git apply -3`).
57 files: 24 functions newly exact (19 of them were m2c / hand drafts the port ran), 8 more
linked units, `fn_8006D54C` / `fn_8006D66C` / `fn_80261398` / `fn_8026423C` as byte-exact
hand-written asm (PR #1), OSExec, EQUIVALENT.tsv. MWCC: `build/GFEE01/main.dol: OK`.

TARGET_PC fixes of the replaced drafts (11 files), checked one by one against the exact C and
its host TU (`build/port-host/tu/gen/...`):

| function | port fix in the draft | now |
|---|---|---|
| fn_8013D2E0 (menu cursor) | `FE9_VPD`: vptr read as a 32-bit word | dropped: exact C++ classes, host_tu vconv dispatches through `fe9_vt` (32-bit slots) |
| fn_8013D85C (menu item draw, the Manage crash) | whole TARGET_PC copy: 32-bit vptr reads, r3-r5 passed to v4C | dropped: vconv; the exact C passes `(arg1, arg2)` to v4C itself |
| fn_8013DAD8 | same as D85C | dropped (same reasons) |
| fn_8013EBD8 | `this` passed to the +0x14 virtual | dropped: a C++ member call passes `this` |
| fn_801429E0 | item count as a word (lwzx), not a byte | dropped: the exact C reads `s32` |
| fn_80148A28, fn_80148D54, fn_801490C8, fn_8014953C (sound objects, battle) | `fe9_vfn_` / `fe9_vfn_t_`: 32-bit vptrs at +8 / +0x18 and 32-bit slots | dropped: vconv puts `fe9_vt` at +8 (`VBase`) and +0x18 (`OpsObj`); fn_801490C8 now lives in fn_80148D54.cpp |
| fn_801FF50C | `fn_8013CD90(void *)` prototype | dropped: the exact unit has it |
| fn_801136EC (wip, unit position) | MWCC struct return through a hidden pointer, vtable +0x38 call | **kept** (ABI: still needed with the new C); the `#else` branch is main's new version |

New host forms for the asm (TARGET_PC only, the asm stays for MWCC):

* `fn_80261398` (text_80261344.c, and the draft copy in text_80256000.c): the asm is a
  paired-single cosine (x + pi/2, quadrant reduction by 2/pi, odd sine polynomial; constants
  at lbl_802831BC checked in main.dol) -> `cosf(x)`. The draft `x * lbl_802831BC[3]` (2.75e-6)
  was wrong: MusyX filter coefficients (`2 - cos(...)`) are now right.
* `fn_8026423C` (text_80263D30.c): the C model kept, conversions rounded to nearest (fctiw).
  port/dol-extra/musyx_fx.cpp `crossTalk` (its ReverbHI host version) compared with the asm:
  `a = x*end + y*start`, `b = x*start + y*end`; the extra `0.6 *` on b (from the MusyX reference)
  is not in PoR's kernel and is removed, rounding now to nearest.
* `fn_8006D54C` / `fn_8006D66C` (new unit fn_8006D54C.c): not built on the host (`#if
  !TARGET_PC`), as before; fn_8006D378's CPU skinning was compared with the asm: same layout
  (s16 triples via GQR6, position + direction per unit, D66C: position + 3 directions per
  `count >> 1`), one difference fixed: with a single D66C unit the asm takes its short path and
  transforms only the position and the first direction.

host_tu pass wdecl now also converts `extern "C" T *lbl_X;` (exact C++ units declare game
pointer variables that way): fn_80018B24.cpp (map camera, newly exact) read its camera
controller `lbl_803671C4` as an 8-byte pointer and every base / map load crashed at
fn_80018B24+0x50 (save_outfit, late_enemy, newgame_anim); also fn_801CD5CC.cpp's
`lbl_80367240`.

host_tu: 3579 ok / 2 fail (the two on purpose above). Note: host_tu / host_sources take the
fepor / fepor_new header groups from `build.ninja` of the worktree (else ../decomp): a
worktree with only the stub build.ninja that `configure.py` writes before the first `ninja`
gets no groups (text_80019208 then fails on an undeclared lbl_803671C0); run `ninja` first.

## Round 14 (2026-12-12): monkey campaign 9 (port 8418f224, rounds 22-34 merged)

Branch port-monkey9. Same setup as campaign 8 (48 runs, 5 min, -j 4); see MONKEY.md.

* Campaign 9 (seed 9000, 8418f224): 10 / 48. fn_8000CAF0+36 <- fn_8000CAA0 (6, via fn_80143F64
  <- fn_8014402C <- fn_80142934), fn_801D28A8+120 <- fn_801D2118+2072 (3), fn_8005A79C+88 <-
  fn_8002FC64 (1). fn_8019914C and fn_80006388 (campaign 8) did not come back.
* Fixes (all TARGET_PC or host-only; main.dol: OK after each):
  * 534bbbcf: `fn_80144000` is a vtable thunk that leaves r4 untouched before the bctrl to slot
    +0x20 (`fn_8014402C(panel, parent)`): the C called `v06()` without it, so x1 held a host code
    address, which went down as the parent process to fn_8000CAA0: the fn_8000CAF0+36 crash
    (garbage on the free stack lbl_80367148). Now `v06(s32)` gets the caller's second argument.
  * 534bbbcf: host_tu vconv passes reference parameters as `&name` (MWCC passes references as
    addresses; `DrawRow(s16, s16, Entry &)` of fn_801D2118 went out as the 12-byte struct in
    x3/x4: fn_801D28A8 read NULL). fn_8005A79C+88: fn_8005AABC's v5(..., Color) passed the
    Color by value (0xffd0d0d0 read as a pointer); 91dbd40f passes `&c` at that call site. (A
    generic `fe9_vabi` in vcall.h that sent every by-value class argument of a virtual call by
    address was taken back out to keep the change narrow: the other virtuals it changed, with
    String / Rect_8011CC38 (fn_8011CC38), Vec (fn_80114124 & co.) and EffectActorVec
    (text_8014E568, text_80151D50, text_8015BAA8) arguments, were not checked against their
    callees. Note: the regress references of decomp-stubs were stale (Dec 3); with the ones of
    decomp-port, save_status / save_outfit / newgame_enemy / late_enemy pass.)
  * 49ddb308: `fn_8012C3E8` (slot +0x10 thunk to +0x7C, fn_80071F5C reads r4) passes r4. Structs
    that host_tu's wstruct had skipped (they kept 8-byte links over game lists): fn_801D2A38 /
    fn_801D2AAC (`void *&operator*`), fn_801FA8B4 (list merge sort, `void **elem = &first->unit`),
    fn_800AD554 (EventBlessProc, `NULL` arm of a ternary).
  * 2326f319: 15 more r4 pass-through thunks from an asm scan (self-call thunks whose vtable
    target reads r4): slot 0x7C (fn_80071F5C) in fn_8006F2F0 / F514 / F7F0 / FC50, fn_800701FC,
    fn_80070678, fn_800A94C0; slot 0x80 (fn_8013CA68, fn_8013D18C, fn_80178C5C) in fn_8013CA2C,
    fn_8013D140, fn_8013E398, fn_8013E478, fn_80178D88, fn_801FF480, fn_802016EC; slot 0x20
    (fn_80139538) in fn_80139E5C. They call `fe9_vcall<void>(o, vptr, slot, r4)`.
  * 856c8555: fn_801D2B04 (`SIG11 fn_801D2B04+44 <- fn_801C0ADC`, new after 49ddb308, 3 / 3 in
    repros): fn_801D2A38 / fn_801D2AAC / fn_801D2B04 each define `struct Obj { ... Cur() }` with
    the same name; the inline `Obj::Cur()` has one mangled name (the return type is not part
    of it), the linker kept one copy, and fn_801D2B04 got the node's value where it wanted its
    address. Its types now get host-unique names (`#define Obj Obj_801D2B04`, TARGET_PC).
    A scan of all weak symbols of the game objects for copies with different code found only
    `Tween::Apply()` (fn_8014042C / fn_80140830: same source and struct layout, codegen only).
* Repro of the 10 crashing campaign-9 seeds after 534bbbcf: 0 / 10.
* Campaign 9b (seed 9100, 24 runs, 49ddb308): 2 / 24: the fn_801D2B04 crash above (fixed in
  856c8555; its repro and the 9006 / 9017 seeds are clean now) and `STALL fn_8013AD70 <
  fn_80191224` (1, chap19 seed 9106, reproduces at 246 s).

Open:
1. STALL fn_8013AD70 < fn_80191224 (`tools/port/monkey.py --repro 9106 chap19`): the sampler
   puts it in the first loop (find the node whose obj is arg1 in the list at +0x74), so the
   list is circular without its sentinel (corrupted links). Not yet traced to the writer.
2. Null-page loads to look at: fn_80093DA8+0xc <- fn_80175924 (the list compare callback at
   list +0x120; `arg1` is declared `s32`), fn_80144B60+0x3f8 / +0x570 <- fn_80143570.
3. Campaign 8's fn_8000CAF0 path through fn_8019BE54 (process script) did not show up; the
   fn_80144000 fix covers the window-cursor path only.
4. Virtual calls with by-value struct arguments (list above): MWCC passes the address of a
   copy; check each callee's host definition (pointer or value) and fix the side that differs.
5. Class follow-ups: the r4 pass-through scan covers self-call thunks only (a full scan of
   virtual calls with a register passthrough is noisy, ~240 candidates); other same-named C++
   structs with inline members in different TUs (an ODR check on the weak symbols is cheap).

## Round 15 (2026-12-12): STALL fn_8013AD70 < fn_80191224 (monkey 9b), campaign 9c

Branch port-stall1 (from port 94764641).

* Root cause of the stall (chap19 seed 9106, ~240 s): fn_80191224 declares its callee
  `void fn_8013AD70(s32, s32)` and passes the panel (`*(s32 *)(arg0 + 0x50)`) as an integer;
  the definition takes `void *`. On arm64 the panel arrived as the raw 32-bit address in x0.
  Its loads went through the fault rebase, but `end = &self->sentinel` stayed raw while the
  list's links decode to window pointers, so `node == end` never held: the walk of the list at
  +0x74 never ended. The list itself was intact (42 nodes, prev / next consistent; dumped by
  a host-side validator in the walk). Nobody wrote bad links.
* The pattern is general: 6,020 prototypes in the game TUs declare an integer parameter where
  the definition takes a pointer (m2c callers keep game pointers in s32). 9a1335ba adds the
  host_tu **parg** pass: such parameters get the type `fe9_parg` (fe9/endian.h), which
  converts game-memory values (MEM1, widened data, host allocations, the image alias) to the
  window pointer and leaves code addresses and other integers raw, as before. It is a
  one-pointer struct, so it is passed in the GPR exactly like the callee's pointer. File- and
  block-scope declarations; per declaration, bisection on compile errors (6,084 accepted, 28
  skipped); `HTU_NO_PARG=1` turns it off. C++-linkage declarations get forwarding stubs
  (`__Z..fe9_parg`) from host_link as before.
* 91046353: `fe9_a2p` zero-extends with a volatile `mov wN, wN`. Found by the seed re-runs
  (3 new SIGSEGV fn_80109F88 <- fn_80109180 at 0xA000_8xxx_xxxx): fn_800BA528 called
  `strncmp((char *)p, ..)` on the raw u32, the fault rebase's register sweep in library code
  turned the caller's saved register holding `p` into a window pointer, and clang reused that
  register as the 64-bit value: the window was added twice. (The sweep is older than this
  round; it can hit any 64-bit use of a 32-bit value that lives in a callee-saved register
  across a faulting libc call.)
* 9a1335ba also: fn_8012C3E8's `#if TARGET_PC` (49ddb308) had two function headers with an
  opening brace each; host_tu's brace tracking lost the TU's `extern "C" {` after it, and the
  19 functions that follow (fn_8012C414 .. fn_8012CA40) were linked as stubs. One brace after
  the `#endif` now. The link report shows no game stubs again.
* e22ce253 (campaign 9c): `fn_8019C1B0` calls the `+0x58` callback with no arguments; on the
  console r3 is still arg0, and the callbacks (fn_80026194, set by fn_8019C160 / fn_8019BE54)
  take it as their process. On the host x0 was the callback's own address, which fn_8019BE54
  handed to fn_8000CAA0 as the parent of a new process (SIGBUS fn_8000CAF0+36 <-
  fn_8000CAA0 <- fn_8019BE54, campaign 8's path, open item 3 of round 14). Found with a
  parent check in fn_8000CAF0 and a build with `-fno-optimize-sibling-calls` (the chain is
  three tail calls). Other zero-argument indirect calls in the host TUs: two audio DMA
  callbacks and the event VM's native call (argc 0), left as they are.
* Re-runs: seed 9106 clean (9a1335ba, e22ce253); the 12 crashing seeds of campaigns 9 / 9b
  (9001, 9005, 9006, 9016, 9017, 9025, 9035, 9038, 9041, 9043, 9106, 9111): 0 / 12 (8 on
  9a1335ba, the other 4 on 91046353 after the fe9_a2p fix).
* Campaign 9c (seed 9200, 24 runs, 91046353): 1 / 24 (the fn_8019C1B0 case above, 2 / 2 in
  repros before e22ce253, 0 / 1 after).
* Campaign 9d (seed 9300, 24 runs, e22ce253): 0 / 24 (all reached the random phase).
* main.dol: OK; host_tu 3569 / 0; regress 21 / 21.

Open (in addition to round 14's 2, 4, 5):
1. The rebase sweep in library code rewrites callee-saved registers of the game caller too;
   a 32-bit value kept there across a faulting libc call becomes a window pointer. fe9_a2p is
   safe against it; other 64-bit uses of such registers are not.
2. parg covers prototypes whose parameter list has no parentheses (function-pointer
   parameters are left out, e.g. fn_80026194's `fn_8019BE54(s32, void (*)(void))`), and
   unprototyped `f()` declarations.

## Round 16 (2026-12-13): MWCC struct ABI sweep (by-value struct arguments and results)

Branch port-abi1 (from port 5a846548). Open items: round 14 #4 (virtual calls with by-value
String / Rect / Vec / EffectActorVec arguments), round 15 #2 (parg and function-pointer
parameter lists, unprototyped `f()`), P3_GAME round 25 (block-scope by-value iterator
declarations host_tu could not shim).

New tool `tools/port/abiscan.py`: a clang AST scan (`-ast-dump` + `-fdump-record-layouts-complete`)
of every host TU. It lists each call whose callee type takes or returns a struct by value,
with the AArch64 class of each struct: `reg` (trivially copyable, up to 16 bytes, or an HFA:
passed in GPRs / FPRs, so it differs from MWCC's address of a copy) or `ind` (larger or
non-trivial: the address of a copy, the same as MWCC). Kinds: vconv dispatcher uses,
hand `fe9_vcall`, `fe9_ptmf_call`, `fe9_anyfn` (m2c vtable slots), raw function pointers, casts of
a function (`((void (*)(.., Tag))fn_X)(..)`), and direct calls. Calls inside inline functions the
TU never uses are skipped (not emitted). It also records every game definition (`fn_XXXXXXXX`)
with its parameter classes. `abiscan.py --check` compares direct calls with the definitions
(BAD), lists the indirect ones (IND), the definitions with register-passed struct parameters or
struct results (DEF), and the zero-argument calls of functions that have parameters (ZARG).
About 25 min at -j 4 (~0.4 s per TU).

Results (all host TUs):

* Indirect calls with struct arguments or results: 4 sites, all in fn_8011CC38 (no fnptr,
  ptmf, fe9_anyfn or native-virtual call with a struct argument exists anywhere else).
  - `DrawHighlight(Rect_8011CC38, ..)` (slot 0x24, 2 sites): Rect is 16 bytes, trivially
    copyable, so clang passed it in x1 / x2. The vtable lbl_8028FDD0 (fn_8011CC38 at 0x14)
    gives the callee fn_800E2A00, which takes `void *`. **Fixed** by the vcall.h rule below.
  - `DrawText(.., String, ..)` (slot 0x20, 2 sites): String is non-trivial, so it goes
    indirect (a pointer to a copy), and fn_800E2B10 takes `void *`. **Already OK**.
  - The Vec / EffectActorVec virtuals of the open list: fn_80114124's `MoveTo(Vec ..)` is
    already a hand `fe9_vcall` with `const Vec *`. The `Move(EffectActorVec, s32)` of
    text_8014E568 / text_80151D50 / text_8015BAA8 has no call site in the host build. fn_80151D50's
    Vec arguments were fixed in P3_GAME round 25. fn_80114124's siblings (fn_80114AF0,
    fn_80115C0C, fn_80116FE8, fn_8011AE6C) have no virtual call with a struct argument left.
* Definitions (callee side): no game function that a vtable, a member pointer or a function
  pointer word reaches takes a register-passed struct by value. Struct results:
  - **fn_80142018** (`Sz (const R *)`, member pointer constant lbl_802922E4, called by
    fn_80140830 as (result, this), C callers declare `void (Vec2s *out, s16 *)`): clang
    returned the non-trivial Sz through x8 and read `r` from the slot. **Fixed**: on the host it
    takes the result slot first.
  - fn_800378CC (5-byte result: every caller declares it by value), fn_800DAA60 / fn_800DAAF0
    (String result: every caller declares it by value) and fn_80008C24 (GXColorP arguments:
    its only caller is in its own TU, by value): **already OK** (clang on both sides).
  - **fn_801FB220** (list erase, `Iter_801FB220 start, end` by value; both copies,
    text_801FB220.c and the region file text_801F196C.c): the only linked caller
    (fn_801F8A80) passes pointers, and the callee took the low 32 bits of the stack addresses
    as nodes. **Fixed**: `#if TARGET_PC` pointer parameters (FE9_ITER_PARAM).
  - fn_801EA248 has two definitions: text_801E9E30's (`const u8 *`) and text_801E4540's
    (`struct Key` by value). The linked one is text_801E9E30's, and its three linked call
    sites pass pointers. text_801E4540's copy (by value, with 2 by-value recursive calls) is not
    linked. **Not resolvable** without merging the copies; left as is.
* Direct calls (BAD before this round, all fixed by the host_tu changes below):
  fn_800DAA60 -> fn_800DAA94 and fn_800DAAF0 -> fn_800DAB24 (block-scope `String f(s32, s32)`,
  definition `void (String *slot, ..)`); fn_800E18B4 -> fn_800E0398 and Sort_Half ->
  fn_800E2138 (2 sites) (SortIterator results); fn_80119768 -> fn_8004A864 (2 sites, GXColorP by
  value, definition written twice under `#if TARGET_PC`). After the fixes: 54 direct / cast
  calls with struct arguments or results agree with their definitions, and 2 BAD remain (the
  unlinked fn_801EA248 copy).

Generic changes:

* `fe9/vcall.h`: `fe9_vcall` / `fe9_vcall_vt` pass every class argument as the address of the
  dispatcher's by-value copy (`fe9_vabi`). The scalar wrappers (`ptr32`, `be32`, `fe9_parg`, ...)
  stay values. 534bbbcf had the same rule but did not check the callees (91dbd40f took it back
  out). The scan above is that check: every struct argument of a virtual call goes to a callee
  that takes a pointer. For `ind` classes nothing changes (they were already a pointer to a copy).
* host_tu `abi_block_groups`: block-scope declarations with a **struct result** become shims
  too (`void f__abi(R *slot, ..)` + lambda; the slot is destroyed after the copy). Arguments
  past the definition's parameters are dropped (on the console they sit in registers the
  callee never reads: fn_800E0398's SortCompare). An integer argument for a pointer parameter
  gets `fe9_parg`, as in the parg pass.
* host_tu `def_index` reads each source the way the host compiler sees it (`pc_view`: the
  `#else` branch of `#if TARGET_PC` and the body of `#if !TARGET_PC` are blanked). 54 functions
  whose definitions host_tu counted twice (both branches) and listed as `?` now have a
  prototype: fn_8004A864, the iterator functions of P3_GAME round 25 (fn_80193C3C,
  fn_801C1824, fn_8013BA08), the skinning / cos models, and others. The abi / parg / i32ret passes now cover
  their callers. host_tu.py's own mtime now invalidates defs.tsv.
* host_tu parg: prototypes with function-pointer parameters (`fn_8019BE54(s32, void (*)(void))`)
  are covered. The function-pointer parameter itself is left as it is.
* Effect on the TUs: abi shims 185 -> 524, parg 6084 -> 6249; host_tu 3569 ok / 0 fail.

Unprototyped `f()`: in the C++ host TUs an `f()` declaration takes no arguments, so it is only
called with none. `--check` lists 84 such calls (ZARG) of functions whose definition has
parameters, with what r3 holds at the `bl` in the MWCC asm (a walk back over the caller's
control flow): the caller's own first argument (41, the fn_8019C1B0 pattern of round 15), the
result of an earlier call (36: m2c wrote `g(f())` as `f(); g();`, e.g. fn_8014C6B8 ->
fn_80040854 with the map from fn_80040844, fn_800B9368 -> fn_801CFDD4 with fn_801CF760's
result), a value set just before (5) or nothing found (2). On the host the callee gets
whatever x0 holds. **Not resolved** in this round: each needs the argument added at the call
(`#if TARGET_PC`) and the `f()` declaration replaced. A host_tu pass could do it from this
table ('entry': the caller's first parameter; 'ret:X': fold the preceding `X(..);`
statement). The list: `tools/port/abiscan.py --check | grep ^ZARG`. Region / split-unit
duplicates appear twice.

Checks (port-abi1 rebased onto port 982c77ef):

* Monkey campaign 10 (seed 9400, 24 runs, 5 min, -j 4): 1 / 24, `STALL fn_8001F4CC <
  fn_8007D270` (chap05 seed 9404, 116 s into the random phase). fn_8007D270 steps
  through the unit list (+0x180 / +0x190) until it finds a unit whose flags and map position
  (fn_8001F4CC) allow it. Neither TU changed in this round (same host_tu fixes as before). It did
  not come back in its repro (0 / 1).
* Repro of the known crash seeds of campaigns 9 / 9b / 9c (9001, 9005, 9006, 9016, 9017, 9025,
  9035, 9038, 9041, 9043, 9106, 9111, 9223) and 9404: 0 / 14.
* main.dol: OK; host_tu 3569 ok / 0 fail; host builds (port-host, port-gfx) 0 errors; regress
  22 / 22 (the 21 scenarios plus newgame_ui from port).

## Round 17 (2026-12-13): zero-argument calls (ZARG)

Branch port-zarg (from port d9d2f08f). Round 16's open item: 84 calls `f()` of functions whose
definition has parameters (m2c dropped an argument MWCC left in r3: the fn_8019C1B0 pattern of
round 15). On the host the callee read whatever x0 held.

New host_tu pass **zarg** (`tools/port/zarg.py`, before the first compile; `HTU_NO_ZARG=1` turns
it off; what it did per call: `build/port-host/tu/zarg.tsv`). For each `f()` call of a function
with parameters it walks the MWCC asm back from the `bl` (abiscan's r3 walk, generalised to r4..)
and passes:

* **entry** (r3 untouched since the caller's entry): the caller's first integer-class parameter,
  and r4.. the same way while they are untouched too (fn_800765BC -> fn_80070EE0 passes all
  three, fn_800D6FF0 -> fn_800D7254 all four). Skipped when the C body assigns the parameter
  before the call.
* **ret:X** (the result of the call just before): the statement `X(..);` is folded into the call
  (`f(X(..))`), or for `V = X(..);` V is passed. X declared `void` in the TU gets the
  definition's result type.
* An integer for a pointer parameter goes through `fe9_parg(..).p` (the window pointer).
* The callee's `()` / `(void)` declarations in the TU get the definition's parameters (also in
  C++ regions, where host_tu's unproto fix does not apply).

Calls whose walk gives several values, `set:` values, `ret:indirect` or a result tested in a
condition are written by hand under `#if TARGET_PC`.

Result (the 84 sites, region / split-unit duplicates counted twice as in round 16):

| class | sites | how |
|---|---|---|
| caller's first argument (41) | 40 zarg + 1 hand | zarg; fn_801A0258 (C definition had no parameters: a script command with 2 arguments, registered by fn_8019DB68, now `(s8 arg0)`) |
| result of an earlier call (36) | 24 zarg + 12 hand | zarg (folded or the variable; fn_801A0258 -> fn_80040DA4 too, after its hand fix); hand: fn_80120F0C / fn_80120F94 / fn_8011AC44 (fn_8000C0C0's process, tested in an `if`), fn_800B90C4 / fn_800B9368 / fn_800B9548 (fn_801CF760's result, tested), fn_80024214 (x2) / fn_800A9B38 (`ret:indirect`: the drawer's v4 returns the item text for fn_80007124; v4 declared `void *` on the host), fn_801836D4 (`ret:indirect`: v1 returns the name for fn_80091A1C) |
| value set just before (5) | 3 hand + 2 left (below) | fn_80245518 (x2): `*(s32 *)(arg0 + 8)`; fn_800769EC: the unit pointer word at lbl_802EF4C8 |
| not found (2) | 2 zarg | both were `entry`: abiscan's walk did not take `blt` / `ble` as predecessors (it skipped every branch starting with "bl"); fixed. fn_800B870C / fn_800B874C pass their argument (range-checked as a game address) to fn_8000BCA4 / fn_8000BD98 |

Total: 66 by the pass, 16 by hand, 2 left. The pass also caught 3 calls round 16 did not list
(the TU declared the callee with lenient default-0 parameters, so the call passed 0 instead of
r3): fn_8005EBCC -> fn_8005EA14, fn_801EAFB4 / fn_801EB020 -> fn_8013FEC0. 69 calls rewritten
in all (`zarg.tsv`; its 2 `zarg-skip` lines are the 2 left).

Remaining (abiscan `--check`: ZARG 2): fn_8024B94C -> fn_8024C84C, in text_80249DD0.c and
text_8024B94C.c. r3 is either `lis r3, lbl_8034C110@ha` or a loop pointer, and fn_8024C84C never
reads it (its first instruction calls fn_8026372C): the `u32 arg0` of its definition is dead. Not
changed (MWCC source; 108 files declare it).

fn_801836D4's v1 slot functions (fn_80183584, fn_80183734, fn_801837D4, fn_80183874, fn_801838F4)
are `void` in C but return fn_8000E0E4's string in r3; clang tail-calls fn_8000E0E4 at -O2, so
x0 holds it on the host too (checked in the binary). Not rewritten.

Also: host_tu's vconv counted the members of both branches of `#if TARGET_PC` / `#else` inside a
class (a host-only virtual declared that way moved every later slot by 4); the dead branch is
now blanked first (`pc_blank_dead`).

Checks:

* abiscan `--check` (all host TUs): ZARG 84 -> 2 (the 2 above); BAD 2 and IND 5 as in round 16.
* main.dol: OK; host_tu 3569 ok / 0 fail; host build (port-gfx) 0 errors.
* Monkey campaign 11 (seed 9500, 24 runs, 5 min, -j 4): 0 / 24 (all reached the random phase).
* Repro of the known seeds (9001, 9005, 9006, 9016, 9017, 9025, 9035, 9038, 9041, 9043, 9106,
  9111, 9223 and campaign 10's STALL 9404): 0 / 14 (9404 ran its 5 min, 45.8k frames).
* regress 22 / 22.

## Round 18 (2026-12-13): long-run corruption (P3_LATE round 12 open 1 / 2), ASan build

Branch port-longrun (from port 12c741bb).

* **Root cause of open 1** (SIGSEGV at 0x1_00000012 in fn_8010BEB8, Ch.8 enemy phase, after
  364fc323): a stack object too small on the host. fn_8018D7A4 builds a map visitor
  `{vtbl, unit, arg}` on its stack and hands it to fn_8002C47C, which calls slot 1 of vtable
  lbl_80296078 (fn_8018D864) for every cell; that stores the cell's x / y at obj+0xC / +0xD.
  MWCC gives the object 0x18 bytes (r1+8 in a 0x20 frame); the host struct had 12 (vtbl is a
  ptr32), so the two bytes landed in the next stack slot, fn_8018D7A4's save slot of x22.
  x22 belonged to the caller fn_8010BEB8, which keeps `&fe9_img_lo32` there for its inlined
  fe9_p32: the crash dump's x22 = 0x1_04d00e13 is that address (0x1_04d00648 in that binary)
  with its low halfword replaced by x = 0x13, y = 0x0e (the last cell visited). fe9_p32 then
  read its bounds from a random bss word: when the word was 0, the empty item slot (0) took the
  image-alias branch -> 0x1_00000000 + 0x12. A replay visits the same cells but the bss word
  at the clobbered address depends on run history, hence "did not reproduce".
  Fix (9b9dd758): `#if TARGET_PC s8 unkC, unkD;` in the object, in all six copies of
  fn_8018D7A4 / fn_8018D294 / fn_8018D4CC (text_8018D7A4.c, text_8018D294.c, text_8018D4CC.c,
  text_80198CA4.c).
* Same pattern, found by a scan (every C local whose vtable is assigned, against the largest
  `this`-relative store of that vtable's methods in the asm; scratch script vtscan.py):
  fn_800FFC00's object (vtable lbl_8028EAA8, fn_80103200 stores obj+0xC / +0xD; MWCC r1+8 in
  a 0x20 frame) and F43Range in fn_800F43D8 (vtable lbl_8028E6D8, fn_800F59D8 stores
  pred+8 / +9; MWCC 0x10 bytes) (a78a6ef5). No other hit.
* **Open 2** (Ch.9 gate (6,23) "out of every unit's move range" after an hour): not a port
  fault as far as the session's own log shows. Every cost-grid dump (lbl_802CA518+0x610E) of
  ch08-09_session_a.log with the selected unit next to the gate has the gate in range: Ike at
  (6,24) -> cost 1 (reads 574018, 672609), at (7,24) -> 2 (594469 .. 649973), Ike at (5,25)
  -> 3 (681888). The only 0xFFFF readings are reads 538171 / 550999, with Ike at (12,24),
  where the gate is simply out of his reach, and the session's only `cursor 6 23` (read 539147)
  is from that position. The x22 corruption above can rewrite any register a caller of the
  three visitor functions keeps, so it could have corrupted other state; nothing else showed.
* fault-rebase sweep (os_min.cpp): in library code the sweep now covers x0-x17 only. The
  callee-saved x19-x28 of a library routine hold its game caller's values (round 15's
  strncmp case was one); only argument / scratch registers carry the routine's own derived
  pointers (memcpy end pointers).
* **ASan build** (`host_build.sh --sanitize`):
  * The start-up stop (`odr-violation` / "not properly aligned" on global fn_801C1824):
    host_tu's abi_block_groups emitted `auto fn_X = [](..) {..};` shims, at file scope in
    89 TUs: an external global variable named like the function (`_fn_801C1824`, 1 byte).
    They are `static auto` now.
  * lbl_80311CA8 / CB8 / CE0 (Ui_MenuWork.c): one block (CB8 / CE0 as `.set` aliases at +0x10 /
    +0x38, 0x200 bytes): the global constructor fn_80072408 writes across them from one base;
    as three host arrays (CE0 0x14 bytes) 16 stores went past them at boot (also in the plain
    build, into whatever followed).
  * ASan's shadow check faults first on a truncated pointer (the shadow of
    0xFFFFFFFF_8xxxxxxx); under `__has_feature(address_sanitizer)` the fault handler finds the
    register whose shadow the faulting operand is and rebases it.
  * gx_min.cpp: weak GXGetGPStatus (idle). In the FE9_GFX=null build it was an inert stub, so
    the DEMO hang check fn_8006E478 read stack garbage and could OSPanic (DEMOInit.c:806).
  * `-fsanitize-recover=address,undefined`: `ASAN_OPTIONS=halt_on_error=0` logs and goes on.
    Run with `detect_stack_use_after_return=0` (a fake stack is outside the game window).
  * Still open: boot stops in fn_801FBC84 (font glyph table) only under ASan: the walk of the
    code tree never meets its end sentinel (`&tree.root`) and runs past the glyph buffer
    (SIGBUS at window 0x81800100). Not investigated further.
* pad ctl `poke ADDR HEX` (pad_dol.cpp): writes bytes to game memory (soak loop: turn counter).
  Step kind 'O' ('w' is `wait`: the first version turned every wait into a 0-byte poke).
* Results (decomp-stubs, port-longrun):
  * Ch.8 soak from ch08_prep (pad ctl loop: turn counter poked back to 2 each player phase,
    debug-shield / debug-weaken, End turn, full enemy phase with the AI item pass): 66 min in one process (t=3950 s, 156 enemy
    phases, reads 0..464k), no fault, no null-page report, Ike's HP untouched by shield. Before
    it a 41 min run of the same loop (80 phases, binary without 6d856f75) was clean too. Round 12's
    crash came in the first Ch.8 enemy phase that met a zero word at the clobbered x22.
  * Monkey (65 min, chap05_map + map_late, seed 18001): chap05_map ran 65 min clean; map_late
    18002 stopped after 24 min in fn_800C5A48+2860 (MemAlloc found no block: OOM, battle
    vector push_back fn_800C9BC4 <- fn_800DFFB8 <- fn_800DFC68 <- fn_800E7EA0). The 27 min
    `--repro` of 18002 ran clean. chap12_map 18101 (65 min) hit the same signature after 15 min.
    fn_800C5A48 now prints the heap's free / used summary (sizes by count) when it finds no
    block (6d856f75). Two 40 min runs with it (chap12_map 18201, map_late 18202)
    ran clean, so the cause (leak, or a corrupted list making the vector grow) is still open.
  * regress (-j 3): 23 / 23. MWCC: `build/GFEE01/main.dol: OK`.

## Round 19 (2026-12-13): the OOM in long monkey runs (round 18 open)

Branch port-oom (from port a0cf5745).

* **Heap monitor** (port/dol-extra/heapmon.cpp, `FE9_HEAPLOG=N`): every allocation in
  fn_800C5A48 / fn_800C55B0 records its host call site by block address; every N seconds the
  allocating thread prints each heap of the table lbl_80320B88 (free bytes, largest free block,
  used blocks / bytes, top call sites), the file cache totals by group (lbl_802F04E0;
  `FE9_HEAPLOG_FILES=1` lists every entry) and the sites that grew most ("fe9-heap:" lines). On
  OOM fn_800C5A48 prints the full dump whether the monitor is on or not. fn_800C9BC4 reports a
  vector growing past 512 entries. Gotcha: the game image defines a data object `time` (an
  absolute symbol in the window), so host code must not call `time()` (it jumped into the window).
* **Root cause**: a leak of one 0x40-byte block per call of the battle camera lookup
  fn_800E7EA0 (twice a frame in a battle: fn_8016632C lens flare, fn_800D540C). Its local
  list (vtable lbl_8028DFE8: {capacity, count, items, ?, vtbl}) is destroyed by fn_800E0140,
  which calls the clear method fn_800DFD64 (slot 9) and then frees `items`. fn_800DFD64's
  host struct was `{void *unk0; s32 count; ptr32 items;}`: with 8-byte `unk0`, count / items
  sat at +8 / +0xC, so the clear stored 0 into `items` (+8) instead of `count` (+4) and the
  destructor freed nothing. host_tu leaves structs that already have a `#if TARGET_PC` block
  alone, so this `void *` was never narrowed. A normal battle leaks a few hundred blocks into
  BATTLE_FILE (reset per battle); a battle scene that lasts minutes (the monkey sat in one for
  10+ min in chap12_map) leaks ~12.8k blocks / min until the 12 MB heap is full and the
  vector push_back in fn_800DFFB8 gets NULL. Not a console bug: the asm stores count (+4).
  Same struct in fn_800DFDF4 / fn_800DFE74 (same file) and `Tree` in fn_800DEF00 (root / unk8
  at +8 / +0x10 instead of +4 / +8) - all four fixed with 32-bit members under TARGET_PC
  (2afe3508). A scan of every generated host TU for raw pointer members in structs with a
  TARGET_PC block found no other case.
* Evidence (FE9_HEAPLOG=60, chap12_map / map_late, `--repro`):
  * before: all three runs hit the OOM (chap12_map 18101 at 20 min, 19001 at 20 min, map_late
    18002 at 32 min). 19001's BATTLE_FILE used blocks per minute: 13015, 25781, 38837, 51040,
    64019, 76785, 89722, 102547, 116721, 127956 -> no free block of 0x40; all 0x40 blocks
    from fn_800C9BC4 < fn_800DFFB8 < fn_800DFC68 < fn_800E7EA0.
  * after (2afe3508): the same three runs, 36.5 min each (stopped at t=2190 s for the pause),
    no fault; BMAP_FILE free stays between 0x6d38e0 and 0x9a81a0 bytes with 34-135 used
    blocks, BATTLE_FILE goes back to ~0.1-0.4 MB used after each battle; the camera site no
    longer appears. chap12_map no longer sits in one battle for minutes.
* Rebased onto port 5a6dd980. MWCC: `build/GFEE01/main.dol: OK`. host_tu 3569 / 0 (game 950,
  fepor 2619). Aurora host build without errors.
* 60 min soak (FE9_HEAPLOG=60, `tools/port/monkey.py --repro 19001 chap12_map 18002 map_late
  --minutes 60 -j 2`): 2 runs, 0 crashes / stalls.
  * chap12_map 19001: 3769 s (60 min after a 165 s prelude), 292k frames, 54 summaries.
    BMAP_FILE 2-155 used blocks, 1.5-10.0 MB used; the last summary has 35 blocks / 2.0 MB.
    BATTLE_FILE (10 summaries in battles) peaks at 1521 blocks / 3.5 MB and drops back to
    0.5-0.6 MB after each battle (before the fix: 128k blocks after 10 min, then OOM).
  * map_late 18002: 3704 s (60 min after a 100 s prelude), 290k frames, 51 summaries.
    BMAP_FILE 4-109 blocks, 1.4-8.6 MB used (average 4.7 MB in the first third, 2.5 MB in the
    last). BATTLE_FILE (16 summaries) peaks at 1758 blocks / 4.7 MB and drops back to
    0.13-0.67 MB.
  * Base (343 blocks) and BMAP_MEM do not grow. The "grew" sites stay bounded: the most is
    fn_8006140C < fn_80045D50 with 377 blocks, and the vector sites (fn_800CA7F4,
    fn_800D697C / fn_800D6AB4) peak at 164 blocks. The camera vector site fn_800E7EA0 does
    not appear.
* Regress (`tools/port/regress.sh -j 2`, refs from decomp-port): 23 / 23 PASS. save_unitlist
  scores 13.9 against its limit of 14.0.
