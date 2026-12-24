# Win64 calling convention: `tools/port/win64_abi.py`

The game files declare many functions with a prototype other than the definition's. PowerPC,
Apple arm64 and SysV x86-64 (Linux) tolerate some of these differences. Windows x64 does not.
`tools/port/win64_abi.py` finds those declarations and gives their calls the definition's
slots. The model is the RD port's tool (fe10-decomp `tools/port/win64_abi.py`,
`docs/port/WINDOWS.md` 3.4).

The same check covers the calls of **host functions**: Dolphin SDK names (`GX*`, `OS*`,
`DVD*`, `PAD*`, `VI*`, `AX*`, `AI*`, `AR*`/`ARQ*`, `DSP*`, `CARD*`, `PSMTX*`/`C_MTX*`/`VEC*`,
`SI*`, `EXI*`, `THP*`, `GD*`, `GBA*`, ...) that the host defines (port/dol-extra, Aurora). The
first case found on Windows: the game declares
`void GXInitTexObj(void *, s32, u16, u16, u16, u32, u32, u32)`, and Aurora takes `GXTexFmt` (an
enum, 4 bytes) as the 5th argument. That argument goes on the stack, where the caller writes
only 2 bytes, so fmt arrived as `0x11000000`.

| case | declaration vs. definition | why Win64 breaks |
|---|---|---|
| (a) order | int and float parameters in another order (`fn_80071410(void *, void *, f32, f32)` for `(f32 x, f32 y, s32 a, u8 *u)`) | PowerPC, arm64 and SysV count int and float registers separately. Win64 has 4 shared positional slots (rcx/xmm0, rdx/xmm1, r8/xmm2, r9/xmm3), then the stack |
| (b) narrow argument | a parameter declared `u8`/`s16` where the definition takes a wider integer; from the 5th argument on, a 4-byte value where the definition takes 8 bytes | the caller may write only `cl`/`cx`; a stack slot keeps its upper half |
| (c) narrow result | defined returning `u8`/`s16`/`bool`..., declared returning `int`/`s32`/`M2C_UNK` | Win64 leaves the bits of `eax` above the value undefined; PowerPC code returns a full register |

## How it works

No source is edited. Only the Windows build uses the tool. `host_sources.py` calls
`apply_win64_abi()` when `sys.platform == 'win32'` or `FE9_TARGET_OS=windows`. On macOS and
Linux nothing runs, and `sources.cmake` stays byte-for-byte the same.

