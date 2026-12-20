/* snd_output.cpp: audio output of fe9_host (docs/port/P5_AUDIO.md). Taken over from the RD
 * port (fe10-decomp port-plan: port/rvl-extra/snd_output.cpp: CoreAudio unit, ring buffer,
 * WAV / null outputs, the adaptive AI FIFO) and reduced to the GameCube case: there is no
 * host sound engine, everything the console plays comes through AI DMA blocks (ai.cpp),
 * which the game's MusyX + our AX HLE (dsp_ax.cpp) fill.
 *
 * The output thread is the audio clock. Every 5 ms frame (160 stereo samples at 32 kHz) it
 * takes one block's worth of samples from the AI FIFO and posts as many AI interrupts
 * (fe9_irq_post -> fe9_ai_interrupt) as keep `ahead` blocks queued or in flight. Each
 * interrupt pushes the block that starts playing (fe9_snd_ai_push) and runs the game's AI
 * callback, which renders a later block. `ahead` starts at 6 blocks (30 ms), grows by 4 (up
 * to 32) after an underrun (interrupts late: the game CPU busy in host code) and shrinks by
 * 1 after 6 s without one.
 *
 * Output selection, environment FE9_AUDIO:
 *   coreaudio (default)  macOS default output, float stereo 32 kHz (CoreAudio converts)
 *   wav:<path>           no device; real-time paced; everything played goes to a WAV file
 *   null                 no device; real-time paced; samples dropped
 *   off                  no output thread at all (no AI interrupts: MusyX never runs a frame)
 * FE9_AUDIO_VOLUME=x master volume (default 1.0), FE9_TRACE_AI=1 a status line per second.
 * Without a usable CoreAudio device the output falls back to null. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <vector>
#include <atomic>
#include <chrono>
#include <mutex>
#include <string>
#include <thread>

#if defined(__linux__) || defined(_WIN32)
/* Linux (docs/port/LINUX.md, RD port snd_output.cpp): SDL3 audio stream (PipeWire, PulseAudio,
   ALSA, ...). SDL converts the 32 kHz float stereo to the device format; its callback only reads
   the ring. */
#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_error.h>
#endif
#if defined(__APPLE__)
#include <AudioToolbox/AudioToolbox.h>
#include <TargetConditionals.h>
#endif

#include "audio_hw.h"

