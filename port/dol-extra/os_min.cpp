/* os_min.cpp: the minimum host runtime of fe9_host (P2): the 4 GB game window, static data
 * templates, stub reporting, the function handle table, OS arena getters and the MWCC
 * runtime array helpers. Taken over from the RD port (port/rvl-extra/os_min.cpp, renamed
 * fe10 -> fe9) and cut down to what P2 needs; threads, alarms, DVD and the data alias come
 * with P3.
 *
 * GameCube memory map inside the window (fe9/host.h): low memory 0x80000000-0x80003FFF,
 * DOL data at its addresses, OS arena 0x8037E540-0x81700000 (24 MB MEM1, no MEM2),
 * host-only allocations 0x10000000-0x2FFFFFFF, widened statics 0x84000000-0x87FFFFFF.
 */
#include <execinfo.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef _WIN32
#include <sys/mman.h>
#endif
#include <unistd.h>
#include <dlfcn.h>
#if defined(_WIN32)
/* Windows x64 (docs/port/WINDOWS.md): as Linux, window at address 0 and the executable at
   0x40000000; regions from VirtualAlloc / a section mapping, faults through a vectored
   exception handler into os_x64.cpp (the RD Windows port's layout) */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <io.h>
#include <initializer_list>
#elif defined(__APPLE__)
#include <mach/mach.h>
#include <mach/mach_vm.h>
#include <mach-o/dyld.h>
#include <mach-o/getsect.h>
#else
/* Linux x86-64 (docs/port/LINUX.md): window at address 0, executable linked at 0x40000000,
   faults emulated by os_x64.cpp */
#include <errno.h>
#include <link.h>
#include <initializer_list>
#include <pthread.h>
#endif

#include "fe9/host.h"

