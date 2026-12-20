# Port preparation: C for every function

Goal (as in the Radiant Dawn project): every function of `main.dol` has C/C++
source before a native port starts. A function is in one of four classes,
counted by `tools/c_coverage.py`:

| class | meaning | where the C lives |
|---|---|---|
| exact | byte-exact, linked or checked by the build (objdiff 100 %) | its unit (`src/game/r*/`, `src/fepor/auto/`, library dirs) |
| equiv | same instructions modulo register allocation, stack slots or scheduling (`check_regs.py` class `renamed`/`regs`/`slots`/`sched`), the same after provable constant copies are written as loads (`remat`, `tools/remat.py`), or byte-exact but not linked yet (`unplaced`) | its unit, or a `wip/` file; listed in `docs/EQUIVALENT.tsv` |
| draft | compiles with the game compiler but differs | its unit (non-matching functions of `NonMatching` units), or `wip/` |
| none | assembly only | — (none left) |

`tools/c_coverage.py` reads `build/GFEE01/report.json` (run `./build.sh`
first), writes `build/c_coverage.json` (`total/exact/equiv/draft/none`,
`with_c`, per-class function lists, file per non-exact function) and prints
a one-line summary. `--list none|draft|equiv|exact` prints a class.

## Layout

- `src/game/r<region>/wip/<fn>.c`: drafts of game functions that had no C,
  one file per function, starting with `#include "m2c_prelude.h"` and a
  one-line header saying where the draft came from (m2c, repaired, hand) and
  how many words differ. Regions are the ones `place_m2c.py` uses.
- `src/<lib>/wip/<fn>.c` (`src/MSL_C`, `src/Runtime`, `src/TRK_MINNOW_DOLPHIN`,
  `src/dolphin/<sub>`): the same for library functions (directory of the
  nearest preceding library unit).
- `wip/` files are never built: `configure.py` only builds what
  `config/GFEE01/*objects*` and its own lists name, so the matching build and
  `main.dol: OK` are unaffected. They only need to compile with
  `tools/check_func.py` (GC/2.6, `cflags_game`).
- Non-matching functions inside built units (mostly the ported
  `src/fepor/auto` files) stay where they are; equivalent ones are recorded in
  `docs/EQUIVALENT.tsv` rather than moved.
- Some merged fepor units (`text_8001F85C.c`, `text_800233D0.c`, `text_800CF5B8.c`,
  ...) contain second copies of functions that also have their own unit. When
  the copy is better than the function's own file, `EQUIVALENT.tsv` names the
  copy's file (class `unplaced` = byte-exact there). For the port, take the C
  from the file the TSV names.
- A draft that starts matching is placed with `tools/place_m2c.py` (new
  `NonMatching` unit, split and object line) and its `wip/` file removed. Rounds that must
  not touch splits/configure leave the byte-exact draft in `wip/`; `classify_equiv.py` then
  records it as `unplaced` (counted as equiv).

## Tools

- `tools/check_regs.py FILE...` (from RD): classifies each function of a file
  as exact / renamed / regs / slots / sched / other. Compiler and flags come
  from `build.ninja` for built files (so fepor units use their flags and SDK
  units GC/1.2.5n), otherwise `cflags_game` (`--fepor` for the fepor flags).
- `tools/check_equiv.py FILE` (from RD): weaker plausibility check (same
  calls, data, field offsets and constants, similar size).
- `tools/classify_equiv.py --nonexact | --wip | FILE...`: runs check_regs over
  files and updates `docs/EQUIVALENT.tsv`; all classes of the run go to
  `build/check_regs_last.tsv`.
- `tools/m2c_pipeline.py --names list --drafts --out build/m2c_x`: as before,
  plus jump tables are passed to m2c (switch functions used to fail), and
  `--drafts` keeps the best non-matching draft (`draft/`) and the raw output
  of drafts that don't compile (`broken/`).
- `tools/repair_draft.py draft.c -o out.c [--partial p.c]`: fixes compile
  errors of an m2c draft one at a time (undeclared m2c temporaries,
  pointer/int/float conversions, unprototyped calls, function-pointer
  prototypes); the result is draft quality, not matching.
