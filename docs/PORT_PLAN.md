# Port plan: Fire Emblem: Path of Radiance on macOS

Status: plan, 2026-12-01, branch `port` (worktree `POR decomp/decomp-port`, cut from main at
60a68841). Mac only, no iOS. The route is the one that worked for Radiant Dawn (RD repo
`fe10-decomp`, branch `port-plan`, `docs/PORT_PLAN.md` + `docs/port/*`): a **native clang
build of the decomp C/C++**, no recompiler, no CPU emulation, on top of Aurora for graphics.
This document only spells out what is different for PoR and in which order the RD pieces are
taken over. Game data is never committed; the port reads the player's own disc
(`POR decomp/extracted/files` during development).

Numbers below come from `tools/port/sdk_calls.py`, `tools/port/closure.py` (both new on this
branch) and `build/c_coverage.json` on main 60a68841.

## 1. Starting point

* **Every function already has C.** `c_coverage.json`: 9,250 functions (2 non-code pads
  excluded), exact 8,229 (89.0 %), equiv 496 (5.4 %), draft 525 (5.7 %), none 0. The
  "~532 functions without C" from the brief are these drafts (compiling C that differs from
  the original), not missing C. So no new m2c run is needed; RD started at 3.9 % drafts, PoR
  starts at 5.7 %. Drafts on the boot/gameplay path get the RD provenance audit (P7).
