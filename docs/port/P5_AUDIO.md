# P5: host audio layer (AX ucode HLE, ARAM/ARQ, AI, output)

Status (2026-12-02, branch `port`): **the game's own MusyX plays sound effects through the
host layer** (section "In-game audio"): MusyX data is converted at registration, the synth
runs every 5 ms frame, voices reach the AX HLE and the WAV/CoreAudio output; a test SFX
matches an independent DSP-ADPCM decode of its sample with correlation 1.000.
`FE9_AUDIO=off` is no longer needed. **Music plays**: the title ambience `BGM_ENV_TITLE1` (a
MusyX sequence) in the standard run, and streamed `.stm` BGM (test hook) sample-exact against an
independent decode; reverb and chorus run in C (sections "In-game audio (rounds 3-4)").
Layer test: `fe9_ax_test`
(all checks pass in both byte orders, also under ASan/UBSan). Design: `docs/port/SOUND.md`
section 8 A, `docs/PORT_PLAN.md` 4.3.

MusyX (0x80243F50..0x80265430) and the game's sound manager stay compiled C. Below them:

```
game sound manager -> MusyX (C) --DSP mails, AX command list, PBs (window memory)--> dsp_ax.cpp
                         |  ARQPostRequest / ARStartDMA ----------------------------> aram.cpp (16 MB host ARAM)
                         |  AIInitDMA / AIRegisterDMACallback ----------------------> ai.cpp
snd_output.cpp output thread --AI interrupt every 5 ms (fe9_irq_post)--> ai.cpp --> MusyX salAiCallback
               <--AI block (0x280 bytes = 160 stereo s16) --------------------------'
```

| file | contents |
|---|---|
| `port/dol-extra/audio_hw.h` | internal interfaces, address folding, byte-order rule, callback resolution |
| `port/dol-extra/dsp_ax.cpp` | `DSPInit`, `DSPAddTask`, `DSPSendMailToDSP`, `DSPCheckMailToDSP/FromDSP`, `DSPReadMailFromDSP`, ...; the AX command-list interpreter and voice engine |
| `port/dol-extra/aram.cpp` | `ARInit`, `ARAlloc`, `ARFree`, `ARGetBaseAddress`, `ARGetSize`, `ARStartDMA`, `ARRegisterDMACallback`, `ARQInit`, `ARQPostRequest`, `ARQFlushQueue`, `ARQGetChunkSize`, `ARQCheckInit`, ... |
| `port/dol-extra/ai.cpp` | `AIInit`, `AIInitDMA`, `AIStartDMA/StopDMA`, `AIRegisterDMACallback`, `AIGetDMAStartAddr`, `AIGetDMALength`, `AIGet/SetDSPSampleRate`, stream-register getters/setters; the interrupt body |
| `port/dol-extra/snd_output.cpp` | from RD `snd_output.cpp`: CoreAudio unit, ring buffer, WAV / null, adaptive AI FIFO; offline render for tools |
| `port/tools/ax_test.cpp` | standalone test (target `fe9_ax_test`) |

## Linking

Every function is `extern "C" fe9_<SDK name>` with the SDK prototype. The SDK names stay
undefined in the game objects (src/dolphin is not compiled for the host), and
`tools/port/gen_data.py` already turns an undefined `X` into `b _fe9_X` when `fe9_X` is
defined by a linked object (P2_LINK.md section 4); no change to gen_data.py was needed. With
the current game objects, the 20 names the game references (`AIGetDMALength`,
`AIGetDMAStartAddr`, `AIGetDSPSampleRate`, `AIInit`, `AIInitDMA`, `AIRegisterDMACallback`,
`AIStartDMA`, `ARAlloc`, `ARGetBaseAddress`, `ARGetSize`, `ARInit`, `ARQCheckInit`,
`ARQFlushQueue`, `ARQGetChunkSize`, `ARQInit`, `ARQPostRequest`, `DSPAddTask`,
`DSPCheckMailToDSP`, `DSPInit`, `DSPSendMailToDSP`) all become forwards and no AI/AR/DSP
stub is left (checked with a scratch `host_link.py` run + link, see Verification).

