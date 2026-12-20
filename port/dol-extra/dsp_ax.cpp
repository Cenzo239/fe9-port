/* dsp_ax.cpp: the DSP of fe9_host: SDK mailbox/task calls and a high-level emulation of the
 * AX microcode that PoR's MusyX driver boots (ucode hash 0x3AD3B7AC, docs/port/SOUND.md 4-5,
 * docs/port/P5_AUDIO.md).
 *
 * The game keeps MusyX as compiled C. Every 5 ms frame (AI interrupt, ai.cpp) MusyX builds an
 * AX command list and sends two mails: 0xBABE0000|size, then the list address. The second
 * mail runs the list here, synchronously, under one lock:
 *   0x00 SETUP           init the 9 mixing buffers (main/auxA/auxB x L/R/S, 160 s32 each)
 *   0x01 DL_AND_VOL_MIX  add an s32 L/R/S block x 3 volumes into main / auxA / auxB
 *   0x02 PB_ADDR, 0x03 PROCESS   run the voice chain (parameter blocks, 0xC4 bytes each)
 *   0x04/0x05 MIX_AUXA/B upload aux L/R/S for the CPU effect, add the processed block to main
 *   0x06 UPLOAD_LRS, 0x07 SET_LR, 0x09 MIX_AUXB_NOWRITE, 0x10 MIX_AUXB_LR, 0x11 SET_OPPOSITE_LR
 *   0x0D MORE (chain), 0x0E OUTPUT (s16 stereo block, right/left interleaved), 0x0F END
 * then answers like the ucode + SDK do: mail 0xDCD10002 (yield; readable with
 * DSPReadMailFromDSP) and the task's resume callback (delivered at once, see
 * fe9_DSPSendMailToDSP; the init and done callbacks are posted with fe9_irq_post).
 *
 * Voices (per PB, 5 x 1 ms of 32 samples): PB updates for the millisecond, the accelerator
 * (DSP-ADPCM / PCM16 / PCM8 from the host ARAM, loop / end / stream loop counter), sample
 * rate conversion (16.16 ratio; 4-tap Catmull-Rom for polyphase, linear, none = one input per
 * output), volume envelope, one-pole low-pass, the 9 bus volumes with ramps per
 * mixer_control, dpop words; the 0xC4 bytes are written back (MusyX allocates 0xC4, not
 * Dolphin's 0xF4). Behaviour follows Dolphin's AX HLE (read as a reference, not copied).
 * Not emulated: ITD (PB 0x36), the 0x12 compressor (only emitted with hwInit flags & 8; PoR
 * passes 1), the DSP cycle budget.
 *
 * Byte order of DSP-visible memory: audio_hw.h (host order by default, FE9_AX_ORDER=be). */
#include <dlfcn.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <atomic>
#include <mutex>

#include "audio_hw.h"

int fe9_audio_be = 0;