* Layout differences to RD that the tools must know:
  * game code lives in `src/game/r*/` (region units, `wip/` drafts) **and** `src/fepor/auto/`
    (2,620 ported fepor units, including merged units that hold second copies of functions);
  * the C to use for a non-exact function is the file `docs/EQUIVALENT.tsv` /
    `c_coverage.json` names (PORT_PREP.md: "for the port, take the C from the file the TSV
    names"), not simply the function's own unit;
  * compiler GC/2.6 (RD: Wii MWCC), same MWCC C++ ABI quirks (vptr after base data, ptmf
    `{delta,-1,fn}`, MSB-first bitfields).
* Code ranges: game code 0x80005C18-0x80201FC4 (7,743 functions); Dolphin SDK, Runtime, MSL,
  TRK 0x80201FC4-~0x80237000 (995); a **second game-side block 0x80237000-0x80267xxx**
  (512 functions, fepor units): the sound system with its AX-style DSP driver, the THP
  player glue, GBA link code.

## 2. What the game needs from the platform

Direct `bl` from game code 0x80005C18-0x80201FC4 into the library range (full table in
Appendix A, `python3 -I tools/port/sdk_calls.py --md`):

| Group | Functions | Call sites | Plan (RD equivalent) |
|---|---:|---:|---|
| GX | 122 | 1,904 | Aurora GX (RD P4_GFX, `gx_aurora.cpp`) |
| MSL | 19 | 1,688 | host libc forwards (RD gen_data forwards) |
| MTX/VEC/QUAT | 34 | 1,606 | Aurora `C_*` versions (RD forwards `PSMTX*` -> `C_*`) |
| game-side sound/THP/GBA block (0x8022C..0x80265, "other" in Appendix A) | 56 | 852 | compiled from fepor C like game code; AX/DSP below it emulated (4.3) |
| OS (time, threads, cache, reset, fonts, language) | 45 | 341 | `os_rvl.cpp` from RD (thread model, alarms, time), GameCube clock 40.5 MHz |
| Runtime | 10 | 149 | disappears with clang; array helpers from RD `os_min.cpp` |
| VI | 12 | 84 | RD VI timing / Aurora |
| CARD | 23 | 64 | **native target**: memory card saves (4.5) |
| DVD | 12 | 39 | RD `dvd_rvl.cpp` (folder or disc image), adds `DVDOpenDir/ReadDir` |
| AR/ARQ (ARAM) | 7 | 20 | host ARAM buffer (16 MB), ARQ = memcpy + callback (4.3) |
| AI | 7 | 14 | AI DMA callbacks driven by our audio output thread (4.3) |
| GBA | 7 | 13 | "no GBA connected" (GBAGetStatus error) |
| PAD | 6 | 8 | Aurora PAD from SDL3 gamepads + keyboard (simpler than RD's WPAD/KPAD) |
| THP | 3 | 4 | decomp THP decoder C path or RD `thp_host.cpp` |
| SI, EXI | 3 | 3 | stubs |

Other dependencies:

* **Direct FIFO writes**: 126 `lis rX, 0xCC01` sites in game code, 234 source files mention
  `0xCC008000`. Same treatment as RD: the write-gather macro goes through one inline
  function under `TARGET_PC` (RD `port/include/fe10/wgpipe.h`).
* **Absolute low-memory reads** (`*(u32*)0x800000F8` style): ~93 sites, wrapped with the
  RD `FE10_ABS` macro equivalent; low memory filled natively at start.
* **asm/paired singles**: 87 files with `asm` functions or blocks, 8 with paired singles;
  each needs its C fallback under `TARGET_PC` (RD: GQR psq helpers have C versions).
* **Memory layout**: 1,450 files use `M2C_FIELD`, ~22,400 `pad` arrays, 226 hand vtable
  stores; the same 32-bit-pointer / big-endian problem as RD (section 5).

## 3. Architecture (same as RD)

```
  app shell   SDL3 window (Aurora), disc picker, settings, pause menu
  game        src/game + src/fepor game units, clang arm64, 64-bit process
              + game-side sound driver (0x8023-0x8026) compiled the same way
  ---------   Dolphin SDK C API (same prototypes) -----------------------------
  aurora      GX -> WGSL -> Dawn -> Metal, VI, PAD, (CARD via kabufuda)
  dol-extra   OS threads/alarms/time, DVD (folder or image), ARAM/ARQ, AI + AX mixer,
  (ours)      CARD host backend if not Aurora's, GBA/SI/EXI stubs, MEM-free heaps
```

Principles taken over unchanged from RD:

1. The SDK API is the seam; game code keeps calling `GX*`, `DVD*`, `CARD*`, `PAD*`.
2. One source tree, two builds. The MWCC build (`./build.sh`, `main.dol: OK`) stays the
   reference; every port edit is behind `#if TARGET_PC` with the original kept, so the SHA-1
   proves the PPC code is unchanged. Exact bytes and the DOL hash stay sacred.
3. Platform code in C++20, CMake, under `port/`; generated files under `build/port*/`.
   `configure.py`, `config/`, splits and the linking tools stay untouched by port work.
4. ASan/UBSan host build from P2 on.

Naming: the RD layer is `port/rvl-extra` and `fe10_*`; PoR uses **`port/dol-extra`** and
**`fe9_*` / `FE9_*`** (headers in `port/include/fe9/`), so both ports can later live side by
side (shared launcher idea) without symbol clashes. RD files are copied and renamed, not
shared by path.

## 4. Subsystems: what changes against RD

### 4.1 Memory model (RD P3 section 1, unchanged idea)

* 4 GB window, 4 GB-aligned, at the fixed host address **0x5000'0000'0000**, reserved with an
  `mmap` hint. A 32-bit pointer value is the GameCube address itself (identity), so `(u32)p`
  truncation and MEM1 range tests in game code keep working.
* GameCube map inside the window: low memory 0x80000000-0x80003FFF (filled natively: memory
  size 24 MB, bus clock 162 MHz, CPU 486 MHz, console type), DOL image data at its addresses,
  the OS arena from `OSGetArenaLo/Hi` up to 0x81800000 (24 MB MEM1, no MEM2), host-only
  allocations in 0x10000000-0x2FFFFFFF, widened statics at 0x84000000, data alias at
  0x60000000. The uncached mirror 0xC0000000 is mapped as an alias if game code uses it.
* Data sections as absolute symbols generated from the dtk split (`gen_data.py` host mode),
  vtables as clang slot arrays, `ptr32<T>` / `be32` / `FE9_P32` types for Wii-layout
  structs, `fe9_wptr` rebasing at every SDK entry point that takes a pointer, the handle table
  for 32-bit function values. All of this is RD P3 section 2 and 3, taken over as is.
* The game uses its own heap system on the arena (no MEM library on GameCube), so RD's
  `os_mem.c` MEM heaps are not needed; only the arena getters/setters.

### 4.2 Graphics (RD P4_GFX)

Aurora as in RD, reusing the checkout `RD decomp/deps/aurora` and RD's six Aurora patches
(`port/aurora-patches/`, VI aspect, bigger index buffers, MSAA copies, readback, render
skip, missing texcoord attr). No new download for Aurora; its CMake dependencies were already
fetched for RD and are pointed to through `FETCHCONTENT_BASE_DIR` / RD's build cache where
possible. Aurora was written for GameCube games first, so PoR's GX use (122 functions) should
fit better than RD's. Render target: 640x480 (PoR is 4:3; widescreen is a P8 enhancement).

### 4.3 Audio (the main PoR-specific piece)

RD replaced nw4r::snd at its entry points. PoR has no NW4R and no AX library: the game ships
its own sound system in the 0x8023-0x8026 block that drives the DSP directly
(`fn_80263534` boots a DSP task with a 0x1EC0-byte microcode at `lbl_802A26A0`; Dolphin-style
hash 0x3AD3B7AC, which as far as we know is one of the AX microcodes Dolphin's AX HLE
covers: to confirm in P5) and streams sample data through ARAM (`ARQPostRequest` from
0x800AE..0x800B4 and 0x801EC..0x801ED). The fepor C of that block (`sound_80243FB8.c`) shows
a MusyX-style synthesizer: voices (`SynthVoice`), a macro VM with bitfield instructions
(`SynthInsn`), audio groups, sample/key tables, a message queue to the DSP side. Plan:

1. P0/P1 research: map the driver (mail protocol, parameter-block layout, command list) from
   its C (fepor units `text_80262xxx`-`text_80266xxx`) and the ucode hash; compare with
   Dolphin's AX HLE command set.
2. Keep the game-side sound system as compiled C (sequencer, voice allocation, ARAM upload).
3. Emulate below it: DSPInit/DSPAddTask/mailbox calls go to a host **AX-ucode HLE** that reads
   the parameter blocks the driver writes (big-endian, in the window), decodes
   DSP-ADPCM/PCM8/PCM16 from the host ARAM buffer, mixes 32 kHz 5 ms frames and hands them to
   AI. RD's `snd_engine.cpp` mixer, ADPCM decoder, resampler and `snd_output.cpp` (CoreAudio
   thread, ring buffer, WAV/null outputs) are reused; only the front end differs.
4. If the HLE route stalls, fallback: replace the game sound system at its own entry points
   the RD way (shims over the call sites in "other"), using the same mixer.

### 4.4 Files and disc

RD `dvd_rvl.cpp` / `dvd_folder.cpp`: the extracted `files/` folder first (also the base for
the `mods/` overlay), disc image through Aurora/nod later. Game ID check GFEE01. PoR adds
`DVDOpenDir/DVDReadDir` (2 calls).

### 4.5 Saves: memory card

PoR saves to the memory card, so `CARD*` (23 functions, 64 call sites) is a first-class
target, unlike RD where CARD only served the FE9 transfer. Options, decided in P3:

* (a) Aurora's CARD (kabufuda): a real `.raw` memory card image, Dolphin-compatible, so a
  Dolphin save of Enzo's can be imported directly. Preferred.
* (b) our own host CARD over one `.gci` per file in `~/Library/Application Support/Path of
  Radiance/card/`, with the same safe-write/backup rules as RD's `nand_host.cpp`.

Decided (P6, `docs/port/P6_CARD.md`): (b), in Dolphin's GCI-folder format (`card_dol.cpp`).

The saves must stay byte-compatible with the GameCube format, and the RD rule holds: saves
live outside the app bundle and are backed up before every update.

Bonus for the shared-launcher idea: a PoR clear save written by this port is exactly what
RD's FE9 transfer (`savetransfer.cpp`) reads.

### 4.6 OS, threads, time

RD `os_rvl.cpp` (one "CPU" lock, Wii scheduler semantics, alarms, VI retrace interrupt) with
GameCube constants: timebase = bus clock / 4 = 40.5 MHz, epoch 2000-01-01. PoR uses
`OSYieldThread`, `OSSleepThread`/`OSWakeupThread`, `OSDisable/EnableScheduler`; all exist in
RD's thread model. Reset/power: `OSGetResetCode`, `OSGetResetButtonState` map to the port
menu.

### 4.7 Input

PAD only (GameCube controller): Aurora PAD from SDL3 gamepads, keyboard defaults, rumble
(`PADControlMotor`). Much less than RD (no pointer, no Wii Remote). Mouse support for map
cursor is a P8 option, as in RD (`mouse.cpp`).

### 4.8 Drop or stub

GBA link (report no GBA), TRK/DB debug, EXI/SI probes, progressive-scan prompt
(`OSSetProgressiveMode`: always progressive), `OSResetSystem` (restart loop).

## 5. Making the game code portable

Same strategy as RD section 5 and the RD P2/P3 results, including the tools that made it
mechanical:

| RD tool (`tools/port/`) | use for PoR |
|---|---|
| `host_sources.py` | candidate files: `src/game/**`, `src/fepor/auto/*`, `wip/`; add the EQUIVALENT.tsv / c_coverage "best file" rank |
| `host_link.py` | definition selection on objects, `N_WEAK_DEF` weakening, init-section rename: as is, rank table adapted (exact unit > fepor unit > TSV-named copy > other non-draft > wip) |
| `gen_data.py` (HostGen) | data from the dtk split `build/GFEE01/asm`, absolute window symbols, forwards `fn_X -> fe9_<SDK name>` |
| `host_build.sh` | build driver (`--sanitize`, `--aurora`) |
| `vptr_census.py`, `vconv.py`, `wslot.py`, `wstruct.py` | MWCC vptr placement census and (a') class conversion |
| `sigcheck.py`, `sigfix.py`, `argptr.py`, `m2cptr.py`, `u32ptr.py`, `narrowread.py`, `byvalfix.py`, `sretfix.py` | pointer-as-int and signature fixes in drafts |
| `ppcheck.py` | preprocessor check that `TARGET_PC` edits leave the MWCC output unchanged |
| `verify/ppcdiff.py` | differential test: original PPC code (unicorn) vs native on the same memory (P7) |
| `sdk_calls.py`, `closure.py` | rewritten for GFEE01 on this branch |

PoR's port-prep work already did part of RD's P2 cleanup on the MWCC side: hidden register
arguments removed (implicit_args sweep), canonical prototypes (`fn_8001003C`), fake args
dropped. That should cut the number of signature fixes compared with RD.

## 6. Step plan

| Phase | Content | Exit criterion |
|---|---|---|
| P0 Skeleton | `port/` tree, CMake, `mwcc_compat.h`, `fe9/endian.h`/`host.h` from RD, SDK headers usable by clang, `tools/port/host_build.sh` | one game TU and an empty `dol-extra` compile on macOS arm64 |
| P1 Headless data (M1) | FE8Data loader natively (section 7) | tables equal to an independent Python reader |
| P2 Host build of all game code | sources/selection/data/stubs as in RD P2 | `fe9_host` links, 0 errors; runs into `main` |
| P3 Boot | window memory model, OS threads/alarms, DVD folder, arena, CARD backend decision, vptr families on the boot path | `main` loads `system.cmp`, `FE8Data.bin`, fonts, `mess/common.m` from disc and reaches the main loop headless |
| P4 Graphics | Aurora GX, FIFO macro, first 2D (title, menus), then maps and battles | title screen and a chapter map compared with Dolphin screenshots |
| P5 Audio + input | AX-ucode HLE + RD mixer, ARAM/ARQ, AI; PAD mappings | prologue playable with music and sound |
| P6 Saves + app | memory card saves (import a Dolphin card), `Path of Radiance.app` via RD `make_app.sh` pattern | save/resume round trip byte-compatible; app runs from Finder |
| P7 Hardening | 64-bit/endianness audit to zero findings, provenance audit of the 525 drafts on gameplay paths, ppcdiff differential tests (level-ups, battle rolls, AI), playthrough | full playthrough without known bugs |
| P8 Enhancements | resolution, widescreen, 60 FPS where the game runs 30, texture packs, mods overlay, RD features that transfer (rewind, mod menu) | per feature |

RD needed about 2 days from P0 to the first images (2026-11-13 plan, 2026-11-14 P4 first
images) because tools came first; PoR can reuse those tools, so P0-P3 should be faster. The
long tail is the same: type cleanup in P2/P3 and the draft audit in P7.

## 6a. P0 status (2026-12-01)

Done on branch `port`:

* `port/include/mwcc_compat.h` and `port/include/fe9/{endian,host,gekko,abi,convert,vcall,wgpipe}.h`
  copied from RD and renamed (fe10 -> fe9); window constants set for GFEE01 (text
  0x80003100-0x80267A80, DOL data/bss end 0x8036C534, arena 0x8037E540-0x81700000).
* SDK/libc headers made host-clean under `#if TARGET_PC` only (MWCC preprocessor output
  unchanged): `u32`/`s32` as 32-bit `int` in `include/dolphin/types.h`, `include/fepor*/common.h`,
  `include/p2/types.h`; `include/libc/stdint.h` / `stddef.h` forward to the host headers;
  `AT_ADDRESS` empty on the host (memory-mapped SDK globals become window symbols, P3).
* `tools/port/fnfile.py` (function -> source file to use, EQUIVALENT.tsv/c_coverage first, then
  the split unit), `tools/port/syntax_check.sh` (clang `-fsyntax-only` with the host flags),
  `tools/port/cxx_wrap.py` (see below).

clang syntax check, all non-wip files:

| files | compile | fail |
|---|---:|---:|
| `src/game/**` (region units, console.cpp, gamemain.cpp) | 778 | 13 |
| `src/fepor/auto/*.c` | 666 | 1,953 |

**PoR-specific problem: language switches inside files.** 2,129 of the 2,619 fepor units use
`#pragma cplusplus on` / `reset` to put class declarations and some functions in C++ in the
middle of a C file. clang cannot switch language within a TU. `cxx_wrap.py` turns such a file
into one C++ TU with the C regions inside `extern "C" { }` (MWCC's linkage), keeping line
numbers. What remains are C-isms that C++ rejects and MWCC tolerated:

| error class (fepor, after wrapping) | count |
|---|---:|
| conflicting types (block-scope prototypes like `void fn_X(void *)` vs the real definition) | 1,568 |
| implicit `void *` conversions (assign / return / init) | ~1,050 |
| `struct Unit` vs `Unit` typedef clashes between fepor headers | 442 |
| `register` storage class | 358 |
| redeclarations with different types (`extern u8 lbl_X[]` vs typed) | ~580 |
| undeclared identifiers | ~316 |

P2 fixes these mechanically (RD's sigfix/protos approach plus a void-pointer cast pass), all
under `TARGET_PC` or as host-only rewrites of the generated TU, never changing what MWCC
compiles. `-Wno-register` and a per-file C-vs-C++ choice (490 fepor files have no pragma and
can stay C) remove part of it for free.

**Host TU generator (`tools/port/host_tu.py`, 2026-12-01).** Game sources stay untouched; the
tool writes the TU clang compiles:

```
tools/port/host_tu.py gen SRC DST             # host TU of one file (prints c / c++)
tools/port/host_tu.py check [-j N] [FILE...]  # all fepor auto + src/game units; fix loop
  -> build/port-host/tu/status.tsv (file, lang, ok/fail, first error class, fixes, skipped)
     build/port-host/tu/prototypes.tsv (prototypes taken from definitions), gen/ (the TUs)
tools/port/host_tu.py check --raw             # plain wrap, no rewrites (baseline)
```

* Language: C if the file has no `#pragma cplusplus` or its C++ regions only hold
  `extern "C"` prototypes (522 + 490 files); otherwise one C++ TU. `on`/`off` push and `reset` pops
  the MWCC state (empty stack: C); a switch inside a function body takes effect for the
  wrapper at the next file-level line; wrapper text never shares a directive's line
  (`#line` keeps the numbering). `cxx_wrap.py` is now the `--raw` wrap of this tool.
* Host rewrites, each round kept only if clang's result improves (error count, then the
  first error moving down; failing sets are bisected): conflicting / redeclared functions
  and `extern` variables become asm-label aliases of the same symbol (`fn_X__h1(...)
  __asm__("_fn_X")`, uses renamed in the declaration's scope: every call keeps the prototype
  in scope, as MWCC compiled it); C conversions C++ rejects get the same conversion as an
  explicit cast; `typedef struct {..} X` next to a different `struct X` -> typedef renamed
  `X__t`; C++-linkage redeclarations of C symbols -> `extern "C"` / alias; `register`
  dropped; `asm` on body-less declarations dropped; `T x : 0xCC010000` loses the address (as
  `AT_ADDRESS`); `extern void x` -> `extern char x[]` with `&x` -> `(void *)x`; unnamed
  structs in casts -> block-scope typedef; C identifiers that are C++ keywords -> `kw__c`;
  `__rlwinm`/`__rlwimi` as inline functions. Unprototyped `T f();` called with arguments,
  and calls to undeclared functions in C++ TUs, get the prototype of f's definition (all
  definitions in src/ agree; pointers as `void *`) only if the call's argument count matches
  (`prototypes.tsv`; a call without arguments gets `T f()`); other arity mismatches stay
  errors. Such calls then convert their arguments to the definition's parameter types
  instead of C's default promotions: this is what the callee reads (a `float` arrives as
  `float`, a pointer passed for a `u32` is truncated as the callee would see it).
* No header was changed: every remaining header conflict is avoided in the TU.
* All 2,529 fixed fepor TUs also compile to objects (`clang -c -O1`).

| (after host_tu) | compile | fail |
|---|---:|---:|
| `src/game/**` | 788 | 3 (2 MWCC `asm` function bodies, 1 C++ address of a temporary) |
| `src/fepor/auto/*.c` | 2,529 | 90 |

The 90 fepor failures (first error): calls to undeclared functions without a usable
definition (SDK functions such as `OSDisableInterrupts` whose header prototypes disagree,
functions defined only in wip/ or with function-pointer parameters) or whose argument count
differs from the definition, 35; data never declared in the file (`lbl_803671C0`), 9; calls
whose argument count differs from the declaration in scope, 11; C++-only problems in C++
regions (arrays of abstract classes, address of a temporary, `volatile` struct assignment),
12; conflicts with header declarations or that need a renamed definition, 8; MWCC `asm`
function bodies, 5; K&R parameter lists, 4; single cases, 6. List:
`build/port-host/tu/status.tsv` (columns `first_error`, `skipped`).

## 7. First milestone (M1): headless FE8Data on the Mac

`fn_80005C8C` (game start-up after `main`) loads `system.cmp`, then
`fn_8001B134("FE8Data.bin")`. Closure of `fn_8001B134` (`tools/port/closure.py`): **54 game
functions, 0x56D4 bytes, 12 library functions** (`DVDOpen`, `DVDReadAsyncPrio`,
`DCInvalidateRange`, `ARQPostRequest`, `OSGetTime`, `OSYieldThread`, `strcmp`, `strlen`,
`__construct_new_array`, `__div2i`, `ConsolePrintf`, `fn_80234198` = MSL). Almost the same size
as RD's M1 (50 functions, 0x44E4).

Deliverables: `port/CMakeLists.txt`, `port/include/mwcc_compat.h`, `port/include/fe9/*`,
`port/dol-extra/{os_min,dvd_folder}.cpp`, the 54 functions built from their source files
with `TARGET_PC` edits, generated data, `fe9data_dump <files> --table persons|classes|items`,
and `tools/formats/fe8data.py` (an independent reader of the format) plus a check script.
Done when the dumps match for every record and `./build.sh` still says `main.dol: OK`.

## 8. Rules and decisions

* **Branch**: all port work on `port` in worktree `POR decomp/decomp-port`; matching and
  linking keep working on main in `decomp/`. Merging into main only with Enzo's OK. No new
  matching rounds from this thread.
* **Publishing**: `make_public_repo.sh` publishes main only. The port branch stays local for
  now; when it should go public it needs the same scrub (Cenzo239 noreply identity, no local
  paths) and `tools/guard/check_game_data.py` must pass. Never commit game data, the DOL,
  extracted files, built apps or save files.
* **Commits** as `Cenzo239 <307678364+Cenzo239@users.noreply.github.com>` (repo-local config).
* **Aurora**: reuse RD's local clone and dependency cache; no new large download expected.
  If one turns out to be needed, ask first.
* **Distribution**: private builds only, the app never ships game data (RD rule).

## Appendix A: library functions called from game code

`python3 -I tools/port/sdk_calls.py --md` (direct calls from 0x80005C18-0x80201FC4 only;
calls from the 0x8023-0x8026 game-side block are not counted).

| Group | Functions | Call sites | Functions (call sites) |
|---|---:|---:|---|
| GX | 122 | 1904 | `GXSetVtxAttrFmt` (93), `GXSetVtxDesc` (93), `GXSetTevOrder` (73), `GXBegin` (72), `GXGetTexObjHeight` (71), `GXGetTexObjWidth` (71), `GXSetTexCoordGen2` (58), `GXSetZMode` (57), `GXSetBlendMode` (56), `GXLoadTexObj` (54), `GXSetChanCtrl` (53), `GXLoadPosMtxImm` (50), `GXSetNumTexGens` (49), `GXSetNumTevStages` (47), `GXSetNumChans` (45), `GXClearVtxDesc` (44), `GXSetCurrentMtx` (42), `GXSetTevOp` (40), `GXSetAlphaCompare` (39), `GXSetTevColorIn` (39), `GXSetTevColorOp` (39), `GXLoadTexMtxImm` (38), `GXSetTevAlphaIn` (38), `GXSetTevAlphaOp` (37), `GXSetCullMode` (36), `GXSetScissor` (31), `GXSetZCompLoc` (28), `GXSetViewport` (27), `GXSetFog` (25), `GXSetProjection` (24), `GXInitTexObj` (21), `GXSetFogRangeAdj` (19), `GXInitTexObjLOD` (18), `GXSetAlphaUpdate` (18), `GXSetColorUpdate` (18), `GXSetTevSwapMode` (18), `GXSetArray` (14), `GXSetChanMatColor` (14), `GXGetTexBufferSize` (10), `GXInvalidateTexAll` (10), `GXLoadNrmMtxImm` (10), `GXSetCopyClear` (10), `GXSetTevColor` (10), `GXCopyDisp` (9), `GXInitFogAdjTable` (9), `GXCopyTex` (8), `GXPixModeSync` (8), `GXSetTevSwapModeTable` (8), `GXSetTexCopyDst` (8), `GXSetTexCopySrc` (8), `GXDrawDone` (7), `GXSetCopyFilter` (7), `GXSetPixelFmt` (7), `GXSetTevKColor` (7), `GXInitLightDistAttn` (6), `GXInitLightSpot` (6), `GXSetChanAmbColor` (6), `GXSetTevKColorSel` (6), `GXGetScissor` (5), `GXSetTevKAlphaSel` (5), `GXGetFifoPtrs` (4), `GXInitLightPos` (4), `GXLoadTlut` (4), `GXSetDispCopyGamma` (4), `GXAdjustForOverscan` (3), `GXEnableTexOffsets` (3), `GXGetYScaleFactor` (3), `GXInit` (3), `GXInitTexObjFilter` (3), `GXSetDispCopyDst` (3), `GXSetDispCopySrc` (3), `GXSetDispCopyYScale` (3), `GXSetGPMetric` (3), `GXSetLineWidth` (3), `GXSetNumIndStages` (3), `GXSetPointSize` (3), `GXAbortFrame` (2), `GXCallDisplayList` (2), `GXClearGPMetric` (2), `GXGetCPUFifo` (2), `GXGetFifoBase` (2), `GXGetFifoSize` (2), `GXGetGPStatus` (2), `GXGetTexObjFmt` (2), `GXGetTexObjMinFilt` (2), `GXGetTlutObjData` (2), `GXGetTlutObjNumEntries` (2), `GXGetViewportv` (2), `GXInitFifoBase` (2), `GXInitLightAttn` (2), `GXInitLightColor` (2), `GXInitSpecularDir` (2), `GXInitTlutObj` (2), `GXLoadLightObjImm` (2), `GXReadXfRasMetric` (2), `GXSetCPUFifo` (2), `GXSetDrawSync` (2), `GXSetGPFifo` (2), `GXSetIndTexCoordScale` (2), `GXSetIndTexMtx` (2), `GXSetIndTexOrder` (2), `GXSetScissorBoxOffset` (2), `GXSetTevIndWarp` (2), `GXBeginDisplayList` (1), `GXClearPixMetric` (1), `GXEndDisplayList` (1), `GXFlush` (1), `GXGetOverflowCount` (1), `GXGetTexObjData` (1), `GXGetTexObjMipMap` (1), `GXInitTexObjCI` (1), `GXInvalidateVtxCache` (1), `GXPeekZ` (1), `GXProject` (1), `GXReadDrawSync` (1), `GXReadGPMetric` (1), `GXReadPixMetric` (1), `GXSetTevColorS10` (1), `GXSetTevDirect` (1), `GXSetViewportJitter` (1), `GXSetVtxAttrFmtv` (1), `GXSetVtxDescv` (1) |
| MSL | 19 | 1688 | `strlen` (459), `strcmp` (316), `sprintf` (298), `strcpy` (173), `strcat` (153), `memset` (75), `memcpy` (63), `sin` (39), `cos` (30), `strncpy` (24), `pow` (11), `snprintf` (10), `atan` (9), `strncmp` (9), `strchr` (7), `memcmp` (5), `strrchr` (3), `vsprintf` (3), `memmove` (1) |
| MTX | 34 | 1606 | `PSMTXConcat` (468), `PSMTXRotRad` (417), `PSMTXTrans` (157), `PSMTXScale` (94), `PSMTXMultVec` (80), `PSMTXCopy` (70), `PSMTXIdentity` (47), `C_MTXLookAt` (26), `PSVECNormalize` (24), `C_MTXLightOrtho` (22), `C_MTXOrtho` (20), `PSVECScale` (17), `C_QUATMtx` (16), `PSVECSubtract` (15), `PSVECDistance` (14), `PSVECAdd` (13), `PSVECCrossProduct` (13), `PSMTX44MultVec` (12), `PSMTXTranspose` (10), `PSVECMag` (10), `PSMTXRotAxisRad` (8), `PSVECDotProduct` (8), `PSMTXTransApply` (7), `PSMTX44Concat` (6), `C_MTXPerspective` (5), `PSMTXQuat` (5), `C_QUATSlerp` (4), `PSMTX44Copy` (4), `PSMTXInvXpose` (4), `PSMTXScaleApply` (4), `C_MTXLightPerspective` (2), `C_QUATRotAxisRad` (2), `C_MTX44Inverse` (1), `PSMTXInverse` (1) |
| other | 56 | 852 | `ConsolePrintf` (432), `ConsoleSetVisible` (88), `fn_8022CF78` (56), `fn_80232058` (56), `fn_80230BCC` (49), `fn_8024CE60` (24), `fn_80234198` (11), `fn_80232138` (10), `fn_8024B654` (9), `fn_80238788` (8), `fn_8024DA2C` (8), `fn_80238ABC` (7), `fn_8024B370` (7), `fn_80230BBC` (5), `fn_8024B4B0` (5), `fn_80202A18` (4), `fn_802355BC` (4), `fn_8024B518` (4), `fn_8024C97C` (4), `fn_80258D94` (4), `0x8022C5F8` (3), `0x8022C644` (3), `fn_8024B3A0` (3), `fn_8024B828` (3), `fn_8024CE1C` (3), `fn_80258D74` (3), `fn_80234524` (2), `fn_80238ADC` (2), `fn_8024B420` (2), `fn_8024B6B4` (2), `fn_8024B714` (2), `fn_8024B7DC` (2), `fn_8024B94C` (2), `fn_8024D3C4` (2), `fn_8024E100` (2), `ConsoleClear` (1), `ConsoleDraw` (1), `ConsoleInit` (1), `ConsoleInput` (1), `ConsoleReset` (1), `ConsoleSetWindow` (1), `fn_8020CEC8` (1), `fn_8022C540` (1), `fn_8024B458` (1), `fn_8024B754` (1), `fn_8024B8EC` (1), `fn_8024BA38` (1), `fn_802590E0` (1), `fn_80259584` (1), `fn_8025EC48` (1), `fn_8025ED80` (1), `fn_802624DC` (1), `fn_80263830` (1), `fn_80263CF0` (1), `fn_80264B7C` (1), `fn_80265230` (1) |
| OS | 45 | 341 | `OSGetTime` (47), `OSGetTick` (41), `DCFlushRange` (33), `OSGetResetCode` (27), `OSRestoreInterrupts` (24), `OSDisableInterrupts` (21), `DCInvalidateRange` (17), `OSReport` (13), `OSYieldThread` (13), `OSGetFontEncode` (11), `OSPanic` (7), `OSResumeThread` (7), `OSCreateThread` (6), `OSGetSoundMode` (6), `OSWakeupThread` (6), `OSDisableScheduler` (5), `OSEnableScheduler` (5), `OSGetLanguage` (5), `OSGetResetButtonState` (4), `OSSetProgressiveMode` (3), `DCZeroRange` (2), `LCLoadBlocks` (2), `LCStoreBlocks` (2), `OSCancelThread` (2), `OSEnableInterrupts` (2), `OSGetArenaHi` (2), `OSGetArenaLo` (2), `OSGetCurrentThread` (2), `OSInitThreadQueue` (2), `OSResetSystem` (2), `OSSetEuRgb60Mode` (2), `OSSetSoundMode` (2), `OSSleepThread` (2), `OSSuspendThread` (2), `OSTicksToCalendarTime` (2), `LCEnable` (1), `LCQueueWait` (1), `OSGetEuRgb60Mode` (1), `OSGetFontTexel` (1), `OSGetProgressiveMode` (1), `OSGetStackPointer` (1), `OSInit` (1), `OSLoadFont` (1), `OSSetArenaLo` (1), `OSSetSaveRegion` (1) |
| Runtime | 10 | 149 | `__div2i` (32), `__destroy_arr` (27), `__construct_array` (22), `__ptmf_scall` (16), `__register_global_object` (16), `__construct_new_array` (13), `__cvt_fp2unsigned` (8), `__mod2i` (6), `__cvt_sll_flt` (5), `__copy` (4) |
| VI | 12 | 84 | `VIWaitForRetrace` (28), `VIFlush` (12), `VIGetRetraceCount` (12), `VISetBlack` (9), `VISetNextFrameBuffer` (6), `VIConfigure` (5), `VIGetTvFormat` (5), `VIInit` (2), `VISetPreRetraceCallback` (2), `VIGetDTVStatus` (1), `VIGetNextField` (1), `VISetPostRetraceCallback` (1) |
| CARD | 23 | 64 | `CARDClose` (9), `CARDOpen` (6), `CARDGetSerialNo` (5), `CARDUnmount` (5), `CARDGetStatus` (4), `CARDProbeEx` (4), `CARDWriteAsync` (4), `CARDDelete` (3), `CARDGetResultCode` (3), `CARDCheckAsync` (2), `CARDCreate` (2), `CARDInit` (2), `CARDMountAsync` (2), `CARDRead` (2), `CARDSetStatusAsync` (2), `CARDWrite` (2), `CARDCreateAsync` (1), `CARDDeleteAsync` (1), `CARDFormatAsync` (1), `CARDGetAttributes` (1), `CARDReadAsync` (1), `CARDSetAttributesAsync` (1), `CARDSetStatus` (1) |
| DVD | 12 | 39 | `DVDClose` (11), `DVDReadPrio` (8), `DVDOpen` (5), `DVDReadAsyncPrio` (4), `DVDCancel` (2), `DVDCheckDisk` (2), `DVDConvertPathToEntrynum` (2), `DVDGetCurrentDiskID` (1), `DVDGetDriveStatus` (1), `DVDInit` (1), `DVDOpenDir` (1), `DVDReadDir` (1) |
| AR/ARQ | 7 | 20 | `ARQPostRequest` (12), `ARAlloc` (2), `ARQInit` (2), `ARGetBaseAddress` (1), `ARInit` (1), `ARQCheckInit` (1), `ARQFlushQueue` (1) |
| AI | 7 | 14 | `AIRegisterDMACallback` (4), `AIGetDMAStartAddr` (3), `AIInitDMA` (3), `AIGetDMALength` (1), `AIGetDSPSampleRate` (1), `AIInit` (1), `AIStartDMA` (1) |
| GBA | 7 | 13 | `GBAGetStatus` (5), `GBARead` (2), `GBAWrite` (2), `GBAGetProcessStatus` (1), `GBAInit` (1), `GBAJoyBootAsync` (1), `GBAReset` (1) |
| PAD | 6 | 8 | `PADControlMotor` (3), `PADClamp` (1), `PADInit` (1), `PADRead` (1), `PADRecalibrate` (1), `PADReset` (1) |
| THP | 3 | 4 | `THPVideoDecode` (2), `THPAudioDecode` (1), `THPInit` (1) |
| SI | 2 | 2 | `SIProbe` (1), `SISetSamplingRate` (1) |
| EXI | 1 | 1 | `EXIGetType` (1) |

Total: 366 functions, 6789 call sites.

## Appendix B: how the numbers were made

* Library calls / FIFO sites: `tools/port/sdk_calls.py [--md] [--fifo]` over main.dol.
* M1 closure: `tools/port/closure.py fn_8001B134` (direct `bl`; `--tail` also follows `b`).
* C coverage: `build/c_coverage.json` from `tools/c_coverage.py` on main 60a68841.
* Source patterns (`M2C_FIELD`, `pad` arrays, `0xCC008000`, `asm`, psq, vtable stores): `grep`
  over `src/game` and `src/fepor` (file counts, approximate).
* Microcode hash: Dolphin's `HashEctor` (xor byte, rotate left 3) over the 0x1EC0 bytes at
  `lbl_802A26A0`.
