/* ax_test: standalone check of the host audio layer (docs/port/P5_AUDIO.md) without the game.
 *
 * Plays the part of MusyX against the real dol-extra files (dsp_ax.cpp, aram.cpp, ai.cpp,
 * snd_output.cpp): boots the DSP task through DSPAddTask with a GameCube-layout DSPTaskInfo
 * (callbacks truncated to 32 bits as PoR's fn_80263534 leaves them), uploads two samples with
 * ARQ, registers an AI callback that builds an AX command list every 5 ms (two chained
 * chunks: SETUP, PB_ADDR, PROCESS, MIX_AUXA, UPLOAD_LRS, MORE, OUTPUT, END) and renders 2 s
 * offline:
 *   voice A: DSP-ADPCM, 500 Hz sine at 32 kHz (encoded here), looped, no SRC, mostly left,
 *            also sent to aux A;
 *   voice B: PCM16 big-endian, 1000 Hz sine at 16 kHz, looped, linear SRC ratio 0.5, mostly
 *            right, volume-envelope fade in, then PB updates: envelope held at frame 10,
 *            voice stopped at frame 300 (1.5 s).
 * Checks tone amplitudes (Goertzel) per channel, the residual (SNR), the stop, the aux
 * upload, ARQ round trips and the PB write-back, and writes the output as a WAV.
 *
 *   fe9_ax_test [out.wav] [--order host|be|both]     (default: build dir ax_test.wav, both)
 *   FE9_AUDIO=coreaudio|wav:<path>|null fe9_ax_test --live N
 *       the same voices for N seconds in real time through snd_output.cpp's output thread
 *       (listen, or check the WAV); passes if ~200 lists per second ran
 * --order both runs the scenario once per byte order of DSP-visible memory (in child
 * processes) and requires identical output. Exit status 0 = all checks passed. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "../dol-extra/audio_hw.h"

/* ------------------------------------------------------------------ host services the
   OS layer provides in fe9_host: interrupts (one worker thread, in order) and the
   handle table (not needed here) */
namespace {
std::mutex gIrqMx;
std::condition_variable gIrqCv, gIdleCv;
std::deque<std::pair<void (*)(void*), void*>> gIrqQ;
bool gIrqBusy = false;

void irqWorker() {
    std::unique_lock<std::mutex> l(gIrqMx);
    for (;;) {
        gIrqCv.wait(l, [] { return !gIrqQ.empty(); });
        auto e = gIrqQ.front();
        gIrqQ.pop_front();
        gIrqBusy = true;
        l.unlock();
        e.first(e.second);
        l.lock();
        gIrqBusy = false;
        if (gIrqQ.empty()) gIdleCv.notify_all();
    }
}
void waitIdle() {
    std::unique_lock<std::mutex> l(gIrqMx);
    gIdleCv.wait(l, [] { return gIrqQ.empty() && !gIrqBusy; });
}
}  // namespace

extern "C" void fe9_irq_post(void (*fn)(void*), void* arg) {
    std::lock_guard<std::mutex> g(gIrqMx);
    gIrqQ.push_back({fn, arg});
    gIrqCv.notify_one();
}
extern "C" void* fe9_wii2fn(uint32_t) { return nullptr; }

/* the SDK entry points under test (dol-extra, GameCube ABI) */
extern "C" {
uint32_t fe9_ARInit(uint32_t*, uint32_t);
uint32_t fe9_ARAlloc(uint32_t);
uint32_t fe9_ARGetBaseAddress(void);
uint32_t fe9_ARGetSize(void);
void fe9_ARQInit(void);
int fe9_ARQCheckInit(void);
void fe9_ARQPostRequest(void*, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint32_t, uint64_t);
void fe9_AIInit(uint8_t*);
uintptr_t fe9_AIRegisterDMACallback(uintptr_t);
void fe9_AIInitDMA(uint64_t, uint32_t);
void fe9_AIStartDMA(void);
uint32_t fe9_AIGetDMAStartAddr(void);
void fe9_DSPInit(void);
void* fe9_DSPAddTask(void*);
void fe9_DSPSendMailToDSP(uint32_t);
uint32_t fe9_DSPCheckMailToDSP(void);
uint32_t fe9_DSPCheckMailFromDSP(void);
uint32_t fe9_DSPReadMailFromDSP(void);
}