extern "C" {

uint32_t fe9_c32_slow(const void* p);
uintptr_t fe9_win;
#ifdef FE9_LOWWIN
uintptr_t fe9_text_lo, fe9_text_hi;
#ifdef _WIN32
bool fe9_x64_emulate_win(EXCEPTION_POINTERS* ep);   /* os_x64.cpp */
void fe9_x64_dump_ctx(const CONTEXT* c);
#else
bool fe9_x64_emulate(int sig, siginfo_t* si, void* uc);   /* os_x64.cpp */
void fe9_x64_dump_regs(void* uc);
#endif
#endif
uint32_t fe9_gqr[8];        /* Gekko GQR0-7 (fe9/gekko.h) */
static uint8_t* sBump;      /* fe9_alloc: host-only memory in the window */
static uint8_t* sBumpEnd;

static void backtraceToStderr(void) {
    void* bt[64];
    int n = backtrace(bt, 64);
    backtrace_symbols_fd(bt, n, 2);
}

void fe9_p32_fail(const void* p) {
    fprintf(stderr, "fe9: pointer %p is outside the 32-bit game window [%#lx, +4G)\n", p, (unsigned long)fe9_win);
    backtraceToStderr();
    abort();
}

/* Abort-on-call stubs (generated, gen_data.py) land here. Default: report with a backtrace
   and abort. FE9_STUB_CONTINUE=1: log each stub once and return 0 (to see how far a run gets). */
void fe9_stub_called(const char* name) {
    static const char* seen[4096];
    static int nseen;
    if (getenv("FE9_STUB_CONTINUE")) {
        for (int i = 0; i < nseen; i++)
            if (seen[i] == name) return;
        if (nseen < 4096) seen[nseen++] = name;
        fprintf(stderr, "fe9: stub %s called (continuing)\n", name);
        return;
    }
    fprintf(stderr, "fe9: unimplemented function %s called\n", name);
    if (getenv("FE9_DUMP_FE8")) fe9_dump_fe8();
    backtraceToStderr();
    abort();
}

/* Stubs of SDK groups that are not needed to boot (gen_data.py INERT_RE: GX, CARD, PAD, AI,
   AR, DSP, MTX, VI, SI, EXI, THP, GBA, debug): log once and return 0.
   FE9_STUB_STRICT=1: abort like the other stubs. */
void fe9_stub_inert(const char* name) {
    static const char* seen[4096];
    static int nseen;
    if (getenv("FE9_STUB_STRICT")) {
        unsetenv("FE9_STUB_CONTINUE");
        fe9_stub_called(name);
        return;
    }
    for (int i = 0; i < nseen; i++)
        if (seen[i] == name) return;
    if (nseen < 4096) seen[nseen++] = name;
    fprintf(stderr, "fe9: inert stub %s (returns 0)\n", name);
}

/* literal hardware-register writes of game code (GX write-gather pipe 0xCC008000):
   P4 routes them to Aurora; until then they are dropped */
__attribute__((weak)) void fe9_wgpipe_write(unsigned size, unsigned long long v) { (void)size; (void)v; }

/* ---- fault-time rebasing of truncated game pointers (P3, docs/port/P3_BOOT.md 1) ----
   Under the identity model a 32-bit game pointer is the GameCube address, and the window is
   4 GB-aligned, so `(u32)p` keeps the low half and only the window base is lost. Game code
   that carries pointers in s32/u32 variables (m2c `s32 arg0` methods, `(u8*)((u32)p + n)`)
   ends up dereferencing a zero-extended (0x00000000_8xxxxxxx) or sign-extended
   (0xFFFFFFFF_8xxxxxxx) value, which lands in __PAGEZERO. The SIGSEGV handler decodes the
   faulting arm64 load/store, puts the window base back into its base register (and into every
   other general register that holds a truncated address of the same region: loop end
   pointers, copies), and retries the instruction. Only the upper 32 bits change, so 32-bit
   arithmetic and comparisons of game code see the same values. Calls through truncated code
   pointers (pc fault) are rebased to the host image or, for a GameCube text address, to the
   host function (handle table). FE9_NO_REBASE=1 turns it off; FE9_TRACE_REBASE=1 logs each
   faulting code site once (the census of sites to fix in the sources). */
static uintptr_t sImgLo, sImgHi;   /* host image (__TEXT .. end of __DATA), aliased in the window */
uint32_t fe9_img_lo32, fe9_img_len;   /* fe9_p32: alias -> real image (endian.h) */
uintptr_t fe9_img_hi;
static unsigned long sRebases;
unsigned long fe9_rebase_count(void) { return sRebases; }
static bool inWindowMem(uint32_t w) {
    return (w >= FE9_HOSTMEM_LO && w < FE9_HOSTMEM_HI) || (w >= FE9_MEM1_LO && w < FE9_MEM1_HI) ||
           (w >= FE9_WIDE_LO && w < FE9_WIDE_HI) || (w - (uint32_t)sImgLo < (uint32_t)(sImgHi - sImgLo));
}
static bool rebaseVal(uint64_t v, uint64_t* out) {
    uint32_t hi = (uint32_t)(v >> 32), w = (uint32_t)v;
    /* two 32-bit slots read as one 64-bit pointer (`T **p` parameters that point at a slot in
       game memory, e.g. the save object lbl_803682F0 {buffer, buffer + 0x6000}): the low word
       (the first slot on the little-endian host) is the pointer */
    bool pair = hi >= FE9_MEM1_LO && hi < FE9_MEM1_HI && w >= FE9_MEM1_LO && w < FE9_MEM1_HI;
    if (!(hi == 0 || (hi == 0xFFFFFFFFu && w >= 0x80000000u) || pair)) return false;
    if (w < 0x10000u) return false;
    if (w >= 0xC0000000u && w < 0xC0000000u + (FE9_MEM1_HI - FE9_MEM1_LO)) w -= 0x40000000u;   /* uncached mirror */
    if (!inWindowMem(w)) return false;
    *out = fe9_win + w;
    return true;
}
/* FE9_TRACE_REBASE=count: rebases per code site instead of a line per new site; the top
   sites are printed with every 10 s progress line (fe9_rebase_top) */
static uintptr_t sSitePc[4096], sSiteLr[4096];
static unsigned long sSiteN[4096];
static int sSites;
static void countSite(uintptr_t pc, uintptr_t lr) {
    unsigned h = (unsigned)((pc ^ lr * 31) >> 2) & 4095;
    for (unsigned k = 0; k < 4096; k++, h = (h + 1) & 4095) {
        if (sSitePc[h] == pc && sSiteLr[h] == lr) { sSiteN[h]++; return; }
        if (!sSitePc[h]) { sSitePc[h] = pc; sSiteLr[h] = lr; sSiteN[h] = 1; sSites++; return; }
    }
}
extern "C" void fe9_count_fault_site(uintptr_t pc, uintptr_t lr) { countSite(pc, lr); }   /* os_x64.cpp */
extern "C" void fe9_rebase_top(int n) {
    static unsigned long last[4096];
    for (int k = 0; k < n; k++) {
        int best = -1;
        unsigned long bv = 0;
        for (int i = 0; i < 4096; i++) {
            unsigned long d = sSiteN[i] - last[i];
            if (sSitePc[i] && d > bv) { bv = d; best = i; }
        }
        if (best < 0) break;
        Dl_info di, dl;
        uintptr_t pc = sSitePc[best], lr = sSiteLr[best];
        bool a = dladdr((void*)pc, &di) && di.dli_sname, b = dladdr((void*)lr, &dl) && dl.dli_sname;
        fprintf(stderr, "fe9: rebase top %lu at %s+%#lx (lr %s+%#lx)\n", bv, a ? di.dli_sname : "?",
                (unsigned long)(pc - (a ? (uintptr_t)di.dli_saddr : 0)), b ? dl.dli_sname : "?",
                (unsigned long)(lr - (b ? (uintptr_t)dl.dli_saddr : 0)));
        last[best] += bv;
    }
    for (int i = 0; i < 4096; i++) last[i] = sSiteN[i];
}
static void logSite(const char* what, uintptr_t pc, uint64_t v, uintptr_t lr = 0) {
    static const bool count = getenv("FE9_TRACE_REBASE") && !strcmp(getenv("FE9_TRACE_REBASE"), "count");
    if (count) { countSite(pc, lr); return; }
    static uintptr_t seen[4096];
    static int nseen;
    for (int i = 0; i < nseen; i++)
        if (seen[i] == pc) return;
    if (nseen < 4096) seen[nseen++] = pc;
    Dl_info di;
    if (dladdr((void*)pc, &di) && di.dli_sname)
        fprintf(stderr, "fe9: rebase %s %#llx at %s+%#lx\n", what, (unsigned long long)v, di.dli_sname,
                (unsigned long)(pc - (uintptr_t)di.dli_saddr));
    else
        fprintf(stderr, "fe9: rebase %s %#llx at %#lx\n", what, (unsigned long long)v, (unsigned long)pc);
}
#if defined(__aarch64__) && defined(__APPLE__)
static bool rebaseFault(siginfo_t* si, void* ucv) {
    static const bool off = getenv("FE9_NO_REBASE") != nullptr;
    static const bool tr = getenv("FE9_TRACE_REBASE") != nullptr;
    if (off || !si || !ucv || !fe9_win) return false;
    __darwin_arm_thread_state64& ts = ((ucontext_t*)ucv)->uc_mcontext->__ss;
    uintptr_t a = (uintptr_t)si->si_addr, pc = (uintptr_t)ts.__pc;
    if (a == pc) {   /* call through a truncated code pointer */
        uint32_t w = (uint32_t)pc, hi = (uint32_t)(pc >> 32);
        if (!(hi == 0 || hi == 0xFFFFFFFFu)) return false;
        uintptr_t n = 0;
        if (w - (uint32_t)sImgLo < (uint32_t)(sImgHi - sImgLo)) n = (sImgLo & ~0xFFFFFFFFull) | w;
        else if (w - 0x80003100u < 0x00264980u) n = (uintptr_t)fe9_wii2fn(w);
        if (!n) return false;
        if (tr) logSite("code", (uintptr_t)ts.__lr - 4, pc);
        ts.__pc = n;
        sRebases++;
        return true;
    }
    uint32_t in = *(const uint32_t*)pc;
    if ((in & 0x0A000000u) != 0x08000000u) return false;   /* not a load/store */
    unsigned Rn = (in >> 5) & 31;
    uint64_t n, ref = 0;
    bool fixed = false;
    if (Rn != 31 && rebaseVal(ts.__x[Rn], &n)) {
        ref = ts.__x[Rn];
        ts.__x[Rn] = n;
        fixed = true;
    } else if ((in & 0x3B200C00u) == 0x38200800u && (((in >> 13) & 7) == 3 || ((in >> 13) & 7) == 7)) {
        unsigned Rm = (in >> 16) & 31;   /* register offset, 64-bit index: the pointer may be the index */
        if (Rm != 31 && rebaseVal(ts.__x[Rm], &n)) {
            ref = ts.__x[Rm];
            ts.__x[Rm] = n;
            fixed = true;
        }
    }
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
    /* ASan build: the instrumentation loads the shadow byte of a truncated pointer first
       (`and x8, xP, #0xf0ff..; lsr x8, x8, #3; ldrsb w8, [x8, xOff]`), so the fault is on the
       shadow address and neither operand is a game pointer. Find the register whose shadow
       the operand is (within 4 KB of it: ASan may check xP + k), rebase it, and point the
       shadow operand at the shadow of the rebased value (P3_STUBS round 18). */
    if (!fixed && (in & 0x3B200C00u) == 0x38200800u) {
        unsigned Rm = (in >> 16) & 31;
        auto shadow = [](uint64_t v) { return (v & 0xF0FFFFFFFFFFFFFFull) >> 3; };
        for (int side = 0; side < 2 && !fixed; side++) {
            unsigned Rs = side ? Rm : Rn;
            if (Rs == 31) continue;
            uint64_t comp = ts.__x[Rs];
            for (int r = 0; r < 29 && !fixed; r++) {
                if ((unsigned)r == Rs || !rebaseVal(ts.__x[r], &n)) continue;
                uint64_t d = comp - shadow(ts.__x[r]);
                if (d < 0x200u) {
                    ref = ts.__x[r];
                    ts.__x[r] = n;
                    ts.__x[Rs] = shadow(n) + d;
                    fixed = true;
                }
            }
        }
    }
#endif
#endif
    if (!fixed) return false;
    /* Inside the host image (game code, compiled by us) only the base / index register of the
       faulting access is rewritten. The earlier sweep over every register within 16 MB of it
       also hit registers that held 32-bit slot values or offsets: fe9_p32 then added the window
       a second time (fn_8007DD78, P4 round 6). In system library code (strcpy, memcpy, ...)
       the routine has derived its other pointers from the arguments before the first access,
       so there the sweep stays, but only over the argument / scratch registers x0-x17: the
       callee-saved x19-x28 of a library routine still hold its game-code caller's values
       (32-bit slot values or game addresses kept across the call, P3_STUBS round 15:
       fn_800BA528's strncmp argument), and rewriting them changes the caller's 64-bit view of
       them after the return (P3_STUBS round 18). */
    if (!(pc - sImgLo < sImgHi - sImgLo)) {
        /* never the data of the faulting store: memmove's `str x6, [x3], #8` faults with 8 bytes of
           the copied block in x6, and {0x80xxxxxx, 0} there is not a pointer */
        unsigned Rt = 32, Rt2 = 32;
        if (!(in & 0x04000000u)) {
            Rt = in & 31;
            if ((in & 0x38000000u) == 0x28000000u) Rt2 = (in >> 10) & 31;   /* ldp / stp */
        }
        for (int r = 0; r < 18; r++) {
            if ((unsigned)r == Rt || (unsigned)r == Rt2) continue;
            uint64_t v = ts.__x[r];
            if ((uint32_t)(v >> 32) == (uint32_t)(ref >> 32) && (uint32_t)v - (uint32_t)ref + 0x1000000u < 0x2000000u &&
                rebaseVal(v, &n))
                ts.__x[r] = n;
        }
    }
    if (tr) logSite("data", pc, ref, (uintptr_t)ts.__lr);
    sRebases++;
    return true;
}
#endif

/* Literal hardware-register accesses of game code (0xCC00xxxx: the GX write-gather pipe at
   0xCC008000 and the CP/PE/VI/PI/DSP registers; RD os_min.cpp emulateHw): they hit __PAGEZERO.
   The handler decodes the arm64 load/store, emulates it and resumes after the instruction:
   pipe stores go to fe9_wgpipe_write (dropped until Aurora), other register stores are
   ignored, loads return 0. */
#if defined(__aarch64__) && defined(__APPLE__)
static unsigned long sHwAccesses;
static bool emulateHw(siginfo_t* si, void* ucv) {
    uintptr_t a = (uintptr_t)(si ? si->si_addr : 0);
    if (!ucv) return false;
    __darwin_arm_thread_state64& ts = ((ucontext_t*)ucv)->uc_mcontext->__ss;
    if (a == (uintptr_t)ts.__pc) return false;
    /* NULL plus a small offset (RD 2585fb0e): the game reads through a null record pointer
       (NULL+4 / +8 / +0x10 ...), which the console / Dolphin answers with 0. A load from
       [0x4, 0x10000), raw or window-relative, reads 0 and a store is dropped; a plain NULL+0
       access still crashes. Reported once per code site; FE9_NO_NULLPAGE=1 turns it off. */
    static const bool noNull = getenv("FE9_NO_NULLPAGE") != nullptr;
    uintptr_t wa = a - (uintptr_t)fe9_win;
    bool nul = !noNull && ((a >= 4 && a < 0x10000u) || (fe9_win && wa >= 4 && wa < 0x10000u));
    if (!nul) {
        uint32_t hi = (uint32_t)(a >> 32);
        if (!(hi == 0 || hi == 0xFFFFFFFFu)) return false;
        a = (uint32_t)a;
        if (a < 0xCC000000u || a >= 0xCD000000u) return false;
    }
    uint32_t in = *(const uint32_t*)(uintptr_t)ts.__pc;
    unsigned size = in >> 30, V = (in >> 26) & 1, opc = (in >> 22) & 3, Rn = (in >> 5) & 31, Rt = in & 31;
    bool wb = false;
    long long off = 0;
    if ((in & 0x3B000000u) == 0x39000000u) {            /* unsigned immediate */
    } else if ((in & 0x3B200000u) == 0x38000000u) {     /* unscaled / pre / post index */
        unsigned mo = (in >> 10) & 3;
        if (mo == 1 || mo == 3) { wb = true; off = (long long)((int32_t)(in << 11) >> 23); }
    } else if ((in & 0x3B200C00u) == 0x38200800u) {     /* register offset */
    } else {
        return false;
    }
    bool load = V ? (opc & 1) : opc != 0;
    unsigned bytes = V ? ((opc & 2) ? 16 : 1u << size) : 1u << size;
    if (nul) {
        static uintptr_t seen[64];
        static int nseen;
        bool found = false;
        for (int i = 0; i < nseen; i++) found |= seen[i] == (uintptr_t)ts.__pc;
        if (!found && nseen < 64) {
            seen[nseen++] = (uintptr_t)ts.__pc;
            Dl_info di, dl;
            uintptr_t pc = (uintptr_t)ts.__pc, lr = (uintptr_t)ts.__lr;
            bool hp = dladdr((void*)pc, &di) && di.dli_sname, hl = dladdr((void*)lr, &dl) && dl.dli_sname;
            fprintf(stderr, "fe9: null-page %s %#lx at %s+%#lx (caller %s+%#lx): emulated as on the console\n",
                    load ? "load" : "store", (unsigned long)(a >= 0x10000u ? wa : a), hp ? di.dli_sname : "?",
                    (unsigned long)(hp ? pc - (uintptr_t)di.dli_saddr : pc), hl ? dl.dli_sname : "?",
                    (unsigned long)(hl ? lr - (uintptr_t)dl.dli_saddr : lr));
        }
    }
    if (load) {
        if (V) memset(&((ucontext_t*)ucv)->uc_mcontext->__ns.__v[Rt], 0, 16);
        else if (Rt != 31) ts.__x[Rt] = 0;
    } else if (nul) {
        /* dropped */
    } else if (a >= 0xCC008000u && a < 0xCC008008u) {
        unsigned long long v = 0;
        if (V) memcpy(&v, &((ucontext_t*)ucv)->uc_mcontext->__ns.__v[Rt], bytes > 8 ? 8 : bytes);
        else if (Rt != 31) v = ts.__x[Rt];
        fe9_wgpipe_write(bytes > 8 ? 8 : bytes, v);
    }
    if (wb && Rn != 31) ts.__x[Rn] += off;
    ts.__pc += 4;
    sHwAccesses++;
    return true;
}
#endif

#if defined(__aarch64__) && defined(__APPLE__)
#if !__has_feature(address_sanitizer)   /* ASan has its own memcpy */
/* memcpy / memmove / memcmp of the whole executable: raw 32-bit game addresses are rebased BEFORE the
   libc routine runs. libc holds 4 or 8 bytes of the copied / compared data in x4-x6 when it faults
   (memmove 8..63 bytes, memcmp 4..15 bytes), and the register sweep of rebaseFault took {0x80xxxxxx, 0}
   in there for a pointer: a bow level of 128 wrote 0x50 into the saved thunder level. The other routines
   (str*, memset) hold only bytes or vectors at a fault. */
static inline void* rebaseArg(const void* p) {
    uint64_t n, v = (uint64_t)p;
    if (__builtin_expect((uint32_t)(v >> 32) - 1u < 0xFFFFFFFEu, 1) || !fe9_win) return (void*)p;
    return rebaseVal(v, &n) ? (void*)n : (void*)p;
}
extern "C" {
/* the libc routine under its other public name (a call of memmove here would call itself) */
void* fe9_libc_memmove(void*, const void*, size_t, size_t) __asm("___memmove_chk");
__attribute__((used, noinline)) void* memmove(void* d, const void* s, size_t n) {
    return fe9_libc_memmove(rebaseArg(d), rebaseArg(s), n, ~(size_t)0);
}
__attribute__((used, noinline)) void* memcpy(void* d, const void* s, size_t n) {
    return fe9_libc_memmove(rebaseArg(d), rebaseArg(s), n, ~(size_t)0);
}
__attribute__((used, noinline)) int memcmp(const void* a, const void* b, size_t n) {
    typedef uint64_t __attribute__((aligned(1), may_alias)) u64u;
    const uint8_t *p = (const uint8_t*)rebaseArg(a), *q = (const uint8_t*)rebaseArg(b);
    for (; n >= 8; n -= 8, p += 8, q += 8) {
        uint64_t x = *(const u64u*)p, y = *(const u64u*)q;
        if (x != y) return __builtin_bswap64(x) < __builtin_bswap64(y) ? -1 : 1;
    }
    for (; n; n--, p++, q++)
        if (*p != *q) return (int)*p - (int)*q;
    return 0;
}
}
#endif
#endif

extern "C" void fe9_os_fault_poll(uintptr_t pc);   /* os_dol.cpp */
static bool sCrashSet;
/* crashreport.cpp: report folder, crash alert, "try to continue" (weak: the M1 targets link
   without it) */
extern "C" __attribute__((weak)) void fe9_crash_smashed(void* ra) { (void)ra; }
#ifdef _WIN32
extern "C" {
__attribute__((weak)) void fe9_crash_init(void) {}
__attribute__((weak)) int fe9_crash_try_continue(int code, void* excRecord, void* ctx) {
    (void)code; (void)excRecord; (void)ctx; return 0;
}
__attribute__((weak)) void fe9_crash_fatal(int code, void* excRecord, void* ctx) {
    (void)code; (void)excRecord; (void)ctx;
}
}
#else
extern "C" {
__attribute__((weak)) void fe9_crash_init(void) {}
__attribute__((weak)) int fe9_crash_try_continue(int sig, siginfo_t* si, void* uc) {
    (void)sig; (void)si; (void)uc; return 0;
}
__attribute__((weak)) void fe9_crash_fatal(int sig, siginfo_t* si, void* uc) {
    (void)sig; (void)si; (void)uc;
}
}
#endif
#ifdef _WIN32
void fe9_win64_preempt_trampoline(void);   /* os_dol.cpp */
static void dumpSyms(void);
/* the vectored exception handler: faults of game code are emulated (os_x64.cpp); anything else
   that is fatal gets a report and ends the process (as crash() on Linux) */
static LONG CALLBACK vehHandler(EXCEPTION_POINTERS* ep) {
    if (!ep || !ep->ExceptionRecord || !ep->ContextRecord) return EXCEPTION_CONTINUE_SEARCH;
    EXCEPTION_RECORD* er = ep->ExceptionRecord;
    CONTEXT* ctx = ep->ContextRecord;
    const DWORD code = er->ExceptionCode;
    /* the timer thread redirected this thread (os_dol.cpp pokeThread) after the instruction had
       faulted but before Windows built the context: the fault belongs to the interrupted
       instruction, whose address the timer pushed. Back to it; the poll comes with the next poke. */
    if (ctx->Rip == (DWORD64)(uintptr_t)&fe9_win64_preempt_trampoline) {
        ctx->Rip = *(const uint64_t*)(uintptr_t)ctx->Rsp;
        ctx->Rsp += 8;
    }
    switch (code) {
    case EXCEPTION_ACCESS_VIOLATION:
    case EXCEPTION_ILLEGAL_INSTRUCTION:
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
    case EXCEPTION_PRIV_INSTRUCTION:
    case EXCEPTION_STACK_OVERFLOW:
    case EXCEPTION_IN_PAGE_ERROR:
    case EXCEPTION_DATATYPE_MISALIGNMENT:
        break;
    case EXCEPTION_BREAKPOINT:   /* an int3 ended the process with 0x80000003 and no word */
        if (IsDebuggerPresent()) return EXCEPTION_CONTINUE_SEARCH;
        break;
    default:
        return EXCEPTION_CONTINUE_SEARCH;   /* C++ / debugger / OutputDebugString exceptions */
    }
    if (fe9_x64_emulate_win(ep)) {
        sRebases++;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    {
        char m[96];
        int n = snprintf(m, sizeof m, "fe9: fatal exception %#lx\n", (unsigned long)code);
        _write(2, m, (unsigned)n);
    }
    if (getenv("FE9_DUMP_FE8")) fe9_dump_fe8();
    void* fa = code == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2 ? (void*)er->ExceptionInformation[1]
                                                                               : er->ExceptionAddress;
    fprintf(stderr, "fe9: exception %#lx at address %p", (unsigned long)code, fa);
    if ((uintptr_t)fa < 0x100000000ull) fprintf(stderr, " (window address %#lx)", (unsigned long)(uintptr_t)fa);
    fprintf(stderr, ", backtrace:\n");
    backtraceToStderr();
    fe9_x64_dump_ctx(ctx);
    dumpSyms();
    fe9_crash_fatal((int)code, (void*)er, (void*)ctx);   /* report folder + alert (crashreport.cpp) */
    fflush(NULL);
    _exit(128 + 11);
}
static void abortHandler(int) {   /* abort() is no exception on Windows: exit code 3 and no word */
    fprintf(stderr, "fe9: abort() called, backtrace:\n");
    backtraceToStderr();
    fe9_crash_fatal(SIGABRT, NULL, NULL);
    fflush(NULL);
    _exit(128 + 6);
}
#else
static void dumpSyms(void);
static void crash(int sig, siginfo_t* si, void* uc) {
#if defined(__aarch64__) && defined(__APPLE__)
    if ((sig == SIGSEGV || sig == SIGBUS) && emulateHw(si, uc)) return;
    if ((sig == SIGSEGV || sig == SIGBUS) && rebaseFault(si, uc)) { fe9_os_fault_poll((uintptr_t)((ucontext_t*)uc)->uc_mcontext->__ss.__pc); return; }
#elif defined(FE9_LOWWIN)
    if (fe9_x64_emulate(sig, si, uc)) { sRebases++; return; }
#endif
    /* crashreport.cpp: a bad data access or call in game code; in an interactive run the
       player may choose to skip it (load 0 / store dropped / call returns 0) */
    if ((sig == SIGSEGV || sig == SIGBUS) && fe9_crash_try_continue(sig, si, uc)) return;
    {   /* first a plain write: stdio may be locked by the thread that aborted */
        char m[64];
        int n = snprintf(m, sizeof m, "fe9: fatal signal %d\n", sig);
        write(2, m, (size_t)n);
    }
    if (getenv("FE9_DUMP_FE8")) fe9_dump_fe8();
    fprintf(stderr, "fe9: signal %d at address %p", sig, si ? si->si_addr : NULL);
    if (si && fe9_win && (uintptr_t)si->si_addr - fe9_win < 0x100000000ull)
        fprintf(stderr, " (window address %#lx)", (unsigned long)((uintptr_t)si->si_addr - fe9_win));
    fprintf(stderr, ", backtrace:\n");
    backtraceToStderr();
#if defined(__aarch64__) && defined(__APPLE__)
    if (uc) {
        const __darwin_arm_thread_state64& ts = ((ucontext_t*)uc)->uc_mcontext->__ss;
        Dl_info di;
        uintptr_t pc = (uintptr_t)ts.__pc;
        fprintf(stderr, "fe9: pc %#llx (%s+%#lx) lr %#llx sp %#llx\n", (unsigned long long)ts.__pc,
                dladdr((void*)pc, &di) && di.dli_sname ? di.dli_sname : "?", (unsigned long)(pc - (uintptr_t)di.dli_saddr),
                (unsigned long long)ts.__lr, (unsigned long long)ts.__sp);
        for (int i = 0; i < 29; i++)
            fprintf(stderr, "x%-2d %016llx%s", i, (unsigned long long)ts.__x[i], i % 4 == 3 ? "\n" : "  ");
        fprintf(stderr, "\n");
    }
#elif defined(FE9_LOWWIN)
    fe9_x64_dump_regs(uc);
#endif
    dumpSyms();
    fe9_crash_fatal(sig, si, (void*)uc);   /* report folder + alert (crashreport.cpp) */
    _exit(128 + sig);
}
#endif /* !_WIN32 */
static void dumpSyms(void) {
    /* FE9_DUMP_SYMS=a,b,...: the first 16 bytes of these symbols (globals, window data) */
    if (const char* e = getenv("FE9_DUMP_SYMS")) {
        char buf[1024];
        snprintf(buf, sizeof buf, "%s", e);
        for (char* t = strtok(buf, ","); t; t = strtok(NULL, ",")) {
            const uint8_t* p = (const uint8_t*)dlsym(RTLD_DEFAULT, t);
            if (!p) { fprintf(stderr, "fe9: %s: no symbol\n", t); continue; }
            fprintf(stderr, "fe9: %s @%p:", t, (const void*)p);
            for (int i = 0; i < 16; i++) fprintf(stderr, " %02x", p[i]);
            fprintf(stderr, "\n");
        }
    }
}

/* Image alias (P3; RD's data alias, placed at the identity address): the host image (from its
   Mach-O header to the end of __DATA: string literals, constants, the C globals and statics of
   game and host objects) is mapped a second time into the window at its own low 32 bits
   (fe9_win + (u32)addr, same physical pages). Then `(u32)&global` -- a truncated host
   address -- is a valid 32-bit game pointer: fe9_p32 / the window base give the same memory. */
#if defined(__APPLE__)
static void aliasImage(void) {
    const struct mach_header_64* mh = (const struct mach_header_64*)_dyld_get_image_header(0);
    unsigned long nd = 0;
    uint8_t* d = getsegmentdata(mh, "__DATA", &nd);
    uintptr_t lo = (uintptr_t)mh, hi = (uintptr_t)d + nd;
    const uintptr_t pg = 16384;
    lo &= ~(pg - 1);
    hi = (hi + pg - 1) & ~(pg - 1);
    uint32_t l32 = (uint32_t)lo;
    if ((lo >> 32) != ((hi - 1) >> 32) || (uint64_t)l32 + (hi - lo) > FE9_HOSTMEM_LO) {
        fprintf(stderr, "fe9: host image %#lx-%#lx cannot be aliased below the window's host memory\n",
                (unsigned long)lo, (unsigned long)hi);
        return;
    }
    mach_vm_address_t target = fe9_win + l32;
    vm_prot_t cur, max;
    kern_return_t kr = mach_vm_remap(mach_task_self(), &target, hi - lo, 0, VM_FLAGS_FIXED | VM_FLAGS_OVERWRITE,
                                     mach_task_self(), lo, FALSE, &cur, &max, VM_INHERIT_NONE);
    if (kr != KERN_SUCCESS) {
        fprintf(stderr, "fe9: mach_vm_remap of the host image failed (%d)\n", kr);
        return;
    }
    sImgLo = lo;
    sImgHi = hi;
    fe9_img_lo32 = l32;
    fe9_img_len = (uint32_t)(hi - lo);
    if (!l32) { fe9_img_lo32 = 0x4000; fe9_img_len -= 0x4000; }   /* no randomisation (debugger): fe9_p32(0) stays NULL */
    fe9_img_hi = lo & ~0xFFFFFFFFull;
}
#endif

/* Generated tables (hostgen/host_data.c; weak so that a build without them links) */
struct fe9_win_image { unsigned addr, size; const void* src; };
struct fe9_fn_ent { unsigned wii; void* fn; };
struct fe9_data_ent { unsigned wii, win, size; };
__attribute__((weak)) extern const struct fe9_win_image fe9_win_images[] = {{0, 0, 0}};
struct fe9_win_fixup { unsigned addr; const void* p; };
__attribute__((weak)) extern const struct fe9_win_fixup fe9_win_fixups[] = {{0, 0}};
__attribute__((weak)) extern const struct fe9_fn_ent fe9_fn_table[] = {{0, 0}};
__attribute__((weak)) extern const unsigned fe9_fn_count = 0;
__attribute__((weak)) extern const struct fe9_data_ent fe9_data_table[] = {{0, 0, 0}};
__attribute__((weak)) extern const unsigned fe9_data_count = 0;
static struct fe9_fn_ent* sFnByHost;   /* fe9_fn_table sorted by host address */

#if defined(FE9_LOWWIN) && defined(_WIN32)
/* Windows: the regions at their GameCube addresses (VirtualAlloc never replaces a mapping);
   MEM1 and its uncached mirror are two views of one section */
extern "C" int fe9_app_mode(void);        /* app_mac.cpp */
extern "C" int fe9_app_automated(void);
extern "C" const char* fe9_user_dir(void);
/* A region is taken: say so. This runs before fe9_app_setup() opens fe9.log, and an app start has
   no console: without this the game ended without a word (Steam shortcut, 2026-12-22). */
[[noreturn]] static void winRegionFailed(const char* label, uint32_t at, uint32_t size, unsigned long err) {
    char m[640];
    int n = snprintf(m, sizeof m, "fe9: cannot map %s at %#x (%u bytes), error %lu\n", label, at, size, err);
    for (uint64_t a = at; a < (uint64_t)at + size && n < (int)sizeof m - 80;) {   /* what is there */
        MEMORY_BASIC_INFORMATION mi;
        if (!VirtualQuery((void*)(uintptr_t)a, &mi, sizeof mi)) break;
        if (mi.State != MEM_FREE)
            n += snprintf(m + n, sizeof m - (size_t)n, "fe9:   in use: %#llx +%#llx type %#lx\n",
                          (unsigned long long)a, (unsigned long long)mi.RegionSize, (unsigned long)mi.Type);
        a = (uint64_t)(uintptr_t)mi.BaseAddress + mi.RegionSize;
    }
    fputs(m, stderr);
    if (fe9_app_mode() && !fe9_app_automated()) {
        const std::string log = std::string(fe9_user_dir()) + "/fe9.log";
        if (FILE* f = fopen(log.c_str(), "w")) fputs(m, f), fclose(f);
        const std::string t = "The game could not start: another program that loads itself into games (an overlay, a "
                              "recorder, a security tool) uses memory the game needs.\n\nClose such programs or turn "
                              "their overlay off for this game, then start it again.\n\nDetails: " + log;
        MessageBoxA(NULL, t.c_str(), "Fire Emblem: Path of Radiance", MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
    }
    exit(1);
}
static void winAllocRegion(uint32_t lo, uint32_t hi, const char* label) {
    void* want = (void*)(fe9_win + lo);
    void* p = VirtualAlloc(want, (size_t)(hi - lo), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (p != want) winRegionFailed(label, lo, hi - lo, GetLastError());
}
static void winMapMirror(uint32_t cached, uint32_t uncached, uint32_t size, const char* label) {
    HANDLE h = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, size, NULL);
    if (!h) {
        fprintf(stderr, "fe9: section for %s failed (error %lu)\n", label, (unsigned long)GetLastError());
        exit(1);
    }
    for (uint32_t at : {cached, uncached}) {
        void* want = (void*)(fe9_win + at);
        void* p = MapViewOfFileEx(h, FILE_MAP_ALL_ACCESS, 0, 0, size, want);
        if (p != want) winRegionFailed(label, at, size, GetLastError());
    }
}
/* the executable's code (.text) and, as in the GameCube .data, writable constants: the file
   manager lower-cases names in place (fn_8005D330 on "Mess/videomode.m") */
static void winImageSections(void) {
    const uint8_t* base = (const uint8_t*)GetModuleHandleW(NULL);
    const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
    const IMAGE_SECTION_HEADER* sec = IMAGE_FIRST_SECTION(nt);
    uintptr_t lo = ~(uintptr_t)0, hi = 0;
    const bool ro = getenv("FE9_RODATA_RO") != nullptr;
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        uintptr_t s = (uintptr_t)base + sec[i].VirtualAddress;
        uintptr_t sz = sec[i].Misc.VirtualSize ? sec[i].Misc.VirtualSize : sec[i].SizeOfRawData;
        const DWORD ch = sec[i].Characteristics;
        if (ch & IMAGE_SCN_MEM_EXECUTE) {
            if (s < lo) lo = s;
            if (s + sz > hi) hi = s + sz;
        } else if (!ro && !(ch & IMAGE_SCN_MEM_WRITE) && (ch & IMAGE_SCN_MEM_READ) && sz &&
                   memcmp(sec[i].Name, ".rdata", 6) == 0) {
            DWORD old;
            if (!VirtualProtect((void*)s, sz, PAGE_READWRITE, &old))
                fprintf(stderr, "fe9: read-only section %#lx (+%#lx) stays read-only (error %lu)\n", (unsigned long)s,
                        (unsigned long)sz, (unsigned long)GetLastError());
        }
    }
    if (lo < hi) fe9_text_lo = lo, fe9_text_hi = hi;
}
#elif defined(FE9_LOWWIN)
/* Linux: the regions are mapped at their GameCube addresses (window at 0, MAP_FIXED_NOREPLACE
   never replaces an existing mapping); MEM1 and its uncached mirror share one memfd */
static void linuxAllocRegion(uint32_t lo, uint32_t hi, const char* label) {
    void* want = (void*)(fe9_win + lo);
    void* p = mmap(want, (size_t)(hi - lo), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE | MAP_NORESERVE, -1, 0);
    if (p != want) {
        fprintf(stderr, "fe9: cannot map %s at %p (%u bytes): got %p (%s)\n", label, want, hi - lo, p, strerror(errno));
        exit(1);
    }
}
static void linuxMapMirror(uint32_t cached, uint32_t uncached, uint32_t size, const char* label) {
    int fd = memfd_create(label, MFD_CLOEXEC);
    if (fd < 0 || ftruncate(fd, size) != 0) {
        fprintf(stderr, "fe9: memfd for %s failed (%s)\n", label, strerror(errno));
        exit(1);
    }
    for (uint32_t at : {cached, uncached}) {
        void* want = (void*)(fe9_win + at);
        void* p = mmap(want, size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0);
        if (p != want) {
            fprintf(stderr, "fe9: cannot map %s at %p: got %p (%s)\n", label, want, p, strerror(errno));
            exit(1);
        }
    }
    close(fd);
}
/* string literals and constants writable, as in the GameCube .data: the file manager lower-cases
   names in place (fn_8005D330 on "Mess/videomode.m"); the macOS build moves __cstring to __DATA */
static int rodataWritable(struct dl_phdr_info* info, size_t, void*) {
    if (info->dlpi_name && info->dlpi_name[0]) return 1;   /* the executable comes first */
    for (int i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr)& ph = info->dlpi_phdr[i];
        if (ph.p_type != PT_LOAD || (ph.p_flags & (PF_X | PF_W))) continue;
        uintptr_t lo = (info->dlpi_addr + ph.p_vaddr) & ~(uintptr_t)4095;
        uintptr_t hi = (info->dlpi_addr + ph.p_vaddr + ph.p_memsz + 4095) & ~(uintptr_t)4095;
        if (mprotect((void*)lo, hi - lo, PROT_READ | PROT_WRITE))
            fprintf(stderr, "fe9: read-only segment %#lx-%#lx stays read-only (%s)\n", (unsigned long)lo, (unsigned long)hi, strerror(errno));
    }
    return 1;
}
extern char __executable_start[], etext[];
#else
static void commit(uint32_t lo, uint32_t hi) {
    if (mprotect((void*)(fe9_win + lo), hi - lo, PROT_READ | PROT_WRITE)) {
        perror("fe9: mprotect");
        exit(1);
    }
}
#endif
static void wr32(uint32_t a, uint32_t v) { *(uint32_t*)(fe9_win + a) = v; }   /* native order */

static int cmpHost(const void* a, const void* b) {
    uintptr_t x = (uintptr_t)((const fe9_fn_ent*)a)->fn, y = (uintptr_t)((const fe9_fn_ent*)b)->fn;
    return x < y ? -1 : x > y;
}

#if defined(FE9_LOWWIN) && defined(_WIN32)
/* the regions, once: main() calls this before anything else. The disc dialog of the first start
   loads the shell's DLLs, whose memory may otherwise land on these addresses. */
extern "C" void fe9_host_reserve(void) {
    static bool done;
    if (done) return;
    done = true;
    fe9_win = FE9_WIN_BASE;
    winAllocRegion(FE9_HOSTMEM_LO, FE9_HOSTMEM_HI, "HOSTMEM");
    winAllocRegion(FE9_WIDE_LO, FE9_WIDE_HI, "WIDE");
    winMapMirror(FE9_MEM1_LO, 0xC0000000u, FE9_MEM1_HI - FE9_MEM1_LO, "MEM1");
}
#endif

/* The 4 GB window at FE9_WIN_BASE (RD docs/port/P3_BOOT.md 1): reserved with a hint (never
   MAP_FIXED, which could replace an existing mapping) and checked. Committed: host memory,
   MEM1 (low memory, DOL data, arena), widened statics. */
void fe9_host_init(void) {
#if defined(FE9_LOWWIN) && defined(_WIN32)
    winImageSections();
    fe9_host_reserve();
#elif defined(FE9_LOWWIN)
    fe9_text_lo = (uintptr_t)__executable_start;   /* the executable's code (linked at 0x40000000) */
    fe9_text_hi = (uintptr_t)etext;
    fe9_win = FE9_WIN_BASE;
    linuxAllocRegion(FE9_HOSTMEM_LO, FE9_HOSTMEM_HI, "HOSTMEM");
    linuxAllocRegion(FE9_WIDE_LO, FE9_WIDE_HI, "WIDE");
    /* MEM1 (with the mod extension up to FE9_MEM1_HI) and its uncached mirror 0xC0000000 */
    linuxMapMirror(FE9_MEM1_LO, 0xC0000000u, FE9_MEM1_HI - FE9_MEM1_LO, "fe9-mem1");
    if (!getenv("FE9_RODATA_RO")) dl_iterate_phdr(rodataWritable, NULL);
#else
    const uintptr_t G4 = 0x100000000ull;
    void* r = mmap((void*)FE9_WIN_BASE, G4, PROT_NONE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if (r != (void*)FE9_WIN_BASE) {
        fprintf(stderr, "fe9: cannot reserve the game window at %#llx (got %p)\n", FE9_WIN_BASE, r);
        exit(1);
    }
    fe9_win = (uintptr_t)r;
    aliasImage();
    commit(FE9_HOSTMEM_LO, FE9_HOSTMEM_HI);
    commit(FE9_MEM1_LO, FE9_MEM1_HI);
    commit(FE9_WIDE_LO, FE9_WIDE_HI);
#endif
    sBump = (uint8_t*)FE9_WII(FE9_HOSTMEM_LO);
    sBumpEnd = (uint8_t*)FE9_WII(FE9_HOSTMEM_HI);
    /* __init_data: static data templates -> their window addresses (bss stays zero) */
    int nimg = 0;
    for (const fe9_win_image* im = fe9_win_images; im->size; im++, nimg++)
        memcpy(FE9_WII(im->addr), im->src, im->size);
    /* pointer words of GameCube-layout data that point at host-defined C data */
    for (const fe9_win_fixup* fx = fe9_win_fixups; fx->addr; fx++)
        *(uint32_t*)FE9_WII(fx->addr) = fe9_c32_slow(fx->p);
    if (fe9_fn_count) {
        sFnByHost = (fe9_fn_ent*)malloc(sizeof(fe9_fn_ent) * fe9_fn_count);
        memcpy(sFnByHost, fe9_fn_table, sizeof(fe9_fn_ent) * fe9_fn_count);
        qsort(sFnByHost, fe9_fn_count, sizeof(fe9_fn_ent), cmpHost);
    }
    /* OS low memory globals (OSInit / boot ROM values of a retail GameCube; native byte
       order: read by host-compiled code) */
    wr32(0x80000028, 0x01800000);           /* physical memory size: 24 MB */
    wr32(0x8000002C, 0x00000003);           /* console type: retail (HW2 production board) */
    wr32(0x80000030, FE9_MEM1_ARENA_LO);    /* arena lo */
    wr32(0x80000034, FE9_MEM1_ARENA_HI);    /* arena hi */
    wr32(0x800000F0, 0x01800000);           /* simulated memory size */
    wr32(0x800000F8, 162000000);            /* bus clock */
    wr32(0x800000FC, 486000000);            /* CPU clock */
    fe9_locks_init();
    if (getenv("FE9_TRACE_INIT"))
        fprintf(stderr, "fe9: %d static data images copied, %u function handles\n", nimg, fe9_fn_count);
    fe9_crash_handlers();
}

/* the crash handler for the fatal signals; called again after Aurora's initialisation
   (gx_aurora.cpp: SDL / Dawn install their own) */
void fe9_crash_handlers(void) {
    if (getenv("FE9_NO_CRASH_HANDLER")) return;   /* sanitizer builds report on their own */
    {
        static bool reportInit;
        if (!reportInit) {
            reportInit = true;
            fe9_crash_init();
        }
    }
#ifdef _WIN32
    /* a vectored handler stays first whatever SDL / Dawn install later (filters, signal()) */
    if (!sCrashSet) {
        sCrashSet = true;
        AddVectoredExceptionHandler(1, vehHandler);
    }
    signal(SIGABRT, abortHandler);
    return;
#else
    {   /* report a replaced handler (the first time each) */
        static bool told[32];
        static const int chk[] = {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGTRAP, SIGABRT};
        for (int sg : chk) {
            struct sigaction cur;
            sigaction(sg, NULL, &cur);
            if (sCrashSet && cur.sa_sigaction != crash && !told[sg]) {
                told[sg] = true;
                fprintf(stderr, "fe9: the handler of signal %d was replaced (%p, flags %#x); reinstalled\n", sg,
                        (void*)cur.sa_handler, cur.sa_flags);
            }
        }
        sigset_t blocked;
        pthread_sigmask(SIG_BLOCK, NULL, &blocked);
        if (sigismember(&blocked, SIGABRT) && !told[0]) {
            told[0] = true;
            fprintf(stderr, "fe9: SIGABRT is blocked in this thread\n");
        }
    }
    sCrashSet = true;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = crash;
    sa.sa_flags = SA_SIGINFO;
#ifdef FE9_LOWWIN
    sa.sa_flags |= SA_NODEFER;   /* a fault inside the emulation of a fault still reaches the handler */
#endif
    static const int sigs[] = {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGTRAP, SIGABRT};
    for (int sg : sigs) {
        struct sigaction old;
        sigaction(sg, &sa, &old);
        if (old.sa_sigaction != crash && old.sa_handler != SIG_DFL && getenv("FE9_TRACE_INIT"))
            fprintf(stderr, "fe9: signal %d had another handler (%p), replaced\n", sg, (void*)old.sa_handler);
    }
#endif
}

void fe9_locks_init(void) {}   /* P3: lock objects of game statics constructed natively */

void* fe9_alloc(size_t size, size_t align) {
    if (align < 32) align = 32;
    uintptr_t p = ((uintptr_t)sBump + align - 1) & ~(uintptr_t)(align - 1);
    if (p + size > (uintptr_t)sBumpEnd) {
        fprintf(stderr, "fe9: window host memory full\n");
        abort();
    }
    sBump = (uint8_t*)(p + size);
    memset((void*)p, 0, size);
    return (void*)p;
}

/* host functions the port puts into game tables (mods: a map menu entry's vtable), under odd
   addresses inside .text that no game function has */
static struct { uint32_t wii; void* fn; } sExtraFn[32];
static int sExtraFnN;
uint32_t fe9_fn_register(void* fn) {
    for (int i = 0; i < sExtraFnN; i++)
        if (sExtraFn[i].fn == fn) return sExtraFn[i].wii;
    if (sExtraFnN == 32) abort();
    uint32_t wii = 0x80003101u + 4u * (uint32_t)sExtraFnN;
    sExtraFn[sExtraFnN++] = {wii, fn};
    return wii;
}

/* handle table: GameCube function address <-> host function */
uint32_t fe9_fn2wii(const void* fn) {
    for (int i = 0; i < sExtraFnN; i++)
        if (sExtraFn[i].fn == fn) return sExtraFn[i].wii;
    if (!sFnByHost) return 0;
    size_t lo = 0, hi = fe9_fn_count;
    while (lo < hi) {
        size_t m = (lo + hi) / 2;
        if ((uintptr_t)sFnByHost[m].fn < (uintptr_t)fn) lo = m + 1; else hi = m;
    }
    return lo < fe9_fn_count && sFnByHost[lo].fn == fn ? sFnByHost[lo].wii : 0;
}
void* fe9_wii2fn(uint32_t wii) {
    size_t lo = 0, hi = fe9_fn_count;
    while (lo < hi) {
        size_t m = (lo + hi) / 2;
        if (fe9_fn_table[m].wii < wii) lo = m + 1; else hi = m;
    }
    if (lo < fe9_fn_count && fe9_fn_table[lo].wii == wii) return fe9_fn_table[lo].fn;
    for (int i = 0; i < sExtraFnN; i++)
        if (sExtraFn[i].wii == wii) return sExtraFn[i].fn;
    fprintf(stderr, "fe9: no host function for GameCube code address %#x\n", wii);
    return NULL;
}

/* pointer -> 32-bit game value for what fe9_c32 cannot do inline. P2: window addresses and
   function handles only (the data alias of host globals and interned string literals are P3). */
uint32_t fe9_c32_slow(const void* p) {
    uintptr_t a = (uintptr_t)p;
#ifdef FE9_LOWWIN
    /* host functions sit below 4 GB too: their GameCube handle first */
    if (a >= fe9_text_lo && a < fe9_text_hi) {
        uint32_t h = fe9_fn2wii(p);
        if (h) return h;
    }
#endif
    if ((a >> 32) == 0 || ((a >> 32) == 0xFFFFFFFFu && (uint32_t)a >= 0x80000000u))
        return (uint32_t)a;   /* already a 32-bit value (sign- or zero-extended game address, integer) */
    if (fe9_win && a - fe9_win < 0x100000000ull) return (uint32_t)(a - fe9_win);
    uint32_t h = fe9_fn2wii(p);
    if (!h && sImgHi && a - sImgLo < sImgHi - sImgLo) return (uint32_t)a;   /* image alias */
    if (!h) fe9_p32_fail(p);
    return h;
}

/* pooled data access (MWCC addresses several objects of a unit through one base): map
   base+off through the GameCube addresses (fe9_data_table, gen_data.py) */
void* fe9_pool(const void* base, unsigned off) {
    const uint32_t w = (uint32_t)((uintptr_t)base - fe9_win);
    uint32_t a = 0;
    for (unsigned i = 0; i < fe9_data_count; i++)
        if (fe9_data_table[i].win == w) { a = fe9_data_table[i].wii + off; break; }
    if (!a) return (char*)base + off;
    size_t lo = 0, hi = fe9_data_count;
    while (lo < hi) {   /* last entry with wii <= a */
        size_t m = (lo + hi) / 2;
        if (fe9_data_table[m].wii <= a) lo = m + 1; else hi = m;
    }
    if (lo == 0) return (char*)base + off;
    const fe9_data_ent& e = fe9_data_table[lo - 1];
    if (a >= e.wii + e.size) return (char*)base + off;
    return (void*)(fe9_win + e.win + (a - e.wii));
}

/* files root (dvd_dol.cpp reads the FST from <root>/../sys) */
static const char* sFilesRoot = "orig/GFEE01/files";
void fe9_dvd_set_root(const char* files);
void fe9_set_files_root(const char* dir) { sFilesRoot = dir; fe9_dvd_set_root(dir); }
const char* fe9_files_root(void) { return sFilesRoot; }

/* ---- OS arena (OSArena.c behaviour, values from fe9/host.h) ---- */
static void* sArenaLo = FE9_WII(FE9_MEM1_ARENA_LO);
static void* sArenaHi = FE9_WII(FE9_MEM1_ARENA_HI);
void* OSGetArenaLo(void) { return sArenaLo; }
/* a mod that needs more game memory (battle models on the map: bigger skeletons, meshes and
   textures per unit) raises the arena top into the committed space above MEM1 */
extern "C" __attribute__((weak)) uint32_t fe9_mod_arena_extra(void);
void* OSGetArenaHi(void) {
    static bool once;
    if (!once) {
        once = true;
        uint32_t extra = fe9_mod_arena_extra ? fe9_mod_arena_extra() : 0;
        if (sArenaHi == FE9_WII(FE9_MEM1_ARENA_HI) && extra) {
            if (extra > FE9_MEM1_HI - 0x00100000u - FE9_MEM1_ARENA_HI) extra = FE9_MEM1_HI - 0x00100000u - FE9_MEM1_ARENA_HI;
            sArenaHi = FE9_WII(FE9_MEM1_ARENA_HI + extra);
            fprintf(stderr, "fe9: arena top raised by %#x for mods\n", extra);
        }
    }
    return sArenaHi;
}
void OSSetArenaLo(void* p) {
    sArenaLo = fe9_wptr(p);
    if (getenv("FE9_TRACE_ARENA")) fprintf(stderr, "fe9: OSSetArenaLo(%p) from %p\n", p, __builtin_return_address(0));
}
void OSSetArenaHi(void* p) {
    sArenaHi = fe9_wptr(p);
    if (getenv("FE9_TRACE_ARENA")) fprintf(stderr, "fe9: OSSetArenaHi(%p) from %p\n", p, __builtin_return_address(0));
}

/* ---- MWCC runtime array helpers (Runtime/NMWException.cp, global_destructor_chain.c) ----
   MWCC constructor/destructor pointers take (object, flag): ctor flag 1, dtor flag -1.
   __construct_new_array block layout: [0] element size, [1] count (16-byte header). */
typedef void* (*fe9_ctordtor)(void*, short);
void* __construct_new_array(void* block, fe9_ctordtor ctor, fe9_ctordtor dtor, uint32_t size, uint32_t n) {
    (void)dtor;
    if (!block) return NULL;
    ((uint32_t*)block)[0] = size;
    ((uint32_t*)block)[1] = n;
    uint8_t* p = (uint8_t*)block + 0x10;
    if (ctor)
        for (uint32_t i = 0; i < n; i++) ctor(p + i * size, 1);
    return p;
}
void __construct_array(void* p, fe9_ctordtor ctor, fe9_ctordtor dtor, uint32_t size, uint32_t n) {
    (void)dtor;
    p = fe9_wptr(p);
    if (ctor)
        for (uint32_t i = 0; i < n; i++) ctor((uint8_t*)p + i * size, 1);
}
void __destroy_arr(void* p, fe9_ctordtor dtor, uint32_t size, uint32_t n) {
    if (dtor)
        for (uint32_t i = n; i-- > 0;) dtor((uint8_t*)p + i * size, -1);
}
/* static objects are never destroyed on the host (the GameCube never runs the chain either) */
void __register_global_object(void* obj, void* dtor, void* node) { (void)obj; (void)dtor; (void)node; }

} /* extern "C" */
