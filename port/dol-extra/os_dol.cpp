/* os_dol.cpp: GameCube OS for fe9_host (P3, docs/port/P3_BOOT.md 5): threads, scheduler,
 * interrupts, time, alarms, message queues, mutexes, conditions, semaphores, OSAlloc heaps;
 * VI timing, cache/locked-cache, reset, font and SI/EXI probes with plausible values.
 * Taken over from the RD port (fe10-decomp port-plan: port/rvl-extra/os_rvl.cpp) with the
 * GameCube constants (timebase = bus clock / 4 = 40.5 MHz) and without RD's fast-forward /
 * turbo / Aurora parts.
 *
 * Thread model (PORT_PLAN 4.6): every OS thread is a host thread, but only one of them runs
 * game code at a time: the one that owns the "CPU" (gCpu, a host mutex, plus gCur). The
 * scheduler is the GameCube's: the highest-priority ready thread runs (lower number = higher
 * priority), equal priorities do not preempt each other, a thread runs until it blocks or a
 * higher-priority thread becomes ready. Switching = handing gCur to another thread and
 * waiting on one's own condition variable.
 *
 * Interrupts: a host timer thread keeps the alarm list (OSSetAlarm, OSSleepTicks, the VI
 * retrace interrupt at 59.94 Hz). Due handlers run on the CPU at the next poll point of the
 * running thread (any call into this layer) while interrupts are enabled, or on the timer
 * thread when every thread is blocked. A game thread that spins without calling into the OS
 * is preempted with SIGUSR2 (handler polls only when the interrupted pc is game code).
 *
 * GameCube objects (OSThread 0x318, OSMutex 0x18, OSMessageQueue 0x20, OSAlarm 0x28, ...)
 * live in game memory with their GameCube size; the host keeps its state in side tables
 * keyed by the (rebased) object address, and mirrors the OSThread fields game code may read
 * (state 0x2C8, suspend 0x2CC, priority 0x2D0/0x2D4, native byte order).
 */
#include <pthread.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <unistd.h>
#include <dlfcn.h>
#include <errno.h>
#include <signal.h>
#include <atomic>
#include <deque>
#include <unordered_map>
#include <vector>
#if defined(__APPLE__)
#include <mach-o/getsect.h>
#include <mach-o/dyld.h>
#elif defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <timeapi.h>
#include <stddef.h>
#else
#include <ucontext.h>
#endif

#include "fe9/host.h"
#include "fe9/mods.h"

/* this layer's code lives in its own section (preemption only interrupts game code) */
#if defined(__APPLE__)
#pragma clang section text="__TEXT,__fe9os"
#elif defined(_WIN32)
#pragma clang section text=".fe9os"
#else
/* a C-identifier section name: the linker defines __start_fe9os / __stop_fe9os */
#pragma clang section text="fe9os"
#endif

#if defined(_WIN32) && defined(__x86_64__)
/* Windows (docs/port/WINDOWS.md, from the RD Windows port's os_rvl.cpp): a host thread cannot
   be created on a given stack, but game code keeps addresses of locals in 32-bit slots, so
   every OS thread runs on a window stack: the thread switches to it (and the TEB's stack
   bounds with it) in fe9_win64_run_on_stack and back in fe9_win64_exit_stack. Preemption
   suspends the running thread and points it at fe9_win64_preempt_trampoline, which saves the
   volatile registers and polls. The game code is compiled with -mavx: the whole ymm registers
   are saved, also ymm6-ymm15, whose upper halves a called function need not keep (a copy loop
   interrupted between load and store lost 16 of 32 bytes). */
struct Win64StackCtx {
    void* stackLow;       /* +0x00 */
    void* stackHigh;      /* +0x08 */
    void (*body)(void*);  /* +0x10 */
    void* arg;            /* +0x18 */
    uint64_t savedRsp;    /* +0x20 */
    uint64_t savedBase;   /* +0x28 */
    uint64_t savedLimit;  /* +0x30 */
};
static_assert(offsetof(Win64StackCtx, savedLimit) == 0x30, "Win64StackCtx layout");
extern "C" {
void fe9_win64_run_on_stack(Win64StackCtx* c);
[[noreturn]] void fe9_win64_exit_stack(Win64StackCtx* c);
void fe9_win64_preempt_trampoline(void);
void fe9_win64_preempt_poll(void);
}
__asm__(
    ".section .fe9os,\"xr\"\n"
    ".globl fe9_win64_run_on_stack\n"
    "fe9_win64_run_on_stack:\n"
    "    pushq %rbp\n"
    "    pushq %rbx\n"
    "    pushq %rsi\n"
    "    pushq %rdi\n"
    "    pushq %r12\n"
    "    pushq %r13\n"
    "    pushq %r14\n"
    "    pushq %r15\n"
    "    subq  $8, %rsp\n"
    "    movq  %rsp, 0x20(%rcx)\n"
    "    movq  %gs:0x08, %rax\n"
    "    movq  %rax, 0x28(%rcx)\n"
    "    movq  %gs:0x10, %rax\n"
    "    movq  %rax, 0x30(%rcx)\n"
    "    movq  %rcx, %r12\n"
    "    movq  0x00(%r12), %rdx\n"
    "    movq  0x08(%r12), %rax\n"
    "    andq  $-16, %rax\n"
    "    movq  %rax, %gs:0x08\n"
    "    movq  %rdx, %gs:0x10\n"
    "    subq  $64, %rax\n"
    "    movq  %rax, %rsp\n"
    "    movq  0x18(%r12), %rcx\n"
    "    movq  0x10(%r12), %rax\n"
    "    callq *%rax\n"
    "    movq  %r12, %rcx\n"
    ".globl fe9_win64_exit_stack\n"
    "fe9_win64_exit_stack:\n"
    "    movq  0x20(%rcx), %rsp\n"
    "    movq  0x28(%rcx), %rax\n"
    "    movq  %rax, %gs:0x08\n"
    "    movq  0x30(%rcx), %rax\n"
    "    movq  %rax, %gs:0x10\n"
    "    addq  $8, %rsp\n"
    "    popq  %r15\n"
    "    popq  %r14\n"
    "    popq  %r13\n"
    "    popq  %r12\n"
    "    popq  %rdi\n"
    "    popq  %rsi\n"
    "    popq  %rbx\n"
    "    popq  %rbp\n"
    "    retq\n"
    ".globl fe9_win64_preempt_trampoline\n"
    "fe9_win64_preempt_trampoline:\n"
    "    pushfq\n"
    "    pushq %rax\n"
    "    pushq %rcx\n"
    "    pushq %rdx\n"
    "    pushq %r8\n"
    "    pushq %r9\n"
    "    pushq %r10\n"
    "    pushq %r11\n"
    "    pushq %rbp\n"
    "    movq  %rsp, %rbp\n"
    "    andq  $-16, %rsp\n"
    "    subq  $544, %rsp\n"
    "    vmovups %ymm0, 32(%rsp)\n"
    "    vmovups %ymm1, 64(%rsp)\n"
    "    vmovups %ymm2, 96(%rsp)\n"
    "    vmovups %ymm3, 128(%rsp)\n"
    "    vmovups %ymm4, 160(%rsp)\n"
    "    vmovups %ymm5, 192(%rsp)\n"
    "    vmovups %ymm6, 224(%rsp)\n"
    "    vmovups %ymm7, 256(%rsp)\n"
    "    vmovups %ymm8, 288(%rsp)\n"
    "    vmovups %ymm9, 320(%rsp)\n"
    "    vmovups %ymm10, 352(%rsp)\n"
    "    vmovups %ymm11, 384(%rsp)\n"
    "    vmovups %ymm12, 416(%rsp)\n"
    "    vmovups %ymm13, 448(%rsp)\n"
    "    vmovups %ymm14, 480(%rsp)\n"
    "    vmovups %ymm15, 512(%rsp)\n"
    "    callq fe9_win64_preempt_poll\n"
    "    vmovups 32(%rsp), %ymm0\n"
    "    vmovups 64(%rsp), %ymm1\n"
    "    vmovups 96(%rsp), %ymm2\n"
    "    vmovups 128(%rsp), %ymm3\n"
    "    vmovups 160(%rsp), %ymm4\n"
    "    vmovups 192(%rsp), %ymm5\n"
    "    vmovups 224(%rsp), %ymm6\n"
    "    vmovups 256(%rsp), %ymm7\n"
    "    vmovups 288(%rsp), %ymm8\n"
    "    vmovups 320(%rsp), %ymm9\n"
    "    vmovups 352(%rsp), %ymm10\n"
    "    vmovups 384(%rsp), %ymm11\n"
    "    vmovups 416(%rsp), %ymm12\n"
    "    vmovups 448(%rsp), %ymm13\n"
    "    vmovups 480(%rsp), %ymm14\n"
    "    vmovups 512(%rsp), %ymm15\n"
    "    movq  %rbp, %rsp\n"
    "    popq  %rbp\n"
    "    popq  %r11\n"
    "    popq  %r10\n"
    "    popq  %r9\n"
    "    popq  %r8\n"
    "    popq  %rdx\n"
    "    popq  %rcx\n"
    "    popq  %rax\n"
    "    popfq\n"
    "    retq\n"
    ".text\n"
);
#endif

