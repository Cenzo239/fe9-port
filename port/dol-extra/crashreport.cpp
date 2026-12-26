/* Crash reports and the crash dialog (docs/port/CRASH.md), taken over from the FE10 port's
   port/rvl-extra/crashreport.cpp (Enzo, 2026-12-20).

   When the game hits a fault the port cannot handle (os_min.cpp crash() / vehHandler: a fault
   that emulateHw, the pointer rebase or the x64 emulation do not resolve), this file
     - writes a report folder <user dir>/crash_reports/<start time>_<n>/ with report.txt
       (what happened, code site with fn_ names, call chain, chapter/turn/frame, registers, the
       last log lines) and, for a fatal crash in an interactive run, mem1.bin (GameCube MEM1
       dump), a copy of the saves (card_a/) and settings.ini;
     - shows an alert with the reason and the report path instead of the window just
       vanishing (macOS: CFUserNotification, Linux: SDL message box, Windows: message box; the
       game binary run again as `fe9_host --fe9-crash-dialog ...`). Its "Report on GitHub" opens a
       prepared issue in the browser (crashissue.h); the game itself sends nothing;
     - macOS and Linux: for a plain data access through a bad pointer (a load or store in game
       code: the classic 32-bit value used as a pointer) or a call through a bad function
       pointer, asks whether to try to continue: the access is skipped (a load gives 0, a store
       is dropped, the call returns 0) and an on-screen warning stays up (mods.cpp crashBadge).
       Everything else (abort, trap, a fault inside a system library, an instruction it cannot
       decode) is fatal. Windows: every such fault is fatal.

   Nothing here runs unless such a fault happens; the only work at start is the log tee
   (interactive runs) that keeps the last log lines for the report.

   Interactive = no automation variable set (FE9_RUN_SECONDS, FE9_QUIT_FRAME, FE9_PAD_SCRIPT,
   FE9_PAD_CTL, FE9_INPUT_SIM, FE9_SHOT, FE9_SET_AT, ..., FE9_GFX=offscreen / off);
   FE9_CRASH_DIALOG=0/1 overrides. Non-interactive runs (tests) keep the old behaviour:
   the log output and exit code are unchanged, only report.txt is written in addition.
   FE9_CRASH_CONTINUE=1 continues a continuable fault without asking (tests);
   FE9_CRASH_TEST=FRAME:KIND provokes one (read, write, null, call, abort, smash). */
#include "fe9/mods.h"
#include "crashissue.h"

extern "C" const char* fe9_user_dir(void);   /* app_mac.cpp */
extern "C" const char* fe9_card_dir(void);   /* card_dol.cpp: the memory card folder */
extern "C" void __stack_chk_fail(void);      /* os_dol.cpp */

/* the return address into the function whose stack guard was overwritten (os_dol.cpp
   __stack_chk_fail, which then calls abort()) */
static void* gSmashed;
extern "C" void fe9_crash_smashed(void* ra) { gSmashed = (char*)ra - 1; }   /* the call is the function's last instruction: ra itself is the next function */

/* The alert process, "Report on GitHub": writes DIR/report_public.txt and returns the address of
   the prepared issue. Not in the crashed game: this one is healthy and may use the heap. */
static std::string prepareIssue(const std::string& dir, const std::string& system, const std::vector<std::string>& names) {
    std::string text;
    if (!dir.empty())
        if (FILE* f = fopen((dir + "/report.txt").c_str(), "rb")) {
            char b[4096];
            size_t n;
            while ((n = fread(b, 1, sizeof b, f)) > 0) text.append(b, n);
            fclose(f);
        }
    const std::string pub = crashissue::publicReport(text, system, names);
    bool written = false;
    if (!text.empty())
        if (FILE* f = fopen((dir + "/report_public.txt").c_str(), "wb")) {
            written = fwrite(pub.data(), 1, pub.size(), f) == pub.size();
            written = fclose(f) == 0 && written;
        }
    return crashissue::issueUrl(pub, system, names, written);
}

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <direct.h>
#include <fcntl.h>
#include <io.h>
#include <shellapi.h>
#include <dlfcn.h>   /* port/include/win: the executable's own symbols (win_posix.cpp) */
#include <signal.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#include <atomic>
#include <filesystem>
#include <mutex>
#include <string>

extern "C" {
extern uintptr_t fe9_win;
extern uint8_t lbl_80330708[];   /* game state: +0x10 chapter, +0x11 phase side, +0x12 turn (s16) */
}

/* not time(): the game has a data object named `time` (0x80368760) that the link binds */
static time_t nowSec() {
    struct timespec rt;
    clock_gettime(CLOCK_REALTIME, &rt);
    return rt.tv_sec;
}

namespace {
namespace fs = std::filesystem;
char gDir[1024];
char gSession[40];
char gNand[1024];
char gUser[1024];
char gExe[1024];
bool gReady, gInteractive, gAutoContinue;
time_t gStart;
std::atomic<int> gFrame{0};
std::atomic<int> gRecovered{0};
std::atomic<unsigned long> gSkipped{0};
std::atomic<int> gNewAt{-1};
char gLastReport[1200];
int gReports;
std::mutex gCrashMu;
thread_local int tDepth;

bool safeRead(uintptr_t a, void* out, size_t n) {
    if (!a || !out || !n) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery((LPCVOID)a, &mbi, sizeof mbi)) return false;
    if (mbi.State != MEM_COMMIT) return false;
    DWORD prot = mbi.Protect & 0xFFu;
    if (prot == PAGE_NOACCESS || (mbi.Protect & PAGE_GUARD)) return false;
    uintptr_t regionEnd = (uintptr_t)mbi.BaseAddress + mbi.RegionSize;
    if (a + n > regionEnd) return false;
    memcpy(out, (const void*)a, n);
    return true;
}

const char* excName(int code) {
    switch ((DWORD)code) {
    case EXCEPTION_ACCESS_VIOLATION: return "EXCEPTION_ACCESS_VIOLATION";
    case EXCEPTION_ILLEGAL_INSTRUCTION: return "EXCEPTION_ILLEGAL_INSTRUCTION";
    case EXCEPTION_BREAKPOINT: return "EXCEPTION_BREAKPOINT";
    case EXCEPTION_INT_DIVIDE_BY_ZERO: return "EXCEPTION_INT_DIVIDE_BY_ZERO";
    case EXCEPTION_FLT_DIVIDE_BY_ZERO: return "EXCEPTION_FLT_DIVIDE_BY_ZERO";
    case EXCEPTION_STACK_OVERFLOW: return "EXCEPTION_STACK_OVERFLOW";
    case SIGSEGV: return "SIGSEGV";
    case SIGILL: return "SIGILL";
    case SIGFPE: return "SIGFPE";
    case SIGABRT: return "SIGABRT";
    }
    return "exception";
}

void classify(char* b, size_t n, int sig, uintptr_t a, uintptr_t pc, DWORD exCode) {
    if (sig == SIGABRT && gSmashed) { snprintf(b, n, "a function wrote past the end of a local buffer (stack overrun)"); return; }
    if (sig == SIGABRT) { snprintf(b, n, "the port stopped on an internal check (abort)"); return; }
    if (sig == SIGILL || exCode == EXCEPTION_ILLEGAL_INSTRUCTION || exCode == EXCEPTION_BREAKPOINT) {
        snprintf(b, n, "a trap / illegal instruction (code %#lx)", (unsigned long)exCode);
        return;
    }
    if (sig == SIGFPE || exCode == EXCEPTION_INT_DIVIDE_BY_ZERO || exCode == EXCEPTION_FLT_DIVIDE_BY_ZERO) {
        snprintf(b, n, "an arithmetic error (code %#lx)", (unsigned long)exCode);
        return;
    }
    if (exCode == EXCEPTION_STACK_OVERFLOW) {
        snprintf(b, n, "stack overflow");
        return;
    }
    if (a && a == pc) { snprintf(b, n, "a call through a bad function pointer (%#llx)", (unsigned long long)a); return; }
    if (a < 0x10000) { snprintf(b, n, "a NULL pointer access (address %#llx)", (unsigned long long)a); return; }
    if (a >= fe9_win && a - fe9_win < 0x100000000ull)   /* always the case of a 32-bit value on Windows, window base 0 */
        snprintf(b, n, "a bad game pointer: GameCube address %#x is not mapped (garbage or uninitialised 32-bit value used as a pointer)",
                 (unsigned)(a - fe9_win));
    else if ((a >> 32) == 0xFFFFFFFFu)
        snprintf(b, n, "a sign-extended 32-bit value %#llx used as a pointer", (unsigned long long)a);
    else
        snprintf(b, n, "an invalid host pointer %#llx", (unsigned long long)a);
}

/* Log tee (a person plays): stderr -> pipe -> the old stderr + a ring for the report + last_run.log.
   The console of a double-clicked game closes with it, and its messages were lost. */