namespace {
constexpr int kMs = 32;                 /* samples per millisecond at 32 kHz */
constexpr int kFrame = 5 * kMs;         /* 160 samples per list */
constexpr int kPbWords = 0xC4 / 2;
constexpr uint32_t kUcodeAX = 0x3AD3B7AC, kUcodeCARD = 0x65D6CC6F, kUcodeGBA = 0xDD7E72D5;

/* parameter block word indices (byte offset / 2) */
enum {
    PB_NEXT = 0x00, PB_SRC_TYPE = 0x04, PB_MIXCTL = 0x06, PB_RUNNING = 0x07, PB_IS_STREAM = 0x08,
    PB_MIXER = 0x09, PB_NUM_UPD = 0x22, PB_UPD_DATA = 0x27, PB_DPOP = 0x29, PB_VE_CUR = 0x32,
    PB_VE_DELTA = 0x33, PB_LOOPING = 0x37, PB_FORMAT = 0x38, PB_LOOP = 0x39, PB_END = 0x3B,
    PB_CUR = 0x3D, PB_COEFS = 0x3F, PB_GAIN = 0x4F, PB_PS = 0x50, PB_YN1 = 0x51, PB_YN2 = 0x52,
    PB_RATIO = 0x53, PB_FRAC = 0x55, PB_LAST = 0x56, PB_LPS = 0x5A, PB_LYN1 = 0x5B, PB_LYN2 = 0x5C,
    PB_LPF_ON = 0x5D, PB_LPF_YN1 = 0x5E, PB_LPF_A0 = 0x5F, PB_LPF_B0 = 0x60, PB_LOOP_COUNTER = 0x61,
};
/* mixing buffers */
enum { MAIN_L, MAIN_R, MAIN_S, AUXA_L, AUXA_R, AUXA_S, AUXB_L, AUXB_R, AUXB_S, NBUF };
struct Bus {
    int buf, volWord, on, ramp, dpop;
};
/* mixer pairs in the PB: mainL, mainR, auxAL, auxAR, auxBL, auxBR, auxBS, mainS, auxAS;
   mixer_control bits of the "newer GameCube" layout; dpop order L, auxA L, auxB L, R, ... */
const Bus kBus[NBUF] = {
    {MAIN_L, PB_MIXER + 0, 0x0001, 0x0008, PB_DPOP + 0},  {MAIN_R, PB_MIXER + 2, 0x0002, 0x0008, PB_DPOP + 3},
    {MAIN_S, PB_MIXER + 14, 0x0004, 0x0008, PB_DPOP + 6}, {AUXA_L, PB_MIXER + 4, 0x0010, 0x0040, PB_DPOP + 1},
    {AUXA_R, PB_MIXER + 6, 0x0020, 0x0040, PB_DPOP + 4},  {AUXA_S, PB_MIXER + 16, 0x0080, 0x0100, PB_DPOP + 7},
    {AUXB_L, PB_MIXER + 8, 0x0200, 0x0800, PB_DPOP + 2},  {AUXB_R, PB_MIXER + 10, 0x0400, 0x0800, PB_DPOP + 5},
    {AUXB_S, PB_MIXER + 12, 0x1000, 0x2000, PB_DPOP + 8},
};

std::mutex gMx;                          /* list execution and mailbox state */
int32_t gBuf[NBUF][kFrame];
bool gInit = false;
enum MailState { WAIT_SIZE, WAIT_ADDR } gMail = WAIT_SIZE;
uint32_t gLastMail = 0;
uint32_t gOutbox[16];
int gOutN = 0;
struct Task {
    void* task = nullptr;                /* host pointer of the DSPTaskInfo */
    void* initCb = nullptr;
    void* resCb = nullptr;
    void* doneCb = nullptr;
    bool ax = true;
} gTask;
int gTrace = -1;
uint64_t gLists = 0, gVoiceMs = 0;
std::atomic<int> gWarned{0};

bool trace() {
    if (gTrace < 0) gTrace = getenv("FE9_TRACE_AX") ? atoi(getenv("FE9_TRACE_AX")) : 0;
    return gTrace > 0;
}
void warnOnce(int bit, const char* msg, unsigned v) {
    if (!(gWarned.fetch_or(1 << bit) & (1 << bit))) fprintf(stderr, "fe9-ax: %s (0x%X)\n", msg, v);
}

inline int16_t clamp16(int32_t v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : (int16_t)v; }
inline uint16_t rd16(uint32_t a) { return fe9_audio_rd16(fe9_audio_ptr(a)); }
inline int32_t rdS32(uint32_t a) { return (int32_t)fe9_audio_rd32(fe9_audio_ptr(a)); }
inline void wrS32(uint32_t a, int32_t v) { fe9_audio_wr32(fe9_audio_ptr(a), (uint32_t)v); }

void outbox(uint32_t m) {
    if (gOutN == 16) {
        memmove(gOutbox, gOutbox + 1, 15 * 4);
        gOutN = 15;
    }
    gOutbox[gOutN++] = m;
}

/* ------------------------------------------------------------------ accelerator */
struct Accel {
    uint16_t* pb;
    const uint8_t* aram;
    uint32_t loop, end, cur;
    uint16_t fmt, ps, gain;
    int16_t yn1, yn2;
    bool ended = false;