namespace {
constexpr int kRate = 32000;
/* GameCube addresses of the test's objects */
constexpr uint32_t MRAM_A = 0x80100000, MRAM_B = 0x80110000, MRAM_RB = 0x80120000;
constexpr uint32_t AIBUF = 0x80200000;
constexpr uint32_t PB_A = 0x80201000, PB_B = 0x80201100, SETUP = 0x80201200, UPD_B = 0x80201300;
constexpr uint32_t LIST1 = 0x80202000, LIST2 = 0x80202100;
constexpr uint32_t AUX_UP = 0x80203000, AUX_DL = 0x80204000, LRS = 0x80205000, SURR = 0x80206000;
constexpr uint32_t TASK = 0x80300000, ARQREQ = 0x80300100;
constexpr uint32_t ARAM_A = 0x10000, ARAM_B = 0x20000;   /* byte addresses in ARAM */

uint8_t* P(uint32_t a) { return fe9_audio_ptr(a); }
void w16(uint32_t a, uint16_t v) { fe9_audio_wr16(P(a), v); }
uint16_t r16(uint32_t a) { return fe9_audio_rd16(P(a)); }

int failures = 0;
void check(bool ok, const char* what, double v = 0, double want = 0) {
    printf("  %-4s %-52s %10.5f (want %.5f)\n", ok ? "ok" : "FAIL", what, v, want);
    if (!ok) failures++;
}

/* ---------------------------------------------------------------- DSP-ADPCM encoder */
int16_t gCoef[16];
int16_t clamp16(int v) { return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); }
/* one 14-sample frame with predictor p, scale s; returns squared error, writes 8 bytes */
double encFrame(const int16_t* x, int p, int s, int16_t& h1, int16_t& h2, uint8_t* out) {
    double err = 0;
    int c1 = gCoef[2 * p], c2 = gCoef[2 * p + 1];
    if (out) {
        memset(out, 0, 8);
        out[0] = (uint8_t)(p << 4 | s);
    }
    for (int i = 0; i < 14; i++) {
        int pred = c1 * h1 + c2 * h2 + 1024;
        int best = 0;
        double be = 1e30;
        int bv = 0;
        for (int n = -8; n < 8; n++) {
            int v = clamp16((((n << s) << 11) + pred) >> 11);
            double e = (double)(v - x[i]) * (v - x[i]);
            if (e < be) { be = e; best = n; bv = v; }
        }
        err += be;
        if (out) out[1 + i / 2] |= (uint8_t)((best & 15) << ((i & 1) ? 0 : 4));
        h2 = h1;
        h1 = (int16_t)bv;
    }
    return err;
}
std::vector<uint8_t> encodeAdpcm(const std::vector<int16_t>& x) {
    std::vector<uint8_t> out(x.size() / 14 * 8);
    int16_t h1 = 0, h2 = 0;
    for (size_t f = 0; f < x.size() / 14; f++) {
        double be = 1e300;
        int bp = 0, bs = 0;
        for (int p = 0; p < 8; p++)
            for (int s = 0; s < 13; s++) {
                int16_t a = h1, b = h2;
                double e = encFrame(&x[f * 14], p, s, a, b, nullptr);
                if (e < be) { be = e; bp = p; bs = s; }
            }
        encFrame(&x[f * 14], bp, bs, h1, h2, &out[f * 8]);
    }
    return out;
}

double goertzel(const std::vector<int16_t>& lr, int ch, int from, int n, double hz) {
    double w = 2 * M_PI * hz / kRate, c = 2 * cos(w), s1 = 0, s2 = 0;
    for (int i = 0; i < n; i++) {
        double s0 = lr[2 * (from + i) + ch] / 32768.0 + c * s1 - s2;
        s2 = s1;
        s1 = s0;
    }
    double re = s1 - s2 * cos(w), im = s2 * sin(w);
    return 2 * sqrt(re * re + im * im) / n;
}
/* residual after removing the 500 Hz and 1000 Hz components (least squares), in dB below the signal */
double snr(const std::vector<int16_t>& lr, int ch, int from, int n) {
    double fr[2] = {500, 1000}, a[2][2];
    for (int k = 0; k < 2; k++) {
        double w = 2 * M_PI * fr[k] / kRate, sc = 0, ss = 0;
        for (int i = 0; i < n; i++) {
            double v = lr[2 * (from + i) + ch] / 32768.0;
            sc += v * cos(w * (from + i));
            ss += v * sin(w * (from + i));
        }
        a[k][0] = 2 * sc / n;
        a[k][1] = 2 * ss / n;
    }
    double sig = 0, res = 0;
    for (int i = 0; i < n; i++) {
        double v = lr[2 * (from + i) + ch] / 32768.0, m = 0;
        for (int k = 0; k < 2; k++) {
            double w = 2 * M_PI * fr[k] / kRate;
            m += a[k][0] * cos(w * (from + i)) + a[k][1] * sin(w * (from + i));
        }
        sig += m * m;
        res += (v - m) * (v - m);
    }
    return 10 * log10(sig / (res + 1e-20));
}

