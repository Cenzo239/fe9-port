/* audio_hw.h: internal interfaces of the host audio hardware layer (docs/port/P5_AUDIO.md):
 * dsp_ax.cpp (DSP mailbox + AX ucode HLE), aram.cpp (ARAM/ARQ), ai.cpp (AI DMA),
 * snd_output.cpp (CoreAudio / WAV / null output thread). Not seen by game code.
 *
 * Addresses: the game hands the SDK 32-bit GameCube addresses (cached 0x8xxxxxxx,
 * uncached 0xCxxxxxxx or physical 0x0xxxxxxx), sometimes as pointers, sometimes as
 * integers, sometimes truncated from a host window pointer. fe9_audio_gc() folds all of
 * them to the cached form; fe9_audio_ptr() gives the host pointer (FE9_WII). */
#ifndef FE9_AUDIO_HW_H
#define FE9_AUDIO_HW_H
#include <stdint.h>
#include <string.h>

#include "fe9/host.h"

/* GameCube address (any mirror, or the low half of a window pointer) -> cached address.
   Host-only window allocations (0x10000000-0x2FFFFFFF) and widened statics stay as they are. */
static inline uint32_t fe9_audio_gc(uint64_t v) {
    uint32_t a = (uint32_t)v;
    if (a < 0x01800000u) return a | 0x80000000u;                        /* physical MEM1 */
    if (a >= 0xC0000000u && a < 0xC1800000u) return a - 0x40000000u;    /* uncached mirror */
    return a;
}
static inline uint8_t* fe9_audio_ptr(uint64_t v) { return (uint8_t*)FE9_WII(fe9_audio_gc(v)); }

/* Byte order of DSP-visible memory (command lists, parameter blocks, PB update lists,
   mixing/aux buffers, the AI output block). The game's MusyX C stores these as u16 / s32
   with plain stores, so on the host they are in host order (default). FE9_AX_ORDER=be (or
   fe9_audio_set_order(1)) selects big-endian, for a memory model that keeps them in console
   order. ARAM sample data is always big-endian (it is copied from disc files). */
extern int fe9_audio_be;
static inline uint16_t fe9_audio_rd16(const uint8_t* p) {
    uint16_t v;
    memcpy(&v, p, 2);
    return fe9_audio_be ? __builtin_bswap16(v) : v;
}
static inline void fe9_audio_wr16(uint8_t* p, uint16_t v) {
    if (fe9_audio_be) v = __builtin_bswap16(v);
    memcpy(p, &v, 2);
}
static inline uint32_t fe9_audio_rd32(const uint8_t* p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return fe9_audio_be ? __builtin_bswap32(v) : v;
}
static inline void fe9_audio_wr32(uint8_t* p, uint32_t v) {
    if (fe9_audio_be) v = __builtin_bswap32(v);
    memcpy(p, &v, 4);
}
/* CPU-only GameCube-layout structs (DSPTaskInfo, ARQRequest) are always host order */
static inline uint32_t fe9_audio_ld32(const void* p) { uint32_t v; memcpy(&v, p, 4); return v; }
static inline void fe9_audio_st32(void* p, uint32_t v) { memcpy(p, &v, 4); }

#ifdef __cplusplus
extern "C" {
#endif
void fe9_audio_set_order(int big_endian);
/* A callback value the game handed over: a full host function pointer, a GameCube text
   address (handle table), or the low 32 bits of a host function pointer (stored into a u32
   slot / passed through an s32 parameter). NULL if it cannot be resolved. (dsp_ax.cpp) */
void* fe9_audio_fn(uint64_t v);
/* run fn(arg) as an interrupt handler (fe9_irq_post of the OS layer) */
void fe9_audio_post(void (*fn)(void*), void* arg);

/* aram.cpp */
uint8_t* fe9_aram(void);                 /* the 16 MB host ARAM buffer */

/* ai.cpp */
void fe9_ai_interrupt(void* gen);        /* AI DMA interrupt body: latch the block, push it, run the callback */
uint32_t fe9_ai_generation(void);
uint32_t fe9_ai_rate(void);              /* 32000 or 48000 */
int fe9_ai_running(void);

/* snd_output.cpp */
void fe9_snd_output_start(void);         /* FE9_AUDIO=coreaudio (default) | wav:<path> | null | off */
void fe9_snd_output_stop(void);
void fe9_snd_ai_push(const uint8_t* block, uint32_t len, uint32_t rate, uint32_t gen); /* from the interrupt */
void fe9_snd_ai_reset(void);             /* AI stopped: drop the FIFO, in-flight interrupts are stale */
/* offline rendering (tools, tests): post one AI interrupt per 5 ms and collect `frames`
   stereo frames (left, right) at 32 kHz; wait_idle() must run posted interrupts to completion */
int fe9_snd_render(int16_t* out, int frames, void (*wait_idle)(void));
int fe9_snd_wav_write(const char* path, const int16_t* lr, int frames, int rate);

/* dsp_ax.cpp */
void fe9_ax_run_list(uint32_t addr);     /* run one AX command list (normally via the 0xBABE mail) */
uint32_t fe9_ax_hash(const uint8_t* p, uint32_t len); /* Dolphin HashEctor of a ucode image */
#ifdef __cplusplus
}
#endif
#endif