int gOrigErr = -1, gPipeR = -1, gLogFd = -1;
constexpr size_t kRing = 128 * 1024;
char gRing[kRing];
std::atomic<uint64_t> gRingPos{0};
std::atomic<size_t> gLogBytes{0};
void pump(const char* b, int n) {
    if (gOrigErr >= 0) (void)_write(gOrigErr, b, n);
    uint64_t p = gRingPos.fetch_add(n);
    for (int i = 0; i < n; i++) gRing[(p + i) % kRing] = b[i];
    if (gLogFd >= 0 && gLogBytes.fetch_add(n) < (64u << 20)) (void)_write(gLogFd, b, n);
}
/* drain() writes this byte behind the messages; the tee thread counts it and leaves it out */
constexpr char kMark = 1;
std::atomic<int> gMarks{0};
DWORD WINAPI teeMain(LPVOID) {
    char b[4096];
    int n;
    while ((n = _read(gPipeR, b, sizeof b)) > 0) {
        int from = 0;
        for (int i = 0; i < n; i++) {
            if (b[i] != kMark) continue;
            if (i > from) pump(b + from, i - from);
            from = i + 1;
            gMarks++;
        }
        if (n > from) pump(b + from, n - from);
    }
    return 0;
}
void startTee() {
    int p[2];
    if (_pipe(p, 1 << 16, _O_BINARY | _O_NOINHERIT)) return;
    char lp[1100];
    std::error_code ec;
    fs::create_directories(gUser, ec);
    snprintf(lp, sizeof lp, "%s\\last_run.log", gUser);
    gLogFd = _open(lp, _O_WRONLY | _O_CREAT | _O_TRUNC | _O_BINARY | _O_NOINHERIT, _S_IREAD | _S_IWRITE);
    gOrigErr = _dup(2);   /* -1 without a console */
    gPipeR = p[0];
    fflush(stderr);
    HANDLE t = _dup2(p[1], 2) == 0 ? CreateThread(nullptr, 0, teeMain, nullptr, 0, nullptr) : nullptr;
    _close(p[1]);
    if (t) CloseHandle(t);
    else if (gOrigErr >= 0) _dup2(gOrigErr, 2);
    setvbuf(stderr, nullptr, _IONBF, 0);
}
/* before the report: give the tee thread time to take what is still in the pipe (500 ms at most).
   Not PeekNamedPipe: Windows makes it wait for the tee thread's pending read of the same pipe, the
   crashed game hung here without a report or an alert. */
void drain() {
    if (gPipeR < 0) return;
    fflush(stderr);
    int seen = gMarks.load();
    if (_write(2, &kMark, 1) != 1) return;
    for (int i = 0; i < 100 && gMarks.load() == seen; i++) Sleep(5);
}
void writeLogTail(FILE* f, int lines) {
    uint64_t end = gRingPos.load(), start = end > kRing ? end - kRing : 0, p = end;
    if (end == start) return;
    for (int n = 0; p > start; p--)
        if (gRing[(p - 1) % kRing] == '\n' && ++n > lines) break;
    fprintf(f, "\nLast log lines\n--------------\n");
    for (; p < end; p++) fputc(gRing[p % kRing], f);
}

/* The alert is this program run again (fe9_crash_dialog_main): a message box opened by the game
   thread came back at once, unseen. MESSAGE and DIR hold no double quote. */
bool spawnDialog(const char* title, const char* msg, const char* dir) {
    std::string cmd = std::string("\"") + gExe + "\" --fe9-crash-dialog fatal \"" + title + "\" \"" + msg + "\" \"" + dir + "\"";
    STARTUPINFOA si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessA(gExe, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) return false;
    AllowSetForegroundWindow(pi.dwProcessId);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}

/* "fn_800A7528+0xac" from the executable's COFF symbols (win_posix.cpp; the release keeps them),
   "ucrtbase.dll+0x1234" in a library: a file name only, never its folder */
void symName(char* b, size_t n, uintptr_t pc) {
    Dl_info di{};
    if (pc && dladdr((void*)pc, &di) && di.dli_sname && di.dli_saddr) {
        snprintf(b, n, "%s+%#llx", di.dli_sname, (unsigned long long)(pc - (uintptr_t)di.dli_saddr));
        return;
    }
    HMODULE m = nullptr;
    char p[MAX_PATH];
    if (pc && GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                 (LPCSTR)pc, &m) && GetModuleFileNameA(m, p, sizeof p)) {
        const char* s = strrchr(p, '\\');
        const char* s2 = strrchr(p, '/');
        if (s2 > s) s = s2;
        snprintf(b, n, "%s+%#llx", s ? s + 1 : p, (unsigned long long)(pc - (uintptr_t)m));
        return;
    }
    snprintf(b, n, "%#llx", (unsigned long long)pc);
}

FILE* openReport(char* dir, size_t n) {
    if (!gReady || gReports >= 30) return nullptr;
    std::error_code ec;
    fs::create_directories(gDir, ec);
    for (int k = 0; k < 100; k++) {
        snprintf(dir, n, "%s\\%s_%d", gDir, gSession, ++gReports);
        if (_mkdir(dir) != 0) continue;
        char p[1200];
        snprintf(p, sizeof p, "%s\\report.txt", dir);
        FILE* f = fopen(p, "wb");
        if (f) return f;
    }
    dir[0] = 0;   /* no folder: the caller says "not written" */
    return nullptr;
}

void dumpMem1(const char* dir) {
    char p[1200];   /* fe9_win is 0 on Windows: GameCube addresses are host addresses */
    snprintf(p, sizeof p, "%s\\mem1.bin", dir);
    FILE* f = fopen(p, "wb");
    if (!f) return;
    const uint8_t* base = (const uint8_t*)(fe9_win + 0x80000000u);
    const size_t total = 0x01800000u;
    uint8_t zero[4096]{};
    for (size_t off = 0; off < total; off += sizeof zero) {
        uint8_t buf[4096];
        if (safeRead((uintptr_t)(base + off), buf, sizeof buf)) fwrite(buf, 1, sizeof buf, f);
        else fwrite(zero, 1, sizeof zero, f);
    }
    fclose(f);
}

void copyExtras(const char* dir) {
    std::error_code ec;
    if (gNand[0] && fs::is_directory(gNand, ec)) {
        fs::copy(gNand, fs::path(dir) / "card_a",
                 fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
    }
    fs::path ini = fs::path(gUser) / "settings.ini";
    if (fs::is_regular_file(ini, ec)) {
        fs::copy_file(ini, fs::path(dir) / "settings.ini", fs::copy_options::overwrite_existing, ec);
    }
}

void writeReport(FILE* f, int sig, const EXCEPTION_RECORD* er, const CONTEXT* c, const char* what, const char* outcome) {
    DWORD exCode = er ? er->ExceptionCode : (DWORD)sig;
    uintptr_t faultAddr = 0;
    if (er) {
        if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2)
            faultAddr = (uintptr_t)er->ExceptionInformation[1];
        else
            faultAddr = (uintptr_t)er->ExceptionAddress;
    }
#if defined(_M_X64) || defined(__x86_64__)
    uintptr_t pc = c ? (uintptr_t)c->Rip : (er ? (uintptr_t)er->ExceptionAddress : 0);
#else
    uintptr_t pc = er ? (uintptr_t)er->ExceptionAddress : 0;
#endif
    fprintf(f, "Fire Emblem: Path of Radiance (native port, Win64) - crash report\n");
    fprintf(f, "================================================================\n\n");
    fprintf(f, "What happened: %s\n", what);
    fprintf(f, "Outcome:       %s\n\n", outcome);
    fprintf(f, "Signal/Code:   %#lx (%s), fault address %#llx\n",
            (unsigned long)exCode, excName((int)exCode), (unsigned long long)faultAddr);
    fprintf(f, "PC:            %#llx\n", (unsigned long long)pc);
    fprintf(f, "Program:       %s\n", gExe);
    struct stat st;
    if (gExe[0] && stat(gExe, &st) == 0)
        fprintf(f, "Build time:    %lld (unix time of the executable)\n", (long long)st.st_mtime);
    fprintf(f, "Session:       started %s, %lld s ago\n\n", gSession, (long long)(nowSec() - gStart));

    fprintf(f, "Game state\n----------\n");
    uint8_t gd[0x16]{};
    if (safeRead((uintptr_t)lbl_80330708, gd, sizeof gd)) {
        int16_t turn = 0;
        memcpy(&turn, gd + 0x12, 2);
        fprintf(f, "frame %d, chapter id %u, turn %d, phase %u (0 player, 1 enemy, 2 other)\n",
                gFrame.load(), gd[0x10], (int)turn, gd[0x11]);
    } else {
        fprintf(f, "frame %d (GameData not readable)\n", gFrame.load());
    }
    fprintf(f, "recovered faults so far this session: %d sites, %lu skipped accesses\n\n",
            gRecovered.load(), gSkipped.load());

    fprintf(f, "Handler backtrace\n-----------------\n");
    void* bt[64];
    USHORT nb = CaptureStackBackTrace(0, 64, bt, nullptr);
    for (USHORT i = 0; i < nb; i++) {
        char s[300];
        symName(s, sizeof s, (uintptr_t)bt[i]);
        fprintf(f, "  #%-2u %s (%p)\n", (unsigned)i, s, bt[i]);
    }

#if defined(_M_X64) || defined(__x86_64__)
    if (c) {
        fprintf(f, "\nRegisters\n---------\n");
        fprintf(f, "rip %016llx rsp %016llx rbp %016llx efl %08lx\n",
                (unsigned long long)c->Rip, (unsigned long long)c->Rsp, (unsigned long long)c->Rbp, (unsigned long)c->EFlags);
        fprintf(f, "rax %016llx rbx %016llx rcx %016llx rdx %016llx\n",
                (unsigned long long)c->Rax, (unsigned long long)c->Rbx, (unsigned long long)c->Rcx, (unsigned long long)c->Rdx);
        fprintf(f, "rsi %016llx rdi %016llx r8  %016llx r9  %016llx\n",
                (unsigned long long)c->Rsi, (unsigned long long)c->Rdi, (unsigned long long)c->R8, (unsigned long long)c->R9);
        fprintf(f, "r10 %016llx r11 %016llx r12 %016llx r13 %016llx\n",
                (unsigned long long)c->R10, (unsigned long long)c->R11, (unsigned long long)c->R12, (unsigned long long)c->R13);
        fprintf(f, "r14 %016llx r15 %016llx\n",
                (unsigned long long)c->R14, (unsigned long long)c->R15);
    }
#endif
    fprintf(f, "window base %#llx\n", (unsigned long long)fe9_win);
    writeLogTail(f, 200);
}
/* a test or script drives this run: no alert, no continue, no log tee */
bool automatedRun() {
    static const char* const autoVars[] = {"FE9_RUN_SECONDS", "FE9_QUIT_FRAME", "FE9_PAD_SCRIPT", "FE9_PAD_CTL", "FE9_INPUT_SIM",
                                           "FE9_VPAD_PRESS", "FE9_SHOT", "FE9_SET_AT", "FE9_TEX_FLIP", "FE9_MODBUILD_AUTO"};
    for (const char* v : autoVars)
        if (getenv(v)) return true;
    const char* g = getenv("FE9_GFX");
    return g && (!strncmp(g, "offscreen", 9) || !strcmp(g, "off"));
}
}  // namespace

