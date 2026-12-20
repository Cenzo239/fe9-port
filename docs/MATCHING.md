# Matching functions (PoR)

How to turn functions from `main.dol` into C that compiles to the same code,
one function at a time. Linking units comes later. The workflow is copied
from the Radiant Dawn project (`fe10-decomp/docs/MATCHING.md`), whose long
list of compiler lessons mostly applies here too: RD uses GC/3.0a5.2, PoR
one of GC 1.3 to 2.7, but register allocation, scheduling and inlining
behave the same in every case tried so far.

## Tools

- `build/GFEE01/asm/**/*.s`: the original disassembly of every split, each
  function between `.fn NAME` and `.endfn NAME`. `tools/fnasm.py fn_X` prints
  one function.
- `tools/check_func.py file.c|file.cpp [-v] [--fepor]`: compiles one file and
  compares every function in it with the original, by name (symbols.txt).
  Relocated fields are masked; calls and data references must point at the
  same address as in the original, and float constants, strings and jump
  tables referenced from the object are compared by value. Prints `MATCH`
  and exits 0 only when every function matches.
  - Default flags are `cflags_game` (GC/2.6, `.cpp` compiles as C++, `.c` as
    C). `--fepor` uses `cflags_fepor`, the flags of the ported units in
    `src/fepor/auto` (use it when checking those files).
  - `--symbol-map map.json` maps object-local names to symbols.txt names,
    e.g. `{"__ct__3DerFi": "fn_8017A7D4"}` to check a real C++ constructor.
  - `--cc GC/x` picks another compiler from `build/compilers`.
- `tools/m2c_pipeline.py --names list.txt --write`: drafts every listed
  function with m2c (`../tools/m2c`, run with Homebrew python3.11), compiles
  each draft alone with a few variants and keeps the exact matches in
  `build/m2c/match/`. A per-function summary goes to `build/m2c/results.tsv`
  (`mismatch 3/17` = 3 of 17 words differ, a good hand-fixing candidate).
- `tools/m2c_draft.py fn_X > draft.c`: one standalone m2c draft.
- `tools/place_m2c.py drafts...`: puts matched functions that sit in an
  auto-split unit (no source yet) into `src/game/r<unit start>/fn_<first>.c`,
  one file per run of neighbouring functions, adds a `.text` split to
  `config/GFEE01/splits.txt` and a `NonMatching` line to
  `config/GFEE01/game_objects.txt` (read by `configure.py`, game lib,
  GC/2.6, `cflags_game`). Each merged file is re-checked; runs that stop
  matching are cut smaller.
- `tools/patch_fepor.py drafts...`: replaces a function in a ported fepor unit
  with a matching draft (wrapped in `#pragma push`/`pop` with default
  optimisation pragmas, because the fepor files are full of
  `global_optimizer off` and similar pragmas), re-checks the whole unit with
  `--fepor` and keeps the change only if the function matches and nothing
  that matched before breaks.
- `tools/perm/`: the RD permuters (`perm.py`, `sw.py`, `hill.py`, ...).
  `lib.py` uses the PoR asm, GC/2.6 and the game flags (`PERM_FEPOR=1`
  for the fepor flags, `PERM_CC=GC/x` for another compiler).
- `check_func.py -d` prints an instruction diff (ours vs original) for every
  function that differs; `--only fn_X,fn_Y` restricts the check (useful on
  a whole fepor unit: `check_func.py src/fepor/auto/text_X.c --fepor -d
  --only fn_Y`).
- `tools/wibo_guard`: runs wibo with a machine-wide limit of parallel
  compiles and a hang watchdog (see RD). `check_func.py` uses it.
- `tools/draft_sweep.py tmp|s8|alias|sig [--apply] [FN...]`: the equivalent-function sweeps
  run over the drafts, scored by objdiff's fuzzy match with the report's settings
  (`tools/fnrows.py`; `--eqperm` for instruction rows). `tools/uninit_check.py` (clang
  uninitialized-variable warnings over the draft files) and `tools/stack_vectors.py`
  (&spX passed while its neighbours are separate scalars) find draft bugs.

To list what is left: `build/GFEE01/report.json` has a
`fuzzy_match_percent` per function. Game functions in fepor units count
towards the "Game Code" progress category; functions still in `auto_*`
units do not count until a unit (split + object) exists for them, which is
what `place_m2c.py` creates.

## Compiler and flags

- `cflags_game`: GC/2.6, `-O4,p -inline auto -str reuse,pool,readonly`, C++.
- fepor units: GC/1.3.2 with `cflags_fepor`, C with `#pragma cplusplus on`
  regions. For functions tried so far GC 1.3 to 2.7 give the same code.
- Functions using r11/r12 without a stack frame are usually compiler output
  that ran out of volatile registers, not hand-written asm. The word
  compare/fill/copy helpers at 0x80006264-0x80006310 and the checksum at
  0x80006AF4 are hand-written asm (`asm` functions with `nofralloc` and `@`
  labels match them; MWCC accepts `asm` functions in C files).

## Lessons (PoR)

Most of these come from hand-writing small functions that m2c missed;
writing them directly from the asm is often faster than fixing a draft
(`tools/fnasm.py -c fn_X` prints a compact listing).

- **Hidden pass-through arguments.** When r3 (or r4...) is never written
  but the compiler avoids it for temporaries, or a call gets r3/r4 without
  any setup, the function has an extra parameter that it passes on:
  `void f(void *p) { ... g(p); }` (fn_800285EC, fn_800C0190, fn_8005F84C).
- **`mr r0, r3; ...; mr r31, r0` after the first call** instead of a direct
  `mr r31, r3`: wrap the call in a `static inline` (fn_800639B4).
- **Callee return widths.** `clrlwi`/`extsb` right after a call means the
  callee returns something wider than the caller: declare the callee `s32`
  and let the caller return `u8` (`u8 f(void) { return g(); }`).
  `m2c_pipeline.py` now tries this (`widen_returns`).
- **Arguments truncated at the call** (`clrlwi r4, r8, 24` for each
  argument): the parameters are `s32` and the callee takes `u8`.
- **Extern arrays.** `extern T lbl[];` (unsized) gives `lis; addi; lwz
  0x0(r3)` for `lbl[0]`; a sized array or a struct folds the offset into
  `lwz r0, lbl@l(r4)`. `extern char lbl[]; return lbl + 0x46;` gives the
  `lis; addi; addi 0x46` string-pool form, so string getters need no
  literals.
- **Unsigned compares.** `cmplwi` on a field means a pointer or unsigned
  field; `addis r0, r3, 1; cmplwi r0, 0xffff` is `(u32)x != 0xFFFFFFFF`.
- **`!(x & m)`** gives `cntlzw; srwi 5`, `(x & m) == 0` gives
  `rlwinm; xori`. In C++ `!x` passed to an `s32` parameter is masked
  (`rlwinm 27,24,31`); passing it to a `bool` parameter keeps `srwi`.
- **Virtual calls** need a `.cpp` draft with a real class: `lwz r12,
  0x74(r3); lwz r12, 8(r12)` is slot 0 with the vptr at 0x74 (`u8
  pad[0x74];` before the first virtual), the vptr at 4 comes from deriving
  from `struct Base0 { s32 x0; }`, slot n sits at 8 + 4n. A plain C
  function-pointer struct gives a different register.
- **Unit table:** units are 0x280 bytes at `lbl_802B14E4`, looked up by a
  1-based `u8` id: `static inline Unit *GetUnit(u8 id) { return id ?
  &lbl_802B14E4[id - 1] : 0; }` reproduces the `clrlwi.; beq; subi;
  mulli 0x280` prologue of dozens of getters.
- **Map grids** (`lbl_802CA518`): 64-wide byte grids at 0xd, 0x100d,
  0x200d. Declare a struct with the grids as members and index
  `m.g[x + y * 64]` with `s8` x/y.
- **Sound table** (`lbl_80317338`): `tbl` at 0xf4 with 0x14-byte entries
  (handle at 0xc, -1 = none, compared as u32), `tbl` at 0xf0 with 0x10-byte
  entries.
- **Float constants:** read them with `tools/dolread.py 0x8036xxxx 8 -f`
  before writing literals (e.g. 16.666666f = 1000/60).
- **Locals assigned from a call** that end up as `mr r0, r3; mr r3, r31;
  mr r4, r0` before the next call want a block-scoped local:
  `{ s32 b = f(a); return g(u, b); }` (fn_800BC82C).
- **Value computed after a call** (`subi r0, r31, 1` after `bl`): store
  the call result in a named pointer first, then compute
  (`u8 *p = f(); *(s32 *)(p + 0x60) = n - 1;`).
- **Loops over pointer arrays** that step a saved register by 4 match
  with an explicit stepped pointer rather than `p->arr[i]` (fn_8012075C).
- **Struct copies of two `s16`** (`lha; lha; sth; sth`): C++ `*d = s` with
  a `const P &` parameter; field-by-field C gives a different order.
- **`if (p) p->vfunc_dtor(1)`** is `delete p;` on a class with a virtual
  destructor in that slot. `if (p) { p->vt = X; if (f > 0) free(p); }
  return p;` (an `s16` flag in r4) is a destructor body, and matches in C
  with the vtable stored by hand.
- **One-call virtual wrappers** (`lwz r12, N(r3); lwz r12, M(r12); mtctr;
  bctrl`) are generated by `tools/gen_vcall.py fn_X N M outdir`.
- **`s16 n = (s32)(x / K)`** keeps the `fctiwz` result in r0 before
  `extsh.`; `s16 n; n = x / K;` takes another register.
- **Declaration order** still decides saved registers: `s32 b, c;` vs
  `s32 c, b;` swapped r30/r31 in fn_8011C5DC; `u32 f; u8 b;` in
  fn_8006C944.
- **Address-range guards** `if (p < 0x80000000 || p >= 0x81800000) return
  0;` (`lis r0, 0x8000; cmplw; blt; lis r0, 0x8180; cmplw; blt`) open
  dozens of script-command wrappers in 0x800B9000-0x800BA700.
- **Epilogue order** (`lwz r0, 0x14(r1)` scheduled before the last load):
  return through a named local, `s16 r = o->x64[o->v10()]; return r;`
  (fn_80143C58). See also narrow stored parameters below.
- **A value left in r3 at `blr`** after a call means the function returns
  that call's result (fn_80147B24 returns the `s8` slot index).
- **Struct returns:** a 4-byte struct returned through a hidden pointer in
  r3 is a C++ struct with constructors (`return Sz(a, b);`, fn_80142018).
- **Mixed int/float arguments:** the source order of int and float
  parameters doesn't change registers but does change evaluation order;
  `fn_80147578(s32, f32, f32, f32, s32)` loads the floats first
  (fn_80147548 is 2 words away with that).
- **`li r3, lbl@sda21`** (address of a small-data object) needs a sized
  extern (`extern u8 lbl_80368418[8];`).

- **Pooled file statics** (`addi r31, r3, lbl@l` kept across a call and
  used as a base for several offsets, as in fn_8006F09C) need the statics
  defined in the file; not done yet.
- **Store-order / increment puzzles** still open: fn_80069CFC and three
  siblings (`return tbl[count++]` loads the count into a different
  register).

- The fepor units match many functions only through pragma hacks; a
  natural m2c draft compiled with the default settings often matches where
  the hack doesn't. Wrap such replacements in `#pragma push`/`pop`.
- **Constant in r0, temporaries in r3/r4** (`li r0, 2; ...; beq; li r0, 0;
  stb r0`): a conditional expression between *enum constants*,
  `p->x39 = flag ? ON : OFF;` with `enum { ON = 0, OFF = 2 };` (C or C++).
  Plain int constants make MWCC turn `c ? 0 : 2` into branchless
  `neg/or/srawi/andc`, and an `if` assigning a local colours the other way
  round. Solved the menu toggles fn_800A011C..fn_800A0540 and fn_800A0260.
- **Epilogue order** (`lwz r0, 0x14(r1)` before `lwz r31`) when a stored
  parameter is narrow: `u8 v` stored with `stb` makes MWCC schedule
  `lwz r31` first; declaring the parameter `s32` (the caller passes a full
  register anyway) gives the original order (fn_800B8340, fn_800B83A4).
  The same function compiled with `#pragma peephole off` also flips it, so
  it is a peephole/scheduling interaction, not source order.
- **`cmplwi rX, 0; beq L1; b L2; L1: li rX, K`** is a pointer conditional
  expression whose true branch is the value itself:
  `f(t, kind ? kind : (void *)3)` (fn_80109180). With `u32` the compare is
  `cmpwi`.
- **`bne L; b end`** after a call result test is an early return with
  `||`: `if (!a() || b() == 0) return;` (fn_8011AB38). Nested `if`s give
  `beq end`.
- **`neg; or; srwi 31` interleaved with the epilogue restores** is
  `return f() ? 1 : 0;`; `return f() != 0;` keeps it before the restores
  (fn_800BE800).
- **Last `if (x) return 1; return 0;` merged into `mfcr/extrwi`**: write the
  repeated tests as a small `for` loop, which MWCC unrolls and keeps as
  branches (fn_80018A08, two axes: `for (i = 0; i < 2; i++) if
  (fabs(a[i] - b[i]) > th) return 1;`). `fabs` must be the intrinsic
  `__fabs` (double, then `frsp`).
- **`lbz; cmpwi rX, K`** (signed compare of a byte field) comes from
  comparing with an `s32`: `(s32)p->type == 0xe`, or an inline
  `HasEvent(s32 type)` with `p->type == type` (fn_800BF574, fn_800BE800).
- **Float constants:** prefer literals (`1.0f`, `16.666666f`); check_func
  verifies them by value. An `extern f32 lbl_...` load is scheduled
  differently from a pooled literal (fn_8005FA14). Exception: a multiply by
  a constant `0.0f` that the original keeps (`fmuls f2, f2, f1` with
  lbl_80369CB0 = 0.0) was a variable, not a literal: use the extern, a
  literal is folded away (fn_800AFCFC).
- **`-fp_contract on`** is now part of `cflags_game` (and check_func's
  defaults): the original game code has `fmadds`/`fnmsubs` (Bezier in
  fn_8011B204, fn_800B9C38), and no placed unit changes with the flag.
  The fepor units already had it.
- **String literals are rematerialised, extern arrays are not:** two uses
  of `""` reload `lis/addi` after a call, `lbl_X + 0x1c` is kept in a saved
  register. Matching the literal form needs the TU's whole string pool
  (fn_80114078 wants `"" ` at @stringBase+0x1c), i.e. the neighbouring
  functions in one file.
- **C++ copies:** passing a POD struct by value copies it with all loads
  first, then all stores, only in C++ (`fn_800DB7A4(self, t)` with a `const
  Trip &` parameter, fn_80116F84); C interleaves. A `Vec` copied with
  `lfs/stfs` has a user copy constructor (`Vec(const Vec &o) { x = o.x; ...
  }`), word copies are the implicit one (fn_80113658).
- **Strings (C++):** `src/game/fe_string.h` wraps the game's string class
  (ctor fn_800C9ABC, copy ctor fn_800C9B6C, dtor fn_800C9A60,
  assign fn_800C9758) in inline members, so `return String(lbl + 0x1c);`,
  temporaries `f(String(name))`, struct returns (`extern "C" String
  fn_X(...)`) and `s = other;` compile to the original calls. 83 unmatched
  functions below 0x80120000 use these; the auto-unit ones are done with
  it. The inline destructor makes MWCC emit a weak `__dt__6StringFv` copy
  into each object (see the header comment); fepor units cannot use the
  header yet because their C declarations of the same fn_ names conflict.
- **Callee widening, operand order:** `add r3, r0, r31` (second call's
  result first) is `{ s32 b = (u8)g(u); return b + a; }` with `a =
  (u8)f(u)`; `return a + (u8)g(u)` swaps the operands (fn_800BC5FC).
- **Unrolled loops:** `lwz; lwzu x7; addi rP, 4; addi rI, rI, 7; bdnz` is a
  plain `for (i = 0; i < 16; i++) if (a[i] != 0) return 0;` unrolled by 8
  (fn_800B2CCC, fn_800B2F20); the dead counter steps by 7. Two nested
  constant loops clearing arrays unroll the inner one completely
  (fn_800BE228).
- **Jump tables:** read `jumptable_X` with `dol_reader()` from
  check_func.py, group the case values by target and write the `switch`;
  check_func compares the table by value (fn_800B864C, fn_800BD638).
- **`lis r4, lbl@ha; lwzu r5, lbl@l(r4)`** is an *unsized* extern array
  (`extern T *lbl[];`); `[2]` makes it small data (`li rX, lbl@sda21`).
- **C++ temporaries passed by reference**: `f(u, g(&a), h())` with `const
  Item8 &` and `Item8 g(Item8 *)` constructs the return value straight into
  the argument slot; a named local `Item8 b = g(&a);` adds a copy
  (fn_800BA69C).
- **Locals initialised in their declaration** (`void *ua = f(a); void *ub
  = f(b);`) give the `mr r0, r3; mr r3, rX; mr r30, r0` shuffle after the
  first call (fn_800BBB58); declaration order of a pointer and a loop
  counter decides r30/r31 in many small loops (`Ev *p = ...; s32 i = 0;`).
- **Hand-written paired-single asm** (no stack frame, `psq_lu`, `ps_madds0`)
  is an `asm` function with `nofralloc` and labels (fn_8006D828); the
  assembler takes `psq_lu f6, 1(r5), 1, 7` (qr number without `qr`).
- **Ghidra drafts** for every function are in `../ghidra_c/<chunk>.c`
  (`tools/ghidra_fn.sh fn_X` prints one); useful
  for float-heavy and long functions where m2c gives up.
- **Byte-offset table access** `addi r0, rI, 0xc; lwzx` is
  `*(s32 *)(tbl + i * 0x14 + 0xc)` with `u8 *tbl`; `&tbl[i].xc` with a
  struct pointer gives `add; lwz 0xc` (sound table, fn_800B1B80).
- **Open:** `addi rX, rY, 0x0` for the address of the first member of a
  global (fn_80018E0C, fn_800895B8) is not reproduced by struct members,
  arrays, a local definition or C++; probably pooled statics again.
  fn_800B1BFC/fn_800B1C54 (`addi r3, r7, 8; stbx`) and the
  `mr r6, r5` strength-reduced IV of fn_80036DE0 are also still open.

- **Debug text print `fn_8001003C`** (0x8001003C, defined in
  `src/fepor/auto/text_8000D910.c`): canonical prototype
  `void fn_8001003C(s16 x, s16 y, u8 color, u8 mode, u8 flags, f32 scale,
  f32 angle, const char *fmt, ...);`. Evidence: the callee's `__builtin_va_info`
  word is 0x0602 (6 named GPR args, 2 named FPR args, variadic), every caller
  sets `crset cr1eq` (float args in registers), every non-constant x/y in the
  433 unmatched call sites is `extsh`/`lha`/a saved register, every
  non-constant color is `clrlwi 24`, and the callee passes color/mode/flags on
  to `fn_8018D900`/`fn_80007220`/`fn_800071D8`, which take `u8` (they mask at
  entry), without masking. Floats before the format string is the C order
  (the ABI does not fix it; arg order only nudges scheduling). Consequences for
  callers: a float coordinate is `(s16)f` (not `(s32)f`, which adds an extsh);
  a colour held in an int-typed local gives the original's `clrlwi` at the call,
  a `u8` local does not; `1.0f` passed as a named `f32` is `lfs`, the old
  variadic form gave `lfd`. Declarations inside `#pragma cplusplus on` regions
  need C linkage, or the call references `fn_8001003C__F...` (fn_8012F154).
  Left in the old form because the canonical order schedules worse:
  fn_8008B464 (text_8008A5AC, text_80089A28), fn_801B7B5C, and the
  text_801F196C copy of fn_801F690C.

## Opus 5.5 implicit arguments sweep (exact code: same bytes, honest C)

Made the C pass the arguments and use the results the original keeps in registers
(implicit_args DEF 167 -> 0, CALL 378 -> 1, RET 107 -> 8), with every exact function
byte-identical (tools/obj_baseline.py check after every batch). Lessons:

- **A linear scan underestimates arity.** Arguments read only after a branch (fn_801E4A60's u8
  in r4, GXSetTevAlphaOp's last two) were missed; implicit_args now runs a dataflow over basic
  blocks. Use *may*-defined sets, not must-defined: a register written on only some paths
  before a read is an uninitialised C variable (`for (...) last = p; last->x = ..`), not an
  argument, unless every write is `r = f(r)` (an argument used as induction variable, as in
  fn_800C32A4). Ignore writes in blocks that end in blr (the return value).
- **What r3 holds at a call** is, in nearly all exact code, either the previous call's result
  (`g(x); f();` -> `f(g(x))`, 156 sites), the caller's untouched parameter (also after branches:
  check with may-defined sets), or a pointer just tested (`if (p->x) f()` -> `f(p->x)`). Folding
  `g(x); f();` into `f(g(x))` and introducing `v = g(x); ... f(v)` never changed code here.
- **Return values that callers use**: a void function ending in `bl g` + epilogue returns g's
  result (`return g(...)`, same code); one whose r3 is untouched on every path returns its first
  parameter (constructors, `return this`); an empty function (bare blr) whose callers read r3
  is the identity `T f(T x) { return x; }`.
- **Prototype types can change the caller's code**: passing an s32 to a u8 parameter adds a
  `clrlwi` in the caller. Where the original has none, the caller's value was already u8 or the
  prototype said int; keep the caller's view (fn_801E4A60 as `(void *, s32)` in its callers),
  and check the callee's prologue (`sth r3` -> u16 parameter, fn_802509D8).
- **`()` in C++ means `(void)`**: `extern "C" M2C_UNK f();` inside `#pragma cplusplus on`
  declares no parameters; such lines are declarations, not calls (implicit_args now skips them
  and one-line declaration lists).
- **Merged fepor copies can get worse when only one copy is the matching one**: when an honest
  argument made a merged copy worse, copying the primary unit's version (with its pragmas,
  inside `#pragma push/pop`) fixed it (fn_80256DD8 in text_80256000: 86 -> 104 of 134 words;
  fn_801A2570, fn_800285EC in text_800233D0).
- Changing a wip draft's unprototyped m2c declaration to the real prototype breaks drafts that
  pass ints for pointers; keep `T f();` there (the calls already pass arguments explicitly).
- A failed compile leaves the old object: run ninja with `-k 0` and check `^FAILED` before
  trusting obj_baseline or report.json.
- **Too-few-parameter sweep** (`implicit_args.py --few`, 109 -> 16): nearly every flag was
  real; the classic shape is a wrapper whose C calls `g(x)` through a one-parameter local
  declaration while the original leaves r4.. untouched for g (`fn_8000CAF0(code, parent)` in
  proc spawners, String copies `fn_800C9B6C(&tmp, name)`). Unused trailing parameters are real
  too: fn_80122450's caller sets r5 that the callee never reads, so the prototype has three.
  False positives: struct returns (hidden r3), u64 register pairs (r4 skipped), and asm
  routines fed in f0..f7. Before believing a wrapper over-estimate, read the callee's own asm.
- **Narrow parameter types cost an extend at one end**: an `s16` parameter converted to an
  `s32` callee parameter gets an `extsh` in the callee (fn_80164A24); an `s8`/`s16` prototype
  makes a caller passing a `u8` value extend it (fn_80147B24). Keep the type both ends of the
  original agree on and note the different definition.
- `redecl.py --any --fewer` rewrites only declarations with fewer parameters than the new
  prototype, so C++ declarations taking `const String &` and correct ones stay; pass
  `--skip-wip` or revert wip files whose m2c calls pass ints for pointers (fn_8011E4B8).
- Merged fepor copies may keep an old buggy version of a function (fn_800E6E5C in four merged
  units called 21 constructors without the object pointer); a prototype fix that makes them
  fail to compile is the hint. Copying the primary's text in raised each copy 86 -> 488/541.

## Workflow notes

**Acceptance rule for changes (2026-11-29): equivalence beats the fuzzy score.** A change is
accepted when
- no exact function's bytes or relocations change (`tools/obj_baseline.py check`),
- `ninja` has no FAILED lines and `build/GFEE01/main.dol: OK`,
- and every function whose code changed either does not drop in score, or becomes (or stays)
  exact or equivalent: check_regs class `regs`, `sched` or `remat` (the classes of
  `tools/c_coverage.py` EQUIV_CLASSES; no new classes). A sched/regs version is closer to the
  original C than a higher-scoring version with a cast or statement the original doesn't have.

Run `tools/classify_equiv.py FILE` before `obj_baseline.py check`: the check accepts a drop
(prints `(equiv, accepted)`) only for functions that docs/EQUIVALENT.tsv lists with an
equivalent class. Score drops in functions that stay drafts are still violations.

- Several functions in one draft file (shared inline helpers): name the file
  after the first one and give each other function a stub draft
  (`/* in fn_X.c */`) so `place_m2c.py` puts the whole run in one split.
  Without the stub the split ends after the first function.
- `patch_fepor.py` accepts `.cpp` drafts (wrapped in `#pragma cplusplus on`)
  and retries with the draft's own declarations when dropping them fails to
  compile; declare externs inside the function body for fepor drafts, the
  units declare the same names with many different types.
- `place_m2c.py --max 80120000` limits placement to an address range when
  another agent works on the rest (the range above 0x80120000 is handled on
  the `sonnet` branch).
- Hand drafts that didn't match are kept outside the repo in
  `build/match/wip/`; the near-miss lists come from
  `build/m2c/results.tsv` (sorted by words differing).
- Open puzzle, several functions: the original keeps a constant such as
  `li r0, 2` in r0 while temporaries of a condition go to r3/r4
  (`fn_800A011C` and nine copies toggling a byte flag, `fn_80179284`,
  `fn_8017A7D4`'s base vtable in r7). Every spelling tried (int/u8/bool
  locals, inlines, ternaries, C and C++, GC 1.3.2 to 2.7) gives the
  opposite assignment.

## Sonnet round (0x80120000-0x80201FC4)

- The m2c pipeline only matches ~5 functions of this range; the rest are in
  `src/fepor/auto` units that `check_func --fepor` already reports as matching, or are real
  mismatches. `tools/scan` idea: run `check_func.py --fepor -v` over every `src/fepor/auto`
  file and grep `DIFF` to list functions that really fail (about 570 in 0x80110000+).
- Several fepor functions fail only because of a wrong float literal (`fn_801B657C` used
  255.0f/0.0f where the pool holds 192.0f/0.0f/8.0f; `fn_801EB98C` and four siblings store
  1.0f, not 0.0f). `check_func -v` prints `constant X but original has Y at ADDR`; read
  the pool with `tools/dolread.py ADDR N -f`.
- **Destructor chains** (`mr. r31,r3; beq; lis/addi vtbl; stw 0(r31); beq; ...; extsh. r0,r4;
  ble; bl fn_800C428C`) match with nested `if (p)` blocks writing the vtable at one offset
  each, then `if (f > 0) fn_800C428C(p);` (one family of 12 functions).
- **`x ? p : 0` followed by another null check** (`beq; bne; b` shapes): write static
  inline helpers `A(p){ if (p && p[0x60]==2) return p; return 0; }` and chain them
  (`fn_801DC070`, `fn_801DBFF8`). Plain ternaries and nested ifs give other branch layouts.
- `lbzx r0,r3,r4 / stbx` with `i*N+off` folded into r4: reassign the parameter
  (`i = i*0xe + 0x60; p[i] |= 1;`), a separate local gives `add`/`lbz 0(rX)`.
- Hidden pass-through arguments again: `fn_801DDDE8(a, b)` passes the untouched r4 on to
  its callee; a function with stmw/lmw needs `#pragma use_lmw_stmw on` in the file, and
  its parameter count must match (`fn_801DC150` has 7 params, r9 = the object).
- A 4-byte pair of s16 copied with `lwz/stw` is `s32` in C (`fn_801CE744`); the C++ struct
  copy form gives `lha/sth`.
- Virtual wrappers in C++: `struct B0 { s32 x0; s8 b4; }; struct O : B0 { virtual ... }`
  puts the vptr at 8; slot n is at offset 8+4n. Generate the dummy virtuals in a loop.
  `p->v2();` after `*(void**)(p+0x44) = vtbl` (vptr at 0x44, `u8 pad[0x44]`) loads the vptr
  through the argument register as the original does (`fn_80144A0C`).
- Still open: pooled-base functions (`addi r31,rX,@l` kept across several calls:
  `fn_801453F0` family, `fn_801DE274`, `fn_80183974` wants `addi r3,r31,0` for the first
  use), `fn_801D8C0C`/`fn_801DE3D8` register/epilogue order, `fn_8014589C` family (lfs
  scheduling), `fn_8013FC28` (4-byte struct kept on stack).

## Fable 5.2 round (below 0x80120000)

- **Pooled bases are extern structs.** `addi r31, rX, lbl@l` kept in a saved register with
  `lha 2(r31)`, while field 0 is read through a fresh `lis; addi; lha 0(r3)` and stored with
  `sth r0, lbl@l(r3)`, is a plain `extern struct { s16 a, b, c; ... } lbl;` larger than 8 bytes
  (fn_800BE968 family, lbl_8031FFC0 / lbl_802EF4C8 / lbl_80330708). No in-file definition needed.
- **`addi r3, r31, 0x0`** (first of several objects addressed from one base) does need the
  objects defined in the file: `static u8 lbl_80320040[0x20], lbl_80320060[0x20], ...;` gives the
  `...bss.0` base and objdiff still reports 100% (fn_800C2750). check_func does not verify bss
  targets (it prints a note).
- **String-literal pools:** every TU's pool starts with the same seven header strings ("-", "C",
  "B", "A", ...), which marks TU boundaries (pools at 0x8026EAA0, 0x8026EB70, 0x8026FC78,
  0x8026FDC0, 0x8026FE18). `tools/strpool.py ADDR LEN` dumps a pool as C literals; a
  `static void pool_(const char **p) { *p = "..."; ... }` in front of the function reproduces
  the offsets (`addi r4, r4, 0x128`), and check_func compares the strings by value. An unused
  `static inline` does not add to the pool; `pool_` is emitted as an extra function and must go
  when the neighbours join the file (fn_800BF9D8, fn_800AE694, fn_800B34B0).
