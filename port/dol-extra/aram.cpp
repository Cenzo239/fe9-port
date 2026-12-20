/* aram.cpp: ARAM (AR) and the ARAM request queue (ARQ) of the GameCube SDK over a 16 MB host
 * buffer (docs/port/P5_AUDIO.md, docs/port/SOUND.md 5.3).
 *
 * The game calls the SDK names; tools/port/gen_data.py turns those still-undefined names into
 * forwards to the fe9_<name> functions here (`b _fe9_ARQPostRequest`), so the prototypes are
 * the SDK's (include/dolphin/ar.h).
 *
 * Transfers are memcpy and complete at once; the completion callbacks run as interrupts
 * (fe9_irq_post of the OS layer), i.e. after the caller's interrupts-disabled section, as on
 * the console where the ARQ interrupt arrives once the DMA is done. MusyX relies on this: its
 * ARQ post (fn_802625F8) bumps the ring count after ARQPostRequest returns.
 *
 * ARAM layout as the SDK makes it: 0x0000-0x3FFF reserved (DSP), ARAlloc hands out blocks
 * from 0x4000 upward (PoR: one ARAlloc(0xBFC000) for MusyX at boot). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <mutex>

#include "audio_hw.h"

namespace {
constexpr uint32_t kAramSize = FE9_ARAM_SIZE;    /* 16 MB */
constexpr uint32_t kAramBase = 0x4000;           /* first user byte (SDK __AR_StackPointer) */
uint8_t* gAram = nullptr;
std::once_flag gAramOnce;
uint32_t gStack = kAramBase;                     /* ARAlloc stack pointer */
uint32_t gAllocs[64];                            /* ARAlloc block lengths, for ARFree */
int gNumAllocs = 0;
bool gArInit = false, gArqInit = false;
uint32_t gChunk = 4096;                          /* ARQ chunk size (SDK default) */
uint64_t gArCb = 0;                              /* ARRegisterDMACallback */
std::mutex gMx;
int gTrace = -1;

bool trace() {
    if (gTrace < 0) gTrace = getenv("FE9_TRACE_ARAM") ? 1 : 0;
    return gTrace == 1;
}

/* one transfer; type 0 = MRAM -> ARAM, 1 = ARAM -> MRAM. Addresses outside ARAM are clamped
   (the console wraps; a log line says so). */
void dma(uint32_t type, uint64_t mram, uint32_t aram, uint32_t len) {
    uint8_t* ar = fe9_aram();
    aram &= kAramSize - 1;
    if (aram + len > kAramSize) {
        fprintf(stderr, "fe9-aram: DMA 0x%X+0x%X past the end of ARAM, clamped\n", aram, len);
        len = kAramSize - aram;
    }
    uint8_t* mm = fe9_audio_ptr(mram);
    if (trace())
        fprintf(stderr, "fe9-aram: %s mram 0x%08X aram 0x%06X len 0x%X\n", type ? "ARAM->MRAM" : "MRAM->ARAM",
                fe9_audio_gc(mram), aram, len);
    if (type == 0)
        memcpy(ar + aram, mm, len);
    else
        memcpy(mm, ar + aram, len);
}

struct ArqDone {
    void* fn;
    void* req;
};
void arqDone(void* p) {
    ArqDone* d = (ArqDone*)p;
    ((void (*)(uintptr_t))d->fn)((uintptr_t)d->req);
    delete d;
}
void arDone(void* fn) { ((void (*)(void))fn)(); }
}  // namespace

