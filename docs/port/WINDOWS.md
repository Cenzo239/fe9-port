# Windows x64 port

`fe9_host.exe` is the same host build as on Linux (`docs/port/` Linux notes), built with
LLVM-MinGW (clang, UCRT, libc++) and Ninja. The model is the Radiant Dawn Windows port
(fe10-decomp, `docs/port/WINDOWS.md` there): the stack switch, the preemption trampoline and the
MinGW patch of Aurora come from it.

## Build

Requirements: LLVM-MinGW (ucrt, x86_64), CMake, Ninja, Python 3 with Pillow (regression only),
the extracted disc in `orig/GFEE01` and the decomp build (`python configure.py`, `ninja`) for
`build/GFEE01`.

```powershell
$env:FE9_LLVM_MINGW = "C:\path\to\llvm-mingw-<version>-ucrt-x86_64"
powershell -ExecutionPolicy Bypass -File tools\windows\build.ps1
```

The script runs `host_tu.py check`, `host_sources.py` (with the Win64 ABI copies, see
`WIN64_ABI.md`), configures `build/port-gfx` and builds `fe9_host`, then copies the runtime DLLs
next to the executable: `SDL3.dll`, `webgpu_dawn.dll`, `dxcompiler.dll` + `dxil.dll` (Dawn's
D3D12 shader compiler; without them Dawn falls back to Vulkan), `libpng16.dll`, `libzlib1.dll`
and the LLVM-MinGW runtime (`libc++.dll`, `libunwind.dll`, `libwinpthread-1.dll`).
It also makes `build/c_coverage.json` and tells `win64_abi.py` where Aurora is (without it a new
build folder crashed in the GX calls).
`-SkipTu` skips the TU check when only host code changed. `sources.cmake` must be regenerated
after any game source change (the Win64 ABI copies are made from the TUs).

Run: `build\port-gfx\fe9_host.exe orig/GFEE01/files` (or the ISO). Without a console of
another program (Explorer), or outside the checkout (no `orig/GFEE01` in the current folder; a Steam
client with a visible console such as Millennium shares it with the game), it starts in app mode, with
the setup pages (`RELEASE.md`, "First start"); `FE9_APP=0|1` forces either mode.
User folder: `Path of Radiance Data` next to the executable if it exists and can be written to
(portable; the release zip ships it), else `%APPDATA%\Path of Radiance`. The saves (`card_a\`)
are always in `%APPDATA%\Path of Radiance`, so that deleting the game never deletes them. In app mode Aurora's
files are in it too (`imgui.ini`, shader caches in `cache\`).

## Packaging

`tools\windows\package.ps1 [-Mods DIR] [-Zip]` puts `fe9_host.exe` (debug info stripped), its DLLs,
the app-local VC++ runtime, LICENSE, THIRD_PARTY.txt and a README into `dist\Path of Radiance`;
`-Mods` bundles every mod folder of DIR except `hd-textures`; such a package is for the builder's
own use only. `-Release` makes the public zip without game data and mods: `RELEASE.md`.

## Platform layer

| part | Windows |
|---|---|
| memory | FE9_LOWWIN as on Linux: window at 0, executable image base 0x44000000 (+-16 MB, see "Low addresses"), host heap 0x10000000-0x30000000; MEM1 and its uncached mirror (0xC0000000) are two views of one section (`CreateFileMapping` + `MapViewOfFileEx`); the wide region with `VirtualAlloc` (`os_min.cpp`) |
| faults | vectored exception handler (`AddVectoredExceptionHandler`) into the Zydis emulation of `os_x64.cpp` (`fe9_x64_emulate_win`), with the real `CONTEXT` |
| threads | game threads are `CreateThread` threads that switch onto their window stack (`fe9_win64_run_on_stack`, TEB stack limits swapped) and leave through `fe9_win64_exit_stack` (`os_dol.cpp`) |
| preemption | `SuspendThread` / `GetThreadContext`: a spinning game thread gets its rip pushed and continues in `fe9_win64_preempt_trampoline`; the layer's own code is in section `.fe9os` so it is never interrupted there; the trampoline saves the whole `ymm0`-`ymm15` (the game code is built with `-mavx`; until 2026-12-24 only `xmm0`-`xmm5`, so an interrupted 32-byte copy lost its upper 16 bytes); `timeBeginPeriod(1)` |
| link | `host_link.py` reads COFF: duplicate strong definitions become undefined, COMDAT inline copies next to a strong definition become static; C++ initialisers (`.CRT$XCU`) are collected between the `.fe9$a` / `.fe9$z` markers of `host_main.cpp` |
| POSIX gaps | `port/include/win` (dlfcn, execinfo, unistd: only on the runtime and graphics include paths) with `dol-extra/win_posix.cpp`: `dladdr` / `dlsym` from the executable's own COFF symbol table (lld keeps it; DbgHelp cannot read it next to DWARF), `backtrace`, `pread` |
| math | the MSL kernels `__ieee754_pow/sqrt/fmod` go to double wrappers (`fe9_msl_pow` ... in `msl_host.cpp`, on all systems): Win64 passes long double by reference |
| files | `rename` does not replace on Windows: card saves and settings use `MoveFileExA(MOVEFILE_REPLACE_EXISTING)` |
| graphics | Aurora on Dawn, Direct3D 12 first, then Vulkan |
| audio | SDL3 output (the Linux path) |

## Low addresses

The game's regions have fixed addresses below 4 GB. Until v0.1.2 the image had no dynamic base and
no high-entropy VA; Windows then also puts every stack, heap and mapping of the process below 4 GB,
from the bottom up. Only the 256 MB below the host heap (0x10000000) were free for that before
`fe9_host_reserve()`. A normal start used 23 MB of them, a start with the Steam overlay's DLL 98 MB
(measured 2026-12-22); with some more from other injected programs the host heap's address was
taken and the game ended with exit code 1, no window and no log. Now the image has a dynamic base
and high-entropy VA (Windows ignores the second without the first): all of that goes above 4 GB.
Windows moves the image by at most 16 MB, so it stays inside 0x40000000-0x48000000, the range
`os_x64.cpp` and `gx_aurora.cpp` take for host globals. If a region is still taken, an app start
shows a message and writes `fe9.log`.

## LLP64

`long` is 32 bits on Windows. `uintptr_t` comes from `__UINTPTR_TYPE__` in the game headers
(`include/fepor/common.h`, `include/fepor_new/common.h`, `include/libc/stdint.h`), and
`ptr32` / `pp32` (`port/include/fe9/endian.h`) have `long long` conversions and integer
comparisons for `NULL` (0LL).

Calling-convention differences between declarations and definitions are handled by
`tools/port/win64_abi.py` (`WIN64_ABI.md`). The same tool covers calls from game code into the host's SDK functions (`GX*`, `DVD*`, ...),
with the host prototypes as the definitions.

## Regression

```powershell
$env:FE9_REGRESS_FILES = "orig/GFEE01/files"
$env:FE9_REGRESS_SAVES = "<folder with fire-emblem-path-of-radiance.24595.gci>"
$env:FE9_REGRESS_NATURAL = "<extracted natural checkpoint saves>"
python tools\port\regress.py -j 6   # not -I: Pillow is usually a user package
```

`regress.py` uses `fe9_host.exe` and kills only the process it started. Saves, references and
screenshots stay under `build/regress/` and are never committed.
