# P2: the whole game linked natively (`fe9_host`)

Status: **pipeline runs end to end and links** (2026-12-01, branch `port`). The RD port's P2
tooling (fe10-decomp `port-plan`: `tools/port/{host_sources,host_link,gen_data}.py`,
`host_build.sh`, `port/CMakeLists.txt`, `rvl-extra/{os_min,host_main}.cpp`) is taken over and
adapted to GFEE01 (`fe10 -> fe9`, `rvl-extra -> dol-extra`). `tools/port/host_build.sh` builds
`build/port-host/fe9_host` (macOS arm64, Apple clang 21) from every game source that clang
currently accepts, generated data for every other game data object and generated stubs:
**0 link errors**. Most fepor units do not compile yet (their C-isms are being fixed in
parallel, see PORT_PLAN 6a), so about half of the game functions are still stubs. No game
source or shared header was edited for this step.

```
tools/port/host_build.sh [--sanitize] [-j N]   # build/port-host (build/port-host-san); ~20 s warm
build/port-host/fe9_host [orig/GFEE01/files]   # from the repo root
  FE9_STUB_CONTINUE=1   stubs log once and return 0 instead of aborting
  FE9_STUB_STRICT=1     inert SDK stubs (GX, CARD, PAD, VI, ...) abort too
  FE9_SKIP_INIT=1       skip __init_cpp (static initialisers, .ctors), go to main
  FE9_TRACE_INIT=1      print every clang static initialiser before it runs
python3 -I tools/port/gen_data.py --survey      # data classification only (no build)
```

Inputs: the dtk asm split (`build/GFEE01/asm` of this checkout, else `../decomp/build/GFEE01/asm`,
or `FE9_ASM_DIR`), `orig/GFEE01/sys/main.dol`, `config/GFEE01/{symbols,splits}.txt`,
`build/c_coverage.json` (here or `../decomp`), `build.ninja` (flag groups). Everything generated
stays in `build/` (game data is never committed).

## Pipeline

```
src/game/**, src/fepor/** --host_sources.py--> build/port-host/sources.cmake (+ sources.tsv)   clang -fsyntax-only pre-pass, cached
     (#pragma cplusplus files through tools/port/cxx_wrap.py -> build/port-host/cxxwrap/**.c.cpp)
sources.cmake --CMake (FE9_HOST=ON)--> OBJECT library fe9_game_all
     (ninja -k 0 first; a file that passes the syntax check but fails to compile goes to
      build/port-host/compile_failed.txt and the build is configured again without it)
objects + port/dol-extra --host_link.py--> hostgen/objects.txt (linker -filelist; patched copies in hostgen/sel/)
                                          hostgen/host_data.c, host_stubs.c (gen_data.py HostGen)
                                          hostgen/selection.tsv, link_report.txt, data_report.txt
--> fe9_host = port/dol-extra (os_min, host_main) + selected game objects + generated data/stubs
```

### 1. Sources (`host_sources.py`)

Candidates: every `.c`/`.cpp` under `src/game` (region units, `console.cpp`, `gamemain.cpp`,
`wip/` drafts) and `src/fepor` (`auto/` units incl. the merged units with second copies).
Per file:

* flag group from `build.ninja` (else the path): `game` (`-Iinclude -Iinclude/libc -Isrc/game`),
  `fepor` (`-Iinclude/fepor`), `fepor_new` (`-Iinclude/fepor_new`); the fepor groups also get
  `build/GFEE01/include`, `-DBUILD_VERSION=0 -DNDEBUG=1`; all `-DVERSION_GFEE01` and the RD host
  flags (`-fms-extensions -fms-compatibility -include mwcc_compat.h`, gnu99 / gnu++17 `-fno-rtti`);
* a `.c` file with `#pragma cplusplus` is turned into one C++ TU by `tools/port/cxx_wrap.py`
  (regenerated when the source or cxx_wrap.py changes) and compiled with `-I<its directory>`;
* a file that defines `main()` (the game's main at 0x80014B34 and the merged fepor units that
  copy it) gets `-Dmain=fe9_game_main`; `host_link.py` maps the name back.

The syntax check uses the same warning options as the CMake build (some clang warnings are
errors by default, e.g. `-Waddress-of-temporary`). `tools/port/host_skip.txt` (optional) lists
files to leave out by hand.

