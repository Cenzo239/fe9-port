# Drafts of the port against the original code

The port compiles about 680 functions whose C is not byte-exact (`draft` / `equiv`). They were
compared with the original function in `main.dol`, one by one:

* A PowerPC interpreter runs the original and the MWCC object of the port's C on the same random
  memory and arguments. Calls are not executed: each one is recorded with its arguments and gets the
  same invented result on both sides. The recorded calls, the memory written and the result must agree.
* The inputs are steered: a branch seen only one way is flipped by changing the memory word, call
  result or argument behind its compare. Where this gets stuck, inputs are mutated at random and kept
  when they reach a new branch.

The comparison sees the MWCC view, so code under `#if TARGET_PC` is not covered, and neither is
anything only the host does differently (byte order, pointer sizes, integer and float arguments
swapped in a variadic call; the format strings were checked separately). The generated host sources
were also searched for uninitialised variables (`-Wconditional-uninitialized`).

Both instruction limits matter: when only one side reaches its limit, or the common part of the calls
of two unfinished runs differs, the function has to be read (this is how the endless loop and the
stale pointer below were found).

## Deviations fixed

| Function | Was | Original |
|---|---|---|
| fn_8010C244 | AI, choice of the healing item: distance measured with the weaker item after a swap | with the stronger one |
| fn_800F3BA4 | AI movement: inverted flag test | `(flags & 2) \|\| (unit + 0x254 & 0x03000000)` |
| fn_8010E3F0 | AI: last argument of fn_800FB96C missing, garbage on the host | 0 |
| fn_8017C4BC | bonus EXP, "all the way down": did nothing at exactly 100 EXP | lowers first, then tests for 100 |
| fn_80196AD0 | bar for more than 40 units (`Gauge` with `left` 1): only drawn above 40 | first part always drawn, up to 40 |
| fn_8015DE0C | window frame: background inset at the top and bottom | inset at the left and right |
| fn_801AF6BC | forge shop, A on the empty row: position asked with the wrong object | struct return, list as `this` |
| fn_80163228 | item window: argument missing in the first virtual call | passed on |
| fn_801EE0C8 | class change: new model preloaded only if an old one existed | always preloaded |
| fn_8012497C | map weather: strength computed once | follows the wind every frame |
| fn_8024946C | sound: volume update needed two flags at once | either one is enough |
| fn_801C85E0 | screen position settings (Options, Screen, A): drawing the first number never ended, the game closed with a crash report | ends after the last digit |
| fn_80247358 | sequencer: tempo events of songs with a section table read through a stale pointer (no effect with the disc's data: of the 104 songs in `gcfesnd.slib` three have a section table and two others a tempo list, none has both) | through the cursor of the section |
| fn_800C2EF8 | forge: blank name returned 1 | 0 |
| fn_800D5DB0 | battle records: in-place insert of n copies read past the source | n times the same record |
| fn_8009D95C, fn_8009B900 | debug displays: arguments swapped / drawing order | |
| fn_8010B30C | byte read of a table word, right on a little-endian host only | reads the word |

Differences that are not deviations: uninitialised registers in unreachable `default` cases, the
order of calls without side effects, dead argument registers of virtual calls.

## Host differences found while testing the fixes in the game

The comparison above cannot see these: the C is exact, only the host build behaved differently.

| Where | Was | Now |
|---|---|---|
| fn_8010F52C, fn_8010F670, fn_8010F7B4 (AI: which staff, on whom) | the staff table holds 32-bit game addresses and was compared with host pointers: on the Mac no staff was ever found and **enemies never used one**. The window base is 0 on Windows and Linux, so it worked there | addresses converted (`fe9_p32`), the unit filter stays a full pointer, the wrappers fn_8010EF34 / EF54 / D364 / CAAC return the result |
| fn_8010B30C (AI table lbl_80273B30 {skill, handler}) | skill id in disc byte order, handler called as a raw word | word layout in `data_layouts.txt`, handler converted |
| unit + 0x1A4, bits 9..7 = sleep (`fe9/status.h`) | the only status that crosses a byte border: written and read as a host word, so **Sleep turned into poison and berserk** (bytes `e0 01` instead of `02 00`) on every system | big-endian access everywhere (set, clear, count down, icons, AI, battle) |
| fn_800D6C1C, fn_801743B4, fn_8017AACC, fn_80180E2C, fn_80181354, fn_80181DF0 | the same kind of comparison: a raw 32-bit address with a pointer (Mac only) | converted |

A raw address may be loaded and stored through (rebased at the fault, P3_BOOT.md 1) but never compared.
The last group was found with clang-query (`==` / `!=` with an integer-to-pointer cast on one side) and a
search for variables set from such a cast.

## Tested in the game against 0.3.0

| Function | Situation | 0.3.0 | now |
|---|---|---|---|
| fn_801C85E0 | Options -> Screen (`options_screen`) | crash | works |
| fn_8017C4BC | bonus EXP, down at exactly 100 | stays | goes down |
| fn_8010C244 | chapter 19, laguz with 3 of 35 HP, Elixir and Vulnerary | Vulnerary, 13 HP | Elixir, 35 HP |
| fn_801AF6BC | forge, "Convoy" before chapter 9 (`base_forge_convoy`) | crash | "There is no supply convoy" |
| fn_800C2EF8 | forge, name unchanged or empty | name in green like a changed one | white |
| AI staffs | chapter 29, two priests | nothing | Fortify heals over 30 units, Sleep is cast (`enemy_staff`) |
| fn_800F3BA4 | chapter 25, stunned unit with the boulder script | same result | same result (the branch differs, a stunned unit cannot move) |
| fn_801EE0C8 | chapter 17, class change of Jill | same files loaded | same; only the time of the preload can differ |
| fn_8015DE0C, fn_80163228 | sell and shop windows | same picture | same picture |
| fn_8012497C | chapters 19 and 21, sandstorm / rain | strength constant there | same |
| fn_8024946C | all scenarios | update skipped when only the controller flag is set | runs; not compared by ear |
| fn_800D5DB0 | all callers insert one record | same | same |
| fn_8010E3F0 | the Fortify cast above (on the Mac it was never reached before) | | works |

Without effect with the game's data: fn_80247358 (see above) and fn_80196AD0 (no `Gauge` in `zdbx.cmp`
has `left` 1). fn_8009D95C and fn_8009B900 only run with debug flags and were not tested in the game.

