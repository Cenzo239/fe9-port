// Host side of MusyX's CPU aux effects (docs/port/P5_AUDIO.md, "In-game audio").
//
// PoR registers ReverbHI (fn_80263C94) on aux A and Chorus (fn_80264F74) on aux B. Their DSP
// kernels are paired-single asm in the original (fn_802643C0 / fn_8026423C, fn_80264BF0 /
// fn_80264D88) and only exist as low-match drafts in the C, so the two callbacks forward
// here under TARGET_PC.
//
// The caller (fn_8025CAE0, salCallAuxCallbacks) passes `info` as three host pointers
// (void *bufs[3]: left, right, surround; 160 s32 each, one 5 ms frame). The callback works
// in place; the DSP mixes the result back into main one frame later (AX MIX_AUXA/B).
//
// The effects run here in C, following MusyX 2.0's kernels (the TTYD MusyX decomp's asm was
// read as the reference for ReverbHICallback / HandleReverb / DoCrossTalk and the chorus
// do_src1 / do_src2; PoR's fn_802643C0 / fn_80264BF0 match them), with their state kept on the
// host (keyed by the effect's `user` block, rebuilt when its parameters change), so the game's
// own create functions (drafts) are not needed:
//  * ReverbHI (kind 0): parameters from the game's SND_AUX_REVERBHI block (0x1C8 coloration,
//    0x1CC mix, 0x1D0 time, 0x1D4 damping, 0x1D8 pre-delay, 0x1DC crosstalk); per channel
//    3 combs (1789, 1999, 2333 samples) -> 2 all-passes (433, 149) -> x0.3 -> one-pole
//    damping -> all-pass (47 / 73 / 67); output = 0.6 * (mix * wet + (1 - mix) * input).
//    The original's pre-delay pointer update writes to the wrong word (preDelayLine + 0x1B8),
//    so its pre-delay is one sample, whatever the parameter asks for (PoR sets 0.1 s).
//  * Chorus (kind 1): parameters from SND_AUX_CHORUS (0x90 base delay ms, 0x94 variation ms,
//    0x98 period ms); a 3 x 160-sample history per channel read back through a 4-tap
//    resampler (the game's own table rsmpTab12khz at 0x802A4590) whose step swings by the
//    variation. Output: the delayed (and pitch-modulated) aux signal only, as in MusyX.
// FE9_AUX_FX=pass leaves the buffers as they are, FE9_AUX_FX=off returns silence,
// FE9_AUX_FX_STATS=1 prints each effect's input / output peak once a second (debug).
// Checked with a synthetic run of this code: ReverbHI impulse response decays at 40.8 dB/s for
// time 1.5 s (RT60 1.47 s); chorus (10 ms, no variation) returns the input 162 samples later
// (one 5 ms block + the filter's 2 samples; the AX adds another block), correlation 1.0000,
// gain 1.000. Most sound effects send to aux A (the reverb); nothing
// sends to aux B.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <functional>
#include <map>
#include <vector>

#include "fe9/endian.h"
#include "fe9/host.h"

namespace {

int32_t toS32(float v) {   // fctiwz with saturation
    if (v >= 2147483520.0f) return INT32_MAX;
    if (v <= -2147483648.0f) return INT32_MIN;
    return (int32_t)v;
}

// ---- ReverbHI ----
struct DelayLine {
    std::vector<float> buf;
    int in = 0, out = 0;
    float last = 0.f;
    void create(int len, int delay) {   // DLcreate(len + 2) + DLsetdelay(len)
        buf.assign(len + 2, 0.f);
        in = 0;
        out = (int)buf.size() - delay;
        last = 0.f;
    }
    // store x, then the line's output moves on (the asm's order)
    void push(float x) {
        buf[in] = x;
        if (++in == (int)buf.size()) in = 0;
        last = buf[out];
        if (++out == (int)buf.size()) out = 0;
    }
};

struct ReverbHI {
    float params[6] = {-1, -1, -1, -1, -1, -1};
    DelayLine C[9], AP[9];
    float combCoef[9] = {}, lp[3] = {};
    float apc = 0, level = 0, damping = 0, crosstalk = 0;
    int preN = 0, prePos[3] = {};
    std::vector<float> pre[3];
    bool ok = false;

