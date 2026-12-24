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
