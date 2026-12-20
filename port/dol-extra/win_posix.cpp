/* win_posix.cpp: Windows (docs/port/WINDOWS.md) implementations of the POSIX calls the runtime
 * uses for diagnostics and file access (port/include/win/: dlfcn.h, execinfo.h, unistd.h).
 * Symbol names come from the executable's COFF symbol table through DbgHelp (the link keeps
 * it), as in the RD Windows port's winLookupSym. */
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>
#include <io.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <math.h>
#include <algorithm>
#include <mutex>
#include <vector>

#include "win/dlfcn.h"
#include "win/execinfo.h"

namespace {
std::mutex gSymMu;
bool gSymInit;
char gExe[MAX_PATH];
/* the executable's COFF symbol table (lld keeps it; DbgHelp does not read it next to DWARF):
   every symbol in a section, sorted by address */
struct ExeSym { uintptr_t addr; const char* name; };
std::vector<ExeSym> gExeSyms;
std::vector<char> gExeStr;
void loadExeSyms() {
    wchar_t wexe[4096];
    if (!GetModuleFileNameW(NULL, wexe, 4096)) return;
    FILE* f = _wfopen(wexe, L"rb");
    if (!f) return;
    std::vector<uint8_t> d;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (n > 0) {
        d.resize((size_t)n);
        if (fread(d.data(), 1, d.size(), f) != d.size()) d.clear();
    }
    fclose(f);
    if (d.size() < 0x40) return;
    const uintptr_t base = (uintptr_t)GetModuleHandleW(NULL);
    uint32_t pe = *(const uint32_t*)&d[0x3C];
    const IMAGE_FILE_HEADER* fh = (const IMAGE_FILE_HEADER*)&d[pe + 4];
    const IMAGE_SECTION_HEADER* sec =
        (const IMAGE_SECTION_HEADER*)&d[pe + 4 + sizeof(IMAGE_FILE_HEADER) + fh->SizeOfOptionalHeader];
    uint32_t symoff = fh->PointerToSymbolTable, nsyms = fh->NumberOfSymbols;
    if (!symoff || !nsyms || (uint64_t)symoff + 18ull * nsyms + 4 > d.size()) return;
    size_t strtab = symoff + 18ull * nsyms;
    uint32_t strsz = *(const uint32_t*)&d[strtab];
    if (strtab + strsz > d.size()) return;
    gExeStr.assign(d.begin() + strtab, d.begin() + strtab + strsz);
    std::vector<std::pair<uintptr_t, size_t>> tmp;   /* address, name offset in gExeStr (short names appended) */
    for (uint32_t i = 0; i < nsyms; i++) {
        const uint8_t* s = &d[symoff + 18ull * i];
        int16_t sect = *(const int16_t*)(s + 12);
        uint8_t sc = s[16], naux = s[17];
        if (sect > 0 && sect <= fh->NumberOfSections && (sc == IMAGE_SYM_CLASS_EXTERNAL || sc == IMAGE_SYM_CLASS_STATIC)) {
            size_t no;
            if (*(const uint32_t*)s == 0) {
                no = *(const uint32_t*)(s + 4);
            } else {
                no = gExeStr.size();
                gExeStr.insert(gExeStr.end(), s, s + 8);
                gExeStr.push_back(0);
            }
            if (no < gExeStr.size() && gExeStr[no] != '.')   /* not section / .refptr names */
                tmp.push_back({base + sec[sect - 1].VirtualAddress + *(const uint32_t*)(s + 8), no});
        }
        i += naux;
    }
    for (auto& t : tmp) gExeSyms.push_back({t.first, &gExeStr[t.second]});
    std::sort(gExeSyms.begin(), gExeSyms.end(), [](const ExeSym& a, const ExeSym& b) { return a.addr < b.addr; });
}
void ensureSyms() {
    if (gSymInit) return;
    gSymInit = true;
    GetModuleFileNameA(NULL, gExe, sizeof gExe);
    loadExeSyms();
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_NO_PROMPTS);
    SymInitialize(GetCurrentProcess(), NULL, TRUE);
}
const ExeSym* exeSymAt(uintptr_t a) {
    if (gExeSyms.empty() || a < gExeSyms[0].addr) return nullptr;
    size_t lo = 0, hi = gExeSyms.size();
    while (hi - lo > 1) {
        size_t m = (lo + hi) / 2;
        if (gExeSyms[m].addr <= a) lo = m; else hi = m;
    }
    return &gExeSyms[lo];
}
/* the returned name lives until the next call of the same thread */
thread_local char tName[512];
}  // namespace