namespace {
uint64_t gAiUnderEvents, gAiUnderFrames;   /* game blocks late (silence inserted), under gAiMx */
std::atomic<uint64_t> gDevUnder{0};        /* device callbacks that found the ring short */
constexpr int kRate = 32000;
constexpr int kFrame = 160;                 /* 5 ms */

/* single-producer single-consumer ring of interleaved stereo floats (device side) */
constexpr size_t kRingFrames = kRate / 2;   /* 0.5 s */
float gRing[kRingFrames * 2];
std::atomic<size_t> gWr{0}, gRd{0};
size_t ringFill() { return gWr.load(std::memory_order_acquire) - gRd.load(std::memory_order_acquire); }

std::atomic<bool> gStarted{false};
float gMaster = 1.0f;
FILE* gWav = nullptr;
uint32_t gWavBytes = 0;
bool gDevice = false;

/* AI FIFO: blocks pushed by the interrupts, in their own rate (32 or 48 kHz) */
constexpr size_t kAiCap = 32768;            /* stereo samples (~1 s) */
constexpr int kAheadMin = 6, kAheadMax = 32;   /* 30 ms: 20 ms underran on short host stalls */
std::mutex gAiMx;
int16_t gFifo[kAiCap * 2];                  /* left, right */
size_t gFifoRd = 0, gFifoWr = 0;            /* sample counters */
double gFrac = 0;                           /* resampling position between gFifoRd and +1 */
uint32_t gFifoRate = kRate;
int gAhead = kAheadMin, gCalm = 0, gInFlight = 0;
bool gPrimed = false;
int gTrace = -1;
uint64_t gStatBlocks = 0, gStatUnder = 0, gStatFrames = 0;

/* AI interrupts owed to the game are posted one at a time: the next one only after the previous
   handler ran (aiChain), so it queues behind whatever that handler posted. On the console the AI
   DMA interrupt is one pending line, and ARQ completions arrive between two sound frames; when
   several AI interrupts sat in one delivery batch (catch-up after a long disc read), MusyX's
   sound frame queued ARAM uploads whose completions waited behind the next AI interrupt, its ARQ
   ring (16 entries, fn_802625F8) filled up and the handler spun forever. */
int gAiOwed = 0;
bool gAiPosted = false;
void aiChain(void* gen) {
    fe9_ai_interrupt(gen);
    bool again;
    {
        std::lock_guard<std::mutex> g(gAiMx);
        again = gAiOwed > 0;
        if (again) gAiOwed--;
        else gAiPosted = false;
    }
    if (again) fe9_audio_post(aiChain, (void*)(uintptr_t)fe9_ai_generation());
}
void aiOwe(int n, uint32_t gen) {
    bool first;
    {
        std::lock_guard<std::mutex> g(gAiMx);
        gAiOwed += n;
        first = !gAiPosted;
        if (first) gAiPosted = true, gAiOwed--;
    }
    if (first) fe9_audio_post(aiChain, (void*)(uintptr_t)gen);
}

void aiPull(float* out, int n, bool allowPost) {
    int post = 0;
    uint32_t gen = fe9_ai_generation();
    {
        std::lock_guard<std::mutex> g(gAiMx);
        if (!fe9_ai_running()) {
            gFifoRd = gFifoWr;
            return;
        }
        double step = (double)gFifoRate / kRate;
        int got = 0;
        /* (re)start: play only once two frames are buffered, so the first frames after boot or
           after a rate switch do not count as underruns (and do not grow `ahead`) */
        if (!gPrimed && (double)(gFifoWr - gFifoRd) < 2.0 * n * step) n = 0;
        for (; got < n; got++) {
            size_t have = gFifoWr - gFifoRd;
            if (have < 2 && !(step == 1.0 && have >= 1)) break;
            size_t k0 = gFifoRd % kAiCap, k1 = (gFifoRd + 1) % kAiCap;
            float f = (float)gFrac;
            float l = gFifo[2 * k0], r = gFifo[2 * k0 + 1];
            if (f != 0.0f) {
                l += (gFifo[2 * k1] - l) * f;
                r += (gFifo[2 * k1 + 1] - r) * f;
            }
            out[2 * got] += l / 32768.0f;
            out[2 * got + 1] += r / 32768.0f;
            gFrac += step;
            while (gFrac >= 1.0) {
                gFifoRd++;
                gFrac -= 1.0;
            }
        }
        if (got) gPrimed = true;
        if (got < n && gPrimed) {
            gAiUnderEvents++;
            gAiUnderFrames += n - got;
            gAhead = std::min(gAhead + 4, kAheadMax);
            gCalm = 0;
        } else if (++gCalm >= 1200 && gAhead > kAheadMin) {
            gAhead--;
            gCalm = 0;
        }
        if (gTrace < 0) gTrace = getenv("FE9_TRACE_AI") ? 1 : 0;
        if (gTrace) {
            gStatUnder += n - got;
            if (++gStatFrames % (kRate / kFrame) == 0) {
                fprintf(stderr, "fe9-ai: blocks %llu underrun %llu fifo %zu inflight %d ahead %d\n",
                        (unsigned long long)gStatBlocks, (unsigned long long)gStatUnder, gFifoWr - gFifoRd, gInFlight,
                        gAhead);
                gStatBlocks = gStatUnder = 0;
            }
        }
        size_t blk = std::max<size_t>(gFifoRate / 200, 1);   /* samples per 5 ms block */
        size_t queued = (gFifoWr - gFifoRd) / blk + (size_t)gInFlight;
        if (allowPost && queued < (size_t)gAhead) {
            post = gAhead - (int)queued;
            gInFlight += post;
        }
    }
    if (post) aiOwe(post, gen);
}

/* float (1.0 = 32768) -> s16, exact for samples that came from s16 */
int16_t toS16(float v) {
    long x = lrintf(v * 32768.0f);
    return (int16_t)(x > 32767 ? 32767 : x < -32768 ? -32768 : x);
}

void wavHeader(FILE* f, uint32_t bytes, int rate) {
    auto w32 = [&](uint32_t v) { fwrite(&v, 4, 1, f); };
    auto w16 = [&](uint16_t v) { fwrite(&v, 2, 1, f); };
    fseek(f, 0, SEEK_SET);
    fwrite("RIFF", 1, 4, f);
    w32(36 + bytes);
    fwrite("WAVEfmt ", 1, 8, f);
    w32(16);
    w16(1);
    w16(2);
    w32(rate);
    w32(rate * 4);
    w16(4);
    w16(16);
    fwrite("data", 1, 4, f);
    w32(bytes);
}

void produceFrame() {
    float buf[kFrame * 2] = {};
    aiPull(buf, kFrame, true);
    for (float& v : buf) {
        v *= gMaster;
        v = v > 1.0f ? 1.0f : (v < -1.0f ? -1.0f : v);
    }
    if (gWav) {
        int16_t pcm[kFrame * 2];
        for (int i = 0; i < kFrame * 2; i++) pcm[i] = toS16(buf[i]);
        fwrite(pcm, 2, kFrame * 2, gWav);
        gWavBytes += sizeof pcm;
        if ((gWavBytes & 0xFFFF) < sizeof pcm) {   /* keep the header valid every ~64 KB */
            long pos = ftell(gWav);
            wavHeader(gWav, gWavBytes, kRate);
            fseek(gWav, pos, SEEK_SET);
            fflush(gWav);
        }
    }
    size_t w = gWr.load(std::memory_order_relaxed);
    for (int i = 0; i < kFrame; i++) {
        size_t k = (w + i) % kRingFrames;
        gRing[2 * k] = buf[2 * i];
        gRing[2 * k + 1] = buf[2 * i + 1];
    }
    gWr.store(w + kFrame, std::memory_order_release);
}

#if defined(__APPLE__)
AudioComponentInstance gUnit = nullptr;

OSStatus render(void*, AudioUnitRenderActionFlags*, const AudioTimeStamp*, UInt32, UInt32 frames, AudioBufferList* io) {
    float* out = (float*)io->mBuffers[0].mData;
    size_t have = ringFill();
    size_t r = gRd.load(std::memory_order_relaxed);
    for (UInt32 i = 0; i < frames; i++) {
        if (i < have) {
            size_t k = (r + i) % kRingFrames;
            out[2 * i] = gRing[2 * k];
            out[2 * i + 1] = gRing[2 * k + 1];
        } else {
            out[2 * i] = out[2 * i + 1] = 0.0f;
        }
    }
    if (have < frames && gWr.load(std::memory_order_relaxed) > 0) gDevUnder++;
    gRd.store(r + std::min<size_t>(have, frames), std::memory_order_release);
    return noErr;
}

bool openDevice() {
    AudioComponentDescription d = {};
    d.componentType = kAudioUnitType_Output;
#if TARGET_OS_IPHONE
    d.componentSubType = kAudioUnitSubType_RemoteIO;
#else
    d.componentSubType = kAudioUnitSubType_DefaultOutput;
#endif
    d.componentManufacturer = kAudioUnitManufacturer_Apple;
    AudioComponent c = AudioComponentFindNext(nullptr, &d);
    if (!c || AudioComponentInstanceNew(c, &gUnit) != noErr) return false;
    AudioStreamBasicDescription f = {};
    f.mSampleRate = kRate;
    f.mFormatID = kAudioFormatLinearPCM;
    f.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    f.mChannelsPerFrame = 2;
    f.mFramesPerPacket = 1;
    f.mBitsPerChannel = 32;
    f.mBytesPerFrame = 8;
    f.mBytesPerPacket = 8;
    if (AudioUnitSetProperty(gUnit, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0, &f, sizeof f) != noErr)
        return false;
    AURenderCallbackStruct cb = {render, nullptr};
    if (AudioUnitSetProperty(gUnit, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0, &cb, sizeof cb) !=
        noErr)
        return false;
    if (AudioUnitInitialize(gUnit) != noErr) return false;
    if (AudioOutputUnitStart(gUnit) != noErr) return false;
    return true;
}
#elif defined(__linux__) || defined(_WIN32)
SDL_AudioStream* gStream = nullptr;
void SDLCALL sdlFeed(void*, SDL_AudioStream* st, int additional, int) {
    if (additional <= 0) return;
    uint32_t frames = (uint32_t)additional / 8;
    static thread_local std::vector<float> out;
    out.resize((size_t)frames * 2);
    size_t have = ringFill();
    size_t r = gRd.load(std::memory_order_relaxed);
    for (uint32_t i = 0; i < frames; i++) {
        if (i < have) {
            size_t k = (r + i) % kRingFrames;
            out[2 * i] = gRing[2 * k];
            out[2 * i + 1] = gRing[2 * k + 1];
        } else {
            out[2 * i] = out[2 * i + 1] = 0.0f;
        }
    }
    if (have < frames && gWr.load(std::memory_order_relaxed) > 0) gDevUnder++;
    gRd.store(r + std::min<size_t>(have, frames), std::memory_order_release);
    SDL_PutAudioStreamData(st, out.data(), (int)(frames * 8));
}
bool openDevice() {
    /* a small device buffer: the ring is kept 40 ms ahead, the default would add ~20-40 ms more */
    SDL_SetHint("SDL_AUDIO_DEVICE_SAMPLE_FRAMES", "512");
    if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        fprintf(stderr, "fe9-snd: SDL audio init failed: %s\n", SDL_GetError());
        return false;
    }
    SDL_AudioSpec spec = {SDL_AUDIO_F32, 2, (int)kRate};
    gStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, sdlFeed, nullptr);
    if (!gStream) {
        fprintf(stderr, "fe9-snd: no audio device: %s\n", SDL_GetError());
        return false;
    }
    SDL_ResumeAudioStreamDevice(gStream);
    const char* d = SDL_GetCurrentAudioDriver();
    fprintf(stderr, "fe9-snd: SDL audio driver %s\n", d ? d : "?");
    return true;
}
#else
bool openDevice() { return false; }
#endif

