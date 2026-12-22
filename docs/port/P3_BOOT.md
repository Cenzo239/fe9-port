# P3: boot through OS / memory init to the main loop (PoR, `fe9_host`)

Status (2026-12-01): **the game's main loop runs stably headless** (75 s test run: 4,515
retraces at 60 Hz, 1,292 frames finished by the game (`VIFlush`), no crash; with
`FE9_SPEED=8` 60 s = 16,889 retraces / 4,826 frames, no crash). Start-up runs all 39 game
`.ctors`, `main`'s whole set-up (heaps, video set-up, process system, fonts, pads, the
second thread, sound init through MusyX and the AX ucode HLE), and enters `for (;;)`.
**29 disc reads** through the game's own file manager: `Fonts/system.cms`,
`window/logo_us.cms`, the MusyX banks `Sound/gcfesnd{,_etc,_magic}.{pool,proj,sdir}`,
`Sound/gcfesnd.samp` (in chunks), `Sound/gcfesnd.slib`, `Sound/gcfesnd.bin`.

**Round 2 (2026-12-01, section 9): the boot passes the PORT_PLAN 6 exit criterion.** With
`FE9_PAD_SCRIPT=700:1000 FE9_PAD_REPEAT=120` (headless input: Start at the logo, then A every
2 s) the GameController script leaves the logo stage, shows the progressive-scan prompt
(`window/progressive.tpl`, `Mess/videomode.m`), runs `fn_80005C8C` completely (`system.cmp`
with FE8Data.bin, FE8Anim/FE8Effect, scripts/startup.cmb, face data, fonts, `mess/common.m`
from the archive) and enters the TITLE stage (`title.cmp` read, ~25 s after start); 60 game
frames/s (was 17). FE8Data as the game holds it matches `tools/formats/fe8data.py`. Next
crash: title graphics data (section 9, blockers).

Starting point (P2, `docs/port/P2_LINK.md`): default run stopped in `.ctors`
(`fn_8001C76C` stub), `FE9_STUB_CONTINUE=1` crashed in `__init_cpp` on a widened-static
address used without the window base; 608 game functions were stubs.

```
tools/port/host_build.sh -j 12                  # ~2.5 min (host_tu.py + clang + link)
FE9_AUDIO=off FE9_RUN_SECONDS=60 build/port-host/fe9_host ../extracted/files
  FE9_RUN_SECONDS=N     leave after N s; progress line every 10 s (retraces, VIFlush, reads, rebases)
  FE9_DUMP_THREADS=1    at the end: every OS thread + backtrace of the CPU owner (FE9_DUMP_ALL=1: all)
  FE9_AUDIO=off         no sound output, no AI interrupts (MusyX data is converted and registered
                        either way; default coreaudio; null / wav:FILE: docs/port/P5_AUDIO.md)
  FE9_SPEED=N           console clock N times faster than the host clock
  FE9_TRACE_REBASE=1    each code site whose truncated pointer is rebased at fault time, once
  FE9_NO_REBASE=1       no fault-time rebasing (crash instead)
  FE9_TRACE_DVD=1, FE9_TRACE_CARD=1, FE9_TRACE_THREADS=1, FE9_TRACE_FRAMES=1, FE9_TRACE_ARENA=1
  FE9_DUMP_SYMS=a,b     at a crash: first 16 bytes of these symbols
  FE9_STUB_CONTINUE / FE9_STUB_STRICT / FE9_SKIP_INIT / FE9_TRACE_INIT as in P2
  FE9_PAD_SCRIPT="F:BUTTONS[:N],..."  controller 1 holds BUTTONS (hex PAD mask) from PADRead F
                        for N reads (pad_dol.cpp); FE9_PAD_REPEAT=P: then A every P reads;
                        FE9_TRACE_PAD=1
  FE9_DUMP_PROCS=1      with each progress line: the live processes of the pool (script PC, func, name)
  FE9_DUMP_FE8=1        once loaded (or at a crash): FE8Data counts and sample records
```

## 1. Memory model