/* ---------------------------------------------------------------- "MusyX" */
volatile int gBooted = 0, gIdle = 0, gPending = 0;
int gCur = 0, gFrame = 0, gArqDone = 0;
uint32_t gYields = 0;

void initCb(void*) { gBooted = gIdle = 1; }
void resCb(void*) { gIdle = 1; }
void doneCb(void*) {}
void arqCb(uint32_t req) {
    if (fe9_audio_gc(req) == ARQREQ) gArqDone++;
}

void pbWrite(uint32_t pb, const uint16_t* w) {
    for (int i = 0; i < 0x62; i++) w16(pb + 2 * i, w[i]);
}

void buildList(uint32_t dest) {
    uint32_t a = LIST1;
    auto put = [&](uint16_t v) { w16(a, v); a += 2; };
    auto putA = [&](uint32_t v) { put((uint16_t)(v >> 16)); put((uint16_t)v); };
    put(0x00); putA(SETUP);
    put(0x02); putA(PB_A);
    put(0x03);
    put(0x04); putA(AUX_UP); putA(AUX_DL);
    put(0x0D); putA(LIST2); put(0x20);   /* chain to the second chunk */
    a = LIST2;
    put(0x06); putA(LRS);
    put(0x0E); putA(SURR); putA(dest);
    put(0x0F);
}

/* PB updates of voice B for this frame (MusyX: the per-voice 0x80-byte list) */
void voiceBUpdates() {
    uint16_t num[5] = {0, 0, 0, 0, 0};
    int n = 0;
    auto add = [&](int ms, uint16_t off, uint16_t v) {
        w16(UPD_B + 4 * n, off);
        w16(UPD_B + 4 * n + 2, v);
        num[ms]++;
        n++;
    };
    if (gFrame == 10) {            /* fade in done: hold the envelope */
        add(0, 0x32, 0x7FFF);
        add(0, 0x33, 0);
    }
    if (gFrame == 300) add(2, 0x07, 0);   /* key off at 1.5 s + 2 ms */
    for (int i = 0; i < 5; i++) w16(PB_B + 0x44 + 2 * i, num[i]);
    w16(PB_B + 0x4E, (uint16_t)(UPD_B >> 16));
    w16(PB_B + 0x50, (uint16_t)UPD_B);
}

void aiCallback() {   /* fn_802632DC + fn_802614CC, reduced */
    gCur = (gCur + 1) % 4;
    fe9_AIInitDMA(AIBUF + gCur * 0x280, 0x280);
    if (!gIdle) {
        gPending = 1;
        return;
    }
    gFrame++;
    buildList(AIBUF + ((gCur + 2) % 4) * 0x280);
    voiceBUpdates();
    gIdle = 0;
    fe9_DSPSendMailToDSP(0xBABE0000u | 0x40);
    while (fe9_DSPCheckMailToDSP()) {}
    fe9_DSPSendMailToDSP(LIST1);
    while (fe9_DSPCheckMailToDSP()) {}
    while (fe9_DSPCheckMailFromDSP())
        if (fe9_DSPReadMailFromDSP() == 0xDCD10002) gYields++;
}

int gLive = 0;   /* --live N: N seconds through the output thread instead of offline rendering */