extern "C" {

void fe9_crash_init(void) {
    gStart = nowSec();
    struct tm tmv{};
    localtime_s(&tmv, &gStart);
    strftime(gSession, sizeof gSession, "%Y-%m-%d_%H-%M-%S", &tmv);
    snprintf(gUser, sizeof gUser, "%s", fe9_user_dir());
    snprintf(gDir, sizeof gDir, "%s\\crash_reports", gUser);
    snprintf(gNand, sizeof gNand, "%s", fe9_card_dir());
    if (!GetModuleFileNameA(nullptr, gExe, sizeof gExe)) gExe[0] = 0;
    gInteractive = !automatedRun();
    if (const char* e = getenv("FE9_CRASH_DIALOG")) gInteractive = atoi(e) != 0;
    gAutoContinue = getenv("FE9_CRASH_CONTINUE") && atoi(getenv("FE9_CRASH_CONTINUE"));
    gReady = true;
    if (gInteractive && !getenv("FE9_NO_LOG_TEE")) startTee();
}

__attribute__((noinline)) void fe9_crash_test(const char* kind) {
    /* an unmapped address below 4 GB: 0x4FC0B780 itself is memory of this program on Windows */
    uintptr_t at = fe9_win + 0x4FC0B780u;
    MEMORY_BASIC_INFORMATION mbi{};
    while (at < fe9_win + 0x7F000000u && VirtualQuery((LPCVOID)at, &mbi, sizeof mbi) && mbi.State != MEM_FREE) at += 0x100000;
    volatile uint32_t* bad = (volatile uint32_t*)at;
    fprintf(stderr, "fe9: crash test '%s'\n", kind);
    if (!strcmp(kind, "read")) fprintf(stderr, "fe9: crash test read gave %u\n", *bad);
    else if (!strcmp(kind, "write")) *bad = 1;
    else if (!strcmp(kind, "null")) {
        static volatile uintptr_t zero;
        fprintf(stderr, "fe9: crash test null read gave %u\n", *(volatile uint32_t*)zero);
    }
    else if (!strcmp(kind, "call")) fprintf(stderr, "fe9: crash test call gave %d\n", ((int (*)(void))(uintptr_t)bad)());
    else if (!strcmp(kind, "abort")) abort();
    else if (!strcmp(kind, "smash")) __stack_chk_fail();
    fprintf(stderr, "fe9: crash test '%s' continued\n", kind);
}

void fe9_crash_frame(int frame) {
    gFrame.store(frame, std::memory_order_relaxed);
    static const char* t = getenv("FE9_CRASH_TEST");
    if (t && atoi(t) == frame && strchr(t, ':')) fe9_crash_test(strchr(t, ':') + 1);
}

int fe9_crash_try_continue(int sig, void* si, void* uc) {
    (void)sig; (void)si; (void)uc;
    return 0;
}

void fe9_crash_fatal(int sig, void* si, void* uc) {
    if (!gReady) return;
    if (tDepth) {
        fprintf(stderr, "fe9: crash: second fault while writing the report\n");
        _exit(128 + (sig & 0x7F));
    }
    tDepth++;
    std::lock_guard<std::mutex> lk(gCrashMu);
    const EXCEPTION_RECORD* er = (const EXCEPTION_RECORD*)si;
    const CONTEXT* c = (const CONTEXT*)uc;
    DWORD exCode = er ? er->ExceptionCode : (DWORD)sig;
    uintptr_t faultAddr = 0;
    if (er) {
        if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2)
            faultAddr = (uintptr_t)er->ExceptionInformation[1];
        else
            faultAddr = (uintptr_t)er->ExceptionAddress;
    }
#if defined(_M_X64) || defined(__x86_64__)
    uintptr_t pc = c ? (uintptr_t)c->Rip : (er ? (uintptr_t)er->ExceptionAddress : 0);
#else
    uintptr_t pc = er ? (uintptr_t)er->ExceptionAddress : 0;
#endif
    if (sig == SIGABRT && gSmashed) pc = (uintptr_t)gSmashed;
    char what[512], cls[300];
    classify(cls, sizeof cls, sig, faultAddr, pc, exCode);
    if (pc) {   /* abort() has no faulting instruction: the call chain names where it came from */
        char site[300];
        symName(site, sizeof site, pc);
        snprintf(what, sizeof what, "%s at %s", cls, site);
    } else {
        snprintf(what, sizeof what, "%s", cls);
    }
    char dir[1100] = "";
    drain();
    FILE* f = openReport(dir, sizeof dir);
    if (f) {
        writeReport(f, sig, er, c, what, "fatal: the game was closed");
        fclose(f);
        if (gInteractive) {
            dumpMem1(dir);
            copyExtras(dir);
        }
        snprintf(gLastReport, sizeof gLastReport, "%s", dir);
    }
    fprintf(stderr, "fe9: crash report: %s\n", dir[0] ? dir : "not written");
    fflush(stderr);
    if (gInteractive) {
        char msg[1600];
        snprintf(msg, sizeof msg,
                 "The game ran into an error it cannot recover from and has to close:\n%s.\n\n"
                 "A crash report was saved to:\n%s\n\n"
                 "Yes: report it on GitHub. Opens the folder and a prepared bug report in your browser; "
                 "nothing is sent until you submit it there.\n"
                 "No: only open the crash report folder.\n"
                 "Cancel: close.",
                 what, dir[0] ? dir : "(could not be written)");
        if (!spawnDialog("Path of Radiance has crashed", msg, dir)) fprintf(stderr, "fe9: crash alert not shown (error %lu)\n", GetLastError());
    }
}

int fe9_crash_recovered(void) { return gRecovered.load(); }
unsigned long fe9_crash_skipped(void) { return gSkipped.load(); }
int fe9_crash_new_frame(void) { return gNewAt.load(); }
int fe9_crash_frame_now(void) { return gFrame.load(); }
const char* fe9_crash_last_report(void) { return gLastReport; }