As RD P3 section 1 (PORT_PLAN 4.1): 4 GB window at `0x5000'0000'0000`, a 32-bit game pointer
is the GameCube address itself (identity). GameCube constants: MEM1 24 MB, arena
0x8037E540-0x81700000, low memory (memory size, console type, bus 162 MHz, CPU 486 MHz,
arena bounds), timebase 40.5 MHz.

Differences to RD:

* **Image alias at the identity address** (`os_min.cpp aliasImage`): the host image (Mach-O
  header .. end of `__DATA`) is remapped (`mach_vm_remap`, same pages) into the window at its
  own low 32 bits (`fe9_win + (u32)addr`, ~0x04xxxxxx, below the host-memory region). So
  `(u32)&host_global`, `(u32)"literal"` and `fe9_c32` of host data are valid 32-bit game
  pointers without a separate alias region or string interning.
* **Fault-time rebasing** (`os_min.cpp rebaseFault`): a truncated pointer -- zero-extended
  (`(u8*)((u32)p + n)`) or sign-extended (m2c `s32 arg0` methods) -- lands in `__PAGEZERO`.
  The SIGSEGV handler decodes the arm64 load/store, puts the window base back into the base
  register (and the index register of a 64-bit register-offset form, and every other general
  register holding a truncated address within 16 MB of it: loop end pointers) and retries.
  Only the upper 32 bits change, so 32-bit arithmetic and compares of game code are not
  affected. A call through a truncated code pointer is rebased to the host image or, for a
  GameCube text address, to the host function (handle table). Hardware-register accesses
  (0xCC00xxxx, GX FIFO 0xCC008000) are emulated as in RD (loads 0, pipe stores to
  `fe9_wgpipe_write`). In the 20 s boot run ~140 distinct code sites are rebased (3 calls),
  i.e. the census of sites to fix in the sources (`FE9_TRACE_REBASE=1`).
* **bss at its GameCube address** too (gen_data.py): MWCC addresses neighbouring objects of a
  unit through one base (`fn_8000CC88` writes `lbl_802A66D8 + 0x7424` = the process command
  table `lbl_802ADAFC[0]`), which needs the console's contiguous layout. The widened region
  (0x84000000) now only holds vtables (77 KB).

## 2. Static data and the GameCube layout

The P2 data forms (host-layout pointer tables / mixed structs, 8-byte pointers) did not fit
PoR's code, which is mostly raw-offset m2c code. P3 moves everything to the **GameCube layout
with 32-bit pointer slots**, in the data and in the code:

* gen_data.py: pointer tables (`wptrs`, 138) and mixed objects (`wmixed`, 335) are emitted in
  the GameCube layout at their GameCube address, pointer words = 32-bit window addresses
  (code: the GameCube text address, mapped by `fe9_p32`); pointers to host-defined C data
  are filled at init (`fe9_win_fixups`). Process scripts (RD's `is_proc_script`, PoR
  interpreter `fn_8000CAF0`) get native command words.
* Big-endian data read natively: relocation-free objects become native words when the dtk
  hint says so (`data:4byte/2byte`), when every declaration in `src/` reads them as
  4-/2-byte integers (`decl_widths()`, cache `build/port-host/decl_widths.tsv`), or per
  `tools/port/data_layouts.txt` (field layouts; the 10 GXRenderModeObj copies of the game).
  331 objects in all.
