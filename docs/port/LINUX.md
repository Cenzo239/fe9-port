# Linux x86-64 Native Port

Status (2026-12-17): builds with clang 23 + lld on Garuda Linux (glibc 2.44), runs on Vulkan (Dawn) on
an NVIDIA RTX 4080, sound through SDL3 (PipeWire/PulseAudio/ALSA). Test state: see the end of this file.

Build: `tools/linux/build.sh DISC`. Package: `tools/linux/package.sh [--appimage] [--mods DIR]`.
The structure follows the Radiant Dawn port's Linux version (fe10dc-port docs/port/LINUX.md).

## Design: the RD Windows/Linux memory model on ELF

The macOS build keeps the 4 GB game window at 0x500000000000 and aliases the host image into it.
Linux x86-64 can map addresses below 4 GB, so the port uses the RD port's Windows/Linux layout:

- `FE9_LOWWIN` (`fe9/host.h`, `fe9/endian.h`): `FE9_WIN_BASE = 0`, a GameCube address is the host
  address. `fe9_p32` is the identity for data; GameCube text addresses still go through the handle
  table.
- `fe9_host` is a non-PIE ELF linked at `0x40000000` (`-no-pie -Wl,--image-base=0x40000000`, lld):
  its globals are below 4 GB, so `fe9_c32` of a host global is its address (no image alias).
  `fe9_text_lo/hi` (`__executable_start` / `etext`) let `fe9_c32` map host functions to their
  GameCube handle first.
- Regions (`os_min.cpp`): HOSTMEM (0x10000000..0x30000000, thread stacks and host allocations) and
  WIDE are anonymous `mmap(MAP_FIXED_NOREPLACE)`; MEM1 (with the mod extension up to 0x82800000)
  and its uncached mirror 0xC0000000 map the same `memfd` twice.
- String literals are writable as in the GameCube .data (the file manager lower-cases names in
  place): the read-only segments of the executable are `mprotect`ed at start (macOS: `__cstring`
  moved to `__DATA` at link time).
- `host_main.cpp` re-executes itself once with `personality(ADDR_NO_RANDOMIZE)` (the brk heap must
  not land on the fixed regions). `FE9_ASLR=1` skips that.

## Link preparation (ELF)

- `host_link.py`: an ELF64 symbol reader; duplicate strong definitions become `STB_WEAK` in a copy
  of the object; C++ static initialisers (`.init_array*`) are renamed to `fe9_initfn` with
  llvm-objcopy and run by `host_main.cpp` between `__start_fe9_initfn` and `__stop_fe9_initfn`;
  `objects.txt` is a response file with quoted paths (the checkout path has spaces).
- `gen_data.py`: `IS_LINUX`/`IS_X86`: no `_` symbol prefix, x86 `jmp` forwarders, Itanium x86
  PTMF `{fn, delta}`; system symbols from the shared libraries (`nm -D`, versioned names stripped)
  plus `libc_nonshared.a`; linker-made symbols (`__start_*`, `etext`, ...) and `__real_*` are never
  stubbed.
- Symbol interposition: with `-rdynamic` the executable exports its globals, and a shared
  library's call to a C library name the game also defines would bind to the game's version.
  The NVIDIA shader compiler crashed on the game's `sprintf`/`pow`, libm wrote `errno` into the
  game's MSL `errno` global. `host_link.py` writes `exports.ver`, a version script that keeps all
  such names local.
- Game files name host symbols as `__asm__(FE9_SYM_PFX "fn_X")` (`_` on macOS, none on ELF).

## x86-64 ABI differences to Apple arm64

- **Narrow return values.** PowerPC and Apple arm64 callees return a `u8`/`s16` extended to the
  full register; x86-64 leaves the upper bits of `eax` undefined (`setl %al; ret`). Game files
  often declare such a function as returning `s32`. `host_link.py` renames the selected
  definition of every game function with a narrow integer result to `<name>__nr` and puts a thunk
  under the real name that calls it and extends the result (`movzbl`/`movsbl`/`movzwl`/`movswl`).
  Functions with stack arguments or by-value structs are left alone. `FE9_NO_NARROW_THUNKS=1`
  turns it off.
