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
| fn_80196AD0 | level-up panel: bar only drawn above 40 | first part always drawn, up to 40 |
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