CMake: `FE9_AUDIO_SOURCES` are added to `fe9_host_rt` (`target_sources`), `fe9_host` links
AudioToolbox + CoreFoundation, and `fe9_ax_test` (EXCLUDE_FROM_ALL) builds without the game:

```
cmake -S port -B build/port-audio -G Ninja && ninja -C build/port-audio fe9_ax_test
build/port-audio/fe9_ax_test [out.wav] [--order host|be|both]
FE9_AUDIO=coreaudio|wav:<path>|null build/port-audio/fe9_ax_test --live N
```

## Conventions at the SDK boundary

* **Addresses.** Arguments arrive as cached (0x8...), uncached (0xC...) or physical
  addresses, as integers or pointers, often truncated window pointers or s32 parameters
  whose upper register half is undefined. Everything goes through `fe9_audio_gc` (low 32
  bits, folded to the cached mirror; host-only window areas unchanged) and
  `FE9_WII`. `AIGetDMAStartAddr` returns the physical address like the SDK (game code adds
  0x80000000).
* **Callbacks** (`fe9_audio_fn`): a full host function pointer is used as is (checked with
  `dladdr`); a GameCube text address goes through the handle table (`fe9_wii2fn`); otherwise
  the value is taken as the low half of a host function pointer and completed with the high
  half of the host image (checked with `dladdr`). This is needed: `fn_80263534` fills the
  DSPTaskInfo with 8-byte stores at 0x28/0x2C/0x30 (each overwrites the previous one's upper
  half), THP keeps the previous AI callback in a u32 (`lbl_803677B8`) and registers it again,
  MusyX passes ARQ callbacks through `s32` parameters.
* **GameCube-layout structs.** `DSPAddTask` reads the task at the GameCube offsets (iram
  pointer 0x0C, length 0x10, callbacks 0x28/0x2C/0x30) as 32-bit host-order words, as
  `fn_80263534` writes it. `ARQPostRequest` fills the request at the GameCube offsets (owner
  +4, type +8, priority +0x0C, source +0x10, dest +0x14, length +0x18; MusyX's callback
  `fn_80262558` reads priority at +0x0C) and passes its window address to the callback.
* **Byte order of DSP-visible memory** (command lists, PBs, PB update lists, mixing/aux
  buffers, the AI block): MusyX writes these with plain u16/s32 stores, so in the host build
  they are in host order; that is the default. `FE9_AX_ORDER=be` (or
  `fe9_audio_set_order(1)`) switches to big-endian for a memory model that keeps console
  order; the test runs both and requires identical output. ARAM sample data is always
  big-endian (DSP-ADPCM bytes and PCM16 from disc). Hi/lo address pairs are two u16 words
  in either order, matching MusyX's `*(u16*)(pb+0x72) = x >> 16` style.

## DSP and mail protocol (`dsp_ax.cpp`)

* `DSPAddTask` hashes the IRAM image (Dolphin's HashEctor; PoR's `lbl_802A26A0` gives
  0x3AD3B7AC, rechecked from main.dol), logs it, and posts the init callback with
  `fe9_irq_post`. It has to be deferred: `fn_80263534` clears its boot flag *after*
  `DSPAddTask` and then spins on it. Tasks with the CARD (0x65D6CC6F) or GBA (0xDD7E72D5)
  ucode get init + done callbacks only (their host layers replace them).
