# Matching hacks in the game C (for the native port)

The C under `src/game` and `src/fepor` was written to reproduce `main.dol` byte for byte with
MWCC. Where the natural C did not match, the decompilation used devices that change only the
generated code: reordered or padded prototypes, `volatile` accesses, codegen pragmas, dummy
functions that pin data layout, permuter temporaries. This file lists them by kind, says what the
natural C is and whether the device changes semantics.

How the port should treat them:

1. **Codegen-only devices (pragmas, scheduling `volatile`, `new_var` temporaries, dummy pool
   functions, double casts): drop them.** They do not change what the code computes. Exception:
   `#pragma fp_contract` (fused multiply-add) changes float rounding; see the pragma section.
2. **Prototypes: use the definition's prototype everywhere** (one shared header, see the pilot
   `include/game/protos.h` when it exists). On a PC the calling convention no longer forgives a
   floats-first declaration, an extra fake argument or a missing one: the call passes garbage or
   the arguments land in the wrong parameters. Each call through a wrong declaration has to be
   rewritten in the real parameter order; the tables below name the units.
3. **Implicit arguments (values the original leaves in a register): pass them explicitly.**
   The list is in PORT_PREP.md "Implicit arguments left for the port".
4. **Real `volatile` (hardware registers, the GX FIFO, interrupt/callback-shared variables): keep
   the meaning**, i.e. replace with the port's GX/audio/card layer or with atomics.
5. Original-game bugs are listed separately in `docs/ORIGINAL_BUGS.md`.

Counting rules: a function is counted once, in the file that defines it for the port (the file
`build/c_coverage.json` names for non-exact functions, else `src/game/r*/fn_X.c`, else
`text_X.c`, else the smallest file defining it). Merged fepor units (`text_8017AACC.c`,
`text_80180E2C.c`, `text_800DFAE0.c`, ...) hold second copies; those are not counted. Declaration
counts are per unit (file) and do include the merged units. Wip files are not counted.
Generated with grep/regex scripts (scratch `r40/docs/*.py`); expect a few false positives.

## Summary

| kind | count | changes semantics? |
|---|---|---|
| Prototype with reordered parameters (floats-first etc.) | 23 callees, ~330 declarations | no on PPC (same registers); yes on any other ABI |
| Prototype with conflicting parameter types | 4 callees | see table |
| Declaration with more parameters than the definition | 162 callees, 2,236 declarations (8 are hidden struct-return pointers) | fake args: no (value ignored), but must go for a port |
| Declaration with fewer parameters than the definition | 471 callees, 3,606 declarations | only where a call uses it: 185 call sites in 142 functions (section 4a; 99 fixed in round 40); the rest are unused copies |
| Unprototyped `f()` declaration of a function with parameters | 283 callees, 903 declarations | as above |
| `volatile` in function bodies, not hardware | ~80 functions (see list) | no (forces load/store order) |
| `volatile` on a prototype's return type | 4 callees (`fn_8002011C`, `fn_80134988`, `fn_80164E78`, `fn_8014EFB8`), ~300 declarations | no |
| Dummy functions pinning data layout (`StringPool_*`, `StaticPool_*`, `BssOrder_*`) | 22 names, 49 definitions | no (never called) |
| `#pragma` codegen switches | ~580,000 lines in 2,700 files (counts below) | no, except `fp_contract` |
| Permuter temporaries `new_var*` | 42 functions | no |
| Branchless sign idioms written out (`(-x & ~x) >> 31`, `x & ~(x >> 31)`) | 10 functions / inlines | no (`x > 0`, `max(x, 0)`) |
| `x - x` style zero tricks | 5 functions | no |
| Double casts `(T1)(T2)x` | 280 functions (634 sites) | usually no; check each (narrowing) |

## 1. Prototypes with reordered parameters

On PowerPC, integer and float arguments use separate register files (r3.., f1..), so
`(f32, f32, s32, s32)` and `(s32, s32, f32, f32)` are the same call. Some declarations put the
floats first because the real order changed MWCC's scheduling at the call site (PORT_PREP.md:
`fn_8016E1B4` / `fn_8007CD08`; MATCHING.md round 39: `fn_801BE854` / `fn_80176888`; no new
floats-first prototypes from round 40 on). In a few cases the definition itself is the odd one
(`fn_80071410`, `fn_80071740`, `fn_8012F154` are defined floats-first while 28-74 callers
declare the integers first); for the port pick one order (the definition's, unless the callers'
names show it is wrong) and rewrite every call.

Natural C: one prototype; at every call through the reordered declaration, reorder the
arguments to match. Semantics on PPC: unchanged. On a PC: wrong arguments.

| callee | definition (file) | declared as | units | example units |
|---|---|---|---|---|
| `fn_8000E7FC` | `(f32 f0, f32 ypos, f32 zpos, f32 f3, f32 f4, s16 w, s16 h, s32 alpha, TextColor c0, TextColor c1, u8 *str)` (`fepor/auto/text_8000E7FC.c`, draft) | `(int a0, int a1, int a2, int a3, int a4, int a5, float f0, float f1, float f2, float f3, float f4)` | 8 | text_8000D598.c, text_8000D910.c, text_8000E0E4.c |
| `fn_80010B78` | `(u8 *str, s32 idx, f32 scale)` (`fepor/auto/text_80010770.c`, exact) | `(void *, f32, s32)` | 1 | text_80120FE8.c |
| `fn_80023068` | `(void *arg0, f32 x, f32 y)` (`fepor/auto/map_sample_height.c`, equiv) | `(f32, f32, void *)` | 1 | fn_8014CBD8.c |
| `fn_8005956C` | `(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0)` (`fepor/auto/text_8005956C.c`, exact) | `(f32,s32,s32,s32,s32,u8,void *,s32)`; `(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, u8, M2C_UNK *, s32)` | 2 | text_8004DC54.c, text_8004DE78.c |
| `fn_80059EB8` | `(s32 arg0, s32 arg1, f32 farg0, f32 farg1)` (`fepor/auto/text_80059A4C.c`, exact) | `(f32, f32, s32, s32)`; `(f32, s32, f32, s32)` | 2 | text_8012F5CC.c, text_8018B6DC.c |
| `fn_8005A028` | `(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3)` (`fepor/auto/text_80059F64.c`, exact) | `(f32, f32, f32, f32, s32)` | 1 | fn_800AE5A8.c |
| `fn_80071410` | `(f32 x, f32 y, s32 a, u8 *u)` (`game/r8005F84C/fn_80071410.c`, exact) | `(void *, void *, f32, f32)`; `(s32 unused, void *arg1, f32 f1, f32 f2)` | 74 | text_8006FC50.c, text_800701FC.c, text_800703DC.c |
| `fn_8007149C` | `(void *self, u8 *list, u8 *data, u8 mode, f32 x, f32 y)` (`fepor/auto/text_8007149C.c`, exact) | `(void *, void *, f32, f32, s32, s32)`; `(void *, void *, f32, f32, void *, s32)` | 61 | text_800708F8.c, text_80070C98.c, text_80074370.c |
| `fn_80071740` | `(f32 x, f32 y, Obj *o, void *b)` (`game/r8005F84C/fn_80071740.cpp`, exact) | `(void *, f32, f32, s32)`; `(void *arg0, s32 arg1, f32 x, f32 y)` | 74 | text_8006FC50.c, text_800701FC.c, text_800703DC.c |
| `fn_8007CCE8` | `(s32 arg0, f32 farg0, f32 farg1)` (`fepor/auto/text_8007CAC4.c`, exact) | `(f32,f32,s32)` | 2 | text_80137024.c, text_8013795C.c |
| `fn_8007CD08` | `(void *text, s32 align, f32 x, f32 y, f32 width)` (`fepor/auto/text_8007CD08.c`, exact) | `(void *, f32, f32, f32, s32)` | 1 | text_8016E1B4.c |
| `fn_8007D044` | `(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h)` (`fepor/auto/text_8007CF98.c`, exact) | `(f32, f32, f32, f32, s32, u8)` | 2 | text_80090480.c, text_80090C50.c |
| `fn_800E4BE0` | `(void *arg0, s32 arg1, s32 arg2, f32 farg0)` (`fepor/auto/text_800E4BE0.c`, exact) | `(Obj *, s32, f32, s32)` | 1 | fn_80114AF0.c |
| `fn_800E574C` | `(u8 *self, char *name, u8 loop, u8 adjust, u8 blend, s32 duration, f32 speed)` (`fepor/auto/text_800E574C.c`, exact) | `(Owner *, const char *, f32, s32, s32, u8, s32)`; `(void *, void *, f32, s32, s32, s32, s32)` | 2 | fn_80113298.cpp, text_801CAF94.c |
| `fn_800E7C94` | `(void *arg0, void *arg1, s32 arg2, f32 arg3)` (`fepor/auto/text_800DFAE0.c`, exact) | `(void *, void *, f32, s32)` | 3 | text_8016614C.c, text_8017AACC.c, text_80180E2C.c |
| `fn_80123034` | `(void *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1)` (`fepor/auto/text_80122F04.c`, equiv) | `(void *, void *, f32, f32, s32)` | 2 | text_80196704.c, text_80198CA4.c |
| `fn_8012F154` | `(f32 x, f32 y, void *arg0, void *arg1, s32 arg2, s32 arg3)` (`fepor/auto/text_8012EF5C.c`, exact) | `(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y)` | 28 | text_8012C3D0.c, text_8012CA6C.c, text_8012CC0C.c |
| `fn_80130D34` | `(Drawer_80130D34 *self, void *arg1, s32 arg2, f32 x, f32 y, s32 arg3)` (`fepor/auto/text_80130D34.c`, exact) | `(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y)` | 28 | text_8012C3D0.c, text_8012CA6C.c, text_8012CC0C.c |
| `fn_80147578` | `(s32 a, s32 b, f32 x, f32 y, f32 z)` (`game/r80143784/fn_80147578.c`, exact) | `(const char *, f32, f32, f32, s32)`; `(void *, f32, f32, f32, s32)` | 4 | fn_80113F88.cpp, fn_80114840.cpp, fn_80114AF0.c |
| `fn_801547E4` | `(s16 x, s16 y, s32 width, s32 height, s32 gaugeMax, s32 alpha, s32 flags, f32 gaugeVal)` (`fepor/auto/text_80151D50.c`, exact) | `(s16, s16, s16, s16, f32, s32, s32, s32)` | 2 | text_8017AACC.c, text_80180E2C.c |
| `fn_80167190` | `(void *arg0, void *arg1, f32 farg0, f32 farg1)` (`fepor/auto/text_80166DD0.c`, exact) | `(void *, f32, f32, void *)` | 1 | text_8007DAC4.c |
| `fn_8016758C` | `(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)` (`fepor/auto/text_8016746C.c`, exact) | `(void *, void *, f32, f32, s32)` | 4 | text_80176888.c, text_8017AACC.c, text_80180E2C.c |
| `fn_80176888` | `(s32 arg0, s32 arg1, f32 farg0, f32 farg1)` (`fepor/auto/text_80176888.c`, exact) | `(f32, f32, s32, s32)`; `(f32, f32, void *, void *)` | 5 | text_8016B060.c, text_8016B348.c, text_8017AACC.c |