- **Use C++ `bool` inlines** for `cntlzw; srwi 5; clrlwi.` and `li r0, 1 ... clrlwi. r0, r0, 24`
  flag shapes: `static inline bool Check(...) { return a == b; }` in a `.cpp` (C `u8` gives
  `extrwi`); it also gives `srwi. r0; mr r3, r0` for `r = f() != 0; if (r) ...; return r;`
  (fn_800BFB10, fn_800BFCA8).
- **Inline depth flips declaration order:** locals of a `static inline` take saved registers in
  the reverse order of the same code written directly in the function (`Ev *e; u8 *q;` direct,
  `u8 *q; Ev *e;` inside the inline; fn_800BE968 vs fn_800BEAC0).
- **A hoisted global base used twice comes first (r31); used once it comes last.** Open:
  fn_800BED64, fn_800BF1E8, fn_800BF32C have one use and still want r31.
- **Inline accessors on a global** (`static inline u8 G(u8 *g)`, `U(u8 *g)`) swap the saved
  registers of a parameter and a pointer loaded from the global (fn_800BF9D8).
- **Struct arguments by value** (`f(GXColor, GXColor, GXColor, GXColor)` with initialised
  locals) load the constants last-to-first; zero initialisers live in `.sbss2` (fn_800AEA74).
- **GX vertex writes** with one `lfs` per constant: `f32 z = 0.0f, o = 1.0f;` locals passed to
  `static inline` Pos/Tex helpers writing `*(volatile f32 *)0xCC008000` (fn_800C0CDC).
- `x & 0xff` and `(u8)x` as an argument to a `u32` inline parameter allocate differently
  (fn_800B26B0); `for (...; e++, i++)` vs `i++, e++` orders the two `addi` (fn_800B125C);
  `e->xc = e->x10 = v` stores x10 first (fn_800AF96C); a `u8` third parameter on the callee
  explains `mr r5, r4` passing an unmasked value (fn_800AFAFC).
- A loop ending in `b fn` with a 4-byte `blr` "function" behind it is one function: merge the
  symbols (fn_8001EEEC).
- `tools/perm/grid.py file fn spec.py [n] [w]` (product of textual alternatives) was the most
  useful tool this round; `w` writes the best variant back.
- Parked in `build/match/wip/`: fn_800BED64 (base register), fn_800188A4 (last
  `if (x == 1) return 1; return 0;` is merged into `subfic/cntlzw`), fn_800C1208/fn_800C1360
  (unroll factor and registers), fn_800C19E8 (`rlwimi` instead of `slwi/or`), fn_800B74AC and
  fn_800B7580 (`addi r7, r1, 8` this-pointer before an inline constructor).
## Fable round (upper range)

New helpers: `tools/fx.py fn_X` (source + diff of a function wherever it lives),
`tools/ck draft` (check a draft in `build/match/ok`), `tools/vt.py FILE FN OLD NEW...`
(try textual variants, `-w` writes the first match), `tools/pd.py FILE FN` (permute the
declarations between `/*ORDER*/` and `/*END*/`), `tools/strpool.py` (string pool padding),
`tools/vclass.py` (dummy virtuals), `tools/regress.sh` (compare a fepor unit with an
earlier scan).

- **Pooled bases are solved by defining the data in the file.** `addi r31, rX, lbl@l`
  kept in a saved register with `addi r3, r31, 0x28` uses (fn_801453F0 family) appears as
  soon as the objects are *defined* in the translation unit (initialised globals or
  statics), not `extern`. With six or more references MWCC addresses them from one base;
  a function with two references still uses `lis/addi` each (fn_801457B4 in the same
  file). `check_func.py` compares the defined data with the DOL by value, so write the
  real initialisers (`ProcCmd lbl_80292558 = { 0x2003, name, 0x201A, fn, 0 };`).
  `addi r3, r31, 0x0` for the first object is the same thing.
- **`.bss` is laid out in order of first use**, not of declaration. A pooled `.bss` base
  with offsets (fn_802003FC: `addi r29, r3, 0x50`) needs the globals defined in the file
  and a `static` function in front of the real ones that touches them in address order
  (`BssOrder_...`); an unused array is otherwise dropped or moved. Local `.bss`
  references are not address-checked by check_func, so check the offsets in the diff.
- **String pool offsets** (`addi r4, r31, 0x661`, or `lis; addi; addi 0x4d` for each use
  of a literal): the unit's string pool has to start like the original one.
  `tools/strpool.py BASE OFF -s [OFF2...]` prints a `static const char
  *StringPoolPad_BASE(void) { return "..."; }` holding the first OFF bytes of the pool
  (never called, but its literal is pooled first) and the literals at the offsets. Use
  real literals after it; check_func only verifies the first string of the pool, so read
  the literals with the tool instead of guessing them. Pools start with `"-\0C\0B\0A\0"`
  (a header inline), which marks translation unit boundaries.
- **Float loads scheduled before `stw r0`/other setup** (fn_80147548, fn_8013FC68): a
  struct/class parameter passed *by value* (`Vec3 v`, `Iter pos`; MWCC passes its
  address). The same code with a pointer or reference parameter schedules the loads
  later and assigns registers differently.
- **`(u8)` conversions after a branch** (`clrlwi` on the far side of a test,
  fn_8014589C): keep the wide value in an `s32` local and cast at the use
  (`s32 a = (s32)o->x38; ... f(0, (u8)a, ...)`).
- **`li r31, 0; mr r30, r31`** (a second zero copied from the first; five functions) is an
  inline function called with a constant `0` argument whose body also starts a counter
  at 0: `static inline void Clr(Obj *o, s32 v) { s32 i; o->x8 = v; for (i = 0; ...)
  o->s[i].x28 = v; }` called as `Clr(o, 0)`. A plain local (`s32 z = 0`), `a = b = 0`,
  compiler versions and flags all give two `li`. The copy goes from whichever zero is
  defined first; when registers come out swapped, wrap the whole body in the inline and
  permute the declarations (`tools/pd.py`).
- **4-byte point class**: `struct P0 { s16 x, y; }; struct Pt : P0 { Pt() {} Pt(s16 a,
  s16 b) { x = a; y = b; } };` is returned through a hidden pointer, copied as one word
  (`lwz/stw`) and not NRVO'd (`Pt r = a; r += b; return r;` keeps `r` on the stack,
  fn_8013FC28). Without the POD base the copy is `lha/sth` per member.
- **`beq L1; b L2`** after `cmpwi rX, 0` with a value selected: a one-case `switch`
  (`switch (k) { case 0: r = tbl; break; }`, fn_801CD508); `if` gives `bne`.
- **Constant last**: `(d - 1 + q->x60) / d` gives `add; subi` in that order
  (fn_8013E684); `(d + x - 1)` and temporaries reassociate to `subi` first.
- **`extsh. r3, r0` of a just-loaded `s16`** before a loop: an inline that takes the
  count as `s32` and copies it to an `s16` local (`Advance(Iter &it, s32 n) { s16 i =
  n; ...}`, fn_801D2AAC); list iterators advance with `while (i > 0)`/`while (i < 0)`
  loops inside `if (i >= 0) ... else ...`.
- **Decrement before a constant store**: `c[i]--; b[i] = 2;` loads `c[i]` first and
  doubles the index in place (`slwi r6, r6, 1`); the other order takes a new register
  (fn_80200270).
- `GBAGetStatusAsync`, `GBAResetAsync`, `GBAReadAsync`, `GBAWriteAsync` were only
  misnamed in symbols.txt (the sources already matched).

## Fable 5.2 round 2 (0x8011xxxx)

New helpers: `tools/cc.py file [fn]` (compile a snippet, print its code, for compiler
experiments), `tools/poolpad.py BASE OFF...` (a `StringPool_BASE` prefix function plus
`S_OFF` macros, so literals land on their original pool offsets in any order of use).
`tools/perm/lib.py` now scores with a difflib alignment (an inserted instruction costs 1
instead of shifting everything behind it).

- **Fresh auto-unit functions are far cheaper than the fepor near-misses**: most of the
  0x8011xxxx functions matched on the first or second draft, the 1-2 word fepor leftovers
  mostly did not.
- **`new T(args)` with temporaries** (two flag registers set to 1 after each temporary is
  built, destructors behind `extsb.` tests after the full expression):
  `((p = (T *)fn_800C42D8(size)) && (p = Ctor(p, args...)), p)` with `Ctor` an `extern "C"`
  function returning `T *` reproduces it, flags included (fn_801146BC, fn_80111AE8).
- **Split loop variables and sample declaration orders.** When several list loops in one
  function fight over r27-r31, give every loop its own `u`/`next` variables and try a few
  hundred random orders of all declarations with `grid.py` (`random.sample`); then merge the
  variables that the original shares (fn_8011ACFC, fn_8011A694, fn_8011A184).
- **`s8 v = p->field` (s8 field)** keeps the raw byte in the register and emits `extsb` at
  every use in a later block; `u8` locals with `(s8)` casts are extended once (fn_8011C018
  family, `tools/cc.py` experiment). `#define ABS(v) ((v) < 0 ? -(v) : (v))` gives the
  `subf.; bge; neg` branch form; an inline or a local `if (v < 0) v = -v` becomes
  `srawi/xor/subf`.
- **`li rA, 0; mr rB, rA`**: besides the constant-argument inline (fn_80036DE0,
  fn_800C8DCC: wrap the body in `Impl(..., 0)`), a loop in a `static inline` with a pointer
  argument set to `NULL` in the body gives it (fn_8011DDCC: `Free(o, NULL)`,
  fn_8011DB48: `Win *w = NULL; for (i = 0; ...)` inside `New(o)`).
- **Accessor inlines taking the parent object** (`Count(a->x188)`, `Get(a->x188, i)`) stop
  MWCC from hoisting the inner load out of the loop; pointer compares keep the operand
  order of the source, `u32` compares do not (fn_80036DE0).
- **Inline depth also flips stack slots**: a local/temporary pair (`Tag t;` copied for a
  by-value argument, two `Tag()` temporaries, three `String` locals) swaps places when the
  code sits in a `static inline` (fn_8011CA3C direct, fn_800C9ABC and fn_80117A94 inline,
  fn_80113298 `Tail(o)`). Empty tag classes need a user constructor (`Tag() {}`), otherwise
  MWCC copies a byte from `.sbss2`.
- **Virtual call order** (`lwz r12, 0x40(r31)` before `mr r4, r31`): the virtual takes a
  `bool` (`GetPosN(bool)`), not an `s32` (fn_80113F88).
- **`Vec qa(a = f())`**: a by-value copy of an assignment expression stores the copy first
  and the assigned object second (fn_80112E30). `return (a && b);` in a `bool` inline
  loads the `false` early (`li r6, 0` shared with a zero store, fn_8011CB6C).
- **Statement order vs. scheduling**: `lbl_80367110 &= ~2; flags = 0;` and
  `pressed = ...; lbl = b->x3a + 0x80;` are emitted with the store of the *second*
  statement first; try swapping two adjacent independent statements before anything else
  (fn_8011DDCC, fn_8011B78C). Float parameter position in the prototype orders `lfs f1`
  against the integer moves (fn_80113298).
- **Function-level statics** with guard bytes match as plain externs with the guard written
  out (`if (!guard) { obj.vt = ...; guard = 1; }`, fn_8011A4E4).
- **Epilogue order experiment** (`lwz r0` before `lwz r31` after a block of stores, 18
  functions in the game, e.g. fn_800283C8): with `#pragma peephole off` every function has
  `lwz r0` first, with the peephole on it only stays first after at most one store. The
  original has the peephole's copy propagation *and* `lwz r0` first; cause still unknown.
