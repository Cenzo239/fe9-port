# Regression suite (tools/port/regress.sh)

```
tools/port/regress.sh [-j N] [--only REGEX] [--accept] [--list]
```

Runs the port's standard scenarios in parallel, each with its own `fe9_host` (Aurora build,
`FE9_GFX=offscreen`), card folder and user folder under `build/regress/<scenario>/`, and checks
pass / fail automatically. Exit status 0 = all pass (skipped scenarios do not fail). Report:
stdout and `build/regress/report.txt`; logs: `build/regress/<scenario>/run.log`, screenshots
`build/regress/<scenario>/shots/`.

| scenario | what | checks |
|---|---|---|
| boot_movies | boot -> opening movie at once (no logos), Start -> title, idle -> movie again | title.cmp and Movie/opening.thp read, logo_us.cms **not** read, screenshots intro (frame 130), title (1500) and movie (4000) |
| boot_nomovies | boot -> title with `FE9_MOVIES=0`, `FE9_AUDIO=wav:` | title.cmp read, opening.thp **not** read, title screenshot, WAV: > 15 s, peak >= 2000 |
| boot_logos | `FE9_LOGOS=1`: health warning, logos, progressive prompt -> title | logo_us.cms, progressive.tpl, title.cmp read, screenshots warning / prompt / title |
| newgame_enemy | new game -> chapter 1 talk -> player phase -> Ike moves (right x5, up) -> Wait -> enemy phase | C01.cmb, Face/MIST.cms, EID_PHASEPLAYER, EID_PHASEENEMY loaded; screenshots talk / move / menu; stalls only after the enemy phase start count (the battle scene is the map agent's open item) |
| newgame_chapter1 | new game -> prologue -> Chapter 1 played to the seize (Animation Off, `FE9_RNG_SEED=1`): 7 turns, Titania kills Zawana on turn 6, Ike seizes (8,5) on turn 7 -> "Seize and clear map?" Yes -> Save Data Yes -> Chapter 2 | marks c1turn6 / c1turn7 / seized / saving / ens, Scripts/C03.cmb; `expect-unit` after every move fails the run at once when the game drifts from the plan |
| save_status | Enzo's save -> base (C31) -> preparation unit list -> Status (Y) pages 1-3 (`FE9_PAD_CTL`, state-tied) | marks atbase / done, screenshots status1-3 |
| save_unitlist | ... -> preparation unit list, page 1 | marks, screenshot |
| save_awardexp | ... -> unit list page 2 (stats; the old name is kept) | marks, screenshot |
| save_outfit | Enzo's save -> file menu -> confirm with A -> base map view (old name kept) | marks, screenshot |
| late_enemy | late save (file menu slot 4) -> base -> pre-chapter talk -> preparations -> Fight -> map player phase -> End -> enemy phase (`FE9_PAD_CTL` program, `FE9_SPEED=3`; boot -> base state-tied, the talk by A taps) | marks atbase / atfight / onmap / endturn / ens / enemyend, EID_PHASEENEMY; the map opening ends with `mapidle`, not a fixed number of A presses (those reached Ike's item menu and took Ragnell off, depending on their number); after the enemy phase the attacking tiger (unit 34) stands on 28,45; screenshot player phase (the one of the enemy phase is not compared: it is taken while the camera moves) |
| chap05_prep, chap12_base, chap19_base, chap21_base, chap26_base, chap28_base | a chapter save made at run time (below): C05 straight into preparations; the others base -> pre-chapter talk -> preparations -> Fight -> map opening -> player phase -> End -> (end-of-turn event talk, C21) -> enemy phase (C26 with map battles) | marks atbase / atprep / onmap / endturn / ens, EID_PHASEENEMY; screenshots written, not compared (map battles vary). C19 / C21 / C28 were XFAIL (fixed on port: c7c1ed25, dabf62b2, 35e84479, 207664c9); a scenario with `xfail` is reported XFAIL while it fails and XPASS when it passes |
| base_save | late save -> base -> Save to the same slot | marks, the card file changed, then a second run with `FE9_SAVE_SELFTEST=<written file>` must print `selftest OK` (game CRC check + converter round trip) |
| newgame_ui | new game -> chapter 1 talk (Ike's name plate) -> player phase -> Ike moves -> Items | C01.cmb, EID_PHASEPLAYER, marks; screenshots plate / items, plus two screen regions compared at a fifth of full size (`crops`: the name plate, the item menu's weapon triangle), which the 64x48 thumbnails cannot see |
| newgame_talklog | new game -> Z opens the talk log at the prologue's first text box (the chapter title is visible), then again after some lines, scrolled to the top | C01.cmb, mark ens; screenshots first / top (not compared) |
| natural_ch04 | own-playthrough card ch04_prep (port-dev-scripts/late/chap-saves/natural, `FE9_REGRESS_NATURAL`) -> Restart Chapter -> Chapter 4 preparations -> Fight -> End -> enemy phase | Scripts/C05.cmb, marks atprep / onmap / endturn / ens, EID_PHASEENEMY; SKIP without the natural-saves folder |
| options_screen | ch04_prep as natural_ch04 -> Chapter 4 map -> Options -> Screen (A) -> change vertical / horizontal -> B -> back on the map | marks screen / ens; screenshots row / screen0..2 / back; SKIP without the natural-saves folder |
| enemy_staff | ch29_suspend_t5 -> end the turn; an enemy priest (made strong by pokes) casts Sleep | the staff lost one use, unit 7 has status bytes 02 00 (sleep, 4 turns), not poison / berserk; SKIP without the natural-saves folder |
| base_forge_convoy | base_forge, forged as it is, chapter byte 8 -> A on "Convoy" | marks row / noconvoy; screenshot noconvoy ("There is no supply convoy in your party.") |
| natural_ch12_checkpoint | own-playthrough card ch12_t6_suspend -> map menu entry Checkpoints -> save -> end the turn -> load -> end the turn again (MODS.md "Checkpoints") | log lines "fe9-checkpoint: saved", "left for a checkpoint", "on the map again"; reaches turn 7 twice |
| natural_ch11_rewind | own-playthrough card ch11_t1_suspend -> Ike defeats a Soldier -> `rewind 1` -> Ike again, Mist falls in the enemy phase -> `rewind 1` (MODS.md "Rewind") | Soldier and Mist are back and their map models opaque (`peek` of unit +0x27 = ff); screenshots soldier / mist; SKIP without the natural-saves folder |
| natural_ch12_restart | own-playthrough card ch12_base -> base -> preparations -> Fight -> `restart prep` -> Fight -> map menu entry Restart -> "From the base" (MODS.md "Restart chapter") | log lines "again from prep" / "again from base", marks reprep / done; screenshots base / prep2 / mapmenu / list / base2; SKIP without the natural-saves folder |
| natural_ch09_report | own-playthrough suspend ch09_t9_suspend -> Resume Chapter -> Ike to the gate (6,23) -> Seize -> Yes -> no save -> base: Soren's summary and the chapter report panel (BasesReportProc, fn_801DE474) | marks onmap / seized / report / ens, window/report.tpl, Scripts/C11.cmb; screenshots seizemenu / summary / report (matches Dolphin frame for frame in content, P3_LATE round 12); SKIP without the natural-saves folder |

**State-tied inputs.** Loading takes wall-clock time (paced DVD completions), so a program of
fixed read counts reaches a screen early or late depending on the host load. The save_*,
late_enemy and base_save programs (boot -> file menu -> base) wait on the game's state instead, with three FE9_PAD_CTL commands (port/dol-extra/pad_dol.cpp):
`until FILE [T]` (a disc read of FILE since the last press began), `settle N [T]` (the disc idle,
no asynchronous read in flight, for N reads) and `tap KEY until FILE [P] [T]` (tap every P reads
until FILE has been read since the last press before the step: for screens that take input only
after an animation). Fixed `wait`s remain
only for menu animations, which take a fixed number of frames once nothing loads. A timeout (T
reads, default 6000) logs `fe9-ctl: read R ... timeout`, which fails the scenario.

**Map play** (newgame_chapter1): the map commands of pad_dol.cpp tie each unit move to the game's
state: `cursor X Y|NAME` walks the map cursor, `mapidle` / `mapstate V` wait for the free cursor /
a hint state (9 selected, 12 Canto, 15 menu, 16 forecast; KEY taps only while it is not reached),
`phase P` waits for the next phase, `expect-unit NAME X Y` checks a position, `units` logs all
units. `FE9_RNG_SEED=1` (text_80014790.c) fixes the random generators: combat results and the
enemy moves are the same in every run (with the clock seed the bandits moved differently each
run). The plan in regress.py (`_unit_move`) is the game as played with that seed; a change of the
seed or of anything that draws random numbers needs a new plan (port-dev-scripts/ch1: prog.sh
replays the program in keep-going mode, c.sh appends moves interactively).

**Chapter saves** are made at run time from Enzo's save into the scenario's card directory under
build/ (never committed; `make_chapter_save` in regress.py, after the late agent's
port-dev-scripts/late/mkchap.py): file slot 1 becomes a copy of the save's base slot (0xA000, map
bmap<n-1>) or preparations slot (0xE000, map bmap<n>) with the chapter byte (BMST +0x10) and the
map name set, the slot CRC recomputed and its save count made the newest.

All scenarios fail on: a fatal signal, `stub called`, `fe9: no host function`, missing frame
progress (`fe9-boot ... VIFlush N` not increasing), a stall (the last four progress lines with the
same frame count, before the scenario's known end), a missing screenshot, or a screenshot that
differs from its reference (64x48 thumbnails via `sips`, mean channel difference > 14 of 255).

**What the picture check misses.** The limit of 14 lets missing text and wrong lists through: with
every convoy item in one tab on Linux, the pictures differed by 5.3 to 8.7 only, and the references
taken on that machine held the fault themselves. So look at new references before keeping them,
best next to the Mac ones, and run the suite once per release on a bad-pointer build on the Mac:

    mkdir -p build/port-gfx-poison                              # after host_build.sh --aurora
    cp build/port-gfx/sources.cmake build/port-gfx-poison/
    cmake -S port -B build/port-gfx-poison -G Ninja -DFE9_HOST=ON \
        -DFE9_HOST_SOURCES_FILE="$PWD/build/port-gfx-poison/sources.cmake" \
        -DFE9_AURORA_DIR="$PWD/build/aurora" -DCMAKE_CXX_FLAGS=-DFE9_VCALL_POISON
    ninja -C build/port-gfx-poison fe9_host
    FE9_REGRESS_BIN=$PWD/build/port-gfx-poison/fe9_host tools/port/regress.sh
    python3 -I tools/port/vcallargs.py                           # static, also for unvisited scenes

There a virtual call that forgets a pointer crashes at 0x5a5a000000005a5a (WIN64_ABI.md, "Virtual
calls that drop an argument"). On the fault above it stopped base_convoy, base_sell and base_trade.

Failed scenarios are rerun once (`--retry N`, default 1); a scenario that passes on the rerun is
reported `FLAKY` with the first run's failure (exit status 0, but look at it).

`--repeat N` runs each selected scenario N times (directories `<scenario>.<k>`); with `-j` above
the core count it is the load test, e.g. `--only '^save_' --repeat 5 -j 16 --retry 0`.
`FE9_REGRESS_WRAP="cmd args --"` prefixes the binary (debugging only; note that the port takes
~100k SIGBUS faults per run for pointer rebasing, so a debugger has to pass them).

Known state (2026-12-03): the base load of Enzo's save stalled or crashed under load. Three host
races were found with `--repeat` stress runs and fixed (docs/port/P3_STUBS.md round 8): file
cache ring overflow (DVD completions now one per interrupt delivery), a lost wakeup of the file
cache thread, and DVDCancel leaving the completion queued; together with port 514ffc5c (one
completion per game-thread yield) 24 loaded base loads (`--only '^save_' --repeat 6 -j 16`,
machine load ~15) ran with no crash and no stall. Before the merge with 514ffc5c, 3 in 24 still
crashed (FindSeq fn_800B26B0 at 0xe4010806, fn_80011D20; see P3_STUBS.md round 8), so watch for
them. The save_* scenarios used FE9_INPUT_SIM (fixed PADRead counts) and under load reached the
status pages one page ahead; they are now state-tied FE9_PAD_CTL programs (above). With them:
24 of 24 save_* runs (`--only '^save_' --repeat 6 -j 16`) and 18 of 18 for the whole suite
(`--repeat 2 -j 16`, machine load ~13) pass with no retry; screenshot differences 0.0-4.2.
newgame_enemy is state-tied too (A taps until the prologue script, the talk until
EID_PHASEPLAYER, B through the tutorial boxes, then Ike's move and Wait); only boot_movies /
boot_nomovies still take their shots by frame. With the chapters (2026-12-03, `--repeat 2 -j 16`,
machine load ~13): 26 of 26 normal runs pass, C19 / C21 XFAIL, C28 XPASS; after port dabf62b2 /
35e84479 C19 and C21 pass too and all chapters are normal scenarios (12 of 12 chapter runs at -j 12
apart from the boot-load crash below).

Fixed (2026-12-03): an intermittent crash while a chapter save loaded (SIGBUS at 0x3f800000 in
get_4F128_resource or 0xe4010806 in FindSeq): the sound re-init's temporary heap extension
shrank over blocks other threads had allocated in it (P3_STUBS.md round 9). The short boot ->
chapter base stress went from 1-7 crashes in 96 runs to 0 in 192.
newgame_enemy stops at 230 s: later the enemy phase crashes
in fe9_GXLoadTlut <- fn_800117B0 (map text) in the Aurora build (open).

**Reference screenshots** live only in `build/regress/ref/<scenario>/` (game imagery, never
committed). The first run writes them; check them once by eye. After an intended visual change,
rerun with `--accept` (all, or `--only` the affected scenarios).

**Inputs** (environment):

* `FE9_REGRESS_BIN` (default `build/port-gfx/fe9_host`; build it with
  `tools/port/host_build.sh --aurora <aurora dir>`),
* `FE9_REGRESS_FILES` (default `../extracted/files`),
* `FE9_REGRESS_SAVES` (default `../saves`): Enzo's `.gci` exports; the save scenarios copy
  `fire-emblem-path-of-radiance.24595.gci` into their own `build/regress/<scenario>/card/` and are
  skipped when it is missing. Saves are never copied into the repository.

Timeouts kill only the process group the suite started (`start_new_session`, `os.killpg` on that
group): never `pkill` / `killall` by name, other agents run `fe9_host` at the same time.

Sources of the scenarios: the agents' scratch scripts (`port-dev-scripts/bin`: `std.sh`,
`load.sh`, `ng.sh`, `pp.sh`, `stubs_bt.sh`; the late-game `FE9_PAD_CTL` preludes of P3_LATE.md).
Frame numbers of the screenshots follow those scripts; when a fix changes timing (more frames
before a screen appears), move the frame in `SCEN` (tools/port/regress.py) and `--accept`.

## The battle models must not change the game (tools/port/mods_compare.py)

    FE9_MODS_DIR=<folder with battle-models> python3 tools/port/mods_compare.py -j 3

Loads 15 natural suspend saves with the mod off and on (same random seed), ends the turn twice and compares
every unit record (place, HP, items with the equip bit, status, experience) and the game's random numbers at
the start and after each enemy phase. About 7 minutes. The random word at 0x80367158 is left out: rain, snow
and sparks draw it per frame, it varies between two runs without mods too.
Run it after every change to port/dol-extra/battlemodels.cpp or the battle model builder.