## 2. Conflicting parameter types

| callee | definition | declarations | note |
|---|---|---|---|
| `fn_8019F2D0` | `s32 (s32 x, s32 y)` (`text_8019F2D0.c`) | `(s32 x, long long y)` in 31 units (`text_80183C6C.c` ...) | A `long long` second parameter goes to r5:r6, the definition reads r4. Either the declaration is a register-forcing device or the definition is wrong; check the callers' asm before porting. |
| `fn_80059F64` | `f32 (f32, f32, f32, f32)` | `(u8, f32, f32, f32)` in `text_8017AACC.c`, `text_80180E2C.c` (merged copies) | Callers pass an extra integer (ignored). Drop it. |
| `fn_8004BDA8` | `f32 (void *, f32, f32)` | `(f32, f32, f32)` in `text_80198CA4.c` (merged copy) | The copy does not pass the pointer: implicit argument in that copy. |
| `fn_80261344` | `asm f64 (register f32 x)` | `f32 x` | Same; the scanner flags only the `register` keyword (false positive). |

## 3. Declarations with more parameters than the definition

Mostly fake arguments that force a value into a register at the call site (PORT_PREP.md: "~210
caller declarations give `fn_800506E0` a fake third parameter"), plus three legitimate shapes the
port must still convert:

- **Struct returned by value**: the definition returns a struct (`Pt`, `Iter`, `Sz`,
  `DirectionVector`), callers declare an out-pointer first parameter (MWCC passes the result
  address in r3). Natural C: `Pt p = fn_8013FC28(a, b);`. Same semantics.
- **Empty functor objects** (`SortCompare comp`, STL allocators) that callers pass and the
  definition omits. Natural C: drop the argument (or make the definition a template).
- **Unused real parameters** that the original callers set (`unusedN` in PORT_PREP.md): harmless,
  can be dropped together with the argument.

Top 30 by number of declaring units (162 callees in all):

| callee | definition | most common declaration | units | note |
|---|---|---|---|---|
| `fn_800E4E7C` | `struct DirectionVector (void *arg1, void *arg2)` | `(f32 *arg0, void *arg1, void *arg2)` | 225 | struct return (hidden r3 pointer) |
| `fn_800506E0` | `char * (void *arg0, s32 arg1)` | `(s32, s32, void*)` | 222 |  |
| `fn_80036A24` | `s32 (u8 *arg0)` | `(s32, s16)` | 195 |  |
| `fn_800E49D0` | `u8 (void)` | `(void *)` | 166 |  |
| `fn_800E0F2C` | `void (s32 *begin, s32 *end)` | `(s32 *, s32 *, SortCompare)` | 82 |  |
| `fn_800CA728` | `void (String *str, char *begin, char *end)` | `(void *, char *, char *, void *, void *)` | 82 |  |
| `fn_800E0C44` | `void (s32 *begin, s32 *end, PairAB *first, PairAB *last, s32 *out)` | `(s32 *begin, s32 *end, SortIterator &first, SortIterator last, s32 *out, SortCompare comp)` | 81 |  |
| `fn_800C45B8` | `s32 (s32 arg0)` | `(s32, void *, s32)` | 79 |  |
| `fn_8013FC28` | `Pt (const Pt &a, const Pt &b)` | `(s32 *, s32 *, s16 *)` | 61 | struct return (hidden r3 pointer) |
| `fn_8000CAA0` | `void * (u32 *code, s32 parent)` | `(void *, s32, void *)` | 54 |  |
| `fn_800C08AC` | `void (s32 a, s32 b)` | `(void *, s32, void *)` | 52 |  |
| `fn_800C50FC` | `s32 (void *arg0, s32 arg1)` | `(void *, s32, void *)` | 51 |  |
| `fn_80009C20` | `void (f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7)` | `(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8)` | 49 |  |
| `fn_80142018` | `Sz (const R *r)` | `(Vec2s *out, s16 *arg0)` | 35 | struct return (hidden r3 pointer) |
| `fn_8013FC68` | `Iter (List *l, Iter pos)` | `(ListIter *ret, List *list, ListIter *it)` | 35 | struct return (hidden r3 pointer) |
| `fn_80144E34` | `Iter (List *l, Iter pos)` | `(ListIter *ret, List *list, ListIter *it)` | 25 | struct return (hidden r3 pointer) |
| `fn_800D6878` | `void (void *arg0, u8 *arg1)` | `(void *, void *, void *)` | 24 |  |
| `fn_800B36D8` | `s32 (s32 arg0)` | `(void *arg0, void *arg1)` | 24 |  |
| `fn_8017A4CC` | `void (u8 **arg0, unsigned long long arg1)` | `(void *, s32, s32)` | 20 |  |
| `fn_800072B0` | `void (const u8 *a, const u8 *b, const u8 *c, const u8 *d)` | `(s32 *, s32 *, s32 *, s32 *, s32, s32, s32)` | 18 |  |
| `fn_800C91EC` | `void * (void *arg0, void *arg1)` | `(void *,void *,void *)` | 16 |  |
| `fn_801134EC` | `String (Owner *o, const String &name)` | `(void *, void *, void *)` | 15 | struct return (hidden r3 pointer) |
| `fn_80151D50` | `void * (void *arg0, s32 arg1, s32 arg2, void *arg3, f32 *arg4, f32 *arg5)` | `(Effect *, Mgr *, const String &, const String &, Vec, Vec, s32)` | 14 |  |
| `fn_800C4604` | `s32 (s32 arg0, s32 arg1)` | `(s32, s32, char *, s32)` | 13 |  |
| `fn_8000CAF0` | `void * (u32 *code, s32 parent)` | `(s32 *, s32, s16 *, s16 *, s32 *, s32 *)` | 12 |  |
| `fn_800E8154` | `void (void *arg0)` | `(void *, String *)` | 10 |  |
| `fn_80013864` | `void (void)` | `(void *)` | 10 |  |
| `fn_801FFD74` | `s32 (void)` | `(void *, void *)` | 8 |  |
| `fn_801FFD6C` | `s32 (void)` | `(void *)` | 8 |  |
| `fn_8014C798` | `void (void)` | `(void *)` | 8 |  |

### 3a. Classification and round-40 cleanup

Classification of the 162 callees against the callee's asm (`tools/implicit_args.py --json`
arity):

| class | callees | port |
|---|---|---|
| hidden struct-return pointer (definition returns a struct by value) | 7: `fn_800E4E7C`, `fn_8013FC28`, `fn_80142018`, `fn_8013FC68`, `fn_80144E34`, `fn_801134EC`, `fn_801165B4` | call by value, `T r = f(a, b)` |
| definition too short (the asm reads more than the definition declares) | 2: `fn_8017A4CC` (u64 in r5:r6, see PORT_PREP), `fn_80181D88` | fix the definition |
| variadic (declaration spells out an argument of `...`) | 2: `fn_8001019C`, `fn_801FFD00` | none |
| extra parameters the callee never reads | 151 | drop the argument |

For the 151, the original asm around each `bl` (1,200 call sites, merged copies included) shows
the extra register written in the caller before the call at 924 sites, not written at 60, mixed
at 26 (190 sites are in inline helpers without their own asm). "Written" does not prove the
original source passed it: the fake-argument device exists exactly to make MWCC put a value
that the original computed anyway into that register. The test used instead is the object:

**Round 40 batch 4 removed the extra arguments (and the extra declaration parameters) of 54
callees in 148 files (223 file/callee pairs) where the object stayed identical** (dtk
disassembly with relocations, against HEAD, plus `regcheck.sh`; declarations that became
empty were written `(void)`). There the argument was pure decoration. Examples:
`fn_800C4604(drive, size, name + off, size)` -> `fn_800C4604(drive, size)`,
`fn_80040844(lbl_80330708)` -> `fn_80040844()`, `fn_800506E0`'s third argument in 6 units.

Left as they are:
- 210 file/callee pairs where removing the argument changes the object (register forcing; 89
  callees, most often `fn_800C45B8` 21 units, `fn_800E0F2C` 16, `fn_800C91EC` 11,
  `fn_80151D50` 9, `fn_80013864` 9, `fn_800C4604` 8, `fn_800067BC` 7, `fn_80059F64` 7).
  For the port: drop the argument (the callee does not read it).
- The three largest merged units (`text_8017AACC.c` partly, `text_80180E2C.c`,
  `text_80198CA4.c`: about 55 pairs) were not attempted (compile time), and files the other agent
  was editing were skipped.