std::atomic<unsigned> gYieldSeq;   /* yields and blocking waits of game threads (dvd_dol.cpp) */
namespace {

/* ---------------- time ---------------- */
const uint64_t kTimerHz = 162000000 / 4;   /* OS_TIMER_CLOCK: bus clock / 4 = 40.5 MHz */
uint64_t sTimeBase;                          /* OSTime at host start (ticks since 2000-01-01) */
uint64_t sMono0;
uint64_t monoNs() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}
/* FE9_SPEED=N (testing): the console clock runs N times faster than the host clock */
uint64_t speed() {
    static uint64_t s = [] { const char* e = getenv("FE9_SPEED"); int v = e ? atoi(e) : 1; return (uint64_t)(v > 0 ? v : 1); }();
    return s;
}
/* Turbo and scene tempo (mods, input.cpp / gameplay.cpp via fe9_os_set_turbo): the console
   clock can run faster than the host clock at run time. The clock is piecewise linear: since
   host time sMono0 + seg.mono it runs seg.rate / 1000 times faster, starting from tick seg.tick.
   A change starts a new segment, so OSGetTime stays monotonic. Seqlock: readers retry while a
   writer is busy. (FE10 port: os_rvl.cpp.) */
struct ClockSeg { uint64_t mono, tick, rate; };
ClockSeg gSeg{0, 0, 1000};
std::atomic<uint32_t> gSegSeq{0};
ClockSeg clockSeg() {
    for (;;) {
        uint32_t a = gSegSeq.load(std::memory_order_acquire);
        if (a & 1) continue;
        ClockSeg s = gSeg;
        std::atomic_thread_fence(std::memory_order_acquire);
        if (gSegSeq.load(std::memory_order_relaxed) == a) return s;
    }
}
uint64_t ticksAt(const ClockSeg& s, uint64_t mono) {
    uint64_t dt = mono - sMono0 - s.mono;
    return sTimeBase + s.tick + (uint64_t)((unsigned __int128)dt * speed() * s.rate * kTimerHz / 1000000000000ull);
}
uint64_t ticksNow() { return ticksAt(clockSeg(), monoNs()); }
uint64_t ticksToNs(int64_t t) {
    return t <= 0 ? 0 : (uint64_t)((unsigned __int128)t * 1000000000000ull / kTimerHz / speed() / clockSeg().rate);
}

/* ---------------- threads ---------------- */
enum { ST_READY = 1, ST_RUNNING = 2, ST_WAITING = 4, ST_MORIBUND = 8 };

struct HQueue;
struct HThread {
    void* wii;                 /* OSThread* */
    int prio, basePrio;
    int state;
    int suspend;
    uint64_t seq;              /* FIFO order among equal priorities */
    pthread_cond_t cv;
#ifdef _WIN32
    HANDLE host;               /* SuspendThread / GetThreadContext for preemption */
    Win64StackCtx winCtx{};
#else
    pthread_t host;
#endif
    bool started;
    void* (*fn)(void*);
    void* arg;
    void* val;
    bool detached;
    bool exited = false;
    bool recycled = false;
    HQueue* waitq;
    void* stack;
    size_t stackSize;
    const char* name;
    bool intr = true;          /* saved interrupt-enable state (MSR[EE] of the context) */
};
struct HQueue { std::vector<HThread*> t; };

pthread_mutex_t gCpu = PTHREAD_MUTEX_INITIALIZER;
HThread* gCur;                         /* owner of the CPU (NULL: idle) */
std::vector<HThread*> gThreads;
std::unordered_map<uintptr_t, HThread*> gByWii;
uint64_t gSeq;
int gSchedDisabled;
bool gIntrEnabled = true;
bool gInIrq;
std::atomic<int> gPending;
thread_local HThread* tSelf;
pthread_cond_t gIdleCv = PTHREAD_COND_INITIALIZER;

template <class T> T& side(std::unordered_map<uintptr_t, T*>& m, const void* key) {
    T*& p = m[(uintptr_t)fe9_wptr(key)];
    if (!p) p = new T();
    return *p;
}

void mirror(HThread* t) {
    if (!t->wii) return;
    uint8_t* w = (uint8_t*)t->wii;
    uint16_t st = (uint16_t)(t->state == ST_RUNNING ? 2 : t->state);
    memcpy(w + 0x2C8, &st, 2);
    int32_t v = t->suspend;
    memcpy(w + 0x2CC, &v, 4);
    v = t->prio;
    memcpy(w + 0x2D0, &v, 4);
    v = t->basePrio;
    memcpy(w + 0x2D4, &v, 4);
}

HThread* pickReady() {
    HThread* best = NULL;
    for (HThread* t : gThreads)
        if (t->state == ST_READY && t->suspend <= 0 &&
            (!best || t->prio < best->prio || (t->prio == best->prio && t->seq < best->seq)))
            best = t;
    return best;
}

void makeReady(HThread* t) {
    t->state = ST_READY;
    t->seq = ++gSeq;
    mirror(t);
}

#ifdef _WIN32
DWORD WINAPI winThreadEntry(LPVOID p);
#else
void* threadMain(void* p);
#endif
void exitThread(void* val);
std::unordered_map<uintptr_t, HQueue*> gJoin;   /* OSThread* -> OSJoinThread waiters */
pthread_cond_t gTimerCv = PTHREAD_COND_INITIALIZER;

/* give the CPU to n (may be NULL: idle). Called with gCpu held. */
void handTo(HThread* n) {
    HThread* old = gCur;
    if (old) old->intr = gIntrEnabled;
    if (old && old->state == ST_RUNNING) makeReady(old);
    gCur = n;
    if (!n) {
        pthread_cond_signal(&gIdleCv);
        return;
    }
    n->state = ST_RUNNING;
    mirror(n);
    if (!n->started) {
        n->started = true;
#ifdef _WIN32
        n->host = CreateThread(NULL, 0, winThreadEntry, n, 0, NULL);
        if (!n->host) { fprintf(stderr, "fe9: CreateThread failed (%lu)\n", (unsigned long)GetLastError()); abort(); }
#else
        pthread_attr_t at;
        pthread_attr_init(&at);
        pthread_attr_setstack(&at, n->stack, n->stackSize);
        if (pthread_create(&n->host, &at, threadMain, n)) { perror("pthread_create"); abort(); }
        pthread_attr_destroy(&at);
#endif
    } else {
        pthread_cond_signal(&n->cv);
    }
}

/* wait until this thread owns the CPU again. Called with gCpu held. */
void waitCpu(HThread* self) {
    while (gCur != self) pthread_cond_wait(&self->cv, &gCpu);
    gIntrEnabled = self->intr;
    self->state = ST_RUNNING;
    mirror(self);
}

/* reschedule point of the running thread (gCpu held, self == the caller) */
void resched() {
    HThread* self = tSelf;
    if (gInIrq || !self) return;
    if (gSchedDisabled > 0 && self->state == ST_RUNNING) return;
    HThread* n = pickReady();
    if (self->state == ST_RUNNING) {
        if (!n || n->prio >= self->prio) return;
    }
    if (n == self) {
        self->state = ST_RUNNING;
        gCur = self;
        return;
    }
    handTo(n);
    waitCpu(self);
}

unsigned gYieldIdle;   /* OSYieldThread calls since the last interrupt delivery / wakeup */
void sleepOn(HQueue& q) {
    HThread* self = tSelf;
    gYieldSeq++;
    self->state = ST_WAITING;
    self->waitq = &q;
    q.t.push_back(self);
    mirror(self);
    resched();
}
void wakeAll(HQueue& q) {
    std::vector<HThread*> v;
    v.swap(q.t);
    for (HThread* t : v) {
        t->waitq = NULL;
        if (t->state == ST_WAITING) makeReady(t);
    }
    if (!v.empty()) {
        gYieldIdle = 0;
        resched();
    }
}

/* ---------------- alarms / interrupts ---------------- */
typedef void (*AlarmHandler)(void* alarm, void* context);
struct HAlarm {
    AlarmHandler handler;
    uint64_t fire;
    uint64_t period;
    bool armed;
    uint32_t userData;
};
pthread_mutex_t gTimerMx = PTHREAD_MUTEX_INITIALIZER;
std::unordered_map<uintptr_t, HAlarm*> gAlarms;   /* OSAlarm* -> state (guarded by gTimerMx) */
uint8_t* gDummyContext;                          /* OSContext (0x2C8) passed to handlers */

void deliver();
std::atomic<unsigned> gPollSeq;
void poll() {
    gPollSeq++;
    /* inside an interrupt handler only when the handler enabled interrupts again: nested
       interrupts as on the console. MusyX's AI DMA callback (fn_802632DC) calls
       OSEnableInterrupts and runs the synth frame, which posts ARAM DMAs and waits in
       fn_802625F8 for free ring slots: the slots come back in the ARQ callbacks, which must be
       delivered while the handler runs (under load the ring filled and the game stopped, with
       the retraces). resched() itself still does nothing inside a handler. */
    if (gPending.load() && gIntrEnabled) {
        deliver();
        resched();
    }
}

pthread_mutex_t gPostMx = PTHREAD_MUTEX_INITIALIZER;
std::vector<std::pair<void (*)(void*), void*>> gPosted;

void deliver() {
    gPending = 0;
    gYieldIdle = 0;
    std::vector<std::pair<void (*)(void*), void*>> posted;
    pthread_mutex_lock(&gPostMx);
    posted.swap(gPosted);
    pthread_mutex_unlock(&gPostMx);
    uint64_t now = ticksNow();
    std::vector<std::pair<void*, AlarmHandler>> due;
    pthread_mutex_lock(&gTimerMx);
    for (auto& kv : gAlarms) {
        HAlarm* a = kv.second;
        if (a->armed && a->fire <= now) {
            due.push_back({(void*)kv.first, a->handler});
            if (a->period) {
                while (a->fire <= now) a->fire += a->period;
            } else {
                a->armed = false;
            }
        }
    }
    pthread_mutex_unlock(&gTimerMx);
    bool en = gIntrEnabled, inIrq = gInIrq;
    gInIrq = true;
    gIntrEnabled = false;
    for (auto& p : posted) p.first(p.second);
    for (auto& d : due)
        if (d.second) d.second(d.first, gDummyContext);
    gInIrq = inIrq;   /* a nested delivery returns to the outer handler */
    gIntrEnabled = en;
}