- **Implicit arguments.** The PowerPC code sometimes leaves an argument in `r4` for a virtual call
  the C writes without it; arm64 clang kept `x1` by luck, x86-64 does not keep `rsi`. The window
  draw slot 29 (`fn_80071F5C` and siblings) gets the window passed explicitly under `TARGET_PC`
  (as the macOS port already did for most callers).
- **Alignment.** x86-64 assumes 16-byte alignment for arrays of 16 bytes and more, also for an
  extern declaration, and clang used aligned SSE (`movdqa`, `por m128`) on game data at 4/8-byte
  aligned GameCube addresses. The game code is compiled with `-mavx`: VEX instructions take
  unaligned memory operands (an AVX CPU is required, 2011 on).
- **Constructors return `this`.** The retthis pass (tools/port/retthis.py) wraps `void` definitions
  of functions whose PowerPC code returns its first argument; it used arm64 inline asm
  (`mov x0`), the wrappers failed to compile on x86-64 and were dropped silently. Now
  `FE9_SET_RET0` (mwcc_compat.h, `movq %0, %rax` on x86-64): 860 functions. The pass also needs
  build/GFEE01/asm in the checkout (a missing split gave an empty set; delete
  build/port-host/tu/retthis.txt after fixing it).
- **r4 left for virtual calls.** The PowerPC code leaves the caller's second argument in r4 for a
  virtual call the C writes without arguments; arm64 kept it in x1, x86-64 does not keep rsi. 36
  call sites (found from the asm: `bctrl` before r4 is written) pass it explicitly under
  `TARGET_PC`; before, the outfit command window, the hand cursor and other menu windows were
  not drawn.
- **MWCC pointers to member functions** (`fe9/ptmf.h`): the host form's adjust word is `delta` on
  x86-64 (Itanium x86), `2 * delta` on arm64.
- **Stack protector.** Distribution clang enables `-fstack-protector-strong`; the macOS build has
  no canaries. Game code: `-fno-stack-protector`. A diagnostic build with canaries in every game
  function (`FE9_CMAKE_ARGS=-DFE9_STACK_CHECK=ON tools/port/host_build.sh ...`) found two locals
  smaller than what the callee writes (fn_800D75FC's String, fn_8007E2C4's support info): on
  x86-64 they overwrote the caller's saved rbx.
- **Floating point.** `-mfma -ffp-contract=on`: fused multiply-add as clang does on arm64, so
  results match the macOS build bit for bit where a*b+c is contracted.
- `-fms-compatibility-version=19` (libstdc++'s `<type_traits>` uses `char16_t`), glibc inline
  macros in `mwcc_compat.h`, `-fno-strict-return`, `-fno-delete-null-pointer-checks`.

## Faults (`os_x64.cpp`)

The RD port's Zydis emulation, driven by `SIGSEGV`/`SIGBUS`/`SIGFPE` (the ucontext is copied into a
small `CONTEXT` struct with the Win32 field names): null page, literal hardware registers (GX
write-gather pipe 0xCC008000), aligned SSE on misaligned data (`#GP`), integer division by 0 (PPC
result). Added for PoR:

- a call through a GameCube code address (a function pointer kept in a 32-bit slot): `rip` moves
  to the host function (handle table), as the arm64 `rebaseFault` did;
- a sign-extended GameCube pointer (`0xFFFFFFFF_8xxxxxxx`) or two 32-bit slots read as one 64-bit
  pointer, used as base or index: the register is zero-extended and the instruction retried; in
  library code the argument registers too;
- C library functions that game code calls with pointers (`memcpy`, `strlen`, `vsnprintf`, ...)
  are wrapped (`-Wl,--wrap`): sign-extended GameCube pointers are zero-extended before the call
  (fixing registers in the middle of `vsnprintf` mixed fixed and unfixed pointers).

Preemption (`os_dol.cpp`): `SIGUSR2`, the handler checks the interrupted `rip` (game text between
the host_link markers, not this layer's `fe9os` section) and `rsp` (the thread's own stack).
`pthread_kill` only goes to started, living threads.

## Platform services

- Graphics: Aurora/Dawn on Vulkan (`FE9_GFX=metal` keeps its meaning: a window).
- Sound: `snd_output.cpp` SDL3 audio stream, 32 kHz float stereo, fed from the existing ring.
- Shift-JIS file names (`dvd_dol.cpp`): glibc `iconv` (CP932).
- Dialogs (`app_mac.cpp`, first start): zenity, else kdialog; message boxes through SDL. The disc
  image is read in place (NKit .iso too), nothing is extracted.