- Declarations with extra parameters in units that never call the function (most of the ~210
  `fn_800506E0` declarations): no code depends on them; a shared header removes them.

## 4. Declarations with fewer parameters, and unprototyped declarations

471 callees have a declaration with fewer parameters than the definition (3,606 declarations) and
283 have a bare `f()` declaration (903). Most are copies of a unit's declaration block that no
call in the unit uses (the fepor units repeat large declaration blocks); a call through such a
declaration is an implicit argument (the value is whatever the register holds). The
2026-11-28 sweep (PORT_PREP.md) fixed the used ones down to the few listed there. For the port the
shared header removes the whole class: a call with too few arguments stops compiling.

### 4a. Calls that leave arguments in registers (implicit arguments in exact code)

Round 40 checked every call in the defining file of each function against the callee's
definition, and kept the calls that pass fewer arguments than the callee's asm reads
(`tools/implicit_args.py --json`, CFG dataflow). Result: **185 call sites in 142 functions
(177 in exact code), calling 98 callees.** These compile to the original bytes because the value
the callee needs is still in r3.. at the call: usually the caller's own parameter (e.g.
`fn_80117F1C(s8 *arg0) { fn_8013FEC0(); ... }` passes `arg0`, checked in the asm: `mr r31, r3`
and no write to r3 before `bl fn_8013FEC0`), or the previous call's result
(`fn_8014C6B8`: `fn_80040854(fn_80040844())`; `Save_FindWritableHeaderIn`: the CRC table
initialiser `fn_800EC1F8()` gets the buffer `MemAlloc` just returned).
PORT_PREP.md's sweep ("CALL 378 -> 1") only caught `f()` calls through unprototyped declarations;
these go through `(void)` or short prototypes and were missed.

For the port each site needs the right value: `tools/ia_show.py CALLEE --calls` shows the
caller's asm before every `bl`, and `tools/ia_chain.py` folds the "previous call's result"
case. Many are an inline helper repeated per unit (`Save_FindWritableHeaderIn` appears in 33
units), so the real number of places to fix in a shared-source port is lower. Changing them in
the matching source moves registers in most cases (PORT_PREP.md: fn_8016CD1C), which is why they
are still there.

| callee | asm reads (int, float) | args passed | call sites | callers (file:line) |
|---|---|---|---|---|
| `fn_800EC1F8` | 1, 0 | 0 | 38 | `Save_CheckSlotCrc` (text_801E3400.c:15), `Save_FindWritableHeaderIn` (text_801CCF88.c:1553), `Save_FindWritableHeaderIn` (text_801CD318.c:1554), `Save_FindWritableHeaderIn` (text_801CDC54.c:1542), ... (+34) |
| `fn_8013FEC0` | 1, 0 | 0 | 7 | `fn_80117F1C` (fn_80117F1C.c:7), `fn_80118388` (fn_80118388.c:8), `fn_80118404` (fn_80118404.c:11), `fn_80118470` (fn_80118404.c:22), ... (+3) |
| `fn_80091A1C` | 1, 0 | 0 | 6 | `fn_80078EFC` (text_80078B6C.c:870), `fn_800AA4F8` (text_800AA134.c:371), `fn_800AA4F8` (text_800AA134.c:376), `fn_801832F8` (text_801832F8.c:796), ... (+2) |
| `fn_801403F0` | 1, 0 | 0 | 6 | `fn_80169714` (text_80169414.c:550), `fn_8016978C` (text_80169414.c:573), `fn_80169804` (text_80169414.c:595), `fn_801BE6A8` (text_801BE6A8.c:657), ... (+2) |
| `fn_8000C60C` | 1, 0 | 0 | 5 | `fn_800A3138` (text_800A30D8.c:717), `fn_8011AC44` (fn_8011AC44.c:9), `fn_80120F0C` (text_80120F0C.c:62), `fn_80120F94` (text_80120F94.c:60), ... (+1) |
| `fn_8001D580` | 1, 0 | 0 | 5 | `fn_801A6FB4` (text_801A6C18.c:319), `fn_801A6FB4` (text_801A6C18.c:333), `fn_801A7218` (text_801A6C18.c:395), `fn_801A7528` (text_801A6C18.c:462), ... (+1) |
| `fn_8013FED0` | 1, 0 | 0 | 5 | `fn_8011843C` (fn_80118404.c:17), `fn_801184A8` (fn_80118404.c:28), `fn_801EAC4C` (text_801EAA2C.c:185), `fn_801EAFEC` (text_801EAE68.c:171), ... (+1) |
| `fn_800D7254` | 4, 0 | 0 | 4 | `fn_800D6FF0` (text_800D6FA4.c:1115), `fn_80108718` (text_8010866C.c:286), `fn_801089A8` (text_8010866C.c:401), `fn_80151330` (text_801512D8.c:120) |
| `fn_800E2CF4` | 3, 0 | 0/1/2 | 4 | `fn_800E2884` (text_800E2884.c:1729), `fn_800E4688` (text_800E4688.c:2142), `fn_801236CC` (text_80123634.c:400), `fn_80198288` (text_80196AD0.c:1816) |
| `fn_800F8328` | 4, 0 | 2 | 4 | `fn_800F6B10` (text_800F5B14.c:2914), `fn_800F6B10` (text_800F5B14.c:3019), `fn_800F6F94` (text_800F5B14.c:3062), `fn_800F6F94` (text_800F5B14.c:3131) |
| `fn_80040854` | 1, 0 | 0 | 3 | `fn_8014C6B8` (fn_8014C6B8.c:14), `fn_8014C718` (fn_8014C6B8.c:31), `fn_8014C774` (fn_8014C6B8.c:40) |
| `fn_800DF7A0` | 3, 0 | 0/1/2 | 3 | `fn_800E2CF4` (text_800E2CF4.c:1986), `fn_800E3838` (text_800E81A0.c:15004), `fn_801CB41C` (text_801CB41C.c:1276) |
| `fn_8000A3F8` | 1, 0 | 0 | 2 | `fn_80169580` (text_80169414.c:476), `fn_80169604` (text_80169414.c:497) |
| `fn_8000A408` | 1, 0 | 0 | 2 | `fn_80169514` (text_80169414.c:458), `fn_80169644` (text_80169414.c:514) |
| `fn_8000C5B8` | 1, 0 | 0 | 2 | `fn_801698EC` (text_80169414.c:643), `fn_80169FC0` (text_80169AF0.c:667) |
| `fn_80037E88` | 2, 0 | 0 | 2 | `fn_801A9CB8` (text_801A949C.c:369), `fn_801A9CF4` (text_801A949C.c:376) |
| `fn_80040DA4` | 1, 0 | 0 | 2 | `fn_801A01D8` (text_801A0100.c:1634), `fn_801A0258` (text_801A0100.c:1674) |
| `fn_800536B0` | 1, 3 | 3 | 2 | `fn_8012AC88` (text_8012AC88.c:209), `fn_8019A820` (text_8019A7E8.c:1325) |
| `fn_80053AE8` | 2, 0 | 1 | 2 | `fn_800271C8` (text_80027038.c:630), `fn_800271C8` (text_80027038.c:703) |
| `fn_800BE968` | 3, 0 | 1 | 2 | `fn_80102F18` (text_80102DFC.c:3253), `fn_80102F8C` (text_80102DFC.c:3270) |
| `fn_800DBBE4` | 3, 0 | 1 | 2 | `fn_800E6058` (text_800E6058.c:2311), `fn_800E9464` (text_800E9464.c:2612) |
| `fn_8000C6AC` | 1, 0 | 0 | 1 | `fn_8000C60C` (text_8000BF00.c:607) |
| `fn_80011EDC` | 1, 0 | 0 | 1 | `fn_800138BC` (text_80013864.c:59) |
| `fn_800177E0` | 1, 0 | 0 | 1 | `fn_8019FE2C` (text_8019FE2C.c:1575) |
| `fn_8001C4FC` | 2, 0 | 1 | 1 | `fn_80133FBC` (text_80133FBC.c:372) |
| `fn_8001D2C8` | 1, 0 | 0 | 1 | `fn_8016CD1C` (text_8016C3C8.c:1298) |
| `fn_80023068` | 1, 2 | 1 | 1 | `fn_8014CAD4` (fn_8014CAD4.c:9) |
| `fn_80023430` | 1, 2 | 1 | 1 | `fn_80050C50` (text_800508C4.c:1028) |
| `fn_80029E4C` | 1, 0 | 0 | 1 | `fn_800769EC` (text_8007633C.c:580) |
| `fn_8002B2E8` | 1, 0 | 0 | 1 | `fn_80077994` (text_800777D4.c:603) |
| `fn_8002B758` | 1, 0 | 0 | 1 | `fn_80077CEC` (text_800777D4.c:761) |
| `fn_8002B89C` | 1, 0 | 0 | 1 | `fn_80077E60` (text_800777D4.c:819) |
| `fn_8003712C` | 1, 0 | 0 | 1 | `fn_8003708C` (text_80036DE0.c:431) |
| `fn_80037AB8` | 1, 0 | 0 | 1 | `fn_800A1D00` (text_800A1710.c:778) |
| `fn_8003DFB8` | 1, 0 | 0 | 1 | `fn_800BA8F8` (fn_800BA8F8.c:20) |
| `fn_8004084C` | 1, 0 | 0 | 1 | `fn_800D38BC` (text_800D38BC.c:1110) |
| `fn_80042558` | 1, 0 | 0 | 1 | `fn_8014C798` (fn_8014C6B8.c:46) |
| `fn_80045B9C` | 1, 0 | 0 | 1 | `fn_801A0208` (text_801A0100.c:1657) |
| `fn_800472D4` | 1, 0 | 0 | 1 | `fn_80165B1C` (text_801658DC.c:386) |
| `fn_80049D08` | 1, 0 | 0 | 1 | `fn_800A17A8` (text_800A1710.c:545) |
| `fn_80049D30` | 1, 0 | 0 | 1 | `fn_800A18A4` (text_800A1710.c:581) |
| `fn_8006F020` | 4, 0 | 0 | 1 | `fn_800B8D54` (fn_800B8A28.c:107) |
| `fn_8006F09C` | 3, 0 | 0 | 1 | `fn_800B8DE4` (fn_800B8A28.c:122) |
| `fn_8006F10C` | 2, 0 | 0 | 1 | `fn_800B8E5C` (fn_800B8A28.c:134) |
| `fn_80070EE0` | 3, 0 | 0 | 1 | `fn_800765BC` (text_8007633C.c:418) |
| `fn_8007F410` | 1, 0 | 0 | 1 | `fn_8007F7F8` (text_8007F7F8.c:52) |
| `fn_80081830` | 1, 0 | 0 | 1 | `fn_80081CB0` (text_80081CB0.c:51) |
| `fn_800927EC` | 2, 0 | 1 | 1 | `fn_801A895C` (text_801A859C.c:103) |
| `fn_8009339C` | 2, 0 | 1 | 1 | `fn_800F5504` (text_800F4E3C.c:2848) |
| `fn_800951D0` | 2, 0 | 1 | 1 | `fn_800F5504` (text_800F4E3C.c:2915) |
| `fn_800956A0` | 1, 0 | 0 | 1 | `fn_80098BAC` (text_80098BAC.c:51) |
| `fn_8009A61C` | 1, 0 | 0 | 1 | `fn_800A84C8` (text_800A83C8.c:291) |
| `fn_800A7EC4` | 1, 0 | 0 | 1 | `fn_801AA14C` (text_801AA120.c:129) |
| `fn_800AA4F8` | 1, 0 | 0 | 1 | `fn_8002887C` (text_8002887C.c:54) |
| `fn_800DA748` | 1, 0 | 0 | 1 | `fn_80108970` (text_8010866C.c:370) |
| `fn_800DAA38` | 1, 0 | 0 | 1 | `fn_80108694` (text_8010866C.c:244) |
| `fn_800DB7A4` | 2, 2 | 2 | 1 | `fn_80116F84` (fn_80116F84.cpp:6) |
| `fn_800E4688` | 3, 0 | 2 | 1 | `fn_8011D118` (fn_8011D118.cpp:30) |
| `fn_800E5B68` | 1, 0 | 0 | 1 | `fn_80199484` (text_801993E0.c:1130) |
| `fn_800E6058` | 3, 0 | 1 | 1 | `fn_80199590` (text_80199590.c:1185) |
| `fn_800EE124` | 1, 0 | 0 | 1 | `fn_800EE490` (text_800EE490.c:2501) |
| `fn_800F0A3C` | 1, 0 | 0 | 1 | `fn_80073CA4` (text_800739A8.c:206) |
| `fn_8010FA2C` | 1, 0 | 0 | 1 | `fn_80076398` (text_8007633C.c:353) |
| `fn_8011AC78` | 1, 0 | 0 | 1 | `fn_80126D0C` (text_80126C44.c:482) |
| `fn_80123988` | 1, 0 | 0 | 1 | `fn_80123BA8` (text_80123BA8.c:311) |
| `fn_8013FE0C` | 1, 0 | 0 | 1 | `fn_801D3810` (fn_801D37CC.c:20) |
| `fn_801400F4` | 2, 0 | 1 | 1 | `fn_801C0FDC` (text_801C0FDC.c:727) |
| `fn_8014E864` | 1, 0 | 0 | 1 | `fn_8014E7F8` (text_8014E7F8.c:49) |
| `fn_801517C0` | 1, 0 | 0 | 1 | `fn_800CD590` (text_800CD53C.c:916) |
| `fn_801517C8` | 1, 0 | 0 | 1 | `fn_800CD5E4` (text_800CD53C.c:933) |
| `fn_801519C0` | 1, 0 | 0 | 1 | `fn_800CD53C` (text_800CD53C.c:900) |
| `fn_8015C674` | 6, 0 | 0 | 1 | `fn_80154A74` (text_80151D50.c:1288) |
| `fn_8015D240` | 6, 0 | 0 | 1 | `fn_80154C04` (text_80154C04.c:250) |
| `fn_8016915C` | 5, 0 | 1 | 1 | `fn_80181D88` (text_80181CA4.c:787) |
| `fn_80169804` | 1, 0 | 0 | 1 | `fn_80126CB4` (text_80126C44.c:469) |
| `fn_8016A6A4` | 1, 0 | 0 | 1 | `fn_80168E90` (text_80168D3C.c:434) |
| `fn_8016B6D4` | 1, 0 | 0 | 1 | `fn_800B8198` (fn_800B8108.c:32) |
| `fn_8018DCC0` | 1, 0 | 0 | 1 | `fn_800A0260` (text_800A022C.c:99) |
| `fn_801986E0` | 1, 0 | 0 | 1 | `fn_801994B8` (text_801993E0.c:1137) |
| `fn_80198CA4` | 1, 0 | 0 | 1 | `fn_80199484` (text_801993E0.c:1127) |
| `fn_80199240` | 1, 0 | 0 | 1 | `fn_800CE214` (text_800CE214.c:1041) |
| `fn_8019A7E8` | 1, 0 | 0 | 1 | `fn_80098A9C` (text_800981D0.c:394) |
| `fn_801B61CC` | 1, 0 | 0 | 1 | `fn_80098BD8` (text_80098BAC.c:58) |
| `fn_801C7FC0` | 1, 0 | 0 | 1 | `fn_801C7F80` (text_801C7F60.c:1009) |
| `fn_801C7FE8` | 1, 0 | 0 | 1 | `fn_801C7FC0` (text_801C7F60.c:1017) |
| `fn_801CB280` | 2, 0 | 1 | 1 | `fn_801CA1DC` (text_801C9EE0.c:1191) |
| `fn_801CFCB4` | 1, 0 | 0 | 1 | `fn_800B90C4` (fn_800B8F98.c:48) |
| `fn_801CFDD4` | 1, 0 | 0 | 1 | `fn_800B9368` (fn_800B9368.c:16) |
| `fn_801CFEF4` | 2, 0 | 1 | 1 | `fn_801CFEA4` (fn_801CFEA4.c:4) |
| `fn_801D0200` | 1, 0 | 0 | 1 | `fn_800B9548` (fn_800B9548.c:16) |
| `fn_801DC588` | 1, 0 | 0 | 1 | `fn_801DDAC8` (fn_801DDAC8.c:36) |
| `fn_801E4D54` | 1, 0 | 0 | 1 | `fn_801E4CF8` (text_801E4C48.c:71) |
| `fn_801E4E8C` | 1, 0 | 0 | 1 | `fn_801E4CF8` (text_801E4C48.c:68) |
| `fn_801E4FB8` | 1, 0 | 0 | 1 | `fn_801E4CF8` (text_801E4C48.c:65) |
| `fn_801EB98C` | 1, 0 | 0 | 1 | `fn_801EAF34` (text_801EAE68.c:149) |
| `fn_8024B420` | 1, 0 | 0 | 1 | `fn_80245518` (text_8024534C.c:729) |
| `fn_80257998` | 1, 0 | 0 | 1 | `fn_80257C04` (text_80257C04.c:619) |
| `fn_802649AC` | 1, 0 | 0 | 1 | `fn_80264B7C` (text_80264B7C.c:1142) |