* `tools/port/host_tu.py` (host rewrites of the TUs, game sources unchanged):
  * **all files as C++** (C files inside `extern "C" { }`), so every TU can use `ptr32<T>`;
    new fixers for that: lenient prototypes (definition's parameters with `= 0` defaults
    and `...`: m2c calls with too many / too few arguments), prototypes from the SDK headers,
    wip-only definitions and disagreeing definitions, `long f(...)` for functions without
    any C definition, block-scope aliases when a name is declared differently elsewhere in the
    TU, K&R definitions, tentative `T lbl_X[];` -> `extern`, split multi-declarator `extern`s,
    header-vs-TU redeclarations, `-Dmain=fe9_game_main` for every TU, `__fmadds` & co.;
  * **wstruct**: plain structs the TU defines -> pointer members `ptr32<T>` (13,217);
    the same for the fepor headers through host copies (`build/port-host/tu/hdr/`, searched
    first; 12 headers, e.g. `Process`);
  * **wdecl**: `extern T *lbl_X[...]` / `extern R (*lbl_X)(A)` -> `ptr32` (8,169);
  * **dptr**: `T **` in a function (parameters, locals, casts) -> `ptr32<T> *` (7,768);
  * **slot32**: remaining raw `*(T **)(E)` reads/stores and `M2C_FIELD(e, T **, off)` ->
    32-bit slot accesses through `fe9_p32` / `fe9_c32` (1,467);
  every group that breaks a TU's compile is dropped by bisection.
  Result: 3,477 of 3,581 TUs compile (incl. 171 wip drafts, newly processed); game functions
  still stubs: **327** (P2: 608).
* `port/include/fe9/endian.h` `ptr32`: C conversions game code relies on (`= NULL` with
  `((void*)0)`, `void*` to data slots, integers, `==` with integers).

## 3. vtables

Round 2 (section 9): MWCC vtables are generated in the GameCube layout (header kept,
32-bit function words) at their GameCube address, and `host_tu.py` converts every virtual
interface class to explicit 32-bit dispatch (`vconv`). `FE9_HOST_VTABLES=1`: P2 form.

## 4. Static initialisers

All 39 game `.ctors` and 7 clang initialisers run. `fe9_sw` (32-bit script word) for the one
C++ script array of the game (`lbl_802832FC`, GameController, gamemain.cpp).

## 5. OS: `port/dol-extra/os_dol.cpp`

RD's `os_rvl.cpp` with GameCube constants and without fast-forward/turbo/Aurora: one CPU
lock, GameCube scheduler semantics, host threads on window stacks (main 16 MB, others 4 MB),
alarms + VI retrace at 59.94 Hz on a timer thread, preemption of spinning game threads
(SIGUSR2), mutex/cond/semaphore/message queues, OSSleepThread/WakeupThread/Yield,
Disable/EnableScheduler, OSAlloc heaps (MSL default heap), calendar time, reset/progressive/
sound-mode/language getters, system font stubs (blank glyphs), caches + locked cache,
SI/EXI probes, MWCC runtime 64-bit helpers and `__copy`, MSL critical regions, console I/O.
`gx_min.cpp`: the four SDK render modes natively, `GXAdjustForOverscan`,
`GXGetYScaleFactor`, `GXGetNumXfbLines` (pure helpers the video set-up uses; drawing stays
inert). MSL math kernels `__ieee754_pow/sqrt/fmod` forward to libm (`powl` & co.: the game
defines its own `pow` wrapper).

## 6. Files: `port/dol-extra/dvd_dol.cpp`; cards: `card_dol.cpp`

RD's `dvd_rvl.cpp` over `<files>/../sys/fst.bin` (4,623 entries), disc ID check GFEE01,
asynchronous reads complete as interrupts; PoR's directory API `DVDOpenDir/ReadDir/
FastOpenDir/CloseDir/RewindDir` (GameCube `DVDDirEntry` with a 32-bit name pointer, names
copied into the window). Every first read of a file is logged.

CARD: every call reports `CARD_RESULT_NOCARD` (-3), `CARDProbe` FALSE, no callbacks
(memory-card backend: later step, PORT_PLAN 4.5).

## 7. Game source edits (all `#if TARGET_PC` / `#else` original / `#endif`)