extern "C" {

uint8_t* fe9_aram(void) {
    std::call_once(gAramOnce, [] { gAram = (uint8_t*)calloc(kAramSize, 1); });
    return gAram;
}

/* ---------------------------------------------------------------- AR */
uint32_t fe9_ARInit(uint32_t* stack, uint32_t num) {
    (void)stack;
    (void)num;
    std::lock_guard<std::mutex> g(gMx);
    if (!gArInit) {
        fe9_aram();
        gStack = kAramBase;
        gNumAllocs = 0;
        gArInit = true;
    }
    return kAramBase;
}
int fe9_ARCheckInit(void) { return gArInit; }
void fe9_ARReset(void) { gArInit = false; }
uint32_t fe9_ARAlloc(uint32_t len) {
    std::lock_guard<std::mutex> g(gMx);
    uint32_t a = gStack;
    if (gStack + len > kAramSize) {
        fprintf(stderr, "fe9-aram: ARAlloc(0x%X) does not fit (stack 0x%X)\n", len, gStack);
        return 0;
    }
    gStack += len;
    if (gNumAllocs < 64) gAllocs[gNumAllocs++] = len;
    if (trace()) fprintf(stderr, "fe9-aram: ARAlloc(0x%X) = 0x%X\n", len, a);
    return a;
}
uint32_t fe9_ARFree(uint32_t* len) {
    std::lock_guard<std::mutex> g(gMx);
    if (gNumAllocs > 0) {
        uint32_t l = gAllocs[--gNumAllocs];
        gStack -= l;
        if ((uint32_t)(uintptr_t)len) fe9_audio_st32(fe9_audio_ptr((uintptr_t)len), l);
    }
    return gStack;
}
uint32_t fe9_ARGetBaseAddress(void) { return kAramBase; }
uint32_t fe9_ARGetSize(void) { return kAramSize; }
uint32_t fe9_ARGetInternalSize(void) { return kAramSize; }
void fe9_ARSetSize(void) {}
void fe9_ARClear(uint32_t flag) {
    (void)flag;
    memset(fe9_aram() + kAramBase, 0, kAramSize - kAramBase);
}
uint32_t fe9_ARGetDMAStatus(void) { return 0; }   /* never busy */
uintptr_t fe9_ARRegisterDMACallback(uintptr_t cb) {
    uint64_t old = gArCb;
    gArCb = cb;
    return (uintptr_t)old;
}
void fe9_ARStartDMA(uint32_t type, uint32_t mram, uint32_t aram, uint32_t len) {
    dma(type, mram, aram, len);
    if (void* fn = fe9_audio_fn(gArCb)) fe9_audio_post(arDone, fn);
}

/* ---------------------------------------------------------------- ARQ */
void fe9_ARQInit(void) {
    gArqInit = true;
    gChunk = 4096;
}
void fe9_ARQReset(void) { gArqInit = false; }
int fe9_ARQCheckInit(void) { return gArqInit; }
void fe9_ARQSetChunkSize(uint32_t size) { gChunk = (size + 31) & ~31u; }
uint32_t fe9_ARQGetChunkSize(void) { return gChunk; }
void fe9_ARQFlushQueue(void) {}                  /* nothing is ever pending */
void fe9_ARQRemoveRequest(void* req) { (void)req; }
void fe9_ARQRemoveOwnerRequest(uint32_t owner) { (void)owner; }

/* ARQRequest is game memory in the GameCube layout (0x20 bytes, MusyX keeps 16 of them in a
   0x28-byte ring slot and reads `priority` at +0x0C in its callback), so the fields are
   filled at their GameCube offsets as 32-bit host-order words. The callback receives the
   request as its (window) address. */
void fe9_ARQPostRequest(void* req, uint32_t owner, uint32_t type, uint32_t priority, uint64_t source,
                        uint64_t dest, uint32_t length, uint64_t callback) {
    /* every game object is in the window: rebase from the low 32 bits (the argument may come
       through an s32 parameter, whose upper register half is undefined) */
    uint8_t* r = (uint32_t)(uintptr_t)req ? fe9_audio_ptr((uintptr_t)req) : nullptr;
    uint32_t src32 = (uint32_t)source, dst32 = (uint32_t)dest;
    if (r) {
        fe9_audio_st32(r + 0x00, 0);
        fe9_audio_st32(r + 0x04, owner);
        fe9_audio_st32(r + 0x08, type);
        fe9_audio_st32(r + 0x0C, priority);
        fe9_audio_st32(r + 0x10, src32);
        fe9_audio_st32(r + 0x14, dst32);
        fe9_audio_st32(r + 0x18, length);
        fe9_audio_st32(r + 0x1C, (uint32_t)callback);
    }
    if (type == 0)
        dma(0, source, dst32, length);   /* MRAM source -> ARAM dest */
    else
        dma(1, dest, src32, length);     /* ARAM source -> MRAM dest */
    void* fn = fe9_audio_fn(callback);
    if (fn) fe9_audio_post(arqDone, new ArqDone{fn, r});
}
}