int fe9_crash_dialog_main(int argc, char** argv) {
    if (argc < 6) return 2;
    bool fatal = !strcmp(argv[2], "fatal");
    /* FE9_CRASH_DIALOG_TIMEOUT=N (tests): the alert closes after N s, as if No was pressed */
    if (const char* t = getenv("FE9_CRASH_DIALOG_TIMEOUT"); t && atof(t) > 0)
        CloseHandle(CreateThread(nullptr, 0, [](LPVOID ms) -> DWORD {
            Sleep((DWORD)(uintptr_t)ms);
            ExitProcess(0);
        }, (LPVOID)(uintptr_t)(atof(t) * 1000), 0, nullptr));
    const bool test = getenv("FE9_CRASH_ISSUE_TEST") != nullptr;   /* no box: write the public report, print the address */
    /* Windows labels the buttons in the language of the system ("Ja / Nein"); the text names them
       in English, so the buttons get English labels too (a hook on this thread, before the box shows) */
    HHOOK hook = test ? nullptr : SetWindowsHookExA(WH_CBT, [](int code, WPARAM w, LPARAM l) -> LRESULT {
        if (code == HCBT_ACTIVATE) {
            HWND box = (HWND)w;
            SetDlgItemTextA(box, IDYES, "&Yes");
            SetDlgItemTextA(box, IDNO, "&No");
            SetDlgItemTextA(box, IDOK, "OK");
            SetDlgItemTextA(box, IDCANCEL, "Cancel");
        }
        return CallNextHookEx(nullptr, code, w, l);
    }, nullptr, GetCurrentThreadId());
    int r = test ? IDYES
                 : MessageBoxA(nullptr, argv[4], argv[3], (fatal ? MB_YESNOCANCEL : MB_OKCANCEL) | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
    if (hook) UnhookWindowsHookEx(hook);
    if (!fatal) {
        printf("%s", r == IDOK ? "Continue" : "Quit");
        fflush(stdout);
        return 0;
    }
    if (r != IDYES && r != IDNO) return 0;
    std::string url;
    if (r == IDYES) {
        std::vector<std::string> names;
        crashissue::addName(names, getenv("USERNAME"));
        crashissue::addName(names, getenv("COMPUTERNAME"));
        char sys[64] = "Windows";
        using RtlFn = LONG(WINAPI*)(OSVERSIONINFOW*);
        OSVERSIONINFOW vi{};
        vi.dwOSVersionInfoSize = sizeof vi;
        HMODULE nt = GetModuleHandleA("ntdll.dll");
        if (auto pVer = nt ? (RtlFn)(void*)GetProcAddress(nt, "RtlGetVersion") : nullptr; pVer && pVer(&vi) == 0)
            snprintf(sys, sizeof sys, "Windows %lu.%lu.%lu x86-64", vi.dwMajorVersion, vi.dwMinorVersion, vi.dwBuildNumber);
        url = prepareIssue(argv[5], sys, names);
        if (test) {
            printf("%s\n", url.c_str());
            return 0;
        }
    }
    HMODULE sh = LoadLibraryA("shell32.dll");
    using ShellExecFn = HINSTANCE(WINAPI*)(HWND, LPCSTR, LPCSTR, LPCSTR, LPCSTR, INT);
    auto pExec = sh ? (ShellExecFn)(void*)GetProcAddress(sh, "ShellExecuteA") : nullptr;
    if (!pExec) return 0;
    /* the folder first: it is there also without a browser */
    if (argv[5][0]) pExec(nullptr, "open", argv[5], nullptr, nullptr, SW_SHOWNORMAL);
    if (!url.empty()) pExec(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    return 0;
}

}  // extern "C"

#else  /* !_WIN32 */

#include <atomic>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <pwd.h>
#include <sys/ucontext.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <dlfcn.h>
#include <execinfo.h>
#ifdef __APPLE__
#include <mach/mach.h>
#include <mach-o/dyld.h>
#include <sys/sysctl.h>
#include <TargetConditionals.h>
#if TARGET_OS_OSX
#include <CoreFoundation/CoreFoundation.h>
#endif
#define FE9_CR_DIALOG TARGET_OS_OSX
/* arm64 thread state of a signal's ucontext */
#define UC_PC(uc) ((uc)->uc_mcontext->__ss.__pc)
#define UC_LR(uc) ((uc)->uc_mcontext->__ss.__lr)
#define UC_FP(uc) ((uc)->uc_mcontext->__ss.__fp)
#define UC_SP(uc) ((uc)->uc_mcontext->__ss.__sp)
#else
/* Linux x86-64 (docs/port/LINUX.md): no link register; the return address of a call through a
   bad pointer is on top of the stack. Alerts: SDL message box in a child process. */
#include <sys/uio.h>
#include <SDL3/SDL_messagebox.h>
#include <Zydis/Zydis.h>
#define FE9_CR_DIALOG 1
#define UC_PC(uc) ((uc)->uc_mcontext.gregs[REG_RIP])
#define UC_FP(uc) ((uc)->uc_mcontext.gregs[REG_RBP])
#define UC_SP(uc) ((uc)->uc_mcontext.gregs[REG_RSP])
namespace { uintptr_t ucRetAddr(ucontext_t* uc); }
#define UC_LR(uc) (ucRetAddr(uc))
#endif

extern "C" {
extern uintptr_t fe9_win;
extern uint8_t lbl_80330708[];   /* game state: +0x10 chapter, +0x11 phase side, +0x12 turn (s16) */
extern char** environ;
}

/* not time(): the game has a data object named `time` (0x80368760) that the link binds */
static time_t nowSec() {
    struct timespec rt;
    clock_gettime(CLOCK_REALTIME, &rt);
    return rt.tv_sec;
}

namespace {
char gDir[1024];        /* <user dir>/crash_reports */
char gSession[40];      /* start time, YYYY-MM-DD_HH-MM-SS */
char gNand[1024];
char gUser[1024];
char gExe[1024];
bool gReady, gInteractive, gAutoContinue;
const void* gMainHdr;
time_t gStart;
std::atomic<int> gFrame{0};

/* log tee: stderr -> pipe -> original stderr + ring buffer (+ last_run.log) */
int gOrigErr = -1, gPipeR = -1, gLogFd = -1;
std::atomic<size_t> gLogBytes{0};
constexpr size_t kRing = 128 * 1024;
char gRing[kRing];
std::atomic<uint64_t> gRingPos{0};

/* continuable faults */
constexpr int kSites = 64;
uintptr_t gSitePc[kSites];
int gNSites;
std::atomic<int> gRecovered{0};        /* distinct sites the player chose to continue past */
std::atomic<unsigned long> gSkipped{0}; /* skipped accesses in total */
std::atomic<int> gNewAt{-1};           /* frame of the last new one (on-screen notice) */
char gLastReport[1200];
int gReports;
bool gQuit;   /* the player already chose Quit in the continue alert */

std::atomic<pthread_t> gOwner{pthread_t()};   /* pthread_t(): nobody (a pointer on macOS, an integer on Linux) */
__thread int tDepth;

void wr(int fd, const char* s, size_t n) {
    while (n) {
        ssize_t k = write(fd, s, n);
        if (k < 0 && errno == EINTR) continue;
        if (k <= 0) return;
        s += k;
        n -= (size_t)k;
    }
}
void pf(int fd, const char* fmt, ...) __attribute__((format(printf, 2, 3)));
void pf(int fd, const char* fmt, ...) {
    char b[1024];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    if (n > 0) wr(fd, b, (size_t)n < sizeof b ? (size_t)n : sizeof b - 1);
}

void pump(const char* b, size_t n) {
    if (gOrigErr >= 0) wr(gOrigErr, b, n);
    uint64_t p = gRingPos.fetch_add(n);
    for (size_t i = 0; i < n; i++) gRing[(p + i) % kRing] = b[i];
    if (gLogFd >= 0 && gLogBytes.fetch_add(n) < (64u << 20)) wr(gLogFd, b, n);
}
void* teeMain(void*) {
#ifdef __APPLE__
    pthread_setname_np("fe9 log");
#else
    pthread_setname_np(pthread_self(), "fe9 log");
#endif
    char b[4096];
    for (;;) {
        ssize_t n = read(gPipeR, b, sizeof b);
        if (n < 0 && (errno == EINTR || errno == EAGAIN)) {
            if (errno == EAGAIN) usleep(2000);   /* the crash handler switched the pipe to non-blocking */
            continue;
        }
        if (n <= 0) break;
        pump(b, (size_t)n);
    }
    return nullptr;
}
/* crash handler: take what is still in the pipe (the tee thread may be stopped or behind) */
void drain() {
    if (gPipeR < 0) return;
    fcntl(gPipeR, F_SETFL, fcntl(gPipeR, F_GETFL) | O_NONBLOCK);
    char b[4096];
    for (int i = 0; i < 256; i++) {
        ssize_t n = read(gPipeR, b, sizeof b);
        if (n <= 0) break;
        pump(b, (size_t)n);
    }
}
/* the last `lines` lines of the ring */
void ringTail(int fd, int lines) {
    uint64_t end = gRingPos.load();
    uint64_t beg = end > kRing ? end - kRing : 0;
    uint64_t p = end;
    int nl = 0;
    while (p > beg) {
        if (gRing[(p - 1) % kRing] == '\n' && ++nl > lines) break;
        p--;
    }
    char b[4096];
    size_t k = 0;
    for (; p < end; p++) {
        b[k++] = gRing[p % kRing];
        if (k == sizeof b) { wr(fd, b, k); k = 0; }
    }
    if (k) wr(fd, b, k);
}

#ifdef __APPLE__
bool safeRead(uintptr_t a, void* out, size_t n) {
    vm_size_t got = 0;
    return vm_read_overwrite(mach_task_self(), (vm_address_t)a, n, (vm_address_t)out, &got) == KERN_SUCCESS && got == n;
}
#else
bool safeRead(uintptr_t a, void* out, size_t n) {
    struct iovec l = {out, n}, r = {(void*)a, n};
    return process_vm_readv(getpid(), &l, 1, &r, 1, 0) == (ssize_t)n;
}
#endif
bool inMain(uintptr_t pc) {
    Dl_info di;
    return pc && dladdr((void*)pc, &di) && di.dli_fbase == gMainHdr;
}
/* "fn_800A7528+0xac" */
void sym(char* b, size_t n, uintptr_t pc) {
    Dl_info di;
    if (pc && dladdr((void*)pc, &di) && di.dli_sname)
        snprintf(b, n, "%s+%#lx", di.dli_sname, (unsigned long)(pc - (uintptr_t)di.dli_saddr));
    else if (pc && dladdr((void*)pc, &di) && di.dli_fname) {
        const char* s = strrchr(di.dli_fname, '/');
        snprintf(b, n, "%s+%#lx", s ? s + 1 : di.dli_fname, (unsigned long)(pc - (uintptr_t)di.dli_fbase));
    } else
        snprintf(b, n, "%#lx", (unsigned long)pc);
}

/* the code site of a fault: pc, or for a call through a bad pointer the caller (lr) */
void siteName(char* b, size_t n, uintptr_t fault, ucontext_t* uc) {
    if (gSmashed) { sym(b, n, (uintptr_t)gSmashed); return; }
    if (!uc) { snprintf(b, n, "?"); return; }
    uintptr_t pc = (uintptr_t)UC_PC(uc);
    if (fault == pc) {
        char c[256];
        sym(c, sizeof c, (uintptr_t)UC_LR(uc));
        snprintf(b, n, "the call before %s", c);
    } else
        sym(b, n, pc);
}
const char* sigName(int sig) {
    switch (sig) {
    case SIGSEGV: return "SIGSEGV";
    case SIGBUS: return "SIGBUS";
    case SIGILL: return "SIGILL";
    case SIGFPE: return "SIGFPE";
    case SIGTRAP: return "SIGTRAP";
    case SIGABRT: return "SIGABRT";
    }
    return "signal";
}
/* what the faulting address looks like, for the report and the dialog */
void classify(char* b, size_t n, int sig, uintptr_t a, uintptr_t pc) {
    if (sig == SIGABRT && gSmashed) { snprintf(b, n, "a function wrote past the end of a local buffer (stack overrun)"); return; }
    if (sig == SIGABRT) { snprintf(b, n, "the port stopped on an internal check (abort; see the log lines below)"); return; }
    if (sig == SIGTRAP || sig == SIGILL) { snprintf(b, n, "a trap / illegal instruction (an assertion or an unreachable path)"); return; }
    if (sig == SIGFPE) { snprintf(b, n, "an arithmetic error"); return; }
    if (a == pc) { snprintf(b, n, "a call through a bad function pointer (%#lx)", (unsigned long)a); return; }
    if (a < 0x10000) { snprintf(b, n, "a NULL pointer access (address %#lx)", (unsigned long)a); return; }
    if (a - fe9_win < 0x100000000ull)
        snprintf(b, n, "a bad game pointer: GameCube address %#x is not mapped (garbage or uninitialised 32-bit value used as a pointer)",
                 (unsigned)(a - fe9_win));
    else if ((a >> 32) == 0)
        snprintf(b, n, "a 32-bit value %#lx used directly as a host pointer (missing window base / truncated pointer)", (unsigned long)a);
    else if ((a >> 32) == 0xFFFFFFFFu)
        snprintf(b, n, "a sign-extended 32-bit value %#lx used as a pointer", (unsigned long)a);
    else
        snprintf(b, n, "an invalid host pointer %#lx", (unsigned long)a);
}

/* ---- skipping one access ---- */
enum Skip { kNone, kLoad, kStore, kCall };
/* Decodes the arm64 load/store at pc and skips it: loads give 0, stores are dropped, base
   register write-back is applied. Returns kNone for anything it does not know. */
#ifdef __linux__
/* x86-64: Zydis decodes the instruction. A load into a general or XMM register gives 0, a store
   (memory destination) is dropped; anything else (push/pop, string ops, read-modify-write
   with flags, ...) is kNone. A call through a bad pointer returns 0 to the call site. */
uintptr_t ucRetAddr(ucontext_t* uc) {
    uintptr_t r = 0;
    safeRead((uintptr_t)uc->uc_mcontext.gregs[REG_RSP], &r, 8);
    return r;
}
greg_t* gregOf(ucontext_t* uc, ZydisRegister reg, unsigned* bits) {
    static const ZydisRegister base64[16] = {ZYDIS_REGISTER_RAX, ZYDIS_REGISTER_RCX, ZYDIS_REGISTER_RDX, ZYDIS_REGISTER_RBX,
                                             ZYDIS_REGISTER_RSP, ZYDIS_REGISTER_RBP, ZYDIS_REGISTER_RSI, ZYDIS_REGISTER_RDI,
                                             ZYDIS_REGISTER_R8, ZYDIS_REGISTER_R9, ZYDIS_REGISTER_R10, ZYDIS_REGISTER_R11,
                                             ZYDIS_REGISTER_R12, ZYDIS_REGISTER_R13, ZYDIS_REGISTER_R14, ZYDIS_REGISTER_R15};
    static const int gidx[16] = {REG_RAX, REG_RCX, REG_RDX, REG_RBX, REG_RSP, REG_RBP, REG_RSI, REG_RDI,
                                 REG_R8, REG_R9, REG_R10, REG_R11, REG_R12, REG_R13, REG_R14, REG_R15};
    ZydisRegister r64 = ZydisRegisterGetLargestEnclosing(ZYDIS_MACHINE_MODE_LONG_64, reg);
    for (int i = 0; i < 16; i++)
        if (base64[i] == r64) {
            *bits = ZydisRegisterGetWidth(ZYDIS_MACHINE_MODE_LONG_64, reg);
            return &uc->uc_mcontext.gregs[gidx[i]];
        }
    return nullptr;
}
Skip skipAccess(ucontext_t* uc, uintptr_t fault, bool apply) {
    uintptr_t pc = (uintptr_t)UC_PC(uc);
    if (fault == pc || !inMain(pc)) {
        uintptr_t ret = ucRetAddr(uc);
        if (fault != pc || !inMain(ret)) return kNone;
        if (apply) {
            uc->uc_mcontext.gregs[REG_RAX] = 0;
            uc->uc_mcontext.gregs[REG_RIP] = (greg_t)ret;
            uc->uc_mcontext.gregs[REG_RSP] += 8;
        }
        return kCall;
    }
    static ZydisDecoder dec;
    static bool inited;
    if (!inited) {
        ZydisDecoderInit(&dec, ZYDIS_MACHINE_MODE_LONG_64, ZYDIS_STACK_WIDTH_64);
        inited = true;
    }
    uint8_t code[15];
    if (!safeRead(pc, code, sizeof code)) return kNone;
    ZydisDecodedInstruction in;
    ZydisDecodedOperand ops[ZYDIS_MAX_OPERAND_COUNT];
    if (!ZYAN_SUCCESS(ZydisDecoderDecodeFull(&dec, code, sizeof code, &in, ops))) return kNone;
    switch (in.mnemonic) {
    case ZYDIS_MNEMONIC_MOV: case ZYDIS_MNEMONIC_MOVZX: case ZYDIS_MNEMONIC_MOVSX: case ZYDIS_MNEMONIC_MOVSXD:
    case ZYDIS_MNEMONIC_MOVSS: case ZYDIS_MNEMONIC_MOVSD: case ZYDIS_MNEMONIC_MOVD: case ZYDIS_MNEMONIC_MOVQ:
    case ZYDIS_MNEMONIC_MOVAPS: case ZYDIS_MNEMONIC_MOVUPS: case ZYDIS_MNEMONIC_MOVAPD: case ZYDIS_MNEMONIC_MOVUPD:
    case ZYDIS_MNEMONIC_MOVDQA: case ZYDIS_MNEMONIC_MOVDQU: case ZYDIS_MNEMONIC_MOVLPS: case ZYDIS_MNEMONIC_MOVHPS:
    case ZYDIS_MNEMONIC_CVTSS2SD: case ZYDIS_MNEMONIC_CVTSD2SS:
    /* the game files are built with -mavx */
    case ZYDIS_MNEMONIC_VMOVSS: case ZYDIS_MNEMONIC_VMOVSD: case ZYDIS_MNEMONIC_VMOVD: case ZYDIS_MNEMONIC_VMOVQ:
    case ZYDIS_MNEMONIC_VMOVAPS: case ZYDIS_MNEMONIC_VMOVUPS: case ZYDIS_MNEMONIC_VMOVAPD: case ZYDIS_MNEMONIC_VMOVUPD:
    case ZYDIS_MNEMONIC_VMOVDQA: case ZYDIS_MNEMONIC_VMOVDQU:
        break;
    default:
        return kNone;
    }
    if (in.operand_count_visible < 2) return kNone;
    const ZydisDecodedOperand& d = ops[0];
    bool load;
    if (d.type == ZYDIS_OPERAND_TYPE_MEMORY) load = false;
    else if (d.type == ZYDIS_OPERAND_TYPE_REGISTER && ops[1].type == ZYDIS_OPERAND_TYPE_MEMORY) load = true;
    else return kNone;
    if (apply && load) {
        ZydisRegister r = d.reg.value;
        if (r >= ZYDIS_REGISTER_XMM0 && r <= ZYDIS_REGISTER_XMM15) {
            if (uc->uc_mcontext.fpregs) memset(&uc->uc_mcontext.fpregs->_xmm[r - ZYDIS_REGISTER_XMM0], 0, 16);
        } else {
            unsigned bits = 0;
            greg_t* g = gregOf(uc, r, &bits);
            if (!g) return kNone;
            if (bits >= 32) *g = 0;
            else if (bits == 16) *g &= ~(greg_t)0xFFFF;
            else *g &= ~(greg_t)0xFF;
        }
    } else if (load) {
        ZydisRegister r = d.reg.value;
        unsigned bits = 0;
        if (!(r >= ZYDIS_REGISTER_XMM0 && r <= ZYDIS_REGISTER_XMM15) && !gregOf(uc, r, &bits)) return kNone;
    }
    if (apply) uc->uc_mcontext.gregs[REG_RIP] += in.length;
    return load ? kLoad : kStore;
}
#else
Skip skipAccess(ucontext_t* uc, uintptr_t fault, bool apply) {
    __darwin_arm_thread_state64& ts = uc->uc_mcontext->__ss;
    uintptr_t pc = (uintptr_t)ts.__pc;
    if (fault == pc || !inMain(pc)) {
        /* a call through a bad pointer: return 0 to the caller (blr: lr = the call site + 4; a
           tail call br: lr = the caller's caller, the same thing one level up) */
        uintptr_t lr = (uintptr_t)ts.__lr;
        if (fault != pc || !inMain(lr)) return kNone;
        if (apply) {
            ts.__x[0] = 0;
            ts.__pc = lr;
        }
        return kCall;
    }
    uint32_t in;
    if (!safeRead(pc, &in, 4)) return kNone;
    unsigned V = (in >> 26) & 1, Rn = (in >> 5) & 31, Rt = in & 31;
    auto zero = [&](unsigned r, bool simd) {
        if (!apply) return;
        if (simd) memset(&uc->uc_mcontext->__ns.__v[r], 0, sizeof(uc->uc_mcontext->__ns.__v[r]));
        else if (r != 31) ts.__x[r] = 0;
    };
    bool load = false, wb = false;
    long long off = 0;
    if ((in & 0x3A000000u) == 0x28000000u) {              /* LDP/STP (also SIMD), all index modes */
        unsigned opc = in >> 30, mode = (in >> 23) & 3, Rt2 = (in >> 10) & 31;
        load = (in >> 22) & 1;
        int scale = V ? 2 + (int)opc : 2 + (int)(opc >> 1);
        long long imm = (long long)((int32_t)(in << 10) >> 25);
        if (mode == 1 || mode == 3) { wb = true; off = imm << scale; }
        if (load) { zero(Rt, V); zero(Rt2, V); }
    } else if ((in & 0x3B000000u) == 0x39000000u || (in & 0x3B200000u) == 0x38000000u ||
               (in & 0x3B200C00u) == 0x38200800u) {          /* LDR/STR imm, unscaled, pre/post, reg */
        unsigned opc = (in >> 22) & 3;
        load = V ? (opc & 1) : opc != 0;
        if ((in & 0x3B200000u) == 0x38000000u) {
            unsigned m = (in >> 10) & 3;
            if (m == 1 || m == 3) { wb = true; off = (long long)((int32_t)(in << 11) >> 23); }
        }
        if (!V && (in >> 30) == 3 && opc == 2) load = false;   /* PRFM: nothing to do */
        if (load) zero(Rt, V);
    } else if ((in & 0x3F000000u) == 0x08000000u) {        /* LDXR/STXR/LDAR/STLR family */
        load = (in >> 22) & 1;
        if (load) zero(Rt, false);
        else if (!((in >> 23) & 1) && apply) ts.__x[(in >> 16) & 31] = 0;   /* STXR status: success */
    } else if ((in & 0x3B200C00u) == 0x38200000u && !V) {  /* LSE atomics (LDADD, SWP, ...): old value 0 */
        load = true;
        zero(Rt, false);
    } else {
        return kNone;
    }
    if (apply) {
        if (wb && Rn != 31) ts.__x[Rn] += off;
        else if (wb) ts.__sp += off;
        ts.__pc += 4;
    }
    return load ? kLoad : kStore;
}
#endif

/* ---- report ---- */
int openReport(char* dir, size_t n) {
    if (!gReady || gReports >= 30) return -1;
    mkdir(gDir, 0755);
    int fd = -1;
    for (int k = 0; k < 100 && fd < 0; k++) {
        snprintf(dir, n, "%s/%s_%d", gDir, gSession, ++gReports);
        if (mkdir(dir, 0755) != 0) continue;
        char p[1200];
        snprintf(p, sizeof p, "%s/report.txt", dir);
        fd = open(p, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    }
    return fd;
}
void writeReport(int fd, int sig, siginfo_t* si, ucontext_t* uc, const char* what, const char* outcome) {
    uintptr_t a = (uintptr_t)(si ? si->si_addr : 0);
    uintptr_t pc = uc ? (uintptr_t)UC_PC(uc) : 0;
    char s[256];
    pf(fd, "Fire Emblem: Path of Radiance (native port) - crash report\n");
    pf(fd, "==========================================================\n\n");
    pf(fd, "What happened: %s\n", what);
    pf(fd, "Outcome:       %s\n\n", outcome);
    sym(s, sizeof s, pc);
    pf(fd, "Signal:        %d (%s), fault address %#lx\n", sig, sigName(sig), (unsigned long)a);
    pf(fd, "Code site:     %s\n", s);
    if (uc) {
        sym(s, sizeof s, (uintptr_t)UC_LR(uc));
        pf(fd, "Return addr:   %s\n", s);
    }
    pf(fd, "Program:       %s\n", gExe);
    struct stat st;
    if (gExe[0] && stat(gExe, &st) == 0) pf(fd, "Build time:    %ld (unix time of the executable)\n", (long)st.st_mtime);
    pf(fd, "Session:       started %s, %ld s ago\n\n", gSession, (long)(nowSec() - gStart));

    pf(fd, "Game state\n----------\n");
    pf(fd, "frame %d, chapter id %u, turn %d, phase %u (0 player, 1 enemy, 2 other)\n", gFrame.load(),
       lbl_80330708[0x10], (int)*(const int16_t*)(lbl_80330708 + 0x12), lbl_80330708[0x11]);
    pf(fd, "recovered faults so far this session: %d sites, %lu skipped accesses\n\n", gRecovered.load(), gSkipped.load());

    pf(fd, "Call chain (frame pointers)\n---------------------------\n");
    if (uc) {
        sym(s, sizeof s, pc);
        pf(fd, "  #0  %s\n", s);
        uintptr_t lr = (uintptr_t)UC_LR(uc), fp = (uintptr_t)UC_FP(uc), sp = (uintptr_t)UC_SP(uc);
        int k = 1;
        uintptr_t first = 0;
        if (lr) {
            sym(s, sizeof s, lr);
            pf(fd, "  #1  %s   (lr)\n", s);
            first = lr;
            k = 2;
        }
        for (int i = 0; i < 48 && fp && !(fp & 7) && fp >= sp && fp - sp < (64u << 20); i++) {
            uintptr_t rec[2];
            if (!safeRead(fp, rec, sizeof rec)) break;
            if (rec[1] && !(i == 0 && rec[1] == first)) {
                sym(s, sizeof s, rec[1]);
                pf(fd, "  #%-2d %s\n", k++, s);
            }
            if (rec[0] <= fp) break;
            fp = rec[0];
        }
    }
    pf(fd, "\nHandler backtrace\n-----------------\n");
    {
        void* bt[64];
        int n = backtrace(bt, 64);
        backtrace_symbols_fd(bt, n, fd);
    }
    if (uc) {
#ifdef __APPLE__
        const __darwin_arm_thread_state64& ts = uc->uc_mcontext->__ss;
        pf(fd, "\nRegisters\n---------\npc %016llx lr %016llx sp %016llx fp %016llx\n", (unsigned long long)ts.__pc,
           (unsigned long long)ts.__lr, (unsigned long long)ts.__sp, (unsigned long long)ts.__fp);
        for (int i = 0; i < 29; i++)
            pf(fd, "x%-2d %016llx%s", i, (unsigned long long)ts.__x[i], i % 4 == 3 ? "\n" : "  ");
#else
        static const char* const nm[] = {"r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15", "rdi", "rsi", "rbp",
                                         "rbx", "rdx", "rax", "rcx", "rsp", "rip", "efl"};
        pf(fd, "\nRegisters\n---------\n");
        for (int i = 0; i < 18; i++)
            pf(fd, "%-3s %016llx%s", nm[i], (unsigned long long)uc->uc_mcontext.gregs[i], i % 4 == 3 ? "\n" : "  ");
#endif
        pf(fd, "\nwindow base %#lx\n", (unsigned long)fe9_win);
        uint32_t in = 0;
        if (pc && safeRead(pc, &in, 4)) pf(fd, "instruction at pc: %08x\n", in);
    }
    drain();
    pf(fd, "\nLast log lines\n--------------\n");
    if (gPipeR >= 0) ringTail(fd, 200);
    else pf(fd, "(not captured in this run: see the terminal / test log)\n");
}
void dumpMem1(const char* dir) {
    char p[1200];
    snprintf(p, sizeof p, "%s/mem1.bin", dir);
    int fd = open(p, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return;
    wr(fd, (const char*)(fe9_win + 0x80000000u), 0x01800000u);
    close(fd);
}

/* The alert runs in a child: /bin/sh copies the saves (fatal case), then execs this program
   again as `fe9_host --fe9-crash-dialog KIND TITLE MESSAGE DIR` (fe9_crash_dialog_main: a
   CFUserNotification alert, which floats above the game window and needs no permissions); the
   report folder and texts go in as arguments (no quoting). setsid: the alert survives the game
   process and the Terminal closing. Returns the pid (wait for it to read the button), or -1. */
const char* kScript =
    "if [ \"$2\" = fatal ]; then\n"
    "  [ -d \"$NANDDIR\" ] && cp -R \"$NANDDIR\" \"$1/card_a\" 2>/dev/null\n"
    "  [ -f \"$USERDIR/settings.ini\" ] && cp \"$USERDIR/settings.ini\" \"$1/\" 2>/dev/null\n"
    "fi\n"
    "exec \"$EXE\" --fe9-crash-dialog \"$2\" \"$3\" \"$4\" \"$1\"\n";
pid_t spawnDialog(const char* dir, const char* kind, const char* title, const char* msg, int* outFd) {
#if FE9_CR_DIALOG
    int p[2] = {-1, -1};
    if (outFd && pipe(p) != 0) return -1;
    char envN[1100], envU[1100], envE[1100];
    snprintf(envN, sizeof envN, "NANDDIR=%s", gNand);
    snprintf(envU, sizeof envU, "USERDIR=%s", gUser);
    snprintf(envE, sizeof envE, "EXE=%s", gExe);
    char envT[64];
    snprintf(envT, sizeof envT, "FE9_CRASH_DIALOG_TIMEOUT=%s", getenv("FE9_CRASH_DIALOG_TIMEOUT") ? getenv("FE9_CRASH_DIALOG_TIMEOUT") : "0");
#ifdef __APPLE__
    const char* env[] = {envN, envU, envE, envT, "PATH=/usr/bin:/bin:/usr/sbin:/sbin", nullptr};
#else
    /* the alert needs the display of the session, kdialog and the file manager behind "Show
       Report" also the home folder, the desktop's name and the session bus */
    static const char* const kPass[] = {"DISPLAY", "WAYLAND_DISPLAY", "XAUTHORITY", "XDG_RUNTIME_DIR", "HOME", "USER", "LANG",
                                        "LC_ALL", "LC_MESSAGES", "LANGUAGE", "DBUS_SESSION_BUS_ADDRESS", "XDG_CURRENT_DESKTOP",
                                        "XDG_SESSION_TYPE", "XDG_CONFIG_DIRS", "XDG_DATA_DIRS", "XDG_CONFIG_HOME", "XDG_DATA_HOME",
                                        "DESKTOP_SESSION", "KDE_FULL_SESSION", "KDE_SESSION_VERSION",
                                        "LD_LIBRARY_PATH"};   /* AppImage: this program's own libraries (AppRun) */
    constexpr int nPass = sizeof kPass / sizeof *kPass;
    static char pass[nPass][1024];
    const char* env[5 + nPass + 1] = {envN, envU, envE, envT, "PATH=/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin"};
    int ne = 5;
    for (int i = 0; i < nPass; i++) {
        const char* v = getenv(kPass[i]);
        if (v && snprintf(pass[i], sizeof pass[i], "%s=%s", kPass[i], v) < (int)sizeof pass[i]) env[ne++] = pass[i];
    }
#endif
    const char* argv[] = {"sh", "-c", kScript, "sh", dir, kind, title, msg, nullptr};
    pid_t pid = fork();
    if (pid == 0) {
        setsid();
        sigset_t none;   /* the fault handler's blocked signals would stay blocked in the alert and the file manager */
        sigemptyset(&none);
        sigprocmask(SIG_SETMASK, &none, nullptr);
        if (outFd) { dup2(p[1], 1); close(p[0]); close(p[1]); }
        if (gOrigErr >= 0) dup2(gOrigErr, 2);
        execve("/bin/sh", (char* const*)argv, (char* const*)env);
        _exit(127);
    }
    if (outFd) {
        close(p[1]);
        *outFd = pid > 0 ? p[0] : (close(p[0]), -1);
    }
    return pid;
#else
    (void)dir; (void)kind; (void)title; (void)msg; (void)outFd;
    return -1;
#endif
}

void lock() {
    pthread_t me = pthread_self();
    pthread_t none = pthread_t();
    while (!gOwner.compare_exchange_weak(none, me)) {
        none = pthread_t();
        usleep(20000);
    }
}
void unlock() { gOwner.store(pthread_t()); }
/* a test or script drives this run: no alert, no continue, no log tee */
bool automatedRun() {
    static const char* const autoVars[] = {"FE9_RUN_SECONDS", "FE9_QUIT_FRAME", "FE9_PAD_SCRIPT", "FE9_PAD_CTL", "FE9_INPUT_SIM",
                                           "FE9_VPAD_PRESS", "FE9_SHOT", "FE9_SET_AT", "FE9_TEX_FLIP", "FE9_MODBUILD_AUTO"};
    for (const char* v : autoVars)
        if (getenv(v)) return true;
    const char* g = getenv("FE9_GFX");
    return g && (!strncmp(g, "offscreen", 9) || !strcmp(g, "off"));
}
}  // namespace

extern "C" {

void fe9_crash_init(void) {
    gStart = nowSec();
    struct tm tmv;
    localtime_r(&gStart, &tmv);
    strftime(gSession, sizeof gSession, "%Y-%m-%d_%H-%M-%S", &tmv);
    snprintf(gUser, sizeof gUser, "%s", fe9_user_dir());
    snprintf(gDir, sizeof gDir, "%s/crash_reports", gUser);
    snprintf(gNand, sizeof gNand, "%s", fe9_card_dir());
#ifdef __APPLE__
    uint32_t n = sizeof gExe;
    if (_NSGetExecutablePath(gExe, &n) != 0) gExe[0] = 0;
    gMainHdr = _dyld_get_image_header(0);
#else
    ssize_t n = readlink("/proc/self/exe", gExe, sizeof gExe - 1);
    gExe[n > 0 ? n : 0] = 0;
    Dl_info di;
    if (dladdr((void*)&fe9_crash_init, &di)) gMainHdr = di.dli_fbase;
#endif
    gInteractive = !automatedRun();
#if !FE9_CR_DIALOG
    gInteractive = false;   /* no alert from a signal handler on iOS */
#endif
    if (const char* e = getenv("FE9_CRASH_DIALOG")) gInteractive = atoi(e) != 0;
    gAutoContinue = getenv("FE9_CRASH_CONTINUE") && atoi(getenv("FE9_CRASH_CONTINUE"));
    gReady = true;
    /* the log tee only where a person plays (keeps test logs and their timing as they were) */
    if (gInteractive && !getenv("FE9_NO_LOG_TEE")) {
        int p[2];
        if (pipe(p) == 0) {
            gOrigErr = dup(2);
            char lp[1100];
            mkdir(gUser, 0755);
            snprintf(lp, sizeof lp, "%s/last_run.log", gUser);
            gLogFd = open(lp, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            fcntl(p[0], F_SETFD, FD_CLOEXEC);
            fcntl(gOrigErr, F_SETFD, FD_CLOEXEC);
            if (gLogFd >= 0) fcntl(gLogFd, F_SETFD, FD_CLOEXEC);
            gPipeR = p[0];
            dup2(p[1], 2);
            close(p[1]);
            pthread_t t;
            pthread_create(&t, nullptr, teeMain, nullptr);
            pthread_detach(t);
        }
    }
}
/* FE9_CRASH_TEST=FRAME:KIND (read, write, call, null, abort): provoke one fault at that frame
   (tests of this file; the address is the one of the chapter 3-1 crash, an unmapped GameCube address) */
__attribute__((noinline)) void fe9_crash_test(const char* kind) {
    volatile uint32_t* bad = (volatile uint32_t*)(fe9_win + 0x4FC0B780u);
    fprintf(stderr, "fe9: crash test '%s'\n", kind);
    if (!strcmp(kind, "read")) fprintf(stderr, "fe9: crash test read gave %u\n", *bad);
    else if (!strcmp(kind, "write")) *bad = 1;
    else if (!strcmp(kind, "null")) {
        static volatile uintptr_t zero;
        fprintf(stderr, "fe9: crash test null read gave %u\n", *(volatile uint32_t*)zero);
    }
    else if (!strcmp(kind, "call")) fprintf(stderr, "fe9: crash test call gave %d\n", ((int (*)(void))(uintptr_t)bad)());
    else if (!strcmp(kind, "abort")) abort();
    else if (!strcmp(kind, "smash")) __stack_chk_fail();
    fprintf(stderr, "fe9: crash test '%s' continued\n", kind);
}
void fe9_crash_frame(int frame) {
    gFrame.store(frame, std::memory_order_relaxed);
    static const char* t = getenv("FE9_CRASH_TEST");
    if (t && atoi(t) == frame && strchr(t, ':')) fe9_crash_test(strchr(t, ':') + 1);
}

/* os_min.cpp crash(), for SIGSEGV/SIGBUS that emulateHw did not resolve: 1 = the access was
   skipped and the game continues, 0 = fatal (caller reports and exits) */
int fe9_crash_try_continue(int sig, siginfo_t* si, void* ucv) {
    if (!gReady || !ucv || !(gInteractive || gAutoContinue) || tDepth) return 0;
    ucontext_t* uc = (ucontext_t*)ucv;
    uintptr_t a = (uintptr_t)(si ? si->si_addr : 0);
    Skip k = skipAccess(uc, a, false);
    if (k == kNone) return 0;
    uintptr_t pc = (uintptr_t)UC_PC(uc);
    tDepth++;
    lock();
    bool known = false;
    for (int i = 0; i < gNSites; i++) known |= gSitePc[i] == pc;
    int ok = 1;
    bool asked = false;
    if (!known) {
        if (gNSites >= kSites) ok = 0;   /* too many different bad sites: stop */
        char what[512], cls[300], s[256];
        classify(cls, sizeof cls, sig, a, pc);
        siteName(s, sizeof s, a, uc);
        snprintf(what, sizeof what, "%s at %s", cls, s);
        char dir[1100] = "";
        int fd = ok ? openReport(dir, sizeof dir) : -1;
        if (fd >= 0) {
            writeReport(fd, sig, si, uc, what,
                        gAutoContinue ? "skipped automatically (FE9_CRASH_CONTINUE=1)" : "asked the player whether to continue");
        }
        pf(gOrigErr >= 0 ? gOrigErr : 2, "fe9: crash: %s (report %s)\n", what, dir[0] ? dir : "not written");
        if (ok && !gAutoContinue) {
            char msg[1400];
            const char* verb = k == kLoad ? "read from" : k == kStore ? "write to" : "call";
            snprintf(msg, sizeof msg,
                     "The game tried to %s an invalid address (%#lx) in %s.\n\n"
                     "It can try to keep going by skipping this access, but the game may behave strangely or crash later. "
                     "If you continue, do not save over your good files: use another file or slot.\n\n"
                     "\"Quit and Report\" opens a prepared bug report on GitHub in your browser. "
                     "Nothing is sent until you submit it there.\n\n"
                     "Report: %s",
                     verb, (unsigned long)(a - fe9_win < 0x100000000ull ? a - fe9_win : a), s,
                     dir[0] ? dir : "(could not be written)");
            sigset_t all, old;
            sigfillset(&all);
            pthread_sigmask(SIG_BLOCK, &all, &old);
            int rfd = -1;
            pid_t pid = spawnDialog(dir, "continue", "Path of Radiance: memory error", msg, &rfd);
            char ans[32] = "";
            if (pid > 0 && rfd >= 0) {
                size_t got = 0;
                for (;;) {
                    ssize_t r = read(rfd, ans + got, sizeof ans - 1 - got);
                    if (r < 0 && errno == EINTR) continue;
                    if (r <= 0) break;
                    got += (size_t)r;
                }
                ans[got] = 0;
                close(rfd);
                int stv;
                while (waitpid(pid, &stv, 0) < 0 && errno == EINTR) {}
            }
            pthread_sigmask(SIG_SETMASK, &old, nullptr);
            asked = fd >= 0;   /* the report exists and was shown: no second one */
            ok = strcmp(ans, "Continue") == 0;
            if (fd >= 0) pf(fd, "\nPlayer's choice: %s\n", ok ? "Continue" : "Quit");
        }
        if (fd >= 0) close(fd);
        if (ok) {
            gSitePc[gNSites++] = pc;
            gRecovered++;
            snprintf(gLastReport, sizeof gLastReport, "%s", dir);
            gNewAt.store(gFrame.load());
        } else {
            /* the player chose Quit (the report is shown in Finder), or too many sites: the
               fatal path exits without a second report or alert */
            gQuit = asked;
            unlock();
            tDepth--;
            return 0;
        }
    }
    unsigned long n = ++gSkipped;
    if (n > 5000000) {   /* a loop that only ever reads garbage: stop */
        unlock();
        tDepth--;
        return 0;
    }
    skipAccess(uc, a, true);
    unlock();
    tDepth--;
    return 1;
}

/* os_min.cpp crash(), fatal path (after the old stderr output): report, alert, then the caller exits */
void fe9_crash_fatal(int sig, siginfo_t* si, void* ucv) {
    if (!gReady || gQuit) return;
    if (tDepth) {   /* a fault inside the report writer itself */
        static const char m[] = "fe9: crash: second fault while writing the report\n";
        wr(gOrigErr >= 0 ? gOrigErr : 2, m, sizeof m - 1);
        _exit(128 + sig);
    }
    tDepth++;
    lock();
    ucontext_t* uc = (ucontext_t*)ucv;
    uintptr_t a = (uintptr_t)(si ? si->si_addr : 0);
    uintptr_t pc = uc ? (uintptr_t)UC_PC(uc) : 0;
    char what[512], cls[300], s[256];
    classify(cls, sizeof cls, sig, a, pc);
    siteName(s, sizeof s, a, uc);
    snprintf(what, sizeof what, "%s at %s", cls, s);
    char dir[1100] = "";
    int fd = openReport(dir, sizeof dir);
    if (fd >= 0) {
        writeReport(fd, sig, si, uc, what, "fatal: the game was closed");
        close(fd);
        if (gInteractive) dumpMem1(dir);
    }
    pf(gOrigErr >= 0 ? gOrigErr : 2, "fe9: crash report: %s\n", dir[0] ? dir : "not written");
    if (gInteractive) {
        char msg[1600];
        snprintf(msg, sizeof msg,
                 "The game ran into an error it cannot recover from and has to close:\n%s.\n\n"
                 "A crash report was saved to:\n%s\n\n"
                 "\"Report on GitHub\" opens a prepared bug report in your browser. "
                 "Nothing is sent until you submit it there. "
                 "Progress since your last save is lost.",
                 what, dir[0] ? dir : "(could not be written)");
        spawnDialog(dir, "fatal", "Path of Radiance has crashed", msg, nullptr);
    }
}

/* on-screen notice (mods.cpp): recovered sites, skipped accesses, frame of the newest, report */
int fe9_crash_recovered(void) { return gRecovered.load(); }
unsigned long fe9_crash_skipped(void) { return gSkipped.load(); }
int fe9_crash_new_frame(void) { return gNewAt.load(); }
int fe9_crash_frame_now(void) { return gFrame.load(); }
const char* fe9_crash_last_report(void) { return gLastReport; }

#if defined(__linux__)
/* KDE: the alert as a kdialog (SDL's own box there is a plain X11 window; on GNOME SDL uses
   zenity). Returns the button: 0 the first, 1 Quit or a closed box, 2 the report, -1 without kdialog. */
static int kdialogAlert(const char* title, const char* msg, const char* b0, const char* b1, const char* b2) {
    const char* desk = getenv("XDG_CURRENT_DESKTOP");
    if (!desk || !strstr(desk, "KDE")) return -1;
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        dup2(2, 1);   /* our stdout carries the answer */
        execlp("kdialog", "kdialog", "--title", title, "--yes-label", b0, "--no-label", b2, "--cancel-label", b1,
               "--warningyesnocancel", msg, (char*)nullptr);
        _exit(127);
    }
    int st = 0;
    while (waitpid(pid, &st, 0) < 0)
        if (errno != EINTR) return -1;
    if (!WIFEXITED(st) || WEXITSTATUS(st) > 2) return -1;   /* 0 yes, 1 no, 2 cancel or closed */
    static const int button[] = {0, 2, 1};
    return button[WEXITSTATUS(st)];
}
#endif

#if FE9_CR_DIALOG
/* "macOS 26.1 arm64" / "Fedora Linux 43 (x86_64)"; not uname's node name, which is the computer's */
static std::string systemName() {
    struct utsname u;
    const std::string arch = uname(&u) == 0 ? u.machine : "?";
#ifdef __APPLE__
    char v[64] = "";
    size_t n = sizeof v - 1;
    sysctlbyname("kern.osproductversion", v, &n, nullptr, 0);
    std::string s = "macOS " + std::string(v) + " " + arch;
    if (CFBundleRef b = CFBundleGetMainBundle())
        if (CFTypeRef t = CFBundleGetValueForInfoDictionaryKey(b, CFSTR("CFBundleShortVersionString")); t && CFGetTypeID(t) == CFStringGetTypeID()) {
            char bv[32];
            if (CFStringGetCString((CFStringRef)t, bv, sizeof bv, kCFStringEncodingUTF8)) s += ", app " + std::string(bv);
        }
    return s;
#else
    std::string s = "Linux";
    if (FILE* f = fopen("/etc/os-release", "r")) {
        char l[256];
        while (fgets(l, sizeof l, f))
            if (!strncmp(l, "PRETTY_NAME=", 12)) {
                s = l + 12;
                while (!s.empty() && strchr("\"\n", s.back())) s.pop_back();
                if (!s.empty() && s[0] == '"') s.erase(0, 1);
            }
        fclose(f);
    }
    return s + " " + arch;
#endif
}
/* the folder and the prepared issue. In a process of its own: the game may wait for this one, and
   xdg-open can stay until the browser closes. The folder comes first, it is there without a browser. */
static void openReportAndIssue(const char* dir) {
    std::vector<std::string> names;
    if (struct passwd* pw = getpwuid(getuid())) {
        crashissue::addName(names, pw->pw_name);
        crashissue::addName(names, pw->pw_gecos);
    }
    char host[256] = "";
    if (gethostname(host, sizeof host - 1) == 0) {
        if (char* dot = strchr(host, '.')) *dot = 0;
        if (strcmp(host, "localhost")) names.push_back(host);
    }
    const std::string url = prepareIssue(dir, systemName(), names);
    if (getenv("FE9_CRASH_ISSUE_TEST")) {
        printf("%s\n", url.c_str());
        return;
    }
    const std::string rep = std::string(dir) + "/report_public.txt";
#ifdef __APPLE__
    const char* folder[] = {"/usr/bin/open", "-R", rep.c_str(), nullptr};
    const char* page[] = {"/usr/bin/open", url.c_str(), nullptr};
#else
    const char* folder[] = {"xdg-open", dir, nullptr};
    const char* page[] = {"xdg-open", url.c_str(), nullptr};
#endif
    for (const char** av : {folder, page}) {
        if (av == folder && !dir[0]) continue;
        if (fork() == 0) {
            setsid();
            if (int nul = open("/dev/null", O_RDWR); nul >= 0) dup2(nul, 0), dup2(nul, 1);   /* 1: the game reads the answer until it closes */
            execvp(av[0], (char* const*)av);
            _exit(127);
        }
        if (av == folder) usleep(700000);   /* the browser window ends up in front */
    }
}
#endif

/* host_main.cpp main(): the alert process (see kScript). Prints the button for the
   continue alert ("Continue" / "Quit"); reveals the report in Finder when asked. */
int fe9_crash_dialog_main(int argc, char** argv) {
#if defined(__linux__)
    if (argc < 6) return 2;
    unsetenv("LD_LIBRARY_PATH");   /* only for the start of this program: kdialog, the file manager and the browser use the system's libraries */
    bool fatal = !strcmp(argv[2], "fatal");
    const char* const b2 = fatal ? "Report on GitHub" : "Quit and Report";
    SDL_MessageBoxButtonData bt[3] = {{SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, fatal ? "Show Report" : "Continue"},
                                      {0, 2, b2},
                                      {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 1, "Quit"}};
    SDL_MessageBoxData d = {};
    d.flags = SDL_MESSAGEBOX_ERROR;
    d.title = argv[3];
    d.message = argv[4];
    d.numbuttons = 3;
    d.buttons = bt;
    int r = 1;   /* 0 the first button, 1 Quit, 2 the report */
    if (getenv("FE9_CRASH_ISSUE_TEST")) r = 2;
    else if (getenv("FE9_CRASH_DIALOG_TIMEOUT") && atof(getenv("FE9_CRASH_DIALOG_TIMEOUT")) > 0) r = 0;   /* tests */
    else if (int k = kdialogAlert(d.title, d.message, bt[0].text, "Quit", b2); k >= 0) r = k;
    else if (!SDL_ShowMessageBox(&d, &r) || r < 0) r = 1;
    if (!fatal) printf("%s", r == 0 ? "Continue" : "Quit");
    fflush(stdout);
    if (r == 2) openReportAndIssue(argv[5]);
    else if (fatal == (r == 0)) {   /* fatal: "Show Report"; continue alert: "Quit": open the report folder */
        const char* av[] = {"xdg-open", argv[5], nullptr};
        execvp(av[0], (char* const*)av);
    }
#elif TARGET_OS_OSX
    if (argc < 6) return 2;
    bool fatal = !strcmp(argv[2], "fatal");
    auto cf = [](const char* t) { return CFStringCreateWithCString(nullptr, t, kCFStringEncodingUTF8); };
    CFStringRef title = cf(argv[3]), msg = cf(argv[4]);
    CFStringRef b0 = cf(fatal ? "Show Report" : "Continue"), b1 = cf("Quit"),
                b2 = cf(fatal ? "Report on GitHub" : "Quit and Report");
    CFOptionFlags r = kCFUserNotificationAlternateResponse;
    /* FE9_CRASH_DIALOG_TIMEOUT=N (tests): the alert closes after N s and counts as the
       right-hand button (Continue / Show Report) */
    double timeout = getenv("FE9_CRASH_DIALOG_TIMEOUT") ? atof(getenv("FE9_CRASH_DIALOG_TIMEOUT")) : 0;
    const bool test = getenv("FE9_CRASH_ISSUE_TEST") != nullptr;   /* no alert: write the public report, print the address */
    SInt32 rc = test ? 0
                     : CFUserNotificationDisplayAlert(timeout, kCFUserNotificationStopAlertLevel, nullptr, nullptr, nullptr, title, msg, b0,
                                                      b1, b2, &r);
    bool first = !test && rc == 0 && ((r & 3) == kCFUserNotificationDefaultResponse ||
                                      (timeout > 0 && (r & 3) == kCFUserNotificationCancelResponse));
    bool report = test || (rc == 0 && (r & 3) == kCFUserNotificationOtherResponse);
    if (!fatal) printf("%s", first ? "Continue" : "Quit");
    fflush(stdout);
    if (report) openReportAndIssue(argv[5]);
    else if (fatal == first) {   /* fatal: "Show Report"; continue alert: "Quit" */
        char rep[1200];
        snprintf(rep, sizeof rep, "%s/report.txt", argv[5]);
        const char* av[] = {"/usr/bin/open", "-R", rep, nullptr};
        execv(av[0], (char* const*)av);
    }
#else
    (void)argc; (void)argv;
#endif
    return 0;
}
}
#endif  /* !_WIN32 */