* `DSPSendMailToDSP`: `0xBABExxxx` arms; the next mail is the list address and runs the list
  synchronously (size ignored, parse to END, SOUND.md 4.2); then 0xDCD10002 goes to a
  16-entry outbox (`DSPCheckMailFromDSP`/`DSPReadMailFromDSP`) and the task's **resume
  callback runs at once**. Deliberate: on the console the DSP is done long before the next
  AI interrupt and its interrupt arrives inside MusyX's frame callback (interrupts are
  enabled there). Posted, it lands behind a burst of AI interrupts, and MusyX parks every one
  of those frames as "pending" (`fn_80263394` replays only one): in the first CoreAudio run
  of the test only 94 of 200 frames per second were rendered. `0xCDD1xxxx` (SDK task
  switcher) mails are ignored, `DSPCheckMailToDSP` is always 0.

## AX command list

| op | handling |
|---|---|
| 0x00 SETUP | 9 buffers x 160 s32: value = s32 (hi, lo), ramp = s16 delta per sample; 0 clears |
| 0x01 DL_AND_VOL_MIX | 3 x 160 s32 from addr added to main, auxA, auxB (each `(v * vol) >> 15`) |
| 0x02 / 0x03 | PB chain address / process the chain (max 256 PBs) |
| 0x04 / 0x05 MIX_AUXA/B | upload aux L/R/S (if the address is non-zero), add the downloaded L/R/S to main |
| 0x06 UPLOAD_LRS | main L/R/S out |
| 0x07 SET_LR | main L = R = block, S = 0 |
| 0x08 | skipped (10 words) |
| 0x09 MIX_AUXB_NOWRITE | block L/R/S added to main |
| 0x0A-0x0C | no-ops |
| 0x0D MORE | continue at addr (MusyX chains its 0x180-byte chunks) |
| 0x0E OUTPUT | main S uploaded to the surround address, then 160 frames of clamped s16 **right, left** |
| 0x0F END | |
| 0x10 MIX_AUXB_LR | aux B L/R up; down: replaces aux B L/R, + main L, - main R |
| 0x11 SET_OPPOSITE_LR | main L = -block, R = block, S = 0 |
| 0x12 COMPRESSOR, 0x13 | arguments skipped, warning once (not emitted by PoR: hwInit flags = 1) |

Per PB (0xC4 bytes read, processed, 0xC4 bytes written back; offsets SOUND.md 5.2), 5 x 1 ms:
PB updates for that millisecond (`{word, value}` pairs from the update list, counts at
0x44..0x4C, data address 0x4E), then if `running == 1`: the accelerator (DSP-ADPCM with header
re-read at frame boundaries, PCM16 x gain/0x800, PCM8 x gain (0x100 = unity); at `end`:
looping -> loop address, ADPCM loop pred_scale, and yn1/yn2 from the loop info unless
`is_stream` (then `loop_counter`++); one-shot -> `running = 0`, rest silent), sample-rate
conversion (src_type 2: one input per output; 0 and 1: linear with the 16.16 ratio,
`cur_addr_frac` and `last_samples[4]`), the volume envelope (`(s * cur) >> 15`, `cur +=
delta` per sample), the one-pole low-pass (`(a0 * x + b0 * y1) >> 15`), and the nine buses
per mixer_control (newer GameCube layout: 0x1/0x2/0x4 main L/R/S + 0x8 ramp, 0x10/0x20 auxA
L/R + 0x40, 0x80 auxA S + 0x100, 0x200/0x400 auxB L/R + 0x800, 0x1000 auxB S + 0x2000):
`out += clamp16((s * vol) >> 15)`, `vol += delta` only when the ramp bit is set, last sample
to the bus's dpop word.

## ARAM / ARQ (`aram.cpp`)