**Round 40 batch 3: 99 of these sites in 92 functions (62 files) now pass the value explicitly**,
with the callee's declaration in that file given its real parameter list. Each change was kept
only if the object's disassembly (dtk, relocations included) stayed identical and
`regcheck.sh` reported no status change. Before keeping a file, a dummy argument at the sites
had to change the object (proof the call is compiled; see the dead copies below). The value
passed is one of: the caller's own parameter in the same position (57 sites), the previous
statement's result folded into the call, `f(g(..))` (23), or the variable the previous
statement assigned (19). Examples: `fn_80117F1C` -> `fn_8013FEC0(arg0)`,
`fn_8000C60C` -> `fn_8000C6AC(arg0)`, `fn_801DFBE4` -> `fn_800EC1F8(crcTable)`,
`fn_8014C6B8` -> `fn_80040854(fn_80040844())`.

Dead copies: `Save_FindWritableHeaderIn` (33 merged units) and `Save_CheckSlotCrc`
(`text_801E3400.c`) are static inlines that no function in their unit calls, so their bytes
cannot confirm anything. They were made consistent with the live `fn_801DFBE4`
(`fn_800EC1F8((u32 *)buf)` after `buf = MemAlloc(0x400, ...)`).

Left as they are (55 sites), by reason:

- **prototype does not compile against the call sites (types)** (12 sites): `fn_800138BC` -> `fn_80011EDC` (text_80013864.c), `fn_80078EFC` -> `fn_80091A1C` (text_80078B6C.c), `fn_800CD53C` -> `fn_801519C0` (text_800CD53C.c), `fn_800CD590` -> `fn_801517C0` (text_800CD53C.c), `fn_800E6058` -> `fn_800DBBE4` (text_800E6058.c), `fn_800E9464` -> `fn_800DBBE4` (text_800E9464.c), `fn_80116F84` -> `fn_800DB7A4` (fn_80116F84.cpp), `fn_8012AC88` -> `fn_800536B0` (text_8012AC88.c), `fn_80198288` -> `fn_800E2CF4` (text_80196AD0.c), `fn_8019A820` -> `fn_800536B0` (text_8019A7E8.c), `fn_801CA1DC` -> `fn_801CB280` (text_801C9EE0.c), `fn_80257C04` -> `fn_80257998` (text_80257C04.c)
- **every candidate changes the object** (25 sites): `fn_800271C8` -> `fn_80053AE8` (text_80027038.c), `fn_80073CA4` -> `fn_800F0A3C` (text_800739A8.c), `fn_800B90C4` -> `fn_801CFCB4` (fn_800B8F98.c), `fn_800B9368` -> `fn_801CFDD4` (fn_800B9368.c), `fn_800B9548` -> `fn_801D0200` (fn_800B9548.c), `fn_800BA8F8` -> `fn_8003DFB8` (fn_800BA8F8.c), `fn_800CD5E4` -> `fn_801517C8` (text_800CD53C.c), `fn_800F5504` -> `fn_8009339C` (text_800F4E3C.c), `fn_800F5504` -> `fn_800951D0` (text_800F4E3C.c), `fn_800F6B10` -> `fn_800F8328` (text_800F5B14.c), `fn_800F6F94` -> `fn_800F8328` (text_800F5B14.c), `fn_80102F18` -> `fn_800BE968` (text_80102DFC.c), `fn_80102F8C` -> `fn_800BE968` (text_80102DFC.c), `fn_80154A74` -> `fn_8015C674` (text_80151D50.c), `fn_80154C04` -> `fn_8015D240` (text_80154C04.c), `fn_801836D4` -> `fn_80091A1C` (text_80183584.c), `fn_801A6FB4` -> `fn_8001D580` (text_801A6C18.c), `fn_801A7218` -> `fn_8001D580` (text_801A6C18.c), `fn_801A7528` -> `fn_8001D580` (text_801A6C18.c), `fn_801A75DC` -> `fn_8001D580` (text_801A6C18.c), `fn_801C0FDC` -> `fn_801400F4` (text_801C0FDC.c)
- **candidate does not compile (void callee result / int-pointer)** (10 sites): `fn_80076398` -> `fn_8010FA2C` (text_8007633C.c), `fn_80098BAC` -> `fn_800956A0` (text_80098BAC.c), `fn_800A0260` -> `fn_8018DCC0` (text_800A022C.c), `fn_800D38BC` -> `fn_8004084C` (text_800D38BC.c), `fn_80169514` -> `fn_8000A408` (text_80169414.c), `fn_80169580` -> `fn_8000A3F8` (text_80169414.c), `fn_80169604` -> `fn_8000A3F8` (text_80169414.c), `fn_80169644` -> `fn_8000A408` (text_80169414.c), `fn_8016CD1C` -> `fn_8001D2C8` (text_8016C3C8.c), `fn_80245518` -> `fn_8024B420` (text_8024534C.c)
- **no candidate (no parameters in scope)** (7 sites): `fn_800769EC` -> `fn_80029E4C` (text_8007633C.c), `fn_80077994` -> `fn_8002B2E8` (text_800777D4.c), `fn_80077CEC` -> `fn_8002B758` (text_800777D4.c), `fn_80077E60` -> `fn_8002B89C` (text_800777D4.c), `fn_8011AC44` -> `fn_8000C60C` (fn_8011AC44.c), `fn_80120F0C` -> `fn_8000C60C` (text_80120F0C.c), `fn_80181D88` -> `fn_8016915C` (text_80181CA4.c)