    void create(const float* p) {   // ReverbHICreate(coloration, time, mix, damping, preDelay, crosstalk)
        static const int lens[] = {1789, 1999, 2333, 433, 149, 47, 73, 67};
        float coloration = p[0], mix = p[1], time = p[2], damp = p[3], preDelay = p[4], ct = p[5];
        memcpy(params, p, sizeof params);
        ok = !(coloration < 0.f || coloration > 1.f || time < 0.01f || time > 10.f || mix < 0.f || mix > 1.f ||
               ct < 0.f || ct > 1.f || damp < 0.f || damp > 1.f || preDelay < 0.f || preDelay > 0.1f);
        if (!ok) return;
        for (int k = 0; k < 3; k++) {
            for (int i = 0; i < 3; i++) {
                C[i + k * 3].create(lens[i], lens[i]);
                combCoef[i + k * 3] = powf(10.f, (lens[i] * -3) / (32000.f * time));
            }
            for (int i = 0; i < 2; i++) AP[i + k * 3].create(lens[i + 3], lens[i + 3]);
            AP[k * 3 + 2].create(lens[k + 5], lens[k + 5]);
            lp[k] = 0.f;
        }
        apc = coloration;
        level = mix;
        crosstalk = ct;
        damping = damp < 0.05f ? 0.05f : damp;
        damping = 1.f - (damping * 0.8f + 0.05f);
        preN = preDelay != 0.f ? 1 : 0;   /* one sample, see above */
        for (int k = 0; k < 3; k++) {
            pre[k].assign(preN, 0.f);
            prePos[k] = 0;
        }
    }

    // DoCrossTalk(a, b, crosstalk / 2, 1 - crosstalk / 2) = fn_8026423C (exact asm since round
    // 19): a = x * end + y * start, b = x * start + y * end, fctiw (round to nearest), no
    // extra 0.6 on b (that came from the reference, not from PoR's kernel)
    void crossTalk(int32_t* a, int32_t* b) {
        float start = crosstalk * 0.5f, end = 1.f - crosstalk * 0.5f;
        for (int i = 0; i < 160; i++) {
            float x = (float)a[i], y = (float)b[i];
            a[i] = toS32(std::nearbyint(x * end + y * start));
            b[i] = toS32(std::nearbyint(x * start + y * end));
        }
    }

    void channel(int32_t* s, int k) {   // HandleReverb(s, rev, k)
        const float wet = level * 0.6f, dry = 0.6f - wet;
        DelayLine *c = &C[k * 3], *ap = &AP[k * 3];
        const float* cc = &combCoef[k * 3];
        for (int i = 0; i < 160; i++) {
            float in = (float)s[i], x = in;
            if (preN) {
                x = pre[k][prePos[k]];
                pre[k][prePos[k]] = in;
                if (++prePos[k] == preN) prePos[k] = 0;
            }
            c[0].push(cc[0] * c[0].last + x);
            c[1].push(cc[1] * c[1].last + x);
            c[2].push(cc[2] * c[2].last + x);
            float acc = c[0].last + c[1].last + c[2].last;
            for (int j = 0; j < 2; j++) {
                float prev = ap[j].last, v = apc * prev + acc;
                ap[j].push(v);
                acc = prev - apc * v;
            }
            acc *= 0.3f;
            acc = damping * lp[k] + acc;
            lp[k] = acc;
            float prev = ap[2].last, v = apc * prev + acc;
            ap[2].push(v);
            acc = prev - apc * v;
            s[i] = toS32(wet * acc + dry * in);
        }
    }
};

// ---- Chorus ----
struct Chorus {
    uint32_t params[3] = {~0u, ~0u, ~0u};
    int32_t ring[3][480] = {};
    int32_t old[3][3] = {};
    uint8_t currentLast = 1;
    uint32_t posLo = 0, posHi = 0, periodCount = 0, period = 0;
    int32_t pitchOffset = 0;

