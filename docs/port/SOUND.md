# PoR sound system (port research, PORT_PLAN 4.3)

Status: research (P0/P1); implementation and current state in `docs/port/P5_AUDIO.md` (the
AX HLE of section 8 A runs under the game's MusyX: sound effects play; music not yet).
Sources: the fepor C of the sound block, the game sound
manager in `src/game/r800AE5A8`, a `bl` scan of `orig/GFEE01/sys/main.dol` (same method as
`tools/port/sdk_calls.py`), Dolphin master (`Source/Core/Core/HW/DSPHLE/UCodes/`, read
2026-12-01) and RD's `port-plan:docs/port/P4_SOUND.md`. Function names in *italics* are
the probable MusyX names, inferred from argument shapes and behaviour; nothing in the DOL
names them. The open MusyX decomp (doldecomp/ttyd `libs/musyx`, MusyX 2.0, same AX ucode
0x3AD3B7AC) confirms the identifications and the data layouts (P5_AUDIO.md).

## 1. Summary

* The sound block is **Factor 5 MusyX** (GameCube "sal"/"hw" layers), not a custom driver.
  The game-side manager (0x800AE5A8..0x800B4FF8) calls the MusyX `snd*` API only.
* MusyX here does **not** ship its own mixing microcode: its DSP task is an
  **AX-family ucode**. It speaks the AX mail protocol (`0xBABE0000 | size`, then the
  command-list address), writes the AX command list (opcodes 0x00..0x12 with AX argument
  sizes) and AX GameCube parameter blocks (0xC4 bytes, every field at the AXPB offset).
* The ucode at `lbl_802A26A0` (0x1EC0 bytes) hashes to **0x3AD3B7AC** with Dolphin's
  `HashEctor` (recomputed from the DOL for this doc). Dolphin's `UCodeFactory` maps
  0x3AD3B7AC to **`AXUCode`** (comment "Naruto 3, Paper Mario - The Thousand Year Door"); it is
  **not** in the Zelda ucode list. So Dolphin's AX HLE already plays PoR.
* Recommendation (section 8): keep MusyX and the game manager as compiled C, and emulate
  below them: a host AX-ucode HLE behind the DSP mailbox, host ARAM/ARQ and an AI DMA
  output thread. Replacing MusyX at its API would mean rewriting MusyX.

## 2. Layers and address ranges

```
game code (event-script commands 0x80149734.., sound objects in unit r80143784)
   |   fn_801475FC "play SE by cue name" (430 call sites), fn_80147578 (66), ...
game sound manager  0x800AE5A8..0x800B4FF8 (src/game/r800AE5A8)       43 entry points
   |   32 MusyX API functions, 104 call sites (section 6)
MusyX               0x80243F50..0x80265430 (359 functions, 0x21570 bytes, fepor)
   |   synth/macro VM, sequencer, voices, streams, aux FX (CPU), salBuildCommandList
   |   DSP*  AR/ARQ*  AI*  (Dolphin SDK, decompiled in src/dolphin)
DSP task: AX ucode 0x3AD3B7AC   ARAM 16 MB   AI DMA 32 kHz
```

Other AI/DSP users: the THP movie player (`fn_800A3A68`..`fn_800A5048`, chains the AI DMA
callback and mixes movie audio into the AI buffer), `__CARDUnlock` (CARD ucode
0x65D6CC6F) and the GBA link (`__GBAX02`, GBA ucode 0xDD7E72D5) also add DSP tasks; the SDK
task switcher (`__DSPHandler`, `src/dolphin/dsp/dsp_task.c`) interleaves them with the
sound task.

Disc data (`files/Sound/`): MusyX project output `gcfesnd{,_etc,_magic}.{proj,pool,sdir,samp}`
(the DOL holds these suffixes), `gcfesnd.bin/.etbl/.stbl/.slib` (game tables; the DOL opens
`sound/gcfesnd.bin`), and 81 BGM streams `*_32k.stm` (header word 0x7D00 = 32000 Hz; the
manager streams them itself, section 5.3).

## 3. MusyX identification

Function-by-function match with the MusyX GameCube hardware layer (as known from other
GameCube decomps; names are the MusyX source names):

| PoR | MusyX | evidence |
|---|---|---|
| `fn_8025EC48` | *sndInit*(voices, music, sfx, studios, flags, aramSize) | clamps voices to 64 and studios to 8, rate 32000, calls hwInit, ARAM init |
| `fn_80261620` | *hwInit*(&rate, voices, studios, flags) | salInitAi(callback) -> salInitDspCtrl -> (flags&8: compressor on) -> salInitDsp -> enable IRQ -> salStartAi |
| `fn_8026341C` | *salInitAi* | 4 x 0x280-byte AI buffers, `AIRegisterDMACallback(fn_802632DC)`, `*rate = 0x7D00` |
| `fn_802632DC` | *salAiCallback* (AI DMA interrupt) | next buffer `AIInitDMA(base + i*0x280, 0x280)`, stamps `OSGetTick`, runs the frame callback if the DSP is idle, else marks it pending |
| `fn_802634E4` | *salStartAi* | `AIStartDMA()` |
| `fn_80263504` | *salAiGetDest* | `base + ((cur+2)%4)*0x280` |
| `fn_80263534` | *salInitDsp* | fills a DSPTaskInfo, `DSPInit`, `DSPAddTask`, spins until the init callback fired |
| `fn_80263608` | *salCtrlDsp* | `salBuildCommandList(dest, salGetStartDelay())`, then the two mails (section 4) |
| `fn_8026367C` | *salGetStartDelay* | ticks since the last AI interrupt, in microseconds-ish units |
| `fn_8025A3A4` | *salBuildCommandList* | section 5 |
| `fn_802596A8` | *salInitDspCtrl* | allocates PBs (0xC4), PB update lists (0x80), ITD buffers (0x40), studio buffers |
| `fn_802614CC` | *hwIRQHandler* (frame callback) | salCtrlDsp, then 5 x 1 ms synth ticks (`fn_802616E4(i)`, `fn_80247358(0x100)`, `fn_80249E3C(0x100)`), stream/sample updates |
| `fn_8026372C` / `fn_802636F4` | *hwDisableIrq* / *hwEnableIrq* | nested OSDisable/RestoreInterrupts counter; wraps every API call |
| `fn_802637A4` / `fn_802637D0` / `fn_80263800` | *salMalloc* / *salMallocPhys* / *salFree* | calls through the hook table `lbl_80363F18` set by *sndSetHooks* (`fn_802624DC`) |
| `fn_802627EC`, `fn_80262B74`, `fn_80262200`, `fn_802625F8` | *aramInit*, *aramStoreData*, *aramUploadData*, ARQ queue post | section 5.3 |
| `sound_80243FB8.c` (`fn_80243FB8`..) | seq/synth/macro code | `SynthVoice`, macro VM (`SynthInsn` bitfields), audio groups, key/sample tables |

The ucode is MusyX's DSP image only in the sense that MusyX links it; its protocol and data
layout are AX (sections 4, 5). The hash 0x3AD3B7AC is shared with Paper Mario TTYD and
Naruto 3 per Dolphin's comment, so it is presumably the AX build that MusyX of that era
bundled (guess: the exact provenance is not visible in the DOL).

## 4. DSP boot and mail protocol

### 4.1 Task (`fn_80263534`, DSPTaskInfo at `lbl_80364840`)

| off | field | value |
|---|---|---|
| 0x04 | priority | 0 |
| 0x0C | iram_mmem_addr | `lbl_802A26A0` (ucode, 0x1EC0 bytes, `.data`) |
| 0x10 | iram_length | `lbl_803670D0` = 0x1EC0 |
| 0x14 | iram_addr | 0 |
| 0x18 | dram_mmem_addr | `lbl_803648A0` (0x2000-byte .bss buffer) |
| 0x1C | dram_length | 0x2000 |
| 0x20 | dram_addr | 0 |
| 0x24 / 0x26 | init / resume vector | 0x10 / 0x30 |
| 0x28 | init_cb | `fn_80263384`: `dspIdle (lbl_80368B18) = 1`, `booted (lbl_80368B08) = 1` |
| 0x2C | res_cb | `fn_80263394`: `dspIdle = 1`; if a frame is pending (`lbl_80368B14`) run the frame callback now |
| 0x30 | done_cb | `fn_802633F8`: `OSWakeupThread(&lbl_80368B00)` |
| 0x34 | req_cb | NULL |

Boot is the SDK's `__DSP_boot_task`: CPU mails `0x80F3A001, iram_mmem_addr, 0x80F3C002,
iram_addr, 0x80F3A002, iram_length, 0x80F3B002, 0, 0x80F3D001, init_vector` (Dolphin hashes
the IRAM image at this point). `fn_80263534` busy-waits on `lbl_80368B08`.

### 4.2 Per-frame sequence (every 5 ms AI interrupt)

```
AI DMA IRQ -> fn_802632DC: AIInitDMA(next 0x280 buffer); lastTick = OSGetTick()
   if dspIdle: fn_802614CC()                         (else pending = 1)
fn_802614CC -> fn_80263608(dest = fn_80263504()):
   fn_8025A3A4(dest, delay)                          build list at lbl_80368A88
   dspIdle = 0; PPCSync()
   DSPSendMailToDSP(0xBABE0000 | firstChunkBytes)    (lbl_80368A84)
   while (DSPCheckMailToDSP()) ;
   DSPSendMailToDSP(cmdListAddr)                     (lbl_80368A88, cached 0x8xxxxxxx)
   while (DSPCheckMailToDSP()) ;
   ... then 5 x 1 ms synth updates on the CPU
DSP: process list, mail 0xDCD10002 (yield)
__DSPHandler (single task): DSPSendMailToDSP(0xCDD10003) (continue), res_cb -> dspIdle = 1
   (if a frame was pending, res_cb runs fn_802614CC right away)
```

`DSPCheckMailFromDSP`/`DSPReadMailFromDSP` are only used inside the SDK (`__DSPHandler`,
`__DSP_boot_task`); MusyX itself never reads mail. The DSP→CPU mails are the standard task
mails 0xDCD10000 (init), 0xDCD10001 (resume), 0xDCD10002 (yield), 0xDCD10003 (done);
Dolphin's `AXUCode::SignalWorkEnd` sends 0xDCD10002 after each list. With CARD/GBA tasks
present the SDK answers 0xCDD10001 and switches tasks (`__DSP_exec_task`), and the sound task
is resumed later (`0xDCD10001` -> res_cb).

Size unit: MusyX puts the byte length (rounded up to 4) in the 0xBABE mail and in the
`0x0D` "more" command; Dolphin treats the value as a count of u16 words (`CopyCmdList(addr,
size)` copies `size*2` bytes), which only over-reads. A host HLE should parse until 0x0F/0x0D
and ignore the size.

## 5. Data written for the DSP

### 5.1 Command list (`fn_8025A3A4`)

Built in 0x180-byte chunks inside the 0x800-byte buffer `lbl_80368A88`; when a chunk is
nearly full the builder writes `0x0D, addrHi, addrLo, [len]` to chain to the next chunk (len
patched in later). Per studio (PoR has 1 studio):

| op | args (u16) | MusyX use | Dolphin AX name |
|---|---|---|---|
| 0x00 | addr(2) | studio "setup" block (`studio+0x00`, 0x36 bytes = 9 x {init hi, lo, delta}) | CMD_SETUP |
| 0x01 | addr(2), volMain, volAuxA, volAuxB | per input-studio mix (`studio+0x58 + 12i`), source = other studio's previous main LRS | CMD_DL_AND_VOL_MIX |
| 0x02 | addr(2) | first PB of the sorted voice chain | CMD_PB_ADDR |
| 0x03 | - | process the PB chain | CMD_PROCESS |
| 0x04 | upAddr(2), dlAddr(2) | aux A: upload this frame, download the CPU-processed one (`studio+0x30..0x38`, 3-buffer ring by `lbl_80368AD3`), only if an aux A callback is set (`studio+0xAC`) | CMD_MIX_AUXA |
| 0x05 | upAddr(2), dlAddr(2) | aux B, same, if `studio+0x54 == 0` and an aux B callback is set (`studio+0xB0`) | CMD_MIX_AUXB |
| 0x10 | addr(2), addr2(2) | instead of 0x05 when `studio+0x54 != 0` (DPL2/surround studio: guess): aux B LR (`studio+0x3C`, double buffer `lbl_80368AD4`) | CMD_MIX_AUXB_LR |
| 0x06 | addr(2) | upload main LRS (`studio+0x28 + 4*lbl_80368AD4`) | CMD_UPLOAD_LRS |
| 0x11 | addr(2) | `lbl_80368A98` (0x280 zero buffer) | CMD_SET_OPPOSITE_LR |
| 0x09 | addr(2) | mix other studios' main (`studio+0x51`) | CMD_MIX_AUXB_NOWRITE |
| 0x12 | 0x8000, 0x000A, table(2) | compressor, only if `lbl_80368A8C` (hwInit flags & 8; PoR passes flags = 1, so not emitted) | CMD_COMPRESSOR |
| 0x0E | surroundAddr(2), outAddr(2) | write the stereo frame into the AI buffer `dest` | CMD_OUTPUT |
| 0x0F | - | end | CMD_END |
| 0x0D | addr(2), len | next chunk | CMD_MORE |

Studio buffers (`fn_802596A8`): `studio+0x28` 0x3C00 bytes = 8 x 0x780 (one 0x780 block =
3 channels (L, R, S) x 160 s32 = one 5 ms frame). The builder also estimates DSP cycles per
voice (`tick`, tables `lbl_80283068`, `lbl_802A1BC0`) and drops voices once the estimate
exceeds the frame budget derived from the bus clock at `0x800000F8`; a host must keep that
word at 162000000 so the budget matches the console.

### 5.2 Parameter block (0xC4 bytes, one per voice, `*(voice+0)`)

Exactly Dolphin's `AXPB` (AXStructs.h) up to `loop_counter`; MusyX allocates and flushes
only 0xC4 bytes (Dolphin's struct is 0xF4 with padding, so a host HLE must read/write 0xC4).

| off | AXPB field | MusyX writes |
|---|---|---|
| 0x00/02 | next_pb | chain in priority order (`fn_8025A14C` sorts voices); 0 ends |
| 0x04/06 | this_pb | own address (init) |
| 0x08 | src_type | `voice+0xCC` |
| 0x0A | coef_select | `voice+0xCE` |
| 0x0C | mixer_control | bits 0x1/0x2/0x4 main L/R/S, 0x8 main ramp, 0x10/0x20 auxA L/R, 0x40 ramp, 0x80 auxA S, 0x100 ramp, 0x200/0x400 auxB L/R, 0x800 ramp, 0x1000 auxB S, 0x2000 ramp, 0x4000 (DPL2 auxB-from-S). This is the layout Dolphin calls "newer GameCube ucodes" (`ConvertMixerControl`, every CRC except 0x4E8A8B21) |
| 0x0E | running | 1 on start; stopped via a PB update (word 7) |
| 0x10 | is_stream | 1 for stream voices (sample types 4, 5, 6) |
| 0x12..0x34 | mixer: mainL, mainR, auxAL, auxAR, auxBL, auxBR, auxBS, mainS, auxAS (vol, delta) | from `voice+0x4C..0x5C` |
| 0x36..0x42 | itd: on, addr (per-voice 0x40 buffer), offsets, targets | only when `voice+0xF4 & 0x80000000` |
| 0x44..0x50 | updates: num_updates[5], data addr (per-voice 0x80 list) | 1 ms sub-frame updates, below |
| 0x52..0x62 | dpop | DSP-owned |
| 0x64/0x66 | vol_env cur / delta | ADSR from `fn_80257EE4` |
| 0x6E | looping | 1 looped, 0 one-shot (loop start = ARAM zero buffer `lbl_80368A68`) |
| 0x70 | sample_format | 0x00 DSP-ADPCM, 0x0A PCM16, 0x19 PCM8 |
| 0x72..0x7C | loop / end / current address | ARAM addresses in format units: ADPCM nibbles (byte*2), PCM16 samples (byte/2), PCM8 bytes |
| 0x7E..0x9C | ADPCM coefs[16] | from the sample header |
| 0x9E | gain | 0 / 0x800 (PCM16) / 0x100 (PCM8) |
| 0xA0..0xA4 | pred_scale, yn1, yn2 | header / stream restart point |
| 0xA6/0xA8 | src ratio hi/lo | pitch (16.16) |
| 0xAA..0xB2 | cur_addr_frac, last_samples[4] | zeroed on start |
| 0xB4..0xB8 | adpcm loop pred_scale, yn1, yn2 | |
| 0xBA..0xC0 | lpf on, yn1, a0, b0 | `voice+0xD4..0xD8` |
| 0xC2 | loop_counter | cleared; read back for stream loop handling |

PB update entries (`{u16 wordOffset, u16 value}`, up to 5 groups, counts at 0x44+2k):
word 7 (`running`, 1/0), 0x32/0x33 (`vol_env`), 0x53/0x54 (`src ratio`) and the
volume-delta words from `lbl_80283088` = {0x0A, 0x0C, 0x18, 0x0E, 0x10, 0x1A, 0x12, 0x14,
0x16} (mixer deltas set to 0 when a ramp ends). Dolphin applies these per ms
(`ApplyUpdatesForMs`).

### 5.3 ARAM and streaming

* Boot (`fn_800B412C`, game): `ARInit(lbl_80312BD0, 8)`, `ARQInit`, `AIInit(0)`,
  `ARAlloc(0xBFC000)`, then *sndInit*(64, 64, 64, 1, flags 1, 0xBFC000).
* *aramInit* (`fn_802627EC`): zeroes ARAM `base..base+0x500` through ARQ (the silent
  one-shot loop target), sample area `base+0x500 .. base+aramSize` (`fn_80262AF0`,
  `fn_80262B14`).
* All MusyX ARAM traffic goes through two 16-slot ARQ request rings (`lbl_80363F28` low,
  `lbl_803641AC` high; owner 0x2A, MRAM->ARAM, callback `fn_80262558`):
  `fn_80262B74` *aramStoreData* (sample banks on *sndPushGroup*; optional chunked user upload
  callback set by *sndSetSampleDataUploadCallback* `fn_80258D74` -> `fn_80262B1C`, chunk >=
  `ARQGetChunkSize()`), `fn_80262200`/`fn_802625F8` *aramUploadData* (stream buffers, high
  priority).
* Game-side ARQ users: the BGM streamer `fn_800AECC0` / `fn_800AFF28` (reads 0x8000-byte
  chunks of a `.stm` either from DVD `fn_800B49E0` or from an ARAM cache via
  `ARQPostRequest(..., ARAM->MRAM)`), `fn_800B125C`, `fn_800B1368`, the reset path
  `fn_800B46D8` (ARAM base+0x500 -> MRAM below 0x81200000, then `OSSetSaveRegion`) and the
  generic ARAM file cache at 0x801EC7B8..0x801ED848 ("ARAM::Reconstruct").
* BGM: the manager opens two MusyX streams per song (*sndStreamAllocEx* `fn_8024C97C`,
  0xE00 samples, pan 0 / 0x7F, callback `fn_800B0AEC`, user id `| 0x100` for the right
  channel); the callback copies raw DSP-ADPCM bytes (flag 0x100) or PCM16 from the MRAM
  double buffer. MusyX uploads the stream buffer to ARAM and the DSP plays it from there.

### 5.4 AI

* MusyX: 32000 Hz, 4 x 0x280 bytes = 160 stereo s16 frames = 5 ms per DMA
  (`fn_8026341C`, `fn_802632DC`). DSP `CMD_OUTPUT` writes big-endian interleaved s16 into
  `dest`.
* The game then wraps the MusyX callback: `fn_800B412C` registers `fn_800AEB90`
  (saving the old callback at `lbl_80317338+0x6D8`). It calls MusyX's handler, then reads
  the current DMA block (`AIGetDMAStartAddr`, `AIGetDMALength`, must be <= 0x280) byte-wise
  as big-endian and keeps the left channel in a 4 x 0x400-sample ring (`+0x6DC`). Purpose
  unverified (level meter or mic/lip-sync style tap: guess).
* THP: `fn_800A5048` registers `fn_800A3B90`, which chains the previous callback and mixes
  movie audio into the block at `AIGetDMAStartAddr()`; `fn_800A4FF8` restores the old
  callback. `fn_800A3A68` uses `AIGetDSPSampleRate` (32 vs 48 kHz step).

## 6. Game -> MusyX entry points (all from the manager 0x800AE5A8..0x800B4FF8)

32 functions, 104 call sites. No other game code calls MusyX directly.

| addr | sites | callers | probable MusyX call |
|---|---|---|---|
| `fn_8025EC48` | 1 | `fn_800B412C` | *sndInit* |
| `fn_802624DC` | 1 | `fn_800B412C` | *sndSetHooks* (malloc/free) |
| `fn_8025ED80` | 1 | `fn_800B27BC` | *sndIsInstalled* |
| `fn_80263CF0` | 1 | `fn_800B412C` | *sndAuxCallbackPrepareReverbHI* (6 floats at +0x1C8) |
| `fn_80263830` | 1 | `fn_800B412C` | *sndAuxCallbackPrepareReverbSTD* (5 floats at +0x140) |
| `fn_80265230` | 1 | `fn_800B412C` | *sndAuxCallbackPrepareChorus* (base 10, variation 0, period 500) |
| `fn_80264B7C` | 1 | `fn_800B412C` | *sndAuxCallbackPrepareDelay* (9 ints at +0x3C) |
| `fn_8024BA38` | 1 | `fn_800B412C` | *sndSetAuxProcessingCallbacks* (aux A = ReverbHI `fn_80263C94`, aux B = Chorus `fn_80264F74`) |
| `fn_8024B8EC` | 1 | `fn_800B412C` | *sndVolume*(vol, time, group) |
| `fn_8024B94C` | 2 | `fn_800B412C`, `fn_800B28FC` | *sndOutputMode* (0 mono? / 1 stereo / 2 surround; game option `MCFG_SND_OUTPUT`) |
| `fn_80258D94` | 4 | `fn_800B34B0`, `fn_800B47F0` | *sndPushGroup* (load audio group, uploads samples) |
| `fn_802590E0` | 1 | `fn_800B3194` | *sndPopGroup* |
| `fn_80258D74` | 3 | `fn_800B34B0`, `fn_800B47F0` | *sndSetSampleDataUploadCallback*(cb, 0x20000) |
| `fn_80259584` | 1 | `fn_800B26B0` | *sndSeqPlayEx* (group, song, ...) |
| `fn_8024B370` | 7 | `fn_800B22D8`.. `fn_800B26B0` | *sndSeqGetValid* |
| `fn_8024B3A0` | 3 | `fn_800B22D8`, `fn_800B25EC`, `fn_800B26B0` | *sndSeqStop* |
| `fn_8024B420` | 2 | `fn_800B2648`, `fn_800B26B0` | *sndSeqPause* or *sndSeqContinue* (1-arg seq op) |
| `fn_8024B458` | 1 | `fn_800B26B0` | *sndSeqMute* (3 args) |
| `fn_8024B4B0` | 5 | `fn_800B24D8`, `fn_800B2584`, `fn_800B2648`, `fn_800B26B0` | *sndSeqVolume*(vol, time, seq, mode) |
| `fn_8024B518` | 4 | `fn_800B22D8` | seq MIDI controller set (-> `fn_8025F534`) |
| `fn_8024B754` | 1 | `fn_800B1E98` | *sndFXStartEx*(fx, vol, pan, studio) |
| `fn_8024B654` | 9 | `fn_800B1BFC`.. `fn_800B1E98` | *sndFXCtrl*(voice, ctrl, value) |
| `fn_8024B6B4` | 2 | `fn_800B1DEC`, `fn_800B1E98` | *sndFXCtrl14* |
| `fn_8024B714` | 2 | `fn_800B1E44`, `fn_800B4080` | *sndFXKeyOff* |
| `fn_8024B7DC` | 2 | `fn_800B1B24`, `fn_800B4080` | *sndFXCheck* |
| `fn_8024B828` | 3 | `fn_800B1B80` | FX distance helper (ctrl 0x1F from distance, ctrl 0x4F on/off); not a stock MusyX call as far as known |
| `fn_8024C97C` | 4 | `fn_800AFF28` | *sndStreamAllocEx* |
| `fn_8024CE1C` | 3 | `fn_800AFF28`, `fn_800B412C` | *sndStreamAllocLength* |
| `fn_8024CE60` | 24 | `fn_800AF0B4`, `fn_800AF7F0`, `fn_800AF96C`, `fn_800AFAFC`, `fn_800AFF28`, `fn_800B1720` | *sndStreamMixParameterEx*(stream, vol, pan, span, fx) |
| `fn_8024D3C4` | 2 | `fn_800AF71C` | *sndStreamFrq* |
| `fn_8024DA2C` | 8 | `fn_800AF0B4`, `fn_800AFE0C`, `fn_800B080C` | *sndStreamFree* |
| `fn_8024E100` | 2 | `fn_800B1720` | *sndStreamActivate* |

The manager's own 43 entry points are reached from the sound-object/event-script layer in
unit `r80143784` (0x80145000..0x80149D4C, mostly virtual methods and script command
handlers called through tables). Most used from the rest of the game: `fn_801475FC`
(start SE by cue name, 430 sites), `fn_80147578` (SE at a 3D position, 66),
`fn_80147548` (C++ form, 24), `fn_80146C94` (find BGM slot by name, 24), `fn_801481CC`
(19), `fn_8014876C` (fade, 16), `fn_80148980` (stop with fade, 13), `fn_80147188` (stop all
with fade, 11), `fn_8014832C` (start named FX in a channel, 11), `fn_80146AF0`/`fn_80146B00`
(sound enable flag, 11/8). Cue names resolve through `fn_8000D2BC`.

## 7. Dolphin DSP HLE status for 0x3AD3B7AC

From `UCodes.cpp` (`UCodeFactory`), master:

```
case 0x3ad3b7ac:  // Naruto 3, Paper Mario - The Thousand Year Door
case 0x3daf59b9:  // Alien Hominid
case 0x4e8a8b21:  ...
case 0x07f88145:  ...
case 0xe2136399:  ...
case 0x3389a79e:  ...
  return std::make_unique<AXUCode>(dsphle, crc);
```

* Handled by **`AXUCode`** (AX.cpp), not by `ZeldaUCode` (Zelda.cpp's flag table lists
  0x86840740, 0x6CA33A6D, 0xD643001F, 0x6BA3B3EA, 0x24B22038, 0x2FCDF1EC, 0xDF059F68,
  0x4BE6A5CB, 0x267FD05A, 0x42F64AC4, 0x56D36052, 0x6C3F6F94, 0xB7EB9A9C, 0xEAEB38CC only).
* CRC-specific behaviour in AX.cpp applies only to 0x4E8A8B21 (old mixer_control layout, no
  LPF, no compressor). For 0x3AD3B7AC Dolphin uses the PB with LPF, the newer
  mixer_control bits and supports opcode 0x12; that matches what `fn_8025A3A4` writes.
* Known Dolphin AX HLE gaps that matter here: ITD (PB 0x36..) is not implemented
  ("This will only matter once we have ITD support"); MusyX only enables it for voices with
  `voice+0xF4 & 0x80000000`. The polyphase resampler (src_type 0) needs the DSP coefficient
  ROM table; without it Dolphin falls back to linear.
* Hash check: Dolphin's `Common::HashEctor` (`crc ^= byte; crc = rotl(crc, 3)` over the
  IRAM image) over the 0x1EC0 bytes at `lbl_802A26A0` gives 0x3AD3B7AC.

## 8. Recommendation

**A. AX-ucode HLE under MusyX (recommended).** Compile MusyX (0x80243F50..0x80265430) and
the manager as game C, like the rest of fepor, and emulate the hardware below them:

* DSP: `DSPInit`, `DSPAddTask` (record the task; "boot" = call init_cb), `DSPSendMailToDSP`
  (state machine: `0xBABExxxx` -> next mail is the list address -> run the list ->
  call res_cb as the 0xDCD10002/0xCDD10003 round trip would), `DSPCheckMailToDSP` (always 0),
  `DSPCheckMailFromDSP`/`DSPReadMailFromDSP` (unused by MusyX). CARD/GBA tasks
  (`__CARDUnlock`, `__GBAX02`) go away with the host CARD/GBA layers; the SDK task switcher
  is not needed.
* AX list interpreter: opcodes 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x09, 0x0D, 0x0E,
  0x0F, 0x10, 0x11 (0x12 only if flags & 8). PB processing: 5 x 1 ms with PB updates,
  DSP-ADPCM/PCM8/PCM16 from host ARAM, src_type (polyphase/linear/none), vol_env, mixer
  ramps per mixer_control, LPF, dpop, loop/end/stream handling, write back 0xC4 bytes. Aux
  A/B upload/download buffers so MusyX's CPU reverb/chorus callbacks run unchanged.
* ARAM: `ARInit`, `ARAlloc`, `ARGetBaseAddress`, `ARGetSize`, `ARQInit`, `ARQPostRequest`
  (memcpy + callback, both directions), `ARQGetChunkSize`, `ARQFlushQueue`, `ARQCheckInit`
  over a 16 MB host buffer.
* AI: `AIInit`, `AIRegisterDMACallback` (return the previous one: the game and THP chain),
  `AIInitDMA`, `AIStartDMA`, `AIGetDMAStartAddr`, `AIGetDMALength`, `AIGetDSPSampleRate`.
  An output thread (RD `snd_output.cpp`) consumes one 0x280-byte big-endian block per 5 ms
  and raises the callback as an interrupt under the "CPU" lock.
* Window/word requirements: bus clock at 0x800000F8 (MusyX DSP budget), the command list
  and PBs hold 0x8xxxxxxx addresses (mask to the window), every DSP-visible field is a u16
  written by C, so the HLE needs one consistent byte-order rule with the port's memory
  model; the AI block must stay big-endian for `fn_800AEB90` and THP or those two get host
  shims.
* Reuse from RD: ADPCM decoder, resampler and the CoreAudio/WAV/null output of
  `snd_engine.cpp`/`snd_output.cpp`; RD's nw4r front end and `snd_fx.cpp` are not needed
  (MusyX does its own FX on the CPU).
* Licence note: Dolphin is GPL-2.0-or-later; use it as a behavioural reference, not as code
  to paste, unless the port's licence allows it.

Cost: ~25 SDK functions plus an AX interpreter of roughly RD-mixer size. Everything above it
(macro VM, sequencer, voice allocation, MusyX file parsing, aux FX, the BGM streamer) stays
original, so music and SFX behave like the console by construction.

**B. Replace at entry points (fallback).** Replacing at the MusyX API means implementing the
32 calls of section 6, which implies reimplementing MusyX: the `.proj/.pool/.sdir/.samp`
loader, the SFX/sound macro VM, the song sequencer (*sndSeqPlayEx* and its controls),
keymaps/layers, ADSR, the stream API and the four aux effects, with no reference engine to
port (RD had nw4r). Replacing one level higher (the manager's 43 entry points,
`fn_800AF704`..`fn_800B4C20`) still needs the same engine. Only worth it if the AX HLE turns
out to be blocked; the mixer, decoder and output would be shared either way.