- `tools/place_wip.py [--origin ...] drafts...`: writes drafts into the
  `wip/` layout after checking they compile.
- `tools/check_equiv.py FILE --args --strides`: call-argument registers per call
  and pointer increments scaled 2/4/8x (m2c's byte offsets on typed pointers).
- `tools/check_switch.py FILE`: jump tables case by case (swapped or missing
  case labels). objdiff ignores table contents, so run it on exact functions too;
  `check_func.py` reports `table entries differ` for the same problem.
- `tools/width_check.py FILE... [--only fn,...]`: memory accesses whose width differs from the
  original at the same displacement (`stw` where the original has `stb`): usually a wrong field
  type that compiles but writes neighbouring bytes. Member-wise struct copies show up as false
  positives (`sth` x2 vs one `stw`).
- `tools/remat.py`: the constant-copy normalisation behind check_regs' class `remat`.
- `tools/branch_targets.py FILE... [--only fn,...]`: branches whose target, mapped through the
  instruction alignment, differs from the original's (control-flow bugs that triage and
  check_regs do not see because they normalise branch targets).
  `--loose` also reports branches where only one of the two targets is aligned and the
  instructions at the targets differ (noisier; found fn_801E4540's call that the draft's `if`
  skipped).
- `tools/call_arity.py ARITY.json [fn...]`: calls in drafts with fewer or more arguments than
  the callee reads (arity from `implicit_args.py --json`); FEW lines are tagged STRONG/weak from
  the caller's asm before the `bl`. See MATCHING.md "port-prep round 10" for the caveats.
- `tools/float_check.py [--all] [fn...]`: float constants loaded by lfs/lfd, ours vs original,
  compared by value (multisets), tagged VALUES / SWAP / counts.
- `tools/imm_check.py [fn...]`: integer immediates (li, cmpwi, ori, mulli, ...) used by only one
  side; silent over the equivalents, so each line is a lead.
- `tools/side_diff.py FILE fn [LO HI] | --bt`: side-by-side aligned diff (ours | original) with
  function-relative branch labels; `--bt` only the windows around branch_targets reports.
- `tools/call_check.py LIST | --only fn,... FILE...`: callees and virtual-call vtable slots of
  drafts against the original (wrong methods, class views with extra virtuals, missing stmw).
- `tools/lit_sweep.py FILE --only fn,... --in-funcs [-w --keep-better]`: float literals for
  `.sdata2` externs, substituted only inside the named functions' bodies (other functions of a
  fepor unit keep their externs, so exact objects stay identical); scores every function of the
  file with check_func. Its flags can differ from build.ninja's, so confirm with
  `obj_baseline.py check` and revert files whose report scores drop (unless the function
  becomes exact or equivalent: see "Acceptance rule" below).
- `tools/implicit_args.py [--few]`: C that leaves arguments or results in registers. From the asm
  (CFG dataflow: a register read where no path from the entry wrote it is an argument) it lists
  DEF (definitions without parameters whose original reads argument registers), RET (void
  definitions, or ones without a return value, whose callers read r3/f1 after the call), CALL
  (`fn_X()` calls to functions that take arguments) and, with `--few`, FEW (definitions with
  some but too few parameters). The 2026-11-28 sweep took DEF 167 -> 0, CALL 378 -> 1,
  RET 107 -> 8; what is left is listed under "Implicit arguments left for the port" below.
  Correction (round 40): CALL only sees `fn_X()` calls whose callee is declared without
  parameters in the way the tool expects; calls through `(void)` or too-short prototypes are not
  counted. A call-by-call check against the callee's definition (docs/PORT_HACKS.md section 4a)
  found 185 implicit-argument call sites in 142 functions; round 40 fixed 98 of them
  byte-identically, the rest are listed there.