/* Preemption (RD P3 round 2): when interrupts are pending and the running thread has not
   polled for 2 ms, the timer thread sends it SIGUSR2; the handler polls if the thread was
   interrupted in game code (main image __text, game objects or generated stubs, outside this
   layer's section). FE9_NO_PREEMPT=1 disables it. */
uintptr_t sOsLo, sOsHi, sImgLo, sImgHi, sGameLo, sGameHi, sStubLo, sStubHi;
std::atomic<uintptr_t> gDeclinedPc;
std::atomic<bool> gWantPoll;   /* the timer asked the running thread to poll (preemptIfSpinning) */
#ifdef _WIN32
/* Windows: suspend the running thread; if it is in game code on its window stack, push its pc
   and point it at the trampoline, which polls (fe9_win64_preempt_poll) and returns there */
void pokeThread(HThread* c) {
    if (!c || !c->started || c->exited || !c->host) return;
    if (SuspendThread(c->host) == (DWORD)-1) return;
    CONTEXT ctx;
    memset(&ctx, 0, sizeof ctx);
    ctx.ContextFlags = CONTEXT_CONTROL;
    if (GetThreadContext(c->host, &ctx)) {
        uintptr_t pc = (uintptr_t)ctx.Rip, sp = (uintptr_t)ctx.Rsp;
        gDeclinedPc = pc;
        bool game = pc >= sImgLo && pc < sImgHi && !(pc >= sOsLo && pc < sOsHi) &&
                    (!sGameLo || (pc >= sGameLo && pc < sGameHi) || (pc >= sStubLo && pc < sStubHi));
        if (game && gCur == c && !gInIrq && gIntrEnabled && sp >= (uintptr_t)c->stack + 4096 &&
            sp <= (uintptr_t)c->stack + c->stackSize) {
            gDeclinedPc = 0;
            ctx.Rsp -= 8;
            *(uint64_t*)(uintptr_t)ctx.Rsp = ctx.Rip;
            ctx.Rip = (DWORD64)(uintptr_t)&fe9_win64_preempt_trampoline;
            SetThreadContext(c->host, &ctx);
        }
    }
    ResumeThread(c->host);
}
#else
void preemptHandler(int, siginfo_t*, void* uc) {
    HThread* self = tSelf;
    if (!self || gCur != self || gInIrq || !gIntrEnabled) return;
#if defined(__aarch64__) && defined(__APPLE__)
    uintptr_t pc = (uintptr_t)((ucontext_t*)uc)->uc_mcontext->__ss.__pc;
    gDeclinedPc = pc;
    if (pc < sImgLo || pc >= sImgHi || (pc >= sOsLo && pc < sOsHi)) return;
    if (sGameLo && (pc < sGameLo || pc >= sGameHi) && (pc < sStubLo || pc >= sStubHi)) return;
    gDeclinedPc = 0;
#elif defined(__linux__) && defined(__x86_64__)
    /* Linux x86-64 (docs/port/LINUX.md): the interrupted rip from the signal's ucontext */
    uintptr_t pc = (uintptr_t)((ucontext_t*)uc)->uc_mcontext.gregs[REG_RIP];
    gDeclinedPc = pc;
    if (pc < sImgLo || pc >= sImgHi || (pc >= sOsLo && pc < sOsHi)) return;
    if (sGameLo && (pc < sGameLo || pc >= sGameHi) && (pc < sStubLo || pc >= sStubHi)) return;
    /* and only on its own window stack (not on a signal or library stack) */
    uintptr_t sp = (uintptr_t)((ucontext_t*)uc)->uc_mcontext.gregs[REG_RSP];
    if (sp < (uintptr_t)self->stack + 4096 || sp > (uintptr_t)self->stack + self->stackSize) return;
    gDeclinedPc = 0;
#else
    (void)uc;
    return;
#endif
    int e = errno;
    gWantPoll = false;
    poll();
    errno = e;
}
#endif
#ifdef __linux__
} /* namespace */
extern "C" char __start_fe9os[] __attribute__((weak)), __stop_fe9os[] __attribute__((weak));
extern "C" char __executable_start[], etext[];
namespace {
#endif
void initPreempt() {
#if defined(_WIN32)
    {   /* .fe9os (this layer) and the code sections of the executable */
        const uint8_t* base = (const uint8_t*)GetModuleHandleW(NULL);
        const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
        const IMAGE_SECTION_HEADER* sec = IMAGE_FIRST_SECTION(nt);
        sImgLo = ~(uintptr_t)0;
        for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++) {
            uintptr_t s = (uintptr_t)base + sec[i].VirtualAddress;
            uintptr_t sz = sec[i].Misc.VirtualSize ? sec[i].Misc.VirtualSize : sec[i].SizeOfRawData;
            if (!memcmp(sec[i].Name, ".fe9os\0", 7)) sOsLo = s, sOsHi = s + sz;
            if (sec[i].Characteristics & IMAGE_SCN_MEM_EXECUTE) {
                if (s < sImgLo) sImgLo = s;
                if (s + sz > sImgHi) sImgHi = s + sz;
            }
        }
        if (!sOsLo) fprintf(stderr, "fe9: no .fe9os section: preemption may interrupt this layer\n");
    }
#elif defined(__linux__)
    sOsLo = (uintptr_t)__start_fe9os;
    sOsHi = (uintptr_t)__stop_fe9os;
    sImgLo = (uintptr_t)__executable_start;
    sImgHi = (uintptr_t)etext;
#else
    const struct mach_header_64* mh = (const struct mach_header_64*)_dyld_get_image_header(0);
    unsigned long n = 0;
    uint8_t* os = getsectiondata(mh, "__TEXT", "__fe9os", &n);
    sOsLo = (uintptr_t)os;
    sOsHi = sOsLo + n;
    unsigned long m = 0;
    uint8_t* tx = getsectiondata(mh, "__TEXT", "__text", &m);
    sImgLo = (uintptr_t)tx;
    sImgHi = sImgLo + m;
#endif
    void* sb = dlsym(RTLD_DEFAULT, "fe9_stubs_text_begin");
    void* se = dlsym(RTLD_DEFAULT, "fe9_stubs_text_end");
    if (sb && se && (uintptr_t)sb < (uintptr_t)se) {
        sStubLo = (uintptr_t)sb;
        sStubHi = (uintptr_t)se;
    }
    void* b = dlsym(RTLD_DEFAULT, "fe9_game_text_begin");
    void* e = dlsym(RTLD_DEFAULT, "fe9_game_text_end");
    if (b && e && (uintptr_t)b < (uintptr_t)e) {
        sGameLo = (uintptr_t)b;
        sGameHi = (uintptr_t)e;
    }
#ifndef _WIN32
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = preemptHandler;
    sa.sa_flags = SA_SIGINFO | SA_RESTART;
    sigaction(SIGUSR2, &sa, NULL);
#endif
}
void preemptIfSpinning() {
    static unsigned lastSeq;
    static uint64_t since;
    static const bool off = getenv("FE9_NO_PREEMPT") != nullptr;
    if (!gPending.load() || off) return;
    unsigned q = gPollSeq.load();
    uint64_t now = monoNs();
    if (q != lastSeq) { lastSeq = q; since = now; return; }
    /* the last signal found the thread outside game code (mostly inside the fault-rebase
       handler during loads): try again after 0.3 ms instead of 2 ms, so AI / ARQ interrupts
       still arrive while a load faults its way through new data (audio underruns at loads) */
    const uintptr_t declined = gDeclinedPc.load();
    if (now - since < (declined ? 300000ull : 2000000ull)) return;
    gDeclinedPc = 0;
    static const bool trace = getenv("FE9_TRACE_PREEMPT") != nullptr;
    if (trace && declined) {
        Dl_info di;
        if (dladdr((void*)declined, &di))
            fprintf(stderr, "fe9-preempt: no poll for %.1f ms, pc in %s\n", (now - since) / 1e6, di.dli_sname ? di.dli_sname : "?");
    }
    HThread* c = gCur;
    gWantPoll = true;
    /* not started yet (host 0) or gone: glibc's pthread_kill dereferences the handle */
#ifdef _WIN32
    pokeThread(c);
#else
    if (c && c->started && !c->exited && c->host) pthread_kill(c->host, SIGUSR2);
#endif
    since = now;
}

} // namespace (hook below is extern "C")
extern "C" void fe9_os_fault_poll(uintptr_t pc) {
    /* called by the fault-rebase handler (os_min.cpp) after it fixed a game-code access. Loads
       fault so often that the preemption signal mostly lands inside that handler and is
       declined; the AI / ARQ interrupts then waited for the whole load (audio underruns). When
       the timer asked for a poll, deliver here: the faulting instruction has not run yet, so
       this is an interrupt between two instructions as with the signal. SIGSEGV / SIGBUS are
       unblocked meanwhile so the handlers' own accesses can be rebased. */
    if (!gWantPoll.load(std::memory_order_relaxed)) return;
    HThread* self = tSelf;
    if (!self || gCur != self || gInIrq || !gIntrEnabled) return;
    /* game code only (as preemptHandler): never inside libc / the OS layer (locks) */
    if (pc < sImgLo || pc >= sImgHi || (pc >= sOsLo && pc < sOsHi)) return;
    if (sGameLo && (pc < sGameLo || pc >= sGameHi) && (pc < sStubLo || pc >= sStubHi)) return;
    gWantPoll = false;
    int e = errno;
#ifdef _WIN32
    poll();
    errno = e;
#else
    sigset_t un, old;
    sigemptyset(&un);
    sigaddset(&un, SIGSEGV);
    sigaddset(&un, SIGBUS);
    pthread_sigmask(SIG_UNBLOCK, &un, &old);
    poll();
    pthread_sigmask(SIG_SETMASK, &old, NULL);
    errno = e;
#endif
}
namespace {
void* timerMain(void*) {
    pthread_mutex_lock(&gTimerMx);
    for (;;) {
        uint64_t next = UINT64_MAX;
        for (auto& kv : gAlarms)
            if (kv.second->armed && kv.second->fire < next) next = kv.second->fire;
        uint64_t now = ticksNow();
        if (next > now && !gPending.load()) {
            uint64_t ns = next == UINT64_MAX ? 50000000ull : ticksToNs((int64_t)(next - now));
            if (ns > 50000000ull) ns = 50000000ull;
            struct timespec ts;
            clock_gettime(CLOCK_REALTIME, &ts);
            uint64_t t = (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec + ns;
            ts.tv_sec = (time_t)(t / 1000000000ull);
            ts.tv_nsec = (long)(t % 1000000000ull);
            pthread_cond_timedwait(&gTimerCv, &gTimerMx, &ts);
            continue;
        }
        gPending = 1;
        pthread_mutex_unlock(&gTimerMx);
        /* idle CPU: deliver here; otherwise the running thread polls */
        if (pthread_mutex_trylock(&gCpu) == 0) {
            if (!gCur) {
                deliver();
                HThread* n = pickReady();
                if (n) handTo(n);
            }
            pthread_mutex_unlock(&gCpu);
        }
        usleep(200);
        preemptIfSpinning();
        pthread_mutex_lock(&gTimerMx);
    }
    return NULL;
}

void setClockRate(uint64_t rate) {
    static pthread_mutex_t mx = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_lock(&mx);
    uint64_t mono = monoNs();
    ClockSeg old = clockSeg();
    if (old.rate != rate) {
        ClockSeg n{mono - sMono0, ticksAt(old, mono) - sTimeBase, rate};
        gSegSeq.fetch_add(1, std::memory_order_acq_rel);
        gSeg = n;
        gSegSeq.fetch_add(1, std::memory_order_release);
        pthread_mutex_lock(&gTimerMx);   /* the timer thread re-plans its wait */
        pthread_cond_signal(&gTimerCv);
        pthread_mutex_unlock(&gTimerMx);
    }
    pthread_mutex_unlock(&mx);
}

void setAlarm(void* alarm, uint64_t fire, uint64_t period, AlarmHandler h) {
    pthread_mutex_lock(&gTimerMx);
    HAlarm& a = side(gAlarms, alarm);
    a.handler = h;
    a.fire = fire;
    a.period = period;
    a.armed = true;
    pthread_cond_signal(&gTimerCv);
    pthread_mutex_unlock(&gTimerMx);
}

#ifdef _WIN32
void threadBodyWin64(void* p) {
    HThread* self = (HThread*)p;
    pthread_mutex_lock(&gCpu);
    waitCpu(self);
    void* r = self->fn(self->arg);
    exitThread(r);
}
DWORD WINAPI winThreadEntry(LPVOID p) {
    HThread* self = (HThread*)p;
    tSelf = self;
    self->winCtx.stackLow = self->stack;
    self->winCtx.stackHigh = (uint8_t*)self->stack + self->stackSize;
    self->winCtx.body = threadBodyWin64;
    self->winCtx.arg = self;
    fe9_win64_run_on_stack(&self->winCtx);
    return 0;
}
#else
void* threadMain(void* p) {
    HThread* self = (HThread*)p;
    tSelf = self;
    pthread_mutex_lock(&gCpu);
    waitCpu(self);
    void* r = self->fn(self->arg);
    exitThread(r);
    return NULL;
}
#endif

/* ---------------- VI ---------------- */
typedef void (*VIRetraceCallback)(uint32_t count);
VIRetraceCallback gPreCb, gPostCb;
uint32_t gRetraceCount;
HQueue gRetraceQ;
uint8_t gViAlarm[0x30];
void viInterrupt(void*, void*) {
    gRetraceCount++;
    if (gPreCb) gPreCb(gRetraceCount);
    if (gPostCb) gPostCb(gRetraceCount);
    wakeAll(gRetraceQ);
}

void exitThread(void* val) {
    HThread* self = tSelf;
    self->val = val;
    self->state = ST_MORIBUND;
    mirror(self);
    auto it = gJoin.find((uintptr_t)self->wii);
    if (it != gJoin.end()) {
        for (HThread* t : it->second->t)
            if (t->state == ST_WAITING) makeReady(t);
        it->second->t.clear();
    }
    self->exited = true;
    handTo(pickReady());
    pthread_mutex_unlock(&gCpu);
#ifdef _WIN32
    fe9_win64_exit_stack(&self->winCtx);   /* back to the host stack; the thread function returns */
#else
    pthread_exit(NULL);
#endif
}

} /* namespace */

#ifdef _WIN32
extern "C" void fe9_win64_preempt_poll(void) {
    HThread* self = tSelf;
    if (!self || gCur != self || gInIrq || !gIntrEnabled) return;
    DWORD err = GetLastError();
    int e = errno;
    gWantPoll = false;
    poll();
    errno = e;
    SetLastError(err);
}
#endif

extern "C" {

void fe9_irq_post(void (*fn)(void*), void* arg) {
    pthread_mutex_lock(&gPostMx);
    gPosted.push_back({fn, arg});
    pthread_mutex_unlock(&gPostMx);
    gPending = 1;
    pthread_mutex_lock(&gTimerMx);
    pthread_cond_signal(&gTimerCv);
    pthread_mutex_unlock(&gTimerMx);
}

/* diagnostics (host_main.cpp at the end of a timed run, FE9_DUMP_THREADS=1): every OS thread,
   and a backtrace of the thread that holds the CPU (SIGUSR1 to it) */
#include <execinfo.h>
#ifdef _WIN32
void fe9_os_dump(void) {   /* Windows: the thread list (no backtraces of other threads) */
    static const char* st[] = {"?", "ready", "running", "?", "waiting", "?", "?", "?", "moribund"};
    for (HThread* t : gThreads)
        fprintf(stderr, "fe9: thread %s wii %#lx prio %d %s%s fn %p\n", t->name ? t->name : "-",
                t->wii ? (unsigned long)((uintptr_t)t->wii - fe9_win) : 0ul, t->prio, st[t->state & 15],
                t->suspend > 0 ? " suspended" : "", (void*)t->fn);
    HThread* c = gCur;
    fprintf(stderr, "fe9: CPU owner %s, interrupts %s, in interrupt %d, pending %u, scheduler disabled %d\n",
            c ? (c->name ? c->name : "thread") : "none (idle)", gIntrEnabled ? "on" : "off", (int)gInIrq,
            (unsigned)gPending.load(), gSchedDisabled);
}
#else
static void btHandler(int) {
    void* bt[48];
    int n = backtrace(bt, 48);
    backtrace_symbols_fd(bt, n, 2);
}
void fe9_os_dump(void) {
    static const char* st[] = {"?", "ready", "running", "?", "waiting", "?", "?", "?", "moribund"};
    for (HThread* t : gThreads)
        fprintf(stderr, "fe9: thread %s wii %#lx prio %d %s%s fn %p\n", t->name ? t->name : "-",
                t->wii ? (unsigned long)((uintptr_t)t->wii - fe9_win) : 0ul, t->prio, st[t->state & 15],
                t->suspend > 0 ? " suspended" : "", (void*)t->fn);
    HThread* c = gCur;
    fprintf(stderr, "fe9: CPU owner %s, interrupts %s, in interrupt %d, pending %u, scheduler disabled %d\n",
            c ? (c->name ? c->name : "thread") : "none (idle)", gIntrEnabled ? "on" : "off", (int)gInIrq,
            (unsigned)gPending.load(), gSchedDisabled);
    signal(SIGUSR1, btHandler);
    for (HThread* t : gThreads)
        if (t->started && !t->exited && t->host && (t == c || getenv("FE9_DUMP_ALL"))) {
            fprintf(stderr, "fe9: -- backtrace of thread wii %#lx%s\n", t->wii ? (unsigned long)((uintptr_t)t->wii - fe9_win) : 0ul,
                    t == c ? " (CPU owner)" : "");
            pthread_kill(t->host, SIGUSR1);
            usleep(200000);
        }
}
#endif

/* FE9_AUDIO=off: no sound output and no MusyX sound groups (fn_800B34B0) */
int fe9_audio_off(void) {
    static int v = [] { const char* e = getenv("FE9_AUDIO"); return e && !strcmp(e, "off") ? 1 : 0; }();
    return v;
}

/* frame counter for the boot log (host_main.cpp) */
uint32_t fe9_retrace_count(void) { return gRetraceCount; }
/* Turbo (input.cpp) and scene tempo (gameplay.cpp): the game runs `factor` times faster than
   real time (1 = normal), on top of FE9_SPEED. Any thread. */
void fe9_os_set_turbo(float factor) {
    if (!(factor >= 0.25f)) factor = 1.f;
    if (factor > 8.f) factor = 8.f;
    setClockRate((uint64_t)(factor * 1000.f + 0.5f));
}
float fe9_os_turbo(void) { return clockSeg().rate / 1000.f; }

/* P4 graphics hooks (gx_aurora.cpp in the Aurora build; these weak defaults otherwise):
   window set-up before the game starts (host_main.cpp), event pump on the main thread, frame
   boundary at VIFlush */
__attribute__((weak)) int fe9_gfx_init(int, char**) { return 0; }
__attribute__((weak)) int fe9_gfx_active(void) { return 0; }
__attribute__((weak)) int fe9_gfx_pump(void) { return 1; }
__attribute__((weak)) void fe9_gfx_frame(void) {}
__attribute__((weak)) void fe9_gfx_mem_free(const void*, uint32_t) {}
__attribute__((weak)) void fe9_gfx_skin_write(const void*) {}
/* the setup pages before the game (setup.cpp); without the Aurora build there are none */
__attribute__((weak)) int fe9_setup_needed(int) { return 0; }
__attribute__((weak)) const char* fe9_setup_disc(void) { return nullptr; }
__attribute__((weak)) void fe9_setup_mods(void) {}
__attribute__((weak)) void fe9_gfx_setup_window(void) {}
__attribute__((weak)) void fe9_gfx_game_window(void) {}
__attribute__((weak)) void* fe9_gfx_hwnd(void) { return nullptr; }

/* modbuild.cpp: a mod build still running when the window is closed */
__attribute__((weak)) void fe9_modbuild_stop(void) {}
/* update.cpp */
__attribute__((weak)) void fe9_update_boot(void) {}
__attribute__((weak)) void fe9_update_clean_exit(void) {}

/* Runs `fn` as the default OS thread (priority 16, a window stack: stack addresses are
   32-bit representable) and waits forever. */
void fe9_os_run_main(int (*fn)(void)) {
#ifdef _WIN32
    timeBeginPeriod(1);   /* 1 ms sleeps and timed waits (the timer thread, VI at 59.94 Hz) */
#endif
    sMono0 = monoNs();
    struct timespec rt;   /* not time(): the game has a data object named `time` (0x80368760) */
    clock_gettime(CLOCK_REALTIME, &rt);
    /* the console's clock runs on local time */
    struct tm lt;
#ifdef _WIN32
    localtime_s(&lt, &rt.tv_sec);
    int64_t local = (int64_t)_mkgmtime(&lt);
#else
    localtime_r(&rt.tv_sec, &lt);
    int64_t local = (int64_t)rt.tv_sec + lt.tm_gmtoff;
#endif
    sTimeBase = ((uint64_t)local - 946684800ull) * kTimerHz;
    gDummyContext = (uint8_t*)fe9_alloc(0x2C8, 32);
    initPreempt();
    pthread_t tt;
    pthread_create(&tt, NULL, timerMain, NULL);
    HThread* t = new HThread();
    pthread_cond_init(&t->cv, NULL);
    t->wii = fe9_alloc(0x318, 32);
    t->prio = t->basePrio = 16;
    t->stackSize = 16u << 20;
    t->stack = fe9_alloc(t->stackSize, 16384);
    t->fn = [](void* f) -> void* { return (void*)(intptr_t)((int (*)(void))f)(); };
    t->arg = (void*)fn;
    t->name = "main";
    gThreads.push_back(t);
    gByWii[(uintptr_t)t->wii] = t;
    /* VI retrace interrupt, NTSC 59.94 Hz */
    setAlarm(gViAlarm, ticksNow() + kTimerHz / 60, kTimerHz * 1001 / 60000, viInterrupt);
    pthread_mutex_lock(&gCpu);
    handTo(t);
    if (fe9_gfx_active()) {
        /* P4: the process main thread owns the window: pump its events (gx_aurora.cpp) */
        pthread_mutex_unlock(&gCpu);
        for (;;) {
            if (!fe9_gfx_pump()) {
                fprintf(stderr, "fe9: window closed\n");
                fe9_modbuild_stop();
                fe9_update_clean_exit();
                fflush(NULL);
                _exit(0);
            }
            usleep(4000);
        }
    }
    for (;;) pthread_cond_wait(&gIdleCv, &gCpu);
}

/* ---------------- interrupts ---------------- */
int OSDisableInterrupts(void) {
    int old = gIntrEnabled;
    gIntrEnabled = false;
    return old;
}
int OSEnableInterrupts(void) {
    int old = gIntrEnabled;
    gIntrEnabled = true;
    poll();
    return old;
}
int OSRestoreInterrupts(int level) {
    int old = gIntrEnabled;
    gIntrEnabled = level != 0;
    if (gIntrEnabled) poll();
    return old;
}
/* MSL critical regions (critical_regions.gamecube.c): one CPU, nothing to do */
void __begin_critical_region(int) {}
void __end_critical_region(int) {}
void __kill_critical_regions(void) {}

/* ---------------- time ---------------- */
int64_t OSGetTime(void) {
    poll();
    return (int64_t)ticksNow();
}
uint32_t OSGetTick(void) {
    poll();
    return (uint32_t)ticksNow();
}
int64_t __OSGetSystemTime(void) { return (int64_t)ticksNow(); }

/* OSTicksToCalendarTime (OSTime.c): GameCube OSCalendarTime, 10 s32 fields */
struct OSCalendarTime_ { int32_t sec, min, hour, mday, mon, year, wday, yday, msec, usec; };
void OSTicksToCalendarTime(int64_t ticks, void* tdv) {
    OSCalendarTime_* td = (OSCalendarTime_*)fe9_wptr(tdv);
    int64_t secs = ticks / (int64_t)kTimerHz;
    int64_t rem = ticks % (int64_t)kTimerHz;
    if (rem < 0) { rem += kTimerHz; secs--; }
    time_t t = (time_t)(secs + 946684800ll);
    struct tm tmv;
#ifdef _WIN32
    gmtime_s(&tmv, &t);
#else
    gmtime_r(&t, &tmv);
#endif
    td->sec = tmv.tm_sec; td->min = tmv.tm_min; td->hour = tmv.tm_hour; td->mday = tmv.tm_mday;
    td->mon = tmv.tm_mon; td->year = tmv.tm_year + 1900; td->wday = tmv.tm_wday; td->yday = tmv.tm_yday;
    int64_t us = rem * 1000000 / (int64_t)kTimerHz;
    td->msec = (int32_t)(us / 1000);
    td->usec = (int32_t)(us % 1000);
}

/* ---------------- threads ---------------- */
void* OSGetCurrentThread(void) { return tSelf ? tSelf->wii : NULL; }

int OSCreateThread(void* thread, void* (*fn)(void*), void* arg, void* stackTop, uint32_t stackSize, int prio,
                   uint16_t attr) {
    if (prio < 0 || prio > 31) return 0;
    HThread* t = new HThread();
    pthread_cond_init(&t->cv, NULL);
    thread = fe9_wptr(thread);
    t->wii = thread;
    t->prio = t->basePrio = prio;
    t->state = ST_READY;
    t->suspend = 1;
    t->fn = fn;
    t->arg = arg;
    t->detached = attr & 1;
    /* host code needs more stack than the GameCube's 4-16 KB; a window stack keeps stack
       addresses 32-bit representable */
    t->stackSize = 4u << 20;
    t->stack = NULL;
    for (HThread* o : gThreads)
        if (o->exited && !o->recycled && o->started && o->stackSize == t->stackSize) {
#ifdef _WIN32
            WaitForSingleObject(o->host, INFINITE);
            CloseHandle(o->host);
#else
            pthread_join(o->host, NULL);
#endif
            o->recycled = true;
            t->stack = o->stack;
            break;
        }
    if (!t->stack) t->stack = fe9_alloc(t->stackSize, 16384);
    (void)stackTop;
    (void)stackSize;
    auto old = gByWii.find((uintptr_t)thread);
    if (old != gByWii.end()) old->second->wii = NULL;
    gByWii[(uintptr_t)thread] = t;
    gThreads.push_back(t);
    mirror(t);
    if (getenv("FE9_TRACE_THREADS"))
        fprintf(stderr, "fe9: OSCreateThread %p fn %p prio %d\n", thread, (void*)fn, prio);
    return 1;
}
static HThread* H(void* thread) {
    auto it = gByWii.find((uintptr_t)fe9_wptr(thread));
    return it == gByWii.end() ? NULL : it->second;
}
int32_t OSResumeThread(void* thread) {
    HThread* t = H(thread);
    if (!t) return 0;
    int32_t old = t->suspend--;
    if (t->suspend < 0) t->suspend = 0;
    if (old == 1 && t->state == ST_READY) t->seq = ++gSeq;
    mirror(t);
    if (old == 1) resched();
    return old;
}
int32_t OSSuspendThread(void* thread) {
    HThread* t = H(thread);
    if (!t) return 0;
    int32_t old = t->suspend++;
    mirror(t);
    if (old == 0 && t == tSelf) {
        t->state = ST_READY;
        t->seq = ++gSeq;
        handTo(pickReady());
        waitCpu(t);
    }
    return old;
}
int OSIsThreadSuspended(void* thread) { HThread* t = H(thread); return t && t->suspend > 0; }
int OSIsThreadTerminated(void* thread) { HThread* t = H(thread); return !t || t->state == ST_MORIBUND; }
int OSGetThreadPriority(void* thread) { HThread* t = H(thread); return t ? t->prio : 0; }
int OSSetThreadPriority(void* thread, int prio) {
    HThread* t = H(thread);
    if (!t || prio < 0 || prio > 31) return 0;
    t->prio = t->basePrio = prio;
    mirror(t);
    resched();
    return 1;
}
extern "C" unsigned fe9_os_yield_seq(void) { return gYieldSeq.load(); }
void OSYieldThread(void) {
    HThread* self = tSelf;
    gYieldSeq++;
    /* Two of the game's worker threads (fn_800B47F0, fn_800B50E4: prio 16 like the main thread)
       loop forever around OSYieldThread and yield to each other while the main thread waits for
       the retrace. On the console that only burns the idle CPU; here every yield is a pair of
       pthread hand-offs (most of the app's sys time). After 64 yields with no interrupt or
       wakeup in between, wait up to 250 us with the CPU lock released: interrupts are still
       delivered by the poll() below, the frame and the audio keep their timing.
       FE9_NO_YIELD_IDLE=1 turns it off. */
    static const bool noIdle = getenv("FE9_NO_YIELD_IDLE") != NULL;   /* A/B switch */
    if (++gYieldIdle > 64 && !gInIrq && !noIdle) {
        struct timespec ts;
        clock_gettime(CLOCK_REALTIME, &ts);
        ts.tv_nsec += 250000;
        if (ts.tv_nsec >= 1000000000) { ts.tv_sec++; ts.tv_nsec -= 1000000000; }
        static pthread_cond_t idleCv = PTHREAD_COND_INITIALIZER;
        pthread_cond_timedwait(&idleCv, &gCpu, &ts);
    }
    poll();
    HThread* n = pickReady();
    if (n && n->prio <= self->prio) {
        handTo(n);
        waitCpu(self);
    }
}
static std::unordered_map<uintptr_t, HQueue*> gQueues;   /* OSThreadQueue* -> waiters */
void OSInitThreadQueue(void* q) { side(gQueues, q).t.clear(); }
void OSSleepThread(void* q) { sleepOn(side(gQueues, q)); }
void OSWakeupThread(void* q) { wakeAll(side(gQueues, q)); }
int OSJoinThread(void* thread, void** val) {
    HThread* t = H(thread);
    if (!t) return 0;
    while (t->state != ST_MORIBUND) sleepOn(side(gJoin, thread));
    if (val) *(void**)fe9_wptr(val) = t->val;
    return 1;
}
void OSDetachThread(void* thread) { HThread* t = H(thread); if (t) t->detached = true; }
void OSExitThread(void* val) { exitThread(val); }
void OSCancelThread(void* thread) {
    HThread* t = H(thread);
    if (!t) return;
    if (t == tSelf) exitThread(NULL);
    if (t->waitq) {
        auto& v = t->waitq->t;
        for (size_t i = 0; i < v.size(); i++) if (v[i] == t) { v.erase(v.begin() + i); break; }
    }
    t->state = ST_MORIBUND;
    mirror(t);
    wakeAll(side(gJoin, thread));
}
int32_t OSDisableScheduler(void) { return gSchedDisabled++; }
int32_t OSEnableScheduler(void) { return gSchedDisabled--; }
void OSSleepTicks(int64_t ticks) {
    HThread* self = tSelf;
    uint8_t* alarm = new uint8_t[0x30];
    HQueue q;
    static std::unordered_map<uintptr_t, HQueue*> sSleepQ;
    int lvl = OSDisableInterrupts();
    sSleepQ[(uintptr_t)alarm] = &q;
    setAlarm(alarm, ticksNow() + (uint64_t)(ticks > 0 ? ticks : 0), 0, [](void* a, void*) {
        auto it = sSleepQ.find((uintptr_t)a);
        if (it != sSleepQ.end()) wakeAll(*it->second);
    });
    OSRestoreInterrupts(lvl);
    while (self->state != ST_MORIBUND) {
        sleepOn(q);
        pthread_mutex_lock(&gTimerMx);
        bool armed = gAlarms[(uintptr_t)alarm]->armed;
        pthread_mutex_unlock(&gTimerMx);
        if (!armed) break;
    }
    pthread_mutex_lock(&gTimerMx);
    delete gAlarms[(uintptr_t)alarm];
    gAlarms.erase((uintptr_t)alarm);
    pthread_mutex_unlock(&gTimerMx);
    lvl = OSDisableInterrupts();
    sSleepQ.erase((uintptr_t)alarm);
    OSRestoreInterrupts(lvl);
    delete[] alarm;
}
void* OSSetIdleFunction(void (*fn)(void*), void* param, void* stack, uint32_t size) {
    static uint8_t* sIdle;
    if (!fn) return NULL;
    if (!sIdle) sIdle = (uint8_t*)fe9_alloc(0x318, 32);
    OSCreateThread(sIdle, (void* (*)(void*))fn, param, stack, size, 31, 1);
    OSResumeThread(sIdle);
    return sIdle;
}
void* OSGetStackPointer(void) { return __builtin_frame_address(0); }

/* ---------------- mutex / cond / semaphore ---------------- */
struct HMutex { HThread* owner; int count; HQueue q; };
static std::unordered_map<uintptr_t, HMutex*> gMutex;
void OSInitMutex(void* m) {
    HMutex& x = side(gMutex, m);
    x.owner = NULL;
    x.count = 0;
}
void OSLockMutex(void* m) {
    poll();
    HMutex& x = side(gMutex, m);
    while (x.owner && x.owner != tSelf) sleepOn(x.q);
    x.owner = tSelf;
    x.count++;
}
int OSTryLockMutex(void* m) {
    HMutex& x = side(gMutex, m);
    if (x.owner && x.owner != tSelf) return 0;
    x.owner = tSelf;
    x.count++;
    return 1;
}
void OSUnlockMutex(void* m) {
    HMutex& x = side(gMutex, m);
    if (x.owner != tSelf) return;
    if (--x.count <= 0) {
        x.count = 0;
        x.owner = NULL;
        wakeAll(x.q);
    }
    poll();
}
static std::unordered_map<uintptr_t, HQueue*> gConds;
void OSInitCond(void* c) { side(gConds, c).t.clear(); }
void OSWaitCond(void* c, void* m) {
    HMutex& x = side(gMutex, m);
    int n = x.owner == tSelf ? x.count : 0;
    if (n) {
        x.count = 0;
        x.owner = NULL;
        wakeAll(x.q);
    }
    sleepOn(side(gConds, c));
    if (n) {
        while (x.owner && x.owner != tSelf) sleepOn(x.q);
        x.owner = tSelf;
        x.count = n;
    }
}
void OSSignalCond(void* c) { wakeAll(side(gConds, c)); }
struct HSema { int count; HQueue q; };
static std::unordered_map<uintptr_t, HSema*> gSema;
void OSInitSemaphore(void* s, int32_t count) { side(gSema, s).count = count; }
int32_t OSWaitSemaphore(void* s) {
    HSema& x = side(gSema, s);
    while (x.count <= 0) sleepOn(x.q);
    return x.count--;
}
int32_t OSTryWaitSemaphore(void* s) {
    HSema& x = side(gSema, s);
    int32_t c = x.count;
    if (c > 0) x.count--;
    return c;
}
int32_t OSSignalSemaphore(void* s) {
    HSema& x = side(gSema, s);
    int32_t c = x.count++;
    wakeAll(x.q);
    return c;
}
int32_t OSGetSemaphoreCount(void* s) { return side(gSema, s).count; }

/* ---------------- message queues ---------------- */
/* OSMessage is void* (8 bytes on the host). PoR game code does not call the message API
   (PORT_PLAN appendix A); only host layers would. */
struct HMsgQ { std::deque<void*> q; int cap; HQueue send, recv; };
static std::unordered_map<uintptr_t, HMsgQ*> gMsgQ;
void OSInitMessageQueue(void* mq, void* array, int32_t count) {
    (void)array;
    HMsgQ& x = side(gMsgQ, mq);
    x.q.clear();
    x.cap = count;
}
int OSSendMessage(void* mq, void* msg, int32_t flags) {
    poll();
    HMsgQ& x = side(gMsgQ, mq);
    while ((int)x.q.size() >= x.cap) {
        if (!(flags & 1)) return 0;
        sleepOn(x.send);
    }
    x.q.push_back(msg);
    wakeAll(x.recv);
    return 1;
}
int OSJamMessage(void* mq, void* msg, int32_t flags) {
    HMsgQ& x = side(gMsgQ, mq);
    while ((int)x.q.size() >= x.cap) {
        if (!(flags & 1)) return 0;
        sleepOn(x.send);
    }
    x.q.push_front(msg);
    wakeAll(x.recv);
    return 1;
}
int OSReceiveMessage(void* mq, void** msg, int32_t flags) {
    poll();
    HMsgQ& x = side(gMsgQ, mq);
    while (x.q.empty()) {
        if (!(flags & 1)) return 0;
        sleepOn(x.recv);
    }
    void* v = x.q.front();
    x.q.pop_front();
    if (msg) *(void**)fe9_wptr(msg) = v;
    wakeAll(x.send);
    return 1;
}

/* ---------------- alarms ---------------- */
void OSCreateAlarm(void* alarm) {
    pthread_mutex_lock(&gTimerMx);
    HAlarm& a = side(gAlarms, alarm);
    a.armed = false;
    a.handler = NULL;
    pthread_mutex_unlock(&gTimerMx);
}
void OSSetAlarm(void* alarm, int64_t tick, void (*h)(void*, void*)) {
    setAlarm(alarm, ticksNow() + (uint64_t)(tick > 0 ? tick : 0), 0, h);
}
void OSSetPeriodicAlarm(void* alarm, int64_t start, int64_t period, void (*h)(void*, void*)) {
    uint64_t now = ticksNow(), f = (uint64_t)start;
    if (period > 0)
        while (f <= now) f += (uint64_t)period;
    setAlarm(alarm, f, (uint64_t)period, h);
}
void OSCancelAlarm(void* alarm) {
    pthread_mutex_lock(&gTimerMx);
    auto it = gAlarms.find((uintptr_t)fe9_wptr(alarm));
    if (it != gAlarms.end()) it->second->armed = false;
    pthread_mutex_unlock(&gTimerMx);
}

/* ---------------- game printf family ----------------
   Game code passes 32-bit window addresses (`s32` / `u32` / ptr32 slots, m2c `*(s32 *)p`) as
   variadic %s arguments: on Apple arm64 such an argument takes an 8-byte stack slot whose upper
   half is undefined, and libc's printf took the slot as a host pointer. fe9_vformat walks the
   format, takes every conversion's argument with its own type and maps %s / %p arguments that
   are not host pointers (upper half not the window's, low half a GameCube / image-alias
   address) into the window. sprintf / vsprintf (the game's MSL names) and OSReport use it. */
static const char* fe9_fmt_str(uint64_t v) {
    uint32_t hi = (uint32_t)(v >> 32), lo = (uint32_t)v;
    if (hi == (uint32_t)(fe9_win >> 32) || v == 0) return (const char*)(uintptr_t)v;
    if ((lo >= 0x80000000u && lo < FE9_MEM1_HI) || (lo >= 0x00100000u && lo < 0x10000000u && hi != 1))
        return (const char*)(fe9_win + lo);
    return (const char*)(uintptr_t)v;
}
extern "C" int fe9_vformat(char* out, size_t cap, const char* fmt, va_list ap) {
    size_t n = 0;
    auto put = [&](const char* s, size_t len) {
        for (size_t i = 0; i < len; i++) { if (n + 1 < cap) out[n] = s[i]; n++; }
    };
    const char* f = fmt ? fmt : "";
    while (*f) {
        if (*f != '%') { put(f++, 1); continue; }
        const char* st = f++;
        if (*f == '%') { put(f++, 1); continue; }
        while (*f && strchr("-+ #0", *f)) f++;
        int star[2] = {0, 0}, ns = 0;
        if (*f == '*') { star[ns++] = va_arg(ap, int); f++; } else while (*f >= '0' && *f <= '9') f++;
        if (*f == '.') { f++; if (*f == '*') { star[ns++] = va_arg(ap, int); f++; } else while (*f >= '0' && *f <= '9') f++; }
        int lmod = 0;   /* 1 l, 2 ll, 3 h, 4 hh, 5 L, 6 z */
        while (*f && strchr("hlLqjzt", *f)) {
            if (*f == 'l') lmod = lmod == 1 ? 2 : 1; else if (*f == 'h') lmod = lmod == 3 ? 4 : 3;
            else if (*f == 'L') lmod = 5; else if (*f == 'q' || *f == 'j') lmod = 2; else lmod = 6;
            f++;
        }
        char conv = *f ? *f++ : 0;
        char spec[64];
        size_t sl = (size_t)(f - st) < sizeof(spec) - 1 ? (size_t)(f - st) : sizeof(spec) - 1;
        memcpy(spec, st, sl);
        spec[sl] = 0;
        char tmp[512];
        int w = 0;
        switch (conv) {
        case 'd': case 'i': case 'u': case 'x': case 'X': case 'o': case 'c':
            if (lmod == 2) { long long v = va_arg(ap, long long); w = ns == 2 ? snprintf(tmp, sizeof tmp, spec, star[0], star[1], v) : ns == 1 ? snprintf(tmp, sizeof tmp, spec, star[0], v) : snprintf(tmp, sizeof tmp, spec, v); }
            else if (lmod == 1 || lmod == 6) { long v = va_arg(ap, long); w = ns == 2 ? snprintf(tmp, sizeof tmp, spec, star[0], star[1], v) : ns == 1 ? snprintf(tmp, sizeof tmp, spec, star[0], v) : snprintf(tmp, sizeof tmp, spec, v); }
            else { int v = va_arg(ap, int); w = ns == 2 ? snprintf(tmp, sizeof tmp, spec, star[0], star[1], v) : ns == 1 ? snprintf(tmp, sizeof tmp, spec, star[0], v) : snprintf(tmp, sizeof tmp, spec, v); }
            break;
        case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': case 'a': case 'A':
            if (lmod == 5) { long double v = va_arg(ap, long double); w = ns == 2 ? snprintf(tmp, sizeof tmp, spec, star[0], star[1], v) : ns == 1 ? snprintf(tmp, sizeof tmp, spec, star[0], v) : snprintf(tmp, sizeof tmp, spec, v); }
            else { double v = va_arg(ap, double); w = ns == 2 ? snprintf(tmp, sizeof tmp, spec, star[0], star[1], v) : ns == 1 ? snprintf(tmp, sizeof tmp, spec, star[0], v) : snprintf(tmp, sizeof tmp, spec, v); }
            break;
        case 's': {
            const char* v = fe9_fmt_str(va_arg(ap, uint64_t));
            if (!v) v = "";   /* as MSL */
            w = ns == 2 ? snprintf(tmp, sizeof tmp, spec, star[0], star[1], v) : ns == 1 ? snprintf(tmp, sizeof tmp, spec, star[0], v) : snprintf(tmp, sizeof tmp, spec, v);
            break;
        }
        case 'p': { void* v = va_arg(ap, void*); w = snprintf(tmp, sizeof tmp, spec, v); break; }
        case 'n': (void)va_arg(ap, void*); w = 0; break;
        default: put(st, (size_t)(f - st)); continue;
        }
        if (w > 0) put(tmp, (size_t)w < sizeof tmp ? (size_t)w : sizeof tmp - 1);
    }
    if (cap) out[n < cap ? n : cap - 1] = 0;
    return (int)n;
}
extern "C" int vsprintf(char* s, const char* fmt, va_list ap) { return fe9_vformat(s, (size_t)1 << 20, fmt, ap); }
extern "C" int sprintf(char* s, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = fe9_vformat(s, (size_t)1 << 20, fmt, ap);
    va_end(ap);
    return r;
}

/* ---------------- report / panic ---------------- */
void OSReport(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    char buf[2048];
    fe9_vformat(buf, sizeof buf, fmt, ap);
    fputs("OSReport: ", stderr);
    fputs(buf, stderr);
    va_end(ap);
}
void OSVReport(const char* fmt, va_list ap) { char buf[2048]; fe9_vformat(buf, sizeof buf, fmt, ap); fputs(buf, stderr); }
void OSPanic(const char* file, int line, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "OSPanic %s:%d: ", file ? file : "?", line);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
    fe9_stub_called("OSPanic (game called OSPanic)");
}
void OSFatal(uint32_t fg, uint32_t bg, const char* msg) {
    (void)fg;
    (void)bg;
    fprintf(stderr, "OSFatal: %s\n", msg ? msg : "");
    abort();
}

/* ---------------- reset / power / console / settings ---------------- */
uint32_t OSGetResetCode(void) { return 0; }                /* cold boot */
int OSGetResetButtonState(void) { return 0; }
int OSGetResetSwitchState(void) { return 0; }
void OSResetSystem(int reset, uint32_t code, int force) {
    fprintf(stderr, "fe9: OSResetSystem(%d, %#x, %d): leaving\n", reset, code, force);
    fflush(NULL);
    _exit(0);
}
static uint32_t sProgressive = 1, sEuRgb60;
uint32_t OSGetProgressiveMode(void) { return sProgressive; }
void OSSetProgressiveMode(uint32_t on) { sProgressive = on; }
uint32_t OSGetEuRgb60Mode(void) { return sEuRgb60; }
void OSSetEuRgb60Mode(uint32_t on) { sEuRgb60 = on; }
/* 1 = stereo, 0 = mono: the console keeps it in its settings memory (SRAM), the port in settings.ini */
uint32_t OSGetSoundMode(void) { return (uint32_t)fe9_setting_int("console.sound_mode", 1) & 1; }
void OSSetSoundMode(uint32_t m) {
    if ((m & 1) != OSGetSoundMode()) fe9_setting_set("console.sound_mode", (m & 1) ? "1" : "0");
}
uint32_t OSGetLanguage(void) { return 0; }                 /* OS_LANG_ENGLISH */
void OSSetSaveRegion(void* start, void* end) { (void)start; (void)end; }
uint32_t OSGetConsoleType(void) { return 0x00000003; /* retail HW2 */ }
void PPCSync(void) {}
void OSInit(void) {}
void _ExitProcess(void) { fflush(NULL); _exit(0); }

/* ---------------- system font (IPL ROM font: not available on the host) ----------------
   Blank glyphs with a fixed advance width until a font is provided; enough to boot. */
uint16_t OSGetFontEncode(void) { return 0; /* OS_FONT_ENCODE_ANSI (US disc) */ }
int OSLoadFont(void* fontData, void* temp) { (void)fontData; (void)temp; return 1; }
int OSInitFont(void* fontData) { (void)fontData; return 1; }
const char* OSGetFontTexel(const char* s, void* image, int32_t pos, int32_t stride, int32_t* width) {
    (void)image; (void)pos; (void)stride;
    if (width) *(int32_t*)fe9_wptr(width) = 12;
    s = (const char*)fe9_wptr(s);
    if (!s || !*s) return s;
    return s + 1;
}
const char* OSGetFontWidth(const char* s, int32_t* width) {
    if (width) *(int32_t*)fe9_wptr(width) = 12;
    s = (const char*)fe9_wptr(s);
    return s && *s ? s + 1 : s;
}

/* ---------------- caches (no-ops on the host) ---------------- */
void DCFlushRange(void*, uint32_t) {}
void DCFlushRangeNoSync(void*, uint32_t) {}
void DCStoreRange(void*, uint32_t) {}
void DCStoreRangeNoSync(void*, uint32_t) {}
void DCInvalidateRange(void*, uint32_t) {}
void DCZeroRange(void* p, uint32_t n) { memset(fe9_wptr(p), 0, n); }
void ICInvalidateRange(void*, uint32_t) {}
void ICFlashInvalidate(void) {}
void LCEnable(void) {}
void LCDisable(void) {}
/* locked cache (16 KB at 0xE0000000): a host buffer; game code passes LC addresses as
   32-bit values to LCLoadBlocks / LCStoreBlocks. A block count of 0 means 128 blocks. */
static uint8_t fe9_lc[0x4000] __attribute__((aligned(32)));
void* fe9_lc_ptr(uint32_t a) { return fe9_lc + (a & 0x3FFF); }
void LCLoadBlocks(void* dst, void* src, uint32_t n) {
    memcpy(fe9_lc_ptr((uint32_t)(uintptr_t)dst), fe9_wptr(src), (n ? n : 128) * 32);
}
void LCStoreBlocks(void* dst, void* src, uint32_t n) {
    memcpy(fe9_wptr(dst), fe9_lc_ptr((uint32_t)(uintptr_t)src), (n ? n : 128) * 32);
}
uint32_t LCQueueWait(uint32_t n) { (void)n; return 0; }

/* ---------------- OSAlloc (OSAlloc.c): heaps over arena ranges ----------------
   Only the MSL default heap (__sys_alloc / __sys_free, text_8022CD9C/CF78) uses these;
   first-fit free list per heap, block header 32 bytes (host layout, never read by game code). */
struct HBlock { HBlock* next; size_t size; int used; };
struct HHeap { uintptr_t lo, hi; HBlock* first; };
static std::vector<HHeap> gHeaps;
int32_t __OSCurrHeap_host = -1;
void* OSInitAlloc(void* lo, void* hi, int maxHeaps) {
    (void)hi;
    gHeaps.clear();
    gHeaps.reserve((size_t)(maxHeaps > 0 ? maxHeaps : 1));
    return lo;
}
int OSCreateHeap(void* start, void* end) {
    HHeap h;
    h.lo = ((uintptr_t)fe9_wptr(start) + 31) & ~(uintptr_t)31;
    h.hi = (uintptr_t)fe9_wptr(end) & ~(uintptr_t)31;
    h.first = (HBlock*)h.lo;
    h.first->next = NULL;
    h.first->size = h.hi - h.lo;
    h.first->used = 0;
    gHeaps.push_back(h);
    return (int)gHeaps.size() - 1;
}
int OSSetCurrentHeap(int heap) { int o = __OSCurrHeap_host; __OSCurrHeap_host = heap; return o; }
void* OSAllocFromHeap(int heap, uint32_t size) {
    if (heap < 0 || heap >= (int)gHeaps.size()) return NULL;
    size_t need = ((size_t)size + 31 + 32) & ~(size_t)31;
    for (HBlock* b = gHeaps[heap].first; b; b = b->next) {
        if (b->used || b->size < need) continue;
        if (b->size - need >= 64) {
            HBlock* n = (HBlock*)((uint8_t*)b + need);
            n->next = b->next;
            n->size = b->size - need;
            n->used = 0;
            b->next = n;
            b->size = need;
        }
        b->used = 1;
        return (uint8_t*)b + 32;
    }
    return NULL;
}
void OSFreeToHeap(int heap, void* p) {
    (void)heap;
    if (!p) return;
    HBlock* b = (HBlock*)((uint8_t*)fe9_wptr(p) - 32);
    b->used = 0;
    while (b->next && !b->next->used && (uint8_t*)b + b->size == (uint8_t*)b->next) {
        b->size += b->next->size;
        b->next = b->next->next;
    }
}

/* ---------------- VI: timing only (no video output before Aurora) ---------------- */
void VIInit(void) {}
/* the EFB size of the game's render mode goes to the presenter (gx_aurora.cpp; weak no-op
   without Aurora). GXRenderModeObj: +4 fbWidth, +6 efbHeight (host order). */
extern "C" __attribute__((weak)) void fe9_gfx_vi_mode(unsigned, unsigned) {}
void VIConfigure(const void* rm) {
    const uint16_t* m = (const uint16_t*)fe9_wptr(rm);
    if (m) fe9_gfx_vi_mode(m[2], m[3]);
}
void VIConfigurePan(uint16_t, uint16_t, uint16_t, uint16_t) {}
static uint32_t gFlushes;
uint32_t fe9_vi_flushes(void) { return gFlushes; }
void VIFlush(void) { gFlushes++; poll(); fe9_gfx_frame(); }
void VISetNextFrameBuffer(void*) {}
void* VIGetCurrentFrameBuffer(void) { return NULL; }
void* VIGetNextFrameBuffer(void) { return NULL; }
void VISetBlack(int) {}
uint32_t VIGetRetraceCount(void) { poll(); return gRetraceCount; }
void VIWaitForRetrace(void) {
    static int sTrace = getenv("FE9_TRACE_FRAMES") ? 1 : 0;
    static uint32_t sWaits;
    if (sTrace && ++sWaits % 300 == 0)
        fprintf(stderr, "fe9: VIWaitForRetrace x%u, retrace %u, VIFlush %u\n", sWaits, gRetraceCount, gFlushes);
    poll();
    uint32_t c = gRetraceCount;
    int lvl = OSDisableInterrupts();
    while (gRetraceCount == c) sleepOn(gRetraceQ);
    OSRestoreInterrupts(lvl);
}
void fe9_vi_wait(void) { VIWaitForRetrace(); }   /* gx_aurora.cpp: there the name is Aurora's */
void* VISetPreRetraceCallback(void* cb) { void* o = (void*)gPreCb; gPreCb = (VIRetraceCallback)cb; return o; }
void* VISetPostRetraceCallback(void* cb) { void* o = (void*)gPostCb; gPostCb = (VIRetraceCallback)cb; return o; }
uint32_t VIGetTvFormat(void) { return 0; /* VI_NTSC */ }
/* 0 (composite cable): no "Enable Progressive Mode?" prompt at boot (the Mac port has no TV
   modes to choose from; the game draws the same frames either way). FE9_DTV=1 restores the
   component-cable answer: the scripted test timelines (regress.py, dolphin_ref.py, the agents'
   scratch scripts) were laid out with the prompt and keep it. */
uint32_t VIGetDTVStatus(void) {
    static const char* e = getenv("FE9_DTV");
    return e && atoi(e) ? 1 : 0;
}
uint32_t VIGetNextField(void) { return 1; }
uint32_t VIGetCurrentLine(void) { return 0; }

/* ---------------- SI / EXI probes ---------------- */
uint32_t SIProbe(int32_t chan) { return chan == 0 ? 0x09000000u : 0x00000008u; /* pad 0: GC controller; others: none */ }
int SISetSamplingRate(uint32_t) { return 0; }
int EXIGetType(int32_t chan, uint32_t dev, uint32_t* type) {
    (void)chan; (void)dev;
    if (type) *(uint32_t*)fe9_wptr(type) = 0xFFFFFFFFu;   /* nothing attached */
    return 0;
}

} /* extern "C" */