extern "C" {

int dladdr(const void* addr, Dl_info* info) {
    if (!info) return 0;
    memset(info, 0, sizeof *info);
    std::lock_guard<std::mutex> g(gSymMu);
    ensureSyms();
    alignas(SYMBOL_INFO) uint8_t buf[sizeof(SYMBOL_INFO) + 512];
    SYMBOL_INFO* sym = (SYMBOL_INFO*)buf;
    memset(sym, 0, sizeof(SYMBOL_INFO));
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 511;
    DWORD64 disp = 0;
    HMODULE mod = NULL;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCSTR)addr, &mod);
    info->dli_fbase = mod;
    info->dli_fname = gExe;
    if (mod == GetModuleHandleW(NULL)) {
        if (const ExeSym* s = exeSymAt((uintptr_t)addr)) {
            info->dli_sname = s->name;
            info->dli_saddr = (void*)s->addr;
            return 1;
        }
    }
    if (!SymFromAddr(GetCurrentProcess(), (DWORD64)(uintptr_t)addr, &disp, sym)) return mod ? 1 : 0;
    snprintf(tName, sizeof tName, "%s", sym->Name);
    info->dli_sname = tName;
    info->dli_saddr = (void*)(uintptr_t)sym->Address;
    return 1;
}

void* dlsym(void* handle, const char* name) {
    (void)handle;
    if (void* p = (void*)GetProcAddress(GetModuleHandleW(NULL), name)) return p;
    std::lock_guard<std::mutex> g(gSymMu);
    ensureSyms();
    for (const ExeSym& s : gExeSyms)
        if (!strcmp(s.name, name)) return (void*)s.addr;
    alignas(SYMBOL_INFO) uint8_t buf[sizeof(SYMBOL_INFO) + 512];
    SYMBOL_INFO* sym = (SYMBOL_INFO*)buf;
    memset(sym, 0, sizeof(SYMBOL_INFO));
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 511;
    if (!SymFromName(GetCurrentProcess(), name, sym)) return NULL;
    return (void*)(uintptr_t)sym->Address;
}

void* dlopen(const char*, int) { return NULL; }
const char* dlerror(void) { return "dlopen is not supported on Windows"; }

int backtrace(void** buf, int n) {
    if (n <= 0) return 0;
    return (int)CaptureStackBackTrace(1, (DWORD)(n > 62 ? 62 : n), buf, NULL);
}

void backtrace_symbols_fd(void* const* buf, int n, int fd) {
    for (int i = 0; i < n; i++) {
        Dl_info di;
        char line[640];
        int k;
        if (dladdr(buf[i], &di) && di.dli_sname)
            k = snprintf(line, sizeof line, "  #%02d %p %s+%#llx\n", i, buf[i], di.dli_sname,
                         (unsigned long long)((uintptr_t)buf[i] - (uintptr_t)di.dli_saddr));
        else
            k = snprintf(line, sizeof line, "  #%02d %p\n", i, buf[i]);
        if (k > 0) _write(fd, line, (unsigned)(k < (int)sizeof line ? k : (int)sizeof line - 1));
    }
}

long long fe9_pread(int fd, void* buf, size_t n, long long off) {
    HANDLE h = (HANDLE)_get_osfhandle(fd);
    if (h == INVALID_HANDLE_VALUE) return -1;
    OVERLAPPED ov;
    memset(&ov, 0, sizeof ov);
    ov.Offset = (DWORD)(uint64_t)off;
    ov.OffsetHigh = (DWORD)((uint64_t)off >> 32);
    DWORD got = 0;
    if (!ReadFile(h, buf, (DWORD)(n > 0x7FFFFFFFu ? 0x7FFFFFFFu : n), &got, &ov))
        return GetLastError() == ERROR_HANDLE_EOF ? 0 : -1;
    return (long long)got;
}

}  // extern "C"
#endif

/* MSL math kernels (__ieee754_pow / sqrt / fmod, tools/port/gen_data.py MSL_FORWARDS): the game
   defines its own pow / fmod wrappers, so the host's double versions are taken by name; the long
   double ones take their arguments by reference on Win64 */
extern "C" double fe9_win_pow(double x, double y) { return (double)powl(x, y); }
extern "C" double fe9_win_sqrt(double x) { return __builtin_sqrt(x); }
extern "C" double fe9_win_fmod(double x, double y) { return (double)fmodl(x, y); }