| kind | files | what |
|---|---|---|
| implicit arguments (coordinator, proto_check.tsv) | 22 fepor files | `fn_8000C188(arg0)` (13 sites), `fn_8014510C(arg0)` (3), `fn_80045C68(fn_80040844())` (4), `fn_80091A1C(fn_8000E0E4(..))`, `fn_80037E88(dst, src)`, `fn_800E2CF4(self, arg1, arg2)` (5), `fn_800BE968(11, x, y)` (5) |
| varargs | text_8000E7FC.c | `fn_8001003C`/`fn_8001019C`: host `va_start` + `vsnprintf` instead of `__builtin_va_info` |
| draft bug | text_8005E12C.c | file-extension compare looped forever on a mismatch (3 loops) |
| big-endian file data | text_80104D90.c (font header), text_8003F87C.c (IS relocatable container: header, relocations, labels -> host order), wip/fn_8006EDE8.c (TPL header/image/palette headers; offset+base as 32-bit add) | |
| m2c stack layout | wip/fn_800B412C.c (callback pair as one array), wip/fn_800B4C20.c (0x100-byte stack buffer m2c saw as one byte) | |
| 32-bit script words | gamemain.cpp | `fe9_sw lbl_802832FC_sw[]` (asm label `_lbl_802832FC`) |
| sound off switch | fn_800B34B0.c, text_800B2928.c | `FE9_AUDIO=off`: no MusyX groups / banks (their parsers read big-endian data natively) |

Check: with `TARGET_PC` undefined the clang preprocessor output of all 27 edited non-wip
files is token-identical to HEAD (wip drafts are not built by MWCC). MWCC build: a first
`./build.sh` (plain `build/tools/wibo`, ~36 parallel compiles next to the host build) hung
in the Rosetta `U` state that `tools/wibo_guard` documents; once those processes had cleared,
`ninja -j 4` gave **`build/GFEE01/main.dol: OK`**.

## 8. Next blockers (round 1, kept for history; current list in section 9)

1. **GameController stays in the logo stage**: the script `lbl_802832FC` runs
   `fn_800C5EF8` (logo process `lbl_8028D7A4`, frame counter `fn_800C5F9C`, 0xDB6 frames),
   then waits (`0x100A`), then `fn_80014E78` (sound thread done: it is) and `fn_80005C8C`
   (system.cmp, FE8Data.bin, mess/common.m). After 4,800 frames it has not moved on. Likely a
   process/script detail of the logo process (its end, pad input `lbl_80367240`, or a `0x100A`
   wait on children); trace the process tree (`fn_8000C1CC`) next.
2. **Big-endian file formats read natively**: done for the font header, the IS container
   (relocations only; the record loaders still read big-endian fields: FE8Data's
   `fn_8001AC18`/`fn_8001A5E4`/`fn_80019FC4` need views, cf. docs/formats/fe8data.md) and TPL;
   open: MusyX `.proj/.pool/.sdir/.slib/.stbl` (hence `FE9_AUDIO=off`), messages, maps.
3. **~140 rebased code sites** (`FE9_TRACE_REBASE=1`): correct at run time, but each is a
   truncated pointer in the C; fix at the source as they matter (performance, sanitizer).
4. **Frame rate** ~17 game frames/s at 60 Hz retrace: the game's GP-hang watchdog
   (`ABORTING FRAME / GP hang due to XF stall bug` every frame) runs into its timeout with GX
   inert; P4 (Aurora) or a GX-sync stand-in.
5. **104 TUs still fail** (`build/port-host/tu/status.tsv`), 327 game functions are stubs,
   38 clang-mangled C++ names without definition; vptr-after-base-data families (RD round 2
   census/vconv) not met yet.

## 9. Round 2: past the logo stage into TITLE

How the logo stage was found: `FE9_DUMP_PROCS=1` showed `E_OpeningLogo` (`lbl_8028D7A4`)
alive and well: first in its 90-frame waits at 17 frames/s, then in `fn_800C5F9C`, which
waits 0xDB6 frames (~58 s at 60 Hz) **or** a newly pressed button (`lbl_80367240`, mask
0x1F70). Nothing was wrong with the script; it needed frames and a pad.

### Host side