/* ---------------- MWCC runtime helpers (runtime.c) ----------------
   Game code calls the 64-bit helpers explicitly (m2c spells out `__div2i(a, b)`). */
extern "C" {
int64_t __div2i(int64_t a, int64_t b) { return b ? a / b : 0; }
uint64_t __div2u(uint64_t a, uint64_t b) { return b ? a / b : 0; }
int64_t __mod2i(int64_t a, int64_t b) { return b ? a % b : 0; }
uint64_t __mod2u(uint64_t a, uint64_t b) { return b ? a % b : 0; }
int64_t __shl2i(int64_t a, int s) { return (int64_t)((uint64_t)a << (s & 63)); }
float __cvt_sll_flt(int64_t a) { return (float)a; }
/* The original takes a double (PPC FPRs hold doubles), but every game declaration of it says f32, so
   the host callers set only the low half of the register: this one takes a float. */
uint32_t __cvt_fp2unsigned(float f) { return f <= 0 ? 0 : f >= 4294967296.0f ? 0xFFFFFFFFu : (uint32_t)f; }
int __read_console(int h, unsigned char* buf, size_t* n, void* ref) { (void)h; (void)buf; (void)ref; *n = 0; return 0; }
int __write_console(int h, unsigned char* buf, size_t* n, void* ref) {
    (void)h; (void)ref;
    fwrite(fe9_wptr(buf), 1, *(size_t*)fe9_wptr(n), stderr);
    return 0;
}
int __close_console(int h) { (void)h; return 0; }
/* __copy (CPlusLibPPC.cp): memcpy for struct copies, returns dst */
void* __copy(void* dst, const void* src, uint32_t n) {
    dst = fe9_wptr(dst);
    if (n) memmove(dst, fe9_wptr(src), n);
    return dst;
}
void __close_all(void) {}
}
/* A function overran its frame's guard (canaries: on by default with Apple's clang, elsewhere only
   with FE9_STACK_CHECK). Names it (the caller of this, by its return address) and goes the way of
   every fatal crash; _exit() here ended the game without a report or an alert. */
#include <execinfo.h>
extern "C" void fe9_crash_smashed(void* ra);   /* crashreport.cpp */
extern "C" void __stack_chk_fail(void) {
    void* b[16];
    int n = backtrace(b, 16);
    fprintf(stderr, "fe9: stack smashing detected\n");
    backtrace_symbols_fd(b, n, 2);
    fe9_crash_smashed(__builtin_return_address(0));
    abort();   /* os_min.cpp: report, alert, exit code 134 */
}