- Parked in `build/match/wip/`: fn_801136EC/fn_801137AC and fn_8011B204 (float register
  numbering only), fn_80119768 (2 words: `lbz r4; extsb r4, r4`), fn_8011C018 family (13
  words: second `ABS` not CSE'd, operand registers of the tie-break), fn_8003670C,
  fn_8010FDB8, fn_800283C8.
## Fable round 2 (upper range)

New helpers: `tools/unm.py [unit-filter]` (unmatched functions from report.json),
`tools/constify.py unit.c...` (tries pointer-to-const parameters on every failing function
of a fepor unit). `tools/patch_fepor.py` now retries with the draft's own declarations when
the first attempt compiles but does not match.

- **The game compiler is GC 2.5-2.7, not 1.3-2.0.** A load through a *pointer-to-const
  parameter* is scheduled ahead of stores, e.g. `lwz r31, 0x40(r3)` before
  `stw r30, 0x18(r1)` in the prologue, or `lha r5, 0x3c(r4)` before `stw r0, 0x24(r1)`.
  Only GC 2.5, 2.6 and 2.7 do this (1.3-2.0 and 3.0a3 do not), so it also pins the compiler.
  Declare the parameter `const T *` (a const member function in C++: `s32 get() const`,
  `virtual s16 v4() const`); the body may copy it to a plain pointer
  (`u8 *o = (u8 *)o_c;`) and the effect stays. POD structs passed by value behave the same
  (`Iter start, Iter end` in the list erase templates fn_8013BA08, fn_80193C3C,
  fn_801C1824, fn_80144D84). Matched with this: fn_8013CD90, fn_8017D52C, fn_80136CD4,
  fn_80136E80, fn_801AE1B0, fn_801CF5A4, fn_801CCED4 and five more found by constify.
- Because of that, all NonMatching fepor units are now built with GC/2.6 (as
  `check_func.py --fepor` always did), except `text_8005B760`, `text_8005B7A4`,
  `text_800C40F4` and the audio units. Before, check_func and the real build disagreed.
- **The audio library (0x8023C53C-0x80265430, MusyX) uses an older compiler**:
  fn_8024800C matches with GC/1.3.2 and not with 2.6. Check those units with
  `check_func.py --fepor --cc GC/1.3.2`; scans made with the default are not reliable there.
- **u64 flag tests share their zero** (`li r28, 0; li r29, 0x200; mr r30, r28` and
  `mr r27, r30` for a `u8 r = 0`): the 64-bit mask is an *inline parameter*.
  `static inline u8 Chk(u8 *unit, u64 m) { u8 un = 1; ... if ((*Flags(slot) & m) == 0)
  { un = 0; break; } ... return un; }` called with `0x200` (fn_801780B8, fn_801795D0,
  fn_8017762C with two masks). The final `? 2 : 0` wants enum constants and a negated
  test (`!Chk(...) ? A : B`).
- **`li r4, 0; mr r3, r4` in a clearing loop**: inline with a `u8 v` parameter called with
  0, and the element set through a *nested* inline without a local:
  `if (p->items[i]) Set(p->items[i], v);` (fn_80122780, fn_80122314). A local
  `q = p->items[i]` swaps the registers. Same for `Clr(void *v)` over a global table
  (fn_801D3BD0).
- **GBA**: `GBAGetStatusAsync`/`GBAResetAsync`/`GBAReadAsync`/`GBAWriteAsync` take the
  callback as a parameter in this SDK build; `GBAJoyBoot.c`, `GBAGetProcessStatus.c`,
  `GBAKey.c` and `__GBASetDelay` (end of `GBAXfer.c`) are written out and match. In
  JoyBoot the helpers get `&D54[19]` (F72) and `&D54[20]` (F95). The DSP blob
  `lbl_802A4E18` is still an extern, so `GBAKey.c` cannot be linked yet.
- `DBClose`/`DBOpen` sit in front of `DebuggerDriver.c` here.
- **Float constants again**: an `extern f32 lbl_...` where the original has a literal moves
  one `lfs` (fn_80126B34 10.0f, fn_80120FE8 1.0f, fn_80199D18 0.5f/45.0f).
- **Fully unrolled loops with `addi r3, r3, 0x10` after two iterations** are plain index
  loops on the byte pointer: `for (i = 0; i < 8; i++) if ((s8)o[0xec + i * 8]) o[0xec + i
  * 8] = 3;` (fn_801CFCB4, fn_801CFDD4). A separate element pointer gives `lbzu`.
- **Member address not CSE'd** (`addi r3, r31, 0x12c` twice): a `char name[]` struct
  member, `e->x12c`, not `(char *)e + 0x12c` (fn_801CF99C).
- **Rect helpers**: `Set(o, 4, 8, W(o) - 4, H(o) - 8)` and `Set3(&o->x86, W2(o) >> 1,
  H2(o), 0)` as inlines load all operands before the stores (fn_801D3A4C, fn_801CDFC8);
  with four `s16` locals and two calls, declare `w` and `h` as locals in call order and
  store x then y (fn_801CCED4).
- Parked in `build/match/wip/`: fn_8013FF94/fn_8013F038 (reverse-iterator search; body
  matches with `Search(RIter first, RIter last, ...)` by value, only the stack slots of the
  eight iterator copies differ), fn_801C44A4 (`mr r30, r31` for a strength-reduced offset),
  fn_801225D4, fn_801CDACC, fn_801D2B94, fn_801DF4A4, fn_80143570, fn_8013FDA0
  (`mr r4, r3` in a void function), fn_802632DC (MusyX: `stw` before `lwz` after
  `OSGetTick`, no compiler or flag tried gives it).
- Not done: fn_80183974 family (in-file data pool; the ProcCmd tables from 0x80295A00
  would have to be generated as initialisers), the remaining ~210 functions in auto units
  of 0x8013CED0-0x80201FC4 (about two of three small ones matched when written from asm
  this round), and the audio units.
## Opus 5.5 round (0x8014xxxx, 11 functions)

- **List insert with a hidden-pointer iterator return**: `Iter insert(List *, const Iter &pos,
  T *const &v)` (r3 = result slot, r5/r6 = addresses of stack copies) wants `Iter` as a non-POD
  class over a POD base (`struct I0 { Node *n; }; struct Iter : I0 { Iter() {} Iter(Node *) }`)
  and the position passed as `const Iter &`; by value it is copied twice. The stack slots of
  result and temporary came out swapped until the call sat in a `static inline Ins(o, Iter(e),
  p)` (inline depth again, fn_801400F4). `Node *n, *e; e = ...; n = e->next;` fixed the loop
  registers.
- **`a == b` of two call results** is evaluated right to left; the original order (left call
  first, `cmplw r31, r3`) needs `void *a = f(x); if (a == f(y))` (fn_80146BE4).
- **`fadds f30, f1, f0`** (parameter first) with a `0.5f` add: an `extern f32 lbl_...` constant;
  the literal gives `f0, f1` (fn_8014CBD8). Same as the earlier extern-vs-literal lessons, in
  the other direction.
- **`const` this pointer fixed load scheduling** once more: fn_80143BC8 went from 11 to 1 word
  with `const Obj *` and `virtual s32 v10() const`; the last word is the operand order of
  `add r0, r0, r6` (row * 32 + base), no spelling tried flips it (parked in `build/match/wip/`).
- Parked: fn_8013CED0 (three-level inline constructor, constant registers r7/r11 vs r5/r0, same
  with real virtual classes and GC 2.0-2.7), fn_80145F58 (`addi r0, r3, 4; mr r30, r0` for the
  table entry pointer after the call).
## Opus 5.5 round 2 (0x8011xxxx and 0x8013Fxxx, 7 functions)

- **Struct-returning calls used as a `const char *`**: `addi r30, r1, 0x1c` hoisted out of a loop
  and passed to the String constructor, while the callee gets a fresh `addi r3, r1, 0x1c`, is a
  call returning a struct by value whose array member is used: `String(fn_800C8D58(it).s)` with
  `struct Tok { char s[0x24]; }` (fn_8011D118). A local `char buf[]` filled by the call gives one
  shared address.
- **Chained assignments store left to right reversed**: `r.x = r.y = r.w = r.h = 0` stores `h`
  first (fn_8011D118: `stw 0xd8, 0xd4, 0xd0, 0xcc`). Placement `new` on a member adds a null
  check; write the chain instead of a member constructor.
- **`s == "lit"` on the String class**: `u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c,
  n);` (the `Cmp` inline of fn_801134EC). Calling `strlen(c)` inside the argument list gives
  `addi r4, S@l; addi r6, r4, 0x1c` instead of building the address in r6 (fn_80113030,
  fn_80113C84). Literals with the poolpad prefix, not `lbl_80273DF8 + off`, which is kept in a
  saved register.
- **String temporaries in an `if` condition** swapped stack slots with a later temporary until the
  condition sat in a `static inline bool Exists(o, s)` (inline depth, fn_80113C84). Same for list
  erase/insert in fn_8013FF00: a named `Iter t(n);` for the erase and an inline for the insert;
  every other mix of direct calls, inlines and temporaries swaps the result or argument slots.
- **Per-case inlines in a `switch`**: when each case copies the same value into a different saved
  register (`mr r30, r4` / `mr r29, r4`), write every case as `static inline void CaseN(Obj *o,
  s32 v)` (fn_8011FFE0). A `u8` parameter widened once at entry (`clrlwi r29, r4, 24`, the raw r4
  used for the table index) is `fn(Obj *o, u8 k0) { s32 k = k0; o->x44 = o->w[k0]; ...}`.
  `d + v - 0x40` gives `subi; add r0, d, r0`; `d + (v - 0x40)` reassociates to `add; subi`.
- **`Pt *f(Obj *, Pt *out, const Pt &p)`** (r3 passed on untouched, result stored through r4 and
  returned): an `extern "C"` function returning its out pointer, `*out = p - a; return out;` with
  an inline `operator-` returning `Pt` by value (two stack copies, fn_8013F6B8). MWCC puts a hidden
  struct-return pointer in r3 *before* `this`, so a real member returning `Pt` does not fit.
- New effect spawns with `new` temporaries are copies of fn_801146BC (fn_80114840: two in a row).
- Parked in `build/match/wip/`: fn_8011B310 (5 words: the `bool` flag gets r4 instead of r3;
  declaration orders, `bool`/`u8` inlines and an `Impl` wrapper tried), fn_8014017C (two 12-byte
  globals passed by value with a second copy each; with a non-POD `S3 : S0 { S3() {} }` the
  instruction count matches, only the four stack slots are ordered differently).
  fn_8011A7FC (0x33C, three-level inline constructor like fn_8013CED0) was not tried.
## Opus 5.5 round 3 (port prep: drafts to exact/equiv)

- **Rewrite pragma-hacked fepor near misses as plain C++.** Several fepor functions sat at 1-3
  words with `global_optimizer off` and hand-made induction variables; the natural code with the
  default optimiser matched at once (map-range visitors fn_8002A8CC..fn_8002AD04, fn_8002BD44,
  fn_8002C034: `for (s8 y ...) for (s8 x ...) if (m->dist[y * 64 + x] >= range) v->Visit(...)`
  in a `static inline`; the compiler makes the `li r28, 0; mr r25, r28` IV copies itself). Put the
  replacement into the unit with explicit default pragmas around it (`#pragma global_optimizer
  on` ... `reset`) and keep the unit's own pragma lines, so the state for the following
  functions does not change. Declare data externs inside the function bodies: the fepor units
  declare the same `lbl_` names with other types at file scope.
- **Unrolled early-return searches**: `for (i = 0; i < 4; i++) if (slot[i].on && slot[i].p) return i;
  return -1;` is unrolled by MWCC only with an `s32` counter (`s8` stays a loop). The unrolled
  `return 0` then copies a zero that is live anyway (`mr r3, r5` from `s8 bonus = 0`), the
  li/mr puzzle of the unit stat getters fn_8003A1E0/fn_8003A398/fn_8003A5B4.
- **Statement splits pick the operand order**: `sum = a + b; sum += c; sum += Bonus(o);` vs
  `sum = a + b + c` or `sum += Bonus(o) + c` changed the add operands and registers of the stat
  getters; try splitting/merging the additions before anything else.
- **A dead `b` after `b` in a switch compare tree** comes from an *empty case*: `case 7: break;`
  (fn_80015718, fn_800157DC; `case 2: break;` in fn_800498A4). MWCC builds the tree from the case
  values, so an empty case moves the pivot.
- **Post-increment**: `lwz rN, 0(r3); addi r0, r3, 4; mr rX, r0` right after a call returning a
  table is `s32 n = *t++;` (fn_80145EBC, fn_80146B10); `t + 1` or `&t->e[0]` never gives the
  `r0` detour.
- **Hoisted `extsh` of a parameter** used only for an int->float conversion while compares
  extend it again each time (`extsh. r0, r31`): the parameter is `s32`, compares use `(s16)t`,
  the conversion `(s32)(s16)t` (fn_801478D0 family).
- **Prototypes must agree with the definitions** (lessons from fepor PR #8/#9 review): declare
  callees as they are defined (`u16 FileCache_GetFlags(char *)`, `f32 fn_801660C4(...)`), never
  leave an argument implicitly in a register (fn_8003A778/fn_8003AFA0 dropped the `f32` that
  fn_801660C4 returns in f1 and fn_80165E90 takes as its third argument: the C compiled the same
  but was wrong), add an explicit `(u8)` cast where the target truncates a wider result
  (`(u8)Sound_PushGroup(...) == 1`), and keep pragma blocks minimal and tested one by one.
- m2c drafts often pass bogus extra arguments (`fn_8000D2BC(lbl + 0x94, lbl)`,
  `fn_800C0658(a, b, c, d)` for a `void` function, `fn_80023068(map, map, ...)`): check the
  callee's asm for which registers it reads before trusting a draft's call.
- **`li r4, 1; ... orc r3, r4, r3; srwi; subf; srwi. 31`** (branchless unsigned `<=` whose constant
  is also the initial flag) is `static inline u8 InPhase(u8 one) { u8 b = one; u8 t = lbl - 1;
  if (!(t <= one)) b = 0; return b; }` called with `1` (fn_80050C90, fn_8001F140, fn_80027F98).
  The constant-argument inline trick works for any shared constant, not only 0.
- **Hand-unrolled fepor loops**: a body written out ten times with a dead counter (`j += 9`) is
  a plain loop that MWCC unrolls itself (fn_800C3E54: `for (i = 0; i < 200; i++) if (t[i].a) n++;`).
- **`li r4, lbl@sda21` plus `lhz r0, lbl@sda21(r0)`** for the same object: an array whose
  element 0 is addressed directly and the others through the base (`extern u16 seed[3]`, the RNG
  of fn_8000CD88). A struct gives `lhz 0x0(r4)` for the first member.
- **Uninitialised locals in drafts**: fn_80136F2C compared `first == last` before assigning
  `last` (fepor draft); the list erase templates take their iterators by value (`ListIter
  start, ListIter end`), which also fixed the load scheduling.
- Some fepor units leave `#pragma inline_depth(0)` in effect (text_8000CD88.c): a replacement
  that relies on `static inline` helpers needs `#pragma inline_depth(4)` ... `(0)` around it.
- **`addi r0, r3, lbl@l; mr r31, r0`** before a loop: the original uses the global directly in the
  loop (`f(lbl, ...)`) and MWCC hoists the address into r31 itself; a local `base = lbl` copies it
  through r0 (fn_80130950).
## Opus 5.5 round 4 (drafts: near misses and semantic checks)

- **Read the 1-2 word diffs for semantics before chasing registers.** Several drafts that sat at
  1-2 words were real bugs: a statement placed inside an `if` that the original runs always
  (fn_801C44A4 cleared a pointer only when it was non-NULL; fn_8025EE34 divided by the length
  only when it was > 0, while the sqrtf inline returns `x` and the divide always runs), a `& 0xFFFF`
  that the original doesn't have (fn_8000D3EC), `(short)p != 0` for a pointer test
  (fn_800CB070), a wrong constant (fn_801B2A80, 0x108 for 0xE9). A changed branch target
  (`beq` to a different label) is the usual sign.
- `tools/check_equiv.py --args` over the drafts: the `x<y` reports are mostly registers that
  already hold the value (callee takes no args, `this` still in r3, STL tag/predicate
  arguments the callee ignores), but m2c drafts also miss real leading arguments:
  `fn_80147578(cue, 0x64, x, y, z)` (sound at a position) and `fn_800067BC(mode, a, b, c, d)`
  (easing) were called with the floats only. Read the callee's prologue to see which
  registers it saves.
- **`bne L; b end` for the last term of an early return**: `if (!a() || !b() || !c()) return;`
  (fn_8016A0CC; the draft used `while (...) goto done;`).
- **`beq L; b next; b L` inside a loop** (a jump over a jump, then the dead `b` into a `while`
  condition) is an *inline with early returns* called from the loop body: `static inline void
  Release(u8 *e) { if (A && !B) { ...; return; } if (e->flags & 0x1000) return; while (...) ...}`
  (fn_8005CF6C; needed `#pragma always_inline on` in that unit). Same idea for a pointer
  choice `if (f) { u = o->x34; if (u) return u; } return o->x30;` (fn_80052CA8).
- **Switch range and table**: a jump table that starts at a value no case uses has an empty case
  there. fn_80010770's table covers '#'..'y' because the text-control switch lists the same
  case labels as its sibling fn_80010B78 with empty bodies; with only the used cases MWCC built a
  compare tree. Map the original table (`jumptable_X` in `build/GFEE01/asm/*data.s`) to the
  case blocks before writing the cases.
- **Variadic prototypes with named floats**: fn_8001003C is `(s16 x, s16 y, s32, s32, s32, f32,
  f32, const char *fmt, ...)` (`lis r12, 0x602` in its va_list setup = 6 GPR, 2 FPR named).
  Drafts that declare it `(..., void *, ...)` and pass `1.0f, 0.0f` after the string get `lfd`
  of double constants (and the wrong argument order for a port). About 200 files still use
  other prototypes of it; not unified yet.

## Opus 5.5 round 5 (drafts: bugs found by store widths and argument registers)

- **GX FIFO writes keep their widths.** m2c types every `*(T *)0xCC008000 = v` by the value, so
  colour bytes became `f32` stores and floats `s8` stores (fn_8014B388, fn_801D0480), and the
  BP/XF register writes `0x61` + u32 / `0x10` + u16 + u16 + u32 all became bytes (fn_8006DFD8).
  Compare the store mnemonics of ours and the original (`stb`/`sth`/`stw`/`stfs` at
  `-0x8000(rN)`); write them as `*(volatile u8/u16/u32/f32 *)0xCC008000`. A multiset diff of
  store signatures `(mnemonic, displacement)` per function finds these quickly; most other
  differences it reports are indexed vs. displacement forms (`stwx` vs `stw 0x48`).
- **Pointer arithmetic on m2c's `s8 **` bases scales by 4.** `arg0 + (k * 12 + 0x90)` with
  `s8 **arg0` added 4x the offset (fn_801435E0). `check_equiv --strides` does not see this
  (the scaling is a `slwi` after the `mulli`); an extra `slwi R, R, 2` in our code is the sign.
- **Dropped stack stores.** m2c split a point `{x, y}` passed by address into two locals; the
  compiler dropped the store of the one not addressed, so the callee read an unset y
  (fn_80143BC8). If the original stores to a stack slot that ours never writes, check whether a
  struct was split.
- **Arguments left in r3** (`tools/implicit_args.py`). From the asm it computes which argument
  registers each function reads before writing (calls and tail branches count as reading the
  callee's arguments, iterated to a fixpoint; variadic functions count as none), then lists C
  definitions `T f(void)` whose original reads arguments and `fn_X()` calls to functions that
  take arguments. Typical shapes: wrappers `void f(void) { g(); }` that pass their argument on
  and return g's result (fn_80019E04 & co., fn_80016BDC, fn_8014D8FC: all three were also missing
  the result), and calls whose argument is the previous call's result
  (`fn_8000E0E4(fn_800BE728(i))`, `fn_800639B4(fn_800506E0(u, 0))`) or a pointer just tested
  (`if (x->x11C) fn_80199310(x->x11C)`). In exact code the bytes match either way, so fix the
  C and check that the objects stay identical (md5 of `build/GFEE01/src/**/*.o` before and
  after `ninja`). Read r3's reaching definition in the asm before choosing the argument.
- `check_func.py --fepor` and the build can disagree on which compiler a fepor unit uses
  (build.ninja: GC/2.6 for some units); `check_regs.py` and `draft_triage.py` take the
  compiler from build.ninja, so trust those for fepor units.
- An empty case can sit anywhere in the value set: for fn_80057AE0's `case 2/4/8` tree with a
  dead `bge` the missing value was 1 (a bit flag), not 3. Try the neighbouring flag values.
- Struct copies of `{s16 x, y}` are one `lwz`/`stw` in C but member-wise `lha`/`sth` in C++
  (MWCC's implicit copy assignment); write such drafts as C (fn_80143BC8).
- A function returning a struct by value whose fallback returns another function's struct
  result passes the hidden result pointer straight on (`mr r3, r30` before the vcall); an
  out-pointer version copies through a temporary. Keep the `Vec f(...)` form there
  (fn_801136EC).

## Opus 5.5 port-prep round 4 (near misses, leftovers)

- **Literal float arguments schedule differently from `.sdata2` externs, also in calls.**
  fn_8008B464's fn_8001003C calls only matched in the old floats-after-format order; with the
  canonical `(x, y, color, mode, flags, scale, angle, fmt, ...)` the externs `lbl_80369704` /
  `lbl_803696E0` were loaded before the format address. As literals (`1.0f, 0.0f`, the values in
  the DOL) the canonical order schedules like the original. Read the value with
  `tools/dolread.py ADDR 4 -f` before trusting an argument order that "schedules worse".
- **`lbz; extsb` before a vararg** is an `s8` field (`((s8 *)self)[0x19A]` for `%d`), not
  `(s32)u8` (fn_8008B464 then went 97.8 -> 99.3 %, regs).
- `tools/lit_sweep.py --in-funcs`: the old whole-file substitution also rewrote exact functions
  of the same fepor unit. Over all 518 draft files it helped 9 (fn_801673D0 89 -> 98 %, regs);
  two units got worse in report.json though check_func said better (check_func's fepor flags
  are not always the build's), so always confirm with obj_baseline.
- **A range check that MWCC keeps although it is always false**: `cmplwi rX, 0; bge` before an
  error print is MSL's `if (pos > str.size())` inlined with `pos = 0` (constant arguments of
  inlines are not folded into the compare). Write it as a `static inline` taking `pos` and call
  it with 0; fepor units with `#pragma inline_depth(0)` need `inline_depth(4)` around the
  function (fn_800DD598, sched).
- **A flag parameter tested with `cmplwi rN, 0` and no `clrlwi`** is a full word, not `u8`
  (fn_8025FFC8: callers pass `x != 0`); with `u8` MWCC masks it. Changing the prototype in all
  units left every caller identical. Element stores `p[i * 8] = a; q = p + i * 8; q[1] = b` give
  `add; stb 0(rX)`; a struct array `slot[i].key = a` gives the original `stbx` (exact).
- **Different-typed reads of the same byte are not CSE'd**: fn_801CDACC's test reads `s[0]` as
  `u8` through an inline while the copy reads it through the `char *` parameter, so the
  original reloads it (exact).
- **Index loops vs count-down loops**: `for (; count > 0; count--)` on an unsigned count gives
  `cmplwi; beq` before the ctr loop; the original's `cmplwi; ble` is `for (s32 i = 0; i < count;
  i++)` (fn_8024FCA8).
- **List splices**: in fn_801EA248 (list::sort) the original reloads `*node` for the second
  store but keeps the list head in a register: `last = list.prev; (*node)[1] = last[1];
  *last[1] = *node;` with `void **` links (sched; the draft cached `*node` and reloaded the
  head). Read which operand the second statement reloads.
- **SDK asm split by the analyzer**: fn_802067E0 + fn_80206808 are OSExec.c's `asm Run(entry)`
  (fralloc, ICFlashInvalidate, sync/isync, `mtlr entry; blr`, then an unreachable frfree).
  Two `nofralloc` asm functions reproduce both parts.
- Equivalent but lower objdiff score: fn_801E7FC0 becomes sched with `y1 = y + 1` (no `(s16)`
  cast, which the original doesn't do) but objdiff's fuzzy score drops 97.7 -> 96.1. Left as is
  in round 4; applied (both copies) in round 5 under the equivalence-first rule below.
- Still open after tries: fn_8025785C (three float-conversion temporaries in separate stack
  slots; no flag, inline or scope change separates them), fn_80183974 / fn_80184F20 /
  fn_80185830 (`addi r3, r31, 0x0` = proc scripts defined in the unit, needs their initialised
  data), fn_800BBA38 (return value kept in r3), fn_8024B5B0 (any loop form gets unrolled x2),
  fn_80040028 (`(x & 3) == 0` materialised with cntlzw), fn_801B14DC / fn_80181354 / fn_801CF044
  (an extra `extsh` or a second `lha` of the same s16 that the C version CSEs), fn_80261344
  (frsqrte sqrt with `fcmpo; beqlr`, probably asm), fn_8007982C (li/mr zero sharing again).
- Two more of the MSL range-check shape (fn_800DD948, all merged copies) and a compare operand
  order (`cur < total` vs `total > cur`, fn_8017BB94: `-ble`/`+bge` with swapped registers in
  the diff) became equivalent. (Round 5: all merged copies of fn_8017BB94 now use `cur < total`,
  including text_8017B908.c, whose objdiff score drops 0.08 % for it.) A scan of all draft diffs for complementary branch pairs
  (`ble`<->`bge`, `blt`<->`bgt`) finds the operand-order cases quickly.

## Opus 5.5 port-prep round 5 (control-flow bugs, call checks, equivalence first)

Rule change: equivalence beats the fuzzy score (see "Workflow notes"); draft bug fixes whose
correct control flow scores lower in objdiff are accepted too and listed in the commit
(`obj_baseline.py check --accept fn,...`): fn_80134988 (95.78 -> 95.39 %), fn_801C2AD0
(98.92 -> 98.86 %).

- **Branch targets are invisible to the usual triage.** draft_triage/check_regs normalise branch
  targets, so a draft with a statement on the wrong side of a `}` can look like a register-only
  difference (fn_80106290 was "0 ops, 0 args, other"). `tools/branch_targets.py FILE --only fn`
  aligns the instructions, maps every branch's target through the alignment and reports
  branches that land elsewhere than the original's. 20 of this round's 24 bug fixes came from it;
  the typical shapes:
  - code after an `if` placed inside it, or the reverse: fn_80134988 (closing render calls),
    fn_801B1218 (slide-in), fn_8018F6E8 / fn_8018F0CC (second column drawn in both cases),
    fn_8012B7DC (the button only picks the camera speed), fn_80106290 (a flag skips both loops),
    fn_8019F2D0 / fn_8019F4A8 (no refresh without an object), fn_8002F0D0 (a store done only
    after the callback, not on every exit);
  - **inline `new`**: `p = alloc(n); if (p) { ctor stores; p->vinit(); }` and the setup after
    it is *not* guarded (`mr. r31, r3; beq` to the setup, not to the end). m2c puts the setup
    into the `if` (fn_801AF48C, fn_80191CFC, placement new per element in fn_80109F88);
  - `break` vs `continue` (fn_80182CE4: an empty slot ends the scan), a last element that is
    handled after the loop too (fn_80167190: the NUL-terminated last line is measured),
    `b .` hang loops (fn_80014790: `for (;;) VIWaitForRetrace();` when the thread is
    suspended), operator grouping (fn_80104FC4: SJIS lead *and* trail byte), case sets taken
    from the wrong side of a compare tree (fn_800970C8), an else-if chain that the original
    continues (fn_801C2AD0: `return` inside the first branch instead of `else if`).
  Reports next to unaligned instructions or complementary conditions (`beq X; b Y` vs
  `bne Y; b X`) are false positives; read the original around the reported offset.
- `tools/call_check.py LIST`: callees and virtual-call vtable slots per draft. A constant shift
  of all slots means the local class view has extra leading virtual methods (fn_801CC844: all
  calls two slots too high); a single different slot a wrong method (fn_800D0C5C called setPos
  at +0x2C where the original calls slot 7 at +0x24). `lwz r12, 0x8(r3)` before the slot load
  means the vtable pointer sits at +8: put the data members first in the view
  (`struct Obj { u8 x0[8]; virtual ... }`, fn_801C2AD0). Extra `_savegpr_N` calls: below.
- **`p != NULL` vs `p != 0` in fepor units.** With `NULL` = `((void *)0)` MWCC sometimes compares
  against a register holding zero (`li rZ, 0; cmplw rP, rZ`) where the original has `cmplwi rP,
  0` or `mr.`; `if (p)` / `p != 0` give the original's code. A sweep over all drafts changed two
  functions a lot (fn_8005E644 88 -> 21, fn_801927DC 71 -> 40 ops); fn_8004ABD4 became exact
  with plain tests plus `*(u64 *)p & 0x40` for m2c's `a & 0 ^ 0 | (b & 0x40)` 64-bit test, and
  fn_801AF48C sched.
- **wip drafts and stmw.** `cflags_game` saves registers with `_savegpr_N` calls; most game
  functions use `stmw`/`lmw`. `#pragma use_lmw_stmw on` before the function helped 74 wip drafts
  (3 equivalent). In fepor units wrap it in `#pragma push` / `pop`; there the change renumbers
  the saved registers, so objdiff's word score can drop although fewer instructions differ:
  only 10 of 18 fepor functions were kept.
- **SDK fast-cast setup.** Four `M2C_ERROR(mtspr GQR2..5)` after `li r3, 4; oris r3, r3, 4` ...
  are `OSInitFastCast()`; `m2c_prelude.h` now has `M2C_InitFastCast()` (fn_8006C2A4: renamed).
  The remaining M2C_ERROR drafts (fn_80061A08, fn_80063614, fn_8006CF60) also use
  `psq_l`/`psq_st` conversions with custom GQR values and need inline-asm helpers. A draft
  that "called" `__builtin_mtspr` (fn_80124E58) now writes GQR5 with inline asm.
- Register forcing with fake parameters: `fn_80104E58` is `u16 (void)`; fn_8018F0CC and
  fn_8018F9E4 (and their copies in text_80198CA4.c) declare it `(s16, s16, s16)` and pass
  `w, a, tmp`; the honest call costs 5 more differing instructions. Fix when porting.
- An `(s16)` cast on an intermediate that the original keeps as `int` costs an `extsh` before
  the use (fn_80075930: `y - 0x3C` passed on as int). The same change made the sibling
  fn_80075A9C score lower in objdiff, so it was kept there: check each copy separately.
- Sweeps that found nothing this round: `(s16)(u16)` / `(s8)(u8)` double casts in drafts, data
  references other than float literals (the reference differences are `.sdata2` literals or
  `sym+off` spellings), vtable slots beyond the two fixed functions.
- `classify_equiv.py` run before `ninja` records functions that just became exact in their unit
  as `unplaced` (stale report.json); build first, then classify.
- Merged copies: `text_80198CA4.c` holds copies of many 0x8018xxxx-0x8019xxxx functions; fixes to
  a function must go to every copy (`c_coverage.definitions()` finds them).

## Opus 5.5 port-prep round 6 (second control-flow pass, GQR helpers)

Numbers: exact 8,112 -> 8,112, equiv 491 -> 493 (fn_800067BC sched, fn_801214A4 regs), draft
647 -> 645 of 9,250. 31 real bugs fixed in 26 functions (plus their merged copies); accepted
score drops for bug fixes: fn_801506AC, fn_801287C0, fn_8014E864, fn_8000ACE0, fn_80094CDC
(`obj_baseline.py check --accept ...`), fn_8011E12C (wip, word count).

- **Read every branch_targets report, also the small ones.** `tools/side_diff.py FILE fn --bt`
  prints each report with the number of aligned original instructions between the target ours
  maps to and the one the original wants. Gaps of 0-1 were mostly layout noise, but real bugs
  had gaps of 1-12 too (fn_800067BC: mode 9 fell through into mode 10; fn_800F0A3C: a test
  applied to one range only; fn_8007A524/fn_8007B1C4: `(u32)(m - 7) > 1` inverted). Large gaps
  are often whole blocks on the wrong side of an `if` (fn_80083F08, fn_801F3E60, fn_80189698).
  Shapes found this round, besides those of round 5:
  - **first empty slot ends the scan**: `if (*slot == NULL) break;` where the draft continued
    (fn_8010D384, fn_8010D984, fn_80094CDC); the original's `beq` goes past the loop to the
    `li rX, 0` of the not-found result;
  - **bit-flag selectors**: `switch (x & 7)` with cases 1, 2, 4 (3 is the default): drafts had
    `case 3` (fn_801506AC, fn_8014E864). Map the compare tree value by value;
  - **direction codes** 1/2/4/8 = x-1, x+1, y+1, y-1 (fn_801287C0 had 4 and 8 swapped);
  - **find_if results**: the end iterator is stored when nothing matches (fn_801E8920), and a
    later `while (bad(*it)) it = next(it)` loop was a single `if` in the draft;
  - **loops entered in the middle**: `goto` into the second test of the condition chain
    (fn_8017C4BC), a `case 1: goto retry` hidden as "default" (fn_8011E12C);
  - **switch tables**: a merged copy can carry its own wrong case labels (fn_800271C8 in
    text_800233D0.c: check_switch failed only there; relabelled from the correct copy).
- **Indirect calls through the object instead of the vtable.** `((void (*)(void *))*(u32 *)(o +
  0x28))(o)` compiles to `lwz r12, 0x28(o)`; the original has `lwz r12, 0(o); lwz r12, 0x28(r12)`.
  call_check compares slot offsets only, so it misses this; a chain check (load feeding the
  `mtctr` loaded from offset 0 of another register) found fn_801B9D94 and fn_800D0C5C (vtable
  at +0x40 of a sub-object).
- **Two names for one global defeat CSE.** fn_801214A4 tested `*(lbl_X + 0x4004)` and indexed with
  `*(b + 0x4004)` (`b = lbl_X`); with the same spelling in both the value stays in a register
  (regs-equivalent). A blind sweep that replaced later `lbl_X` uses with the alias variable
  "improved" eight drafts and was wrong in all of them (the alias variables were loop cursors
  or reassigned); such rewrites need a check that the variable is never written again.
- **GQR / paired-single code as inline-asm helpers** (fn_80063614, fn_8006CF60, fn_80061A08):
  `static inline f32 LoadQ5(register const s16 *p) { register f32 r; asm { psq_l r, 0(p), 1, 5 }
  return r; }`, `psq_lx` with a base and an offset register for `base + n*4 - 2` loads,
  `asm { mtspr 0x395, v }` for GQR5 (0x392-0x395 = GQR2-5), and a store helper that
  `psq_st`s into a stack temporary and reads it back (f32 -> s16/s8 with the GQR's scale and
  saturation). The GQR values are `((shift << 8) | type)` duplicated into the upper half
  (`g | (g << 16)`, MWCC emits the `rlwimi`); types 6/7 = s8/s16. The binary search inline of
  fn_80064F24 is the same search fn_80063614 uses. fn_80063614 went from 72 to 13 differing ops.
- `#pragma use_lmw_stmw on` helped six more wip drafts (fn_8006720C, fn_80070084, fn_800C2048,
  fn_80116FE8, fn_8013E9BC, fn_80144B60); in all ten fepor functions call_check still flags it
  lowers the word score (renumbered saved registers), as in round 5.
- Still open (tried): fn_8007A524 / fn_8007A8D8 (`slots`: the original has one more conversion
  slot and an unused 8-byte local; `stackpad` arrays are dropped by the compiler),
  fn_80129CA8 (the original reuses the `lis` register of a global for the next pointer),
  fn_800CE690 (a dead loop counter the original drops), fn_800F2ED8 / fn_8000ACE0 (li/mr
  copies), fn_80190A1C (extra `clrlwi` of a u8 before a compare).

## Opus 5.5 port-prep round 7 (rewrites of the large branch_targets reports)

Numbers: drafts 645 -> 645 (none became exact/equiv; the other agent's work moved exact/equiv
8,605 -> 8,605 = 8,132 + 473 at the end). About 25 real bugs fixed in 10 functions (plus the
text_80256000.c copy of fn_8025A3A4 and a prototype fix in three more wip drafts); no accepted
score drops. Fuzzy scores: fn_8014EFB8
84.7 -> 97.3, fn_8025E4E8 84.2 -> 96.0, fn_8012497C 64.7 -> 90.7, fn_8025A3A4 81.9 -> 85.6,
fn_80047B00 97.9 -> 99.7, fn_801CC844 87.3 -> 89.1, fn_80007B04 90.3 -> 91.2; wip fn_801208BC
206/217 differing words -> 4 differing rows.

- **Large report clusters were real.** All of round 6's "large" open reports hid bugs: switch
  cases breaking into the wrong join (fn_80047B00: cases 1-6 ran the assert, 7/8 skipped the
  projection; the jump table read with `tools/dolread.py ADDR N` maps every case), if/else
  halves that the draft ran both (fn_8025A3A4: "changed" vs "interpolate" volume blocks, three
  times), shared exits (fn_8025E4E8: removal / failed start go straight to the next node, the
  draft ran the fade and reset code), an early `return` written as `break`
  (fn_8012497C ran the list body with an uninitialised node). A cluster of reports with the
  same gap (fn_80007B04: four times 12) is one bug copied per pass: there `alpha == 0xFF` drew
  nothing instead of drawing unscaled.
- **Merged copies may already be fixed.** text_80256000.c's fn_8025E4E8 had the fixes the
  primary lacked (someone worked on the unscored copy); diff the copies before fixing and
  before syncing (`definitions()` + a body diff), and keep whichever version scores better in
  each unit: obj_baseline counts the copy's words too.
- **Rewrite from the asm when the draft is permuter output.** fn_8014EFB8 (`volatile unsigned
  long long` return, `new_var` temporaries, uninitialised pointers) went to 5 differing rows by
  writing it fresh: locals as separately declared named matrices *in reverse order of their
  stack offsets* (MWCC places the first declared local highest; one struct of all of them made
  MWCC keep member addresses in saved registers), GX FIFO writes as GXPosition3f32 /
  GXColor4u8 / GXTexCoord2f32-style inlines (the colour bytes are loaded before the four
  stores, in reverse argument order), and the unit's float literals as `extern const f32 lbl_`
  inside the function: a const extern is loaded once across volatile FIFO stores (a plain
  extern is reloaded, a literal `0.0f - x` folds to `fneg`).
- **Empty switch cases matter for the compare tree**: `case 0x6E: break;` / `case 0xD2:
  break;` for states the original lists without code (fn_801DB5B4, fn_801D8E80; both
  branch_targets reports went away). And the reverse in fn_801DB5B4: the draft's `default:`
  overwrote a field for values the original skips.
- **SDK fast casts**: `OSs16tof32(in, volatile f32 *out)` is the shape behind `psq_l; stfs`
  followed by `frsp` of the same register (the value is stored through a volatile pointer and
  reused as a double) (fn_8012497C, with OSInitFastCast on entry and GQR5 = 0x08070807 for s16
  with 8 fraction bits). A draft that converts the raw s16 is off by 2^scale.
- **Clamp inlines**: `v = 0x7F; if ((u8)x <= 0x7F) v = (s32)x;` with `x` a float converts twice
  in the original (two `fctiwz` stores); as a `static inline s32 Clamp7F(f32)` the argument
  registers are set before the computation as in the original (fn_8025E4E8).
- **Macro vs inline in fepor units**: a `static inline` with arithmetic was not inlined in
  text_80259E40 (inline_depth); the DSP ADPCM address `(s / 14) * 16 + 2 + s % 14` is a macro.
- Prototype `f32 fn_800067BC(s32, f32, f32, f32, f32)` in wip drafts: the unprototyped call
  passed the int->float conversions as doubles (`fsub` for `fsubs`); fixed in fn_801D8E80,
  fn_80142078, fn_8014246C, fn_8014953C (fn_801DCD3C and fn_801D15D4 pass ints and keep `()`).
- False positives this round (read, not bugs): fn_80181DF0 (switch layout), fn_80093708 (shared
  `return 0` through a zero register), fn_8015D240, fn_800B1720, fn_80068558 (loop forms),
  fn_801CC094, fn_800FF424 (shared store tails), fn_8005E12C (string compare loop rotation).
- Still open: the one-instruction near misses of round 6 (not retried); fn_8014EFB8 mode 0x400
  (the same code as the default mode gets other registers), fn_8025E4E8 (argument registers set
  before the first clamp), fn_8025A3A4 (600 register/schedule rows, but no branch reports
  left), fn_80014790 (the original reloads lbl_803671B0 in the else branch; swapping the
  condition order moves the difference instead).

## Opus 5.5 equivalent-to-exact round

Goal: turn equivalent (regs/sched/remat) functions into byte-exact ones. Numbers: exact 8,112 ->
8,134 (+22), equiv 493 -> 471, draft 645 -> 645 (exact+equiv 8,605 -> 8,605: every new exact
function was already equivalent). 16 came from pragma blocks, 6 from rewritten C.

Order of the work: `tools/pragma_search.py` over all 461 built equivalent functions (real unit
file from report.json, not the TSV's copy), then hand rewrites of the 1-6 row diffs, then the
new `tools/eqperm.py` permuter on the leftovers.

- **Pragma search wins easily over equivalents.** 14 of 461 became exact with one pragma block
  (mostly `global_optimizer off`, `global_optimizer on` + `optimization_level 2/3`,
  `opt_common_subs off`, `opt_propagation off`). The second variant set (`PS_SET=2`:
  switching the unit's own hacks back *on*, alone or as the full default set) over the
  remaining 425 found two more: fn_8018054C (all defaults) and fn_8014A3A8
  (`opt_dead_assignments off`). Both sets together: 16 of 461 (3.5 %).
- **push/pop vs `reset` do not mix.** A `#pragma push` / `optimization_level 2` / `pop` block
  inside a region that later says `#pragma optimization_level reset` changed the *following*
  functions of four merged units (the per-pragma stack keeps the pushed value, so the later
  `reset` restores the wrong level). There, set the pragmas and `reset` them right after the
  function instead (fn_8018054C: eleven pragmas set before and reset after, in reverse order;
  fn_8014A3A8, whose body ends with a stray `#pragma cplusplus reset`). obj_baseline catches
  this (following functions' word scores drop, even exact ones in merged units).
- **Reference parameters schedule the first load early.** A load from a parameter that the
  original places *before* the register saves / parameter copies (`lwz r0, 0x0(r4)` right after
  `stw r0, 0x34(r1)`) is the signature of a `const T &` parameter or a struct passed by value;
  with a plain pointer MWCC emits all `mr`s first. fn_800D5D04 / fn_800D6898 (MSL string:
  `const Str &str`) and fn_801FB220 (list erase: `Iter start, Iter end` by value, like
  fn_80136F2C) became exact. A C prototype with pointer types in the same unit makes the C++
  definition an "illegal function overloading": drop the unused prototype.
- **Narrow stores and the epilogue order.** fn_800283C8's `lwz r0, 0x14(r1)` was scheduled after
  `lwz r31` because an `s8` call result was stored through an `s8` field (an `extsb` the
  peephole removes later); storing it through a `u8` view (the callee still returns `s8`)
  gives the original order, without the unit's `peephole off` hack.
- **Plain index loops beat m2c's counted loops**: fn_8005CEC0 (`for (i = 0; i < 0x400; i++) if
  (tbl[i].used == 0) return &tbl[i];` twice) is exact; the draft's `ctr`/pointer pair was
  sched.
- **Addition order**: `text = (char *)arg0 + (index - 1) * 0x18 + 1` (fn_800C2E3C) instead of
  m2c's offset variable; the operand order of the final `add` follows the expression tree.
- `tools/eqperm.py score|diff|try|apply|perm FILE fn [BODY]` compiles the unit cut after `fn`
  with build.ninja's flags and counts differing instructions with registers (literal names
  normalised). `try`/`apply` swap in a replacement definition (the body file may carry its own
  pragmas, types and helpers). `perm` is a random hill climb (declaration/statement swaps,
  commutative operands, flipped compares, `!x` forms, split initialisers, integer types,
  `*(s8 *)` vs `(s8)*(u8 *)`). It found nothing exact in ~20 runs: the remaining differences are
  not reachable by local rewrites. `EQ_DEBUG=1` prints compiler errors.
- Merged copies were kept consistent: same pragma or body in every copy whose word score does
  not drop (compile each copy before and after with `eqperm.py score`). fn_800D6898's copies in the four
  merged units take `const Str &` too: fn_800D5D04 declares it in C++ against a forward
  `struct Str_800D6898;` and passes `(const Str_800D6898 &)str` (same code as the pointer).
- Better copies from merged units replaced the real-unit drafts of fn_800832C0, fn_8009B028,
  fn_801723E8, fn_80193668, fn_801E9E30, fn_801F99C4, fn_801FB5D8 (higher word scores; check
  `transplant`: compile the copy's body in the real unit and compare).

Classes that stayed equivalent (tried, no exact form found):
- **GXColor-style byte copies** (fn_80048E08, fn_80184578, fn_80058970): the original copies 4
  bytes through two alternating registers (`lbz r4; lbz r0; stb r4; lbz r4; ...`). C struct
  copies give one `lwz`/`stw`, C++ implicit copies use only r0, explicit temporaries get the
  right order with r0/r4 swapped.
- **One instruction scheduled one slot away** (`mr r4, rN` before a `lwz`, `li r3, 1` among
  32 stores, `extsb` placement): no source order, type, pragma or compiler version (GC 1.2.5n
  to 3.0a5.2 tested on four) moves it. fn_801964C8, fn_80196388, fn_80110094, fn_80251F24,
  fn_800DBAB8 (epilogue order without a narrow store).
- **li/mr zero copies (remat)** of strength-reduced loops (fn_800DFEFC, fn_8012B488): the
  natural index loop gives the right loop shape only with a second induction variable
  (`(s32)p + (i << 2)` for the erase argument) and then allocates the saved registers in
  another order.
- **Saved-register order of locals** (renamed/regs: fn_800E4454, fn_800E7B80, fn_8017B728,
  fn_8002BAFC, fn_8018D034): declaration order, `register`, types and statement order did not
  change the colouring.
- Recursion inlined by MWCC (fn_8024D3C4: three levels of the function itself plus the table
  search fn_8024C664, which our split puts into another unit, so it cannot be inlined here).

## Opus 5.5 equivalent-to-exact round 2

Numbers (whole tree, the drafts agent worked in parallel): exact 8,134 -> 8,144, of which 8 from
this round (all were equivalent); 6 by plain C, 2 by pragma blocks (plus fn_8014CB14, whose
wip file now compiles exact with a pragma but stays "unplaced" until it is ported).

- **`extern const` for read-only data** (`tools/const_sweep.py`, mode `c`): MWCC moves a load of
  a `const` object above stores, like a literal, so an `lfs` the original has in the prologue
  comes from an `extern const f32 lbl_` (sdata2) declaration. fn_8018C9CC, fn_80090C50,
  fn_80125818, fn_80175954 (and its two merged copies) became exact; every declaration of the
  symbol in the unit must agree (the tool rewrites all of them). 1 % of the equivalents, but
  ~20 % of the diffs move an `lfs/lfd K@sda21`: worth trying first on that signature.
- **`volatile` SDK globals** (mode `v`): fn_802632DC (AX DMA callback) stores lbl_80368B0C
  before it loads lbl_80368B18 only when *both* are volatile (one alone does nothing), the way
  its neighbour fn_80263394 already declared them. The sweep tries all, singles, pairs and
  all-but-one. In game code it found no exact match; partial "improvements" there were dropped.
- **`const T *` parameters** (mode `p`, plain, without the old `x_c` alias of constify.py):
  fn_80059C2C (`const u8 *alpha`) exact; fn_800072B0 (`const u8 *` x4) became exact only
  together with `#pragma global_optimizer off` (the first round had tried that pragma on the
  old prototype): run pragma_search again on functions a C change brought closer.
- **Pairs of pragma switches** (`PS_SET=3`: 66 pairs of SINGLES[4:] plus `optimize_for_size`,
  `opt_strength_reduction_strict`, `opt_pointer_analysis off`, `opt_unroll_loops`,
  `opt_vectorize_loops`) over all 467: two hits (fn_8009326C `opt_common_subs off` +
  `opt_propagation off`; fn_8014CB14 `opt_strength_reduction off` + `opt_common_subs off`).
  The extra switches changed no output in the samples.
- **`#pragma scheduling <cpu>` is dangerous**: 601/603/604/8240 give other schedules (750, 7400,
  740 = the default; 403/505/602 = 603), but `scheduling 821` loops forever in GC/2.6 and
  `scheduling 601` in GC/1.3.2. A 120 s timeout writes wibo_guard's WIBO_HANG marker, which
  stops every compile on the machine (including other agents' builds) until it is deleted;
  the processes were ordinary endless loops (killable), not the kernel hang. Not in PS_SET=3.
- **The instruction diff is not the classifier's metric.** const_sweep's `--partial` variants
  lowered eqperm's row count but raised check_regs' word count for 7 functions (e.g.
  fn_8018FC58 2 -> 56 words, fn_8001C284 1 -> 28) and the report score for 3 more; those were
  reverted. Check `classify_equiv` words and obj_baseline before keeping a partial change.
- Tried without success: operand order / temporaries for fn_800ADEB0's `mullw` (MWCC
  canonicalises both orders), clean rewrites of fn_80099AD0 and fn_800FB868 (worse), literal
  zero/one constants in fn_8026341C (register choice of `li 0`/`li 1`), eqperm perm (200-300 s)
  on fn_80055DC0 and fn_80104E68.
- Tool notes: `const_sweep.py [--apply [--partial]] FN... | --from-list F`, `CS_MODES=cvp`,
  `CS_J`; on --apply it syncs merged copies where nothing in the copy's unit gets worse.
  Never `open(path, "w").write(f(open(path).read()))`: the open for writing truncates first.

## Opus 5.5 port-prep round 8 (drafts to exact/equivalent)

Numbers: drafts 645 -> 612 of 9,250 (33 promoted: 3 exact — fn_80109A54, fn_80050E80 in
their units, fn_80068D84 byte-exact in its wip file (`unplaced`) — and 30 equivalent);
exact+equiv 8,605 -> 8,638 (the equivalent-to-exact agent's work in parallel moved
functions from equiv to exact). Real bugs fixed: fn_8005C8D8 (bit-0 release on the wrong
side of the 0x800 test), fn_8024946C (voice update skipped unless `fn_802616F4() == 0`),
fn_80060060 (recursed with NULL instead of the child at +0x74), fn_80068D84 (TEV stage table
read as bytes). No accepted score drops outside equivalents.

- **Run classify_equiv over all draft files first.** fn_8014EFB8 (remat) and fn_8007A524
  (slots) were already equivalent; only the TSV lacked them.
- **pragma_search over every draft** (both variant sets, -j 4-5; the drafts list, not only
  the near misses): 21 drafts became regs/sched with one pragma block (global_optimizer
  off/on + optimization_level 4, scheduling off, opt_common_subs off, opt_propagation off).
  Nine of the 21 came from drafts with more than 8 differing ops. Watch out: `--tsv` appends,
  so a killed and restarted run lists winners twice; `--apply-from` then wraps the function
  twice (check the diff for doubled `#pragma push`).
- **m2c goto chains in wip drafts are inlines.** The r8005F84C model drafts
  (fn_800606BC, fn_800608AC, fn_800609DC, fn_80060060) walk the parent chain at +4 until a
  field is set, once per field, as `if (p == NULL) { v = 0; } else { v = p->x; if (v) ...
  else { p = p->parent; goto loop; } }`. One `static inline u8 *FindInherited(u8 *node, s32
  off)` (while loop, `return v;` inside) called per field gives renamed/sched; unused
  lookups stay as bare calls (the loop is not dead code for MWCC). Statement order inside
  strength-reduced copy loops matters (`dst += 0x30; i++; bone += 0xF4;` as written in a
  while loop), and `x->f -= d` (compound) reloads the field where `x->f = x->f - d` reuses the
  register (fn_80060060).
- **Writing the wip draft fresh from the asm** (not editing m2c output) worked for small
  wip drafts: fn_800C1360 (two texels per pass, `for (j = 0; j < 0x20; j++)` inside a
  do-while: MWCC unrolls a 64-pass loop x8, the original's ctr = 0x20 means the source did two
  per pass), fn_8006FE44 (a `switch (*p) { case '\n': ...; default: ... }` gives `beq; b`,
  an if/else gives `bne`).
- **Zero shared with a later variable**: `li rN, 0` used both for stores of 0 and as the
  initial value of an offset/flag that the original assigns later (fn_8013A39C: the flag is
  zeroed inside the block, not at its declaration -> remat; fn_80068D84: the callback loop
  indexes `tbl[i]` instead of keeping a separate byte offset, and the zero stores then share
  the offset's register -> exact).
- **`li` vs `clrlwi` at calls**: mode values kept in u8 locals get a `clrlwi` when passed to
  an s32 parameter; the original's `mr` means s32 locals (fn_8006CAD4, remat).
- **Index the global, don't copy it**: fn_80050E80 `fn(lbl + i * 0xA0)` instead of `p = lbl;
  ... p += 0xA0` (the copy went through r0) is exact. The same rewrite did *not* help when the
  loop reads through the pointer (fn_800C4384, fn_80102810, fn_800F2ED8: the address stays in
  a local and keeps the r0 detour; open).
- `EQ_BLIND=1 tools/eqperm.py score|diff|try|perm` ignores registers: the right objective for
  drafts that should become regs/sched. A 75 s blind perm over the 85 closest drafts found no
  equivalent (best results 1-3 ops away); the hand rewrites above did better.
- branch_targets over all drafts still had unreviewed real bugs (fn_8005C8D8, fn_8024946C,
  both with a clear "two branches swapped" or "skip condition" shape). fn_80011EDC's report
  (switch default vs `case 9`) is equivalent code; the restructured switch lowered the
  word count, so it was left as is.
- Tried, still open: fn_8001D070 (kind coalesced with the u64 test's zero register),
  fn_800A2FC4 / fn_80040B78 (`addi r0, i, K; lbzx/stbx` vs MWCC's `add; lbz K`), fn_8025E4E8
  (const float reloaded for the second compare), fn_801E7D18 (u8 field reloaded after the
  compare; `opt_lifetimes off` reloads it but changes other registers), fn_80054C14 and
  fn_800E81A0 (`beq; b` shapes of a chosen-pointer `if`), fn_80190A1C (clrlwi of a u8 before
  `== 1`), fn_801D2C30 (an `extsh` of the s16 cursor before the unsigned clamp).

## Opus 5.5 port-prep round 9 (drafts to exact/equivalent)

Numbers: drafts 612 -> 596 of 9,250 (16 promoted: 7 exact — fn_800FF424, fn_801AA064,
fn_801B67D0, fn_801B6BE4, fn_801B70C8, fn_8024C5CC, fn_80257224 — and 9 equivalent —
fn_8003DDF8, fn_8004A864, fn_80090AA4, fn_800CED88, fn_800F0A3C, fn_80120354, fn_8012CA6C,
fn_8014DA88, fn_80256C14). All 16 by C rewrites; const_sweep supplied the first step of two
(fn_8004A864 `const u8 *color`, fn_80120354 `volatile` lbl_80367A58). No unrecorded
equivalents this time (classify_equiv over all 470 draft files changed nothing). Real bugs:
fn_8004A864 converted x with `xori 0x8000` (the low half; wrong for x >= 0x10000),
fn_80098E9C's copy in text_80098E9C.c stored 0.0f where the original stores 500.0f
(lbl_803697DC), and text_80098E9C.c called `get_280`, a name that only exists as a static
helper in text_8009A0A4.c (undefined symbol at link time). No accepted score drops.

- **const_sweep with `EQ_BLIND=1 CS_MODES=cvp` over all drafts** (612 functions, ~25 min at
  CS_J=6) found no direct promotion, but its partial winners are worth reading: a variant that
  removes most of the blind diff points at the real source (fn_80120354 79 -> 7 rows with one
  volatile flag global; the rest were a `for` loop and a word index). Re-check each partial
  winner with check_regs before keeping it; most stay "other".
- **`(s8)p[k]` casts vs `s8` struct fields.** Reading a signed byte as `(s8)map[9]` gives
  `lbz r0; extsb r0, r0; mr rN, r0`; the same load through a struct member declared `s8` gives
  `lbz rN; extsb rN, rN` (the value is built in its final register). fn_801B70C8 (map bounds at
  lbl_802CA518+8..0xB), fn_800FF424 (cursor and unit position structs) and fn_800F0A3C (cursor
  byte at +0x100) were exactly this; fn_8003DDF8 became sched with the same struct. Scan for
  ours-only `mr rN, r0` rows right after an `extsb r0` (side_diff) to find more; ~100 drafts
  still use `(s8)x[k]`.
- **Inline what the original inlined.** tools/call_check.py's "extra callee" lines are often
  helpers MWCC inlined in the original: fn_80257224 (vid list search + root, fn_80255FB0) went
  exact, fn_80256C14 (voice take, fn_80256628) and fn_8014DA88 (free slot, fn_8014DC04) regs.
  Copy the callee's body as a `static inline` next to the draft (the callee usually lives in
  another unit, so `-inline auto` cannot do it).
- **Event-script scans are one inline per command kind.** fn_801B67D0 / fn_801B6BE4 each scan
  the command list twice for the last argument of kind 0x27 / 0x28; as open-coded loops the
  value went through r0 (`extsb r0; mr r28, r0`). A macro that generates `static inline s32
  ScanArg27(u8 *p)` / `ScanArg28` (switch with `case 0: goto done; case kind:` so the compare
  tree matches; a variable `kind` cannot be a case label) made both exact.
- **Table searches with a shared `return NULL`**: fn_801AA064's `if (fn_80105BC0(...))
  { for (...) if (key == e->key && e->handler) return e; } return NULL;` as one inline (the
  outer test inside it, the key as `s32` parameter) is exact; with the test outside the
  inline MWCC emits a second `li r3, 0`.
- **Index the global** (round 8) again: fn_8024C5CC `slot = &lbl_8034D4B8[i]` on a slot struct
  is exact where the walking pointer copied from the global went through r0. It did not help
  fn_80028724 / fn_8000D048 (global address in a saved register under `global_optimizer off`,
  every declaration/assignment order tried) or fn_8010BEB8.
- **`addi rX, rY, 0x0` instead of `mr`** (fn_80183974, fn_80184F20, fn_80123988, fn_80185830)
  is not a source-form problem: exact neighbours show it when the referenced objects are
  *defined* in the same unit (MWCC addresses them from one section anchor, offset 0 for the
  first). Our drafts only declare that data, so these stay one word off until the data is
  owned by the unit (a split/data question, not C).
- Small forms that mattered: `s32 index = (s8)field` instead of a u8 local tested with `!index`
  (fn_8012CA6C, cmpwi vs cmplwi), an array member at +0x38 of a struct (`page->x[i]`) for
  `add; lha 0x38` instead of `lhax` (fn_8012CA6C), `idx4 + 4` / `idx4 + 6` instead of
  `offset + 2` (fn_800CED88), declaration order of two loop variables (fn_80090AA4: `x` before
  `i` swaps their saved registers), dropping `(s8)` casts on an `s8` call result (fn_80090AA4).
- Tried without success: fn_801EE76C (one `mr r28, r30` copy of a new'd object; a C++ class with
  inline constructor and operator new, nested member constructor and inlines did not produce
  it; the other rewrites raised the report score but lowered obj_baseline's word count, so they
  were reverted), fn_8009542C (an argument computed before `off += 8`; the unsequenced draft
  expression was replaced by two statements, same code), fn_801EA430 (list erase inline: the
  `bne; b` layout comes with a different register order), fn_80075A9C (MWCC reassociates
  `a + (y - 0x3c)`), fn_8000BE54 (the original keeps a dead `i*8+j` counter), fn_80256974
  (offsets from a second anchor lbl_80359710).
- Ideas not finished: check_func's "constant X but original has Y" lines find wrong float
  literals (the fn_80098E9C bug), but the pairing is by position, so misaligned drafts report
  noise; a per-function multiset of literal values (ours vs original) would make it a sweep.
  text_8009A0A4.o (all exact) still emits `get_280` out of line (`static`, not `inline`): dead
  code in the object, harmless for the DOL check but wrong for linking.

## Opus 5.5 equivalent-to-exact round 3

Numbers (whole tree, the drafts agent worked in parallel): exact 8,144 -> 8,169, equiv 494 ->
485, draft 612 -> 596. 18 of the new exact functions come from this round (all were
equivalent, all plain C, no new pragma), plus fn_80060060 (wip, byte-exact, `unplaced`).
Pragma blocks: equivalent functions with a push/optimizer/scheduling hack right before them
went from 237 to 167; about 110 functions lost one or more blocks (pragma_strip below),
every one still equivalent.

- **Implicit and fake arguments were the best lever (13 of 18).** The drafts often call a
  callee with the wrong argument count and let the bytes match by accident:
  - *missing* arguments: the original passes a value the C leaves in r3/r4 (often the
    caller's own parameter or a field loaded for a compare just before). fn_8018B060
    (`fn_8000C188(self)`), fn_80099994 (`fn_8004FC70(unit, mode)`: the `lha r4` of the
    mode was the "lha r0 vs r4" diff), fn_80103200 / fn_8018D864 (twins:
    `fn_8002C6F4(obj, x, y)` with the callee declared `(void *, s8, s8)` like the callers'
    parameters; s32 parameters add `extsb`), fn_80090990 (`fn_80093DA8(unit, item)`).
    Read the asm window before the `bl` (what last set r4-r6) and pass exactly that.
  - *fake* arguments: a prototype with more parameters than the callee reads (and than its
    definition has), used to force a register: fn_800067BC's s16 in fn_8007D7F8,
    fn_8009127C's third argument in fn_80196388 / fn_801964C8, fn_80164E78's in
    fn_8017312C, fn_800BF1E8(void) in fn_800F8868, a fifth 0.5f to
    fn_80007790(f32 x4) in fn_80161AA8. Round 1 listed fn_80196388 / fn_801964C8 as
    "one instruction one slot away, hopeless": the fake argument was the cause.
    tools/arg_sweep.py drops such trailing arguments automatically (arity from
    implicit_args.py --json). When dropping one makes the score *worse* the original really
    sets that register (an unused parameter of the real prototype: fn_80261E6C's r6,
    fn_800DF41C's f1, fn_800FB918's r6): keep it.
  - Same pattern left in *exact* code (not touched, only equivalents were in scope):
    fn_800067BC declared `(s32, s16, f32 x4)` in text_8007D638.c and text_80088F8C.c,
    fn_80007790 with five floats in fn_8016070C.
- **Declaration order of locals does change the colouring** when two values are born in
  the same block: the four icon-slot setters fn_800C29E8 / fn_800C2AE0 / fn_800C2BBC /
  fn_800C2D74 became exact by declaring the `flag` before the slot offset (and before the
  colour bytes). The round-1 note "declaration order did not help" was about saved
  registers of long-lived locals. A front/back/pairwise declaration sweep (scratch
  `decl_sweep`) over all 370 equivalents with <= 40 words found only partial gains
  (fn_8003DDF8 30 -> 11 rows, fn_80057020 55 -> 28), none exact.
- **Small source shapes that fixed single rows:** `x += K` instead of `x = K + x`
  (fn_80188EF4: operand order of the fadds), a struct global with four byte members instead
  of a byte pointer (fn_8004DDB8, like its neighbour's `struct Color`), the three
  sdata2 floats passed straight as `extern const` call arguments instead of copied into
  locals at the top (fn_80186E10: const_sweep could not see them through the locals), the
  "any key == 4" scan as a `static inline` returning 1/0 (fn_80060060), and the source order
  of a loop's four increments (fn_80090990: try all 24 orders, it is cheap).
- **Pragma hacks that do nothing.** Many fepor blocks set what the unit already has
  (`optimization_level 4`), or switches the function does not react to (`use_lmw_stmw on`
  with few saved registers, `opt_lifetimes off`, `dont_inline`); fn_8002A784's block only
  undid two stray `global_optimizer off` lines above it. tools/pragma_strip.py removes a
  `push ... pop` block or `set` / `reset` pairs when tools/classdiff.py finds no function of
  the unit worse (classes and word counts of every function) and the function's own word
  count does not rise; run it again after C changes (fn_800F8868 lost its
  `scheduling off` only after the fake argument was gone, and became exact). A removal can
  lower the objdiff fuzzy score while lowering check_regs words (fn_801E6CEC 99.3 % -> 81.5 %,
  sched 10 -> 2 words; fn_80009EB0 96.2 -> 91.7, 19 -> 2): accepted as equivalent-to-
  equivalent, but note it if the function is near an exact match by other means.
- const_sweep (modes cvp) over all 494: no exact; the partial hits (fn_80060060 28 -> 8)
  were worth a look by hand. pragma_search (PS_SET 1/2/3) over the 105 functions whose C or
  pragma context changed this round: nothing exact. eqperm-style compound-assignment
  site sweep and "inline a local copied from a const lbl_" sweep: no exact.
- Tool notes: `tools/classdiff.py SRC VARIANT [FN]` (OK/BAD with the changed classes);
  `tools/pragma_strip.py [--apply] --tsv|FN:FILE...`; `tools/arg_sweep.py ARITY.json
  [--apply]`. Copies: after changing a definition, replace it in every merged copy when the
  copy's unit does not get worse (several copies went `other` -> exact this way,
  fn_800F8868 in four merged units).
- Still open (tried): fn_80008C24 (GX vertex colours: the bytes are loaded once and the
  registers come out reversed; locals in other types/orders, GX-style macros: no),
  fn_8026341C (AX init: volatile pairs get 7 -> 4 rows, the `li 0`/`li 1` registers stay
  swapped), fn_80052FB0 (Vec copy loaded z, y, x), fn_8007386C (two bitfield clears: the
  bitfield form reloads the byte, the original keeps it with `clrlwi`), fn_80024DE4 /
  fn_801A31C8 / fn_800268A8 (`lbz r0; extsb rX, r0` vs `lbz rX; extsb rX, rX`),
  fn_80251F24 / fn_800DBAB8 (epilogue `lwz r0` one slot), fn_8014DA88 (`add` operand order
  with a s64 division).

## Opus 5.5 port-prep round 10 (call arities, float and integer constants)

Numbers (whole tree, the equivalent-to-exact agent worked in parallel): drafts 596 -> 590.
Promoted by this round: fn_80258888 and fn_801E4540 exact, fn_80129CA8 regs, fn_801B2A80
and fn_8017EE3C sched. Real bugs fixed in 37 drafts (below); accepted score drops, all bug
fixes: fn_8002C9A0, fn_80034130, fn_800351FC, fn_8004CACC, fn_800F0F90, fn_8002EB54.

- **Missing arguments (tools/call_arity.py).** Calls with fewer arguments than the callee's
  arity (implicit_args.py --json), checked at every `bl` in the original: 23 non-wip drafts
  and 10 wip drafts passed too few. The value was almost always already in the register:
  the caller's own parameter (fn_800271C8 `fn_80053AE8(name, proc)`, fn_8002EB54
  `fn_8000CAA0(name, parent)`, fn_800DDE28, fn_800E81A0, fn_801EE0C8 `fn_8000C188(self)`
  after a jump table, fn_801EFDC8), a value loaded for the compare just before
  (fn_800AA89C / fn_800F9178 / fn_800FC6B0 / fn_8010B01C `fn_8009339C(unit, *slot)`,
  fn_8003EAE8, fn_800ACD18, fn_80034130 / fn_800351FC `fn_80034068(unit, kind, value)`), a
  loop bound (fn_801506AC `fn_80064F24(keys, frame, count)`), the coordinates computed for
  the index (fn_8002C9A0 `fn_8002134C(map, x, y)`, fn_800F0F90 `fn_8001F85C(.., oldX, oldY)`),
  the caller's float parameters (fn_8004CACC `fn_80023068(map, x, y)`), or the previous
  call's result (fn_801C2AD0 `fn_8000C60C(fn_801090C0(..))` x3, fn_801E2620 / fn_801E3CA8
  `fn_800EC1F8(buf)`, main `fn_8000CF4C(OSGetTick())`). Most fixes do not change the code
  (same registers) but the port would pass garbage; a few lower the fuzzy score slightly.
- **Fake arguments in drafts (arg_sweep over drafts):** dropping trailing arguments the
  callee never reads made fn_80258888 exact (`fn_80262154(u32)`) and fn_80129CA8 regs
  (`fn_800558D8(void *)`); 8 more drafts lost a fake argument without a score drop. Keep only
  the drops that obj_baseline accepts: the arity is **under-counted** for vtable thunks that
  forward their arguments through `bctrl` (fn_8005AC24: dropping its r4-r6 lowered four
  drafts), for callees that read an argument after a jump table (fn_80022DAC reads r5 in a
  case) and after `bl _savegpr_N` (fn_8025A14C). The eqperm diff score and obj_baseline's
  word count disagreed for about half of the candidates; obj_baseline decides.
- **Float constants by value (tools/float_check.py).** Multisets of lfs/lfd values, ours vs
  original; silent over all equivalents. Real bugs: fn_801B2A80 / fn_801EBBB8 (an inlined
  menu-object constructor stores 1.0f at +0x28..+0x30, the drafts 0.0f; fn_801B2A80 became
  sched), fn_8002EB54 (`lbl_80368E00 + x` read the int-to-float magic double as an f32:
  176.0 instead of 0.5f), fn_8017EE3C (two `fn_8000770C` calls with their six float
  arguments shifted and the 16.0f height missing; now sched). Non-bugs it also shows:
  `-(3.2f)` folded where the original negates the loaded constant (fn_800EF364), `(s32)216.0f`
  folded where the original converts an sdata2 constant at run time (fn_801B7B5C; using the
  extern lowered the report score, reverted), `0.0f * x` folded away (fn_801B3378: multiply
  by the zero extern lbl_8036B0C4 instead, score up), and reload counts (tag `counts`).
- **Integer immediates (tools/imm_check.py)** has the same shape for li/cmpwi/ori/mulli/...;
  50 drafts differ, mostly strides (m2c `f32 [index * 12]` vs the original's 0x30-byte rows)
  and switch bounds: fn_80006B18's alignment is a `switch (arg2)` with cases 0/1/2 (cmpwi 3
  bound), not `if/else if`.
- **branch_targets --loose** reports branches where only one target is aligned. It found
  fn_801E4540: the original calls `fn_8000C070(obj, 3)` after `if (obj) { init }` (also with
  a NULL obj), the draft only inside the block; moving the call out made it exact. The
  remaining ~650 loose reports are mostly loop-rotation and ternary layouts (checked:
  fn_8008BA80, fn_80160F00, fn_8007EAD8, fn_801EE76C, fn_80006B18's strlen loop).
- Tried without success (add to the open list): fn_800D764C / fn_80260BE4 (the original
  keeps a dead loop counter `addi r3, r3, 1` inside an unrolled 32-word clear; s32/u32/
  int/long counters, pointer increments, do/while, nested j loops, `<=`/`!=` bounds: no),
  fn_80180928 (call result through r0 under `global_optimizer off`; new local in every
  declaration position, block-scoped temp: no), fn_800ABE74 (`lhax` vs `add; lha 0x0`; six
  spellings of the two s16 loads give the same code), fn_8003AA40 (`(s8)(a - b)` through r0),
  fn_80028724 (channels address through r0: all 6 assignment orders x 2 declaration orders,
  register, struct global, global_optimizer off; best 6 rows), fn_801E91E8 (`li r8, 0`
  position), fn_800F2ED8 (loop pointer from the global through r0: separate init, reversed
  for-init, register, block-local pointer).
- `use_lmw_stmw on` for the ten drafts whose call_check shows extra `_savegpr`/`_restgpr`
  made half of them worse: the original saves fewer registers there (individual `stw`), the
  difference is the register count, not the pragma.

## Opus 5.5 equivalent-to-exact round 4

Numbers (whole tree, the drafts agent worked in parallel): exact 8,169 -> 8,181, equiv
485 -> 479, draft 596 -> 590. 10 of the new exact functions (fn_8024BC58, fn_8009EAB4, fn_80197F5C, fn_800913D4, fn_80091518,
fn_800915E8, fn_800916B8, fn_80091788, fn_80045C68, fn_80024DE4) come from this
round (all were equivalent, all plain C, no new pragma; one `scheduling off` hack family and
one useless pragma pair removed).

Leftovers from round 3 (exact bytes unchanged, obj_baseline):
- fn_800067BC is declared `(s32, f32 x4)` in fn_8007D638 and fn_80088F8C (the fake s16 is gone).
  fn_8016070C is not exact (a draft at 80.6 %): its fifth 0.5f to fn_80007790 is fake (f5 is only
  a scratch register holding 0.5f). Dropped on Enzo's call (2026-11-29) for correct C, accepting
  80.63 -> 80.59; fn_80161778's copy of the same fake argument was dropped too (same words).
- fn_80261E6C (a draft) has the real `(s32, s32, s32, s32 unused, f32, f32, f32)` in its
  definition and all ~150 copies/prototypes (callers already passed r6). fn_80193B60 is
  `(void *, s16 *, s16 *, s32)` and passes r4-r6 on to its base constructor fn_8017A000
  (154 units).
- text_8009A0A4.c: `get_280` is `static inline` (the dead out-of-line copy is gone; obj_baseline
  reports the removed symbol, nothing else).

What worked:
- **Call arguments, again (tools/arity_check.py).** It lists for every call in the equivalent
  functions MORE / FEWER / ARGS against implicit_args.py's arity (`--ctx`: what the original last
  wrote into each missing register before the `bl`). The arity undercounts floats and unused
  parameters (GX setters, struct returns: most MORE lines are real parameters), so read the asm.
  Wins: fn_8024BC58 (a fourth fake float to fn_80261E6C; both copies exact), fn_800FFA78 (the
  object as fn_801848D8's fifth argument, `mr r7, r3`), fn_800498A4 / fn_802614CC (arguments the
  C left in r4 / r3; same code).
- **Callee prototypes from the exact definition (tools/sig_sweep.py, `--file` for file-scope
  ones).** m2c's guessed parameter types (s8 coordinates, u8 modes) add or move extensions:
  fn_8009EAB4 exact (fn_801E0B48 takes s32), several closer.
- **MWCC evaluates call arguments right to left.** m2c hoists a call result into a temporary
  (`t = A(x); B(..., C(y), t)`), which looks harmless because the calls stay in order, but the
  temporary changes the register allocation. Five bonus-stat popups (fn_800913D4,
  fn_80091518, fn_800915E8, fn_800916B8, fn_80091788, plus their copies in text_80090480.c
  which went other -> exact) became exact with `snprintf(..., fn_8001D070(unit, 0),
  fn_8001D2C8(unit), ...)` and the real prototype of fn_8000D910 `(u8 *, u8)` (the drafts passed
  a fake third argument to get r5); their `scheduling off` blocks were compensating for exactly
  this. tools/tmp_sweep.py folds such temporaries (single folds, then all chains): fn_80045C68.
- **`*(s8 *)(p + k)` instead of `(s8)p[k]` / `(s8)*(u8 *)(e)`** (tools/s8_sweep.py, per site and
  all together): fn_80024DE4 exact (listed hopeless in round 3), fn_800F3860, fn_800F5504
  (sched 88 -> 69 words), fn_800FC170 (renamed 26 -> 12), fn_8012CA6C closer. The cast loads
  the byte unsigned and sign-extends a copy; the signed lvalue builds the value in place.
- **`x = v + y` instead of `v += y; x = v`** (fn_80197F5C): the compound form makes the fadds
  write v's register; the original wrote a new one. Round 3's `x += K` win was the opposite
  shape: try both.
- **Parameter aliases (tools/alias_sweep.py).** `self = arg0;` copies get their own saved
  register; renaming the parameter: fn_801A47B0 regs 20 -> 3, fn_80250E48 23 -> 12,
  fn_8005F12C, fn_801225D4 closer. Careful: the eqperm row count is not the objective
  (fn_801C9170 went 48 -> 23 rows but sched 1 -> 21 words); every sweep now requires the
  function to become exact or keep its class with fewer classifier words. The second mode
  (a local holding a global replaced by the global) only helped by single words.

Tried without success: pragma_search (PS_SET 1-3) on the ten functions that came closest
(fn_801A47B0, fn_800F3860, fn_8012CA6C, fn_801225D4, fn_80250E48, fn_800FFA78, fn_8017EE3C,
fn_8005F12C, fn_800FC170, fn_800498A4): nothing exact; the global-alias mode gave fn_801A7794
and fn_8026386C one word each; register-order of the inlined-constructor family (fn_801BB7E0, fn_80171374,
fn_801761F8, fn_801B0AEC, fn_801723E8, fn_801BA47C, fn_80193344, fn_8019477C: the derived
vtable's `lis` is scheduled early in ours); fn_80010770 / fn_80010B78 (`mr r4, r6` for a shift
that starts as a copy of a zero), fn_800E5DEC (`mr r4, r5` for a colour reset to 0x80),
fn_8017AF30 and the other `li`-vs-`mr` zero copies; fn_80104xxx SJIS readers (byte order of
`(hi << 8) | lo`), fn_801E38E0 (`lis` order of two labels).

Tool notes: all new sweeps print `score a -> b` (eqperm rows) and OK/BAD from classdiff with the
words rule above; `--apply` writes. They copy the whole file to build/match/<sweep>/<fn>/: never
copy that back after another agent may have edited the file (apply with `--apply FN` instead).

## Opus 5.5 equivalent-to-exact round 5

Numbers (whole tree, the drafts agent worked in parallel): exact 8,181 -> 8,188, equiv
479 -> 475, draft 590 -> 587. All 7 new exact functions come from this round (all were
equivalent, plain C/C++, no new pragma): fn_800116F0, fn_801976A4, fn_800E4F30, fn_8025D9A4,
fn_80057020, fn_8019933C, fn_800DD948, plus their merged copies (fn_800E4F30 x4,
fn_8025D9A4 x1, fn_800DD948 x4 went from equivalent/other to exact in those units). About
30 more equivalents lost classifier words (largest: fn_8008B464 48 -> 18, fn_801976A4 53 ->
exact, fn_8026386C 37 -> 5, fn_801959FC 37 -> 9, fn_800FEC9C 23 -> 11, fn_80129CA8 21 -> 14).
One hack block removed: fn_800EBD78's `push / scheduling off` (now plain C++, still sched 1).

What worked:
- **Folding temporaries, wider (tools/fold_sweep.py).** Round 4's tmp_sweep only folded a call
  result into the next expression statement (24 candidates over 479 functions). fold_sweep
  also folds declarations with an initialiser, expressions without a call, and into the
  head of the next `if`/`while`/`switch`/`return`; `--far` folds into a single later use
  anywhere (kept only if the result is exact), `--assign` turns `v = e; if (..v..)` into
  `if (..(v = e)..)`. ~500 variants: fn_800116F0 exact (`PSMTXScale(m, 1 / o->v9(),
  1 / o->v10(), 1)`: right-to-left argument order again, v10 is called first), and the
  starting point for fn_801976A4.
- **Declaration order, systematically (tools/decl_sweep.py).** Greedy hill climb over the
  top-level declarations (split one per line; names with an initialiser keep their order):
  move to front/back and adjacent swaps; `--full` tries every position and every pair,
  `--from-folds` starts the climb from each fold of fold_sweep too. Exact: fn_800E4F30 and
  fn_8025D9A4 directly, fn_801976A4 after a fold (fold 53 -> 4 rows, then `alpha` before `h`).
  `--full` brought fn_80057020 (7 -> 1) and fn_800DD948 (10 -> 1) close enough to finish by
  hand. Round 3 said declaration order rarely matters: it matters a lot once the C is right
  otherwise; rerun decl_sweep after every other fix.
- **Virtual calls written as function pointers (scratch r12scan: count `lwz r12` and `mtctr`
  in ours vs the original).** A vcall loads the vtable into r12 (`lwz r12, vptr(rX); lwz r12,
  slot(r12)`); a draft that calls `((fn)vtbl[k])(obj)` loads the vtable into another register
  first. fn_80057020 exact with a local class `{ u8 pad[0x2C]; virtual u8 v0() = 0; ... }`
  (the vptr sits where the first virtual is declared; slot byte offset = 8 + 4 * index) and
  `#pragma cplusplus on` around the definition (`extern "C"`), plus `var_r27 + mid - 8`
  (MWCC reassociates `a + (b - 8)` into `(a + b) - 8`, the original computed b - 8 first: the
  flat sum gives that). fn_8019933C exact: slot 14 returns a Vec by value (hidden result
  pointer in r3, `this` in r4); `const Vec &v = obj->GetPos(0);` binds the result without the
  copy that `Vec v = obj->GetPos(0);` makes. fn_800EBD78 / fn_80151D50 got real vcalls too
  (same class, and fn_800EBD78 lost its scheduling-off hack: with real vcalls, the
  parameters used directly instead of `name`/`path` copies, `GetBuf()` returning the
  pointer and `delete stream` it is sched 1 without it).
- **Pre-decrement inside the address** (fn_800DD948, vector erase): `last = (String *)data +
  --count;` loads the data pointer before the count store; `newCount = count - 1; count =
  newCount; last = data + newCount` stores first.
- **Better merged copies (tools/transplant_sweep.py).** Transplanting each merged copy's
  definition into the primary file: fn_8026386C (13 -> 5), fn_801959FC (32 -> 9),
  fn_80180084 (2 -> 1). The eqperm score and the classifier words disagree here (fn_801959FC's
  copy scores worse rows but fewer words): the sweep classifies every copy.
- **Smaller sweeps** (all print OK/BAD with the classdiff words rule): scope_sweep.py (move a
  declaration into the innermost block that uses it: fn_8004022C, fn_80133C74 closer),
  type_sweep.py (other integer types per local: fn_8007386C 4 -> 1, fn_800EE72C; note `s32`
  is `long` and `int` is not the same type for MWCC's colouring), sub_sweep.py (a regex
  substitution inside every equivalent: dropping `register`, `x = x op y` <-> `x op= y`:
  nothing).

Tried without success:
- The 8007xxxx text-popup family (fn_80075930, fn_80076A88, fn_80078AB8, fn_80075C78,
  fn_80078224, fn_80075178: `fn_80166AE8(obj->v21() + x, obj->v22() + y, fn_8000E0E4(msg),
  arg1)`, all under `scheduling off` / `global_optimizer off`). Nesting the calls fixes the
  schedule but the adds come out `add r3, x, call` (ours) vs `add r3, call, x`; temporaries
  fix the adds but copy the string through r0. Operand order, types (s16/s32/int, casts),
  inline wrappers for the vcalls, an inline draw helper: no. fn_80076A88 is 2 rows away
  without its pragma.
- fn_8015160C (vptr at 0x40, two vcalls): in C++ mode the optimizer drops the three initial
  stores of `vec` (dead in our C); the original keeps them, so the real code is different.
- fn_800D06BC (four struct-returning vcalls): converting needs C linkage for ~10 local
  prototypes that clash with differently typed file-scope ones; not finished.
- fn_8013B254 (`addi r0` vs `addi r4` for `field += 8`), fn_80187D70 (`add r30, r30, r3`),
  fn_800ADEB0's `mullw` (again), fn_8007386C's `lwz r3, 0x190(r3)` (reads the parameter
  register although a saved copy exists; aliases: no).
- pragma_strip over every function changed this round: nothing more to strip.

Tool notes: decl_sweep/fold_sweep/scope_sweep/type_sweep/sub_sweep/transplant_sweep compile
only up to the end of the function for scoring (later functions cannot change it; ~10x faster
on the big merged units), write variants to build/match/<sweep>/<fn>/ and never apply: copy
the function back with a definition-level replace, never the whole file (the drafts agent
edits the same files). eqperm.find_def returned a bogus span when only prototypes follow a
match (fixed): merged-copy syncs must skip files that only declare the function.

## Opus 5.5 port-prep round 11 (draft sweeps by fuzzy score, uninitialized variables)

Numbers (whole tree, the equivalent-to-exact agent worked in parallel): exact 8,181 -> 8,188,
equiv 479 -> 475, draft 590 -> 587 (exact + equiv 8,660 -> 8,663). Promoted by this round: fn_80013778 sched (`*(s8 *)(arg1 + 0xd)`), fn_800C8A9C remat
(index the global instead of a local copy), fn_800776A0 regs (call arguments nested, see
below; its hunk went into the other agent's commit 7b597688). Real bugs fixed in about 25
drafts (below).

- **The sweeps of equivalent-to-exact round 4 over the drafts (tools/draft_sweep.py).** It runs
  tmp_sweep / s8_sweep / alias_sweep / sig_sweep unchanged with the draft list of
  build/c_coverage.json (tools/fnrows.py, wip files skipped). Two lessons:
  - **Score drafts by objdiff's fuzzy match, not by eqperm rows.** The first pass used eqperm's
    instruction count; obj_baseline then showed 18 of the ~55 "improved" drafts with a lower
    report score (the s8 "all sites" variants and global aliases moved registers). fnrows now
    compiles each variant and runs `objdiff-cli diff -c functionRelocDiffs=none` (that is the
    setting report.json uses: without it the CLI scores 87.68 % where the report says 88.57 %).
    With that score nothing the sweeps applied dropped.
  - **Never overwrite a file another agent may be editing**: the sweeps write the whole file,
    so fnrows.safe_write refuses (and stops the sweep) when the file changed since the variant
    was built. Use `eqperm.py apply FILE fn BODY` (function only) for hand edits.
  Results: about 50 drafts closer (alias: index the global, parameter instead of copy; s8
  lvalues; one tmp fold each in fn_80041514, fn_801B3378, fn_801B3DC8), sig_sweep gave callee
  prototypes their exact definitions' integer widths where the score did not drop.
- **Call arguments right to left, again.** fn_800776A0 (`fn_80166AE8(x + o->v21(), y + o->v22(),
  menu->getStr(), proc)`: the call order getStr, v22, v21 is exactly right-to-left evaluation of
  the nested arguments; the temporaries of the draft cost an `mr r0` under global_optimizer
  off) became regs.
- **Uninitialized variables (new tools/uninit_check.py: clang -Wuninitialized over the draft
  files, with MWCC-isms massaged away).** Real bugs: fn_80099094 (a permuter `new_var` used in
  the else branch where the original passes the (s32) float in r30), fn_800581A4 (`context`
  never assigned: it is arg0), fn_801506AC (`record` read before `record = track + offset`),
  fn_80264D88 (permuter garbage: the accumulated value overwritten, a tap never loaded; the
  original is hand-written asm with addc/mcrxr, rewritten from it: a phase carry consumes two
  samples) and its sibling fn_80264BF0 (coefficient index is `rotl(phase, 7) & 0x7F0`, the draft
  dropped the rotated-in bits). Not bugs: copies of empty tag structs (allocators, comparators,
  fn_801E4D54's initA/initB), and fn_80107874's `n`/`a` on the sp8 == 0 path, which the original
  leaves uninitialized too. ~60 files still do not get through clang (C++ regions mixed into
  functions, MWCC asm); exact/equivalent code is reported as `other` (Impl_800C8DCC's tag `t`).
- **Stack vectors as separate scalars (new tools/stack_vectors.py).** m2c declares sp24, sp28,
  sp2C as three locals and passes &sp24 to a function that fills a Vec; the neighbours are
  written only because MWCC lays the locals out contiguously. Fixed: fn_80083F08 (sp24/sp28,
  report 90.6 -> much closer, 146 -> 574 words), fn_8025D328 (sp1C/sp20/sp24: 87.6 -> 92.8 %),
  fn_8004B588 and fn_80125BB0 (the three C_MTXLookAt vectors), fn_8004CACC (two fn_80060F70
  vectors as one f32[6] at the original offsets; fn_80060F70(r28, 1, &sp124) wrote 12 bytes
  into a 4-byte local), fn_80181C40 and fn_801B1ED4 (s16 pairs).
- **Argument-order and type bugs** that call_arity cannot see because the count is right:
  fn_801B1ED4 passed `fn_8014027C(self, &pos, 0, y)` for `(self, panel, &pos, 0)`, every
  argument one register early; fn_801E2620's serial seed is a u64 (`CARDGetSerialNo(0, &serial);
  serial += OSGetTime(); serial += VIGetRetraceCount() * 123`), the draft added the halves
  without carry and passed a fake third argument (88.6 -> 90.5 %).
- **Fake arguments by kind (pointer/float/int count of the prototype vs the exact definition and
  the callee's asm arity).** Real fakes removed: fifth floats to fn_80007818 (fn_8007B1C4,
  91.4 -> 92.5 %) and fn_80009D74 (fn_80139084), fn_8004BD1C's s16 (fn_80139084), fn_800102BC's
  extra ints (fn_801344AC, fn_801E7D18), fn_80147B9C's x/y/z (fn_80040B78), fn_80166AE8's fifth
  (fn_800ABE74), fn_801C77A4's three floats (fn_801EE76C), fn_80007668's palette (fn_8008F4BC),
  fn_802001F8's third (fn_800C4B8C), and six more without a score change. Not fakes: calls that
  pass an argument to a callee whose asm never reads it while the caller's asm sets the register
  right before the `bl` (fn_801660A8, fn_80166D8C, fn_80104E58, fn_8000A860: dropping it lowers
  the score by 1-7 %; the definition has an unused parameter); fn_8013F920 is passed as a
  callback, not called.
- **wip drafts**: call_arity's FEW? lines were real (fn_8013F54C passes fn_80138908's and
  fn_8013FA10's results to the byte setters fn_80009B8C/fn_80009B80, fn_8013DAD8 a vcall result,
  fn_80069354 a fifth argument, fn_80068558 the freed pointer, fn_8011E4B8 its own parameters
  after a jump table), and 21 wip drafts called float functions through `M2C_UNK fn();`, so
  their float arguments were promoted to double; with the real prototypes four more m2c argument
  bugs showed up (object passed twice, fake fifth floats). fn_8006DFD8: GXGetYScaleFactor returns
  f32.
- Unchanged leads: branch_targets and call_check report nothing new since round 10;
  imm_check's leads are strides/switch bounds as before (fn_80094CDC's `flags & 0x40` is a test
  whose result the original discards). Open: fn_800C4384 (`table = lbl` via r0 under
  global_optimizer off), fn_8025785C (the original gives each int-to-float conversion its own
  stack slot, ours reuses one), fn_80181C40 (55.9 % after the s16 pair fix).
- Accepted score drops (all named in the commits): bug fixes fn_80099094 99.29 -> 97.32,
  fn_800581A4 65.94 -> 65.89, fn_801506AC 64.50 -> 64.25, fn_80181C40 66.96 -> 55.88,
  fn_8004CACC 59.70 -> 59.10, fn_80264BF0 19.97 -> 17.67, fn_80264D88 38.35 -> 0 (hand-written
  asm in the original; the new C is correct, the old one computed garbage); fake arguments
  fn_800ABE74 98.57 -> 98.50, fn_801344AC 93.90 -> 93.58, fn_80139084 84.67 -> 84.62,
  fn_8008F4BC 78.67 -> 77.73, fn_800C4B8C 79.59 -> 79.55, fn_80243FB8 72.26 -> 72.23.

## Opus 5.5 port-prep round 12 (sweeps over the drafts, linkage bugs)

Numbers (whole tree; the linking work committed in parallel): exact 8,188 -> 8,189, equiv
475 -> 483, draft 587 -> 578. Promoted: fn_8025785C exact; fn_8003670C, fn_80125130,
fn_801C5B80, fn_80023FF4 remat; fn_801958C8, fn_800F047C, fn_80128D98 sched; fn_801EA018 regs.
About 140 more drafts closer (objdiff fuzzy and obj_baseline's aligned words both not lower).

- **The equivalent-to-exact sweeps now run over the drafts.** fold_sweep, decl_sweep,
  type_sweep, scope_sweep and transplant_sweep take `--drafts` (the draft list of
  build/c_coverage.json, fuzzy score via fnrows.use_fuzzy). For drafts they compile the
  **whole** unit: the truncated unit (cut after the function) gave a different fuzzy score
  (fn_80191F2C 97.9 % cut vs 99.75 % whole), so the climb optimised the wrong number.
  Results: fold 52 kept (fn_8003670C remat), decl `--from-folds` 32 (fn_8025785C
  exact: the int-to-float conversion written inline in the product, not via a `frac`
  temporary; round 4 had it as "each conversion its own stack slot, open"), type 1
  (fn_80128D98: `int` loop counter instead of `s16`). Take type_sweep results only when they
  promote: narrowing a local changes behaviour for the port.
- **Merged copies are often better drafts (transplant_sweep --drafts).** 17 drafts took the
  definition of a copy from another merged unit: fn_800213D0 78.6 -> 92.0, fn_80249E3C 76.3
  -> 97.9, fn_802522C4 81.3 -> 96.8, fn_801EA018 87.9 -> 99.3 (then regs), fn_800F047C 98.1 ->
  99.4 (then sched). Check every transplant like a new draft: run call_arity / float_check /
  branch_targets / call_check / uninit_check before and after (fn_800C4B8C's copy brought back
  a fake argument removed in round 11 and was not taken; fn_80264BF0/fn_80264D88's copies are
  the old permuter garbage). Rerun fold/decl sweeps on transplanted functions.
- **Indexed loops instead of m2c induction variables.** `i = off = idx = 0; while (i < n) {
  p[idx] = base + off; off += size; idx += 4; i++; }` gives three separate `li 0`; MWCC's own
  strength reduction of `for (i = 0; i < n; i++) ptrs[i] = base + i * size;` copies the
  counter's zero (`mr r5, r4; mr r6, r4`). fn_80125130 and fn_801C5B80 (pool set-ups) -> remat.
  Look for `mr rX, rY` copies of a zero next to a loop in the original. The same zero sharing
  between a store and a counter: fn_80023FF4 `self[0x60] = total = 0; index = total;` -> remat.
- **Pointer swaps through a helper.** fn_801EA018 (std::list sort, two-element case) reloads
  both fields of each swap although one is known: `SwapPtr(void **a, void **b) { t = *a; *a =
  *b; *b = t; }` (as std::swap does) instead of open-coded `t = x->prev; x->prev = x->next;
  x->next = t` -> regs.
- **Store-then-compare.** fn_800F047C stores f30 and then compares the constant with f30
  (`fcmpu f0, f30`); the draft re-read the stored field. `if (z == f30)` is sched (the store
  is scheduled after the compare in ours).
- **C++ name mangling in drafts.** Definitions inside `#pragma cplusplus on` regions without
  `extern "C"` export `fn_X__FPv`: fn_80023FF4, fn_800D38BC, fn_800F8E5C, fn_80194178,
  fn_801ADFCC (and copies, plus fn_8017D4B8's copies in text_8017AACC/text_80180E2C) could not
  link and scored 0 in the report. Scan: `nm` every object for ` T fn_[0-9A-F]{8}__`.
  fn_800D38BC (6.7 KB) scores 0.06 % with the right name: that draft needs a rewrite.
- **float_check SWAP lines are worth reading** even in big drafts: fn_8002FC64 drew the side-1
  battle indicator at side 0's x positions (149/44 instead of 44/81; read the sdata2 values
  from main.dol). uninit_check: fn_80256054 wrote through an uninitialized `back` when the new
  priority goes before the list head.
- Workflow note: another session edited and committed in the same checkout during this
  round. Verification ran in a separate detached worktree at HEAD (orig/, build/tools and
  build/compilers symlinked); commits were made from the main checkout by staging only the
  changed function definitions (index blob = index version with the definition replaced),
  then checked byte-for-byte against the verified worktree files.
- Tried without success: fn_8017F258 (`srawi r0; mr r27, r0` for the start x), fn_801B0564
  (`extsh` of an `lha` value), fn_80054C14 (`mr r30, r29` zero copy; `b = a = NULL` does not
  give it), fn_800ACBD8 (global through r0), fn_8009204C (inline predicate helpers bring it to
  r6/r7 swaps but stay `other`), fn_80194E38 (dead `j += 3` counter kept by the original),
  fn_801FAA9C (original reloads `cap` after zeroing the temporary vector), fn_800F8E5C (`addi
  r3` for a global passed after a store through it), fn_802601EC.
- Accepted score drops: equivalent fn_801958C8 97.49 -> 94.45, fn_80125130 98.47 -> 98.33,
  fn_800F047C 99.39 -> 98.95, fn_80023FF4 98.55 -> 98.29; bug fix fn_80256054 82.20 -> 80.40.

## Equivalent-to-exact round 6

Numbers (this worktree, before merging the parallel drafts branch): exact 8,189 -> 8,193,
equiv 483 -> 479, draft 578 -> 578. Four new exact functions, all plain C, no pragma:
fn_8009A76C, fn_801F0718, fn_800F047C, fn_8010A330. Fewer classifier words (still
equivalent): fn_8008B464 18 -> 4, fn_8008BF68 7 -> 1, fn_80089F00 7 -> 1, fn_801F8A98 12 -> 3,
fn_8004022C 15 -> 7, fn_800561EC 24 -> 14, fn_80123034 14 -> 10, fn_801F9E00 32 -> 23,
fn_80043D18 18 -> 15.

Link blockers (tools/link_blockers.py): the unit of fn_8009A76C is now fully matched (240
bytes, its only blocker); fn_8010A330 was one of the two blockers of a 5,648-byte unit (the
other, fn_80109F88, is exact on the drafts branch); fn_801F0718 leaves fn_801F0A74 as the only
blocker of its 1,312-byte unit. Linking them needs configure.py, not done here.

What worked:
- **const and a second change together (tools/combo_sweep.py).** const_sweep tries `extern
  const` alone; for fn_8009A76C that made the function worse (1 -> 8 words) because the draft
  had a temporary that compensated for the non-const load. combo_sweep makes a read-only
  symbol const in every declaration of the file, then tries every fold (fold_sweep, --far),
  the fold chain and the pragma_strip removals on top, and optionally a declaration climb.
  fn_8009A76C exact (`const` + `end = lbl` folded into the call; its merged neighbour
  fn_8009A890 in the same file went from other to exact too), fn_800F047C exact (const alone:
  const_sweep's regex had missed it). Its constify also splits comma lists (`extern f32 a, b, c;`
  -> `extern f32 a, c; extern const f32 b;`); const_sweep.constify made the whole list const or
  skipped names that are not first in the list. One pass over all equivalents: 2 exact, 7
  closer (the list above).
- **Draft hacks that hide a const literal.** fn_801F0718 had `angle = (cam->eye[1] = f28,
  K * f30);` (a comma expression to move a store). With K const the plain form
  `cam->eye[1] = f28; ... PSMTXRotRad(m, 0x58, K * f30);` is exact. Look for such shapes
  in drafts where the diff moves an `lfs K@sda21`.
- **Byte packing is a plain left-to-right sum.** fn_8010A330: `(p[0] << 24) + (p[1] << 16) +
  (p[2] << 8) + p[3]` is exact; the draft's `((p[1] << 16) + (p[2] << 8)) + p[3] + (p[0] << 24)`
  and the `|` form give other load and add orders (33 and 53 rows).
- **Saved-register order of four locals** (fn_8008B464, the "saved-register order" class of
  round 1): neither declaration order nor statement order alone helped (decl_sweep and
  statement permutations: no change), but eqperm perm found one declaration move that did,
  and a brute force over declaration order x initialisation order (24 x 6) gave
  `cls, name, handle, tex` declared and `tex, cls, handle, name` assigned (18 -> 4 rows). The
  two orders interact; a hill climb over one of them misses it.
- **Early return vs if/else** (fn_8008BF68): `if (!arg2) { ...; return; } ...` and
  `if (arg2 == 0) {...} else {...}` colour the float registers of the else part differently;
  eqperm perm hinted at it (`0 == arg2` changed the colouring), the if/else form plus
  `ratio * K` is 1 row away (the `fmuls` operand order).

Tried without success (still 1 word / few rows): fn_80089F00 (the colour-fade setter: dead
stores of the colour union land one slot off; every position of the three byte stores, union /
array / struct forms, pragma_search 1-3), fn_8008BF68 (`fmuls f1, f0, f1` operand order;
pragma_search 1-3), fn_8008B464 (tmp/constant float registers swapped, 4 rows; pragma_search
1-3), fn_8018D034 / fn_8018B434 / fn_80187D70 (battle TU, register choice of one value),
fn_801225D4, fn_8012B488, fn_80023FF4 and the other li/mr zero copies (a natural index loop
gives `li` for the strength-reduced offset too; other compilers 1.3.2-3.0a3 the same),
fn_801AB8A8 (`fctiwz f3` vs `f2` before fn_8001003C, constants and inlining `left` do not
change it), fn_801F0A74 / fn_8019F2D0 (saved registers of an object pointer and a parameter
swapped; hoisting block locals, an inline helper for the duplicated lookup), fn_800E8BF8 (the
`saved = farg0; farg0 = vec[0];` hack gives the right registers, the natural form with a local
for vec[0] is 6 rows away). The battle unit (fn_80184578 ...) still needs the drafts
fn_80184F20 / fn_80185830 (data ownership, see port-prep round 9) and is not reachable from
the equivalents alone.

Tool notes: tools/combo_sweep.py `[-j N] [--decl] [--only2] [FN ...]` (variants in
build/match/combo/<fn>/, never applied). Copy syncs: fn_8008B464's merged copy in
text_80089A28.c took the new definition (18 -> 4 there too); fn_8008BF68's copy does not
compile with the new body (it lacks the const declarations) and was left.

## Port-prep round 13 (link blockers, drafts)

Targets came from `tools/link_blockers.py 200`, filtered to the blockers that are not in
docs/EQUIVALENT.tsv, units with one remaining draft first. Numbers (this branch): exact
8,189 -> 8,193, equiv 483 -> 486, draft 578 -> 571. Exact: fn_80088FFC, fn_8008BA80,
fn_80109F88, fn_80040B78. Equivalent (sched): fn_8013795C, fn_80261E6C, fn_801BCFF4. No unit
became fully matched by this round alone: the units of fn_80088FFC, fn_80109F88 and
fn_8008BA80 are now blocked only by equivalent functions (fn_80089F00; fn_8010A330;
fn_8008B464 + fn_8008BF68), and fn_8013795C / fn_80261E6C are the last blocker of their own
units (2,892 and 512 bytes) as sched-equivalents. Units blocked by one function: 20 -> 21
(33,376 -> 39,540 bytes waiting on them).

- **Pass the stack object, not a pointer local.** fn_80088FFC: `mtx = &sp8[0]` kept the matrix
  address in a saved register (`mr r3, r31`); the original rebuilds `addi r3, r1, 8` for every
  call, which is just `C_MTXOrtho(sp8, ...)`.
- **Conditional between enum constants, again** (lesson list: "constant in r0"). fn_8008BA80:
  `u16 tile = 0x18; if (flag) tile = 0x17;` loaded the constant before the global; with
  `enum { OFF = 0x18, ON = 0x17 }; f(atlas, buf, (u16)(flag ? ON : OFF))`, the atlas global in a
  local and the buffer passed directly, the order is the original's (`lwz r0; mr r3, r0; li r0`).
- **`cmpwi; beq +8; b end`** on a single value is a `switch` with one case (fn_80109F88:
  `switch (elem->type) { case 1: ...; break; }`); an `if` gives `bne end`. A value reloaded
  from the object after calls (`lwz r3, 0x30(r28)`) was a second read of the field, not the
  temporary m2c reused.
- **Unsigned index arithmetic.** fn_80040B78: `addi r0, r29, 0xac; stbx r3, r28, r0` is
  `((s8 *)self)[(u32)i + 0xAC]`. `i + 0xAC` with a signed `i` reassociates to `add; stb 0xac`,
  and the draft's `(u16)(i + 0xAC)` added a `clrlwi`.
- **C++ temporaries fix stack slots.** fn_801BCFF4: two s16 pairs built in named arrays and
  passed by pointer sat above the vcall's return slot; as `Vec2s(a, b)` temporaries bound to a
  `const Vec2s &` parameter (and the vcall result in a real `Vec2s pos` local) the frame is the
  original's (temporaries are laid out downwards in source order). Left: one `addi` scheduled
  later (sched).
- **Bugs found by reading every differing row, not only the starred ones.** tools/side_diff.py
  stars rows whose mnemonic differs; operand-only rows are printed without a star and are
  where the bugs were: fn_8013795C had the rect fields at 0x12/0x14 swapped in its local struct
  and its last two calls in the wrong order (fn_80009B98 before fn_8000A248); fn_80261E6C
  passed a fake `0` where the original passes its fourth integer argument through to
  fn_8025CC38 (no `li r6`), fn_801C6978's PSMTXTrans prototype had a fake pointer argument
  (r4 only held the object for a store); fn_801E4E8C wrote every found index into entry 0 of
  lbl_80332020 (the original steps a pointer by 0x18 per item); fn_80127F8C dereferenced its
  first argument (`item = *arg0`) where the original uses it as the object (vtable at +0).
- **MusyX: struct arrays, an inline for the ITD shifts.** fn_80261E6C (hwSetVolume-like):
  `lbl_8035B838[v->studio].type == 1` on a real 0xBC-byte struct array and the flag test
  nested in the call give the original argument set-up; the ITD part
  (`v->itdL = tab[pan]; v->itdR = 32 - tab[pan];` as an inline with a `u8 pan`) reads the table
  twice like the original, but ours stores between the loads (sched). `extern const u16 tab[]`
  merges the loads into one, so the table is not const-qualified there.
- **wip fn_800B7A80** (blocks 4,480 bytes; not built) was rewritten as C++: four 0x30-byte
  objects (`virtual u8 isBusy()` at +8, flag byte at +0xC, `bool busy()` inline) at
  lbl_8032FF08, each handled through a local `Fader *f = &lbl_8032FF08[i]`. 85 -> 6 of 97
  words; the rest is one copy: ours builds the address of element 0 in r3 and copies it
  (`addi r3; lbz 0xc(r3); mr r30, r3`), the original builds it in r30. The same three
  instructions are open in fn_8002DA30 (`addi r0; mr r30, r0`) and, for lbl_80332020, in
  fn_801E4E8C. Tried: struct with members / array / byte array for the global, member and
  non-member inlines, pointer and reference parameters, getter inlines, a second local, block
  scopes, flag read through the global, the usual optimisation pragmas.
- Tried without success (all stay `other` unless noted): fn_800A2FC4 (`addi r3, r5, 8; add;
  lbz 6` for the first table read and `addi r0, r5, 0xe; lbzx` for the second: with CSE on they
  merge, struct/array spellings give `add; lbz 0xe`), fn_801C6978 (`fmr f0, f1; ...; fmr f31,
  f0` for the easing result; it goes away only when the value is stored at once), fn_8005A79C
  (palette pointer loaded once per pass and an indexed loop took it from 44 to 13 rows; left is
  `mr r0, r3` after GXGetTlutObjNumEntries, where the original converts the result twice),
  fn_801C7080 (the original hoists the zero of 32 stores out of a two-pass loop into r5; nested
  loops, struct arrays and fill inlines keep `li r0, 0` inside), fn_800ABE74 (`lhax` for x and
  `add; lha 2` for y of one grid cell), fn_8007982C (unrolled search whose first pass reuses
  the zero stored to three globals: the draft's `n = i + n` is the only spelling found),
  fn_800ACBD8 (`mr r7, r5` zero copy for the outer counter), fn_801E7D18 (the counter byte is
  reloaded for `++`/`--` after the compare; only a volatile field does that, not taken),
  fn_80058A0C (a colour byte loaded twice from the stack copy), fn_80127F8C (register order
  r30/r31/r28 of the three parameters after the bug fix). fold/decl(--from-folds)/scope sweeps
  with --drafts over the 29 nearest link-blocking drafts kept nothing (rounds 11/12 already ran
  them).
- classify_equiv.py before the rebuild records a function that just became exact as
  `unplaced` (the report still says < 100): run it after `./build.sh`.
- Accepted score drops (bug fixes, `--accept`): fn_801E4E8C 98.49 -> 96.93, fn_80127F8C
  92.99 -> 92.58.

## Equivalent-to-exact round 7

Numbers (this worktree): exact 8,197 -> 8,205, equiv 482 -> 475, draft 571 -> 570 (fn_80194178
was re-listed as sched 1 when its merged unit text_80198CA4.c was classified again). Eight new
exact functions, all plain C, no pragma: fn_80089F00, fn_8008B464, fn_802590E0, fn_8019ADD8,
fn_801F11A4, fn_801C1AC8, fn_801C1C64, fn_800F6F94 (merged copies synced where they did not get
worse: fn_80089F00 and fn_8008B464 in text_80089A28.c, fn_8019ADD8 in text_80198CA4.c,
fn_802590E0 in text_80256000.c 13 -> 2 rows). Fewer classifier words: fn_80121A98 sched 4 -> 1,
fn_80013778 sched 7 -> 6 (declaration order).

Link blockers (tools/link_blockers.py): the units of fn_80089F00 (4,636 bytes), fn_8019ADD8
(4,028) and fn_801F11A4 (940) have no blocker left; fn_8008BF68 is now the only blocker of its
8,444-byte unit (fn_8008B464 is exact), and fn_801C1AC8 / fn_801C1C64 left three drafts in
theirs. Units blocked by one function: 20 -> 18 (34,448 -> 33,620 bytes waiting on them).

What worked:
- **Several changes at once; each alone does nothing.** fn_80089F00 (the screen-fade setter,
  "hopeless" in round 6) needed a struct for the fade object, the stores in field order
  (time0, dur0, time1, dur1 instead of both zeros first) and the duration conversion without
  the draft's `(s32)` (`fade->dur0 = dur0 / K;`): any two of the three stay at 4-5 rows.
  fn_802590E0 needed `base` loaded before `id` and two declarations moved (`node; start; p;
  id; base`): either alone keeps 11 rows. Found by brute force over small grids (statement
  order x declaration position x conversion form), a few hundred compiles each.
  tools/pair_sweep.py does this for the generic edits (adjacent statement swaps, declaration
  moves, integer casts dropped or made `(s32)`, `x op= y` forms): every single edit, then every
  pair of them, then single edits greedily on top of the best pair; only byte-exact results
  count, because a swap can change the meaning. Over the equivalents with <= 4 words (stopped
  after ~140 of 198 under the machine's load) it found fn_800F6F94 (a single declaration move that decl_sweep could not see, see below).
- **The cast type of a float-to-int conversion moves the schedule.** fn_801C1AC8 / fn_801C1C64
  (`*(s16 *)(obj + 0x36) = (s32)((f32)t / 16.666666f);`) became exact with `(s32)` where the
  drafts had `(s16)`, and the drafts' divisor local plus dummy `(void)(4503601774854144.0);`
  (a hack for the constant order) could go: plain literals give the same pool. fn_80089F00
  wanted no cast at all. A sweep over every equivalent (each float conversion cast as is,
  `(s32)` or none, all combinations up to 6 sites) found nothing else exact; it is cheap to try
  by hand on any `fctiwz`/`stfd`/`lwz` diff.
- **Commutative operand order follows the value's age, not the source order.** MWCC
  canonicalises `a * b`: a constant loaded into a temporary comes first unless the other
  operand is a named variable created earlier. fn_801F11A4 needed `d = (f32)w - K1; x = d * K2;`
  (the original's `fmuls f30, f1, f0`); writing `K2 * (...)` or `(...) * K2` both gave
  `fmuls f30, f0, f1`. The same idea fixed fn_8008B464's register swap: `off = K; cb = (u32)(off
  + (tmp + (f32)x));` with `f32 off;` declared after `tmp` (round 6's "tmp/constant float
  registers swapped"). fn_800ADEB0's `mullw` and fn_8008BF68's `fmuls` react the same way
  (the order flips to the original's with a variable) but the schedule then moves elsewhere.
- **m2c's register-named variables reused for several values are a hack in disguise.**
  fn_8019ADD8 (regs 35, the only blocker of its unit) used `f26`..`f31` as C variables, each
  assigned two or three different values; one variable per value (`sx, sy, sh, ex, ey, eh, x, y,
  h, half, z, scale`) took it to 6 rows, and computing `scaled` before `half` finished it.
  fn_801F11A4 had the same plus a dead `if (f30) {}` "to keep y in f31": with the vcalls nested
  in the argument lists (right-to-left evaluation, round 4), one variable per value and the
  `y` conversion in its own statement before the call it is exact. Candidates: grep the
  equivalents for `f2[6-9]|f3[01]` locals that are assigned more than once (fn_800F1C24,
  fn_801F690C, fn_801877C4 left; fn_800F1C24 also has a `scheduling off` block and goes from
  sched 1 to 75 rows without it, so its register-named reuse may be the original's).
- **decl_sweep missed functions whose declarations share a line** (`u8 *node; s32 id; u8
  *base;` or several prototypes on one line): its parser stopped at the first such line and the
  function had "no declarations". It now splits a line when every piece is a declaration,
  extern or prototype. A rerun over the equivalents with <= 12 words gave fn_80121A98 (4 -> 1)
  and fn_80013778 (7 -> 6); pair_sweep's declaration moves use the same parser.

Tried without success: fn_8008BF68 (`ratio = phase / K24; ratio = K28 * ratio;` gives the
original `fmuls f1, f0, f1` but schedules an `addi` of the /1000 magic one slot later; K in a
local, the tick/ms/rem spellings, cos prototypes, if/else forms: 1-2 rows), fn_801F0A74 (the
`new Actor(String(...))` pattern: the original's register order comes from a C++
new-expression whose constructor and String calls would need real mangled names, so not
reachable in C), fn_8013795C (the `lim > mid` flag: statement orders, types, a bitfield, a
pointer to the halfword: 6 rows), fn_800A9174 (two call results: plain locals in the other
order give 3 rows with an extra `mr r0`), fn_80163C98, fn_80181608, fn_800CC3D8,
fn_801E8D34 (statement and declaration grids, no change). `decl_sweep --from-swaps` (a climb
from every adjacent statement swap) was too slow to run over all equivalents with the load of
three agents on the machine; pair_sweep covers the same ground faster.

Tool notes: tools/pair_sweep.py `[-j N] [--max-words W] [--max-singles K] [FN ...]` (variants in
build/match/pair_sweep/<fn>/, never applied); decl_sweep.py gained `--from-swaps` (exact-only
starts) and `--max-words W`. Brute-force grids were small throwaway generators around
eqperm.Unit.score (one function body per variant, compiled up to the function's end).

## Port-prep round 14 A (drafts below 0x80110000)

Numbers (this branch; the drafts agent above 0x80110000 and the equivalents agent worked in
parallel on other branches): exact 8,197 -> 8,208, equiv 482 -> 484, draft 571 -> 558.
Exact (11): fn_8000BCA4, fn_8000BE54, fn_800D6F34, fn_800C7F10, fn_80094ABC, fn_8001D070,
fn_8009204C, fn_8009339C, fn_80093708, fn_8000AB90, plus the equivalent fn_8000BD98 (same
file, same fix as fn_8000BCA4). Equivalent: fn_80105474 (sched), fn_80007898 (regs),
fn_800C50FC (regs). Closer: fn_800C4B8C 80.4 -> 96.7, fn_800C47E8 96.5 -> 97.0. Units now
fully matched (not linked; that needs configure.py): text_8000AB90, text_8000BCA4,
text_8001D070, text_8009204C, text_8009339C, text_80094ABC, text_800D6F34. None of them
shares an int-to-float constant, so `tools/link_blockers.py` did not list them; check with
`tools/unit_status.py`. No real bugs found in the drafts touched (all rewrites keep the
draft's behaviour).

- **Inline functions with early returns (the main lesson of this round).** A value that a
  search or a classification "returns" was open-coded in the drafts as gotos and flag
  variables. In the original it comes from a small inline (`if (...) return 1; ... return
  0;`, `for (...) if (hit) return i; return -1;`). Two signatures in the original's asm:
  - `bne +8; b join` (or `beq +8; b`): the inline's `return x` is a copy into the caller's
    variable; MWCC coalesces the copy and leaves the empty block with its branch. Scan the
    original for a conditional branch over a single `b` (25 drafts below 0x80110000 have it,
    see the script in this round's notes below).
  - a `return 0` that takes the register of a zero loaded earlier (for example the zero high
    word of a 64-bit flag test): no `li 0` on that path, or a `mr rX, rZero`. A top-level
    `x = 0` in the caller does not do this; the inline's result variable does.
  fn_8001D070 (item article: `kind = ItemKind(item)`), fn_80094ABC (free slot index),
  fn_80093708 (two nested inlines over the file's Item_CheckUseMask/Item_CheckSpecialFlags),
  fn_80007898 (cache lookup with move-to-front: `if (head == node) return node;`).
- **Reuse the inlines the file already has.** text_8009339C.c and its neighbours define
  Item_CheckUseMask / Item_CheckUnitFlags / Item_CheckSpecialFlags; the drafts fn_8009204C and
  fn_8009339C had copied their bodies. With the inline, `if (X(...) == 0) return 0;` gives the
  original's branch sense where `if (!X(...))` does not. The process table drafts in
  text_8000xxxx (fn_8000BCA4, fn_8000BD98, fn_8000AB90) are Process_FindName /
  Process_CompareName loops: the original's hand-unrolled-looking code (two entries per
  iteration, a dead counter, inlined strcmp) is just MWCC's unrolling of
  `for (entry = table, i = 0; i < 256; i++, entry += 0x70)`. The drafts had been written out
  by hand because `#pragma inline_depth(0)` or `#pragma global_optimizer off` stood in front
  of them; both pragmas were draft workarounds, not the original's.
- **Loop headers.** fn_8000BE54: `for (p = table, i = 0; i < 256; i++, p++)` (pointer and
  counter set in the header) is exact; `p` initialised before the loop, nested 32 x 8 loops
  or index forms are not.
- **Saved-register order follows declaration order** (MWCC gives the first declared local
  r31): fn_80105474 (lower_bound; declared key, count, mid_ptr, mid) went from a mid/key swap
  to sched; fn_800C7F10's four locals needed entry, stride, count, messages (brute force over
  the 24 orders, one try each).
- **Heap table searches** (text_800C4740.c): `Heap_FindKey(u32 key, u32 *table)` stepping the
  table pointer itself gives the original's key/entry registers for three of the four
  searches in fn_800C4B8C / fn_800C47E8; left in both: the first search builds the table
  address in r3 and copies it to r31 (the original builds it in r31), and the last search
  copies the table pointer instead of stepping it (declaration orders, passing the global
  instead of the local, other loop forms: no change).
- Tried without success: fn_8005A79C (`mr r0, r3` after GXGetTlutObjNumEntries: count types,
  prototypes, statement orders), fn_80033080 (static C++ objects addressed from one section
  base; needs the data layout), fn_8000CC88 (process manager init: `addi r4, r8, 0` this
  pointers of inline constructors; struct and inline-constructor spellings were worse),
  fn_8001C690 (bitfield copy: the original extracts and re-inserts the two flag bits; local
  orders and types give direct inserts, and the closer variant lowers the fuzzy score),
  fn_8000ACE0 (`mr r4, r6` zero copy of the dead counter; the natural loop is structurally
  right but scores lower), fn_8007982C (the inline form gets the loop right but the result
  register is not the zero register of the global stores), fn_8010F3F4 (`addi r0; mr r29,
  r0` for a const table address), fn_80041254 (three global objects addressed as base + 0x70 /
  0x20 / `addi 0`: section-relative statics again), fn_800E81A0 (`bne +8; b` around a virtual
  delete: bool locals and inverted forms do not give it), fn_800CE690 (dead loop counter, see
  port-prep round 6), fn_8009542C (`off += 8` scheduled before the call).
- Note for the equivalents work: fn_80093DA8 and fn_800939FC (text_80093708.c) still keep
  the `t.result` bitfield result variable that fn_80093708 had; dispatching to inlines with
  early returns (the change that made fn_80093708 exact) may make them exact too.
- No accepted score drops in functions that stay drafts. Accepted (equivalent): fn_80105474
  90.56 -> 88.89 (sched); merged copies of fn_800C50FC 82 -> 81 aligned words (regs).

Scan for the `bne +8; b` signature (original asm only; lists drafts by count):

    import re, sys; sys.path.insert(0, "tools"); import draft_triage as dt
    for fn, ins in dt.asm_index().items():
        n = sum(1 for k in range(len(ins) - 1)
                if (m := re.match(r"b(eq|ne|lt|gt|le|ge)\s+\.L_([0-9A-F]+)", ins[k][1]))
                and int(m.group(2), 16) == ins[k][0] + 8 and ins[k + 1][1].startswith("b "))
        if n: print(fn, n)

## Port-prep round 14 B (drafts from 0x80110000)

Drafts at 0x80110000 and above (another agent took the drafts below, a third one the
equivalents). Numbers (this branch): exact 8,197 -> 8,202, equiv 482 -> 490, draft 571 -> 558.
Exact: fn_801C1A18, fn_801C1BC0, fn_801F9BD8, fn_80165E90, fn_8025FB74. Equivalent:
fn_801354E8, fn_80136168, fn_8017B5F4, fn_8024DA2C (regs), fn_80163974, fn_80261014,
fn_80194178 (sched), fn_801ADFCC (remat). Closer: fn_801C36E8 92.4 -> 95.2, fn_801F7A60
95.1 -> 98.6, fn_801C2284 91.0 -> 93.9, fn_80190C24 66.1 -> 85.1. Link blockers: no unit
became fully matched; the units of fn_801C1A18/fn_801C1BC0 (now blocked by fn_801C2284 and
the equivalents fn_801C1AC8/fn_801C1C64) and fn_801F9BD8 moved 520 bytes into "matched,
waiting".

- **`!!x` is its own temporary.** fn_801354E8, fn_80136168, fn_8017B5F4 (panel item rows):
  `srwi r0, r0, 31; ...; mr r28, r0` (the flag computed into r0 and copied to a saved register)
  is `flag = !!arg;`; `arg != 0` and `arg ? 1 : 0` give `srwi r28` directly. A sweep of `!!`
  over the other drafts of the range found nothing more.
- **MWCC folds a literal `0.0f + x`, not a zero variable.** Sprite drawing in fn_801C36E8 and
  fn_801F7A60 adds the texture origin to the width/height: `fadds f1, f6, f0` with f6 = 0.0f
  loaded once. With the literal `(0.0f) + (f32)w` the add disappears; `f32 zero = 0.0f; zero +
  (f32)w` keeps it (the original probably passes the origin as an argument of an inline draw
  helper). Not for `0.0f * x` products (fn_801B484C got worse in obj_baseline's words).
- **m2c int-to-float unions** (`conv.w.hi = 0x43300000; conv.w.lo = x ^ 0x80000000; conv.d -
  4503601774854144.0`) are just `(f32)x`: fn_801C1A18 / fn_801C1BC0 exact as
  `(f32)arg / (1000.0f / 60.0f)`.
- **Leftover pragma blocks from earlier searches.** For each draft, the set-pragmas right above
  it were moved below the function (so the code after it keeps its settings) and the draft was
  rescored: fn_80165E90 (optimization_level 2, then the doubled bonuses are signed bytes
  `((s8 *)dst)[i] *= 2` -> exact), fn_801ADFCC (peephole off -> remat), fn_80194178
  (scheduling off; sched 86.6 -> 96.0), fn_80190C24 (global_optimizer on). fn_8025FB74 (MusyX
  MIDI controller reset) dropped `optimization_level 3` and the m2c 2x-unrolled pointer loop:
  u8 channel/set parameters, `src = cold ? A : B`, `for (i = 0; i < 0x86; i++) if (src[i] !=
  0xFF) dst[i] = src[i];` -> exact. Its merged copy in text_80256000.c was not synced: callers
  later in that file change with the u8 parameter types (obj_baseline caught it).
- **Indexing a field pair per access.** fn_801F9BD8: `((void **)(self + 0x58))[i * 2]` and
  `((void **)(self + 0x5C))[i * 2]` re-add the index like the original (`add r3, r29, r31`
  before each load); one shared `self + idx` was CSE'd.
- **An inline that advances the caller's pointer.** fn_8024DA2C (MusyX voice search): the
  first three slot searches walk a copy of the base pointer, the fourth walks the base itself
  (it is dead afterwards): an inline taking `u8 **` -> regs. Also its loop step order is
  `ptr += 0x68, i++`.
- **Prototypes from the definition.** fn_80261014 -> sched once fn_8025F534 is declared with its
  definition's (K&R, s32/u8) parameter types: the original passes the raw argument register,
  which a `u8` prototype re-extends and CSEs with the compare (fuzzy 97.8 -> 85.2, accepted as
  equivalent).
- **Bug fixed:** fn_8018EBC0 passes y and x to fn_8008CFB4(void *, s32, s32) (r4/r5 set before
  the call, as in the definition and the merged copy in text_80198CA4.c); the draft declared
  one parameter. Accepted drop 88.43 -> 86.35.
- fn_801C2284: the 0.0f literal lbl_8036B338 is reloaded for every draw call in the tile loops;
  as `extern const` the draft kept it in f29 (non-const extern: 91.0 -> 93.9). A sweep dropping
  `const` from the other drafts' literals found nothing more.
- Open, tried without success: the `extsh` of a value loaded by `lha` (fn_80139538,
  fn_8013475C, fn_80190920, fn_8018EBC0: the original re-extends an s16 local before a compare
  or an s16 argument; inline getters/params, casts, volatile, peephole off, other compilers
  all give no extsh in a small test), fn_8016FDA4 (`srawi r0, r5, 31` of the zero comparand of a
  64-bit mask test), fn_80136AC4 (panel constructor with inlined base/member constructors:
  the original keeps `this` copies `mr r11, r30; mr r27, r11`; init-function and placement-new
  rewrites stay far), fn_801F9D50 (same `this` copies for `new` + inline ctor), fn_801EA430
  (std::list erase: an inline with an early return gives the `bne; b` shape but adds parameter
  copies), fn_8024B5B0 (8-pass outer loop: ours is always unrolled by 2), fn_80261344 (sqrt
  with `fcmpo` before `frsqrte` and `beqlr`: hand-written asm), fn_801F7A60's `add r3, r30,
  r0; lwz 0x98(r3)` (every spelling gives `addi; lwzx`).
- Accepted score drops: fn_80261014 97.77 -> 85.17 (sched), fn_8018EBC0 88.43 -> 86.35 (bug
  fix).

## Port-prep round 15 (drafts)

Numbers (this branch): exact 8,221 -> 8,222, equiv 484 -> 490, draft 545 -> 538. Exact:
fn_800F2ED8. Equivalent: fn_801743B4, fn_801752EC, fn_80046424, fn_800C4384 (regs),
fn_80135084, fn_8012DFA8 (sched). Closer: fn_8018EC8C 94.1 -> 97.4. No unit became fully
matched (the units of fn_801743B4, fn_801752EC, fn_80046424, fn_80135084 and fn_8012DFA8 are
now blocked only by an equivalent). Bug fixed: fn_8012DFA8 stored the computed y into
self+0x5E; the original stores the second corner's y (spC.b). No accepted score drops.

- **Round 14's inline lesson, more cases.** Scanning the drafts for `bne +8; b join` where the
  original has more of them than our build (compare the counts in the build objects, not only
  in the original) found:
  - fn_801743B4 / fn_801752EC (unit item transfer lists): `CanTransfer(unit, item)` returns 0
    after the 64-bit flag test (the zero high word is the result register, so no `li 0`);
    AddUnitItems1/2 (two 4-slot loops, each its own inline: one shared loop counter gave
    other registers) and AddArmyB (unit list walk). fn_801752EC's draft had a `u64 zero`
    variable for the same effect.
  - fn_80046424 (region flood fill): the original is the function with **one level of its
    own recursion inlined** and the region search fn_8004721C inlined (as Region_Find, with
    a Region_Contains inline for the bounds test). The 8 `bne +8; b next` pairs are the inner
    copy's early `return count`. x/y computed into locals before each search call.
  - fn_8012DFA8: FindSel (index of the selected row or -1), SlotInit, and a SetRect inline that
    takes the two corner pairs by address (the original keeps the dead `sp8.b = y` store on
    the stack because the address is taken).
  - fn_8018EC8C: CountItems(target), 200 entries; the draft had hand-unrolled 40x5 loops with a
    dead counter.
  - fn_80135084: not an inline: `switch ((s8)*p) { case '\n': case 0: ...; default: ... }`
    gives `beq; bge; cmpwi 0; beq; b`, and `while (p != end)` instead of the draft's do-while.
- **`addi r0, rX, lbl@l; mr rY, r0` for a global array walked by a pointer** (open since round
  13 as "the address built in r0/r3 and copied"): pass the array to an inline that walks its
  pointer parameter. fn_800F2ED8 (InitSlots) became exact; fn_800C4384 (Heap_DumpOne over the
  heap table, plus MemMB() for the 24/48 MB constant, which moved `li r31, 0x18` to the
  original's place) and the convoy loop of fn_801743B4 (AddConvoy) too. Scan: our build has
  `addi r0, ..., X@l` followed by `mr rY, r0` where the original has `addi rY, ..., X@l`;
  ~40 drafts have it (fn_80007B04, fn_8000E7FC, fn_8002DA30, fn_800A70DC, fn_800A8524,
  fn_800AB75C/fn_800ABA3C/fn_800ACBD8, fn_800DDE28, fn_800F18A4, fn_800FFEFC, fn_8010C674,
  fn_8010CACC, fn_8010D384, fn_801CA814, fn_801E4D54, fn_801EC7B8, fn_801FBC84, ...). Tried
  without success: fn_8010F3F4 (whole body as an inline with the direction table parameter:
  all registers move), fn_8000D048 (the inline is not expanded under the carve's
  `#pragma inline_depth(0)`; with inline_depth(4) it is, but scores worse), fn_8024FCA8,
  fn_800F18A4, fn_800C47E8 (Heap_FindKey copies: parameter copy, index form).
- Tried without success: fn_801EC7B8 (AramSweep inline for the second table loop: worse),
  fn_80054C14 (`a = b = NULL` gives `li` twice, the original copies the zero; inline pickers
  for the camera target are worse), fn_8010BEB8 (ItemPriority / BetterItem inlines reproduce
  the `bgt +8; b` but use one more saved register: register-blind 35 -> 25 rows, raw score
  worse, not applied), fn_80183974 / fn_80184F20 / fn_80185830 (`addi r3, r31, 0x0`: the
  callee names are string objects addressed from one base, needs the data in the unit),
  fn_8002F0D0, fn_8005EC18 (tree walks with several `bne +8; b`, not rewritten).
- Tooling used: a small template grid (`@@a|b@@` alternatives and `@@P:x~~y@@` permutations of
  declaration lines, every combination compiled and scored with eqperm) did most of the
  register work: declaration orders inside inlines, parameter forms, loop headers.

## Round 16

Numbers (this branch): exact 8,225 -> 8,225, equiv 490 -> 492, draft 535 -> 533. Equivalent:
fn_800A8524 (sched), fn_800ABE74 (regs). Closer drafts: fn_8002DA30 98.53 -> 99.13,
fn_801E554C 97.11 -> 98.14, fn_801E601C 96.96 -> 98.04, fn_8025339C 86.99 -> 87.36,
fn_801927DC 93.25 -> 93.37, fn_800271C8 57.85 -> 58.01. No unit became fully matched; no bug
fixes, no accepted score drops.

- **The five link-blocking equivalents stay equivalent.** fn_801743B4 / fn_801752EC (loop 2
  of the unit item lists gets r26 for the counter and r27 for the slot, the original r27 /
  r26), fn_80046424 (Region_Find's base and strided offset swapped, r4/r7), fn_80135084 (the
  vtable load of `self->v9(ax, ay, saved)` scheduled after the first argument load),
  fn_8012DFA8 (all of the list loop registers). Tried: every declaration order in the inlines,
  one shared loop function with one or several counters, slot as a struct element / pointer
  step / repeated expression, every parameter order of the five inlines of fn_801743B4
  (32 combinations), fn_8004721C's own exact body (with `count` and `ok`) as Region_Find
  (75 rows, worse), base pointer as `u8 *` / struct array / no local, ax/ay assigned in the
  argument list or after the call, `ay + x * 2` operand orders, v9 parameter types; plus
  eqperm hill climbs over the whole inline region (a variant of eqperm whose mutated text
  starts at the first inline instead of the function): 13,500 tries on fn_80046424 and 19,500
  on fn_801743B4, no improvement. These look like allocator ties that need a different
  source structure, not a different spelling.
- **Draft pragma hacks.** pragma_strip.py over the drafts (not only the TSV), each variant
  then scored with eqperm rows and the report's fuzzy score: removing the pragma pair in front
  of fn_8002DA30 (`optimization_level 1`: 51 -> 25 rows), fn_801E554C / fn_801E601C
  (`opt_common_subs`, `push`), fn_8025339C / fn_801927DC (`global_optimizer`) and
  fn_800271C8 (`opt_lifetimes`) improved both. Ten more removals had fewer rows but a lower
  fuzzy score (fn_8009B900 1,792 -> 1,085 rows, fn_8012A530 136 -> 61, fn_801B3378 160 -> 71,
  fn_8013475C, fn_8013577C, fn_80132FD0, fn_8000ACE0, fn_800FCF74, fn_8016070C, fn_80006B18)
  and were left as they were (acceptance rule); they are worth a second look when someone
  rewrites those functions, the pragmas are draft workarounds.
- fn_8002DA30: the music slot test is an inline `BgmSlot_IsPlaying(BgmSlot *)` with an `ok`
  result variable (the slot struct moved to file scope), `lbl_80367254 = 10` stored after the
  name pointer, `idx` as s32. Left: the slot address is still built in r3 and copied (`mr r31,
  r3`; the original builds it in r30), and ok/obj swap r30/r31. Member function, reference
  parameter, `Obj *const`, the inline taking the whole block (with returns) were not better.
- fn_800A8524: the 4-character key is `(a[0] << 24) + ((s8)a[1] << 16) + ((s8)a[2] << 8) +
  (s8)a[3]` in that order (the draft's reordered sum gave other registers); sched now.
- fn_800ABE74: `fn_80166AE8(*(s16 *)(col + entry), *(s16 *)(entry + (col + 2)) + 0x28, ...)`
  gives the original's `lhax` for x and a separate `add; lha 2` for y (the draft's
  `entry + col` and `entry + col + 2` CSE'd into one address). Left: the `add` operand order
  (regs).
- Data recipe (`addi rX, rY, 0x0`): scanning the drafts for `addi rX, rY, 0x0` that the
  original has and ours does not found 19 functions (fn_80033080, fn_801C9D94, fn_80041254,
  fn_801620BC, main, fn_80190C24, fn_80190D9C, fn_8018A0A8, fn_80189698, fn_8000CC88,
  fn_8007BD30, fn_80123988, fn_800C3F18, fn_80072408, fn_8024ADFC, fn_8025CC38, fn_80073E70,
  fn_802643C0, fn_801B484C). None of their units owns or already defines the referenced data
  (no .data/.bss in the splits, only extern declarations), so the recipe was not applied.
  fn_801C9D94 is a C++ function-local static array of five strings (guard byte, one
  `__register_global_object` per element): written as a real local static it would need the
  data in the unit too.
- Tried without success: fn_80190A1C (rewritten cleanly: 6 -> 3 rows, but the report's fuzzy
  score fell 97.89 -> 94.65, not applied; the original has a `clrlwi` of the kind byte before
  the `== 1` that no spelling gave), fn_80261344 (the original compares with `fcmpo` and
  `beqlr`, addresses its constants absolutely: probably hand-written asm), fn_800ACBD8 and
  fn_80028724 (address copies of lbl_80312ACC / lbl_8032FF08: inlines over the row, the
  slot passed as a parameter, struct arrays, declaration orders), fn_8009542C (`off += 8`
  before the call), fn_800D764C (the original keeps a dead loop counter beside the ctr loop;
  pointer-stepped loops, inner loops, inline clears and counter types do not), fn_80180928
  (`mr r27, r3` of a call result: a label-setting inline is 1 row worse), fn_800E81A0,
  fn_801788A0 (the in-place `extsh r31, r31` after a call).
- Equivalent but not listed: fn_80181C40 (text_80181C40.c) is `sched`, 1 word, per
  check_regs, but is counted as a draft (docs/EQUIVALENT.tsv has no row; the file was not
  changed this round, so classify_equiv was not run on it).

## Round 17

Numbers (this branch): exact 8,225 -> 8,228, equiv 493 -> 494, draft 532 -> 528. Exact:
EXIGetID, fn_80102810, fn_80102ACC (merged copies of the two AI functions synced in
text_800E81A0.c, text_800DFAE0.c, text_800E378C.c, text_80101F0C.c). Equivalent: fn_800FFEFC
(regs). Closer drafts: fn_80094CDC 77.22 -> 79.75, fn_8016070C 80.59 -> 82.78, fn_802643C0
39.52 -> 43.77, fn_800271C8 58.01 -> 58.23, fn_800E14E4 94.14 -> 94.20 (pragmas), fn_8010EF74
97.81 -> 98.51, fn_8010C674 96.65 -> 97.37, fn_8010CACC 97.74 -> 98.46, fn_8010DFC0 97.65 ->
98.40. Unit fully matched (.text): dolphin/exi/EXIBios. No bug fixes, no accepted score drops.
pair_sweep over the equivalents with 1-3 words (about 100 of them, plus the 19 newly visible
ones below): nothing exact.

- **SDK functions: write the SDK source.** EXIGetID (99.56 %, under `optimization_level 3`,
  `scheduling off`, `use_lmw_stmw` and an `ok`/`handler` flag pair) became exact as the
  Dolphin SDK writes it: the attach helper with early returns (`if (...) { restore; return
  0; } ... return 1;`, no `result`/`mask` locals: their stack slots moved the frame),
  `EXILock(chan, dev, (chan < 2 && dev == 0) ? UnlockedHandler : 0)` and one `enabled`
  reused. The early-return helper made EXIAttach (exact before) 8 bytes smaller; EXIProbe in
  its SDK form (`rc = EXIGetID(chan, 0, &id) ? 1 : 0;` instead of two returns), which
  EXIAttach inlines, put the frame back. The three pragmas were then unnecessary.
- **Look for the file's own inlines before rewriting a draft.** text_801025BC.c already had
  Ai_CountHostileNeighborsIn / Ai_ActionTileUnit (the neighbour walk over lbl_802732A0 and the
  unit-from-tile lookup, written for the equivalents of earlier rounds); fn_80102810
  open-coded both and was exact as soon as it called them (the round-15 address copy `addi
  r0; mr r28, r0` disappears because the inline walks its table parameter). fn_80102ACC
  needed the same two calls, the u8 prototype of fn_800FE84C (from its definition), the s8
  AiActionMap bounds in the loop headers, and a named `off = ((s8)x + ((s8)y << 6)) * 2`
  declared right after the two flags (the draft's `ci = (s8)y << 6` was a CSE the original
  does not have); the last registers came from brute force over declaration orders. A
  token-overlap scan (identifiers and hex constants of each `static inline` of a file found
  in a draft of the same file that does not call it) lists more such pairs:
  fn_80179DEC / initBase+initMid (tried: worse, the C++ `this` copies), fn_801B9D94 /
  InitUnitHireWidget, fn_801E1540 / fn_801E1CB4 / fn_801E2620 / Save_FindLinkedSlot,
  fn_800E8504 / Impl_800C8DCC, fn_80096418 / Event_ScanPositiveArg, fn_80038A48 /
  fn_80039408 / the Unit_* stat inlines, fn_800FD774 / Map_CompareNeighborAllegiance.
- **The table walk as an inline over its pointer parameter, again.** fn_800FFEFC: the
  original builds the event table address in the walking pointer (r28) and copies it
  afterwards for the count call (`mr r17, r28`); with the loop moved into
  `Ai_FindEventTile(u8 *event, ...)` (parameter = walker, `events = event` copy inside) the
  shape is the original's. Also `event += 8, i++` (in that order) and the
  `optimization_level 3` / `dont_inline on` pair removed (dont_inline kept both inlines from
  expanding). Regs 32 (register order of the outer arguments left).
- **Initialiser order in the AI target pickers** (fn_8010C674, fn_8010CACC, fn_8010DFC0,
  fn_8010EF74): `rank = N; best = NULL;` instead of `best = NULL; rank = N;` puts the `li` of
  the rank before the start-y `extsb` like the original. Left in all four: the 4-direction
  loop over lbl_80273B78 (`li r26, 0; addi r21, dir; mr r27, r26`, the k = score copy;
  `k = score = 0`, statement orders and an inline over the direction table did not give it).
- **Draft pragma sweep, moved instead of removed.** For each draft the set-pragmas directly
  above it were moved below it (so the code after it keeps them) and the function compiled
  alone and scored by fuzzy/rows/blind rows (the round-16 sweep only knew push/pop and
  set/reset pairs). Kept: the five pragma moves in the numbers above (merged copies of
  fn_800E14E4 synced, same words; the copy of fn_800271C8 in text_800233D0.c got worse and
  was left). Caveat: a pragma like `peephole` or `global_optimizer` seems to apply to a
  function as it stands at the end of the function, so moving it just below changes nothing
  in the real build although the cut compile (which stops at the closing brace) says it does
  (fn_801CC094: 85.9 cut, 93.6 in the build both ways); judge only by the rebuilt report.
- **Tooling.** eqperm.find_def took a call inside an expression (`    if (fn_X(...)) {` in an
  earlier function) for fn_X's definition; every eqperm-based sweep had worked on the wrong
  text for EXIGetID, fn_8010CF28, fn_801E85A4, fn_801E91E8 and fn_80100F10 (fixed: a match
  with `(`, `=`, a comparison or `return` before the name on its line is skipped). And 46
  rows of docs/EQUIVALENT.tsv named a merged unit that only declares the function (the
  report's unit lists the function, the definition lives in the function's own unit), so
  the TSV-driven sweeps never saw them; their file column now names the defining file
  (classes and words verified with check_regs, unchanged). pragma_strip and pair_sweep over
  them: nothing.
- **Coverage overcount (decision needed):** fn_80248D28 is listed `regs 15` with
  text_80247D74.c, which only declares it; its defining file text_8024866C.c classifies it
  `other` (size 0x75C vs 0x744, 12 wrong references; report fuzzy 88.9). Its row was left
  as it was because classify_equiv was not run on an unchanged file.
- Tried without success: fn_80191F2C (`mr r0, r3; mr r29, r0` for the second call result:
  compare operand order, declaration orders, arg0 vs self), fn_800F8E5C (the context struct
  passed through a setter inline: 15 -> 16 rows), fn_8017F258 (the `mr r27, r0` of the
  digit x offset: a digit-drawing inline is worse; its `new_var` permuter local is
  removable without change), fn_801B14DC (the `(s16)(u16)a` hack for the extsh of an lha
  value, round 14's open problem), fn_801E91E8 (`li r8, 0` hoisted to the entry in the
  original), fn_80093DA8 (the fn_80093708 dispatch to CheckUse/CheckSpecial: 52 -> 65 rows),
  the unit-from-id inline over 18 AI drafts (no change or worse), fn_80179DEC (base/middle
  constructor inlines of the file: 33 -> 43 rows).

## Round 18

Numbers (this branch): exact 8,228 -> 8,229, equiv 493 -> 496, draft 529 -> 525. Exact:
fn_80090AA4 (was sched 1). Equivalent: fn_801E1CB4, fn_800E8504, fn_801E2458 (sched),
fn_800398B0 (remat). Equivalent with fewer words: fn_8004F5EC slots 30 -> regs 20. Closer
drafts: fn_801E1540 83.61 -> 97.05, fn_801E2620 90.45 -> 94.85, fn_801B9D94 91.75 -> 95.56,
fn_80038A48 96.80 -> 98.17, fn_80038F28 96.05 -> 98.17, fn_80039408 96.14 -> 98.37 (each
1 word now), fn_800FD774 92.91 -> 94.02, fn_80094CDC 79.75 -> 85.63, fn_800900F4 93.74 ->
94.30. Unit fully matched (not linked): text_80090AA4. Bug fixed: fn_801E2458 (2.85 ->
97.25) was permuter output that never assigned `slot` and tested `!1`, so it always
returned NULL. Accepted score drop: fn_800E8504 98.02 -> 97.98 (now sched).

- **The listed pairs.** Replacing the hand-written bodies with the inline calls:
  - Save slots (text_801E1540.c, text_801E2620.c, text_801E2458.c): fn_801E1540 and
    fn_801E1CB4 both start with the same six-slot search for the oldest invalid slot and
    the same header setup; written once as `Save_FindFreeSlot(u8 **save)` and
    `Save_InitHeader(slot, id)` they reproduce the original's `mr r4, r31` (the dead loop
    counter is a copy of `best`'s zero). A declaration-order grid over the search picked
    best, off, slot, minSize, i, valid: the same order as the exact Save_FindUnusedSlot
    of text_801E11AC.c, which the round-17 list had not named. fn_801E1540's other loops
    are plain loops again (id histogram over Save_FindLinkedSlot, a free-id search, a
    member count); the two walks over the member list are inlines that step their pointer
    parameter (round 15), the histogram clear stays 40 stores (a loop keeps its entry
    test), arg4 is s32 (the original has the clrlwi at the call). The 0x58/0x5C pair is
    one u64 copy (loads 0x58 first, stores 0x5C first). fn_801E2620: the cleanup loop and
    the two system-file scans (six slots by 0x4000, then two by 0x6000) were unrolled by
    hand, and `*(void * volatile *)arg0` was a draft hack.
  - Unit stats (text_80038A48.c): fn_80038A48, fn_80038F28, fn_80039408 and fn_800398B0
    call Unit_GetCappedStatIn and two struct-array slot searches copied from the exact
    fn_80038748 (`&u->weapons[temp]` gives the original's `index*8 + 0x1CC` before
    `+ self`; the file's pointer-arithmetic Unit_FindEquippedSlotIn gives add-then-addi in
    every spelling). fn_80039408 returns s8 (its callers declare s8; the original returns
    the unextended register). fn_800398B0 also needed its `global_optimizer off` pair
    removed and the signed bonus fields read as `(s32)slot->item[n]`. Left in the other
    three: the current-HP load sits after the clamp in ours (before it in the original)
    and the slot search's `temp = 0` is a `li` (the original copies the bonus's zero);
    reading HP first, as the left operand of the compare, or through other inline
    expressions moves the loads but not into the original's order.
  - fn_800FD774: Map_CompareNeighborAllegiance and GetItemDD54; the first rank of the
    weapon compare goes into a wider local (the original copies the u8 result into a saved
    register with a second clrlwi). fn_800E8504: the pair is a false hit (fn_800C9400 and
    strlen tokens); `made = 0` next to the allocation gave sched.
  - fn_80096418: the scan in its 0x56 case is Event_ScanPositiveArg inside the command-flag
    inline (the exact fn_800971F8 is that inline); with it and a declaration shuffle the
    eqperm rows went 180 -> 80, but the objdiff score fell 97.79 -> 97.41, so it was not
    applied. Without the draft's `global_optimizer off` it is much worse.
  - fn_801B9D94: InitUnitHireWidget, a text-widget inline for the second object, 1.0f
    literals and the init() call made on the constructor's return value (the original
    loads the vtable from r3). Left: see the widget constructors below.
- **Scan over all files** (tools/inline_scan.py, new): 79 functions with `--proven` (only
  inlines that a 100 % function calls), 230 without. Many unproven hits are tautological:
  the inline was copied out of that very draft in an earlier round (Ai_TryMoveAndAttack /
  fn_80128D98, get_4F5EC_*, Unit_80052CA8 / MapObj_GetOwner, Ai_TryFallbackMove). Worked:
  fn_8004F5EC (get_4F128_resource for its fallback lookup: the second name buffer and its
  stack slot go away), fn_80094CDC (Item_CheckUseMask with Item_CheckUnitFlags from
  text_80093088.c; the rest is the original's single exit through one result register),
  fn_800900F4 (UnitInfo_DrawIcons, which its file did not define: the call compiled as an
  implicit extern until the inline was copied in), fn_801E2458 (above).
- **f32 temporaries for float arguments.** fn_80090AA4 (sched 1): its sibling drafts pass
  the four rectangle floats of fn_8007D044 through `f1..f4` locals; written that way the
  int argument `p[8]` is loaded after the four lfs like in the original -> exact. Three
  exact functions in text_80090480.c / text_80090C50.c reach the same order by declaring
  fn_8007D044 with the floats first (a fake prototype; not touched, the bytes are exact).
- **Open: the widget constructors.** fn_801BA47C, fn_801AFF9C, fn_801B0AEC, fn_801723E8 (sched
  1 each) and fn_801B9D94 build a three-level widget (vtables 8028FDB0 -> 80292230 ->
  derived; fn_801363C4 is its destructor) inline after the allocation. In all of them our
  `lis` of the derived vtable is scheduled right after the first `addi`, the original's
  after the float load; in fn_801B9D94 and fn_801BA47C that also pushes the zero into a
  saved register. Tried: nested base/middle/derived constructor inlines with the
  rectangle as parameters (right = x + w, bottom = y + h fold to the original's
  constants), a C++ local class with operator new (fn_800C42D8) and constructor, every
  position of the derived vtable store, u8 / s32 / literal forms of the colour and
  zero stores: no change.
- Tried without success: fn_801E1540's remaining rows (the member-list base lives in r0 and
  is copied twice; passing the global to both inlines or other assignment places is
  worse), fn_801E2620 (MemAlloc's name `lbl_8027E980 + 0x14E` is hoisted into a saved
  register, the original rebuilds it at both calls; a string literal is worse; the
  `(s8)best_idx[i]` re-extension), fn_800FD774 (`lwzu` of the second struct copy;
  lbl_80330EAC rebuilt after the calls in the original), fn_80128D98 (prototype of
  fn_800FB96C from its definition, order of x/y: no change), fn_800970C8 (written like the
  exact fn_80097168: worse; grid over its init order: no change), fn_801EB294 (its five
  help-text calls as a SetHelpText inline: same bytes, left as it was; the saved register
  of `self` does not follow the declaration order), fn_801A64F8 (Battle_RollChance_801A55D4
  of its own file: 441 -> 489 rows, the inline's global is not CSE'd under the file's
  `global_optimizer off`), fn_8008FE5C, fn_801E2458's last word (the loop counter copies
  `best`'s zero; separate `li` in the original), the Dispos_GetAvgPos header parse in
  fn_80107294 / fn_80106BCC (the inline's loop body differs; needs a header-parse inline).
- **Decisions needed.** (1) docs/EQUIVALENT.tsv lists fn_800900F4 as regs 14 with
  text_8008FE5C.c, a merged copy; the report's unit is text_800900F4.c, where it is now
  sched 2. The merged copy was not synced (it would go regs 14 -> sched 2). (2)
  fn_80039408 is now defined `s8`; six file-scope prototypes in other units still say
  s32 (no code change, the callers declare s8 locally).

## Round 22 (near-match drafts)

Numbers (this branch, from bf99015): exact 8,288 -> 8,308, equiv 468 -> 463, draft 493 -> 478.
Exact (20): fn_801FAA9C, fn_801C6978, fn_801CA234, fn_801C2AD0, fn_801F7A60, fn_80038A48,
fn_80038F28, fn_80039408, fn_800398B0, fn_8017FD84, fn_80106BCC, fn_801EBE88, fn_801673D0,
fn_8001A5E4, fn_800CAF74, fn_800CB070, fn_801F8A98, fn_800F9FC4, fn_801A31C8, fn_80048E08.
New equivalents: fn_80180928 (regs 2), fn_8010EF74 / fn_8010DFC0 (regs 11), fn_8010CACC
(renamed 12), fn_800AC400 (sched 2), fn_80050F64 (regs 27), fn_800CE690 (regs 48),
fn_8015BAA8 (regs 40). fn_800AC810 left the TSV: check_regs says `other` at bf99015 too (a
stale row). obj_baseline check against bf99015: 0 violations, one accepted drop
(fn_800AC400, now sched). Still drafts: fn_8002DA30 (6), fn_801B8B94 (7), fn_801E80B4 (11),
fn_8018EC8C (37), fn_80253F6C (88).

- **Trivial inline wrappers fix colouring.** Wrapping one call or one field load in a
  `static inline` adds temporaries and changes the allocation order: fn_801C6978 (the f32
  ease call), fn_801CA234 (strlen as `char_traits::length` plus a SetValueText inline),
  fn_800CAF74/fn_800CB070 and their merged copies (strlen inline), fn_80106BCC,
  fn_801EBE88, fn_801F8A98 (a getter for one field). Scratchpad tools generated one variant
  per call site / load and greedily stacked improvements; worth keeping as a sweep tool.
- **C++ regions:** a prototype declared inside a new inline in a `cplusplus on` region gets
  mangled (`fn_800E8F00__FPv`); declare it `extern "C"` at file scope.
- **Narrowing inside an inline:** the list-advance loop in fn_8017FD84 only matches as
  `static inline void *Adv(void *node, s32 n) { s16 index = n; ... }` called with an s32
  local (original: `lha r0` then `extsh. r3, r0`).
- **Inline-call operands are evaluated first:** `if (Unit_CurHP_In(self) <=
  Unit_MaxHP_In(self) / 2 && ...)` puts the HP load before the clamp (fn_80038A48 and
  siblings, also the text_8003833C.c copies, which needed that file's own copy of the
  capped-stat inline). fn_800398B0's skill case only matches as an inline that builds the
  sum step by step.
- **Small shape rules:** `src = p->data; end = src + p->size;` (fn_801FAA9C);
  `(*(s16 *)(slot + 0xC))--;` and passing s16 fields straight to f32 parameters
  (fn_801F7A60, fn_801C2AD0); a big-endian u32 read as an inline (fn_8001A5E4); mixing a
  `(s8)` cast load with an s8-pointer load (fn_800F9FC4).
- **Merged copies count:** fn_801F8A98 is reported from text_801F8A98.c, not the merged
  text_801F196C.c; fix the unit the report uses (classify_equiv shows `unplaced`).
- Tried without success: fn_8010EF74/CACC/DFC0 (the helper's `direction` pointer and the
  caller's `unit` swap r21/r22; ~100 variants incl. the standalone fn_8010F3F4's shape, all
  pragmas), fn_80180928 (the help-text temp lands in r29, any named local adds a copy under
  `global_optimizer off`), fn_8002DA30 (`&lbl_8032FF08` built in r3 then copied),
  fn_801B8B94 (`y = i * 0x20` gives 2 words: y's start must be a non-folding copy of i),
  fn_801E80B4 (an s8 parameter removes the clrlwi but changes the idx compare).

## Round 23 (near-match drafts and equivalents)

Exact 8,308 → 8,322 (+14), equivalent 463 → 449, draft 478.

Newly exact: fn_8016F694, fn_80176BB4, fn_8018B434, fn_801F99C4, fn_8002BAFC,
fn_801A47B0, fn_80182704, fn_8004022C, fn_800940B0, fn_800888A4, fn_8017BB94,
fn_800067BC, fn_800D540C, fn_800D9804. fn_8018F374 went from 30 to 2 words.

Lessons:
- The word column of docs/EQUIVALENT.tsv is not always the real diff: "sched 1"
  rows were 63–89 words off. Run check_func -d first.
- `#pragma scheduling off` in a draft's push block is often wrong: turning it on
  (fn_800D9804) or dropping it (fn_800D540C) got these functions most of the way.
  After that, routing a call result through an existing local removed the leftover
  `mr` copies.
- fn_800067BC: a draft written as one statement per instruction matched once it was
  rewritten as plain C expressions per case.
- `li rA,0; mr rB,rA` (index starts as a copy of the count's zero) comes from a loop
  inside a counting inline (fn_8017BB94).
- Two load getters can be needed together where either alone does nothing (fn_80182704).
- A `base = lbl_X;` statement moved after a store fixed a lis/addi swap (fn_800888A4).
- Some files set `#pragma dont_inline on` without resetting it; new static inlines
  there are emitted as calls unless `#pragma dont_inline off` is added in the region.
- Wrapper-sweep changes that lower the word diff can still lower objdiff's fuzzy %;
  four such draft edits were dropped so obj_baseline stays clean.

## Round 24 (near-match equivalents)

Exact 8,322 → 8,372 (+50), equivalent 449 → 399, draft 478.

What worked, roughly by frequency:
- Prototype argument order: in a local prototype, moving float arguments in front
  of int arguments (or the other way) changes which argument registers are set
  first. Int and float use separate register classes, so the ABI is unchanged.
  The same applies to a function's own parameter list (prologue copy order).
- Per-function optimizer settings: `optimization_level 1/2/3`, `opt_lifetimes off`,
  `opt_propagation off`, `opt_common_subs off`, `opt_loop_invariants off`. Scope them
  as `#pragma push` / `#pragma X` / function / `#pragma X reset` / `#pragma pop`.
  A bare push/pop leaves X on the pragma's reset stack, and a later unmatched
  `reset` then breaks other functions (seen in text_80101F0C.c).
- Rewriting asm-shaped drafts as plain C: one temp per value, hand-built structs,
  unrolled loops, `p += 8` loop pointers, `x & ~x` zeros, volatile tricks.
- File-scope inlines: an inline returning a small struct by value; a switch in
  `static inline u8 Conv(u8)`; a build-up sequence in `Init_X(...)`; a byte-key
  inline that only matched with a `const char *` parameter.
- `extern const f32 lbl_X;` lets the scheduler hoist the load.
- A one-word struct parameter passed by value (the ABI passes a pointer).
- Smaller fixes: declaration order and non-`register` locals; nested ifs in place
  of `&&`; `u32 *` locals instead of `void *` plus a cast; a 1-bit bitfield in place
  of `__rlwinm`/`__rlwimi`; s8 locals passed straight to calls.
- Automatic one- and two-pragma sweeps found the leads; agents finished them.
- Close misses (1–2 words) for the next round: fn_8003670C, fn_8019E8B0,
  fn_800F51A0, fn_8004E178, fn_800F9950, fn_800F9A54, fn_8026386C,
  fn_80076A88 (3 words).

## Round 25 (drafts)

21 drafts became exact (8393 exact / 399 equivalent / 457 draft). Levers that
closed one-instruction size misses:

- Natural C instead of asm-shaped drafts: `/` on s64 instead of explicit
  `__div2i`, `&arr[i]` instead of `p++` walks, real `for` loops (counted
  `bdnz`, compiler unrolling) instead of hand-split loops, and dropping
  leftover `opt_strength_reduction off` / `global_optimizer off` pragmas.
- A global array used directly every time (`lbl[i-1].next = &lbl[i]`) rather
  than through a pointer local.
- "Constant-argument inline": moving a loop into a file-scope `static inline`
  that takes the constant (e.g. `0`) as a parameter reproduces the original's
  `mr` copy of that constant. Loops in inlines that start from a parameter
  give the `mr` of the start value; increment order fixes the last `addi`.
- C++ `new` pattern: the null-check branch skips only the constructor stores,
  so close `if (obj)` right after them and do the rest unconditionally.
- Redundant `(s16)` casts on s16 locals/fields restore an `extsh`; computing
  into a temp then copying (`a = expr; b = a;`) restores an `mr`.
- Returning `self` (`void *`) where the asm ends in `mr r3,r31`; storing back
  into a parameter instead of a new local.
- Scoped pragmas: `optimize_for_size on` (stops an unwanted 2x unroll),
  `opt_propagation off`, `opt_loop_invariants off`, `global_optimizer off`.
- `*(volatile u8 *)` read to force a reload the original does.
- fn_80261344 uses `fcmpo` + `beqlr`, which MWCC never emits from C; it is an
  `asm` function like its neighbour fn_80261398.

Still open, recurring: `li rA,0; mr rB,rA` where we emit two `li`
(fn_8012F360, fn_8017CC50, fn_80167190, fn_801B8B94, fn_80138E58); base
address loaded into a temp and copied instead of straight into a saved
register (fn_8010F3F4, fn_8000D048, fn_800F8E5C, fn_80041254, fn_8007BD30).

## Round 26 (drafts)

17 functions became exact (16 drafts + 1 equivalent; 8410 exact / 398
equivalent / 441 draft). The main lever this round was inlined bodies:

- MWCC allocates registers and shares constants differently inside an
  inlined body. Moving a function's whole body into a file-scope
  `static inline Body_FN(...)` that the exported function only calls
  (scoped `#pragma push` / `#pragma always_inline on` … `reset` / `pop`)
  produces the original's `li rA,0; mr rB,rA` zero copies, which plain
  function code never does. `x = y = 0` inside the inline brings back two
  separate `li`. Declaration order inside the inline then fixes registers;
  reversing the declaration list worked several times.
- Passing a global table to an inline as a pointer parameter and copying it
  into a local there loads the address straight into the saved register
  (no `addi r0; mr rY,r0`).
- Splitting into a head inline and a tail inline (fn_800C47E8, fn_800C4B8C)
  or keeping the head in the function and inlining the rest can beat a
  whole-body inline.
- Gotchas: files with `inline_depth(0)` need `inline_depth(4)` in the push;
  in C++ regions the inline's callees need file-scope `extern "C"`
  prototypes or calls get mangled; in units with `optimization_level` /
  `global_optimizer` / `opt_register_coloring` blocks, `#pragma pop` alone
  did not undo them — add explicit `X reset` lines before the pop.
- A sweep tool for the transform (variants A/B, scored with the variant
  tester) found 3 exact matches among drafts and 1 among equivalents.

Still open: fn_80041254, fn_8007BD30 and fn_8018A0A8 need their referenced
data defined in the unit (`addi rX,rY,0x0`); fn_801E4FB8 (3 words) and
fn_801E4E8C (4) differ only in scheduling before the loop; fn_8010F3F4 (2)
has two `li` in swapped order.

## Round 27 (drafts)

11 more functions exact (8421 exact / 388 equivalent / 440 draft), all from
the inline-body family of Round 26:

- Tail inlines: the wrapper keeps its declarations and the first K top-level
  statements and passes the locals the rest needs into an inline
  (fn_800C4F30, fn_800C50FC, fn_801218B4). A sweep generator for this lives
  in the session scratchpad (gentail.py); it is mechanical once the moved
  part only uses parameters and passable locals.
- Whole-body inline combined with `global_optimizer off` or
  `optimization_level 3` inside the same push (fn_80184578, fn_800E3040).
  The `opt_*` off pragmas (lifetimes, propagation, common_subs,
  loop_invariants, strength_reduction) produced byte-identical code in every
  tested case, so sweeping them is wasted time.
- `i = score = 0` emits the two `li` in source order without a `li; mr`
  copy; a do-while instead of a for drops the initial branch to the test
  (fn_8010F3F4).
- In C++ regions where file-scope `extern "C"` prototypes clash with
  existing declarations, wrap the inline in `#pragma cplusplus off` …
  `reset` (fn_8017AACC).
- Block-local pointers for repeated global loads and reading an array
  element into a temp before comparing fixed the last register swaps.

Close but open: fn_800ADEB0 (1 word, `mullw` operand order), fn_8010FDB8
(1, `andc` vs `li r7,0`), fn_80123988 (2, `addi rX,rY,0` vs `mr`),
fn_80099AD0 (2), fn_801F18D4 (2, likely an inlined C++ ctor chain).

## Round 28 (drafts)

Full sweeps of all 440 drafts with the inline families (whole body, tail,
head, head + tail, each with declaration reversal/rotation and with
`global_optimizer`/`optimization_level`/`scheduling`/`peephole` variants)
found only fn_8002DA30 exact (plus the equivalent fn_801ADFCC and the wip
files fn_800B7A80, fn_801D1CAC). 8423 exact / 387 equivalent / 439 draft.
Almost every remaining draft stays at a size mismatch under every variant:
they need real source rewrites (wrong types, missing/extra statements,
C++ constructs such as inlined constructor chains or local statics), not
compiler-shape tricks. Near misses: fn_80190920 (3 words, `optimization_level
1` + tail inline, `cmplwi` scheduling), fn_8009542C (2, `off += 8` placed
after the call), fn_800BBA38 (wip, 2: an inline with several returns routes
the value through r0).
- In C++-mode files the generated inlines must be wrapped in `extern "C" { }`
  or their block-scope prototypes get mangled; check_func masks such
  references, so check with `check_func -v`.

## Round 29 (hand rewrites of drafts)

Drafts rewritten from the asm by hand: 2 exact (8425 exact / 387
equivalent / 437 draft), many brought to the right size.

- fn_80190A1C: the original drew through a helper taking a plain `int`
  and testing `(u8)mode == 1` inside; that is the "redundant" `clrlwi`.
- fn_80252188 (MusyX envelope command): the body is two inlined helpers
  (curve-table volume translation and envelope start); the 0x7F0000 clamp
  inside the inlined body gives the original's `mr r29,r0`. The sibling
  fn_80252058 calls the same helper with `*(u32 *)(voice + 0x158)` (13 words
  left, one saved-register pair).
- Extension levers: `s32 v = (s16)field;` then `(s16)v` keeps an `extsh`
  that `s32 v = field;` loses; the 0x8013 grid/UI functions hoist `lha`
  loads into the prologue only with a pointer-to-const object parameter.
- Right size but registers still off (best sources in the session
  scratchpad): fn_8013406C (56), fn_801344AC (20), fn_80134988 (26),
  fn_80133EA4 (20), fn_80136320 (22), fn_80181354 (10), fn_80164BF0 (14),
  fn_800A2FC4 (4), fn_80190920 (8).
- C++ `this` copies (`mr r26,r31` in fn_801CA814, `mr. r4,r31` in
  fn_801F9D50) are propagated away by every constructor spelling tried.

## Round 30 (near candidates + equivalents)

+20 exact (8445 exact / 369 equivalent / 435 draft): 3 drafts
(fn_80252058, fn_80190920, fn_80075A9C) and 17 equivalents.

Levers that worked:
- Shared helper inline for sibling functions: fn_80252058/fn_80252188
  (one envelope inline, `u32 tvol; u32 time; s32 mstime; u16 curve; u8 *ptr;`,
  `__rlwimi` for the curve index), fn_802567B0/fn_80256FF0 (`appendE00`).
- MWCC orders commutative operands by how they were created, not by source
  order: a call result or loaded value in a named local (own statement, or a
  comma expression inside a call argument) flips `add`/`mullw` operands
  (fn_800ADEB0, fn_800776A0, fn_80250E48).
- Popup draw family (`fn_80166AE8(x, y, str, proc)`): drop
  `#pragma scheduling off`, scope `global_optimizer off` inside push/pop with
  an explicit reset, call the virtuals inside the args via comma expressions,
  `s16` results declared first, no `str` local (fn_80075930, fn_80076A88,
  fn_80078224, fn_80078AB8, fn_80075A9C).
- `volatile` reads keep two loads separate / move a load (fn_80261E6C,
  fn_800F3860).
- An `s16` local receiving an `s32`-returning inline puts the `extsh` into the
  variable's register (fn_80190920).
- Pointer-to-const parameter + body in an inline with an `s32` parameter
  (fn_80181C40).
- Two index expressions differing only by a `(u32)` cast give two induction
  variables (`li r31,0 … mr r30,r31`, fn_800DFEFC).
- Small casts/types: `(s16)` on a u16 argument (fn_800F9E90), `s8` → `s32`
  local (fn_800AC400), statement order (fn_80136168).

Near misses (1–4 words): fn_8003670C, fn_8007386C, fn_80075C78,
fn_8026386C, fn_8019E8B0, fn_800A2FC4, fn_800F9950/fn_800F9A54 (same `(s16)`
cast → 3), fn_80128630/fn_801283D4 (likely a shared inline), fn_800A9174.

## Round 31 (equivalent near misses, second passes)

+25 exact (8470 exact / 344 equivalent / 435 draft). Mostly equivalents.

Levers that worked:
- Inline helper with a parameter called with a constant 0: assigning or
  looping on that parameter gives `mr rX,rY` where a literal gives `li`
  (fn_80010770/fn_80010B78, fn_80023FF4, fn_801302F4, fn_80124424,
  fn_8003670C).
- SJIS decode: read the trail byte first through `volatile`, combine with
  `__rlwimi(low, (u32)(s32)lead, 8, 16, 23)`, `const u8 *` string params
  (fn_801047DC, fn_801049E0, fn_80104BF4, fn_80104E68, fn_80104FC4,
  fn_80105124).
- Struct views: voice table as a struct array (fn_80256C14), typed writes
  `((Voice *)p)->flags |= …` (fn_80251F24), typed list nodes (fn_801E9E30,
  fn_801EA248), whole-struct template copies (fn_801A7794), file-scope
  `Self` struct as the parameter type (fn_801AEE58, fn_80191590).
- C++ `new T(String(...))`: local string class with inline ctor/dtor and a
  default allocator argument, the new as one comma expression, real virtual
  calls (fn_8019914C; adds a weak `__dt__9Str_9914CFv`, unit is NonMatching).
- Literal `0.0f` instead of an extern zero constant fixes float colouring
  (fn_80124424).
- Declare a local without initializer and assign it later (fn_800FC170);
  params directly instead of m2c copies (fn_800A3A68); float params first
  (fn_8012F154); `#pragma opt_common_subs off` as in sibling functions
  (fn_8007CD08); fresh `u8 zero;` local under `opt_propagation off`
  (fn_80256DD8); separate walker per loop (fn_80244AE8); `u64 mask` local
  (fn_8024800C).
- Merged units often hold stale copies of functions already exact in their
  split file; syncing them (text_80256000.c, text_80249DD0.c) fixes the
  object but does not change the coverage count.

Near misses: fn_8007386C (1), fn_80075C78 (2), fn_8026386C (2),
fn_8019E8B0 (2), fn_80172B74 (3), fn_8018F6E8 (4), fn_801EA018 (4),
fn_801F0A74 (7, string stack slots), fn_800DD598 (3).

## Round 32 (big drafts)

Goal: the largest drafts (average 1.1 KB, 612 KB in drafts at the start),
low-fuzzy ones first, game logic before the sound library. Result: 26 large
functions exact (fn_801C45A4 5.6 KB, fn_800D38BC 6.7 KB, fn_800D0C5C, fn_8011…
C++ AI functions, the VM in text_80011A5C.c, particles, sound fades), 13 asm-unit
drafts placed as their own units (NonMatching: rodata/strings are not split, so
linking them as Matching fails), and matched_code 64.63 % → 67.80 %.

Many of the old drafts had real logic bugs (port-relevant): fn_800A424C (endless
loop), fn_8004CACC (uninitialised vectors), fn_800581A4 (Hermite/fade),
fn_801F3E60, fn_801506AC (delta 0, /128, dead code), fn_8002EB54 (signed
modulo), fn_80164350 (missing arg), fn_8025A3A4 (envelope loop). Fix logic first,
then match.

Levers (new or confirmed on big functions):
- **Loops into inlines.** A loop moved into a static inline with its own locals
  gets HIGHER registers than function-level locals. This fixed counter/pointer
  swaps that no declaration order or separate counter could (fn_801FD3B4,
  fn_801FCCA0: `Emit`/`MoveAll`). Big inlines need `#pragma inline_max_size`
  and often come out worse; keep them to loop size.
- **Out-params into caller locals.** Values computed by an inline and written
  through `f32 &r` / pointer out-params into a caller local, one local per call
  site (fn_80116FE8, fn_80114124, fn_80083F08 `TexSize`/`TexBind`).
- **Locals computed inside inlines.** Edge/position inlines that compute their
  own x/y/w/h: colouring follows assignment then declaration order
  (fn_8015BAA8 family, fn_801569C4).
- **Struct passed by value** reproduces the copies m2c showed as volatile temps
  (fn_801C45A4 `FxInit(u8 *, Position)`).
- **Caller-local element pointer.** `f = &tbl[(u32)i]; FadeStop(f);` at each call
  site with pointer params instead of an index (fn_800AF0B4).
- **Index tables by the loop variable** (`tbl[n]`), the compiler
  strength-reduces into the original's pointer registers (fn_8006A930); a real
  stepped pointer local where the original has one (fn_800661A8).
- **Flat loop over a 2-D array** (`for (i = 0; i < 8; i++) &a[0][i]`) gives the
  unroll-by-2 with the dead counter beside ctr (fn_801D15D4).
- **Pooled statics.** A TU whose code addresses everything as base+offset
  (r31) has its statics defined separately and referenced in layout order by a
  dummy function, like string pools (fn_800B412C).
- **Operand order.** `/ 64.0f` keeps the variable first in `fmuls` where
  `* 0.015625f` puts the constant first; `t = atan(..); r = t; r *= c;` moves
  the result register.
- Smaller: `*(s8 *)` loads instead of casts, block locals per switch case,
  post-increment VM macros, if/else instead of assign-then-overwrite, cast
  local `Obj *o = (Obj *)p` ranks above params, real locals instead of the
  `m2c_stk` union, nested inline blocks after first-level ones, pass-through
  wrapper inlines to reorder stack slots, C++ (`#pragma cplusplus on`, small
  classes for vtable calls, String from fe_string.h), float params first,
  `while (n--) *p++ = 0;` zero fills, `opt_loop_invariants off`.

Near misses: fn_80115C0C (6, prologue), fn_80061A08 (8), fn_80116988 (16,
float colouring of saved x/y/z), fn_800B412C (27), fn_801D15D4 (53),
fn_801D0480 (73), fn_80083F08 (96), fn_8015D240 (121), fn_800F2174 (132),
fn_801569C4 (144), fn_801676AC (303), fn_801D3D3C (19 KB, right size, 1655).

## Round 33 (asm-unit drafts placed, near misses, clean rewrites)

Result: +31 exact (8495 → 8526), matched_code 67.80 % → 70.22 %, fuzzy
93.10 % → 97.57 %.

- **Asm-unit drafts are now built.** `tools/place_m2c.py --nonmatching`
  places wip drafts that compile but do not match yet as their own units
  (NonMatching, main.dol unchanged). 119 drafts were placed at once; the
  report now measures them (fuzzy +4 points). The prelude stripper only
  strips when the `M2C_MACROS_H` guard is present (it used to cut
  hand-written drafts that mention m2c in a comment).
- **Clean rewrites beat tuning raw m2c.** Placed drafts rewritten from the
  asm with real prototypes, struct views and real types went from
  110–500 differing words to exact in one pass (fn_8011FB58, fn_8011E12C,
  fn_8011AE6C, fn_800BD704, fn_80070F54, fn_8006DFD8, fn_800B080C,
  fn_801DFE60, fn_8006F7F0, fn_80018594, fn_800180F4).
- **Check callee prototypes first.** fn_8011E4B8 was blocked only by a fake
  4th argument to fn_80122170 (the constant 1 then could not be shared);
  fn_8011E12C, fn_800180F4, fn_801414F8, fn_801E047C passed invented or
  missing arguments.
- **Colouring priority (window-frame family, fn_80157930 & co.):**
  declaration and assignment order had no effect there; what moved
  registers was (1) a value returned by a tiny inline is coloured higher
  (`x2 = Add_7930(x, w)`), (2) s32 locals are coloured lower than s16,
  (3) a shared expression passed directly (`t19 - t20` to two calls) is
  coloured lower than a reassigned local, (4) declaration order inside an
  inline can matter (TileCornerRB_D240: `s16 y;` before `s16 x;`).
- **C++ `new` lowering:** `obj2 = alloc(); obj = obj2; if (obj2) obj =
  ctor(obj2, ...)` fixed a self/obj swap (fn_800D8E14 + 4 copies).
- **Whole body into an inline** keeps the top values function-level and
  moves the rest higher (fn_800810BC, fn_80182CE4); it is not inlined under
  `global_optimizer off`, with gotos, or with local virtual classes.
- **Field re-read instead of the copy** gives `lbz r0; extsb rX, r0`
  (fn_801D3D3C: `old = o->x12; o->e4c[o->x12].flags &= ...`); an inline
  called with constant 0 gives `li rA,0; mr rB,rA`.
- Smaller: if/else instead of assign-then-overwrite for a value's register
  (fn_800B1368); products written inline instead of temps for float
  colouring (fn_8011B204); `return lbl_X;` when the original leaves the
  address in r3 (fn_80110128); a direct s8 parameter instead of a copy
  (fn_8002C530); struct assignment instead of word copies (fn_801EFDC8);
  `y5top = a + b; y5 = y5top + w` for fadds order; `/ 64.0f` keeps the
  variable first in fmuls; globals declared as arrays when the original
  uses lis/addi; `const f32` globals when loaded once.

Logic bugs fixed this round: fn_801D3D3C (flag test read the high byte of
an s16), fn_801EFDC8 (found test, pointer passed as length), fn_801B484C
(inverted scale test, stat stride, swapped args), fn_80041514 (u8 mode,
HUD flag test, fake float args), fn_800BD704 (u8 return truncated signed
results), fn_80069354 (GX_REPEAT on flag 0x20).

Near misses: fn_801EFDC8 (1), fn_80064C4C (6), fn_80115C0C (6),
fn_80061A08 (8), fn_801CEC68 (9), fn_80116988 (10), fn_801D15D4 (11),
fn_8014127C (12), fn_80063614 (18), fn_801E0154 (18), fn_800B412C (23),
fn_8020197C/fn_801FF6B8 (24), fn_801569C4 (29), fn_8014BC10 (31),
fn_80063C2C family (52 each, volatile registers only), fn_8010CACC
family (11–12, shared inline), fn_800DEA50/fn_800D6374/fn_801FC038
(recursive tree erase, likely self-inlined). Gradient frames
(fn_8015DE0C, fn_8015F24C, fn_80159898) are 12 bytes short: the original
keeps `addi rX, base, 0x20/0x10` colour pointers that our C folds.

## Round 34 (clean rewrites, pooled statics, GXColor by value)

Result: exact 8,526 -> 8,543, matched_code 70.22 % -> 70.78 %, fuzzy 97.57 % -> 97.79 %.

New levers:
- Pooled statics: MWCC creates a `...bss.0` / `...data.0` pooled base register only when the
  function references >= 4 distinct static objects. Define the unit's statics in the file, in
  address order (plain storage cast to the class type avoids static ctors), and touch them in
  address order from a dummy function if needed (fn_80018E0C, fn_80018F08, fn_80147188,
  fn_8006F09C, fn_8006F020).
- GXColor by value: a colour parameter that is a 4-byte struct passed by value (EABI: pointer
  to a caller-made copy). Because the copy is a local object the colour `lbz` loads cannot alias
  the volatile GX FIFO stores, so the scheduler interleaves them like the original. Use the
  `PPCWGPipe` union + `volatile PPCWGPipe GXWGFifo : 0xCC008000` with GXPosition3f32 /
  GXColor4u8 / GXTexCoord2f32 inlines (fn_800113C4, fn_8004A864, fn_80008C24). In callers,
  `s32 spC = lbl_X; f(&spC)` becomes `f(lbl_X)` with `extern GXColorP lbl_X`.
- Stack-slot test for by-value args: declared locals get descending addresses in declaration
  order; compiler temporaries (by-value arg copies, struct-return temps) go below all declared
  locals, in creation order; inline locals/temps below those. arg1's copy at the highest address
  means by-value; at the lowest address means explicit locals declared d, c, b, a (pointer form).
- TU string pools: use literals at verified pool offsets (`tools/poolpad.py`), never
  `lbl_pool + off` (gets hoisted into a saved register).
- Mtx locals: MWCC gives later-declared locals lower addresses — declare in reverse stack order.
- Real local `const u8 *base = lbl_X;` + `#pragma opt_propagation off`/`opt_common_subs off`
  keeps an address in a saved register (fn_800EFEE0).
- `#pragma use_lmw_stmw off` per function when the original saves registers one by one.
- Volatile arrays + post-incremented list pointer when the original keeps every store in
  source order (fn_8006F09C).
- Same address form as neighbouring statements (`(s8)*(s16 *)((s32)p + (i << 2) + 6)`).
- Tiny value-returning inline around a call result (`unit2 = Cur_EB294();`).

Compiler version trap: fepor/auto units without `mw_version=` in configure.py compile with
GC/1.3.2, but `check_func.py --fepor` defaults to GC/2.6. text_80008C24.c matched in check_func
and regressed in the build; both its exact functions match with 2.6, so it now has
`mw_version="GC/2.6"`. Always confirm with the full build's report.json.

Logic bugs fixed in drafts: fn_801CC844 struct missing a 4-byte gap (4 fields 4 bytes too low);
fn_8004EB14 float stored through a 16-bit-truncated pointer and wrong fn_800688D4 argument;
fn_80009008 packed scaled instead of raw colour bytes; fn_800AECC0 void, fake args; many fake
extra args (fn_80142ED0, fn_8006F09C/fn_800C0658, fn_800C221C printf, fn_801D2FE4).

Original-game bugs (kept, for the port): fn_80143784 erases list nodes while iterating and can
read a freed node's `next`; fn_80060BA4 case 8 calls C_QUATMtx (mtx->quat) on an uninitialised
matrix and overwrites the actor's translation; fn_801E080C dereferences `m->cur` without a null
check when no valid save exists.

Near misses left: fn_801CC844 22, fn_80116988 2, fn_8006720C 2, fn_801451BC 5, fn_801E80B4 4,
fn_8004E178 2, fn_8018F374 2, fn_80166DD0 2, fn_80053F68 3, fn_801D2FE4 9 (dead holder-dtor pad
`b; bl fn_800C428C` — C++ object with destructor), fn_8011C018/fn_8011C2B8 20+ (dy abs form),
fn_800F8994 12, fn_80121A98 8, fn_801EFDC8 1, fn_801E4D54 -> fn_8013FCE0 slot order (open lead).


## Round 35

**Totals:** 9249/9249 C; exact 8551 (92.5 %, +8; +6,444 matched bytes), equiv 364 (3.9 %),
draft 334 (3.6 %); matched_code 71.04 % (+0.26 %), fuzzy 97.91 % (+0.12 %).

**New exact matches (8):**
- `fn_8014433C` (584 B, 28.45% -> 100%, `src/game/r80143784/fn_8014433C.c`)
- `fn_80111740` (936 B, 41.25% -> 100%, `src/game/r801101D0/fn_80111740.c`)
- `fn_80142078` (584 B, 89.34% -> 100%, `src/game/r8013CDCC/fn_80142078.c`)
- `fn_8014246C` (584 B, 87.97% -> 100%, `src/game/r8013CDCC/fn_8014246C.c`)
- `fn_800B50FC` (1,548 B, 91.51% -> 100%, `src/game/r800AE5A8/fn_800B50FC.c`)
- `fn_80140830` (724 B, 94.04% -> 100%, `src/game/r8013CDCC/fn_80140830.c`)
- `fn_8014042C` (436 B, 90.23% -> 100%, `src/game/r8013CDCC/fn_8014042C.c`)
- `fn_8006CF60` (1,048 B, 68.88% -> 100%, `src/game/r8005F84C/fn_8006CF60.c`)

**New / tightened equivalents & rewrites:**
- `fn_80017C1C` (1,240 B, 50.58% -> 99.83%, `slots` equiv)
- `fn_80144B60` (532 B, 0.00% -> 98.95%, `regs` equiv)
- `fn_80069354` (1,212 B, 95.93% -> 99.95%, `regs` equiv, 3/303 words)
- `fn_80142C00` (720 B, 95.56% -> 96.14%, `remat` equiv)
- `fn_80201778` (516 B, 69.16% -> 86.02%, clean C++ rewrite)

**New tricks:**
- **C++ constructed 2-field `Pos(0, 0)` gives zero-copy CSE (`li r6, 0; mr r29, r6`)**:
  `struct Pos { s32 x, y; Pos(s32 a, s32 b) : x(a), y(b) {} };` causes MWCC to reuse `r6 = 0`
  for `y = 0`, `mr r4, r6` null fallbacks, and to elide `else { r6 = 0; }` completely in cases
  that overwrite `x` (`fn_80142078`, `fn_8014246C`). Combined with `s32 total = (s16)p->frames;`
  and `(s16)total`, both 584 B siblings matched 100%.
- **OSFastCast `psq_l`/`psq_st` with a single function-scoped `f32 v`**: passing a temporary
  expression to `static inline u16 StQ3(register f32 v)` allocates a separate non-volatile FPR
  (`f20..f31`) per call site. Passing a single function-scoped `f32 v;` keeps only `f31`, and
  splitting `dv = LdQ2(...); v = LdQ3(...); dv *= w; v += dv;` stops `fmadds` contraction and
  matches `fmuls` + `fadds` (`fn_8006CF60`, 1,048 B).
- **Separate static arrays in `.data` for `addi r3, r31, 0; lwzx`**: pooling `static s32 sTev[16],
  sMap[8], sCoord[8], sMtx[10]` (touched in `StringPool_8026B7F8` so no extra symbol is emitted)
  restores the exact `addi r3, r31, off; lwzx` sequence (`fn_80069354`).
- **Pre-computing `s32` terms before float conversion in `Tween::Apply`**: `s32 total =
  Last()->frames + 1; s32 cur = step + 1; f32 n = total;` fixes the `lha`/`xoris`/`lfs`
  scheduling in both `fn_80140830` and `fn_8014042C`.
- **Quicksort partition loop & `!(c2 > 0)`**: `for (;;) { while (hi >= lo) { ... if (c < 0)
  goto found; hi -= step; } break; found: while (lo < hi) { ... } break; }` gives the double
  `b L` bottom-tested structure, and `if (!(c2 > 0))` gives `neg; andc; srwi.` (`fn_800B50FC`).
- **Include path in `src/game/`**: always `#include "fe_string.h"` (never `"game/fe_string.h"`),
  because `build.ninja` passes `-i src/game`.

**Logic bugs fixed in drafts:**
- `fn_8014433C`: removed invented m2c extra argument `fn_80007898(1, temp_r4)` -> `fn_80007898(1)`
  and fixed virtual call arguments.
- `fn_80111740`: removed invented m2c arguments on `strlen`, `fn_800C42D8`, and `fn_800C9ABC`.
- `fn_800B50FC`: replaced m2c bit-twiddling approximations with real `k = (u32)bits > 32U ? 0 : 32 - bits`
  and `!(c2 > 0)` checks.

**Original-game bugs (kept, with `PORT NOTE`):**
- `fn_80017C1C`: indexes `k[count - 1]` after `k` has already been advanced by `count`.

## Round 36

Baseline: `main` (`d8c4b08`, 8,551 / 9,251 exact, 1,782,316 / 2,508,828 B matched = 71.04%, 97.91% fuzzy; 364 equiv, 334 draft).

**New exact matches (4 functions, +5,080 B matched code):**
- `fn_80061A08` (3,864 B, 99.95% -> 100.0%, `src/game/r8005F84C/fn_80061A08.c`): single-anim branch `GAnimKey *key` declared locally while reusing outer `s32 i`, resolving the last `r17`/`r22` register swap.
- `fn_800B47F0` (472 B, 82.43% -> 100.0%, `src/game/r800AE5A8/fn_800B47F0.c`): clean rewrite of sound thread with `.bss` static pool (`lbl_80312BD0`), removed 3 invented m2c args on `OSYieldThread()`, and `sQueueA[i] = 0;` / `sQueueB[i] = 0;` after `for (i = 0; i < 15; i++)`.
- `fn_800BE3CC` (432 B, 89.81% -> 100.0%, `src/game/r800AE5A8/fn_800BE3CC.c`): clean rewrite with 16-byte `TalkQuery_800BE3CC lbl_8031FFC0` struct and `MatchEvent` / `HasTalkEvent` inlines.
- `fn_801414F8` (312 B, 93.10% -> 100.0%, `src/game/r8013CDCC/fn_801414F8.c`): clean C++ `Tween` rewrite (`AddTarget`/`PushBack`), removed invented 3rd arg on `fn_8000CAA0`/`fn_8000CAF0`.

**Clean rewrites & new equivalents (14 functions, all improved):**
- `fn_80070084` (348 B, 53.29% -> 97.70%, `sched`): C++ virtual methods, `f32 x` computed before `GetH()`, removed invented m2c args on vtable calls `0x58` and `0x4C`.
- `fn_8006FE44` (468 B, 80.90% -> 98.76%, `regs`): clean C++ rewrite (sibling of `fn_8006F9F4`), removed invented `total` arg on `GetHeight()`.
- `fn_8006F9F4` (496 B, 97.22% -> 98.95%, `regs`): exact size 124 words, 100% instruction-identical.
- `fn_801D2FE4` (320 B, 94.93% -> 98.94%, `regs`): C++ `std::list<Entry>::insert` with real RAII `Holder::~Holder()` destructor and placement `new`, eliminating `volatile` hack and reproducing the unreachable `bl fn_800C428C`.
- `fn_802013C0` (372 B, 81.97% -> 96.49%, `sched`): C++ `MsgWin_802013C0` with real `StringPool_802820B8` strings (`MESS_EURGB60HZ_YES/NO/ASK`), removed 5 invented m2c args on `fn_800C42D8` and 1 on `vtbl+0x50`.
- `fn_80144F78` (404 B, 84.45% -> 95.20%, `regs`): clean C++ MSL `std::list::merge`, removed fake `arg5` and fixed missing `this` arg on `fn_80145124`.
- `fn_801E047C` (912 B, 94.89% -> 95.03%, `sched`): replaced `lbl_8027E980 + 0x14E..` with `StringPool_8027E980`, removed `#pragma opt_loop_invariants off`, extracted `PickSlot`.
- `fn_801D1F28` (496 B, 80.86% -> 91.44%, `remat`): clean C++ rewrite with `Win_801D1F28` virtual calls (`DrawBase`, `GetWidth`).
- `fn_80146D44` (456 B, 84.01% -> 97.06%): clean `SoundMgr_80146D44` struct (`bgm[4]`, `voice[10]`, `se[28]`), removed redundant `(u8)` casts.
- `fn_8013F3D0` (380 B, 89.39% -> 94.15%): replaced broken `sp8`/`spA` with `Pt_8013F3D0` struct (fixes m2c constant-folding `spA` to `0.0f`).
- `fn_801D28A8` (400 B, 55.62% -> 84.13%): clean C++ rewrite with variadic `fn_8001019C`, virtual `GetW()`, removed invented args on `fn_80161AA8` and `fn_80152B4C`.
- `fn_8006555C` (216 B, 72.37% -> 82.87%): fixed return type `u16` -> `s32` and `GetBlk`/`GetEntry` inlines.
- `fn_801CF134` (496 B, 71.79% -> 76.64%) & `fn_801CD764` (476 B, 71.53% -> 74.82%): clean C++ rewrites with `DrawHLine`/`DrawVLine` and `Color` struct (exact sizes 124 and 119 words).

**Original-game bugs (kept, with `PORT NOTE`):**
- `fn_80146D44`: clamps `lbl_80367AF3` against `lbl_80367AF5` but stores the clamped value to `lbl_80367AF0` instead of `lbl_80367AF3`.

## Round 37

Baseline: `round36` (`af2cb11`, 8,555 / 9,251 exact, 1,787,396 / 2,508,828 B matched = 71.24%, 97.94% fuzzy; 371 equiv, 323 draft).

**New equivalents & clean rewrites (14 functions improved, +4 new equivs, 0 regressions):**
- `fn_80143784` (620 B, 95.09% -> 98.10%, `regs`, `src/game/r80143784/fn_80143784.c`): pass `const Iter &` to `fn_80144E34`/`fn_80144EAC`, extract `Erase`/`RemoveUnit`/`AddUnit` inline methods; exact size 155 words, exact stack frame `0x80`, 0 mnemonic diffs.
- `fn_80070798` (280 B, 88.41% -> 97.57%, `sched`, `src/game/r8005F84C/fn_80070798.c`): `s8 n = list->count`, `GetColumn(s32)`, separate `for (s32 i = 0; ...)` loops, inline `fn_8000B908` call; exact size 70 words.
- `fn_801FF190` (320 B, 78.10% -> 95.93%, `sched`, `src/game/r801FC634/fn_801FF190.c`): clean C++ rewrite (twin of `fn_802013C0`), `StringPool_80281F00` (`MESS_PROG_YES/NO/ASK`), removed 5 invented m2c args on `fn_800C42D8` and 1 on `vtbl+0x50`.
- `fn_80017840` (344 B, 59.74% -> 69.15%, `sched`, `src/game/r80016F40/fn_80017840.c`): clean C++ rewrite with `Vec_80017840::operator=` and `MakeVec(x, y, z)` returning by value, removed fake 2nd arg on `fn_8000C0C0(lbl_802841B0)`, exact size 86 words.
- `fn_80142ED0` (1,364 B, 95.17% -> 97.68%, `src/game/r8013CDCC/fn_80142ED0.c`): `Settle(f32 &v)` reading `*v` directly with `(*v -= ...) <= ...` and ternary `end = (dir < 0) ? (rows + 1) : rows`.
- `fn_80146D44` (456 B, 97.06% -> 97.11%, `src/game/r80143784/fn_80146D44.c`): `s32 i; SoundSlot *p;` with uniform `for (p = ..., i = 0; ...)` across all three loops (down to 9/114 words differing).
- `fn_800B4C20` (984 B, 94.08% -> 96.65%, `src/game/r800AE5A8/fn_800B4C20.c`): `SortBytes` takes `u32 n` (no `clrlwi`) with `i = 0; while (i++ < n)` matching `ApplyOrder`, and `cur = pp` before `if (*cur != p)`.
- `fn_801DE0EC` (392 B, 68.32% -> 95.54%, `src/game/r801CCED4/fn_801DE0EC.c`): clean rewrite with `ChapTex_801DE0EC[40]` pointer loop (MWCC auto-unrolls 10x), `StringPool_8027E258` (`"window/chapter2/%s"`), fixed real stack buffer bug (`M2C_UNK sp8` -> `char path[0x40]`), removed fake 2nd arg on `fn_8000BF00`, exact size 98 words.
- `fn_801CF134` (496 B, 76.64% -> 87.88%, `src/game/r801CCED4/fn_801CF044.c`) & `fn_801CD764` (476 B, 74.82% -> 87.83%, `src/game/r801CCED4/fn_801CD764.c`): fixed `DrawHLine(s32, s16, s32, ...)` and `DrawVLine(s16, s32, s32, ...)` signatures matching the rest of `r801CCED4`.
- `fn_801DDE88` (492 B, 71.45% -> 83.56%, `src/game/r801CCED4/fn_801DDE88.c`): clean rewrite with `FindChapTex` pointer loop (auto-unrolls 10x), removed fake arg on `fn_8000A258()`.
- `fn_801CD0D0` (476 B, 77.92% -> 78.44%, `src/game/r801CCED4/fn_801CD0D0.c`) & `fn_801D3860` (492 B, 63.73% -> 71.07%, `src/game/r801CCED4/fn_801D3860.c`): clean C++ rewrites with `Base0`/`Base1`/`Sub` inline init methods, removed 3-6 invented m2c args on `vtbl+0xC` calls.
- `fn_800C19E8` (500 B, 52.10% -> 62.62%, `src/game/r800AE5A8/fn_800C19E8.c`): clean 4-loop 8x8 I4 texture swizzler replacing raw m2c expression tree.

**Logic bugs fixed in drafts:**
- `fn_801DE0EC`: replaced undersized `M2C_UNK sp8` stack variable with `char path[0x40]` for `sprintf(path, "window/chapter2/%s", ...)` and removed invented 2nd arg on `fn_8000BF00`.
- `fn_80017840`, `fn_801FF190`, `fn_801DDE88`, `fn_801CD0D0`, `fn_801D3860`: removed invented m2c arguments on calls (`fn_8000C0C0`, `fn_800C42D8`, `fn_8000A258`, `vtbl+0x50`, `vtbl+0xC`).

## Round 38

Baseline: `main` (`f7dc64d`, 8,555 / 9,251 exact, 1,787,396 / 2,508,828 B matched = 71.24%, 97.96% fuzzy; 375 equiv, 319 draft).

**New equivalents & draft improvements (5 functions improved, +3 new equivs, 0 regressions):**
- `fn_8002C9A0` (432 B, 80.83% -> 95.97%, `sched`, `src/fepor/auto/text_8002C9A0.c`): `s32 x, y` with `y += dy; x += dx;` and `secondY = (s8)y + dy; secondX = (s8)x + dx;`, hoisted `occupancy`/`terrain` after `fn_800227F8`; exact size 108/108 words.
- `fn_800C2EF8` (468 B, 98.03% -> 98.85%, `regs`, `src/fepor/auto/text_800C2E3C.c`): direct zero-stores in `if (flag != 0)`, inline `memset(dst = ..., 0, 0xF)`, and `u8 a = src[0]; u8 b = src[1];` replacing anonymous `struct pair`; exact size 117/117 words.
- `fn_80136320` (164 B, 69.46%, `sched`, `src/fepor/auto/text_80136320.c`): fixed `out`/`in` stack order (`0xc(r1)` / `0x8(r1)`) and removed `#pragma scheduling on`; exact size 41/41 words (`16/41 -> 19/41`).
- `fn_800951D0` (604 B, 77.04% -> 91.28%, `src/fepor/auto/text_800951D0.c`): removed `#pragma optimization_level 2`, extracted `CanEquipSimple_800951D0` and `CanAutoEquip_800951D0` inlines, restored `flags & 0x40ULL` branch, eliminated `_savegpr_27`/`_restgpr_27` (`44/151 -> 74/151`).
- `fn_801E4D54` (312 B, 77.10% -> 90.90%, `src/fepor/auto/text_801E4D54.c`): `#pragma global_optimizer off` matching sibling `fn_801E4E8C`, exact stack slot layout `0x8..0x38(r1)`, eliminated `_savegpr_27`/`_restgpr_27` (`28/78 -> 57/79`).

## Round 39 (large-first vs small-first comparison)

Result: exact 8,555 -> 8,565, matched_code 71.24 % -> 71.41 %, fuzzy 97.97 % -> 97.99 %.
Two agents in parallel, kept apart by file:
- Large first: 4 exact, 3,328 bytes (fn_8015AD7C, fn_80172B74, fn_80260A7C, fn_8006555C).
  The 95-100 % near misses (1-2 words) did not move; the gains came from a "twin search".
- Small first: 6 exact, 924 bytes (fn_801F18D4, fn_8013275C, fn_80058970, fn_801BE854,
  fn_80033080, fn_80108BD0).

New levers:
- Twin search: mask registers/labels/symbols in every function's asm, compare each non-exact
  function against exact functions of similar length (ratio >= 0.85). Many drafts are the same
  recipe as an exact function with other constants/ids/callbacks; copy and parametrise it
  (fn_8015AD7C = fn_8015A2D8 with fill texture 0x55; fn_80172B74 = fn_8017312C;
  fn_80260A7C = fn_80260B30; fn_8006555C = fn_80065484 with reversed comparisons).
- Small static initialisers are chains of inlined constructors, one per class level, each
  storing its own vtable; the base level (vtable lbl_802845E8) stores the name pointer right
  after the vtable, so pass the name down as a ctor argument. Address the object through an
  `extern u8 lbl_X[]` cast (a struct-typed extern goes through small data).
- Pooled .bss for static initialisers: define the unit's statics in REVERSE address order plus
  a dummy function touching them in address order (fn_80033080).
- C++ temporary passed by `const T &` when an argument is built in a stack slot right before a
  call with interleaved loads (fn_80143BC8).
- Permuter-hack drafts (`new_var`, fake `sin(void)`): fix the prototypes first, then put loads in
  source order (fn_80125AE0).

Checks: check_func can disagree with the full build (fn_801CF044 improved in check_func but lost
matching words in report.json; reverted). Always confirm with the full build.
Compromise kept: fn_801BE854 declares fn_80176888 floats-first (same registers as the real
(s32, s32, f32, f32)); no new floats-first prototypes from Round 40 on (Enzo).
Remaining blockers: halfword spills of s16 locals (fn_8015547C, fn_80155F20, fn_801569C4,
fn_8015E848, all 2 words or near); fn_8013F748 "map point" family (member function returning a
point by value); twins not solved: fn_80092ADC/fn_80092C50, fn_80193344/fn_8019477C,
fn_80070084/fn_801F16EC. Twin-search scripts: scratch twins.py / twins2.py (not in tools/ yet).