"Every candidate changes the object" means the value is right but passing it moves registers
or adds a copy (as fn_8016CD1C); "prototype does not compile" means the definition's parameter
types (fepor style: `s32` for pointers, struct types) clash with what the callers pass.

### 4b. Declarations only

Apart from the calls above, the short and `(void)` declarations are copies in a unit's
declaration block that no call uses. They are harmless for the matching build and vanish with a
shared header.

Top 20 by number of declaring units:

| callee | definition | most common declaration | units | note |
|---|---|---|---|---|
| `fn_801519C0` | `s32 (void *arg0)` | `(void)` | 302 |  |
| `fn_801517C0` | `u8 (void *arg0)` | `(void)` | 302 |  |
| `fn_800C4588` | `void (void *arg0)` | `(void)` | 195 |  |
| `fn_800E5A4C` | `void (void *arg0)` | `(void)` | 166 |  |
| `fn_800536CC` | `void (void *arg0, s32 arg1)` | `(s32)` | 166 |  |
| `fn_8001C4FC` | `void * (void *dstItem, void *srcItem)` | `(void *)` | 147 |  |
| `fn_801A2570` | `void (void *arg0)` | `(void)` | 134 |  |
| `fn_80165E90` | `void (u8 *arg0, void *unit, f32 arg2)` | `(s32 *, s32)` | 134 |  |
| `fn_800E2138` | `void (PairAB *out, const PairAB *src, s32 offset)` | `(const SortIterator *, s32)` | 77 |  |
| `fn_800DBAB8` | `void (f32 *arg0, void *arg1)` | `(void *arg1)` | 77 |  |
| `fn_800EEEF0` | `void (s32 arg0, s32 arg1, s32 arg2, s32 *arg3)` | `(u8 *self, s32 path)` | 75 |  |
| `fn_80070018` | `void (s32 arg0, u32 arg1, u32 arg2, u32 arg3)` | `(u32 arg0, u32 arg1, u32 arg2)` | 57 |  |
| `fn_8006F6A4` | `void (s32 arg0, u32 arg1, u32 arg2, u32 arg3)` | `(u32 arg0, u32 arg1, u32 arg2)` | 57 |  |
| `fn_8001C5F8` | `void * (void *arg0, s16 arg1)` | `(void)` | 54 |  |
| `fn_8006D66C` | `void (s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `(s32 arg1, s32 arg2, s32 arg3)` | 50 |  |
| `fn_80063954` | `s32 (s32 arg0, u16 arg1)` | `(char *arg0)` | 50 |  |
| `fn_8005F8E4` | `s32 (Node *p, s32 a)` | `(void *arg0)` | 50 |  |
| `fn_8005F84C` | `s32 (Node *p, s32 a, s32 b)` | `(void *arg0)` | 50 |  |
| `fn_80057860` | `void (void *arg0, s32 arg1)` | `(s32)` | 50 |  |
| `fn_80184264` | `void * (void *unit, u8 *path, u16 flagsIn, void *parent)` | `(void* arg0, u16 arg1, void* arg2)` | 49 |  |

## 5. `volatile`

Hardware addresses (0xCC00xxxx, `GXWGFifo`, low-memory OS globals) are filtered out before
counting. What is left splits into real shared state and matching devices.

### 5a. Real (keep the meaning in the port)

Struct fields `volatile u8 next, count` of `SoundAramDmaQueue` (repeated in ~300 fepor units'
type blocks), `extern volatile s32 lbl_80368B0C` and the other sound-interrupt globals, and:

| function | where | status | sites | example | why |
|---|---|---|---|---|---|
| `fn_80044BE4` | `fepor/auto/text_80044BE4.c:510` | draft | 1 | `volatile f32 *wgpipe;` | GX write-gather pipe |
| `fn_8006E568` | `fepor/auto/text_8006E568.c:851` | exact | 11 | `volatile u8 *gx;` | GX FIFO |
| `fn_800B46D8` | `game/r800AE5A8/fn_800B412C.c:345` | equiv | 1 | `while (*(volatile u8 *)&lbl_80367810 != 0) {` | wait loop on a flag set by another thread |
| `fn_800C6E44` | `fepor/auto/text_800C6028.c:775` | exact | 1 | `volatile s16 *fifo;` | GX FIFO |
| `fn_800E9A10` | `fepor/auto/text_800E99CC.c:2309` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800E9B10` | `fepor/auto/text_800E99CC.c:2356` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800E9B80` | `fepor/auto/text_800E99CC.c:2387` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800E9BCC` | `fepor/auto/text_800E99CC.c:2409` | exact | 1 | `struct CardWork { u8 workArea[0xA000]; s32 chan; volatile s32 result; s32 sector` | memory-card result written by the CARD callback |
| `fn_800EA27C` | `fepor/auto/text_80101F0C.c:19104` | equiv | 4 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EA418` | `fepor/auto/text_800EA418.c:2327` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EA540` | `fepor/auto/text_800EA418.c:2384` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EA57C` | `fepor/auto/text_800EA418.c:2403` | exact | 1 | `struct CardWork { u8 workArea[0xA000]; s32 chan; volatile s32 result; s32 sector` | memory-card result written by the CARD callback |
| `fn_800EA694` | `fepor/auto/text_800EA418.c:2419` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EA7CC` | `fepor/auto/text_800EA418.c:2478` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EA808` | `fepor/auto/text_800EA418.c:2497` | exact | 1 | `struct CardWork { u8 workArea[0xA000]; s32 chan; volatile s32 result; s32 sector` | memory-card result written by the CARD callback |
| `fn_800EAC7C` | `fepor/auto/text_800EAC7C.c:2344` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EAD68` | `fepor/auto/text_800EAD68.c:2358` | draft | 3 | `if (*(volatile s32 *)(resultBase - 0x5ffc) < 0) {` | memory-card result written by the CARD callback |
| `fn_800EAEF0` | `fepor/auto/text_800EAEF0.c:2351` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EB028` | `fepor/auto/text_800EAEF0.c:2405` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EB10C` | `fepor/auto/text_800EAEF0.c:2444` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EB2DC` | `fepor/auto/text_800EAEF0.c:2524` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EB374` | `fepor/auto/text_800EAEF0.c:2552` | exact | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EB428` | `fepor/auto/text_800EAEF0.c:2584` | exact | 1 | `struct CardWork { u8 workArea[0xA000]; s32 chan; volatile s32 result; s32 sector` | memory-card result written by the CARD callback |
| `fn_800EB884` | `fepor/auto/text_800EB884.c:2680` | equiv | 3 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EBACC` | `fepor/auto/text_800EB884.c:2813` | equiv | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_800EBD78` | `fepor/auto/text_800EB884.c:2886` | equiv | 1 | `volatile s32 result;` | memory-card result written by the CARD callback |
| `fn_80125388` | `fepor/auto/text_80125388.c:436` | exact | 4 | `*(volatile u8 *)&GXRegs_8036A30C[-0x2000] = 0xFF;` | GX FIFO (GXRegs-0x2000 = WGPIPE) |
| `fn_801258E4` | `fepor/auto/text_801258E4.c:404` | exact | 4 | `*(volatile u8 *)&GXRegs_8036A30C[-0x2000]=r;` | GX FIFO (WGPIPE) |
| `fn_801959FC` | `fepor/auto/text_8019588C.c:1075` | equiv | 18 | `volatile f32 *fifo;` | GX FIFO |
| `fn_801EC7B8` | `fepor/auto/text_801EC7B8.c:318` | draft | 2 | `while (*(volatile s32 *)&lbl_803683D0 != 0) {}` | wait loop on a flag set by a callback |
| `fn_801FB5D8` | `fepor/auto/text_801F196C.c:5064` | equiv | 13 | `volatile u8 *wg;` | GX FIFO |
| `fn_802627D4` | `fepor/auto/text_802627D4.c:1029` | exact | 2 | `volatile u8 next;` | ARAM DMA queue shared with the interrupt handler |
| `fn_802632DC` | `fepor/auto/text_802632DC.c:1065` | exact | 4 | `extern volatile s32 lbl_80368B0C;` | DSP/ARAM state shared with interrupts |
| `fn_80263394` | `fepor/auto/text_80263394.c:1075` | exact | 1 | `extern volatile u32 lbl_80368B18, lbl_80368B14, lbl_80368B10;` | DSP/ARAM state shared with interrupts |
| `fn_80263534` | `fepor/auto/text_80263534.c:1124` | exact | 1 | `while (*(volatile u32 *)&lbl_80368B08 == 0) {` | wait loop on a flag set by an interrupt |

### 5b. Matching devices (drop `volatile`)

A `volatile` read or write pins the access in source order (or forces a reload) where MWCC's
scheduler would otherwise move it. Natural C: the plain access. Semantics: unchanged (these
objects are not shared with interrupts or other threads). Some of them (`fn_8006F020`,
`fn_8006F09C` static arrays) are declared volatile at file scope; drop the qualifier on the
object. Unverified: the `extern volatile` globals of `fn_8005BE48`, `fn_8005DF60`..`fn_8005E070`,
`fn_80127A00`, `fn_8012767C` could be shared with a callback; check their writers before dropping.

| function | where | status | sites | example |
|---|---|---|---|---|
| `Release_8005CF6C` | `fepor/auto/text_8005C8D8.c:549` | inline | 6 | `if((*(volatile u16 *)(entry+0x30)&0x200) && !(*(volatile u16 *)(entry+0x30)&0x20` |
| `Release_8005CF6C` | `fepor/auto/text_8005CEC0.c:353` | inline | 6 | `if((*(volatile u16 *)(entry+0x30)&0x200) && !(*(volatile u16 *)(entry+0x30)&0x20` |
| `Release_8005CF6C` | `fepor/auto/text_8005CF6C.c:335` | inline | 6 | `if((*(volatile u16 *)(entry+0x30)&0x200) && !(*(volatile u16 *)(entry+0x30)&0x20` |
| `SetupITD` | `fepor/auto/text_80256000.c:7154` | inline | 2 | `u16 l = ((volatile u16 *)lbl_802831E0)[pan];` |
| `SetupITD` | `fepor/auto/text_80261E6C.c:960` | inline | 2 | `u16 l = ((volatile u16 *)lbl_802831E0)[pan];` |
| `Sqrtf_8025EE34` | `fepor/auto/text_8025EE34.c:750` | inline | 1 | `volatile f32 y;` |
| `fn_80009E44` | `fepor/auto/text_80009B28.c:313` | exact | 2 | `*arg0 = *(f32 *)(*(u8 *volatile *)&lbl_80367140 + 0x28);` |
| `fn_80034130` | `fepor/auto/text_80034130.c:216` | draft | 1 | `volatile s16 gr[8];` |
| `fn_80036A24` | `fepor/auto/text_80036834.c:297` | exact | 3 | `if ((*(void * volatile *) (obj + 0x50)) == NULL)` |
| `fn_8003EA84` | `fepor/auto/text_8003E8DC.c:503` | exact | 1 | `u8 y = *(volatile u8 *)((u8 *)arg0 + 0x19F);` |
| `fn_8003F87C` | `fepor/auto/text_8003F87C.c:435` | exact | 1 | `if (*(volatile u32 *)p28 == *scan) {` |
| `fn_8004781C` | `fepor/auto/text_800472D4.c:1345` | equiv | 3 | `base = *(u8 *volatile *)(map + 0x14);` |
| `fn_80058A0C` | `fepor/auto/text_80058970.c:243` | exact | 1 | `t = *(volatile u8 *)cp;` |
| `fn_8005BE48` | `fepor/auto/text_8005BE48.c:273` | exact | 7 | `extern volatile u8 lbl_803672EA;` |
| `fn_8005BF8C` | `fepor/auto/text_8005BE48.c:332` | exact | 3 | `if (*(volatile u16 *)((u8 *)arg0 + 0x30) & 0x400) {` |
| `fn_8005BFE4` | `fepor/auto/text_8005BE48.c:349` | exact | 1 | `volatile u16 *flags = (u16 *)((u8 *)entry + 0x30);` |
| `fn_8005C8D8` | `fepor/auto/text_8005C8D8.c:349` | draft | 9 | `(*(volatile u16 *)(entry + 0x30) & 0x2000) &&` |
| `fn_8005CBC8` | `fepor/auto/text_8005C8D8.c:493` | draft | 2 | `if (*(volatile unsigned short *)(entry + 0x30) & 0x5E07) {` |
| `fn_8005D690` | `fepor/auto/text_8005D330.c:427` | exact | 12 | `if (*(volatile u16 *)(entry + 0x30) & 0x800) {` |
| `fn_8005DF60` | `fepor/auto/text_8005DE84.c:404` | exact | 1 | `extern volatile u8 lbl_803672EB;` |
| `fn_8005DFB8` | `fepor/auto/text_8005DE84.c:419` | exact | 1 | `extern volatile u8 lbl_803672EB;` |
| `fn_8005E014` | `fepor/auto/text_8005DE84.c:436` | exact | 1 | `extern volatile u8 lbl_803672EB;` |
| `fn_8005E070` | `fepor/auto/text_8005DE84.c:452` | exact | 1 | `extern volatile u8 lbl_803672EB;` |
| `fn_8005E12C` | `fepor/auto/text_8005E12C.c:569` | draft | 2 | `if (*(volatile u16 *)(arg0 + 0x30) & 0x410) {` |
| `fn_8006140C` | `fepor/auto/text_8006140C.c:459` | exact | 8 | `*(void *volatile *)(self + 0x60) = 0;` |
| `fn_80073E70` | `fepor/auto/text_80073E70.c:42` | draft | 1 | `void *volatile table;` |
| `fn_80074B78` | `fepor/auto/text_800749D4.c:178` | exact | 1 | `volatile u8 *p;` |
| `fn_80076148` | `fepor/auto/text_80075DAC.c:392` | exact | 1 | `volatile u8 *p;` |
| `fn_800970C8` | `fepor/auto/text_800970C8.c:176` | exact | 4 | `s32 idx = *(volatile s16 *)s;` |
| `fn_80099AD0` | `fepor/auto/text_80099AD0.c:100` | equiv | 1 | `if (ptrs[0] != NULL && ptrs[1] != NULL && *(void *volatile *)&var_r31[2] != NULL` |
| `fn_800A70DC` | `fepor/auto/text_800A70DC.c:424` | draft | 2 | `uvZero = *(volatile f32 *)&lbl_80369AA4;` |
| `fn_800ACD18` | `fepor/auto/text_800ACD18.c:294` | draft | 1 | `volatile f32 saved;` |
| `fn_800C2EF8` | `fepor/auto/text_800C2E3C.c:492` | equiv | 1 | `b0 = *(volatile u8 *)src & 0xFF;` |
| `fn_800C6028` | `fepor/auto/text_800C6028.c:705` | exact | 1 | `f32 sp250[3][4];f32 sp210[4][4];f32 sp1E0[3][4];f32 sp1A0[4][4];f32 sp170[3][4];` |
| `fn_800C8328` | `fepor/auto/text_800C7F10.c:686` | draft | 14 | `volatile Val32 sp18;` |
| `fn_800D6C1C` | `fepor/auto/text_800D6C1C.c:1098` | exact | 18 | `*(volatile unsigned int *)&parent->parent_color =` |
| `fn_800DBB58` | `fepor/auto/text_800DBB58.c:1338` | exact | 3 | `value2 = *(volatile f32 *)(arg1 + 0x68);` |
| `fn_800DBB74` | `fepor/auto/text_800DBB58.c:1352` | exact | 3 | `value2 = *(volatile f32 *)(arg1 + 0x5C);` |
| `fn_800DBB90` | `fepor/auto/text_800DBB58.c:1367` | exact | 2 | `value2 = *(volatile f32 *)(arg1 + 0x50);` |
| `fn_800DBBAC` | `fepor/auto/text_800DBB58.c:1382` | exact | 2 | `value2 = *(volatile f32 *)(arg1 + 0x50);` |
| `fn_800DBBC8` | `fepor/auto/text_800DBB58.c:1396` | exact | 3 | `value2 = *(volatile f32 *)(arg1 + 0x50);` |
| `fn_800DFC2C` | `fepor/auto/text_800E81A0.c:13098` | exact | 1 | `volatile u8 src;` |
| `fn_800E9020` | `fepor/auto/text_800E8F00.c:2316` | exact | 3 | `a = *(volatile f32 *)&arg1[0];` |
| `fn_800F3860` | `fepor/auto/text_800F2ED8.c:3172` | exact | 1 | `ret=((volatile u8 *)lbl_8032B3C0)[0x21C];fn_8001C5F8(&weapon,-1);return ret;` |
| `fn_800FC580` | `fepor/auto/text_800FC580.c:3348` | exact | 2 | `*(volatile u16 *)&lbl_8032B3C0.f4 = val;` |
| `fn_801047DC` | `fepor/auto/text_801047DC.c:233` | exact | 2 | `u32 low=*(volatile const u8 *)&arg0[1];` |
| `fn_801049E0` | `fepor/auto/text_801049E0.c:257` | equiv | 2 | `u32 low = *(volatile const u8 *)&arg0[1];` |
| `fn_80104BF4` | `fepor/auto/text_801049E0.c:325` | equiv | 2 | `u32 low = *(volatile const u8 *)&arg0[1];` |
| `fn_80104E68` | `fepor/auto/text_80104E68.c:269` | exact | 2 | `u32 low=*(volatile const u8 *)&arg0[1];` |
| `fn_80104FC4` | `fepor/auto/text_80104E68.c:320` | exact | 2 | `u32 low = *(volatile u8 *)&str[1];` |
| `fn_80105124` | `fepor/auto/text_80105124.c:70` | exact | 2 | `u32 low=*(volatile u8 *)&arg0[1];` |
| `fn_80109B54` | `fepor/auto/text_80109B54.c:406` | exact | 1 | `*(volatile f32 *)((u8 *)p + 8) = farg0;` |
| `fn_801210CC` | `fepor/auto/text_80120FE8.c:140` | exact | 2 | `*(volatile u16 *)(texBuf + 0x20) = GXGetTexObjWidth(texBuf);` |
| `fn_8012767C` | `fepor/auto/text_80126C44.c:765` | exact | 1 | `extern void *volatile lbl_80367240;` |
| `fn_80127700` | `fepor/auto/text_80127700.c:537` | exact | 1 | `extern void *volatile lbl_80367240;` |
| `fn_80127A00` | `fepor/auto/text_801278EC.c:591` | exact | 1 | `extern volatile u32 lbl_80367110;` |
| `fn_80134C24` | `fepor/auto/text_80134C24.c:461` | exact | 1 | `volatile unsigned long pad;` |
| `fn_80135CE8` | `fepor/auto/text_8013577C.c:796` | draft | 2 | `f32 value=*(volatile f32 *)&((Obj *)self)->a58+lbl_8036A5E8;` |
| `fn_8013D2E0` | `game/r8013CDCC/fn_8013D2E0.cpp:91` | exact | 1 | `arg1->prev = *(volatile s8 *)&arg1->cur;` |
| `fn_80144B60` | `game/r80143784/fn_80144B60.c:74` | equiv | 1 | `first->prev = *(ListNode * volatile *)&first->next;` |
| `fn_801676AC` | `fepor/auto/text_801676AC.c:503` | draft | 1 | `volatile PopupColor c9, c0, c1, c2, c3, c4, c5, c6, c7, c8;` |
| `fn_80169948` | `fepor/auto/text_80169948.c:474` | exact | 1 | `extern void * volatile lbl_8036810C;` |
| `fn_80170EB0` | `fepor/auto/text_80170EB0.c:977` | exact | 1 | `extern void * volatile lbl_8036813C;` |
| `fn_80175A2C` | `fepor/auto/text_80175954.c:1179` | exact | 1 | `extern void * volatile lbl_803681BC;` |
| `fn_80175CA0` | `fepor/auto/text_80175C34.c:1038` | exact | 1 | `extern void * volatile lbl_80368188;` |
| `fn_801A9600` | `fepor/auto/text_801A949C.c:128` | exact | 1 | `void *item = *(void * volatile *)sel;` |
| `fn_801A96FC` | `fepor/auto/text_801A949C.c:168` | exact | 1 | `void *it = *(void * volatile *)sel;` |
| `fn_801A981C` | `fepor/auto/text_801A949C.c:254` | exact | 1 | `void *it = *(void * volatile *)sel;` |
| `fn_801AF6BC` | `fepor/auto/text_801AF48C.c:215` | draft | 3 | `volatile u32 sp28;` |
| `fn_801B0C70` | `fepor/auto/text_801B0AEC.c:226` | equiv | 1 | `v.ptr = *(void * volatile *)((u8 *)obj48 + 0x60);` |
| `fn_801BB1FC` | `fepor/auto/text_801BB1FC.c:586` | exact | 1 | `extern void *volatile lbl_80368264;` |
| `fn_801CDE2C` | `fepor/auto/text_801CDE2C.c:876` | exact | 1 | `b0 = *(volatile u8 *)p & 0xFF;` |
| `fn_801E4380` | `fepor/auto/text_801E4380.c:49` | exact | 2 | `((volatile u8 *) ((u8 *) lbl_80331FB8))[0x44] = (u8) language;` |
| `fn_801E7D18` | `fepor/auto/text_801E554C.c:1222` | exact | 2 | `*(u8 *)((u8 *)self + 0x34) = *(volatile u8 *)((u8 *)self + 0x34) + 1;` |
| `fn_801E8920` | `fepor/auto/text_801E554C.c:1729` | equiv | 6 | `if (*(void *volatile *)&p->sp64 == tail)` |
| `fn_801FAA9C` | `fepor/auto/text_801FAA9C.c:485` | exact | 1 | `u32 c = ((volatile Vec *)arg0)->cap;` |
| `fn_8024B94C` | `fepor/auto/text_8024B94C.c:587` | equiv | 1 | `*(volatile u32 *)(base + 4) = w1;` |
| `fn_8025A3A4` | `fepor/auto/text_8025A3A4.c:815` | draft | 4 | `u8 * volatile studioBase;` |
| `fn_8025E4E8` | `fepor/auto/text_8025DAA0.c:1249` | draft | 4 | `**(u8 ***)(node + 4) = *(u8 * volatile *)node;` |

Also file scope: `struct AiFields { ...; volatile u16 f4; volatile u8 f6; ... }` (76 units,
`text_800C53B0.c` family) and the `static volatile` arrays of `fn_8006F020` / `fn_8006F09C`
(`lbl_80311CF4`, `lbl_80311D14`).

### 5c. `volatile` on a function's return type

`volatile char fn_8002011C(...)` (11 units), `extern "C" volatile unsigned char fn_80134988(...)`
(86 units), `volatile unsigned int fn_80164E78(...)` (183 units), `volatile unsigned long long
fn_8014EFB8(...)` (16 units). A qualifier on a returned value means nothing in C; MWCC treats the
result differently at the call site. Natural C: the unqualified type.

## 6. Dummy functions that pin data layout

Never-called `static` functions whose only job is to reference string literals, statics or
`.bss` objects in the order the original's pools have them, so the unit's `.data` / `.rodata` /
`.bss` layout matches (MATCHING.md round 34-39). Natural C: delete them; nothing calls them.
Semantics: none. Some units also use the related device of `#define S_n "..."` string tables
with "other functions' strings as padding" (61 files mention a string pool); for the port keep
only the strings the code uses.

| name | defined in |
|---|---|
| `StringPool_80273DF8` | 21 units in `src/game/r801101D0/` (`fn_80110228.c`, `fn_80111740.c`, `fn_80113298.cpp`, ...) |
| `StringPool_80274508` | `fn_801184DC.c`, `fn_80117F98.c`, `fn_80118C84.c`, `fn_80119884.c` (r801101D0) |
| `StringPool_80274A88` | `r801101D0/fn_8011CC38.c` |
| `StringPool_8027E258` | `r801CCED4/fn_801DE0EC.c`, `fn_801D3D3C.c`, `fn_801D9FA4.c`, `fn_801DBEA8.c` |
| `StringPool_8027E8D0`, `StringPool_8027E980`, `StringPoolPad` | `r801CCED4/fn_801DE474.c`, `fn_801E047C.c`, `fn_801DE274.c` |
| `StringPool_802820B8`, `StringPool_80281F00` | `r801FC634/fn_802013C0.c`, `fn_80201778.c`, `fn_801FF190.c` |
| `StringPool_8026FDC0`, `StringPool_8026EB70`, `StringPool_8026FE18` | `r800AE5A8/fn_800C1E24.c`, `fn_800B412C.c`, `fn_800C2048.c` |
| `StringPool_80268330` | `r80016F40/fn_80018E0C.c` |
| `StringPool_8026B990`, `StringPool_8026B7F8`, `StringPool_8026B590` | `r8005F84C/fn_8006DFD8.c`, `fn_80069354.c`, `fn_80060BA4.c` |
| `StaticPool_8032FF08`, `StaticPool_800B47F0`, `StaticPool` | `r80143784/fn_80147188.c`, `r800AE5A8/fn_800B47F0.c`, `r800AE5A8/fn_800B412C.c` |
| `BssOrder_803392E8` | `r801FC634/fn_802003FC.c`, `fn_80200270.c`, `fepor/auto/text_802002F0.c` |
| `BssOrder_8006F09C`, `BssOrder_8006F020` | `r8005F84C/fn_8006F09C.c`, `fn_8006F020.c` |

Related: `#pragma force_active on` blocks (14 files) keep otherwise unreferenced data alive;
drop them.

## 7. `#pragma` blocks

Every `#pragma` in `src/game` and `src/fepor` except `cplusplus` is a codegen switch used to
reproduce the original's code; the original was built with fixed per-unit flags, and the
pragmas emulate per-function variations of them (or of the inliner). None changes what the
code computes, except `fp_contract`. Counts (lines, files; merged copies included):

| pragma | lines | files | port |
|---|---|---|---|
| `cplusplus on/off/reset` | 155,194 | 2,176 | language mode: the region is C++ (classes, references, overloading, mangling). Keep: compile those regions as C++ or convert. |
| `global_optimizer` | 97,419 | 2,443 | drop |
| `use_lmw_stmw` | 91,294 | 2,630 | drop |
| `optimization_level` | 48,515 | 2,337 | drop |
| `dont_inline` | 32,949 | 1,963 | drop |
| `opt_common_subs` | 28,628 | 2,190 | drop |
| `opt_strength_reduction` | 22,355 | 2,002 | drop |
| `scheduling` | 18,674 | 2,074 | drop |
| `push` / `pop` | 15,790 / 15,111 | 1,625 | drop |
| `peephole`, `opt_peephole` | 12,725 + 2,293 | 1,930 | drop |
| `opt_loop_invariants`, `opt_propagation`, `opt_lifetimes` | 8,894 / 8,332 / 7,893 | ~1,600 | drop |
| `fp_contract` | 3,949 | 937 | **semantic for floats**: `on` lets MWCC fuse `a*b+c` into `fmadds` (one rounding), `off` forbids it. A port that needs bit-identical float results (replays, desync-sensitive logic) must reproduce the per-function setting (e.g. `-ffp-contract=off` plus explicit `fmaf` where the original fused); otherwise drop. |
| `auto_inline`, `inline_depth`, `inline_max_size`, `inline_max_total_size`, `always_inline`, `inline` | 3,534 / 3,283 / 354 / 80 / 130 / 1,370 | | drop |
| `opt_unroll`, `opt_unroll_loops`, `opt_loop_unroll` | 315 / 20 / 7 | | drop |
| `opt_pointer_aliasing`, `opt_pointer_analysis`, `opt_pointer` | 238 / 32 / 12 | | drop (but see note) |
| `opt_register_coloring`, `opt_dead_code`, `opt_dead_assignments`, `opt_allocation`, `common_subs`, `opt_instruction_scheduling`, `optimize_for_size`, `no_register_save_helpers` | < 240 each | | drop |
| `force_active` | 28 | 14 | drop (data-layout device, section 6) |
| `readonly_strings`, `pool_strings` | 22 / 22 | 20 | drop (string placement) |
| `bool off` | 6 | 3 | check: the region uses `bool` as an identifier or int |
| `options sdata=0` | 2 | 1 | drop (small-data placement) |
| `intrinsic __dcbi`, `__mffs` | 1 each | 1 | replace the intrinsic (cache op / FPSCR read) |

Note on `opt_pointer_aliasing off`: it only stops MWCC from assuming non-aliasing; code that
relied on it reads memory through type-punned pointers, which a port compiled with strict
aliasing must build with `-fno-strict-aliasing` (the decompiled code type-puns through `u8 *` offsets in
many places anyway).

## 8. Permuter and register-allocation devices

| kind | where | natural C | semantics |
|---|---|---|---|
| `new_var*` temporaries (decomp-permuter output: an extra local holding a copy) | 42 functions, e.g. `fn_8005381C` / `fn_8005397C` (45 each, `text_800535B0.c`), `fn_8007DD78` (28), `fn_80081830` (18), `fn_8004B8F8` (18), `fn_800167E4` (17), `fn_80036A24` (14), `fn_80091CD8` (14), `fn_80106F68` (14), `fn_80171218` (13), `Dispos_GetAvgPos_inline` (10 units) | use the original expression | none (MATCHING.md round 11: `fn_80099094`'s `new_var` hid an uninitialised use in a draft; check drafts) |
| `x - x` / `i - i` zero | `fn_8007EAD8` (`barY - barY`, draft), `fn_801CA814` (`(u32)arg0 + i - i`, draft); `fn_8005A028` / `fn_8005A0E0` / `fn_800C55B0` are false positives (`diff - diff * x / y`) | `0` / drop the term | none |
| Sign idioms written out | `GoldCost_CanIncreaseInline` (~25 units), `Body_8017CC50`, `fn_8017D6D8`, `fn_8017C4BC`: `(u32)(-diff & ~diff) >> 31`; `fn_801CC844`: `(-sign & ~sign) >> 31`; `fn_80087F50`; `fn_80257998`, `fn_80257EE4`, `fn_802601EC`, `fn_8024866C`: `x & ~(x >> 31)` | `diff > 0`; `x < 0 ? 0 : x` | none (two's complement) |
| `z++; z--;` on an uninitialised local (forces a register/stack slot) | `fn_80091B38` (`text_80091B38.c`) | delete both lines | none (z is assigned before use) |
| `register` keyword | 124 functions (953 sites) | drop | none |
| m2c temporaries `temp_rN`, `var_rN`, `saved_reg_*` | 757 functions (9,635 sites) | rename | none (naming only) |

## 9. Implicit arguments and fake arguments

See PORT_PREP.md "Implicit arguments left for the port" (fn_8016CD1C / fn_8001D2C8, the
paired-single routines `fn_8006D828` / `fn_8006D54C` / `fn_8006D66C` that take a matrix preloaded
in f0..f7, the `unusedN` parameters of `fn_801660A8`, `fn_80166D8C`, `fn_8000A860`,
`fn_80104E58`, the local prototype views of `fn_80147B24` / `fn_80147B9C` / `fn_80037BD0`, and
the six-argument call to `fn_80147B9C` in `fn_80040B78`). Sections 3 and 4 above are the
declaration-level view of the same problem.

## 10. Double casts

634 sites in 280 functions such as `(s16)(u8)x` or `(s32)(s16)x`. Most are real narrowing
conversions the original performs (`extsh`/`clrlwi`), some only reproduce a register's
extension state. Keep them unless the inner cast is a no-op for the value's real type; do not
remove blindly (narrowing changes results for out-of-range values).

## Shared prototype header (round 40 pilot)

`include/game/protos.h` holds the definition prototypes of 21 widely declared game functions
(the 2D draw-state calls `fn_8000A258` / `fn_8000A248` / `fn_80009D74` / `fn_800076AC` /
`fn_800077D8` / ..., declared in 930+ units each; process, text, free/CRC helpers). It expects
the basic types to be defined already (`m2c_prelude.h` and `dolphin/types.h` define `s32`
differently, so it includes neither) and is `extern "C"` for C++ units.

Switched over (local declarations of those functions removed, `#include "game/protos.h"`
added), each checked by compiling before/after with `tools/check_func.py -d` and comparing the
disassembly of the object (dtk, relocations included: identical) plus the scratch
`regcheck.sh` (no status change):
`r8005F84C/fn_8006F7F0.c`, `r800AE5A8/fn_800AEA74.c`, `r801101D0/fn_801126A4.c`,
`r8014A928/fn_8014BB58.c` (its `M2C_UNK f();` declarations became real prototypes),
`r801FC634/fn_801FCCA0.c`, `fn_801FD3B4.c`, `fn_801FE84C.c`, `fn_80200A7C.c`.

Tried and left alone:
- `r80143784/fn_8014433C.c`: declares `fn_8000A174(void *, u16)` (definition `u32`) and passes
  `(u16)(flags | 1)`; with the u32 prototype MWCC allocates registers differently (r25..r27
  rotate). A prototype's parameter types feed register allocation even when the ABI is the same.
- `r801CCED4/fn_801D8E80.c`: passes an `s32` to `fn_8000A174`'s `void *` parameter; MWCC rejects
  the implicit int-to-pointer conversion. Needs a cast (or a pointer-typed local) at the call.

What blocks a wider rollout:
1. **Fepor-typed definitions.** Many definitions use `s32` for pointers or `void *` for
   strings (`fn_800C42D8` is `s32 (s32)` but every caller uses it as `void *alloc(size)`;
   `fn_800C0658` returns `u32`, callers declare `s32` / `void *`). Including the definition's
   prototype breaks callers (int/pointer conversions are errors in MWCC) or changes their code;
   the header should carry the semantic type and the definitions be retyped first, one exact
   unit at a time.
2. **Narrow parameter types.** `u8` / `s8` / `u16` vs `s32` in a prototype adds or removes
   `clrlwi` / `extsb` at call sites with non-constant arguments, or reshuffles registers
   (fn_8014433C). Callers passing constants are unaffected.
3. **Reordered / fake / short declarations** (sections 1, 3, 4): a call through a floats-first
   or fake-argument declaration does not compile against the real prototype; the call must be
   rewritten, and in exact code that often moves registers.
4. **Implicit-argument callers** (section 4a): a `(void)` declaration that a caller uses as
   `f()` while the callee reads r3 cannot take the real prototype without passing the value,
   which changes the caller's code in most cases.
5. **Merged fepor units** declare everything in large blocks shared by many functions; one
   conflicting use anywhere in the unit blocks including the header there. The pilot used only
   `src/game/r*` units.
6. Name clashes: units that already declare one of these functions with another type would get
   a "redeclared" error once both declarations are visible.

## Not yet covered

- Casts that exist only for codegen (beyond double casts), `(0, expr)` comma tricks and
  `if (0)`/`+ 0` patterns: the scan found ~1,800 candidate sites in 523 functions, mostly false
  positives (macro arguments, real zero offsets); not reviewed.
- Section 3 (extra parameters): which of the 162 callees are fake arguments vs. unused real
  parameters is not verified per callee.

## 11. Structs passed by value to pointer parameters (round 41)

On PPC a struct argument is passed as a pointer to a copy the caller makes, so a draft could
declare `f(GXColor c)` while the definition takes `u8 *`. On a PC ABI that passes the bytes in
registers or on the stack and the callee reads garbage. Round 41 made the copy explicit at 12
sites (`T tmp = v; f(&tmp);`, objects identical). Left for the port, because the explicit form
changes stack slots or register allocation in exact code:

| Caller | Callee | Declared | Port fix |
|---|---|---|---|
| `fn_80110228` (4 calls) | `fn_800DB67C` | `(Obj *, Vec, s32)` | pass `&copy` of the Vec |
| `fn_800D06BC` | `fn_800E9020` | `(s32, Vec3, s32)` | pass `&copy`; the third argument is fake |
| `fn_800E0728`, `fn_800E0C44` (81 units) | SortIterator methods | iterator class by value | pass a pointer to a copy |

`fn_80116F84` overrides a vtable slot of `fn_800DB7A4` and forwards f1/f2 unchanged; its
definition now names those float parameters.