    void prepare(const uint32_t* p) {   // sndAuxCallbackPrepareChorus + UpdateSettings
        memcpy(params, p, sizeof params);
        memset(ring, 0, sizeof ring);
        memset(old, 0, sizeof old);
        currentLast = 1;
        uint32_t baseDelay = p[0], variation = p[1], per = p[2];
        posHi = 0x140 - ((baseDelay - 5) << 5);
        posLo = 0;
        posHi = (posHi + (currentLast - 1) * 0xA0) % 0x1E0;
        period = (per / 5 + 1) & ~1u;
        periodCount = period >> 1;
        pitchOffset = period ? (int32_t)((variation << 16) / (period * 5)) : 0;
    }

    void process(int32_t* bufs[3], const float* tab) {
        uint8_t next = (currentLast + 1) % 3;
        for (int c = 0; c < 3; c++) memcpy(&ring[c][next * 160], bufs[c], 160 * sizeof(int32_t));
        uint32_t pitchHi = (uint32_t)((pitchOffset >> 16) + 1), pitchLo = (uint32_t)(pitchOffset & 0xFFFF) << 16;
        if (period && --periodCount == 0) {
            periodCount = period;
            pitchOffset = -pitchOffset;
        }
        uint32_t endHi = posHi, endLo = posLo;
        for (int c = 0; c < 3; c++) {
            uint32_t hi = posHi, lo = posLo;
            float h0 = (float)old[c][0], h1 = (float)old[c][1], h2 = (float)old[c][2], h3 = (float)ring[c][hi];
            for (int i = 0; i < 160; i++) {
                const float* t = tab + ((lo >> 25) << 2);
                float y = h0 * t[0] + h1 * t[1] + h2 * t[2] + h3 * t[3];
                bufs[c][i] = toS32(y);
                uint32_t nlo = lo + pitchLo;
                uint32_t steps = (pitchHi & 1) + (nlo < lo);   // do_src1: carry only; do_src2: 1 + carry
                lo = nlo;
                while (steps--) {
                    if (++hi == 480) hi = 0;   // trigger 480 -> target 0
                    h0 = h1;
                    h1 = h2;
                    h2 = h3;
                    h3 = (float)ring[c][hi];
                }
            }
            old[c][0] = toS32(h0);
            old[c][1] = toS32(h1);
            old[c][2] = toS32(h2);
            endHi = hi;
            endLo = lo;
        }
        posHi = endHi % 480;
        posLo = endLo;
        currentLast = next;
    }
};

std::map<void*, ReverbHI*> gRev;
std::map<void*, Chorus*> gCho;
float gTab[512];
bool gTabOk = false;

const float* chorusTable() {   // rsmpTab12khz (128 phases x 4 taps) from the game's data
    if (!gTabOk) {
        const uint8_t* p = (const uint8_t*)fe9_p32(0x802A4590u);
        memcpy(gTab, p, sizeof gTab);
        if (fabsf(gTab[1] - 0.8022f) > 0.01f)   // not host order: swap
            for (float& f : gTab) {
                uint32_t v;
                memcpy(&v, &f, 4);
                v = __builtin_bswap32(v);
                memcpy(&f, &v, 4);
            }
        gTabOk = true;
        if (fabsf(gTab[1] - 0.8022f) > 0.01f) fprintf(stderr, "fe9-snd: chorus table not found (tab[1] = %g)\n", gTab[1]);
    }
    return gTab;
}
}  // namespace