## Second pass: the whole game, by kind of fault

The first pass compared the drafts. The second one looked at everything the port compiles, also at functions
whose C is exact, for the faults only a 64-bit little-endian host can have. Each part was searched with its own
scripts and read by hand: values packed into words and bit fields, globals (unit size, stride, pointer width), files
read from the disc, calls whose caller and callee disagree about the parameters, SDK / library replacements, graphics
data, the pointer-to-code tables, and again the drafts that call through function pointers.

### Fixed

"All" means Mac, Linux and Windows.

| Where | Was | Systems |
|---|---|---|
| `ai_data.cpp`, `TBL_MAP*` | the patrol routes were read in disc byte order: the guards of chapter 10 never moved | all |
| fn_801C332C, fn_801C2AD0 (`soundroom.bin`) | Sound Room: crash on Left at the first picture, 8 of 21 pictures black | all |
| fn_801F676C, fn_801F690C (result of a trial map) | one 64-bit argument passed as two: crash on the result screen | all |
| fn_8002626C, fn_800233D0 | the command Roar wrote the wrong byte: no effect on the target | all |
| fn_80121A98 | talk log: lines in the Ancient Language 4 units too low | all |
| fn_8018BAC8 | wing sound of pegasus and wyvern riders on the map mixed up | all |
| fn_8017D52C / fn_8013CD90 | bonus EXP: struct passed by value | Linux |
| fn_800A70DC (unit window) | remaining sleep turns missing | all |
| fn_8000E7FC | text codes #X and #Y swapped | all |
| fn_801CD940 | forge, name window: weapon icon missing | all |
| fn_800381EC and its callers | staff on several units: healing above 127 became negative and set the HP to 0 | Linux, Windows |
| `lbl_80278DE0`, `lbl_8036B520`..`B53C` | unit sizes in `data_layouts.txt`: stepping aside on the map, colours of the lines on the world map | all |
| `lbl_80298768` .. `lbl_80299788` (16 route tables) | world map: the coordinates of the travel routes were read in disc byte order, no route was drawn in any chapter | all |
| fn_80123D1C | rain on the map: vertices in host order, no streaks | all |
| fn_800C19E8, fn_800C1360 | fog of war: texture words in host order, and the changed texture was not uploaded again | all |
| `GXPeekZ` | always "far": the lens flare in battles shone through everything. Now read from the depth buffer (with MSAA still "far") | all |
| fn_8016632C | 16:9: the flare was placed for 4:3 | all |
| `GXSetCopyFilter` | Options, Screen, Bright did nothing. Now a gain on the presented picture (`0014-display-brightness.patch`) | all |
| fn_8004CACC, fn_801517F4 | float and double mixed between caller and callee: unit shadows, dragon breath | all |
| `__ieee754_pow` / `sqrt` / `fmod` | returned their first argument | Linux |
| `musyx_fx.cpp` | reverb started 100 ms late (the console's pre-delay is one sample) | all |
| `os_dol.cpp` | sound mode Mono lost at the next start; clock in UTC; `%s` with a null pointer printed "(null)" | all |

Further, smaller fixes of this pass that could not be shown in the game yet are on the branch `exact-compare-2`.

### Left as it is

The text of the fatal error report (the port has its own crash report), further items of the developer menus, and the
integer prototypes of `GXInitTexObjLOD`, which have no effect.

## Third pass: running port and original side by side

This time both programs ran from the same state: the original's machine code in an interpreter on the port's memory
(combat, sound, script commands), in an offline emulator (menus, saves, file data) or in Dolphin (enemy phases).
Calls, results, memory and random numbers were compared. What was found:

### Fixed

| Where | Was | Systems |
|---|---|---|
| `lbl_80272EE4` .. `lbl_80278BA8` (13 templates of a test fight) | stored as words, read as bytes: no enemy saw the danger of a cell when it chose where to stand and whom to attack | all |
| fn_80100284 | two pointer arrays in one declaration kept 8-byte pointers: enemy thieves never opened a chest | all |
| `rebaseFault` (os_min.cpp) | a save changed weapon levels: bow EXP 128 or 129 without magic or staff levels gave thunder level 80. memcpy / memmove / memcmp now get rebased arguments | Mac |
| `convert` (save_fmt.cpp) | the record of a cleared game in the slot of a deleted file stayed in host order: Extras gone after two deletes and a restart | all |
| `fe9_gfx_frame` (gx_aurora.cpp) | minimised window: all GX commands piled up, the game ended when the window came back. It now waits | Mac |
| fn_8007C408 (`facedata.bin`, +0x1E) | portraits of 48 face records missing in the item windows | all |
| fn_801F3A88 | Illustrations: a greyed title that does not belong there after the Sound Room | all |
| `lbl_8036A4E0` | unit list: the selection bar flew in from far right | all |
| fn_8025A3A4, fn_80263608 | sound: too high DSP cost with surround, and a stall of the PC taken off the DSP's budget: voices dropped (stress runs only) | all |
| `writeGci` and others | a save failed at once while another program held the file | Windows |
| `skipAccess` (crashreport.cpp) | no Continue after a crash at an AVX instruction | Linux |
| fn_800C5A48, fn_8007F844, `fe9_p32(0)` | precautions: temporary heap tail, ten rounds over nine entries, start without address randomisation | all / all / Mac |

`fe9_musyx_check_voices` (musyx_fx.cpp) repairs a damaged list of playing voices and writes it to the log; the cause of
issue 37 is still unknown.

### The pace of map fights

Fights on the map were 0.3 to 1.5 s shorter than in the original (measured in Dolphin) and scenes went on about 16 frames
early: three files held copies of the unit motion scripts, and a process is found by the address of its script. fn_80183974
("is a unit still moving") therefore always answered no. Fixed; a mod that lengthens a unit motion now lengthens the fight.

### No fault found

The enemy AI once the two faults above were fixed (28 saves, 118 enemy phases against Dolphin), effects, battle scenes
and maps against Dolphin's pictures (263 effects on the chapter 2 map; weather and other battle stages are missing), the
rules of combat, EXP, level-ups, staves and items (206,363 calls equal), all 794 sound effects and 104 songs (first
25 s), and 224 script commands apart from the waits above.