int runScenario(const char* wav, bool be) {
    fe9_audio_set_order(be);
    printf("ax_test: byte order %s -> %s\n", be ? "big-endian" : "host", wav);
    std::thread(irqWorker).detach();

    /* MEM1 in the window (fe9_host: os_min.cpp maps the whole window) */
    void* want = P(0x80000000);
    void* m = mmap(want, 0x01800000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON | MAP_FIXED, -1, 0);
    if (m != want) {
        fprintf(stderr, "ax_test: cannot map MEM1 at %p\n", want);
        return 2;
    }

    /* DSP boot: DSPTaskInfo filled the way fn_80263534 does (8-byte stores at 0x28, 0x2C, 0x30,
       then a 4-byte 0 at 0x34): only the callbacks' low halves are left */
    uint8_t* t = P(TASK);
    void* cbs[3] = {(void*)initCb, (void*)resCb, (void*)doneCb};
    for (int i = 0; i < 3; i++) memcpy(t + 0x28 + 4 * i, &cbs[i], 8);
    memset(t + 0x34, 0, 4);
    fe9_DSPInit();
    fe9_DSPAddTask(t);
    waitIdle();
    check(gBooted == 1, "DSP task booted (init_cb from truncated pointer)", gBooted, 1);

    /* ARAM: two samples through ARQ (MRAM -> ARAM), read one back (ARAM -> MRAM) */
    uint32_t base = fe9_ARInit(nullptr, 0);
    fe9_ARQInit();
    uint32_t blk = fe9_ARAlloc(0xBFC000);
    check(base == 0x4000 && blk == 0x4000 && fe9_ARGetSize() == 0x1000000 && fe9_ARQCheckInit(),
          "ARInit / ARAlloc / ARGetSize / ARQCheckInit", blk, 0x4000);

    int nA = 448;   /* 7 cycles of 500 Hz = 32 ADPCM frames */
    std::vector<int16_t> sa(nA);
    for (int i = 0; i < nA; i++) sa[i] = (int16_t)lrint(16384 * sin(2 * M_PI * 500 * i / kRate));
    double wsin = 2 * M_PI * 500 / kRate;
    int16_t coefs[16] = {0, 0, 2048, 0, 4096, -2048, (int16_t)lrint(2 * cos(wsin) * 2048), -2048,
                         3584, -1536, 1024, 1024, 3072, -1024, 1536, 512};
    memcpy(gCoef, coefs, sizeof coefs);
    std::vector<uint8_t> adpcm = encodeAdpcm(sa);
    memcpy(P(MRAM_A), adpcm.data(), adpcm.size());

    int nB = 1600;  /* 100 cycles of 1000 Hz at 16 kHz */
    for (int i = 0; i < nB; i++) {
        int16_t v = (int16_t)lrint(16384 * sin(2 * M_PI * 1000 * i / 16000.0));
        P(MRAM_B)[2 * i] = (uint8_t)(v >> 8);   /* sample data: big-endian, as on disc */
        P(MRAM_B)[2 * i + 1] = (uint8_t)v;
    }
    fe9_ARQPostRequest(P(ARQREQ), 0x2A, 0, 0, MRAM_A, ARAM_A, (uint32_t)adpcm.size(), (uintptr_t)arqCb);
    fe9_ARQPostRequest(P(ARQREQ), 0x2A, 0, 1, MRAM_B & 0x3FFFFFFF, ARAM_B, nB * 2, (uint32_t)(uintptr_t)arqCb);
    waitIdle();
    check(gArqDone == 2, "ARQ callbacks (full and truncated pointer)", gArqDone, 2);
    fe9_ARQPostRequest(P(ARQREQ), 0x2A, 1, 0, ARAM_B, MRAM_RB, nB * 2, 0);
    check(memcmp(P(MRAM_RB), P(MRAM_B), nB * 2) == 0 && fe9_audio_ld32(P(ARQREQ) + 0xC) == 0,
          "ARQ ARAM -> MRAM round trip, request fields", 1, 1);

    /* voices */
    uint16_t a[0x62] = {}, b[0x62] = {};
    uint32_t nib = ARAM_A * 2;
    a[0x0C / 2] = 0x0001 | 0x0002 | 0x0010 | 0x0020;   /* main L/R, aux A L/R */
    a[0x0E / 2] = 1;
    a[0x12 / 2] = 0x4000;  /* main L */
    a[0x16 / 2] = 0x1000;  /* main R */
    a[0x1A / 2] = 0x2000;  /* aux A L */
    a[0x1E / 2] = 0x2000;  /* aux A R */
    a[0x64 / 2] = 0x7FFF;
    a[0x6E / 2] = 1;
    a[0x70 / 2] = 0x00;
    uint32_t endA = nib + (nA / 14 - 1) * 16 + 15;
    a[0x72 / 2] = (uint16_t)(nib >> 16); a[0x74 / 2] = (uint16_t)nib;
    a[0x76 / 2] = (uint16_t)(endA >> 16); a[0x78 / 2] = (uint16_t)endA;
    a[0x7A / 2] = (uint16_t)(nib >> 16); a[0x7C / 2] = (uint16_t)nib;
    for (int i = 0; i < 16; i++) a[0x7E / 2 + i] = (uint16_t)coefs[i];
    a[0xA0 / 2] = adpcm[0];
    a[0xB4 / 2] = adpcm[0];
    a[0x08 / 2] = 2;       /* no SRC */
    a[0xA6 / 2] = 1;       /* ratio 1.0 */
    a[0x00 / 2] = (uint16_t)(PB_B >> 16); a[0x02 / 2] = (uint16_t)PB_B;

    uint32_t sB = ARAM_B / 2, endB = sB + nB - 1;
    b[0x0C / 2] = 0x0001 | 0x0002;
    b[0x0E / 2] = 1;
    b[0x12 / 2] = 0x1000;
    b[0x16 / 2] = 0x4000;
    b[0x64 / 2] = 0;       /* envelope: fade in over 50 ms */
    b[0x66 / 2] = 20;
    b[0x6E / 2] = 1;
    b[0x70 / 2] = 0x0A;
    b[0x72 / 2] = (uint16_t)(sB >> 16); b[0x74 / 2] = (uint16_t)sB;
    b[0x76 / 2] = (uint16_t)(endB >> 16); b[0x78 / 2] = (uint16_t)endB;
    b[0x7A / 2] = (uint16_t)(sB >> 16); b[0x7C / 2] = (uint16_t)sB;
    b[0x9E / 2] = 0x800;
    b[0x08 / 2] = 1;       /* linear */
    b[0xA8 / 2] = 0x8000;  /* ratio 0.5 */
    pbWrite(PB_A, a);
    pbWrite(PB_B, b);

    /* AI: MusyX's 4 x 0x280 ring; the callback registered as a truncated value */
    if (gLive) {   /* real time: the output thread of snd_output.cpp drives the AI (FE9_AUDIO as given) */
        fe9_AIInit(nullptr);
        fe9_AIInitDMA(AIBUF, 0x280);
        fe9_AIRegisterDMACallback((uint32_t)(uintptr_t)aiCallback);
        fe9_AIStartDMA();
        std::this_thread::sleep_for(std::chrono::milliseconds(gLive * 1000));
        fe9_snd_output_stop();
        printf("ax_test: live %d s: %d lists (%.1f per second, want 200)\n", gLive, gFrame, gFrame / (double)gLive);
        return gFrame > 150 * gLive ? 0 : 1;
    }
    setenv("FE9_AUDIO", "off", 1);   /* offline: no output thread */
    fe9_AIInit(nullptr);
    fe9_AIInitDMA(AIBUF, 0x280);
    fe9_AIRegisterDMACallback((uint32_t)(uintptr_t)aiCallback);
    fe9_AIStartDMA();
    check(fe9_AIGetDMAStartAddr() == (AIBUF & 0x3FFFFFFF), "AIGetDMAStartAddr is physical", fe9_AIGetDMAStartAddr(),
          AIBUF & 0x3FFFFFFF);

    int frames = 2 * kRate;
    std::vector<int16_t> out(2 * frames);
    fe9_snd_render(out.data(), frames, waitIdle);
    fe9_snd_wav_write(wav, out.data(), frames, kRate);

    printf("  frames %d, lists %d, yields read %u\n", frames, gFrame, gYields);
    check(gFrame == frames / 160 && gYields == (uint32_t)gFrame && !gPending, "one list + one yield mail per 5 ms",
          gFrame, frames / 160);
    /* steady state 0.25 s .. 0.75 s (whole cycles of both tones: 8000 samples) */
    int from = 8000, n = 16000;
    double aL = goertzel(out, 0, from, n, 500), aR = goertzel(out, 1, from, n, 500);
    double bL = goertzel(out, 0, from, n, 1000), bR = goertzel(out, 1, from, n, 1000);
    check(fabs(aL - 0.25) < 0.0125, "L 500 Hz (ADPCM x 0x4000)", aL, 0.25);
    check(fabs(aR - 0.0625) < 0.0032, "R 500 Hz (ADPCM x 0x1000)", aR, 0.0625);
    check(fabs(bL - 0.0625) < 0.0032, "L 1000 Hz (PCM16 SRC 0.5 x 0x1000)", bL, 0.0625);
    check(fabs(bR - 0.25) < 0.0125, "R 1000 Hz (PCM16 SRC 0.5 x 0x4000)", bR, 0.25);
    double snrL = snr(out, 0, from, n), snrR = snr(out, 1, from, n);
    check(snrL > 30, "L SNR dB (tones vs residual)", snrL, 30);
    check(snrR > 30, "R SNR dB", snrR, 30);
    /* after the key-off (1.5 s + latency): only voice A */
    int f2 = 52000;
    double bR2 = goertzel(out, 1, f2, 8000, 1000), aR2 = goertzel(out, 1, f2, 8000, 500);
    check(bR2 < 0.001, "R 1000 Hz after PB-update key-off", bR2, 0);
    check(fabs(aR2 - 0.0625) < 0.0032, "R 500 Hz still playing", aR2, 0.0625);
    /* fade-in: first non-silent output ramps up */
    double early = goertzel(out, 1, 640, 320, 1000);
    check(early < 0.1, "R 1000 Hz during the envelope fade-in (20..30 ms)", early, 0.0);
    /* PB write-back and aux upload */
    check(r16(PB_B + 0x0E) == 0, "PB B written back with running = 0", r16(PB_B + 0x0E), 0);
    uint32_t curA = (uint32_t)r16(PB_A + 0x7A) << 16 | r16(PB_A + 0x7C);
    check(curA >= nib && curA <= endA && r16(PB_A + 0x0E) == 1, "PB A current address inside its loop", curA - nib, 0);
    double auxPeak = 0;
    for (int i = 0; i < 160; i++) auxPeak = fmax(auxPeak, fabs((double)(int32_t)fe9_audio_rd32(P(AUX_UP) + 4 * i)));
    check(auxPeak > 0.2 * 4096 && auxPeak < 4200, "aux A upload (voice A x 0x2000) peak", auxPeak, 4096);
    printf("ax_test: %s\n", failures ? "FAILED" : "all checks passed");
    return failures ? 1 : 0;
}
}  // namespace