extern "C" void fe9_aux_fx_host(uint8_t reason, void* info, void* user, int kind) {
    static const int mode = [] {
        const char* e = getenv("FE9_AUX_FX");
        return !e ? 0 : !strcmp(e, "pass") ? 1 : !strcmp(e, "off") ? 2 : 0;
    }();
    if (reason != 0 || !info || mode == 1) return;  // 0 = process a frame, 1 = shutdown
    int32_t** bufs = (int32_t**)info;
    // FE9_AUX_FX_STATS=1: per effect, every 200 frames (1 s), peak input and output
    static const bool stats = getenv("FE9_AUX_FX_STATS") != nullptr;
    static int64_t pin[2], pout[2], frames[2];
    auto peak = [&](int64_t& m) {
        for (int c = 0; c < 3; c++)
            if (bufs[c])
                for (int i = 0; i < 160; i++) m = std::max<int64_t>(m, std::llabs((int64_t)bufs[c][i]));
    };
    struct Report {
        bool on;
        int k;
        std::function<void()> f;
        ~Report() { if (on) f(); }
    } rep{stats && (kind == 0 || kind == 1), kind & 1, [&] {
              peak(pout[kind & 1]);
              if (++frames[kind & 1] % 200 == 0) {
                  fprintf(stderr, "fe9-snd: aux %s: peak in %lld out %lld\n", kind ? "chorus" : "reverb",
                          (long long)pin[kind & 1], (long long)pout[kind & 1]);
                  pin[kind & 1] = pout[kind & 1] = 0;
              }
          }};
    if (stats) peak(pin[kind & 1]);
    if (mode == 2 || !user || !bufs[0] || !bufs[1] || !bufs[2]) {
        for (int c = 0; c < 3; c++)
            if (bufs[c]) memset(bufs[c], 0, 160 * sizeof(int32_t));
        return;
    }
    const uint8_t* u = (const uint8_t*)user;
    if (kind == 0) {
        if (u[0x1C4]) return;   // bypass
        float p[6];
        memcpy(p, u + 0x1C8, sizeof p);
        ReverbHI*& r = gRev[user];
        if (!r) r = new ReverbHI;
        if (memcmp(p, r->params, sizeof p)) {
            r->create(p);
            fprintf(stderr, "fe9-snd: reverb HI: coloration %.2f mix %.2f time %.2f damping %.2f pre-delay %.3f crosstalk %.2f%s\n",
                    p[0], p[1], p[2], p[3], p[4], p[5], r->ok ? "" : " (invalid: silent)");
        }
        if (!r->ok) {
            for (int c = 0; c < 3; c++) memset(bufs[c], 0, 160 * sizeof(int32_t));
            return;
        }
        if (r->crosstalk != 0.f) r->crossTalk(bufs[0], bufs[1]);
        for (int c = 0; c < 3; c++) r->channel(bufs[c], c);
    } else {
        uint32_t p[3];
        memcpy(p, u + 0x90, sizeof p);
        Chorus*& c = gCho[user];
        if (!c) c = new Chorus;
        if (memcmp(p, c->params, sizeof p)) {
            c->prepare(p);
            fprintf(stderr, "fe9-snd: chorus: base delay %u ms, variation %u ms, period %u ms\n", p[0], p[1], p[2]);
        }
        c->process(bufs, chorusTable());
    }
}

// ---------------------------------------------------------------------------------------------
// Test hook (no game change): FE9_TEST_SFX="id[,id...]" starts these MusyX SFX ids one after the
// other, one every FE9_TEST_SFX_EVERY seconds (default 1.5), through the game's own sndFXStartEx
// (fn_8024B754) as an interrupt on the game CPU. Armed by the first sndPushGroup (MusyX is up
// then). For checking the synth -> AX HLE -> output chain while the game cannot reach a screen
// with sound; see docs/port/P5_AUDIO.md.
#include <pthread.h>
#include <unistd.h>
#include <vector>
#include <string>

extern "C" void fe9_irq_post(void (*fn)(void*), void* arg);
extern "C" int32_t fn_8024B754(int32_t fx, int32_t vol, int32_t pan, int32_t studio);

