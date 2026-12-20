# Monkey testing (tools/port/monkey.py)

Crash hunting with weighted-random pad input on many runs in parallel. Each run boots the
offscreen Aurora build (`build/port-gfx/fe9_host`, as regress.sh), reaches its start with
regress.py's state-tied FE9_PAD_CTL prelude (docs/port/REGRESS.md), then presses random buttons
until its time is up.

```
tools/port/monkey.py --runs 32 -j 12 --minutes 5             # all starts, round robin
tools/port/monkey.py --runs 8 --starts map_late,chap26_map    # some starts
tools/port/monkey.py --repro SEED START [SEED START ...]       # runs again, same input (build/monkey_repro)
tools/port/monkey.py --list                                   # the starts
```

**Starts**: `newgame` (prologue player phase), `base_enzo` (Enzo's save, C31 base), `base_late`
(the late save's base), `map_late` (its map, player phase), `chap05` (preparations),
`chap12` / `chap19` / `chap26` / `chap28` (base), `chap26_map` (C26 map, player phase). Chapter
saves are made at run time like regress.py's (`make_chapter_save`), under build/ only. Saves
come from `FE9_REGRESS_SAVES`.

**Input**: per seed a fixed program of taps (A 30 %, B 12 %, each d-pad direction 8 %, Start,
X, Y, Z, L, R, runs of three, A+right) with waits of 6-150 reads, now and then 300-600 (the
enemy phase, battle animations). The same seed gives the same input (`--repro`); the game's
own timing still varies with the host load.

**Results**: a run ends at its time, on a fatal signal / `stub called` / `fe9: no host
function` / an assertion, or on a stall (no new frame for `--stall` seconds, default 60: the
process is sampled with `sample` into the run's sample.txt; the main thread's innermost game
frames, without the interrupt handlers delivered on it (`_sigtramp` subtrees: audio, preemption),
are the signature). Crash signatures are
the signal and the first two game frames of the backtrace (function + offset); the fault
address is kept as detail (it varies with the heap layout). `build/monkey/summary.txt` ranks
the signatures by frequency with the seed, start and directory of up to four runs each;
`build/monkey/runs.jsonl` keeps every run.

Only processes the script started are killed (their own process groups).

**Animations**: on the map starts (`newgame`, `map_late`, `chap*_map`) an odd seed first toggles
battle animations in the options menu (Z, down, down, A, right, B, B); the summary marks those
runs `anim-toggled`.

Since round 3 the audio-looking STALL signatures of earlier campaigns (MusyX ARQ post, aux fx,
DSP mail) were the main thread spinning in fn_80143784 with the audio interrupts on top.

## Campaign 9 (2026-12-12, port 8418f224 + port-monkey9)

| campaign | tree | runs | crashing | top signatures |
|---|---|---|---|---|
| 8 | e3056a42 | 48 | 10 | fn_8000CAF0+36 (7), fn_8019914C+1144 (2), fn_80006388+148 (1) |
| 9 (seed 9000) | 8418f224 | 48 | 10 | fn_8000CAF0+36 (6), fn_801D28A8+120 (3), fn_8005A79C+88 (1) |
| 9b (seed 9100) | 49ddb308 | 24 | 2 | fn_801D2B04+44 (1, fixed in 856c8555), STALL fn_8013AD70 (1) |
| 9c (seed 9200) | 91046353 | 24 | 1 | fn_8000CAF0+36 <- fn_8019BE54 (1, fixed in e22ce253) |
| 9d (seed 9300) | e22ce253 | 24 | 0 | - |
| 10 (seed 9400) | port-abi1 (struct ABI sweep) | 24 | 1 | STALL fn_8001F4CC < fn_8007D270 (1, chap05 seed 9404; not reproduced) |
| 11 (seed 9500) | port-zarg (zero-argument calls) | 24 | 0 | - (known seeds 9001 .. 9223 and 9404 again: 0 / 14) |

Causes and fixes: P3_STUBS.md rounds 14, 15, 16 and 17. Repro aid: the run's `sample.txt` (written for a
STALL) gives the stuck lines of the host TU (`build/port-host/tu/gen/...`).