| files | language | candidates | compile | rejected |
|---|---|---:|---:|---:|
| `src/game` units | C | 675 | 663 | 12 |
| `src/game` units | C++ | 116 | 115 | 1 |
| `src/game/**/wip` | C / C++ | 171 | 166 | 5 |
| `src/fepor` (no pragma) | C | 490 | 344 | 146 |
| `src/fepor` (`#pragma cplusplus`, fepor) | C++ via cxx_wrap | 2,032 | 317 | 1,715 |
| `src/fepor` (`#pragma cplusplus`, fepor_new) | C++ via cxx_wrap | 97 | 31 | 66 |
| `src/fepor` | C++ | 1 | 1 | 0 |
| **total** | | **3,582** | **1,637** | **1,945** |

First errors of the rejected files (`build/port-host/sources.tsv`): conflicting types 557,
typedef redefinitions 366, `void *` conversions (return / assign / init) ~350, redeclarations
with a different type ~255, calls through `()`-prototypes with arguments 97, undeclared
identifiers 70, MWCC `asm` functions/blocks ~80, other ~170. One game file
(`rB fn_80113030.cpp`, address of a temporary) is the only rejection that is not a fepor C-ism.

### 2. Definition selection (`host_link.py`)

As in RD: selection on the objects (own Mach-O symbol table reader), one definition per game
function, every other strong definition of a symbol in the linked objects weakened
(`N_WEAK_DEF` on a copy of the object in `hostgen/sel/`), game objects compiled with
`-fno-zero-initialized-in-bss` (ld64 ignores `N_WEAK_DEF` on zerofill symbols). Game functions:
symbols.txt functions in a `game/` or `fepor/` split unit, plus the ~170 functions of the game
code range that no unit covers yet (dtk `auto_*_text`): **8,155**. Rank table, adapted to PoR:

| rank | definition |
|---:|---|
| 0 | host object (`port/dol-extra`) |
| 1 | the file `c_coverage.json` `"files"` names for the function (non-exact functions: equiv copy or draft; PORT_PREP.md "take the C from the file the TSV names") |
| 2 | the function's own split unit (`splits.txt`; `tools/port/fnfile.py` logic) |
| 3 | other non-wip copy (merged fepor unit, region copy) |
| 4 | `wip/` draft |

ties: the file named after the function (`fn_X.*` / `text_X.*`), then the path.

Result (`hostgen/selection.tsv`, columns: function, c_coverage class, selection, source, candidates):

| definition used | functions |
|---|---:|
| own split unit, function exact | 2,126 |
| own split unit, function equiv (TSV file did not compile) | 4 |
| TSV-named file, draft | 180 |
| TSV-named file, equiv | 113 |
| wip draft (exact function whose unit did not compile) | 1 |
| no compiled definition, referenced -> stub | 3,730 |
| no compiled definition, not referenced | 2,001 |
| **total** | **8,155** |

`main` comes from `src/fepor/auto/text_80014790.c` (the TSV-named draft). Linked objects: 1,632
of 1,637 (game 778, fepor 688, wip 166); 24 duplicate definitions weakened in 9 objects. Only 8
functions have more than one compiled candidate today; that number grows as the fepor merged
units compile.

### 3. Data (`gen_data.py` HostGen)

Same classification and host forms as RD P2, with the RD P3 placement: every generated object
is an **absolute symbol at `FE9_WIN_BASE` (0x5000'0000'0000) + its GameCube address**; objects
whose host form is wider (bss x2, pointer tables, vtables, ptmf, mixed) go to the widened
region at 0x84000000 (1.7 MB used of 64 MB). The initial contents are templates
(`fe9_img_<name>`, `fe9_win_images[]`) that `fe9_host_init` copies into the window. Also
generated: `fe9_data_table` (GC address -> window placement, for `fe9_pool`), the function
handle table `fe9_fn_table` and the game `.ctors` list (`fe9_ctors`: 40 game entries in
main.dol, 39 called; skipped: the library entry `__init_cpp_exceptions` and game entries
without a definition, i.e. MWCC `__sinit` functions that clang replaced by its own static
initialiser, today `fn_80006258` for the global in `text_80006258.cpp`).

Game data universe: named data objects of the asm split outside the SDK libraries (by asm
directory and by the data ranges splits.txt gives the SDK units): 7,382. Skipped: 761 SDK
objects, 131 jump tables, 190 anonymous/gap objects.