namespace {
std::vector<int> gTestIds;
double gTestEvery = 1.5;

void testFire(void* arg) {
    int id = (int)(intptr_t)arg;
    int32_t h = fn_8024B754(id, 0x7F, 0x40, 0);
    fprintf(stderr, "fe9-snd: test SFX %d (0x%x) -> voice 0x%x\n", id, id, (unsigned)h);
    if (getenv("FE9_TEST_SFX_VOL")) {  // MusyX volume groups (synthMasterFader, 0x30 bytes each)
        const float* f = (const float*)fe9_p32(0x8034C324u);
        fprintf(stderr, "fe9-snd: vgroup volumes:");
        for (int g = 0; g < 32; g++) fprintf(stderr, " %d:%.2f/t%u", g, f[g * 12], ((const uint8_t*)(f + g * 12))[0x2D]);
        fprintf(stderr, "\n");
    }
}

void* testThread(void*) {
    for (size_t i = 0;; i++) {
        usleep((useconds_t)(gTestEvery * 1e6));
        fe9_irq_post(testFire, (void*)(intptr_t)gTestIds[i % gTestIds.size()]);
    }
    return nullptr;
}
}  // namespace

// FE9_TEST_BGM=NAME: FE9_TEST_BGM_AT seconds (default 3) after the first sndPushGroup, start the
// game's BGM cue NAME (e.g. BGM_ENV_TITLE1, what the title screen plays) with its own call
// fn_80148618(name, fade 500 ms), as an interrupt on the game CPU.
extern "C" int32_t fn_80148618(void* name, void* fade);
namespace {
char gBgmName[64];
extern "C" void* fn_8000D2BC(void* name);
void bgmFire(void*) {
    if (getenv("FE9_TEST_BGM_DEF")) {  // the cue's definition record (label lookup)
        const uint8_t* d = (const uint8_t*)fn_8000D2BC(fe9_p32(fe9_c32(gBgmName)));
        fprintf(stderr, "fe9-snd: cue %s def %p:", gBgmName, (const void*)d);
        for (int i = 0; d && i < 0x20; i++) fprintf(stderr, " %02x", d[i]);
        fprintf(stderr, "\n");
    }
    int32_t r = fn_80148618(fe9_p32(fe9_c32(gBgmName)), (void*)(uintptr_t)500);
    fprintf(stderr, "fe9-snd: test BGM %s -> %d\n", gBgmName, r);
}
extern "C" uint8_t lbl_8032FF08[];   // defined in C (text_80149F38.c): a host address
void bgmDump(void*) {  // FE9_TEST_BGM_DEF=1: the four BGM channel objects (lbl_8032FF08, 0x30 bytes each)
    const uint8_t* e = lbl_8032FF08;
    for (int i = 0; i < 4; i++, e += 0x30) {
        fprintf(stderr, "fe9-snd: BGM channel %d:", i);
        for (int k = 0; k < 0x30; k++) fprintf(stderr, "%s%02x", k % 4 ? "" : " ", e[k]);
        fprintf(stderr, "\n");
    }
}
void voiceCount(void*) {  // FE9_TEST_BGM_VOICES=1: active DSP voices (lbl_80368AA0, 0xF8 bytes each, state +0xF0)
    uint32_t arr = *(const uint32_t*)fe9_p32(0x80368AA0u);
    const uint8_t* v = (const uint8_t*)fe9_p32(arr);
    int n = 0;
    for (int i = 0; v && i < 64; i++) n += v[i * 0xF8 + 0xF0] != 0;
    fprintf(stderr, "fe9-snd: active DSP voices %d\n", n);
}
void* voiceThread(void*) {
    for (;;) {
        usleep(1000000);
        fe9_irq_post(voiceCount, nullptr);
    }
    return nullptr;
}
void* bgmThread(void*) {
    if (getenv("FE9_TEST_BGM_VOICES")) {
        pthread_t t;
        pthread_create(&t, nullptr, voiceThread, nullptr);
        pthread_detach(t);
    }
    const char* at = getenv("FE9_TEST_BGM_AT");
    usleep((useconds_t)((at ? atof(at) : 3.0) * 1e6));
    fe9_irq_post(bgmFire, nullptr);
    if (getenv("FE9_TEST_BGM_DEF"))
        for (int i = 0; i < 3; i++) {
            usleep(500000);
            fe9_irq_post(bgmDump, nullptr);
        }
    return nullptr;
}
}  // namespace