- Helpers of that sweep: `tools/ia_show.py fn_X [--calls]` (asm, definitions, declarations and
  every call with the caller's asm around `bl fn_X`), `tools/ia_chain.py fn_X... [--apply]`
  (folds `g(..); v = f();` into `v = f(g(..))` where the original passes g's result, and fills
  `f()` with the caller's own parameters where the registers still hold them),
  `tools/ia_wrap.py --all [--apply]` (single-call wrappers get the callee's parameters),
  `tools/ia_ret.py --all [--this] [--apply]` (void functions return their final call's
  result / their untouched first argument), `tools/redecl.py` / `tools/redecl_def.py` (rewrite
  `()`/`(void)`/`void` declarations to the real prototype across src/; `redecl.py --any --fewer`
  also short parameter lists), and the verification
  pair `tools/obj_baseline.py save|check DIR` (every object's .text and relocations against a
  saved build; exact functions must be identical, others scored against main.dol and the
  report) and `tools/wip_cmp.sh` (changed wip drafts compiled before/after).
- `tools/fix_m2c_strides.py`, `tools/m2c_frame.py --check|--fix`,
  `tools/m2c_sdk_protos.py`: mechanical fixes for m2c drafts (byte strides,
  stack slots as views into one frame at the original offsets instead of invented
  statics and undersized locals, float prototypes for SDK math/GX calls).

## Acceptance rule

Equivalence takes priority over the objdiff fuzzy score (decision of 2026-11-29). A change that
makes a draft exact or equivalent (check_regs class regs, sched or remat, the EQUIV_CLASSES of
`tools/c_coverage.py`) is accepted even if its fuzzy score drops. Still forbidden: any change to
an exact function's bytes, a broken DOL, and score drops in functions that do not become
exact/equivalent. `tools/obj_baseline.py check` implements this by accepting drops for
functions listed in docs/EQUIVALENT.tsv (run `tools/classify_equiv.py FILE` first). Details in
MATCHING.md "Workflow notes".

## Status

2026-11-24 (start of this work): 8,768 / 9,252 functions with C (exact 7,404,
equiv not recorded, draft 1,364, none 484).
2026-11-28: 9,252 / 9,252 with C: exact 8,106 (87.6 %), equiv 444 (4.8 %),
draft 702 (7.6 %), none 0. After port-prep round 4: exact 8,111, equiv 473, draft 668 (of
9,252). From round 5 on the total is 9,250 (the two non-code symbols excluded, see Notes):
start of round 5 exact 8,111, equiv 473, draft 666; after round 5 exact 8,112, equiv 491,
draft 647 (24 real bugs in 23 draft functions fixed, see MATCHING.md "port-prep round
5"); after round 6 exact 8,112, equiv 493, draft 645 (28 control-flow/call bugs in 23 drafts
fixed, three GQR drafts completed with inline-asm helpers; MATCHING.md "port-prep round 6").
Round 7 (with another agent turning equivalents exact in parallel): exact 8,132, equiv 473,
draft 645; about 25 draft bugs in 10 functions fixed, four large drafts rewritten from the asm
(MATCHING.md "port-prep round 7").
Equivalent-to-exact round: exact 8,134, equiv 471, draft 645 (22 equivalent functions made
exact: 16 pragma blocks, 6 C rewrites; MATCHING.md "equivalent-to-exact round").
Port-prep round 8 (with the equivalent-to-exact agent in parallel): exact 8,144, equiv 494,
draft 612 (33 drafts promoted, 4 draft bugs fixed; MATCHING.md "port-prep round 8").
Port-prep round 9 (equivalent-to-exact agent in parallel): exact 8,161, equiv 493, draft 596
(16 drafts promoted: 7 exact, 9 equivalent; MATCHING.md "port-prep round 9").
Port-prep round 10 (equivalent-to-exact agent in parallel): drafts 596 -> 590 (MATCHING.md
"port-prep round 10": 5 drafts promoted, 2 exact and 3 equivalent; real bugs fixed in 37 drafts).
Port-prep round 11 (equivalent-to-exact agent in parallel): exact 8,188, equiv 475, draft 587
(3 drafts made equivalent; real bugs fixed in about 40 drafts including 27 wip drafts, fake
arguments removed in 18; MATCHING.md "port-prep round 11"). Exact/equivalent code the round
saw but did not touch (port notes): fn_80071B34, fn_800BAD40, fn_8014BB58, fn_80238788 and
fn_800C0EEC call float functions through `M2C_UNK fn();` (the float is promoted to double; on
PPC the register is the same); fn_80107874 leaves `n`/`a` uninitialized when sp8 == 0, like the
original.
Port-prep round 12 (the linking work ran in parallel): exact 8,188 -> 8,189, equiv 475 -> 483,
draft 587 -> 578 (fn_8025785C exact, 8 drafts equivalent; 2 literal/uninitialized bugs and 5
drafts with C++-mangled symbol names fixed; MATCHING.md "port-prep round 12"). fn_80249C1C
(equivalent) reads `node`/`head` uninitialized on its switch default like the original.
Run `tools/c_coverage.py` for current numbers.

Notes:
- `fn_8001003C` (debug text print) has one prototype in every declaration:
  `void fn_8001003C(s16 x, s16 y, u8 color, u8 mode, u8 flags, f32 scale, f32 angle,
  const char *fmt, ...);` (evidence in MATCHING.md). Every call uses the canonical argument
  order now (port-prep round 4 converted fn_8008B464 x2, fn_801B7B5C and the fn_801F690C copy in
  text_801F196C). Two of them keep a local view with `s32 x, s32 y` (fn_801B7B5C, the
  fn_801F690C copy): the s16 prototype adds an `extsh` at those calls, so the original passed
  values that were already s16; cast at the call when porting. The colour parameter of
  fn_8007CD08, fn_80130D34 and fn_8012F154 is `s32` in the definitions and in every prototype.
- `fn_8016E1B4` (exact) declares `fn_8007CD08(void *, f32, f32, f32, s32)` locally: same
  registers as the real `(void *text, s32 align, f32 x, f32 y, f32 width)`, but with the real
  argument order the object loses exactness (one load scheduled differently, tried with
  temporaries and literals). Reorder the call when porting.
- `pad_00_800034AC_init` and `pad_03_8022A4D4_text` are not code (a TRK
  string and zero padding); their wip files are empty stubs. Since 2026-11-29
  `tools/c_coverage.py` leaves them out of every class and of the total (`NOT_CODE`, printed
  as "not code (excluded) 2"): the denominator is 9,250 real functions. Earlier numbers in
  this file use 9,252 and count both as drafts.
- `fn_8022C540` (`__ptmf_scall`) is a register-level jump stub; its wip file
  models it in C (returns the target instead of jumping).
- 36 small library functions (TRK stubs, MSL math wrappers, critical-region
  stubs) matched with `cflags_game` and are placed as units under
  `src/game/r801FC634/` like the game functions.
- Drafts from m2c+repair_draft keep m2c's guessed types; wip drafts are the
  first candidates for review before porting (wrong argument counts and
  pointer/float guesses were fixed by hand only where the compiler objected).

## Implicit arguments left for the port

The 2026-11-28 sweep made exact and draft C pass the arguments and use the results that the
original passes in registers (bytes unchanged; see MATCHING.md "implicit arguments sweep").
Still implicit, so a native port built from this C must fix them by hand:

- `fn_8016CD1C` in `text_8016C1EC.c` calls `fn_8001D2C8()` unprototyped: the original passes
  the slot returned by the second `fn_80037D54(unit)`. Passing it moves registers (objdiff
  99.94 -> 99.78 %). The merged copies in `text_8017AACC.c` / `text_80180E2C.c` pass it.
- (Fixed in port-prep round 4: `fn_800FB918` is `lower_bound` and returns `first`,
  `fn_8013BE3C` / `fn_8013BFFC` return the new object, `fn_801ED12C` returns the allocated
  slot; objects unchanged.)
- `implicit_args.py --few` (definitions with some but too few parameters): swept 2026-11-28,
  109 -> 16 definitions (49 -> 6 functions). 43 functions were real and now take the arguments
  the original passes on (mostly wrappers forwarding r4.. to a callee, script-command and sound
  wrappers, constructors, proc spawners passing their parent; fn_800DF44C, fn_80154370 and the
  constructors fn_80193BB8/fn_80194DA0/fn_801B3150/fn_801B31E4 forward 5-6 arguments). The 16
  left are false positives:
  - `fn_800DAA60`, `fn_800DAAF0` (5 copies each): `String f(s32)` returns a struct, r3 is the
    hidden result pointer.
  - `fn_8017A4CC` (3 copies): `(u8 **, unsigned long long)`, the u64 sits in r5:r6 and r4 is
    skipped; the tool counts the u64 as one register.
  - `fn_8006D828` (asm), wip `fn_8006D54C`, `fn_8006D66C`: hand-written paired-single routines
    that take a matrix preloaded in f0..f7 (and GQR6) by the caller; not expressible as C
    parameters (see the wip files).
- Unused parameters that the callers set right before the call (Enzo's decision, 2026-11-30:
  give the callee the parameter rather than drop the argument). The definitions take them as
  `unusedN` and every prototype under src/ agrees; no exact function changed:
  - `s32 fn_801660A8(void *unused0)`: callers pass `lbl_80330708 + 0x3C0` (fn_8007EAD8 passes
    the same table through a local).
  - `s32 fn_80166D8C(void *unused0)`: every caller passes `lbl_80330D68` (86 caller
    declarations still say `u8` for the result, as before).
  - `void fn_8000A860(s32 unused0, s32 unused1, s32 unused2)`: main passes 0x10, 0x10, 0xC.
  - `u16 fn_80104E58(s32 unused0, s16 unused1, s16 unused2)`: fn_8018F0CC, fn_8018F6E8,
    fn_8018F9E4 (and their copies in text_80198CA4.c) pass the unextended
    `(s16)(b - a) - h` in r3 and the two s16 loads in r4/r5. The first parameter is s32
    because an s16 one makes the callers extend it; the callers keep the int difference in its
    own local (`diff` / `d`). No local views left.
  For a port these are harmless; they can be dropped together with the arguments.
- Prototype views kept where the definition's type changes code (same ABI):
  `fn_80147B24(s32, u8, s32, f32, f32, f32)` and its local `fn_80147B9C(s32, u8, s32)` follow
  the caller (fn_80040B78 passes an unextended u8); fn_80147B9C is defined `(void *, s8, s16)`.
  `fn_80164A24(void *, s16)` declares `fn_80037BD0(s32, s16)` locally (defined `(s32, s32)`:
  converting the s16 adds an extsh; callers pass an s16, s32 there changes the caller).
- fn_80040B78 (text_80040B78.c / text_8003FCF0.c) calls `fn_80147B9C` with six arguments
  (the three floats of the fn_80147B24 branch); the callee reads three. Same bytes; clean up
  when porting.
- Calls with too few arguments to unprototyped callees (`M2C_UNK f();` declarations plus
  `f(a)` where f reads r3, r4) are not detected by the tool; prototyped callees fail to compile
  instead, which is how several were found.
- Declarations that keep a type different from the definition because the real one changes
  code at the call site: `fn_801E4A60(void *, s32)` in fn_801E85A4/8734/87EC (the callee
  masks its u8 itself), `fn_802509D8(u16)` where the definition says `int` (the callee stores
  a halfword). Many s32-for-pointer parameter types remain (fepor style); casts were added at
  call sites rather than retyping definitions.
- fn_80181C40 keeps the correct C (the two s16 pairs as `s16[2]` arrays, port-prep round 11)
  although its draft score dropped 66.96 -> 55.88 %: Enzo confirmed on 2026-11-30 that the
  correct version stays.
- Known before the sweep and unchanged: ~210 caller declarations give `fn_800506E0` a fake
  third parameter (register forcing); `fn_80036DE0` returns s8 semantically but is defined s32
  (s8 changes code); `fn_801136EC` / `fn_80143BC8` return structs while callers declare an
  out-pointer (same ABI).
- wip drafts keep unprototyped m2c declarations where the real prototype makes the draft's
  int-for-pointer arguments fail to compile (fn_8011CC38, fn_8013E9BC, fn_801D28A8,
  fn_801DE474, fn_801D3D3C, and fn_80109B24 in fn_8011E12C/fn_8011E4B8); their calls pass the
  arguments explicitly.


## Round 40 (port round, 2026-12-16)

- Drafts: all tool leads (branch_targets, check_equiv --args/offsets, check_switch, call_check,
  width_check) and the call/store sequences of all 252 wrong-size drafts compared with the asm.
  10 real bugs fixed: fn_8005E12C (endless loop on mismatch), fn_8005E644 (parent walk, distance
  never counted), fn_8005EC18 (fn_8006D378 without matrices), fn_801B484C (block scope),
  fn_801F3E60 (continue vs break), fn_8018212C (one dereference too many), fn_80181DF0 (temp list
  as one object; cleanup was dead), fn_800C8328 ('-' parsed as int, 5 copies), fn_8025A3A4
  (voice-release loop re-read the head), fn_80256054 (priority key lost the top byte).
  These lower some draft fuzzy scores (accepted: real fixes).
- Implicit arguments: 99 of 185 call sites now pass the value explicitly (objects identical); the
  remaining 55 are listed in docs/PORT_HACKS.md 4a.
- Fake extra arguments: 54 of 151 callees cleaned in 148 files (objects identical); see
  docs/PORT_HACKS.md 3a for the rest.
- include/game/protos.h pilot: 21 real prototypes, 8 exact units switched; blockers in
  docs/PORT_HACKS.md.
- New docs: docs/PORT_HACKS.md (matching hacks vs natural C), docs/ORIGINAL_BUGS.md (bugs in the
  original game with port fixes).
- Verification pattern for C-only cleanups: dtk disasm of the object (with relocations) must be
  identical, AND a liveness test (a dummy change must alter the object) — unused static inlines
  pass any byte check.

## Round 41 (port round, 2026-12-16)

- Real bug fixed: `fn_80124E58` stored the velocity as plain s16 and set GQR5 to 0x08070007;
  the original stores 8.8 fixed point (`v * 256`) and uses 0x08070807, which its sibling
  `fn_8012497C` needs to dequantise the values.
- Invented parameters removed: `fn_80256054` is `(void *, u8)` (four parameters and a dead
  `previous = arg5` existed only in the draft; 153 files' declarations updated).
- Structs passed by value to callees that take a pointer (works on PPC, where a by-value struct
  is passed as a pointer to a caller-made copy, crashes on a PC ABI): 12 call sites now make the
  copy explicitly and pass `&tmp` (`fn_80007668`, `fn_800072B0`, `fn_80051564`, `fn_8014B388`,
  `fn_8014BB58`, `fn_801EA248`, `fn_800DB7A4` via `fn_80116F84`); exact objects identical. The
  three cases that could not be made identical are listed in docs/PORT_HACKS.md 11.
- Return values callers read: `fn_800E7DA4`/`DF8`/`E4C`/`F60`/`FB4`/`fn_800E8008` (child lookup
  through a virtual; callers use the result) now return it, the constructors `fn_80174998`,
  `fn_8017A7D4` and `fn_8013FBDC` (operator+=) return `this`, `fn_80134280` returns its final
  call. `tools/implicit_args.py` reports 0 RET cases now; objects identical.
- Tools: `tools/implicit_args.py` ignores `_savegpr`/`_restgpr` calls when tracking argument
  registers (61 arities corrected) and recognises `extern "C"` definitions; new
  `tools/op_check.py` counts semantic instruction classes (signed/unsigned compares, extension
  widths, loads, float ops) per draft against the original to find wrong types or operators.
- Reviewed and found equivalent (scheduling, unrolling, induction variables, reloads around
  volatile stores, fp_contract fusion): fn_8009B900, fn_80264BF0, fn_80264D88, fn_802643C0,
  fn_80073E70, fn_800C19E8, fn_801D3860, fn_80006B18, fn_80041514, fn_80243FB8, fn_8025A3A4,
  fn_8003EAE8, fn_8004EB14, fn_80087F50, fn_800D5DB0, fn_800F0F90, fn_8008F4BC, fn_80249E3C,
  fn_8024946C, fn_8000E7FC, fn_801B3DC8, fn_80051564, fn_80123D1C, fn_80247358, fn_80248D28,
  fn_80196558.
- Accepted draft drops (port fixes): fn_80009008, fn_8007F844, fn_8008F4BC, fn_80124E58,
  fn_80256054. Counts unchanged: exact 8565, equiv 371, draft 313; matched code 71.41 %.
