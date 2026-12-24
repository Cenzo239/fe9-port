# P4: graphics through Aurora (GX -> WebGPU/Dawn -> Metal)

Status (2026-12-01): **first images**. The standalone GX test renders correctly, and `fe9_host`
built with Aurora shows the game's own boot screens in a Metal window or offscreen: the
health and safety warning ("Press any button to continue."), the Nintendo logo and the
Intelligent Systems logo, at 60 frames/s. After the IS logo the game loads
`window/progressive.tpl` and `Mess/videomode.m` and crashes in game code (`fn_80024398`,
see "Next").

Model: the RD port's P4 (fe10-decomp `port-plan`, `docs/port/P4_GFX.md`,
`port/rvl-extra/gx_aurora.cpp`), adapted to the GameCube SDK and PoR's link model.

## Setup and running

Aurora (MIT, github.com/encounter/aurora) is not vendored. The RD checkout
`<RD decomp>/deps/aurora` (commit f77492f with RD's six patches applied in its working tree;
copies in `port/aurora/patches/`) is built out of tree with `AURORA_RVL=OFF` (GameCube),
DVD/CARD/THP/RmlUi off. `port/aurora/aurora.cmake` points FetchContent at RD's already
fetched sources (`fe10-port/build/port-gfx/_deps`, override with `-DFE9_AURORA_DEPS=`); SDL3,
abseil, zstd, sqlite, libpng come from Homebrew. Nothing is downloaded.

Three patches come from PoR: 0008 (HD textures, see MODS.md) and 0009: a colour channel that takes
its colour from a vertex colour the format does not carry is opaque white, like in Dolphin. The
battle shadows need it: the characters' flattened copies are drawn into the EFB alpha, then
fn_80059A4C darkens the screen by that alpha with a quad without vertex colours. With Aurora's
(0, 0, 0, 0) the alpha test dropped the quad and battles had no ground shadows.

0010 (and 0011, see "Missing and stretched geometry while loading"): a frame waits for pipelines that are still being compiled. Aurora skipped
their draws, so on the first visit to a scene, with no pipeline cache yet, objects were missing for
some frames (prologue: Boyd's body after the camera cut to his attack).

```
# standalone check (no game): build/port-aurora
cmake -S port -B build/port-aurora -G Ninja -DFE9_AURORA_DIR="$HOME/Documents/Coding/RD decomp/deps/aurora"
ninja -C build/port-aurora fe9_gx_test
build/port-aurora/fe9_gx_test ../extracted/files build/port-aurora/gx_test.png   # FE9_GX_TEST_WINDOW=1: window

# the game: build/port-gfx (the headless build/port-host is unchanged, GX stays inert there)
tools/port/host_build.sh --aurora "$HOME/Documents/Coding/RD decomp/deps/aurora" [--no-tu] -j 8
FE9_GFX=metal FE9_AUDIO=off build/port-gfx/fe9_host ../extracted/files
```

`--no-tu` skips `host_tu.py` and uses the TUs in `build/port-host/tu` as they are (for a
build next to a running headless one).

| variable | effect |
|---|---|
| `FE9_GFX=metal` | SDL3 window, Metal (default **off**: Aurora not initialised, GX output dropped) |
| `FE9_GFX=offscreen[=WxH]` | Aurora headless surface, EFB 640x480 (or WxH), no window |
| `FE9_SHOT=N[,M..]`, `FE9_SHOT_DIR=dir` | EFB of frame N -> `dir/shot_N.png` (read back a few frames later) |
| `FE9_QUIT_FRAME=N` | leave at frame N (after pending shots) |
| `FE9_TRACE_FRAMES=1` | every 60 frames: pipe writes, GXBegin count, array sets |
| `FE9_TRACE_BEGIN=F` | every GXBegin from frame F with its caller |
| `FE9_TRACE_COLOR=F0[-F1]` | colour arguments (TEV/channel/copy clear) with caller, by address or by value |
| `FE9_AURORA_DEBUG=1` | Aurora debug log |
| `FE9_PAD_SCRIPT` | (pad_dol.cpp) scripted presses, e.g. `400:1000` = START past the warning |

Screenshots of game content stay in `build/` (never committed).

## Design

```
game code (clang)  --GX* / PSMTX* / VI* by SDK name-->  host_stubs.c forwards / direct links
   |  stores to 0xCC008000 (fault emulation os_min.cpp, or fe9/wgpipe.h)
   v
port/dol-extra/gx_aurora.cpp  fe9_<name> GameCube-ABI shims, fe9_wgpipe_write -> GXParam1u8/16/32
   |                          frame boundary (VIFlush), window pump, screenshots
   v
Aurora (aurora_gx/vi/mtx/core)  GX FIFO -> command processor -> WGSL pipelines -> Dawn -> Metal
```

* **Linking.** PoR's game objects reference the SDK by name (`GXSetArray`), not by address
  as in RD. `host_link.py --extern-libs` (from RD) counts Aurora's definitions as defined, so
  SDK names Aurora has link straight to it. Where the GameCube ABI differs, or where
  `port/dol-extra` already defines the name, `port/aurora/aurora_rename.h` (forced into every
  Aurora target and gx_aurora.cpp) renames Aurora's symbol to `aurora_<name>`; the game's
  reference becomes a stub and `gen_data.py` forwards it to `fe9_<name>` (existing rule).
  `PS*` -> `C_*` forwards (existing rule) give the matrix library.
* **GXTexObj / GXTlutObj**: 0x20 / 0xC bytes in GameCube-layout game objects, Aurora's are
  0x40 / 0x28: the game object holds a handle {magic, index, owner, generation} into host
  tables (RD scheme incl. copy-on-write and snapshots for copies taken before a re-init).
* **GXSetArray** (3 arguments) is deferred to the next `GXBegin`/`GXCallDisplayList` and
  passed to Aurora with a size (256 KiB cap, cut at the next array base and the end of MEM1)
  and big-endian data.
* **GXColor by address.** The PPC EABI passes structs by reference, so m2c drafts call
  `GXSetTevColor(id, &c)` through host prototypes taking `void*`. Shims for GXSetCopyClear,
  GXSetTevColor/S10/KColor, GXSetFog/FogColor, GXSetChanAmb/MatColor, GXInitLightColor take
  the register as 64 bits and dereference it when the high word is a window/host address
  (a by-value colour has a zero high word). Before this the warning screen was olive (the low
  bytes of a stack address used as the colour).
* **Not in Aurora, defined here**: GXInitFogAdjTable (SDK algorithm), GXGetFifoBase/Size,
  GXInitFifoBase (records base/size in the GameCube GXFifoObj), GXGetFifoPtrs (32-bit slots),
  GXGetOverflowCount, GXAbortFrame, GP/pixel metrics (zero), GXPeekZ (far plane, until a
  synchronous readback exists), PSMTX44Copy/Concat/MultVec, C_MTX44Inverse, and
  `fn_80202A18` = PSMTXMultVecSR (unnamed in symbols.txt; 0x54 bytes after PSMTXMultVec).
* **Kept from dol-extra**: render modes and framebuffer helpers (gx_min.cpp), draw sync /
  draw done (gx_min.cpp: the token is reached at once), VI timing (os_dol.cpp).
  gx_aurora.cpp hands Aurora the 640x480 mode (`aurora_VIConfigure(GXNtsc480IntDf)`), locks
  4:3 in the window.
* **Threads / VI**: `host_main.cpp` calls `fe9_gfx_init` on the process main thread before
  the game starts; with graphics on, `fe9_os_run_main` (os_dol.cpp) releases the CPU lock and
  pumps window events every 4 ms (`fe9_gfx_pump`; closing the window ends the process).
  `VIFlush` (game thread) calls `fe9_gfx_frame`: `aurora_end_frame` + `aurora_begin_frame`,
  screenshots. One mutex serialises the two. Hooks are weak defaults in os_dol.cpp, so the
  headless build is unaffected.

## GX coverage

`tools/port/sdk_calls.py --md`: PoR calls 122 GX, 34 MTX and 12 VI functions. In the Aurora
build (`build/port-gfx/hostgen/data_report.txt`) **none of them is a stub any more**:

| resolved by | count |
|---|---:|
| Aurora directly (same ABI) | ~92 GX + 4 PSVEC + the C_MTX set |
| gx_aurora.cpp `fe9_` shims (ABI differs) | 31 (texture/TLUT objects 15, colours 9, arrays/draw 3, fog adj table, FIFO 2) |
| gx_aurora.cpp, names Aurora lacks | 14 (FIFO getters, metrics, GXPeekZ, GXAbortFrame, 4x4 matrices, fn_80202A18) |
| PS* -> C_* forwards | 19 |
| dol-extra (gx_min.cpp / os_dol.cpp) | 7 GX (render modes, overscan, draw sync) + 12 VI |

Direct write-gather-pipe stores: `sdk_calls.py --fifo` counts 126 `lis rX,0xCC01` sites in game
code; on the host they reach `fe9_wgpipe_write` through the store-fault emulation (os_min.cpp)
or `fe9/wgpipe.h`. Boot screens: ~40 pipe writes and 2 GXBegin per frame.

Standalone test (`fe9_gx_test`, through the same shims as the game): vertex-coloured quad from
direct pipe stores, `etc/background1.tpl` (CMPR) with big-endian indexed positions,
`etc/cursor.tpl` (RGBA8) alpha-blended, a display list with an I8 texture: all correct.

## Next (ranked)

1. **Crash after the IS logo** in `fn_80024398` (game code, `fn_8000B344` <- `fn_8000C1CC`,
   process system) right after `window/progressive.tpl` and `Mess/videomode.m` load (bad
   pointer 0x8029b69c8029b648: two 32-bit words read as one 64-bit pointer). Game-side (P3b).
2. **Fade overlay colour is red** (IS logo tinted): `text_8008A32C.c` stores the fade colour as
   `*(u32*)(obj + 0x40) = 0xFF / -1` and `text_8008A5AC.c` writes the alpha byte at +0x43; on
   the little-endian host the u32 lands as (FF,00,00,a). Needs a `TARGET_PC` big-endian store
   in the game source (same class: any u32 store into a GXColor).
3. `GXPeekZ` (map cursor picking) needs a synchronous EFB z readback (Aurora's readback is
   asynchronous; RD left it inert too).
4. Array sizes are estimated (256 KiB cap); maps and models may need RD's heap-block bound
   (`gameHeapRest`) once 3D scenes are reached. Arrays the host fills natively (skinning) would
   need little-endian uploads.
5. Pad input from Aurora/SDL (keyboard, controllers) replacing pad_dol.cpp's script; app shell
   (P6). Aurora's first frames drop draws while pipelines compile (`AuroraSetDrawsBlocking` for
   tests).