- SHA-1 of main.dol: `fe9/sha1.h` (no crypto library).
- Folders: `Path of Radiance Data` next to the AppImage / executable (settings.ini, input.ini, mods/,
  cache/, fe9.log); the AppImage makes it at the first start. Not writable, or settings.ini of an
  earlier version there: `$XDG_DATA_HOME/Path of Radiance` (default `~/.local/share/Path of
  Radiance`). The memory card (card_a/) is always in the XDG folder. `FE9_USER_DIR` wins.
- App mode: started through `AppRun` (`FE9_APP=1`): window, sound, log file, disc dialog.
- Fullscreen: F11 or Alt+Return (Escape is "back" in the game); the macOS Cmd keys stay.

## Packaging (`tools/linux/package.sh`)

AppDir `dist/Path of Radiance/`: `AppRun`, `usr/bin/fe9_host`, `usr/lib` (all libraries except the
base system: glibc, GPU driver, Vulkan loader, X11/Wayland, sound servers), `usr/lib/compat`
(libstdc++, libgcc_s, used only when the system's are older), `usr/share/path-of-radiance/mods`
(bundled mods: `AppRun` exports `FE9_BUNDLED_MODS`, `app_mac.cpp` links each into the user's mods
folder unless a real folder of that name is there). The HD texture pack is not bundled (several
GB): it goes into the user's mods folder. `--appimage` packs it with appimagetool 1.9.0
(downloaded once into `build/tools`). The package only runs on distributions whose glibc is at
least the build machine's.

The package contains tables generated from the builder's main.dol and mods made from the
builder's disc: for the builder's own use only.

## Battle-models mod memory

With the battle-models mod the map unit heap (BMAP_MEM) is 10 times its size and the arena 32 MB
bigger (`FE9_MEM1_HI` 0x83800000): the late base of Enzo's save (about 40 units, two battle-model
blocks of 0x20000-0x2B000 each) ran out of memory at 4 times (fn_8006140C). Shared code: the macOS
build gets the same sizes.

## More x86-64 findings (2026-12-17 night)

- **GameCube texture objects**: the GX shim wrote only the handle (16 bytes) into the 0x20-byte
  object; the rest kept stack garbage. The Prim2D state cache of fn_80007898 compares the whole
  draw state, texture object included, so on x86-64 (other stack contents per call) nothing
  matched, every quad took a new entry and the 64 KiB Prim2D arena overran into the MusyX voice
  blocks (C19 base: "dvd read error" with garbage names, then crashes), and help-bar icons were
  dropped. setTexHandle zeroes the rest.
- **u8 results through int pointers**: a narrow function whose address is taken inside its own
  object (a script command handler, a callback table) is called without the narrow-return thunk.
  The tutorial setting check fn_80126830 returned `setcc` garbage, so "No" to "Use the
  tutorials?" did not hold. `FE9_RET8` (include/fepor/common.h: s32 on the host, u8 for MWCC)
  for those definitions; host_link.py warns about new ones.
- **GXWGFifo**: the write-gather pipe object (`GXWGFifo.f32 = x`) is fe9_wgpipe in C++ TUs (no
  store fault per component: the sprite renderer took ~300k faults a second).
  `FE9_TRACE_REBASE=count` lists the top fault sites every 10 s.

## Tests (2026-12-17, Garuda Linux, RTX 4080)

`tools/port/regress.sh -j 10 --retry 1` (offscreen, no mods): **33 of 33 pass** (boot / movie,
new game -> prologue -> Chapter 1 won by plan, own-playthrough cards Ch.4 / Ch.9, Enzo's save:
status, unit list, award exp, outfit, base save + CRC selftest, late base -> enemy phase,
chapter cards 5 / 12 / 14 / 19 / 21 / 26 / 28, base functions: Armory buy, Sell, Forge, Convoy,
Trade, Award Exp, Skills, Support, Info).

With all mods (HD textures, battle models, button icons, sharp font; `FE9_MODS_DIR`): hd_tour,
natural_ch04, late_enemy, base_buy, base_forge, chap12_base, chap26_base pass. AppImage: starts in a
window, reads the NKit .iso in place, links the bundled mods into the user folder, loads the HD
pack, sound through PipeWire.

Not tested by hand: controller, mouse, playing with a window for a long time.
