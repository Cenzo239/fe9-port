# Crash reports and "Continue" after a memory error (2026-12-20)

Taken over from the Radiant Dawn port (`port/rvl-extra/crashreport.cpp`, its `docs/port/CRASH.md`).

Code: `port/dol-extra/crashreport.cpp`, called from the fault handlers in `os_min.cpp`: `crash()`
on macOS and Linux (after `emulateHw` / `rebaseFault` / `fe9_x64_emulate`, which still silently
handle the known patterns: hardware registers, truncated 32-bit pointers, ...), `vehHandler` and
`abortHandler` on Windows. On-screen notice: `crashBadge()` in `mods.cpp`. Frame number and
`FE9_CRASH_TEST`: `fe9_crash_frame()` from `gx_aurora.cpp`. The alert process: `host_main.cpp`
(`--fe9-crash-dialog`).

## What a player sees

**Fatal crash** (abort, trap, illegal instruction, a fault inside a system library, an
instruction the handler cannot decode, or "Quit" chosen below): an alert "Path of Radiance has
crashed" with the reason and the report folder; "Show Report" reveals it in Finder (Linux: opens
the folder), "Report on GitHub" is described below. The game exits with the same exit code as before (128 + signal).

**Bad pointer in game code** (macOS and Linux; a load/store through an invalid address: an
unmapped GameCube address in the window, a 32-bit value used as a host pointer, NULL, ...; or a
call through a bad function pointer): an alert "Path of Radiance: memory error" with
**Continue** / **Quit** / **Quit and Report**. Continue skips that one instruction: a load gives 0, a store is dropped,
the bad call returns 0 to its caller. The same code site is skipped silently afterwards
(counted). A red notice at the bottom says so for 10 s (with the report name and "save to
another file, not over your good one"), then a small badge "Unstable: N memory errors skipped"
stays for the session. Skipping is a guess like Dolphin's "ignore invalid access": the game can
misbehave or crash later, and a save made afterwards can contain wrong values. More than 64
different sites or 5 million skipped accesses end the game with a fatal report.

## Report on GitHub (2026-12-22)

"Report on GitHub" (after a memory error: "Quit and Report"; on Windows "Yes") opens the report
folder and, in the browser, GitHub's page for a new issue in `Cenzo239/fe9-port` with title and text
filled in: the error, game state, system, build and the start of the call chain. The player reads it
and submits it there; the game sends nothing. Without a browser the folder still opens.

The repository is public. `port/dol-extra/crashissue.h` therefore

- writes `report_public.txt` next to `report.txt`: the same text, but a line ends in
  `[path removed]` where an absolute path starts, and the user's, the full and the computer's name
  become `[name]`. The issue text asks for this file only, and to leave the others (`mem1.bin` is
  game data, `card_a/` the saves) alone;
- takes the issue text from that cleaned report only;
- keeps the address under 2000 characters (Windows' `ShellExecute` takes 2083): the call chain is cut.

All of this runs in the alert process, not in the crashed game. `tools/port/crashissue_test.cpp`
checks the cleaning and the length. `FE9_CRASH_ISSUE_TEST=1 fe9_host --fe9-crash-dialog fatal T M DIR`
does the same for a real report folder: no alert, nothing opens, the address is printed.

## Stack guards

Apple's clang puts guards behind local buffers. An overrun ends in `__stack_chk_fail` (`os_dol.cpp`),
which until 2026-12-22 called `_exit(134)`: the game vanished without report or alert (the talk log
opened before the prologue's first text box). It now names the function and calls `abort()`, so
it is a fatal crash like any other, with the same exit code. Linux and Windows build the game code without guards
(`FE9_STACK_CHECK`).

Still without an alert: errors before the game starts (an unreadable disc image: a line in `fe9.log`,
exit code 1 or 2).

## Report folder

`<user dir>/crash_reports/<session start>_<n>/` (Mac: `~/Library/Application Support/FE9Port/`,
`FE9_USER_DIR` overrides):

- `report.txt`: reason, code site with `fn_` names, return address, call chain, handler
  backtrace, registers, frame / chapter id / turn / phase (game state `lbl_80330708`), skipped
  faults so far, the last log lines, the player's choice.
- fatal + interactive only: `mem1.bin` (GameCube MEM1 0x80000000..0x81800000, 24 MB), `card_a/`
  (copy of the memory card folder, `fe9_card_dir()` in `card_dol.cpp`) and `settings.ini`.

Interactive runs also write the whole log to `<user dir>/last_run.log` (log tee: stderr goes
through a pipe to the terminal or `fe9.log`, a ring buffer and that file; capped at 64 MB).

No emergency save: running game code inside a fault handler on possibly corrupt state could
overwrite a good save with a broken one.

## Automated runs (tests)

Interactive = none of `FE9_RUN_SECONDS FE9_QUIT_FRAME FE9_PAD_SCRIPT FE9_PAD_CTL FE9_INPUT_SIM
FE9_VPAD_PRESS FE9_SHOT FE9_SET_AT FE9_TEX_FLIP FE9_MODBUILD_AUTO` is set and `FE9_GFX` is not
`offscreen...` / `off`. Otherwise: no alert, no continue, no log tee: the run stops as before
(same stderr output and exit code) and only `report.txt` is written in addition.

Switches: `FE9_CRASH_DIALOG=0/1` overrides the interactive check; `FE9_CRASH_CONTINUE=1`
continues without asking (tests of this file only); `FE9_CRASH_DIALOG_TIMEOUT=N` closes the alert
after N s as if the right-hand button was pressed; `FE9_CRASH_TEST=FRAME:KIND` (read, write,
null, call, abort, smash) provokes one fault at that frame; `FE9_NO_LOG_TEE=1`;
`FE9_NO_CRASH_HANDLER=1` turns all of it off.

Trap: the game has a data object named `time` (0x80368760) that the link binds, so the file
uses `clock_gettime`, never `time()` (as `card_dol.cpp` `hostNow`).

## Windows

Same folder and switches, less in it: no "Continue" (every fault that is not emulated is
fatal), no `fn_` names in the report (symbolize with the unstripped exe of the same build). The
alert is a message box from the game binary run again.

## Tests (Mac, 2026-12-20)

| Test | Result |
|---|---|
| `FE9_CRASH_TEST` read/write/null/call offscreen with `FE9_CRASH_CONTINUE=1` | skipped, runs on to `FE9_QUIT_FRAME`, exit 0, report.txt each |
| read / abort offscreen | report.txt, exit 138 / 134 as before |
| windowed write, alert timeout -> Continue | alert, game continues, red notice, later the badge |
| windowed abort | "has crashed" alert, folder with report.txt, mem1.bin, card_a/, settings.ini |

Mac, 2026-12-22: Z in the prologue before the first text box on main 3794c7f: exit 134, no report; with
the change: alert, report naming `fn_80121A98`, exit 134. `smash`, `abort`: the same alert;
`write` with the alert timeout: continues. The issue address of the real crash: no path or name in
it, GitHub accepts its length.

Windows 11, 2026-12-20, in a window with a test user folder: read / write / null / call / abort each
give the alert, report.txt, mem1.bin, card_a/ and settings.ini, and exit 139 (abort 134); Yes opens
the report folder in Explorer. Before that the crashed game mostly hung in `drain()` without a report
(`PeekNamedPipe` waits for the tee thread's pending read of the same pipe). `fe9_crash_test` looks for
an unmapped address there: 0x4FC0B780 is the program's own memory on Windows.

Linux, 2026-12-20 (KDE Plasma / Wayland, AppImage, windowed):

| Test | Result |
|---|---|
| write, alert timeout -> Continue | game continues, red notice, choice in report.txt |
| write, alert window closed | counts as Quit |
| abort, alert timeout -> Show Report | the folder opens in the file manager: report.txt, mem1.bin, settings.ini |

On KDE the alert is a `kdialog` (SDL's own box there is a plain X11 window), elsewhere SDL's
message box (zenity on GNOME, not tested). The alert process gets the desktop's variables (`HOME`,
session bus, `XDG_CURRENT_DESKTOP`, ...) and no blocked signals: without them "Show Report" ended in
"Configuration file not writable". It also gets `LD_LIBRARY_PATH`, or in the AppImage it ends at once
(`libnod.so` not found), and drops it before it starts other programs.

Windows and Linux, 2026-12-22, with "Report on GitHub": alert, report, folder and issue page, no names or
paths in the text. Windows: on a German system the box's buttons are "Ja / Nein / Abbrechen" while the text says
"Yes / No / Cancel"; the call chain holds raw addresses only. Linux: AppImage on KDE with `abort` and
`write`, all buttons; without the AppImage also `smash`, and SDL's box outside KDE. Not tested: no
browser at all, zenity on GNOME.