extern "C" void fe9_save_selftest_arm(void);   // save_fmt.cpp
extern "C" void fe9_aramcheck_arm(void);

extern "C" void fe9_snd_test_arm(void) {
    static bool armed = false;
    if (armed) return;
    armed = true;
    fe9_save_selftest_arm();
    fe9_aramcheck_arm();
    if (const char* b = getenv("FE9_TEST_BGM")) {
        snprintf(gBgmName, sizeof gBgmName, "%s", b);
        pthread_t t;
        pthread_create(&t, nullptr, bgmThread, nullptr);
        pthread_detach(t);
    }
    const char* e = getenv("FE9_TEST_SFX");
    if (!e || !*e) return;
    std::string s(e);
    size_t p = 0;
    while (p < s.size()) {
        size_t q = s.find(',', p);
        if (q == std::string::npos) q = s.size();
        gTestIds.push_back((int)strtol(s.substr(p, q - p).c_str(), nullptr, 0));
        p = q + 1;
    }
    if (const char* v = getenv("FE9_TEST_SFX_EVERY")) gTestEvery = atof(v);
    if (gTestIds.empty()) return;
    pthread_t t;
    pthread_create(&t, nullptr, testThread, nullptr);
    pthread_detach(t);
}

#include <cstdarg>
// debug print for temporary TARGET_PC instrumentation of game code (FE9_TRACE_MUSYX=2)
extern "C" void fe9_dbg(const char* fmt, ...) {
    static const int on = [] { const char* e = getenv("FE9_TRACE_MUSYX"); return e && atoi(e) >= 2; }();
    if (!on) return;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}
#include <execinfo.h>
extern "C" void fe9_dbg_bt(void) {
    static const int on = [] { const char* e = getenv("FE9_TRACE_MUSYX"); return e && atoi(e) >= 2; }();
    if (!on) return;
    void* f[12];
    int n = backtrace(f, 12);
    backtrace_symbols_fd(f, n, 2);
}
extern "C" void fe9_dbg_bt2(void) { void* f[16]; int n = backtrace(f, 16); backtrace_symbols_fd(f, n, 2); }

// dataGetLayer (fn_8025094C, text_80250128.c / text_80249DD0.c) calls MusyX's binary search by
// the name `BSearch`; the console code calls fn_802612A0 (sndBSearch). Forward it.
extern "C" void* fn_802612A0(void* key, void* base, int32_t count, int32_t stride, int32_t (*cmp)(void*, void*));
extern "C" void* BSearch(void* key, void* base, int32_t count, int32_t stride, int32_t (*cmp)(void*, void*)) {
    return fn_802612A0(key, base, count, stride, cmp);
}