* **Draw sync** (`gx_min.cpp`): `GXSetDrawSync`/`GXReadDrawSync` return the token at once,
  draw-done calls return. The frame end `fn_8006DFD8` (wip draft) compared the u16 token with
  `-0x4FF5U` (never equal), TARGET_PC fix -> no "ABORTING FRAME / GP hang", **60 frames/s**.
  The Aurora build renames Aurora's versions (`port/aurora/aurora_rename.h`).
* **PAD** (`pad_dol.cpp`): PADInit/Read/Reset/Recalibrate/Clamp/ControlMotor; controller 1
  idle, 2-4 absent; scripted presses (`FE9_PAD_SCRIPT`, `FE9_PAD_REPEAT`).
* **Writable string literals**: link option `-rename_section __TEXT,__cstring -> __DATA`; the
  file manager lower-cases file names in place (`fn_8005D330`, "Mess/videomode.m").
* **SIGABRT** goes through the crash handler (backtrace; e.g. host `free()` of game memory).
* **Format converters** (`formats.cpp`, called from TARGET_PC blocks, declared in
  `fe9/endian.h`): `fe9_tpl_to_host` (TPL header/image/palette headers, both TPL loaders),
  `fe9_font_to_host` (font header + glyph table; `fn_80104D90`, `fn_80105284`),
  `fe9_pack_to_host` (.cmp "pack" archive header + entries, `fn_8005D9A8`).

### vtables and virtual calls (pattern 8 of RD PATTERNS.md, solved generically)