    explicit Accel(uint16_t* w) : pb(w), aram(fe9_aram()) {
        loop = (uint32_t)w[PB_LOOP] << 16 | w[PB_LOOP + 1];
        end = (uint32_t)w[PB_END] << 16 | w[PB_END + 1];
        cur = (uint32_t)w[PB_CUR] << 16 | w[PB_CUR + 1];
        fmt = w[PB_FORMAT];
        ps = w[PB_PS];
        gain = w[PB_GAIN];
        yn1 = (int16_t)w[PB_YN1];
        yn2 = (int16_t)w[PB_YN2];
    }
    void store() {
        pb[PB_CUR] = (uint16_t)(cur >> 16);
        pb[PB_CUR + 1] = (uint16_t)cur;
        pb[PB_PS] = ps;
        pb[PB_YN1] = (uint16_t)yn1;
        pb[PB_YN2] = (uint16_t)yn2;
        if (ended) pb[PB_RUNNING] = 0;
    }
    uint8_t byte(uint32_t a) const { return aram[a & (FE9_ARAM_SIZE - 1)]; }
    int16_t next() {
        if (ended) return 0;
        int32_t v;
        switch (fmt) {
        case 0x00: {   /* DSP-ADPCM: 8-byte frames, header byte (predictor << 4 | scale), 14 nibbles */
            if ((cur & 15) == 0) {
                ps = byte(cur >> 1);
                cur += 2;
            }
            uint8_t b = byte(cur >> 1);
            int n = (cur & 1) ? (b & 15) : (b >> 4);
            if (n >= 8) n -= 16;
            int p = (ps >> 4) & 7;
            int32_t c1 = (int16_t)pb[PB_COEFS + 2 * p], c2 = (int16_t)pb[PB_COEFS + 2 * p + 1];
            v = (((n << (ps & 15)) << 11) + 1024 + c1 * yn1 + c2 * yn2) >> 11;
            v = clamp16(v);
            yn2 = yn1;
            yn1 = (int16_t)v;
            break;
        }
        case 0x0A: {   /* PCM16, big-endian, address in samples; gain 0x800 = unity */
            uint32_t a = cur * 2;
            v = (int16_t)(byte(a) << 8 | byte(a + 1));
            if (gain) v = clamp16((v * (int32_t)gain) >> 11);
            break;
        }
        case 0x19: {   /* PCM8, address in bytes; gain 0x100 = unity */
            v = (int8_t)byte(cur);
            v = clamp16(v * (int32_t)(gain ? gain : 0x100));
            break;
        }
        default:
            warnOnce(0, "unknown sample format, voice stopped", fmt);
            ended = true;
            return 0;
        }
        if (cur == end) {
            if (pb[PB_LOOPING]) {
                cur = loop;
                if (fmt == 0) {
                    ps = pb[PB_LPS];
                    if (pb[PB_IS_STREAM] != 1) {
                        yn1 = (int16_t)pb[PB_LYN1];
                        yn2 = (int16_t)pb[PB_LYN2];
                    }
                }
                if (pb[PB_IS_STREAM] == 1) pb[PB_LOOP_COUNTER]++;
            } else {
                ended = true;
            }
        } else {
            cur++;
        }
        return (int16_t)v;
    }
};

/* one millisecond of one voice */
void voiceMs(uint16_t* w, int ms) {
    int16_t s[kMs];
    Accel acc(w);
    uint32_t ratio = (uint32_t)w[PB_RATIO] << 16 | w[PB_RATIO + 1];
    int16_t h[4] = {(int16_t)w[PB_LAST], (int16_t)w[PB_LAST + 1], (int16_t)w[PB_LAST + 2], (int16_t)w[PB_LAST + 3]};
    auto push = [&](int16_t x) {
        h[0] = h[1];
        h[1] = h[2];
        h[2] = h[3];
        h[3] = x;
    };
    if (w[PB_SRC_TYPE] == 2) {   /* no conversion: one input sample per output sample */
        for (int i = 0; i < kMs; i++) {
            s[i] = acc.next();
            push(s[i]);
        }
    } else {                     /* 0 polyphase, 1 linear */
        /* the hardware's polyphase filter is a 4-tap table in the DSP coefficient ROM (not
           available here); a 4-tap Catmull-Rom interpolator between h[1] and h[2] stands in for
           it. Linear interpolation left audible images at 16 kHz - f for voices played at
           ratio 0.5 (about -47 dB at 15 kHz; Catmull-Rom: about -64 dB) */
        const bool poly = w[PB_SRC_TYPE] == 0;
        uint32_t pos = w[PB_FRAC];
        for (int i = 0; i < kMs; i++) {
            pos += ratio;
            while (pos >= 0x10000) {
                push(acc.next());
                pos -= 0x10000;
            }
            int32_t f = (int32_t)(pos & 0xFFFF);
            if (poly) {
                float t = f * (1.0f / 65536.0f);
                float p0 = h[0], p1 = h[1], p2 = h[2], p3 = h[3];
                float y = p1 + 0.5f * t * (p2 - p0 + t * (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3 +
                                                          t * (3.0f * (p1 - p2) + p3 - p0)));
                s[i] = clamp16((int32_t)lrintf(y));
            } else {
                s[i] = clamp16(h[2] + (((int32_t)h[3] - h[2]) * f >> 16));
            }
        }
        w[PB_FRAC] = (uint16_t)pos;
    }
    for (int k = 0; k < 4; k++) w[PB_LAST + k] = (uint16_t)h[k];
    acc.store();

    /* volume envelope */
    int32_t ve = (int16_t)w[PB_VE_CUR], vd = (int16_t)w[PB_VE_DELTA];
    for (int i = 0; i < kMs; i++) {
        s[i] = clamp16((s[i] * ve) >> 15);
        ve += vd;
    }
    w[PB_VE_CUR] = (uint16_t)ve;
    /* low-pass */
    if (w[PB_LPF_ON]) {
        int32_t y = (int16_t)w[PB_LPF_YN1], a0 = w[PB_LPF_A0], b0 = w[PB_LPF_B0];
        for (int i = 0; i < kMs; i++) {
            y = clamp16((a0 * s[i] + b0 * y) >> 15);
            s[i] = (int16_t)y;
        }
        w[PB_LPF_YN1] = (uint16_t)y;
    }
    /* buses */
    uint16_t mc = w[PB_MIXCTL];
    for (const Bus& b : kBus) {
        if (!(mc & b.on)) continue;
        uint16_t vol = w[b.volWord];
        int16_t delta = (mc & b.ramp) ? (int16_t)w[b.volWord + 1] : 0;
        int32_t* out = gBuf[b.buf] + ms * kMs;
        int32_t last = 0;
        for (int i = 0; i < kMs; i++) {
            last = clamp16((s[i] * (int32_t)vol) >> 15);
            out[i] += last;
            vol = (uint16_t)(vol + delta);
        }
        w[b.volWord] = vol;
        w[b.dpop] = (uint16_t)last;
    }
}

void processPBs(uint32_t pbAddr) {
    int count = 0;
    while (pbAddr && count < 256) {
        uint32_t a = fe9_audio_gc(pbAddr);
        uint16_t w[kPbWords];
        for (int i = 0; i < kPbWords; i++) w[i] = rd16(a + 2 * i);
        /* PB updates: {word offset, value} pairs, num_updates[ms] per millisecond */
        uint16_t upd[2 * 64];
        int nupd = 0;
        for (int i = 0; i < 5; i++) nupd += w[PB_NUM_UPD + i];
        uint32_t ua = (uint32_t)w[PB_UPD_DATA] << 16 | w[PB_UPD_DATA + 1];
        if (gTrace >= 4) {   /* FE9_TRACE_AX=4: PB mixer and update lists before processing */
            fprintf(stderr, "fe9-ax:   in pb %08X mc %04X L %04X/%04X R %04X/%04X upd %u %u %u %u %u @%08X:", a, w[PB_MIXCTL],
                    w[PB_MIXER], w[PB_MIXER + 1], w[PB_MIXER + 2], w[PB_MIXER + 3], w[PB_NUM_UPD], w[PB_NUM_UPD + 1],
                    w[PB_NUM_UPD + 2], w[PB_NUM_UPD + 3], w[PB_NUM_UPD + 4], ua);
            for (int i = 0; ua && i < nupd && i < 12; i++)
                fprintf(stderr, " %X=%X", rd16(fe9_audio_gc(ua) + 4 * i), rd16(fe9_audio_gc(ua) + 4 * i + 2));
            fprintf(stderr, "\n");
        }
        if (nupd > 64) {
            warnOnce(1, "more than 64 PB updates in one frame", nupd);
            nupd = 64;
        }
        if (ua)
            for (int i = 0; i < 2 * nupd; i++) upd[i] = rd16(fe9_audio_gc(ua) + 2 * i);
        else
            nupd = 0;
        int first = 0;
        for (int ms = 0; ms < 5; ms++) {
            int n = w[PB_NUM_UPD + ms];
            for (int k = 0; k < n && first + k < nupd; k++) {
                uint16_t off = upd[2 * (first + k)];
                if (off < kPbWords) w[off] = upd[2 * (first + k) + 1];
            }
            first += n;
            if (w[PB_RUNNING] == 1) {
                voiceMs(w, ms);
                gVoiceMs++;
            }
        }
        for (int i = 0; i < kPbWords; i++) fe9_audio_wr16(fe9_audio_ptr(a + 2 * i), w[i]);
        if (trace() && gTrace > 1)
            fprintf(stderr, "fe9-ax:   pb %08X run %u fmt %u cur %08X ratio %08X ve %04X mc %04X mainL %04X R %04X auxA %04X src %u loop %u\n", a, w[PB_RUNNING],
                    w[PB_FORMAT], (uint32_t)w[PB_CUR] << 16 | w[PB_CUR + 1],
                    (uint32_t)w[PB_RATIO] << 16 | w[PB_RATIO + 1], w[PB_VE_CUR], w[PB_MIXCTL], w[PB_MIXER], w[PB_MIXER + 2],
                    w[PB_MIXER + 4], w[4], w[0x37]);
        pbAddr = (uint32_t)w[PB_NEXT] << 16 | w[PB_NEXT + 1];
        count++;
    }
}

void setup(uint32_t a) {
    for (int b = 0; b < NBUF; b++) {
        /* MusyX's depop fade (DoDepopFade, fn_80259D94) stores the start value as one s32
           (`*(long *)&spb->dpopLHi`), not as two u16: read it as a 32-bit word in the memory
           order of the build (host order: low half first) */
        int32_t v = rdS32(a + 6 * b);
        int32_t d = (int16_t)rd16(a + 6 * b + 4);
        if (v == 0)
            memset(gBuf[b], 0, sizeof gBuf[b]);
        else
            for (int i = 0; i < kFrame; i++) gBuf[b][i] = v + i * d;
    }
}
void upload(uint32_t a, int b) {
    for (int i = 0; i < kFrame; i++) wrS32(a + 4 * i, gBuf[b][i]);
}
void addFrom(uint32_t a, int b) {
    for (int i = 0; i < kFrame; i++) gBuf[b][i] += rdS32(a + 4 * i);
}

void runList(uint32_t addr) {
    uint32_t a = fe9_audio_gc(addr);
    uint32_t pb = 0;
    int guard = 0;
    gLists++;
    for (;;) {
        if (++guard > 4096) {
            warnOnce(2, "command list without END", addr);
            return;
        }
        uint16_t op = rd16(a);
        if (gTrace >= 3)   /* FE9_TRACE_AX=3: every command with its first words */
            fprintf(stderr, "fe9-ax:   op %02X %04X %04X %04X\n", op, rd16(a + 2), rd16(a + 4), rd16(a + 6));
        a += 2;
        auto arg = [&]() { uint16_t v = rd16(a); a += 2; return v; };
        auto argAddr = [&]() { uint32_t hi = arg(); return hi << 16 | arg(); };   /* raw: 0 = none */
        switch (op) {
        case 0x00: setup(argAddr()); break;
        case 0x01: {
            uint32_t src = argAddr();
            uint16_t vol[3] = {arg(), arg(), arg()};
            for (int g = 0; g < 3; g++)
                for (int c = 0; c < 3; c++)
                    for (int i = 0; i < kFrame; i++)
                        gBuf[3 * g + c][i] += (int32_t)(((int64_t)rdS32(src + 4 * (c * kFrame + i)) * vol[g]) >> 15);
            break;
        }
        case 0x02: pb = argAddr(); break;
        case 0x03: processPBs(pb); break;
        case 0x04:
        case 0x05: {   /* upload aux L/R/S (if an address is given), add the downloaded block to main */
            int base = op == 0x04 ? AUXA_L : AUXB_L;
            uint32_t up = argAddr(), dl = argAddr();
            if (up)
                for (int c = 0; c < 3; c++) upload(up + c * kFrame * 4, base + c);
            if (dl)
                for (int c = 0; c < 3; c++) addFrom(dl + c * kFrame * 4, MAIN_L + c);
            break;
        }
        case 0x06: {
            uint32_t d = argAddr();
            for (int c = 0; c < 3; c++) upload(d + c * kFrame * 4, MAIN_L + c);
            break;
        }
        case 0x07: {
            uint32_t s = argAddr();
            for (int i = 0; i < kFrame; i++) {
                gBuf[MAIN_L][i] = gBuf[MAIN_R][i] = rdS32(s + 4 * i);
                gBuf[MAIN_S][i] = 0;
            }
            break;
        }
        case 0x08: a += 10 * 2; break;
        case 0x09: {
            uint32_t s = argAddr();
            for (int c = 0; c < 3; c++) addFrom(s + c * kFrame * 4, MAIN_L + c);
            break;
        }
        case 0x0A: case 0x0B: case 0x0C: break;
        case 0x0D: {
            uint32_t next = argAddr();
            (void)arg();   /* size: MusyX gives bytes, Dolphin reads it as words; parse to END instead */
            a = next;
            break;
        }
        case 0x0E: {   /* surround upload, then the s16 block: right, left per frame */
            uint32_t sur = argAddr(), lr = argAddr();
            upload(sur, MAIN_S);
            uint8_t* o = fe9_audio_ptr(lr);
            for (int i = 0; i < kFrame; i++) {
                fe9_audio_wr16(o + 4 * i, (uint16_t)clamp16(gBuf[MAIN_R][i]));
                fe9_audio_wr16(o + 4 * i + 2, (uint16_t)clamp16(gBuf[MAIN_L][i]));
            }
            break;
        }
        case 0x0F: return;
        case 0x10: {   /* aux B L/R up, processed L/R down: replaces aux B, added to main L, subtracted from main R */
            uint32_t up = argAddr(), dl = argAddr();
            upload(up, AUXB_L);
            upload(up + kFrame * 4, AUXB_R);
            static const bool noDl = getenv("FE9_AX_NO_AUXB_DL") != nullptr;   /* debug */
            for (int i = 0; i < kFrame && !noDl; i++) {
                int32_t l = rdS32(dl + 4 * i), r = rdS32(dl + 4 * (kFrame + i));
                gBuf[AUXB_L][i] = l;
                gBuf[AUXB_R][i] = r;
                gBuf[MAIN_L][i] += l;
                gBuf[MAIN_R][i] -= r;
            }
            break;
        }
        case 0x11: {
            uint32_t s = argAddr();
            for (int i = 0; i < kFrame; i++) {
                int32_t v = rdS32(s + 4 * i);
                gBuf[MAIN_L][i] = -v;
                gBuf[MAIN_R][i] = v;
                gBuf[MAIN_S][i] = 0;
            }
            break;
        }
        case 0x12: a += 4 * 2; warnOnce(3, "compressor command not emulated", op); break;
        case 0x13: a += 16 * 2; warnOnce(4, "SEND_AUX_AND_MIX not emulated", op); break;
        default:
            warnOnce(5, "unknown AX command, list ended", op);
            return;
        }
    }
}

void callTask(void* fnp) {
    if (fnp) ((void (*)(void*))fnp)(gTask.task);
}
void irqInit(void*) { callTask(gTask.initCb); }
void irqResume(void*) { callTask(gTask.resCb); }
void irqDone(void*) { callTask(gTask.doneCb); }

void initOrder() {
    static bool done = false;
    if (done) return;
    done = true;
    if (const char* o = getenv("FE9_AX_ORDER")) fe9_audio_be = (o[0] == 'b' || o[0] == 'B');
}
}  // namespace