std::atomic<bool> gQuit{false};
void onExit() {
    gQuit.store(true);
    fprintf(stderr, "fe9-snd: summary: game underruns %llu (%llu frames silent), device underruns %llu\n",
            (unsigned long long)gAiUnderEvents, (unsigned long long)gAiUnderFrames,
            (unsigned long long)gDevUnder.load());
#if defined(__APPLE__)
    if (gUnit) AudioOutputUnitStop(gUnit);
#elif defined(__linux__) || defined(_WIN32)
    if (gStream) SDL_PauseAudioStreamDevice(gStream);
#endif
    std::this_thread::sleep_for(std::chrono::milliseconds(20));   /* let a running frame finish */
    if (gWav) {
        wavHeader(gWav, gWavBytes, kRate);
        fclose(gWav);
        gWav = nullptr;
    }
}

void outputThread() {
    using clk = std::chrono::steady_clock;
    const size_t target = kRate * 40 / 1000;   /* device: 40 ms ahead */
    auto t0 = clk::now();
    uint64_t produced = 0;
    while (!gQuit.load()) {
        if (gDevice) {
            while (ringFill() < target) produceFrame();
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        } else {   /* no device: real-time pace, the ring is drained here */
            uint64_t due =
                (uint64_t)std::chrono::duration_cast<std::chrono::microseconds>(clk::now() - t0).count() * kRate / 1000000;
            while (produced + kFrame <= due) {
                produceFrame();
                produced += kFrame;
                gRd.store(gWr.load());
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    }
}
}  // namespace

extern "C" {

void fe9_snd_ai_push(const uint8_t* block, uint32_t len, uint32_t rate, uint32_t gen) {
    std::lock_guard<std::mutex> g(gAiMx);
    if (gInFlight > 0) gInFlight--;
    if (gen != fe9_ai_generation() || !block || !len) return;
    if (rate != gFifoRate) {   /* rate switch (THP at 48 kHz): restart the FIFO */
        gFifoRate = rate;
        gFifoRd = gFifoWr;
        gFrac = 0;
        gPrimed = false;       /* re-buffer instead of counting the gap as an underrun */
    }
    uint32_t n = len / 4;
    if (gFifoWr - gFifoRd + n > kAiCap) return;
    for (uint32_t i = 0; i < n; i++) {
        /* AI order: right, left per frame (CMD_OUTPUT; THP the same) */
        size_t k = (gFifoWr + i) % kAiCap;
        gFifo[2 * k + 1] = (int16_t)fe9_audio_rd16(block + 4 * i);
        gFifo[2 * k] = (int16_t)fe9_audio_rd16(block + 4 * i + 2);
    }
    gFifoWr += n;
    gStatBlocks++;
}

void fe9_snd_ai_reset(void) {
    std::lock_guard<std::mutex> g(gAiMx);
    gFifoRd = gFifoWr;
    gFrac = 0;
    gInFlight = 0;
    gPrimed = false;
}

void fe9_snd_output_start(void) {
    if (gStarted.exchange(true)) return;
    std::string mode = getenv("FE9_AUDIO") ? getenv("FE9_AUDIO") : "coreaudio";
    if (mode == "off") {
        fprintf(stderr, "fe9-snd: output off (FE9_AUDIO=off): no AI interrupts\n");
        return;
    }
    if (const char* v = getenv("FE9_AUDIO_VOLUME")) gMaster = (float)atof(v);
    if (mode.compare(0, 4, "wav:") == 0) {
        gWav = fopen(mode.c_str() + 4, "wb");
        if (gWav)
            wavHeader(gWav, 0, kRate);
        else
            fprintf(stderr, "fe9-snd: cannot write %s\n", mode.c_str() + 4);
    } else if (mode != "null") {
        if (mode != "coreaudio") fprintf(stderr, "fe9-snd: unknown FE9_AUDIO=%s, using coreaudio\n", mode.c_str());
        gDevice = openDevice();
        /* FE9_AUDIO_TAP=<path>: also write what goes to the device to a WAV (checks without a
           microphone; device underruns are counted separately, see the exit summary) */
        if (const char* tap = getenv("FE9_AUDIO_TAP")) {
            gWav = fopen(tap, "wb");
            if (gWav) wavHeader(gWav, 0, kRate);
        }
    }
    atexit(onExit);
    fprintf(stderr, "fe9-snd: output %s\n",
            gDevice ? "CoreAudio 32 kHz" : gWav ? ("WAV " + mode.substr(4)).c_str() : "null (real-time pace)");
    std::thread(outputThread).detach();
}

/* quit paths that skip atexit (_exit): stop the device and finish the WAV */
void fe9_snd_output_stop(void) {
    static std::atomic<bool> done{false};
    if (gStarted.load() && !done.exchange(true)) onExit();
}

int fe9_snd_render(int16_t* out, int frames, void (*wait_idle)(void)) {
    int done = 0;
    while (done < frames) {
        int n = std::min(kFrame, frames - done);
        if (fe9_ai_running()) {
            {
                std::lock_guard<std::mutex> g(gAiMx);
                gInFlight++;
            }
            fe9_audio_post(fe9_ai_interrupt, (void*)(uintptr_t)fe9_ai_generation());
            if (wait_idle) wait_idle();
        }
        float buf[kFrame * 2] = {};
        aiPull(buf, n, false);
        for (int i = 0; i < 2 * n; i++) out[2 * done + i] = toS16(buf[i]);
        done += n;
    }
    return done;
}

int fe9_snd_wav_write(const char* path, const int16_t* lr, int frames, int rate) {
    FILE* f = fopen(path, "wb");
    if (!f) return 0;
    wavHeader(f, (uint32_t)frames * 4, rate);
    fwrite(lr, 4, (size_t)frames, f);
    fclose(f);
    return 1;
}
}