* gen_data.py: the 538 MWCC vtables are emitted as GameCube-layout words (`wptrs`).
* host_tu.py **vconv** pass (RD `vconv.py` as a TU rewrite, lines kept): every class with
  virtual declarations (all of PoR's are dispatch interfaces over objects that m2c code builds)
  gets `uint32_t fe9_vt;` at the MWCC vptr position and inline dispatchers
  `fe9_vcall_vt<R>(this, this->fe9_vt, slot, ...)` (`fe9/vcall.h`, 32-bit slot word ->
  `fe9_p32`); derived classes keep the base's slots. A virtual destructor becomes a class
  `operator delete` that calls the MWCC deleting destructor (slot, 1) (`delete o` called host
  `free()` before). ~4,900 classes in ~1,300 TUs. Classes whose clang form does not compile
  (arrays of abstract classes) are converted before the first compile (`early_vconv` retry).
* host_tu.py honours `#pragma push` / `pop` for the C++ mode: units with
  `push / cplusplus on / pop` had the rest of the file in C++ linkage (clang-mangled
  definitions, the C callers got stubs): game stubs 327 -> 233, clang-mangled stubs 38 -> 1,
  failing TUs 104 -> 87.

### Game source fixes (TARGET_PC only, main.dol: OK)

| file | what |
|---|---|
| wip/fn_8006DFD8.c | draw-sync token compare (above) |
| text_8006EEFC.c, wip/fn_8006EDE8.c | TPL headers via `fe9_tpl_to_host` |
| wip/fn_801FF50C.c, text_80013A6C.c, text_80007340.c, text_801B8334.c, text_8019C394.c, wip/fn_800661A8.c | prototypes / casts so the C++ host TU compiles (it was a stub or a C fallback without slot32) |
| text_80006AF4.c, text_80006264.c, fn_8006D52C.c | C versions of asm: 28-word checksum, word compare/fill/copy, GQR6/7 setters (`fe9_gqr`) |
| text_8000D1B4.c | label hash removal `fn_8000D1D0`: 32-bit bucket/chain words compared and followed as such (`(u32 *)prev[0] != node` never matched) |
| text_80013A6C.c | `.cmb` scripts are **little-endian** on disc; the console's header/entry swaps are skipped (RD pattern 10) |
| text_8001AC18.c, text_8001A5E4.c, text_80019FC4.c, text_8001B134.c | FE8Data record pointer fields read natively (`FE8_PTR`: relocated in host order by `fn_8003F87C`); other fields stay byte-wise big-endian |
| text_8003B69C.c | RelianceData entry count big-endian |
| text_8007C3BC.c | face/facedata.bin record count big-endian |
| text_8005D9A8.c, text_80104D90.c, text_80105284.c | pack archive / font converters |
| text_8008A32C.c, text_80089A28.c | fade colour stored as the console's bytes (`FADE_COLOR`; the P4 red tint) |
| text_80258D94.c | `FE9_AUDIO=off`: MusyX `sndPushGroup` returns 0 (the sound thread `fn_800B47F0` pushes BGM groups too); replaced by the MusyX data converters (P5_AUDIO.md, round 2) |
| wip/fn_800661A8.c | GXInitLightColor / GXSetCopyClear colours by value; DOL colour words (native ints) via `fe9_rgba_c` |

### FE8Data check (`FE9_DUMP_FE8=1` vs `tools/formats/fe8data.py`)

340 persons, 115 classes, 189 items. Persons 0/1/2/17 (Ike, Titania, Soren, Rhys): pid,
name, job, level, bases, growths and weapon ranks equal; classes 0/1/114 (Ranger, Hero, Black
Knight): jid, name, move, bases equal; items 0/1/188 (Iron Sword, Practice Sword, Crow beak):
iid, name, type, uses, might, hit, weight, crit, range equal. Messages: `mess/common.m` (IS
container, 2,530 labels) registers through the container converter; not checked text by text.

### Next blockers (ranked)

1. **Title graphics data read natively** (crash ~25 s in, `fn_80109244`, cycler process
   `lbl_8028F390`): the sprite/rect record that `fn_80109F88` looks up by label has an f32 at
   +8 and u16 at +0x1C..+0x22 read natively (big-endian) -> NaN frame position. Expect more of
   this class in `title.cmp` / `window/rectdesc.bin` / `s/rect.bin` / facedata records: write
   converters per record type (formats.cpp), or views in the readers.
2. **MusyX formats** (`.proj/.pool/.sdir/.slib`): still `FE9_AUDIO=off` (now also guarding
   `sndPushGroup` itself). Needs converters for the project/pool/sample-directory structures
   before `fn_80258D94` parses them.
3. **Rebased pointers per frame**: ~5,000/s after the logo (fault-time rebasing of truncated
   pointers in hot code); `FE9_TRACE_REBASE=1` lists the sites.
4. **87 TUs still fail** (`build/port-host/tu/status.tsv`, `python3 tools/port/host_tu.py`
   via `process()` gives all errors of one file), 233 game stubs; `fn_8006D828` (paired-single
   matrix blend returning in FP registers) has no C version.
5. Converters keyed by address (`fe9_font_to_host`) assume a font is not freed and replaced by
   another at the same address; pack/TPL/container use in-file markers or run once per load.

Round 3 (title screen -> chapter 1, IS container converters, models, host_tu passes): [P3_GAME.md](P3_GAME.md).

## 10. Start without the health warning and the logos (2026-12-22)

The start goes straight to the opening movie. The GameController script (`lbl_802832FC`) has the
way already: at its start it asks `fn_80005E2C` (soft reset?) and then jumps to label 1, past
`E_OpeningLogo`. The host asks `fe9_boot_skip_logos` (gamemain.cpp) there, which says yes at a
cold start too. `fn_80005E2C` itself keeps its answer, because the title process
(`fn_800A8B18`) asks it as well: only after a cold start it plays `movie/opening.thp` before the
title.

* Nothing is loaded during the logos except their own picture (`window/logo_us.cms`). The sound
  data loads in its own thread, for which the script waits after label 1 (`fn_80014E78`);
  `fn_80005C8C` (system.cmp, FE8Data, messages) and the title come after the logos anyway.
* `E_OpeningLogo` leaves the video mode as chosen (`lbl_803682A4` bits 0x20 and 0x10, read by the
  soft reset); `fe9_boot_skip_logos` sets them. The progressive-scan prompt belongs to the logos
  and is skipped with them.
* `FE9_LOGOS=1` brings warning, logos and prompt back (regression scenario `boot_logos`). Pad
  scripts that count from the start, or wait for `videomode.m`, need it or a new timeline.