extern "C" {

void fe9_audio_set_order(int big_endian) { fe9_audio_be = big_endian ? 1 : 0; }
void fe9_audio_post(void (*fn)(void*), void* arg) { fe9_irq_post(fn, arg); }

void* fe9_audio_fn(uint64_t v) {
    if (!v) return nullptr;
    Dl_info di;
    uint32_t hi = (uint32_t)(v >> 32), lo = (uint32_t)v;
    if (hi != 0 && hi != 0xFFFFFFFFu && dladdr((void*)(uintptr_t)v, &di) && di.dli_fbase) return (void*)(uintptr_t)v;
    if (lo >= 0x80003100u && lo < 0x80267A80u)   /* GameCube text address: handle table */
        if (void* f = fe9_wii2fn(lo)) return f;
    /* low half of a host function pointer: the image is far smaller than 4 GB, so the high
       half is the one of this code (checked with dladdr) */
    uint64_t c = ((uint64_t)(uintptr_t)&fe9_audio_fn & 0xFFFFFFFF00000000ull) | lo;
    if (dladdr((void*)(uintptr_t)c, &di) && di.dli_fbase) return (void*)(uintptr_t)c;
    fprintf(stderr, "fe9-audio: callback value 0x%llX does not resolve to a function\n", (unsigned long long)v);
    return nullptr;
}

uint32_t fe9_ax_hash(const uint8_t* p, uint32_t len) {
    uint32_t crc = 0;
    for (uint32_t i = 0; i < len; i++) {
        crc ^= p[i];
        crc = (crc << 3) | (crc >> 29);
    }
    return crc;
}

void fe9_ax_run_list(uint32_t addr) {
    std::lock_guard<std::mutex> g(gMx);
    runList(addr);
}

void fe9_DSPInit(void) {
    initOrder();
    std::lock_guard<std::mutex> g(gMx);
    if (!gInit) {
        gInit = true;
        gMail = WAIT_SIZE;
        gOutN = 0;
    }
}
int fe9_DSPCheckInit(void) { return gInit; }
void fe9_DSPReset(void) {}
void fe9_DSPHalt(void) {}
void fe9_DSPUnhalt(void) {}
void fe9_DSPAssertInt(void) {}
uint32_t fe9_DSPGetDMAStatus(void) { return 0; }

/* DSPTaskInfo as PoR's MusyX fills it (fn_80263534): GameCube offsets, 32-bit slots written
   with host-order stores (the callbacks' low halves survive at 0x28/0x2C/0x30). */
void* fe9_DSPAddTask(void* taskp) {
    initOrder();
    uint8_t* t = fe9_audio_ptr((uintptr_t)taskp);
    uint32_t iram = fe9_audio_ld32(t + 0x0C), ilen = fe9_audio_ld32(t + 0x10);
    uint32_t hash = 0;
    if (iram && ilen && ilen <= 0x2000) hash = fe9_ax_hash(fe9_audio_ptr(iram), ilen);
    {
        std::lock_guard<std::mutex> g(gMx);
        gTask.task = t;
        gTask.initCb = fe9_audio_fn(fe9_audio_ld32(t + 0x28));
        gTask.resCb = fe9_audio_fn(fe9_audio_ld32(t + 0x2C));
        gTask.doneCb = fe9_audio_fn(fe9_audio_ld32(t + 0x30));
        gTask.ax = hash != kUcodeCARD && hash != kUcodeGBA;
        gMail = WAIT_SIZE;
    }
    fprintf(stderr, "fe9-dsp: task %08X ucode 0x%X bytes hash 0x%08X%s\n", fe9_audio_gc((uintptr_t)taskp), ilen, hash,
            hash == kUcodeAX ? " (AX)" : gTask.ax ? " (treated as AX)" : " (not AX: init + done only)");
    fe9_audio_post(irqInit, nullptr);
    if (!gTask.ax) fe9_audio_post(irqDone, nullptr);
    return taskp;
}
void* fe9_DSPCancelTask(void* taskp) {
    fe9_audio_post(irqDone, nullptr);
    return taskp;
}
void* fe9_DSPAssertTask(void* taskp) { return taskp; }

uint32_t fe9_DSPCheckMailToDSP(void) { return 0; }   /* the HLE takes every mail at once */
uint32_t fe9_DSPCheckMailFromDSP(void) {
    std::lock_guard<std::mutex> g(gMx);
    return gOutN ? 1 : 0;
}
uint32_t fe9_DSPReadMailFromDSP(void) {
    std::lock_guard<std::mutex> g(gMx);
    if (!gOutN) return 0;
    uint32_t m = gOutbox[0];
    memmove(gOutbox, gOutbox + 1, (size_t)--gOutN * 4);
    return m;
}
uint32_t fe9_DSPReadCPUToDSPMbox(void) { return gLastMail; }

void fe9_DSPSendMailToDSP(uint32_t mail) {
    bool resume = false;
    {
        std::lock_guard<std::mutex> g(gMx);
        gLastMail = mail;
        if (gMail == WAIT_ADDR) {
            gMail = WAIT_SIZE;
            runList(mail);
            /* ucode: 0xDCD10002 (yield); SDK __DSPHandler with one task: 0xCDD10003, res_cb */
            outbox(0xDCD10002);
            resume = true;
            if (trace() && (gLists <= 20 || gLists % 1000 == 0))
                fprintf(stderr, "fe9-ax: list %llu at %08X, %llu voice-ms so far\n", (unsigned long long)gLists,
                        fe9_audio_gc(mail), (unsigned long long)gVoiceMs);
        } else if ((mail & 0xFFFF0000u) == 0xBABE0000u) {
            gMail = WAIT_ADDR;
        } else if ((mail & 0xFFFF0000u) != 0xCDD10000u) {
            warnOnce(6, "unexpected mail to the DSP", mail);
        }
    }
    /* The resume callback is delivered at once, not posted: on the console the DSP finishes the
       list well within the 5 ms frame and its interrupt arrives while MusyX is still in the
       frame callback (fn_802632DC enables interrupts around it). Posted behind a burst of AI
       interrupts (the output thread posts several to catch up) it would come late, and MusyX
       would park each of those frames as "pending" (fn_80263394 runs only one): frames lost. */
    if (resume) irqResume(nullptr);
}
}