// FE9_TEST_ARAMCHECK=FILE.samp[:base] (+ FE9_TEST_ARAMCHECK_AT=s, default 25): compare host ARAM
// from base (default 0x4500, MusyX's first sample) with the .samp file and list mismatching
// 0x1000-byte blocks (debugging the sample upload).
extern "C" uint8_t* fe9_aram(void);
namespace {
void* aramCheckThread(void*) {
    const char* at = getenv("FE9_TEST_ARAMCHECK_AT");
    usleep((useconds_t)((at ? atof(at) : 25.0) * 1e6));
    std::string arg = getenv("FE9_TEST_ARAMCHECK");
    uint32_t base = 0x4500;
    size_t c = arg.rfind(':');
    if (c != std::string::npos && c > 1) { base = (uint32_t)strtoul(arg.c_str() + c + 1, nullptr, 0); arg = arg.substr(0, c); }
    FILE* f = fopen(arg.c_str(), "rb");
    if (!f) return nullptr;
    std::vector<uint8_t> d;
    uint8_t tmp[65536];
    size_t r;
    while ((r = fread(tmp, 1, sizeof tmp, f)) > 0) d.insert(d.end(), tmp, tmp + r);
    fclose(f);
    const uint8_t* a = fe9_aram() + base;
    int bad = 0, zero = 0;
    for (size_t o = 0; o < d.size(); o += 0x1000) {
        size_t n = std::min<size_t>(0x1000, d.size() - o);
        if (memcmp(a + o, d.data() + o, n)) {
            bool z = true;
            for (size_t k = 0; k < n; k++) if (a[o + k]) { z = false; break; }
            zero += z;
            if (bad++ < 20) fprintf(stderr, "fe9-snd: ARAM block %#zx differs from the file%s\n", o, z ? " (zero)" : "");
        }
    }
    fprintf(stderr, "fe9-snd: ARAM check %s: %d of %zu blocks differ (%d zero)\n", arg.c_str(), bad, (d.size() + 0xFFF) / 0x1000, zero);
    return nullptr;
}
}  // namespace
extern "C" void fe9_aramcheck_arm(void) {
    if (!getenv("FE9_TEST_ARAMCHECK")) return;
    pthread_t t;
    pthread_create(&t, nullptr, aramCheckThread, nullptr);
    pthread_detach(t);
}

/* Start of fn_8025A3A4 (one DSP command list, every 5 ms): the lists of playing voices, one per studio.
   Issue 37 (Windows, chapter 1): a playing voice's prev pointer was 0x42920000, a float, and the game
   crashed when the voice was taken out of its list. What wrote it is unknown. A broken list is named in the
   log with the words of the damaged voice and built again from the voices that play. */
extern "C" void fe9_musyx_check_voices(void) {
    auto rd = [](uint32_t a) { return *(uint32_t*)FE9_WII(a); };
    const uint32_t arr = rd(0x80368AA0u), kVoice = 0xF8;
    if (!arr) return;
    const uint32_t voices = *(uint8_t*)FE9_WII(0x80368AD2u), studios = *(uint8_t*)FE9_WII(0x80368AD1u);
    for (uint32_t s = 0; s < studios; s++) {
        uint32_t* head = (uint32_t*)FE9_WII(0x8035B838u + s * 0xBC + 0x48);
        uint32_t prev = 0, bad = 0, n = 0;
        for (uint32_t v = *head; v; prev = v, v = rd(v + 0xC)) {
            uint32_t d = v - arr;
            const uint8_t* p = (const uint8_t*)FE9_WII(v);
            if (d >= voices * kVoice || d % kVoice || rd(v + 0x10) != prev || !p[0xF0] || p[0xF3] != s || ++n > voices) {
                bad = v;
                break;
            }
        }
        if (!bad) continue;
        static int logged;
        if (logged++ < 10) {
            uint32_t d = bad - arr;
            bool ours = d < voices * kVoice;
            fprintf(stderr, "fe9-snd: voice list of studio %u broken at %08x (voice %d, prev should be %08x); built again. Words:",
                    s, bad, ours ? (int)(d / kVoice) : -1, prev);
            for (uint32_t i = 0; ours && i < kVoice; i += 4) fprintf(stderr, " %08x", rd(arr + d / kVoice * kVoice + i));
            fprintf(stderr, "\n");
        }
        prev = *head = 0;
        for (uint32_t i = 0; i < voices; i++) {
            uint32_t a = arr + i * kVoice;
            const uint8_t* p = (const uint8_t*)FE9_WII(a);
            if (!p[0xF0] || p[0xF3] != s) continue;
            *(uint32_t*)FE9_WII(a + 0xC) = 0;
            *(uint32_t*)FE9_WII(a + 0x10) = prev;
            if (prev) *(uint32_t*)FE9_WII(prev + 0xC) = a;
            else *head = a;
            prev = a;
        }
    }
}
