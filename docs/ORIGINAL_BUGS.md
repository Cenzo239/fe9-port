# Bugs in the original game code

The matching C reproduces `main.dol`, so it keeps the original's bugs. This file lists the ones
we know of, for the native port: what happens, when it triggers, and a suggested fix. A port
that wants to stay behaviour-identical (replays, RNG-sensitive code, save compatibility) can
keep them; a port that wants to be robust should apply the fixes, because on a PC most of these
read uninitialised stack or freed heap memory, which on the GameCube happened to hold something
harmless.

Only bugs that are visible in exact or equivalent code (or confirmed against the original asm)
are listed. Bugs that existed only in our m2c drafts and were fixed (MATCHING.md "Logic bugs
fixed in drafts", "real bugs fixed in N drafts") are not original bugs and are not here.

Status column: `exact` / `equiv` = the C is (instruction-)identical to the original, so the bug
is certainly in the game; `draft` = seen in a draft, checked against the asm where noted.

Search the source for `PORT NOTE` and `Original bugs kept` to find the in-code markers.

## Memory safety (crash or corruption on a PC)

| function | file | status | what happens | when | port fix |
|---|---|---|---|---|---|
| `fn_80143784` (`ItemLists::RemoveUnit` + `Erase` inlined) | `src/game/r80143784/fn_80143784.c` | equiv | `RemoveUnit` walks each of the 11 item lists with `it = it->next`; when an entry belongs to the unit it calls `Erase(it->val.item)`, which unlinks and frees that node (`fn_80144E34`). The loop then reads `next` from the freed node (use after free). `Erase` also searches all lists for the item and removes the first match, which need not be `it`. | Whenever a unit with items in the lists is removed/refreshed (the function is the "remove unit, re-add unit" update of a menu's item lists). On the GC the freed node's memory is still intact, so it works. | Save `next = it->next` before erasing (or use the iterator `erase` returns); erase `it` itself instead of searching by item. |
| `fn_80017C1C` (inline `EvalTrack`) | `src/game/r80016F40/fn_80017C1C.c` | equiv | Camera track evaluation: when `frame` is past the last key, the fall-through returns `k[count - 1].pos`, but `k` has already been advanced `count` times by the search loop, so it reads `keys[2 * count - 1]`, past the end of the key array. | Camera track (position or target) evaluated after its last key frame, e.g. a cutscene camera that keeps running after its track ends. | Use `keys[count - 1]` (the original pointer, not the advanced `k`). |
| `fn_801E080C` | `src/game/r801CCED4/fn_801E080C.c` | equiv | `m->cur = FindSave(m); lbl_80331FB8.id = m->cur->id;` with no null check: `FindSave` returns NULL when neither of the two save headers is valid or has a matching slot. | Called from the title/file menu (`fn_801D3D3C`, state 0x136) after the player confirms; the menu only gets there when a valid save exists, so it is latent. A corrupted or foreign save image that passes the earlier checks but not these would read address 0x63. | `if (m->cur != NULL)` before the copy (or keep the id unchanged). |
| `GPoseGetMtx` case 8 (GUtil.h inline), in `fn_80060BA4`, `fn_8006A930`, `fn_8006B39C`, `fn_80047B00`, `fn_8014EFB8`, `fn_8014E864` | `src/game/r8005F84C/fn_80060BA4.c`, `fn_8006A930.c`, `fn_8006B39C.c`; `src/fepor/auto/text_80047B00.c`, `text_8014E864.c` | exact (first four), equiv (`fn_8014EFB8`), draft (`fn_8014E864`) | Pose type 8 (quaternion): calls `C_QUATMtx(&pose->quat, rotM)`, which is matrix -> quaternion, with an uninitialised `rotM` as input; the result is written over the pose's quaternion/translation at +0x10. Then `rotM` (still uninitialised) is concatenated twice (`rot * rot * scale`), then the translation. The intent was clearly `C_QUATMtx`'s inverse (`PSMTXQuat(rotM, &quat)`) and a single concatenation. | Any actor/pose with rotation order 8. On the GC the stack slot held a previous matrix, so if type 8 is used at all it gives a wrong (but finite) transform and corrupts the pose. Probably unused by the shipped data; check the model files before deciding. | Build `rotM` with `PSMTXQuat(rotM, &pose->quat)`, do not write back into the pose, concatenate once: `m = trans * rot * scale`. |
| `GPoseGetMtx` default case (same functions) | same | exact | After `OSPanic`-style report (`fn_8006DA64("GUtil.h", 0xB8, ...)`, which returns in the retail build) it falls into the euler composition with uninitialised rotation matrices. | Pose type 0 or > 8 (invalid data only). | Return identity (or the last matrix) after reporting. |
| `fn_80140D98` (menu popup progress update; the same code is inlined at the end of `fn_80140E58`) | `src/fepor/auto/text_80140D98.c`, `text_80140E58.c` | exact | Reads the first entry of the popup's list (`size` at +0x34, head at +0x38) as `count ? head->next->data : NULL` and then dereferences it unconditionally (`+0x24` read, `+0x2C` write). The progress value written there is only set for mode (+0x40) 0 and 1; other modes write an uninitialised float. | Popup with an empty list (NULL dereference at 0x24 / 0x2C), or mode not 0/1. In `fn_80140E58` the list was just filled, so only the mode case applies there. | Return early when the list is empty; `default:` keep the old value (or 0). |
| `fn_80121A98` (talk log drawing, Z during a talk) | `src/fepor/auto/text_80121A98.c` | equiv | Heading lines (`-F*...`) are copied with `sprintf` into a 32-byte stack buffer; the first line of every log is the chapter title with 12 bytes of decoration around it, so each title over 19 characters overruns it (22 of the 31 English titles, "Prologue: Mercenaries" among them). A talk line that itself starts with `-F` and has no `*` gives `NULL + 1` as the string. | Log opened while the heading is among the 16 visible lines: early in a chapter's first talk, or scrolled to the top. On the console the overrun stays in unused stack words. | Done: 64-byte buffer (a log line has 63 characters at most) and a NULL check. |
| `fn_800351FC` (debug growth-rate dump) | `src/fepor/auto/text_80034FF0.c` (~line 463) | exact | Checks `arg2->class (+0x18C)` for NULL when adding the class growths, then calls `PrintGrowths(vals, arg2->class->growth)` without the check. | Debug console output only, with a unit whose class pointer is NULL. | Pass `NULL` (as the item line does) when the class is NULL. |

### `OSPanic` that returns (all exact)

The retail `fn_8006DA64(file, line, msg)` (the game's `OSPanic` wrapper) prints and RETURNS, so
code after a "can't happen" panic keeps running with whatever the switch left unset. The
GPoseGetMtx default case above is one instance; the others found:

| function | file | what is left unset | port fix |
|---|---|---|---|
| `fn_80067708` | `src/fepor/auto/text_80067708.c` | camera draw-list `head` on an unknown list kind (kinds 0-4 valid), then `*head` is read and written | return after the panic |
| `fn_8006785C` | `src/fepor/auto/text_8006785C.c` | same as `fn_80067708` (sibling) | return after the panic |
| `fn_8006C2A4` | `src/game/r8005F84C/fn_8006C2A4.c` | shape-list pointer `var_r27` for an index outside 0..2, then walked as a list | return after the panic |

`fn_80067708` and `fn_8006785C` also panic when the draw-list buffer overflows (`index > max`)
and then write the entry past the buffer anyway: a port should treat these panics as fatal or bail out.

## Wrong variable / logic slips

| function | file | status | what happens | when | port fix |
|---|---|---|---|---|---|
| `fn_80146D44` (sound volume fader) | `src/game/r80143784/fn_80146D44.c` | draft, confirmed in the asm (`stb r5, lbl_80367AF0` at 0x80146E60 / 0x80146E88) | The second fader (`AF3` current, `AF5` target, `AF4` previous) steps towards its target, but its clamp writes the target into the FIRST fader's current value `AF0` instead of `AF3`. | Never in practice: the values are integers stepped by 1 towards the target, so after `AF3 > AF5; AF3 -= 1` the clamp condition `AF3 < AF5` cannot be true (same for the upward branch). Dead code with a typo; it would only matter if the step size changed. | Clamp `lbl_80367AF3` (the second fader's own value), or drop the clamps. |
| `fn_80060BA4` second parent walk | `src/game/r8005F84C/fn_80060BA4.c` | exact | Walks the parent chain for the first non-null model (+0x40) and never uses the result. | Always; dead code, harmless. | Drop it. |

## Uninitialised values (harmless on the GC, undefined on a PC)

| function | file | status | what happens | when | port fix |
|---|---|---|---|---|---|
| `fn_8006CF60` (vertex morph) | `src/game/r8005F84C/fn_8006CF60.c` | exact | `prev` (previous morph key) is only set inside the key search loop; if the first key is already past the current frame, `prev` is read uninitialised for the interpolation weight and the source vertices. | Morph animation sampled before its first key (frame < key[0].frame). | Initialise `prev = next` (weight 0) or clamp the frame to the first key. |
| `fn_80249C1C` (sound bucket insert) | `src/fepor/auto/text_8024866C.c` | equiv | `node` / `head` are unset on the switch's default (`kind` not 0, 1, 2) and then dereferenced. | Never with the shipped callers (they pass 0 and 1). | `default: return;`. |
| `fn_8025A3A4` (MusyX voice setup) | `src/fepor/auto/text_8025A3A4.c` (also the copy in `text_80256000.c`) | draft, from the asm | One-shot samples: `loopStart` / `loopEnd` are set per sample format 0..6; for a format above 6 the original writes whatever the registers hold to the DSP loop registers. | Invalid sample format only (does not occur in the game data). | `default:` set both to the sample end (or 0). |
| `fn_800C8328` (value parser) | `src/fepor/auto/text_800C7F10.c` (copies in `text_800DFAE0.c`, `text_800E378C.c`, `text_800E81A0.c`, `text_80101F0C.c`) | draft, checked against the asm in round 40 | For index 0 of an int or float value, words 4..7 of the 32-byte result are copied from stack slots that are never written (marked with PORT NOTE comments). | Every int/float value parsed into slot 0. | Zero the temporary before the copy (or copy only words 0..3). |
| `fn_80107874` (map dispos loader) | `src/fepor/auto/text_80107874.c` | draft; MATCHING.md port-prep round 11 says the original leaves them uninitialised too | When the dispos data pointer `sp8` is 0, the unit count `n` and the flag `a` are never set; `n` then bounds the copy loop. The format-version switch (cases 2, 3, 4) also leaves `a`/`b` unset for other versions. | A map without a dispos block / unknown version. Re-check against the asm when porting (draft). | `n = 0` when `sp8 == 0`; `default:` a = 1, b = 0. |

## How this list was collected

- Notes in docs/MATCHING.md, docs/PORT_PREP.md and source comments (`PORT NOTE`, `Original bugs
  kept`, `as in the original`, `like the original`).
- `tools/uninit_check.py` (clang -Wuninitialized) over every non-wip `.c` file of src/game and
  src/fepor (round 40). Only warnings in exact/equivalent code were taken, each read against the
  C (which is instruction-identical to the original). 331 of 3,431 files do not get through clang
  (C++ regions, MWCC asm, the four 1 MB merged units) and are not covered; `.cpp` units are not
  covered at all. Warnings in drafts were not taken (most are draft bugs).
- Not yet done: a search for missing NULL checks beyond these (e.g. `count ? p : NULL` followed by
  an unconditional dereference, the `fn_80140D98` shape).

## Not bugs (looked suspicious, checked)

- `Impl_800C8DCC`, `fn_800C8F48`, `fn_800C93EC`, `fn_800C99A0` (tag `t`) and `fn_80143570`
  (`MenuSortTag tag`): uninitialised EMPTY structs passed by value (STL allocator/comparator tags);
  nothing is read.
- `fn_80091B38`: `z++; z--;` on an uninitialised local is a permuter device, not code the game
  depends on (z is assigned before its real use). See PORT_HACKS.md.
- `LoadQ5` / `LoadQ5x` (`fn_80063614.c`): the result register is set by inline `psq_l` asm, which
  clang cannot see.

- `fn_8016CD1C` passing a register-held slot to `fn_8001D2C8`: an implicit argument in our C,
  not an original bug (see PORT_PREP.md "Implicit arguments left for the port").
- Copies of empty tag structs (allocators, comparators passed by value) that clang reports as
  uninitialised.
- `fn_800C2EF8`, `fn_801CDE2C` read bytes through `volatile` pointers: a matching device, not a
  data race (see PORT_HACKS.md).
- `TRK_MINNOW_DOLPHIN/dolphin_trk.c` notes a "BUG" in the debugger stub: SDK/TRK code, not part
  of a port.