16 MB zeroed host buffer, user area from 0x4000 (`ARInit`/`ARGetBaseAddress` = 0x4000,
`ARAlloc` is a stack, `ARGetSize` = 16 MB). Transfers are memcpy at once (addresses masked to
16 MB, clamped with a log line); completion callbacks (`ARQ` and `ARStartDMA`) are posted with
`fe9_irq_post`, so they run after the caller's interrupts-disabled section like the ARQ
interrupt (MusyX's `fn_802625F8` bumps its ring count after `ARQPostRequest` returns).
`ARQFlushQueue`, `ARQRemove*` are no-ops (nothing is ever pending). `FE9_TRACE_ARAM=1`
logs every transfer.

## AI and output (`ai.cpp`, `snd_output.cpp`)

The output thread is the audio clock. Per 5 ms frame it takes 160 samples from the AI FIFO
and posts AI interrupts (`fe9_irq_post(fe9_ai_interrupt)`) to keep `ahead` blocks queued or
in flight (4 = 20 ms, +4 up to 32 after an underrun, -1 after 6 s without one). An interrupt
pushes the block that starts playing (the one registered before it; the console latches the
DMA registers at the interrupt) and calls the registered callback, which registers the next
block and lets MusyX render two blocks ahead (`fn_80263504`). Blocks of another rate
(`AISetDSPSampleRate(1)`, 48 kHz) are resampled linearly. `AIStopDMA` drops the FIFO, stale
interrupts are recognised by a generation number. `AIInit` starts the output:

| `FE9_AUDIO` | output |
|---|---|
| `coreaudio` (default) | macOS default output, float stereo 32 kHz, ring 40 ms ahead; falls back to null without a device |
| `wav:<path>` | no device, real-time pace, 16-bit stereo 32 kHz WAV (header refreshed every ~64 KB and at exit) |
| `null` | no device, real-time pace |
| `off` | no output thread: no AI interrupts, MusyX never runs a frame |

`FE9_AUDIO_VOLUME` (master, default 1.0), `FE9_TRACE_AI=1` (blocks / underruns / FIFO /
lookahead once a second), `FE9_TRACE_AX=1` (lists), `=2` (every PB after processing).
`fe9_snd_output_stop()` finishes the WAV on quit paths that skip `atexit`.

## Test (`fe9_ax_test`) and results

The test plays MusyX's part against the real files: GameCube-layout DSPTaskInfo with
truncated callbacks, ARQ uploads (one callback passed truncated), an AI callback registered
as a truncated value that builds a two-chunk command list every 5 ms (SETUP, PB_ADDR,
PROCESS, MIX_AUXA, MORE, UPLOAD_LRS, OUTPUT, END) with PB updates, and 2 s rendered offline
(one posted interrupt per 5 ms, waited for; a worker thread stands in for the OS's
`fe9_irq_post`). Voice A: DSP-ADPCM 500 Hz at 32 kHz (encoded by the test, 32 frames,
looped), no SRC, main L 0x4000 / R 0x1000, aux A 0x2000. Voice B: PCM16 big-endian 1000 Hz
at 16 kHz, looped, linear SRC ratio 0x8000, main L 0x1000 / R 0x4000, envelope fade-in,
then PB updates: envelope held at frame 10, `running = 0` at frame 300 ms 2.

```
L 500 Hz 0.24999 (0.25)   R 500 Hz 0.06250 (0.0625)   ADPCM decode + loop exact to 1e-5
L 1000 Hz 0.06190 (0.0625) R 1000 Hz 0.24759 (0.25)   linear SRC: -1 % at f/fs = 1/16
SNR (residual after both tones) L 51.6 dB, R 40.5 dB  (R: linear-interpolation images)
after key-off: R 1000 Hz 0.00000; R 500 Hz 0.06250
fade-in window: 0.049; PB B written back with running 0; PB A address inside its loop
aux A upload peak 4096 (= 16384 x 0x2000 >> 15); ARQ round trip and callbacks; 400 lists,
400 yield mails in 2 s; host-order and big-endian runs give byte-identical WAVs
```

`--live 3` with `FE9_AUDIO=wav:live.wav`: 600 lists in 3 s (200/s), no underrun, the WAV has
the same tone amplitudes (0.2500 / 0.0625 / 0.0619 / 0.2476). `--live 2` with CoreAudio
(volume 0): 203 lists/s, no underrun after start. Sanitizer build
(`-DFE9_SANITIZE=ON`): all checks pass, no reports.

## Verification

* `fe9_ax_test` as above (`build/port-audio`, `build/port-audio-san`).
* Scratch link: `host_link.py` over the current `build/port-host` objects with the four
  audio objects added as host objects (output in `build/port-audio/linkcheck`, not in
  `build/port-host`): 20 forwards `AI*`/`AR*`/`DSP*` -> `fe9_*`, 0 AI/AR/DSP stubs, links
  with 0 errors. A run with `FE9_STUB_CONTINUE=1` and the extracted disc stops in the boot
  path (SIGSEGV in `memmove` after a `__copy` stub, before the sound init `fn_800B412C`), so
  no game audio yet.
* Nothing outside the new files, `port/CMakeLists.txt` (three additions) and this document
  was changed; no game source, header or gen_data.py edit.

## In-game audio (round 2, 2026-12-02)

```
FE9_AUDIO=wav:out.wav FE9_TEST_SFX=0x46,0x47,0x48 FE9_TEST_SFX_EVERY=1 FE9_RUN_SECONDS=5 \
    build/port-host/fe9_host ../extracted/files
```

### What runs

Boot -> `fn_800B412C` (sound init, MusyX `sndInit`, AX task) -> the AI clock drives
`fn_802632DC` -> `fn_802614CC` (salCtrlDsp + 5 x 1 ms synth ticks) every 5 ms; the sound
thread and `fn_800B34B0` push the groups of all three banks (`gcfesnd`, `_etc`, `_magic`) and
upload the samples; `fn_800B2928` loads the song library. 200 lists/s, no underrun, ~0 fault
rebases from the audio path.

### Data conversion (`port/dol-extra/musyx_data.cpp`)

At registration, once per buffer (kept with a fingerprint of fields MusyX never writes, so a
buffer reloaded at the same address is converted again), layouts from the MusyX 2.0 runtime
(open MusyX decomp, e.g. doldecomp/ttyd `libs/musyx`) checked against PoR's files:

| file | hook | converted |
|---|---|---|
| `.proj` | `fn_80258D94` (sndPushGroup) | GROUP_DATA chain, 5 id lists (u16, ranges 0x8000\|first,last), FX tables (u16 id/macro), song pages (u16 macro), MIDISETUP (u16 song id; PoR's table has no 0xFFFF end, bounded by the next group) |
| `.pool` | same | header; MEM_DATA chains; macros = u32 steps; tables = ADSR (4 x u16) / DLS ADSR (0x14) / curves (bytes); keymaps; layers |
| `.sdir` | same | SDIR_DATA entries, ADPCM info (u16 / s16 coefficients; DSPADPCMplus blocks) |
| `.slib` | `fn_800B2928` | container lengths; each song: ARR header (0x18 or 0x58 bytes), 64 track offsets, TENTRY tracks (pattern 0xFFFF / 0xFFFE end), pattern headers + note data (u16 time/length), mTrack |

`.samp` stays big-endian (the HLE reads ARAM as the DSP does). The game's `.stbl` / `.etbl`
are read byte-wise (no conversion found necessary so far); `gcfesnd.bin` is an IS container
(labels `ENVTable`, `REVTable`, `SFXTable`; cue records with u16 fields) and is **not**
converted yet.

### Game-code fixes (all `#if TARGET_PC`, main.dol: OK)

| problem | where | fix |
|---|---|---|
| draft passes (arr, count - 1, 0) to the voice sort (console: 0, count - 1) | `fn_8025A3A4` | argument order |
| synth voice `cFlags` is a u64 at +0x114; MWCC accesses its halves as u32 (+0x114 high, +0x118 low) | 13 functions (`fn_80248D28`, `fn_8024946C`, `fn_80249E3C`, `fn_802512D0`, `fn_802517EC`, `fn_80251A44`, `fn_80251F24`, `fn_80252188`, `fn_80253694`, `fn_80253F6C`, `fn_80255100`, `fn_802551F0`, `fn_802555A0`, `fn_8024B94C`) | half offsets swapped (host: low word at +0x114) |
| the PANNING / SPANNING macro commands (opcodes 0x0E / 0x15) set the high-half bit 0x2000 ("pan changed") through a `u64` at +0x110, which on the host lands in the voice age at +0x110 | `fn_80251DEC`, `fn_80251E88` (split units and the merged copy in text_80249DD0.c) | `u32` at +0x118 (P3_GAME round 26); no PoR macro uses these opcodes, so it was latent |
| u64 times split in halves (synth / macro real time `lbl_803689B8`, `lbl_80368A28`, voice times +0x24, +0x90) | `fn_80248D28`, `fn_8024946C`, `fn_80250B58`, `fn_80253F6C`, `fn_80254F00`, `fn_802601EC` | one native u64 access |
| macro wait sets byte 6 of the step (console: byte 2 of word 1) | `fn_80253F6C` case 7 | byte 5 (host-order words) |
| Apple arm64 packs stack arguments (9th on) by type size: callers declare s32, definitions u8/u16 | `fn_802488C8`, `fn_802555A0`, `fn_802482AC`, `fn_8024866C` and their prototypes | round 2: arguments 9+ as 4-byte ints; since round 3 `host_tu.py` gives calls with more than 8 arguments the definition's prototype, and these edits were removed |
| voice array pointer kept in a u32 (5 fault rebases per voice per frame) | `fn_802614CC` | widened once |
| aux FX DSP kernels are paired-single asm with low-match drafts | `fn_80263C94` (ReverbHI), `fn_80264F74` (Chorus) | `musyx_fx.cpp`: C versions (round 4, below) |

Host side: `__cvt_fp2unsigned` (os_dol.cpp) took a double while 325 game declarations pass
an f32 (`s32 __cvt_fp2unsigned(f32)`): every float -> unsigned conversion of the game
returned 0 (here: all MusyX pitches). It now takes the float from s0 when the upper half of
d0 is zero. MusyX f32 / u64 tables in host order (`tools/port/data_layouts.txt`: pitch ratio
tables, volume curves, chorus table, bit masks).

### Verification

* `FE9_TEST_SFX=0x46` (sample 842, DSP-ADPCM, 4561 samples, 32 kHz, played one octave
  down by its macro): voice start, pitch 0x0800, volume group 31 = 1.0, PB runs; the WAV
  matches an independent decode of the sample from `gcfesnd.samp` (`.sdir` coefficients,
  half-speed linear resampling) with normalized correlation **1.000**; peak 17876 = 0.68 x the
  sample peak (centre pan); L = R; no clipping; silence between the effects (RMS 0).
* SFX 0x46/0x47/0x48 every second: RMS 1500-5200 during each effect, peaks 17876-19860.
* `FE9_PAD_SCRIPT=700:1000 FE9_PAD_REPEAT=120 FE9_RUN_SECONDS=60`: silent until the title
  graphics crash at ~25 s (`fn_80109244`, P3); nothing in that stretch plays a sound by cue.

### Test hooks (`musyx_fx.cpp`)

`FE9_TEST_SFX=id[,id..]` (+ `FE9_TEST_SFX_EVERY=s`, `FE9_TEST_SFX_VOL=1` dumps the 32 volume
groups), `FE9_TEST_BGM=NAME` (+ `FE9_TEST_BGM_AT=s`, `FE9_TEST_BGM_DEF=1` dumps the cue
record): the game's own `fn_8024B754` / `fn_80148618` called as an interrupt once MusyX is
up. `FE9_TRACE_MUSYX=1` logs conversions, `=2` enables `fe9_dbg` prints. `FE9_TRACE_AX=3`
lists every command of every list.

## In-game audio (rounds 3-4, 2026-12-02)

Status of the standard run (`FE9_PAD_SCRIPT=700:1000 FE9_PAD_REPEAT=120 FE9_RUN_SECONDS=60`,
no `FE9_AUDIO=off`): game cue SFX at ~17-21 s (peak ~20300), the title ambience
`BGM_ENV_TITLE1` (a sequence) and a jingle from ~26 s (peak ~29500), no clipping, no DC;
the run then stops at ~33 s in `fn_8005D690` / `fn_8006EDA0` (graphics, chapter load: P3/P4).

### Fixes

| problem | where | fix |
|---|---|---|
| `gcfesnd.bin` cue / reverb / env tables big-endian | `musyx_data.cpp` | IS per-label walkers (`fe9_isbin_register`): cue records `p b4 w [b4 h2]`, table counts, SFX entries |
| sound-object vtable calls through raw words; names slot read as 8 bytes | `fn_801479C4` .. `fn_80148618`, wip `fn_801490C8`, `fn_80148A28`, `fn_80148D54`, `fn_80147188`, `fn_801451BC`, `fn_8014953C` | typed `fe9_vfn_` calls, `u32 names` slot |
| sequencer: `fn_802488C8` declared with other parameter types; `(x + 0x10000) == 0xFFFF` sentinel | `fn_80246288`, `fn_80243FB8`, `fn_80259584`, `fn_8025EF0C` | definition's prototype; `== 0xFFFFFFFF` |
| per-ms PB update lists built wrongly (volume blow-up after 8 s) | `fn_8025A3A4` | rewritten after the MusyX 2.0 `salBuildCommandList` |
| bus volumes negative for panned voices | `fn_8025CC38` | host `salCalcVolume` (hw_volconv) |
| full-scale DC at ~28 s: depop start value read as two swapped halves | `dsp_ax.cpp` SETUP | one s32 |
| crash at ~27 s on `sndSeqStop`: 8-byte stores into 32-bit VidList slots | `fn_80255B20` | rewritten on 32-bit slots |
| slot checkers call `fn_800EC1F8()` without its table | 24 checkers `fn_801CCF88` .. `fn_801E417C` | table passed |
| `.stm` header big-endian | `fn_800AFF28` -> `fe9_stm_header_to_host` | rate, sizes, both DSP-ADPCM channel headers |
| stream request / buffer double pointers stored as 8 bytes | wip `fn_800B412C`, `fn_800AFF28`, `fn_800AECC0` | 32-bit slots |
| stream slot buffer (0x14) and callback (0x10) are 32-bit words read as 8-byte pointers; callback passed as `(s32) fn` | `fn_8024BCE4` (`text_8024BC58.c`, copy in `text_80249DD0.c`), `fn_800AFF28` | `FE9_SBUF` / `FE9_SCB`, `fe9_c32(fn_800B0AEC)` |
| uncached mirror read (`buffer + 0x40000000`) of the first ADPCM byte | `fn_8024BCE4` | the buffer itself |
| reader thread sorts 32-bit pointers to a stack list (`fn_800B50FC` + comparator) | wip `fn_800B4C20` | native sort of the index list (same key: priority word 0x92) |
| linear SRC left images at 16 kHz - f for voices at ratio 0.5 (the "15 kHz" content) | `dsp_ax.cpp` | polyphase SRC as 4-tap Catmull-Rom |
| reverb / chorus kernels (paired-single asm) | `musyx_fx.cpp` | C versions with host state |

### Verification

* **Streamed BGM**: `FE9_TEST_BGM=BGM_MAP00 FE9_TEST_BGM_AT=2` (and `BGM_MAP01`): the WAV
  matches an independent DSP-ADPCM decode of the `.stm` (left channel at 0x100, right at
  0x100 + size (word 0x08) + 0x20; coefficients from the channel headers at 0x40 / 0xA0) with
  correlation **1.0000 on both channels**, residual < 0.1 %, same stream position at 5 s,
  9 s, 13 s, 16 s (no drift, no dropped buffers), gain 0.398; no clipping.
* **15 kHz content** (title ambience): every high peak sits at 16000 - f of a low-band tone of
  the voices played at ratio 0.5 (ratio 0x8000; three voice pairs at 0x4000 / 0x7E60 / 0x8000),
  at about the level linear interpolation predicts: resampler images, not sample content.
  After the change: high-frequency peaks -57..-62 dB below the total (was -38..-50 dB),
  energy above 10 kHz < 0.01 %; streams stay sample-exact (ratio 1.0).
* **Reverb / chorus** (synthetic run of the `musyx_fx.cpp` code): ReverbHI impulse response
  decays at 40.8 dB/s for time 1.5 s (RT60 1.47 s); chorus (10 ms, no variation) returns the
  input 162 samples later, correlation 1.0000, gain 1.000. In game: PoR's settings are reverb
  coloration 0, mix 0.8, time 1.5, damping 0.7, pre-delay 0.1, crosstalk 0; chorus 10 / 0 /
  500 ms. No voice in the scenes reached so far sends to aux A/B (`FE9_AUX_FX_STATS=1`: input
  0; PB mixer control without aux bits), so the effects are idle there.

### Open (in-game audio)

1. The aux sends: nothing reaches aux A/B in the title scenes. The menu sounds do send to aux A
   (reverb), found in the second comparison (EXACT_COMPARE.md). Aux B stays unused: Dolby Pro
   Logic II is always on.
2. The original ReverbHI pre-delay updates a wrong word (`preDelayLine + 0x1B8` instead of
   `preDelayPtr`), so on the console the pre-delay is one sample and that word of the buffer is
   overwritten. Reproduced in `musyx_fx.cpp` since the second comparison (EXACT_COMPARE.md); before,
   the reverb came 0.1 s late.
3. Bitfield / mixed-width fields in the stream and sequencer structures are only fixed where
   a crash or a wrong result showed them; other MusyX drafts (< 100 % match) are unverified.
4. Title music is the sequenced `BGM_ENV_TITLE1`; no `.stm` is opened before the run stops
   at ~33 s, so the streamed path is verified with the test hook only.

## What is missing for in-game sound (round 1, kept for history)

1. **Reaching `fn_800B412C`** (sound init) on the boot path, and the MusyX / sound-manager
   units compiling for the host (several are still stubs or drafts; SOUND.md 3 lists them).
2. **Game-side P3 issues in MusyX/manager C** that the HLE cannot fix: 8-byte reads of 32-bit
   slots (e.g. `fn_800B16EC` reads `*(s32**)(req + 4)`, a pointer kept in the ARQ `owner`
   word), pointers kept in u32 fields of the voice/stream structs, MusyX's file parsing
   (`.proj/.pool/.sdir`, big-endian, needs swaps or byte-wise reads), the CPU aux effects
   (reverb/chorus on s32 buffers, fine in host order).
3. **Byte-order decision**: host order is the default because MusyX writes PBs and lists with
   plain stores. If the port moves these structures to console order, set
   `FE9_AX_ORDER=be`. The game's AI tap `fn_800AEB90` reads the AI block byte-wise as
   big-endian; with host order its level meter (purpose unverified) reads swapped samples.
   THP mixes into the same block (`fn_800A3B90`) and must use the same rule.
4. **Not emulated**: ITD (PB 0x36, MusyX only for voices with `voice+0xF4 & 0x80000000`),
   the polyphase SRC coefficient ROM (linear instead), dpop decay into the buses, the
   compressor (0x12), the DSP cycle budget (MusyX estimates it from the bus clock at
   0x800000F8, which os_min fills with 162 MHz), surround/DPL2 output (main S is uploaded
   but not played), DVD audio streaming (`AISetStreamPlayState`: stored only; PoR streams
   BGM through MusyX).
5. **Interrupt timing**: AI interrupts come from `fe9_irq_post` and run at the game thread's
   next poll point. If the game CPU stays in host code for long, the FIFO underruns and the
   lookahead grows (FE9_TRACE_AI shows it). No fast-forward pacing yet (RD had one).