| kind | host form | survey (nothing in C) | fe9_host |
|---|---|---:|---:|
| float | `.float`-only object: host `float[]` (native byte order) | 2,281 | 2,276 |
| string | relocation-free C strings, bytes | 1,969 | 1,970 |
| bss | zero window memory, 2x GC size | 1,461 | 1,460 |
| vtable | MWCC `{0, 0, fn...}`: host slot array without the 8-byte header | 538 | 538 |
| bytes | other relocation-free data: original big-endian bytes | 356 | 361 |
| mixed | data + pointer words: natural host struct, pointer words `void*` (8-aligned) | 341 | 339 |
| double | `.double`-only object: host `double[]` | 293 | 293 |
| pointers | only pointer words: host pointer array | 139 | 137 |
| ptmf | MWCC `{delta, -1, fn}` -> Itanium/arm64 `{fn, 2*delta}` | 4 | 4 |
| **generated** | | **7,382** | **7,378** |

(fe9_host: 19 game data objects are defined in C by linked objects, 15 non-universe objects are
pulled in by relocations.) `.string16` items (one object, `lbl_80282C5A`) are emitted as
UTF-16BE. 5 pointers into the middle of functions (`GXSetDispCopySrc+0x30`, `fn_800111FC+4`,
`fn_80070F54+0x2AC`, `fn_800910D8+0x128`, `fn_800D0C5C+0x5A4`: switch tables / merged tiny
functions) become NULL, listed as warnings in `data_report.txt`. PoR data also contains process
scripts in the RD format (command words with the length in bits 12-15); they are `mixed` for
now (RD's P3 `script`/`wii` kinds are not taken over yet).

### 4. Stubs and forwards

Every symbol still undefined, not exported by libSystem / libc++ (read from the SDK `.tbd`
files) gets a generated stub that calls `fe9_stub_called("name (split unit)")` (abort with a
backtrace; `FE9_STUB_CONTINUE=1` logs once and returns 0). Stubs of SDK groups not needed to
boot (split unit `dolphin/{gx,card,pad,si,ai,ar,dsp,mtx,vi,exi,db}`, `thp`, `gba`, TRK, OdemuExi)
are **inert** (log once, return 0). Forwards (`b <target>`): `fe9_<name>` host shims,
`PS*` -> `C_*` when defined (Aurora, P4), and the MSL functions symbols.txt names by address
(`fn_80232138` printf, `fn_802340D8` raise, `fn_80234198` strstr, `fn_80234524` atof,
`fn_802355BC` atoi, `fn_80235B4C` acos) to the host C library; `fn_80232058` (fprintf on MSL
`FILE`s) stays a stub. MSL functions called by name (`strlen`, `sprintf`, ...) bind to libSystem.

fe9_host: **3,951 stubs** (1 forward, 158 inert):

| group | stubs |
|---|---:|
| game functions without a compiled definition | 3,730 |
| dolphin/gx | 89 (inert) |
| dolphin/os | 38 |
| dolphin/mtx | 32 (inert) |
| dolphin/dvd, dolphin/vi | 7 each |
| dolphin/ar, dolphin/pad | 6 each |
| Runtime (`__div2i`, `__mod2i`, `__cvt_fp2unsigned`, `__cvt_sll_flt`, `__copy`), dolphin/ai, gba | 5 each |
| MSL_C (`__close_all`, `__write_console`, `fn_80232058`; 1 forward), TRK | 4 each |
| other: MWCC intrinsics `__rlwinm`, `__rlwimi`, `__frsqrte`, `__builtin_va_info`; m2c helpers `m2c_fn_8006D54C_mtx/_scale` | 6 |
| clang-mangled C++ without definition | 3 |
| dolphin/si 2, dolphin/exi 1, dolphin/card 1 | 4 |

The SDK groups are small now because most callers are in fepor units that do not compile yet.

### 5. Host runtime (`port/dol-extra`)

* `os_min.cpp`: the 4 GB window at `FE9_WIN_BASE` (mmap hint, checked; commits host memory
  0x10000000-0x30000000, MEM1 0x80000000-0x81800000, widened statics), static data templates,
  GameCube low memory (24 MB, bus 162 MHz, CPU 486 MHz, retail console type, arena bounds),
  `fe9_alloc`, the handle table (`fe9_fn2wii`/`fe9_wii2fn`), `fe9_c32_slow` (window addresses
  and function handles only; the data alias and string interning are P3), `fe9_pool`, stub
  reporting, a crash handler that prints the window offset of a faulting address,
  `OSGet/SetArenaLo/Hi`, MWCC runtime `__construct_array`, `__construct_new_array`,
  `__destroy_arr`, `__register_global_object`.
* `host_main.cpp`: `fe9_host_init`, then `__init_cpp` (clang static initialisers moved to
  `__DATA,__fe9_initfn` by host_link.py, then the 40 game `.ctors` in DOL order), then the
  game's `main`.

## Compiler warnings (clean build, 1,637 objects)

831 warnings, almost all pointer/integer casts, the portability sites of P3:
`-Wint-to-pointer-cast` 342, `-Wpointer-to-int-cast` 273, `-Wint-to-void-pointer-cast` 87,
`-Wvoid-pointer-to-int-cast` 63; then `-Wtentative-definition-array` 19, `-Wvexing-parse` 15,
`-Wconstant-conversion` 10, `-Wundefined-internal` 6, a few others. (A warm rebuild's
`build.log` only shows what was recompiled.)

## First run

`build/port-host/fe9_host` (logs `build/port-host/run_*.log`):

1. **Default:** window at 0x500000000000, 1 clang static initialiser (the global of
   `text_80006258.cpp`), then the first `.ctors` entry `fn_80016EE8` constructs an array
   (`__construct_array` from os_min) whose element constructor `fn_8001C76C` is a stub (its
   fepor unit does not compile) -> abort with backtrace.
2. **`FE9_STUB_CONTINUE=1`:** `.ctors` run through `fn_801E4380`, calling stubs for 9 game
   functions and `CARDGetSerialNo`, `OSGetTime`, `VIGetRetraceCount`, `OSGetFontEncode`,
   `OSGetLanguage`; then **SIGSEGV in `.ctors` `fn_801EA8C0`** (draft `text_801EA8C0.c`) at
   address 0x841A54D2: a widened-region window address used without the window base (a
   32-bit pointer slot holding a static's address, the P3 pointer-width work).

## What blocks a useful link (by size)

1. **fepor C-isms** (1,945 rejected files, 3,730 game functions stubbed): conflicting
   block-scope prototypes, `void *` conversions in C++ mode, typedef clashes between fepor
   headers, MWCC `asm`. Fixed in parallel (`cxx_wrap.py` / `host_tu.py`, `include/fepor`
   `TARGET_PC` branches); re-running `host_build.sh` picks the fixes up (the syntax check is
   cached per file + headers).
2. **MWCC intrinsics and runtime called by name**: `__rlwinm`, `__rlwimi`, `__frsqrte`,
   `__builtin_va_info` need host versions in `mwcc_compat.h` (inline); `__div2i`/`__mod2i`/
   `__cvt_*` explicit calls (m2c output) need host definitions with the game's prototypes.
3. **C++ names**: functions defined in C++ TUs without `extern "C"` get clang-mangled names,
   so the `fn_X` symbol stays a stub; MWCC `__sinit` entries are replaced by clang
   initialisers (handled: skipped in `fe9_ctors`).
4. **P3 memory model**: 32-bit slots holding addresses of statics (first crash above), vptr
   layout, Wii-layout `mixed` objects; OS/DVD/CARD layers (`dol-extra` has only the arena).

## Differences to RD's P2

* candidate set includes `src/fepor` and the per-file flag group; C files with
  `#pragma cplusplus` go through `cxx_wrap.py`; files that define `main` are found by regex
  (several merged fepor units copy it);
* ranks follow `c_coverage.json` "files" first (RD: check_func survey + directory);
* game functions are defined by split unit, not by an address range (the SDK block
  0x80201FC4-0x80243F50 contains game units and the 0x8024-0x8026 sound block is game code);
* data placement is the P3 one (absolute window symbols) from the start; RD's P3 additions
  (`script`, `wii`, `u32`/`u16` kinds, `vptmf`, pools, tiny-function stand-ins, data alias,
  SDK MMIO globals) are not taken over yet;
* `host_build.sh` compiles with `ninja -k 0` first and leaves out files that fail only at
  compile time (`compile_failed.txt`), so the pipeline always reaches the link;
* no Aurora (`--aurora`) yet.

## Verification

* `tools/port/host_build.sh -j 14`: 0 link errors, `build/port-host/fe9_host` runs as above.
* No file under `src/`, `include/` or `config/` was changed; the MWCC build (`./build.sh`) was
  not run for this step since its inputs are unchanged.