1. **Definitions.** The tool reads the text that is actually compiled: the host_tu.py TU
   (`build/port-host/tu/gen/...`) or the source. For each `fn_XXXXXXXX` it takes the definition
   that `host_link.py` will link, using the same rank table: `port/dol-extra` first, then the
   c_coverage.json file, then the split unit, then other copies, then `wip/`. `static`
   definitions are skipped.

   **Host functions.** An SDK name that no game file and no dol-extra file defines under its
   own name is resolved as the link does it (`gen_data.py` forwards unresolved names):
   - `fe9_<name>` in `port/dol-extra/*.cpp` (the GameCube-ABI shims, e.g. `fe9_GXInitTexObj`
     in `gx_aurora.cpp`);
   - otherwise Aurora's declaration in `<aurora>/include/dolphin/**`, unless
     `port/aurora/aurora_rename.h` renames the name to `aurora_<name>`;
   - `PS<name>` without its own definition: `C_<name>` (gen_data's paired-single forward);
   - declarations in `port/include`.

   That gives 1,003 host prototypes. Aurora is found through `$FE9_AURORA_DIR`, the
   `FE9_AURORA_DIR` of a configured `build/port-host` or `build/port-gfx`, or
   `~/Documents/Coding/RD decomp/deps/aurora`. The widths of the host typedefs come from the same
   headers: enums are 4 bytes, `GXBool` 1, callback typedefs and `Mtx`-style arrays are pointers.
   A name that Aurora only declares (no definition) ends in a stub; the macro is harmless there.
2. **Declarations.** It scans every declaration that is active on Windows. `TARGET_PC`,
   `_WIN32`, `__x86_64__` and `__cplusplus` count as defined; `__MWERKS__`, `__APPLE__` and
   `__aarch64__` do not; under any other condition both branches count. This covers file scope,
   block scope (the m2c drafts declare inside functions), declarations in the middle of a line,
   `extern "C"` and host_tu's `(s32 = 0, f32 = 0, ...)` form. Each one is compared with the
   definition. Declarations inside a struct/class body (members) are ignored.
3. **Copies.** A file with a mismatch is copied to `<build>/win64_abi/<path>`. Each declaration
   of an affected function is wrapped like this:

   ```c
   #undef fn_80071410
   #line 120 "src/..."
   extern "C" void fn_80071410(void *, void *, f32, f32);
   #define fn_80071410(...) (fe9_w64_c<FE9_W64_RET(fn_80071410), FE9_W64_ARGS(fn_80071410), FE9_W64_RET(fn_80071410), 0, \
       fe9_w64_list<float, float, fe9_w64_word, fe9_w64_word>, 2, 3, 0, 1>::callv(&fn_80071410, ##__VA_ARGS__))
   #line 120 "src/..."
   ```

   The helpers are in the generated `<build>/win64_abi/fe9_win64_abi.h`, which needs only
   `<type_traits>`. Each copy includes it at the top, inside `extern "C++" { }`. The helpers do
   four things:
   - They take the declared parameter types from `decltype(fn_X)`, so no type text is parsed.
   - They convert each argument to its declared type, exactly as the call did, and then to the
     definition's slot:
     - integers, pointers and structs of 1/2/4/8 bytes become a fully written 64-bit word;
     - 4-byte integers are zero-extended, so a GameCube address in an `int` does not become
       `0xFFFFFFFF8xxxxxxx`; narrower integers are extended according to their type;
     - floats and doubles become the definition's type;
     - other structs and references are passed by address, and the temporary lives until the
       call returns.
   - They call the function through a pointer of the definition's slot types. The list after
     the slot types gives, for each slot, the index of the declared argument that fills it;
     -1 means no argument, and the slot gets 0.
   - Arguments missing from the call (host_tu's `= 0` defaults) become 0. Extra arguments of a
     variadic declaration are passed on unchanged.

   When only the result is narrow (case c), the macro is simpler:
   `#define fn_X(...) ((FE9_W64_RET(fn_X))(unsigned char)(fn_X)(__VA_ARGS__))`. In case (a)
   or (b), the cast is added to the call when the result is also narrow.
   `#line` keeps every line of the copy at its original file and line. This was checked: the
   `lbl_`/`fn_` tokens of the original and of the copy keep the same presumed file and line.
4. **Headers.** Headers on the files' `-I` paths, with their subdirectories, are handled the
   same way. A header with a mismatch is copied, together with every header in its directory,
   to `<build>/win64_abi/hdr/<path from the checkout>`. Each `-I<root>` above such a copy gets
   `-I<build>/win64_abi/hdr/<root>` right in front of it, so `<dolphin/ar.h>` finds the copy;
   headers that were not copied are still found in the original root. A file that defines such
   a function gets `#define FE9_W64_DEF_<name>`, which keeps the macro out of its own
   definition. In the current tree 4 headers are rewritten (`include/dolphin/ar.h`,
   `include/dolphin/gx/GXPixel.h` and their `include/p2/Dolphin` twins), 89 headers are copied,
   and 950 game files get the extra `-I`.
5. **Output for CMake.** Copied files replace the original path in `FE9_HOST_SOURCES` and
   `FE9_HOST_FILE_OPTS`. Their per-file options get the header `-I` paths (if any) in front of
   the matching original roots and the original file's directory at the end. `sources.cmake` also gets
   `set(FE9_WIN64_ABI_INC <build>/win64_abi ...)`, which lists the helper and header
   directories. CMake needs nothing more because the per-file options already carry everything.
   The variable can still be added as a target include directory (as RD does); doing so changes
   nothing for files that are not copied.
   - On Windows, `sources.cmake` must be regenerated after a game source changes, because the
     copies are made from the TUs. RD adds a custom command to `port/CMakeLists.txt`
     (`OUTPUT sources.cmake`, `DEPENDS` on the game sources, `host_sources.py` and
     `win64_abi.py`). PoR's `port/CMakeLists.txt` was not touched here.

The tool also runs on its own, reading the selection from an existing `sources.cmake`:

```sh
python3 tools/port/win64_abi.py --sources build/port-host/sources.cmake --out-dir <dir> [--dry-run] [--audit] \
    [--check clang --check-flags '--target=x86_64-w64-mingw32 ...' -j 4]
```

`<dir>/win64_abi/report.tsv` lists every declaration it rewrote or skipped (file, line, function,
case, declaration, macro).

**Renamed declarations.** When one file declares a function in two different ways, host_tu.py
renames the later ones: `fn_X__h1(...) __asm__(HTU_SYM("fn_X"))`. Until 2026-12-24 the tool did not
see these, so their calls had no shim: 7 declarations with another order, 219 with a narrow
argument, 57 with a narrow result. Seen in the game on Windows only: the message box of
`fn_80176968` (text, x and y mixed up: an empty pink box in the wrong place, e.g. at the forge, Award
Exp and Skills) and the stat bonus of `fn_801377BC` / `fn_80137D74` (rows of orange digits in the Award
Exp window). They are now compared with the definition of `fn_X` and get a macro of their own.

## Results (tree a8526898 + this change, 3,570 selected files)

All functions: (a) 485 declarations [41 functions], (b) 4,581 [211], (c) 1,296 [93], skipped 3,
1,808 copied files. Game functions and host functions separately:

### Game functions (`fn_XXXXXXXX`)

| case | declarations | functions | files |
|---|---|---|---|
| (a) order | 388 | 32 | 207 |
| (b) narrow argument | 4,529 | 203 | 1,554 |
| — of these, narrow (`u8`/`s16` ... for a wider parameter) | 4,521 | 201 | |
| — of these, 4-byte value in an 8-byte stack slot (5th argument on) | 8 | 2 | |
| (c) narrow result only | 1,291 | 90 | 564 |
| (a)/(b) that also cast a narrow result | 3 | 2 | |
| skipped | 2 | 1 | 2 |

In total, 1,739 files are copied. The two skips are `fn_8000A174` in `text_80154C04.c` and
`text_8015BAA8.c`: a macro of the file itself (`TILE_DECLS_*`) declares it, and that macro body
would expand the shim.

**(a) order** (declared kinds -> defined kinds; I = int/pointer, F = float, D = double;
the number is how many declarations):

| function | declared -> defined | count | function | declared -> defined | count |
|---|---|---|---|---|---|
| fn_800067BC | IIFFFF -> IFFFF | 6 | fn_8007D044 | FFFFII -> IIFFFF | 4 |
| fn_80007770 | IFFFF -> FFFF | 1 | fn_800E4BE0 | IIFI -> IIIF | 2 |
| fn_80009C20 | IFFFFFFFF -> FFFFFFFF | 49 | fn_800E574C | IIFIIII -> IIIIIIF | 3 |
| fn_8000E7FC | IIIIIIFFFFF -> FFFFFIIIIII | 12 | fn_800E7C94 | IIFI -> IIIF | 1 |
| fn_800102BC | IIF -> IF | 3 | fn_80123034 | IIFFI -> IIIFF | 1 |
| fn_80010B78 | IFI -> IIF | 2 | fn_801232F4 | IIFF -> IFF | 1 |
| fn_80023068 | FFI -> IFF | 1 | fn_8012F154 | IIIIFF -> FFIIII | 28 |
| fn_800536B0 | FFF -> IFFF | 3 | fn_80130D34 | IIIIFF -> IIIFFI | 28 |
| fn_8005956C | FIIIIIII -> IIIIIIIF | 2 | fn_80147578 | IFFFI -> IIFFF | 4 |
| fn_80059EB8 | FIFI -> IIFF | 2 | fn_801547E4 | IIIIFIII -> IIIIIIIF | 2 |
| fn_80059F64 | IFFFF -> FFFF | 7 | fn_80167190 | IFF -> IIFF | 2 |
| fn_8005A028 | IIFFFF -> IFFFF | 3 | fn_8016758C | IIFFI -> IIIFF | 1 |
| fn_80071410 | IIFF -> FFII | 74 | fn_80176888 | FFII -> IIFF | 3 |
| fn_8007149C | IIFFII -> IIIIFF | 63 | fn_80238788 | F -> D | 1 |
| fn_80071740 | IIFF -> FFII | 76 | fn_8026386C | FFFFF -> IFFFFF | 1 |
| fn_8007CD08 | IFFFI -> IIFFF | 1 | fn_80263D30 | FFFFFF -> IFFFFFF | 1 |

Window drawing (`fn_80071410`, `fn_80071740`, `fn_8007149C`), `fn_80009C20` and the text
helpers `fn_8000E7FC`, `fn_8012F154` and `fn_80130D34` account for most sites.
`fn_80238788` (a `f32` passed to an `f64` parameter) is wrong on arm64 as well (s0 vs. d0).

**(b) 4-byte value in an 8-byte stack slot:** `fn_80059C2C` and `fn_80102810`. (The first
version also listed `fn_80062920`: its `Mtx m` is an array, so a pointer; `Mtx` is now known
as 8 bytes.)

**(b) narrow arguments** (201 functions, all listed in `report.tsv`). Most of them are the
string, sound and window helpers. They take `u8`/`s16` at the declaration and `s32`/`u32` at the
definition: `fn_8001019C` (formatted text), `fn_8000A174`, `fn_80261934` and the `fn_8025xxxx`/
`fn_8026xxxx` sound calls, the `fn_8014B2xx` window family, `fn_80037BBC`/`fn_80037BD0` and others.

**(c) narrow results** (90 functions). These are mostly unit/item getters in the
`fn_8003Axxx`/`fn_8003Bxxx` and `fn_800BCxxx` ranges, plus `fn_8005C6A0`, `fn_80092ADC`,
`fn_80147578` and others. On Linux, `host_link.py`'s narrow-return thunks cover the same
functions at the definition, for every caller. The casts here cover them at the call. The two
can be used together.

### Host functions (SDK names)

4,953 declarations of host functions in the selected files (302 names); 4,804 match their host
prototype. The others:

| case | declarations | functions | files |
|---|---|---|---|
| (a) order | 97 | 9 | 94 |
| (b) narrow argument | 52 | 8 | 48 |
| — of these, from the 5th argument on (stack slot) | 21 | 5 | |
| — of these, narrow in a register (arguments 1-4) | 31 | 3 | |
| (c) narrow result only | 5 | 3 | 4 |
| skipped | 1 | 1 | 1 |

Where the host prototype comes from: dol-extra `fe9_<name>` 97, Aurora 53, dol-extra under the
plain name 4.

- **(b) stack slots:** `GXInitTexObj` (`u16` fmt for `GXTexFmt`, 2 declarations in
  `text_80008C24.c`, `text_8000E7FC.c`), `GXSetFog` (`GXColor`, a 4-byte struct, for the
  shim's `uint64_t`, in the `GXPixel.h` headers), `ARQPostRequest` (`u32`/`s32` source for the
  shim's `uint64_t`, 15), `DVDReadAbsAsyncPrio` and `DVDReadAbsAsyncForBS` (`u32` callback).
- **(b) registers:** `GXSetScissor` (`u16`/`s16` for `u32`, 13), `DVDLowAudioBufferConfig`
  (`u8` for `BOOL`, 14), `PADControlMotor` (`u8` for `u32`, 4).
- **(a) order:** `GXInitTexObjLOD` (68: m2c forms with every parameter `s32`/`M2C_UNK`, or
  the floats last), `PSMTXRotRad` (15), `GXSetFog` (5), `C_MTXOrtho` (3), `C_MTXPerspective`
  (2), `GXProject`, `GXSetViewportJitter`, `GXInitLightSpot`, `GXInitLightDistAttn` (1 each).
  As for game functions, the macro gives each host slot the declared argument that arm64/SysV
  would give it. So Windows behaves like the Mac, including where the declaration itself is wrong
  (an all-`s32` `GXInitTexObjLOD`).
- **(c):** `GXGetTexObjWidth`, `GXGetTexObjHeight`, `GXGetTlutObjNumEntries` (the shim
  returns `u16`, the game declares `u32`).
- **skipped:** `GXSetFog` in `src/game/r8005F84C/fn_800661A8.c`, which defines a macro of the
  same name.

The rule is the same as for game functions: widen an integer argument when it is narrower than
the host's and either below 4 bytes or from the 5th argument on; cast the result when the
host's is narrow (also a 2-byte declaration of a 1-byte result). A declaration wider than the
host's parameter (`s32` for `u16`) is safe: the callee reads the low bits.

Generated macro (`text_8000E7FC.c`):

```c
#undef GXInitTexObj
#line 150 "src/fepor/auto/text_8000E7FC.c"
void GXInitTexObj(void *, s32, u16, u16, u16, u32, u32, u32);
#define GXInitTexObj(...) (fe9_w64_c<FE9_W64_RET(GXInitTexObj), FE9_W64_ARGS(GXInitTexObj), FE9_W64_RET(GXInitTexObj), 0, fe9_w64_list<fe9_w64_word, fe9_w64_word, fe9_w64_word, fe9_w64_word, fe9_w64_word, fe9_w64_word, fe9_w64_word, fe9_w64_word>, 0, 1, 2, 3, 4, 5, 6, 7>::callv(&GXInitTexObj, ##__VA_ARGS__))
#line 150 "src/fepor/auto/text_8000E7FC.c"
```

The call `GXInitTexObj(sp1C,sp18,*(u16 *)(font+0x1e),*(u16 *)(font+0x20),*(u16 *)(font+0x18),0,0,0)`
at `-O2`, x86_64-w64-mingw32:

```asm
# with the macro                       # without (the original declaration)
movzwl  30(%r8), %eax                  movzwl  24(%r8), %r10d
movzwl  32(%r8), %r9d                  movzwl  30(%r8), %eax
movzwl  24(%r8), %r8d                  movzwl  32(%r8), %r9d
movl    %edx, %edx                     movw    %r10w, 32(%rsp)   # fmt: 2 bytes
xorps   %xmm0, %xmm0                   movl    $0, 56(%rsp)
movups  %xmm0, 40(%rsp)                movl    $0, 48(%rsp)
movq    %r8, 32(%rsp)   # fmt: 8 bytes movl    $0, 40(%rsp)
movq    $0, 56(%rsp)                   movl    %eax, %r8d
movq    %rax, %r8                      callq   GXInitTexObj
callq   GXInitTexObj
```

With the macro the 5th slot (`32(%rsp)`) is written as a zero-extended 8-byte word. The
`gx_aurora.cpp` stopgap that masks fmt can stay or go.

## Not covered (estimates: `win64_abi.py --audit`)

| path | sites | notes |
|---|---|---|
| calls through function pointer types (typedefs, fields, parameters) | 5,768 pointer types; 59 have a narrow argument, 0 mix int and float; **8** calls go through those 59 | The callee's width is unknown. A pointer type with a narrow **result** is safe: 4,131 types such as `u8 (*filter)(void *)` |
| functions with a narrow result whose address is taken (script command handlers, callback tables) | **44** sites, 42 functions (mostly `fn_800B6DF0`..`fn_800BF0A8`, plus `fn_80127B50`, `fn_8016FDA4`, `fn_80173220`, `fn_80175924`) | These are called through `int` pointer types. On Linux, host_link's thunk or `FE9_RET8` handles them; Windows needs the same treatment (host_link.py) |
| calls through a cast pointer type `((R (*)(P))x)(..)` | 380; **15** with a narrow argument | |
| calls through a function word of game data (`fe9_p32` / `fe9_ld32` / `fe9_vslot`) | 102; 0 with a narrow argument or int/float mix | |
| virtual calls (`fe9_vcall` / `fe9_vcall_vt` dispatchers from vconv) | 796 distinct dispatchers: 43 with a narrow argument, 13 mixing int and float, 35 with 4+ arguments after `this`; **187** of 1,874 dispatcher calls use one of these | The slot's implementation is not known to the tool. RD hit this case on the forge price screen (`u8` 5th argument) |
| MWCC member pointers (`fe9_ptmf_call`) | **9** | Argument types come from the call site |
| macros | 2 declarations (above). Calls written inside game macros **are** covered, because they expand after the declaration. Calls written `(fn_X)(..)`: 0 | |
| `fe9_parg` parameters | 5,776 declarations: covered | `fe9_parg` holds one pointer, so it is passed as an 8-byte word like the pointer of the definition. The int-to-pointer conversion happens in its constructor, as before |
| a file that defines the function itself, while the link selects another copy with a different prototype | 1 (`fn_8003ACF8` in `text_8003833C.c`; the selected copy is in `text_8003A778.c`) | Calls inside that file keep its own prototype |
| declarations the regular expressions miss (several declarators in one statement, unusual return types) | not counted | `report.tsv` lists what was seen |
| **host → game callbacks** (DVD/CARD/ARQ/AI/DSP completion callbacks, `OSCreateThread`, alarm handlers, GX/VI callbacks) | 73 host functions take a callback; the game names 25 of them, 94 times in 31 files (declarations and calls) | The host calls a game function through its own prototype. This is safe while the game's callback takes parameters at least as wide as the host passes (`s32 result, void *block`). Not checked |
| host functions under other names | the 13 `__DVD*`/`__OS*` internals the game declares have no host prototype (stubs); MSL forwards (`printf`, `strstr`, `atof`, `atoi`, `acos`, `powl`, `sqrtl`, `fmodl`) are not compared | No narrow parameters there |
| host functions whose address the game takes (stored and called later) | 0 (no host name appears in the selected files other than as a call or declaration) | |

## Indirect calls of mismatched functions (vtables, tables, casts)

The macros only reach direct calls. This section lists every function reached indirectly
whose definition does not give Win64 the slots the indirect caller uses.

**How it was searched.**
- **Data:** every `.4byte fn_X` in the dtk split (`build/GFEE01/asm/**/*.s`). These are the
  words gen_data copies into the data image and `fe9_p32` maps back to host functions. Each
  hit gives an object (`.obj`) and a byte offset.
- **Source:** every use of a case-(a) name that is not a call or a declaration (casts,
  initialisers).
- **Calls through pointers:** `fe9_vcall`/`fe9_vcall_vt` dispatchers, `fe9_vslot` and
  `fe9_ptmf_call` sites.

**Case-(a) functions:** 32. Only 2 of them appear in data, and only 6 are named outside a
call. No `fe9_ptmf_call` site (9) or `fe9_vslot` site (2) passes a float. In all game data,
only `fn_8012F154` and `fn_80130D34` are reachable functions whose definition puts a float
before an int.

| function | definition | declarations | reached through | fix |
|---|---|---|---|---|
| `fn_8012F154` | `text_8012EF5C.c:209` `(f32 x, f32 y, void *, void *, s32, s32)` | 28 × `(void *, void *, fe9_parg, fe9_parg, f32, f32)` | slot 0x1C of 8 vtables: `lbl_802911A4`, `lbl_80291258`, `lbl_8029127C`, `lbl_802912F4`, `lbl_80291318`, `lbl_802913BC`, `lbl_802913E0`, `lbl_80291404`. Called by the `Drawer::row(void *, s32, s32, f32, f32)` dispatcher in `fn_8012EF5C` (PPC `bctrl` at 0x8012F0F8: r3 = this, r4, r5, r6, f1, f2) | rotate the **definition** to `(void *, void *, s32, s32, f32 x, f32 y)` (done on Windows) |
| `fn_80130D34` | `text_80130D34.c:243` `(Drawer_80130D34 *self, void *, s32, f32 x, f32 y, s32 arg3)` | 28 × `(void *, void *, s32, s32, f32, f32)` | slot 0x1C of `lbl_80291180`, same dispatcher | rotate the **definition** to `(self, void *, s32, s32 arg3, f32 x, f32 y)` |
| `fn_80130950` (not case a: its declarations agree with it) | `text_80130950.c:197` `(void *unused, void *, f32, f32)` | `(void *, void *, f32, f32)` | slot 0x1C of `lbl_8029115C`, same dispatcher: the floats arrive in slots 5-6, the definition reads xmm2/xmm3 | **pad** the definition: `(void *, void *, s32, s32, f32, f32)` |
| `fn_80023068`, `fn_800536B0` (2), `fn_80167190`, `fn_8026386C`, `fn_80263D30` | | | `((R (*)(..))fn_X)(..)` casts in `fn_8014CAD4.c`, `text_8012AC88.c`, `text_8019A7E8.c`, `text_800233D0.c`, `text_80263830.c`, `text_80263CF0.c` | none: each cast type has the definition's order |

**Why the definition is the side to change.**
- None of the three has a direct caller: no `bl` in the split, no call in `src/`. The
  dispatcher is the only caller.
- The rotation keeps the order of the ints among themselves and of the floats among
  themselves, and stays within 6 ints / 8 floats. So PowerPC, SysV and arm64 assign the same
  registers: Mac and Linux code is unchanged.
- Padding `fn_80130950` with two unused `s32` moves no register on those targets either
  (r5/r6, w2/w3, edx/ecx are not read).
- If a direct caller is added later, `win64_abi.py` gives it the definition's slots.
- The comments at both definitions say the float-first order was chosen to match MWCC's
  prologue copy schedule (the units are NonMatching). To keep that, put the host order under
  `#ifdef TARGET_PC`.

### The 13 vcall dispatchers that mix int and float arguments

**Method.** Vtables are the `.obj`s of the split that start with two zero words and hold
`fn_` words (538). For each dispatcher, the targets are the functions at its slot in the
vtables of its class family:
- the families come from functions shared at the same slot;
- they are cut down by the vtables named in the dispatcher's files;
- Drawer's family is the 10 vtables that share `fn_8012FE1C`/`fn_8012F274`.

"Prefix" means the target takes fewer arguments, with the same kinds in the same positions:
safe on Win64.

| dispatcher (file) | slot | kinds (this + args) | targets | Win64 |
|---|---|---|---|---|
| `TextIconInterface::v5(s32, u8 *, f32, f32, f32)` (`text_8000E7FC.c`) | 0x1C | IIIFFF | `fn_800113C4` IIIFFF (`lbl_80283948`, `lbl_80283EFC`) | match |
| `Window::draw` / `WindowDrawInterface::draw(s32, s32, void *, s32, s32, f32)` (302 files) | 0x20 | IIIIIIF | `fn_800E2B10` IIIIIIF (12 vtables); base entries `fn_800DB58C`, `fn_800DBF84`, `fn_800E8CEC` (I), `fn_800DFEFC` (III) | match / prefix |
| `Derived::v6(s32, s32, void *, u8, s32, f32)` (`text_800DB228.c`) | 0x20 | IIIIIIF | same | match |
| `Host::v6(s32, s32, String *, s32, s32, f32)` (`text_800DC7C4.c`) | 0x20 | IIIIIIF | same | match |
| `Win_8011CC38::DrawText(s32, s32, String, s32, s32, f32)` (`fn_8011CC38.c`) | 0x20 | IIIIIIF | `fn_800E2B10` (`lbl_8028FDD0`) | match |
| `ActorMotionInterface::Adjust(void *, f32, f32)` (15 files, never called) | 0x40 | IIFF | `fn_800DB7A4`, `fn_80116F84` IIFF; `fn_800E8DF0` IIF | match / prefix |
| `Obj::MoveTo(Vec, f32, f32)` (4 files, never called) | 0x40 | IIFF | same family | match / prefix |
| `Drawer::header(void *, f32, f32)` (`text_8012EF5C.c`) | 0x18 | IIFF | `fn_8012F274` IIFF (10 vtables) | match |
| **`Drawer::row(void *, s32, s32, f32, f32)`** (`text_8012EF5C.c`) | 0x1C | IIIIFF | `fn_8012F154` FFIIII (8), `fn_80130D34` IIIFFI (1), `fn_80130950` IIFF (1) | **3 mismatches** (table above) |
| `Drawer::Draw(void *, f32, f32)` (`text_8012F5CC.c`) | 0x14 | IIFF | `fn_8012FE1C` IIFF (10 vtables) | match |
| `Sub::v1(s32, s32, f32)` (`text_8013692C.c`) | 0x0C | IIIF | `fn_8013507C`, `fn_8013F038` (III), `fn_8017DF14` (I): no float parameter | prefix |
| `UiAnimatedSprite::draw(s32, s32, f32, f32, f32)` (195 files, 1 call in `text_8017D8CC.c`) | 0x30 | IIIFFF | `fn_8017D9D8` IIIFFF (`lbl_802918E0`, `lbl_80295478`) | match |
| `Camera::GetFov(s32, f32)` (`fn_80018F08.c`, never called) | 0x10 | IIF | no vtable found | — |

The slot scan also lists `fn_800DB99C` `(this, f32, f32, f32)` at slot 0x30 of the actor
vtables (`lbl_8028DED0` ...). It belongs to another hierarchy: those vtables are called at
0x30 through `(f32, f32, f32)` dispatchers such as `H::setPos2`, which match it.

## Checks (2026-12-18)

- **Copies on the Windows target.** All 1,808 copies, and the 876 other files that only get the
  header `-I` (2,684 in all), were compiled with
  `clang --target=x86_64-w64-mingw32 -fsyntax-only` and the game flags of `host_sources.py`
  (`-x c++ -std=gnu++17 -fno-rtti -funsigned-char -fms-extensions -fms-compatibility -include
  mwcc_compat.h ...`), plus the per-file options, `-mavx -mfma -ffp-contract=on
  -fno-stack-protector` and `-I port/include`. Result: all copies pass. 3 originals fail, the
  same way without the header copies (LLP64, not this tool): `fn_800B4C20.c` (`pp32<u8>[long
  long]` ambiguous), `fn_8011D118.cpp` and `fn_801D2FE4.c` (`operator new` with the game's
  4-byte `size_t`).
  - The Mac has no mingw sysroot. The check used Apple clang with `-nostdinc -nostdinc++`, the
    macOS SDK's libc++ and C headers, and a `__config_site` with vendor availability turned
    off. With those headers `uintptr_t` is `unsigned long`, 4 bytes on this target, as in the
    game's own typedef. The generated code does not use `uintptr_t`: its word type
    `fe9_w64_word` is `unsigned long long`.
- **Generated code.** Sample calls were compiled at `-O2` for x86_64-w64-mingw32 and the
  assembly was read:
  - order shim: floats in xmm0..3 and stack slot 4, ints in slots 5-10;
  - `u8` argument: `movzbl`; `s16`: `movswq`; `int -1`: `0xFFFFFFFF`;
  - 12-byte struct: passed by address;
  - missing default arguments: 0;
  - narrow result: `movzbl %al`;
  - `GXInitTexObj`: see above.
- **macOS unchanged.** With `FE9_TARGET_OS` unset, `host_sources.py` produces the same
  `sources.cmake` and `sources.tsv` before and after this change (`cmp`).
  `tools/port/host_build.sh --aurora .../deps/aurora --no-tu -j 4` (TUs from
  `host_tu.py check -j 4`) builds with 0 errors.

## Virtual calls that drop an argument (Yes / No windows)

The console often leaves an incoming argument in r4 for a virtual call, and the matching C calls
the virtual without it. On arm64 the value survives in x1 by luck. On x86-64 (Linux and Windows)
the vtable lookup overwrites the register. `fn_8013C814` lost the menu this way: `fn_8013CA68`
read the fade from a wrong address, got 0, and "Begin now? Yes / No" was never visible.

The item lists had the same fault: `fn_801439F0` / `fn_801435E0` ask slot 0x38 for the tab of an
item without passing the item, so on x86-64 every item of the convoy and of Antiques sat in one tab.

The host C must pass the value: `fe9_vcall<void>(obj, vptrOff, slot, fe9_r4)` under `TARGET_PC`
(`fe9_i2p(v)` for a pointer the C holds in 32 bits). Fixed: `fn_8013C814`, `fn_801FF50C`,
`fn_80201778`, `fn_8013D2E0`, `fn_8017AF30`, `fn_8013A5A0`, `fn_801439F0`, `fn_801435E0`,
`fn_8011BBA4`, `fn_8016ACA8`, `fn_80127F8C` (the last three: window sizes that depend on the menu).

A normal Mac test does not show this kind of mistake. Two checks do:

- **At run time:** `-DCMAKE_CXX_FLAGS=-DFE9_VCALL_POISON` (own build folder, `vcall.h`) fills the
  argument registers with a bad pointer before every virtual call. Run `regress.sh` with
  `FE9_REGRESS_BIN` on that build: a dropped pointer argument crashes at 0x5a5a000000005a5a.
- **Static:** `tools/port/vcallargs.py` compares the argument counts in that binary with the asm.
  Read every hit by hand, also those with a low share of callees that read the register. The first
  version of this fix skipped them as noise and missed the item tabs. Harmless kinds: r4 is the
  object itself, a leftover base address of a float load, or stale after an earlier call or loop turn.

Direct calls: `tools/port/passthru.py`.

## For the Windows build

- `include/fepor/common.h`, `include/fepor_new/common.h` and `include/libc/stdint.h` declare
  `typedef unsigned long uintptr_t`, which is **4 bytes** on Windows (LLP64) and conflicts with
  mingw's `<stdint.h>`. The copies do not depend on it.
- The narrow-result functions whose address is taken (above) need host_link's thunks, or
  `FE9_RET8`, on Windows too.
