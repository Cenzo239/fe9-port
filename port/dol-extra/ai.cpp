/* ai.cpp: GameCube audio interface (AI) DMA for fe9_host (docs/port/P5_AUDIO.md,
 * docs/port/SOUND.md 5.4).
 *
 * On the console the AI plays one DMA block after the other out of main memory. When a block
 * starts, the hardware latches its address/length and raises the AI DMA interrupt; the
 * callback then registers the next block with AIInitDMA. In PoR the callback is MusyX's
 * salAiCallback (fn_802632DC, 4 x 0x280-byte buffers = 4 x 5 ms at 32 kHz), wrapped by the
 * game's level tap (fn_800AEB90) and, during movies, by THP (fn_800A3B90). MusyX runs a whole
 * sound frame from it: AX command list -> DSP (dsp_ax.cpp writes the block two buffers ahead)
 * plus five 1 ms synth ticks.
 *
 * Here the output thread (snd_output.cpp) is the clock: it posts one interrupt per 5 ms block
 * it needs (fe9_irq_post: the handler runs on the game CPU at the next poll point), and every
 * interrupt (fe9_ai_interrupt) latches the registered block, hands a copy to the output FIFO
 * and calls the registered callback. Callback values are host function pointers, possibly
 * truncated to 32 bits by the game (fn_800A5048 keeps the previous callback in a u32 and
 * hands it back later): fe9_audio_fn resolves them. */
#include <stdio.h>
#include <stdlib.h>

#include <atomic>

#include "audio_hw.h"

namespace {
std::atomic<uint32_t> gAddr{0}, gLen{0};       /* registered block (cached GC address, bytes) */
std::atomic<uint64_t> gCb{0};                  /* AIRegisterDMACallback value as given */
std::atomic<bool> gOn{false};
std::atomic<uint32_t> gGen{1};
std::atomic<uint32_t> gDspRate{0};             /* AI_SAMPLERATE_32KHZ */
bool gInit = false;
/* streaming (DVD audio) registers: PoR does not stream from the disc drive; plain storage */
uint32_t gStreamState = 0, gStreamRate = 1, gStreamTrigger = 0;
uint8_t gVolL = 0, gVolR = 0;
uint64_t gStreamCb = 0;
}  // namespace

extern "C" {

uint32_t fe9_ai_generation(void) { return gGen.load(); }
uint32_t fe9_ai_rate(void) { return gDspRate.load() ? 48000 : 32000; }
int fe9_ai_running(void) { return gOn.load(); }

void fe9_ai_interrupt(void* genp) {
    uint32_t gen = (uint32_t)(uintptr_t)genp;
    if (gen != gGen.load() || !gOn.load()) {
        fe9_snd_ai_push(nullptr, 0, fe9_ai_rate(), gen);   /* stale: only counts as done */
        return;
    }
    /* the block that starts playing now: the one registered before this interrupt */
    uint32_t a = gAddr.load(), n = gLen.load();
    fe9_snd_ai_push(a && n ? fe9_audio_ptr(a) : nullptr, n, fe9_ai_rate(), gen);
    if (void* fn = fe9_audio_fn(gCb.load())) ((void (*)(void))fn)();
}

void fe9_AIInit(uint8_t* stack) {
    (void)stack;
    if (!gInit) {
        gInit = true;
        gDspRate = 0;
        fe9_snd_output_start();
    }
}
void fe9_AIReset(void) { gInit = false; }
int fe9_AICheckInit(void) { return gInit; }

uintptr_t fe9_AIRegisterDMACallback(uintptr_t cb) {
    uint64_t old = gCb.exchange(cb);
    return (uintptr_t)old;
}
void fe9_AIInitDMA(uint64_t start, uint32_t length) {
    gAddr = fe9_audio_gc(start) & ~31u;
    gLen = length & ~31u;
}
void fe9_AIStartDMA(void) {
    if (!gInit) fe9_AIInit(nullptr);
    gOn = true;
}
void fe9_AIStopDMA(void) {
    if (gOn.exchange(false)) {
        gGen++;
        fe9_snd_ai_reset();
    }
}
int fe9_AIGetDMAEnableFlag(void) { return gOn.load(); }
uint32_t fe9_AIGetDMABytesLeft(void) { return gLen.load(); }
/* the SDK returns the physical address (game code adds 0x80000000) */
uint32_t fe9_AIGetDMAStartAddr(void) { return gAddr.load() & 0x3FFFFFFFu; }
uint32_t fe9_AIGetDMALength(void) { return gLen.load(); }
void fe9_AISetDSPSampleRate(uint32_t rate) { gDspRate = rate ? 1 : 0; }
uint32_t fe9_AIGetDSPSampleRate(void) { return gDspRate.load(); }

uintptr_t fe9_AIRegisterStreamCallback(uintptr_t cb) {
    uint64_t old = gStreamCb;
    gStreamCb = cb;
    return (uintptr_t)old;
}
uint32_t fe9_AIGetStreamSampleCount(void) { return 0; }
void fe9_AIResetStreamSampleCount(void) {}
void fe9_AISetStreamTrigger(uint32_t t) { gStreamTrigger = t; }
uint32_t fe9_AIGetStreamTrigger(void) { return gStreamTrigger; }
void fe9_AISetStreamPlayState(uint32_t s) { gStreamState = s; }
uint32_t fe9_AIGetStreamPlayState(void) { return gStreamState; }
void fe9_AISetStreamSampleRate(uint32_t r) { gStreamRate = r; }
uint32_t fe9_AIGetStreamSampleRate(void) { return gStreamRate; }
void fe9_AISetStreamVolLeft(uint8_t v) { gVolL = v; }
uint8_t fe9_AIGetStreamVolLeft(void) { return gVolL; }
void fe9_AISetStreamVolRight(uint8_t v) { gVolR = v; }
uint8_t fe9_AIGetStreamVolRight(void) { return gVolR; }
}