int main(int argc, char** argv) {
    std::string wav = "ax_test.wav", order = "both";
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--order") && i + 1 < argc)
            order = argv[++i];
        else if (!strcmp(argv[i], "--live") && i + 1 < argc)
            gLive = atoi(argv[++i]);
        else
            wav = argv[i];
    }
    if (gLive) return runScenario(wav.c_str(), order == "be");
    if (order != "both") return runScenario(wav.c_str(), order == "be");
    /* both byte orders, each in a child process (fresh window mapping and SDK state) */
    std::string w2 = wav.substr(0, wav.size() > 4 && wav.compare(wav.size() - 4, 4, ".wav") == 0 ? wav.size() - 4 : wav.size()) + "_be.wav";
    int rc = 0;
    for (int be = 0; be < 2; be++) {
        fflush(stdout);
        pid_t p = fork();
        if (p == 0) {
            int r = runScenario(be ? w2.c_str() : wav.c_str(), be);
            fflush(stdout);
            _exit(r);
        }
        int st = 0;
        waitpid(p, &st, 0);
        if (!WIFEXITED(st) || WEXITSTATUS(st)) rc = 1;
    }
    FILE* f1 = fopen(wav.c_str(), "rb");
    FILE* f2 = fopen(w2.c_str(), "rb");
    bool same = f1 && f2;
    while (same) {
        int c1 = fgetc(f1), c2 = fgetc(f2);
        if (c1 != c2) same = false;
        if (c1 == EOF || c2 == EOF) break;
    }
    if (f1) fclose(f1);
    if (f2) fclose(f2);
    printf("ax_test: host-order and big-endian runs %s\n", same ? "produce identical WAVs" : "DIFFER");
    if (!same) rc = 1;
    printf("ax_test: %s\n", rc ? "FAILED" : "PASSED");
    return rc;
}