## Round 2 (2026-12-02, P4 model rendering): Aurora build to the base screen and chapter 1 talk

Fixed:

* **Silent SIGABRT after `window/ctrlinfo.cms`**: `fn_80047B00` (model culling) used a 3x4 matrix
  stack buffer as 4x4 (`PSMTX44Concat` / `PSMTX44MultVec`); the host stack protector aborted
  through `abort_with_reason` (no signal handler, no output). Buffer 0x40 bytes, bottom row 0 0 0 1.
  The crash handler is reinstalled after Aurora init and checked every 30 frames, and writes a
  first line with `write(2)`.
* **Game thread hang in map setup**: `GXBeginDisplayList` got a 32-bit game address (callers
  declare the allocator's result as a pointer); the display list writes faulted inside the
  write-gather fault handler. Shimmed (`fe9_GXBeginDisplayList`, hostPtr).
* **"indexed XF load from unmapped array 24"**: not display lists or matrix arrays but lost
  vertex bytes. Stores to `0xCC008000` through non-volatile pointers (`*(f32 *)0xCC008000 = x;`,
  `u8 *wg = 0xCC010000`): clang keeps only the last store of a run (fn_80059C2C wrote 5 of 64
  bytes, fn_800113C4 20 of 24 bytes per vertex); the FIFO then parsed vertex bytes as commands
  (0x38 = LOAD_INDX_D = array 24). `host_tu.py` pass `wgpipe-volatile` + two volatile pointers.
* GX resource id tables (texmap / texcoord / texmtx / fog type, `lbl_80285E70`..`F08`) in host
  order (`data_layouts.txt`): `GXLoadTexObj` got map 0x01000000.
* `hostPtr` accepts game addresses sign-extended through s32.
* Base menu -> Manage: m2c vtable calls read the vptr word as 8 bytes (`*obj`) or the slot of a
  nested `M2C_FIELD(M2C_FIELD(o, s8 **, 4), T (**)(..), off)` as 8 bytes (`host_tu.py`: the nested
  slot expansion now runs to a fixpoint; seven drafts read `*obj` through `FE9_VPD`).

Debug switches: `FE9_GX_INLINE=1` (Aurora processes GX on the game thread), `FE9_TRACE_DL=F`
(display list calls from frame F), `FE9_TRACE_TEX=1` (texture / TLUT / CI setup and loads), and
an Aurora fatal prints the last 4096 draws with caller and pipe bytes per vertex (a draw whose
byte count does not match its format is the culprit).

State: a Dolphin save loads into the **base screen** (base menu, background, Manage submenu
rendered correctly, 4:3); **chapter 1's opening talk** renders (portraits, text boxes, names).

Open:
1. Face portraits: the eye / mouth parts (CI8 + RGB5A3 TLUT, 81/79/22/14 entries, texmap 1,
   `fn_800117B0`) draw as black boxes. Data and palette look right (indices < entries, palette
   big-endian); `fe9_GXLoadTlut` now rebinds CI textures loaded before their palette (no change).
   Next: the TEV stages of the face draw.
2. Intermittent stalls (game thread and retraces stop, sometimes at the file menu, both with and
   without `FE9_NO_PREEMPT`): one capture showed the game thread waiting on a mutex in the
   preemption handler. Not reproducible on demand; `hangdbg`-style attach + alias symbolisation
   is the way to catch it.
3. The base submenu cursor sits on the parent menu and A does not enter "Award Exp".
4. Chapter 1 stops at the player phase (crash in `fe9_game_main`, P3) before the map is shown.

### Round 3 (2026-12-02): the intermittent stalls, face layers, base submenu

* **Stalls fixed** (`fe9_p32`, endian.h): 32-bit values of host functions and host globals are
  their image-alias addresses (`os_min.cpp aliasImage`); `fe9_p32` turned them into window
  pointers, so game code called through such a function pointer executed in the alias mapping,
  called the OS layer there and locked `gCpu` / `gTimerMx` / `gPostMx` at their alias
  addresses. The kernel keys pthread mutex waits by address: a wait through one mapping and the
  unlock through the other never met, and the game thread slept for good (game thread in
  `_pthread_mutex_firstfit_lock_wait`, frames at 0x5000xxxxxxxx; it looked like a preemption
  problem because the OS code was reached through the alias). `fe9_p32` now returns the real
  image address for alias values. Stress (`stress.sh`: save-load path, preemption on): 8 of 8
  runs complete; before, a stall within three runs.
* Face blink / mouth layers (still black boxes): they are CI8 textures (24x32, 32x24, 48x24,
  16x16; RGB5A3 palettes of 14-142 entries, indices below the entry count) set up by
  `fn_8006EBC4` and drawn by the sprite renderer `fn_80009728` with flags 0x10-0x13: no 0x8000
  ("load the TLUT") and TLUT index 0xFF, i.e. drawn without a palette; no `GXLoadTlut` happens in
  the whole talk scene. The state setter with a TLUT (`fn_8000A03C`) is never called; the CI
  path of the icon / status-panel classes (`fn_8005AC24` [0x40], `fn_80009EB0`) is not the face
  path. Next: find the portrait class that draws the layers (Face/*.cms) and why its CI flag
  is lost. Fixed on the way: texture / TLUT objects handed over as 32-bit values are found by
  their window address (`objPtr`), and the tinted palette copy of `fn_8005A79C` reads from the
  virtual address and keeps the palette big-endian.
* Base submenu: the submenu has the focus (d-pad moves between "Award Exp" and "Skills"); A
  does nothing (no disc read, no stub call). The hand cursor sits left of the submenu (probably
  right). Next: the item's action / enabled check of the menu class.

### Round 4 (2026-12-02): face layers resolved, base submenu narrowed

* **Face eye / mouth layers render** after the P3 commits on `port-game` up to `9e4e3884`
  (FID records converted, `face/facedata.bin` records to host order in `fn_8007C408`, static-bss
  FaceResMan cache): the part draws now get flags 0x8011 with their TLUTs loaded, and the chapter
  1 opening talk shows complete portraits (new-game path, frame 3000; checked by screenshot). No
  GX-side change was needed; the `objPtr` / TLUT rebinding of round 3 stays.
* **Base submenu A** (exact state): the base menu is process `E_Menu` (loop `fn_80024768`) with
  six `E_MenuItem` children; "Manage" opens a second `E_Menu` (two items) and the parent is
  locked (lk 1). In `fn_80024768`, A arrives as bit 0 of the controller's `v14(menu)` result and
  then calls the item's action `(*(item+0x34))->v15(menu, item)` (item from `fn_8000B908(id)`).
  Traced: the A on "Manage" goes through this path (item id 9, action object 0x803392D0, vtable
  0x80291EAC, v15 = `fn_80025570`), but the A in the submenu never reaches it: the submenu's
  `v14` returns no bit 0 (d-pad moves still work). Next: the submenu controller's vtable (the
  `+0x3C` object of the second `E_Menu`) and its `v14`: which pad word / repeat mask it reads
  and whether a 32-bit slot or the press-edge state of the parent's A press is lost. The hand
  cursor position in the submenu is probably the same controller's item offset.
* Not started (pause): opening the unit and item screens with a loaded save.

### Round 5 (2026-12-02): base submenus, Outfit, save slot titles

* **Base Manage -> Award Exp / Skills opens** (`861249e7`). The A press did reach the item
  action (`fn_8016A834` / `fn_8016A8C4`: `lbl_802EF4C8[8] = 0x80/0x81`, BasesProc goto label 5),
  but the new screen process (`lbl_80297C14`) ended on its first command: its command words
  were still big-endian. dtk reads the group-2 jump word 0x80011200 as `fn_800111FC+0x4`, the
  relocation made `is_proc_script` reject the object, and gen_data only swapped its pointer
  words. `gen_data.py script_false_relocs`: a relocation at a command position into a function
  (non-zero addend) that parses as a command is a command word (also `lbl_8028F814`,
  `lbl_8029A164`, `lbl_80294604`). Behind it: `fn_8013692C` (constructor, returns this in r3),
  the MWCC virtual member pointers `lbl_80291848` / `lbl_80291A68` (`{delta, vtable offset,
  vptr offset}`, dispatched by hand in `fn_8013577C` / `fn_8013A5A0`), `fn_8013EBD8` (virtual
  +0x14 without this), `fn_80136F2C` (iterators by reference), window frame part table
  `lbl_80277488` (data_layouts).
* **Base Outfit opens** (`5e56ac71`): unit select and the item command menu (Trade / List /
  Convoy / Equip / ...). host_tu.py slot32 pass (map agent's file, small addition): a raw
  vtable call `((R (*)(A))(*(void ***)o)[N])(..)` now reads the 32-bit code address and goes
  through `fe9_wii2fn` (it indexed 8-byte entries); the `TARGET` macro of three widget drafts
  reads 32-bit slots (the slot pass does not reach macro bodies).
* **Save slot list chapter titles** (`11b1900f`): the title table `lbl_80299A78` {s32 id, name,
  image} in host order (data_layouts). Layout `1` keeps a string pool that code declares u16 in
  disc byte order (`lbl_8026CD08`, item row formats).
* Open: the item list of the Outfit item window and the data panels of the Award Exp screen
  stay empty. For the item window (`fn_80163228`, vtable `lbl_80293B30`) the rows are drawn:
  `fn_8008D510` issues the item name text and icon at window-relative (20, 12), the window
  matrix is translation (32, 132), scale 1, z 500 (`fn_8013F54C`), scissor (34, 134)-(294, 402),
  and the text trace shows the strings reaching `fn_80007124`, but nothing appears over the
  window background. Next: depth / draw order of the row sprites against the window
  background (`fn_8008BBF8`) in Aurora, or the sprite state flags 0x13 (`fn_8000A174`).
  Also open: other no-argument virtual calls of the widget drafts (`fn_8013DAD8`,
  `fn_8013D85C` +0x4C) and `*(((void **)fe9_p32(..)))` reads of 8 bytes from 32-bit slot
  arrays in the generated TUs (e.g. text_8009A0A4, text_80198CA4).

### Round 6 (2026-12-02): base unit screens with a loaded save

Checked by screenshot with a loaded save: Outfit (unit select, item command menu, item list),
Manage -> Award Exp (unit list, class / level / HP panel, personal data, weapon levels, Mov /
Wt / Con), the unit Status screen (page 1: header, personal data, combat values, items) and the
Base Data unit list.

* **Invisible widget rows** (`6a5f358a`): `fn_8013F3D0` (window frame) passes `&sp8` to
  `fn_8013F748`, which writes a point {x, y}; the draft had `sp8` / `spA` as two locals, so the
  window y went elsewhere on the host stack. Every widget drawn after its frame (item rows, the
  Award Exp panels, the help bar) kept x but lost the y translation and fell outside its
  scissor. Now one `s16 pt[2]` under TARGET_PC.
* **Status screen stall** (`0a1e3277`): the string pool `lbl_8026E3C0` ("window/back.cms") had a
  2-byte dtk access hint, gen_data emitted it in 2-byte host order ("iwdnwob/ca.kmc"), DVDOpen
  failed and `fn_8005D474` waited forever for the load (game thread in OSYieldThread). Layout
  `1` for it and three more string pools of the same kind.
* `fn_8007DD78` (Status): the skill entry of `fn_80105C5C` is an s32 game address; dereferenced
  raw it went through the fault rebase, and the rebase handler also rewrote the register that
  held `arg0`'s 32-bit slot value (it rebases every register within 16 MB of the faulting
  base), so the next slot read added the window twice (0xA000xxxxxxxx). Converted with
  `fe9_i2p` in that function. Making `fn_80019DF0` / `fn_80105C5C` return window pointers
  globally was tried and dropped (it stalled the game in the base). The register sweep of the
  rebase handler (os_min.cpp `rebaseFault`) is a general hazard for code that keeps 32-bit slot
  values in registers.
* Base Data unit list: `fn_800C2BA8` / `fn_800C2C84` / `fn_800C2D60` take their table as an s32;
  the sign-extended register-offset load was not rebased. Converted with `fe9_p32`.
* `fn_8013D85C` / `fn_8013DAD8`: the virtual at +0x4C gets r3-r5 (the draft called it without
  arguments).
* `-funsigned-char` for the game TUs (MWCC builds with `-char unsigned`) was tried and reverted:
  the new-game path then crashed in the save code (`fn_801E379C`, null save buffer); host code
  and drafts rely on signed char somewhere. Worth a targeted look later.
* Open: Status pages 2/3; map sprites of the Base Data list (only the first rows have one);
  `fn_80088D0C` reads the unit's status bits as `*(u16 *)(unit + 0x1A4)` (big-endian bit
  positions; zero with this save). Generated TUs that read 8 bytes from 32-bit slot arrays
  (`*(((void **)fe9_p32(..)))`, `(((void **)fe9_p32(..)))[i]`, about 40 sites, e.g. widget
  "target" reads `(*(void ***)(o + 0x38))[2]` in text_80138E58 / 80132CFC / 8013577C /
  80139E88 / 801CC094) are reported for a generic host_tu rule.

### Round 7 (2026-12-02): fault rebase, unsigned char, Status page 2 (paused)

* **Fault rebase** (`2ccd9421`, os_min.cpp `rebaseFault`): in game code (pc inside the host
  image) only the base / index register of the faulting load/store is rewritten; the sweep over
  every register within 16 MB of the address stays for system library code (strcpy and friends
  derive their pointers before the first access; without the sweep a raw strcpy faulted at
  window + 0x7ffffffc). The sweep had hidden at least one raw-pointer bug: `fn_80140B04`
  (`s32 f(s32 p) { return p + 4; }`, called as a pointer function) now returns the window
  pointer; its raw result never met the window end node of `fn_80140E58`'s list walk and the
  base hung. About 126 functions are defined returning an int and declared returning a pointer
  somewhere (scan: definition vs declarations in src/); callers that only dereference survive
  through the rebase, callers that compare the result with window pointers do not.
* **-funsigned-char** (`3facb02a`): on, together with `-DNO_ANSI_KEYWORDS`. With
  -fms-compatibility a C TU has no `__STDC__`; the macOS SDK's sys/cdefs.h then does
  `#define signed __signed` and `typedef signed char s8` became plain char, so with unsigned
  char every s8 of the C TUs was unsigned (the earlier new-game save crash). A compile of all
  3563 game TUs both ways (assembly diff) leaves seven C++ TUs with real plain-char use
  (text_8005DB40, 800C96F8, 80135084, 8019F2D0, 8019F688, 80198CA4, 80256000), console
  behaviour now.
* Standard runs (scratchpad `std.sh` / `pp.sh`): new game to the chapter 1 talk and to the
  player phase (FE9_AUDIO=null, EID_PHASEPLAYER read), save load to Outfit, Award Exp, Status
  and the Base Data unit list: all pass, rebase counts as before.
* `fn_80088D0C` / `fn_8007D270` read the unit's status bit pair at +0x1A4 big-endian
  (`fe9_ld16`; the bytes are written byte by byte, console order). Same pattern still native
  in text_801A8F80, 801A601C, 800AD24C, 800AA134, 800DFAE0 / 800E378C / 80101F0C / 800FE8E8,
  800233D0, 8002846C (not changed; zero with the test save).
* Status screen: R (keyboard W) turns to page 2 (Build, Type, Skill with capacity and skills
  render). Open: on page 2 the Weapon Level panel draws its weapon icon and rank over the panel
  title (y offset lost, probably another two-locals point like `fn_8013F3D0`); page 3 not
  reached yet (a second R did not change page in the last run, unverified); map sprites of the
  unit list rows beyond the first few.
* Mov 20: `fn_80037AB8` (reached only from the debug action `fn_800A1D00`) sets every bonus so
  the totals equal the caps (Mov bonus = 20 - class Mov, Lck = 40); the loaded units show
  exactly those values (Mov bonus 13 with class Mov 7, Lck 40), and the bonus byte comes from
  the save stream (`fn_8003BA80`, `fn_8017A9DC`). So the save itself carries maxed stats; not
  compared in Dolphin.

### Round 8 (2026-12-02): move range, Status pages, status bits

* **Move-range spikes** (`c18541da`): the tiles are drawn by `fn_8004A2EC` (not `fn_80049E24`,
  which is the textured overlay), a NonMatching draft that wrote the second and third vertex of
  both quads with x and y swapped. Now in the original order ((x, y+1-m), (x+m, y+1-m),
  (x, y+1), (x+m, y+1), m the animated margin). Checked on the chapter 1 tutorial move range
  (blue tiles with the orange attack border). Heights (`fn_8002300C`) were fine.
  Repro: scratchpad `bin/mv.sh` (FE9_AUDIO=null, FE9_PAD_REPEAT=30, REPEAT_UNTIL=40000 spams A
  through the tutorial; the move range is on screen around frames 4200-4500 there; frame
  numbers vary between runs).
* **Status page 2** (`b5a1c70f`): the weapon level grid's f32 row offsets (`lbl_8026C814`) were
  big-endian: data_layouts.txt entries did not apply to objects that gen_data had classified as
  C strings (f32 0x42200000 = "B "). gen_data now lets a layout win; added `lbl_8026C814`,
  `lbl_8026C824`, `lbl_8026C848`, `lbl_8026CD50`.
* Status pages turn with the d-pad / stick left-right (`fn_80085...` input handler: repeat
  masks 0x02000002 / 0x01000001; up/down = previous / next unit). Page 3 (attribute,
  biorhythm, bonus) draws; open there: the biorhythm curve shows only its marker (the line is
  missing) and the support list panel is empty.
* **Unit status bits** (`49317dee`): all native u16 reads of unit+0x1A4 are big-endian now.
* Base Data list map sprites: the rows' text comes from `fn_8012EF5C` (columns 1..n); the unit
  sprites are the unit models that the map does not draw either (map agent, unit models), so
  this is left to that work.
* Standard runs after this round pass (status, unit list, Award Exp, new game, player phase).
  One Outfit run under heavy machine load (load average 35, another build running) stopped
  completely at frame ~3490 (retraces and game frames both stopped, no crash); the rerun
  passed. Not reproduced yet; `bin/stallbt.sh` only fires when VIFlush stops, a retrace stop
  needs a variant that attaches anyway.

### Round 9 (2026-12-02): the stall under load, Status page 3, rebase hot spots

* **Stall under load** (`f4d53993`): caught with lldb in 2 of 4 parallel save-load runs next to
  6 busy loops (scratchpad `bin/outn.sh` + `bin/stall2.sh`, which fires when retraces *or*
  game frames stop). The sound thread spun in MusyX `fn_802625F8` waiting for a free ARQ ring
  slot inside the AI DMA callback (`fn_802632DC`, interrupt context, which calls
  OSEnableInterrupts and runs the synth frame). The slots come back in ARQ completion
  callbacks, which `poll()` never delivered while `gInIrq` was set, so the CPU never left the
  handler and nothing else (retraces included) ran. os_dol.cpp now delivers nested interrupts
  when a handler has enabled interrupts again, as the console does; `deliver()` restores the
  outer handler's state; `resched()` still does nothing inside a handler. 12 of 12 parallel runs
  under the same load pass afterwards.
* **Status page 3** (`d5b50785`): the biorhythm curve draws. `fn_801660C4` declared
  `f64 sin(f32)`: the host passes the float in s0, sin reads d0. Open: the big right panel of
  page 3 stays empty; the five page-3 draw functions (`fn_8007F7F8`: attribute, biorhythm,
  `fn_8007E764` affinity line, `fn_8007E2C4` support bonus = 0 / 0 / 0 / 0, grid) do not draw a
  list there, so it is either another process or empty in this save; not found yet.
* **Rebases** (FE9_TRACE_REBASE=count, Outfit after a save load, first 80 s): 1.16 M -> 0.35 M.
  - `fn_8000D354` (resource hash lookup, 31 %): walked the chain through raw 32-bit node
    addresses and indexed the buckets as 8-byte pointers (also a correctness bug: lookups
    went to the wrong bucket); host version with 32-bit buckets, returns the value as a window
    address (low half = value).
  - `fn_8000E7FC` (text renderer, 32 %): colour and string pointers come in as ints; converted
    once (`fe9_i2p`).
  - MusyX voice array `lbl_803689A8` (s32 slot) in text_8025EF0C: `FE9_VOICES` converts it.
  - texture sheet helpers `fn_8006EDD8` (returns a window pointer), `fn_8006ECCC`,
    `fn_8006EBC4` (sheet argument converted once).
  On the map (60-90k/s) the top sites are the skinning code `fn_8006B39C` (C_MTXConcat /
  C_VECSubtract on raw matrix / vector pointers, 3.8 M of 6.8 M in the profile), then MusyX,
  `fn_80063614` / `fn_80061A08` / `fn_80068D84` / `fn_80069354` / `fn_80060664` (model
  renderer): left to the map agent (unit models) and reported as patterns.

### Round 10 (2026-12-02, paused)

* GX pipe stores as calls (host_tu `wgpipe-call`, fe9/wgpipe.h) and the measurements of the
  packaged app: docs/port/P7_APP.md round 2 (59.5 fps instead of 24-50 on the new-game path).
* Status page 3 support panel: not found yet (see round 9).

### Round 11 (2026-12-02): support panel, rebase hot spots on the map

* Status page 3 support panel (`fn_8007DFE0`): empty because the partner count of the person's
  RelianceData block (FE8Data.bin, person +0x50, count word at +4) is big-endian file data and
  `fn_8003701C` read it natively (low byte 0). Read through `fe9_ld32` there, in the
  `fn_800368C8` init loop and in both loops of `fn_80036B20` (same pattern as `REL_COUNT` in
  text_8003B69C.c); `fn_80036FD0` no longer round-trips the table pointer through s32. The
  panel now lists partners with affinity icon and rank.
* Fault rebases (`FE9_TRACE_REBASE=count`, chapter 1 map, player phase): ~29k/s before, ~5k/s
  after. Causes, all converted at the source under TARGET_PC:
  - draw-list callbacks `fn_8006CA68/8C/B0(s32 node)` handed the node to `fn_8006C2A4` as a
    sign-extended 32-bit address: every node read below it (`fn_800605E0` and friends,
    `fn_8006C748`) faulted once per draw;
  - s32 game addresses used as pointers: matrix palette / camera in `fn_8006A930` and
    `fn_8006B39C` (PSMTXConcat / PSVECSubtract / `fn_80067FDC()`), animation tables in
    `fn_80061A08` / `fn_80063614`, the material TEV block in `fn_8006C2A4` -> `fn_80068D84`,
    the texture table in `fn_80069354`, the animation context in `fn_80064BBC`;
  - script interpreter opcode tables (`fn_8000B850`, `fn_8000C1CC`, `fn_8000B344`): a load
    fault plus a jump fault per command; now `fe9_p32` on the table word (Wii text addresses
    -> host function, image-alias values -> the real function);
  - font object vtable slots in `fn_8000E7FC` (`FE9_VT`), the resource hash chain in
    `fn_8000D2BC`, the bus clock reads `*(u32 *)0x800000F8` in `fn_8025A3A4` (per voice) and
    `fn_8026367C`.
  Base Status screens: ~3x fewer rebases (`fn_8000E7FC` vtable slots were the top site).
* Remaining top sites on the map (each <300/s): `fn_800717EC`, `fn_800B1BFC` / `fn_800B1C54`
  (`(u32)base + off` stores), `fn_8000CAF0` (one more opcode-table dispatch),
  `fn_800AF0B4` / `fn_800AECC0` (VI callback, `lbl_80317338 + 0xF8` table),
  `fn_800BDD08` (event flags), `fe9_aux_fx_host`.
* Framebuffer size: PoR's render modes (`lbl_8028D91C` / `lbl_8028D958`, chosen in
  `fn_800DFAE0` -> `fn_8006DA98`) are 608x448 EFB / XFB, viXOrigin 27 / viWidth 666,
  viYOrigin 16: the VI widens the picture and centres it vertically. Aurora's framebuffer stayed
  at 640x480, so every frame (and the THP movies, drawn at ((608 - w) / 2, (448 - h) / 2) in a
  608x448 ortho) filled only its top-left 608x448 with black bands right and bottom.
  `VIConfigure` (os_dol.cpp) now passes fbWidth / efbHeight to `fe9_gfx_vi_mode`
  (gx_aurora.cpp), which configures Aurora with that EFB size; the 4:3 lock scales it to the
  window, as Dolphin shows the XFB. `FE9_TRACE_FRAMES=1` logs the mode.
* The "movie stall" (VIFlush stuck while retraces go on, seen with movies on because the
  input script then lands on Restart Chapter instead of Load) was not the movie: Restart
  Chapter requests ~70 unit packs with DVDReadAsync in a row. Host reads are instant, so all
  completions ran in one interrupt delivery and the file cache's 64-slot work ring
  (`fn_8005E070` -> loader thread `fn_8005BE48`) wrapped before the loader ran; the lost entries
  never got flag 0x2000 and the main thread waited in `fn_8005D474` forever. dvd_dol.cpp now
  delivers async completions one after another from a pacing thread (0.2 ms + len / 64 MB/s
  each); `FE9_DVD_INSTANT=1` restores the old behaviour. Checked with movies on: title idle ->
  opening movie -> title (and the next attract loop), new game to the chapter 1 map with A only
  and with START presses (movies skipped), the save-load script (Restart Chapter path) in the
  host build and in the app.

### Round 12 (2026-12-03, paused): texture handles, EFB copies, colours, battle pairs

Done (commits on `port`):
* Deterministic texture / TLUT handles (1a0d9b66): an object stores {magic, index, key}, the
  key a hash of the init parameters (full host pointers; LOD / filter setters chain the
  modified object's key), interned in a deque. Identical inits give identical bytes, so the
  game's byte-compare caches (Prim2D state cache `fn_80007898`) hit; the fn_8006ECCC memo
  workaround is reverted (8d50efe5): C19-C23 snow bases clean, crash rate 0/96.
  Full inits do not look the old contents up; zeroed objects ("no texture") map silently to
  an empty entry.
* `fe9_GXCopyTex` (372b03e2): Aurora names an EFB copy by its destination pointer and finds
  it from `GXInitTexObj`'s widened data pointer; the game passed the 32-bit address, so no
  copy texture was ever found (map backdrop fn_800599D0 -> fn_8005956C, fn_8004D688's
  minimap, battle copies: banding, glyph rows, Conditions panel noise).
* Colours: Prim2D text gradient c1 in memory byte order (`fn_80009008`, 1ae47043: unit
  header / status texts); unit ring colours `lbl_8026AAD8` as disc bytes (435a4422).
* Level-up '+N' quad (a139838d): `fn_801B484C` passed fn_80007818's y1 / u1 swapped (green
  streaks).
* Terrain window name ('Plain', NOT committed): drafts declare the game's text printers
  `fn_8001019C` / `fn_8001003C` with the format as a variadic argument (Apple arm64 passes it
  on the stack; `fn_8009B028`'s terrain name was never drawn) or with values as named ones.
  Patch: port-dev-scripts/host_tu_va_decl.patch (`VA_FIXED` += both, game functions padded up
  to the format; 13 TUs change). Verified: 'Plain' drawn (Dolphin pair moverange), regress all
  PASS except the new newgame_chap1 (SIGSEGV under fn_80151D50 -> fn_80053658, one of the 13
  TUs); the A/B run without the patch was stopped by the pause. Next: rerun newgame_chap1
  without the patch; if it passes, find what the patch changes in text_80151D50.c.
* Debug: `FE9_TRACE_COPY`, `FE9_TRACE_LOADTEX=N` (texture loads of frame N),
  `FE9_DUMP_TEXDIR=DIR` (raw texels of those loads), `FE9_TRACE_COLOR=a-b` (colour setters).

Open, with what is known (Dolphin battle pairs: decomp-dolphin/build/dolphin-ref/anim/pairs,
Boyd b_15840..b_16560, Greil / level-up g_29580..g_30300):
1. Close-up battle cameras lose the ground, trees, sky and Ike (Boyd close-ups): flat grey
   floor, backdrop only; the wide shots draw them (ground brighter / less fog than Dolphin).
   Not a texture problem (the floor textures are loaded); most likely game-side culling /
   clip / camera setup for the close-up cameras.
2. Right HP panel: the 600x224 RGB5A3 HUD sheet decodes correctly (4 faction panels 2x2, then
   small panels and bars). The right panel samples (269..537, 135..202) - the bar strip -
   instead of the blue panel (269..537, 1..68): a wrong sprite / row index (row 2 instead of
   row 0), so its "doubled bars" are the bar strip. Next: find the HUD layout code; quads are
   not built with fn_80007838 (backtrace hook caught nothing); fn_8000770C is the next hook.
3. Boyd's brown name plate missing; level-up header plate truncated + background (re-check
   after a139838d).
4. Item wheel: the black disc is correct (a green "A" disc drawn as a black silhouette, black
   in Dolphin too). Its CMPR arrows and CI8 weapon icons (drawn after it in the same Prim2D
   group; textures present, quads emitted) do not show. Not a depth tie: a test build with
   Prim2D's z compare ALWAYS changed nothing.
5. talk_prologue: the map ground is black while trees / units draw (SSIM 0.32).
6. C11 Conditions: the "Other" faction label reads "未設定" (not checked against Dolphin).
7. End-turn full-screen noise (late agent): same EFB-copy textures as the Conditions panel,
   expected fixed by 372b03e2, not re-run.

Pairs: `tools/port/dolphin_ref.py scen newgame --only port` with the Dolphin frames
symlinked into build/dolphin-ref/newgame/dolphin. Latest SSIM: tutorial 0.73, ike_cursor 0.80,
ike_status 0.82, itemmenu 0.85, demo_1..5 0.86-0.91, talk_prologue 0.32 (black ground),
enemy_1 / enemy_3 0.35 / 0.52 (timeline drift). Helpers outside git:
port-dev-scripts/bin (ngt2.sh, battle3.sh, tuport.sh), port-dev-scripts/cond.py.

### Note (2026-12-13, graphics agent): item menu weapon triangle, talk name plates

* **Weapon triangle (round 13 item 2, "item wheel")**: fixed. The disc is a 56x56 CMPR quad
  and was always right; the three weapon icons and the yellow arrows are drawn by fn_80070F54
  (icons through fn_8005AC24 -> fn_8005A79C -> fn_8000770C on the 768x216 icon sheet, arrows
  through fn_800717EC). Both take their numbers from lbl_8026BB08, a rodata template of 7
  string pointers followed by s32 icon ids [2][3] and arrow offsets x[9] / y[9] that the
  function copies word by word. gen_data emitted it as a GameCube-layout mixed object (pointer
  words host order, the rest disc bytes), so the ids came out 0x10000000.. (texcoord t ~2e8,
  off the sheet) and the arrow positions had 0x2000xxxx-style high halves (off screen). Fix:
  `lbl_8026BB08  4` in data_layouts.txt. Dolphin pair (newgame item menu, state-tied program
  replayed from FE9_PAD_LOG): the triangle matches. A scan of the other rodata mixed objects
  not in data_layouts found no second template of this shape (the rest are process scripts).
* **Talk name plates "faint"**: not reproducible on port 5a846548. Measured against Dolphin,
  frame by frame (plate region mean colour): the prologue map talks (Mist / Ike / Greil /
  Boyd, fade-in at the same frame and the same colour 78.8/44.0/25.3 vs 78.5/43.7/25.3), the
  tutorial's Anna plate, Mist's battle quote (opaque for ~40 frames on both, 80.4/48.5/26.8
  vs 80.1/48.5/27.4) and the late save's pre-chapter event talk. The faint plates of the
  2026-12-03/04 pairs (b_16140, newgame itemmenu) are gone; reverting a477a10a's colour
  layouts did not bring them back, so the fix came with one of the other colour / narrowread
  changes of that week (not bisected).
* regress `newgame_ui`: Ike's plate and the item menu, with screen-region compares (`crops`,
  a fifth of full size): the weapon triangle region scores ~35 without the fix, 0-4 with it.

### Note (2026-12-09, map agent): Support screen done

The Support screen items of round 13 item 1 are fixed on port (sprites, "no units" box, scroll
bar, Conv left; header already right): see P3_GAME.md round 22. The scroll bar was a host ABI
issue in the UI point helpers (fn_8013FC28 / fn_8013FBDC / fn_8013FBC8), which every nested window
position goes through (fn_8013F748): other screens with windows inside windows may have changed
too (regress unchanged).

### Round 13 (2026-12-08, paused): HUD, trail, narrowread, Support traces

Done (on `port`): battle HUD frame tables lbl_8028DA94 / lbl_8028DAA4 (right HP panel, enemy
name plate) and 8 more narrowread objects (f9723b4e); weapon trail spline fn_800581A4 (green
triangles over map battles, 5f09ef08); level-up '+N' / header plate (a139838d, 5e4cbc13);
terrain name via VA_FIXED (abad337a); narrowread u32 list: colour words copied and read
byte-wise, s16 pair / cells (250a70c6; newgame pairs tutorial 0.73 -> 0.85, enemyphase
0.66 -> 0.75). Tools: tools/port/narrowread.py (BE objects read wide / host words read
narrow), tools/port/bitfix_skips.py. Work happens in the decomp-gfx worktree (branch
port-gfx), verified commits are cherry-picked onto port.

Open, next steps:
1. Support screen (base_support pairs): message box top-left and pink (Dolphin: middle, tan),
   "Select a unit." header missing, tall scroll bar inside the list, map sprites in a row at
   the top, "Conv left" 5 vs 0. Dolphin oracle (decomp-dolphin dolphin_ref.py run --gdb; command
   files in port-dev-scripts/oracle/) traced the console's node creators at the Support screen:
   fn_8001019C (text), fn_80152010 (list rows: x 0xA, y 0x18 + 0x20 k, w 0xCA, f1 1.8),
   fn_80139084, fn_8005A79C (affinity icons, sheet lbl_802F0308: x 0x10, y 3 + 0x20 k),
   fn_8010A998, fn_8017D9D8, fn_80154138 / fn_80153190 (called from fn_8016533C's v8 / v3:
   window). Next: the same functions' arguments on the port (lldb breakpoints were too slow under
   load; prefer FE9_MEMDUMP at the Support frame + the Dolphin MEM1 dump, find the "no units"
   window object by its rect (Dolphin about x 20..360, y 180..260) and compare its fields).
2. Item wheel: CMPR arrows / CI8 icons after the black disc not drawn; not a depth tie.
3. Battle close-ups (map agent), talk_prologue black ground, talk name plates dim ("Anna").
4. save_outfit reference: base town lighting changed with lbl_8026B75C (light direction);
   no Dolphin view of that scene yet.

### Note (2026-12-19): atlas bleed of 2D sprites above 1x (talk window seam)

* Symptom: at high internal resolutions (2880x2160) the big talk window had a thin
  see-through vertical line in the middle of its blue panel. The panel is two quads of
  window/talk2.tpl (496x152 CMPR, panel u 0..304, columns 304..307 transparent): the left
  half u 0 -> 304 and the mirrored right half u 304 -> 0, meeting at x 304 of the 608-wide EFB.
  Bilinear filtering: at 1x every pixel centre samples a texel centre; at 4.7x the outermost
  pixels sample within half a texel of u 304 and blend in the transparent column.
* Path: the 2D draw list (fn_80007B04 & co.) -> fn_80009728 (texture state: flags & 3 = 0
  normalised UVs, 1 texel UVs with a 1/size texture matrix) -> fn_80009008 (node types 1-3:
  textured quads, UVs at node + 0x18 / 0x28 / 0x38 / 0x48).
* Fix (TARGET_PC blocks in src/fepor/auto/text_80008C24.c, helpers in gx_aurora.cpp):
  fn_80009728 reports the UV mode (`fe9_sprite_uv_mode`); fn_80009008 reads the UVs of types
  1-3 through `fe9_sprite_uv_fix`, which moves each UV edge that lies inside the texture (not
  at 0 or the full size) toward the opposite edge by d = 0.5 (1 - 1/s) / k texels (s = EFB
  scale over the game's frame buffer, refreshed per frame; k = 1x pixels per texel), so the
  outermost sample sits where it sits at 1x. Edges at the texture border keep their UVs. Up to
  s 1.1 (the default 640x480 surface, 1.05) nothing changes: bit-identical output. Weak no-op
  fallbacks in gx_min.cpp for builds without Aurora. `FE9_TRACE_SPRITE_UV=N` logs the textured
  quads of frame N with their old / new UVs.
* Affects every draw-list sprite cut from an atlas: the talk windows and small talk bubbles
  (frame pieces), HP bars and the digit sheet of the map battle window, level-up arrows and
  stat plates. Text glyphs (type 5, fn_80008C24) and other renderers are untouched.

### Note (2026-12-24): lines around the eyes and mouth of portraits with 4x MSAA

* Symptom (player report, original textures, 4x MSAA, internal resolution "Window"): thin lines
  around the eyes of the portraits in talks, one between the eyes, some at the mouth. With
  anti-aliasing off there are none.
* Cause: a portrait is a base with see-through holes, and the eyes / mouth are separate quads drawn
  exactly over the holes (talk: fn_8007A524 eyes, fn_8007A8D8 mouth;
  elsewhere fn_8007B4D8, fn_8007B1C4). At a scale that is not whole, a hole ends inside
  a pixel. MSAA covers that pixel only in part with the eyes' quad, but the base's texture is read
  once, at the pixel's centre: the hole. The rest of the pixel shows the background.
* Fix: these four functions mark the quad (`fe9_node_over_hole`, free byte +7 of the draw-list node).
  With MSAA `snapQuad` in gx_aurora.cpp (called from `fe9_sprite_uv_fix`) moves its edges to pixel
  edges, by less than one pixel, and the UVs with them, so it covers the same pixels as without MSAA.
  fn_80009008 calls `fe9_wide_node_draw` first now, since the 16:9 move is part of the pixel
  position. Snapping every quad was tried: where pixel centres fall exactly between two texels it
  changed which row of a nearest-filtered texture is read, so only the parts are moved.

## Missing and stretched geometry while loading (2026-12-22)

Report from a Windows tester: "when stuff is being loaded in, you can have a lot of missing geometry and vertex
explosions". GPU, version, mods and scene of the tester are unknown. The code is shared, so Mac and Linux are affected too.

**Missing geometry: reproduced and fixed.** Patch 0010 let a frame wait at most 0.5 s for pipelines that are still
being compiled, on one compiler thread; after that the draws were skipped again. With an empty cache (first start, new
version, new GPU driver) a new scene needs more: the first Chapter 14 map scene lost 7891 and 7688 draws in two frames,
Chapter 12 about 585 (i7-13700, RTX 4080); with compiles made four times slower the gaps spread over more frames.
Regression runs share a filled cache and never showed it. Patch 0011: up to four compiler threads, and the frame waits
until the pipeline is there. The picture stands still instead, once per new scene.

**Stretched geometry: mechanism found and closed, not seen on screen here.** Aurora reads vertex arrays, matrices and
textures on its FIFO thread, a little after the game issued the draw. The game frees models in the middle of a frame
while such draws are still queued. Seen with a delayed FIFO thread: the chapter restart (a 1 MB block with 23 vertex
arrays, no mods), opening the unit list with battle models, battle scenes. In every such frame captured
(Chapter 4 with restart, prologue battles) the picture was black or intact, so nothing was visible. In Radiant Dawn the same fault stretched triangles across the screen. Now every
free of the game's heap (fn_800C53B0) and every new heap (fn_800C4F30, fn_800C50FC) waits for the draws issued so far
(`fe9_gfx_mem_free`, `AuroraGXWaitDraws`, patch 0012) and forgets the array bases in the block.

Patch 0013 is a precaution: merged draws no longer grow past 65535 vertices (16-bit indices); not observed.

`FE9_CACHE_DIR=DIR` puts the pipeline and shader caches there: an empty folder is a first start.

### Note (2026-12-24): brightness, depth readback, rewritten textures (EXACT_COMPARE.md, second pass)

* `GXSetCopyFilter`: the game changes the seven filter weights for Options, Screen, Bright. Their sum / 64 is
  a gain on the presented picture (`port/aurora/patches/0014-display-brightness.patch`; every system has to
  build Aurora with it). EFB pictures (`shot`) do not show it.
* `GXPeekZ` returns the depth of a frame or two earlier from Aurora's readback stream, and the far plane while
  nothing was read back or with MSAA.
* A texture the CPU writes again at the same address needs `fe9_tex_rewritten(ptr)`, or Aurora keeps the old
  upload (fog of war).
