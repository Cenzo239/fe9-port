/* os_x64.cpp: Linux x86-64 fault emulation (docs/port/LINUX.md). Taken over from the RD port
 * (fe10dc-port port/rvl-extra/os_min.cpp, the Windows/Linux part, renamed fe10 -> fe9): the
 * window is at address 0 and the executable is linked at 0x40000000, so a 32-bit game pointer
 * is a host address. What still faults is emulated here with Zydis from the SIGSEGV / SIGBUS /
 * SIGFPE handler of os_min.cpp: sign-extended GameCube pointers (an s32 holding a pointer),
 * the null page, literal hardware-register accesses (GX write-gather pipe 0xCC008000), SSE
 * accesses to 4/8-byte aligned data (#GP) and integer division by 0 (PPC gives 0).
 * The Win32 names of the RD code (CONTEXT, EXCEPTION_POINTERS, ...) are small local structs
 * filled from and written back to the signal's ucontext.
 */
#if (defined(__linux__) || defined(_WIN32)) && defined(__x86_64__)
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <dlfcn.h>
#include <errno.h>
#include <execinfo.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
/* Windows (docs/port/WINDOWS.md): the real CONTEXT / EXCEPTION_POINTERS of the vectored
   exception handler (os_min.cpp vehHandler), as in the RD Windows port */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <ucontext.h>
#endif
#include <unistd.h>
#include <string>
#include <stdarg.h>
#include <wchar.h>
#include <Zydis/Zydis.h>

#include "fe9/host.h"

#ifndef _WIN32
typedef uint64_t DWORD64;
typedef uint32_t DWORD;
typedef uintptr_t ULONG_PTR;
struct M128A { uint64_t Low; int64_t High; };
struct XSAVE_FORMAT_LX { M128A XmmRegisters[16]; };
struct CONTEXT {
    DWORD64 Rax, Rcx, Rdx, Rbx, Rsp, Rbp, Rsi, Rdi, R8, R9, R10, R11, R12, R13, R14, R15, Rip;
    DWORD EFlags;
    XSAVE_FORMAT_LX FltSave;
};
struct EXCEPTION_RECORD {
    DWORD ExceptionCode;
    DWORD NumberParameters;
    void* ExceptionAddress;
    ULONG_PTR ExceptionInformation[2];
};
struct EXCEPTION_POINTERS { EXCEPTION_RECORD* ExceptionRecord; CONTEXT* ContextRecord; };
typedef EXCEPTION_POINTERS* PEXCEPTION_POINTERS;
#define EXCEPTION_ACCESS_VIOLATION 0xC0000005u
#define EXCEPTION_INT_DIVIDE_BY_ZERO 0xC0000094u
#endif

extern "C" void fe9_wgpipe_write(unsigned size, unsigned long long v);
extern "C" void fe9_count_fault_site(uintptr_t pc, uintptr_t lr);   /* os_min.cpp */

static bool winLookupSym(uintptr_t addr, char* outName, size_t outCap, uintptr_t* outDisp) {
    Dl_info di;
    if (dladdr((void*)addr, &di) && di.dli_sname) {
        snprintf(outName, outCap, "%s", di.dli_sname);
        if (outDisp) *outDisp = addr - (uintptr_t)di.dli_saddr;
        return true;
    }
    snprintf(outName, outCap, "?");
    if (outDisp) *outDisp = 0;
    return false;
}

static uintptr_t sPipePc[1024];
static unsigned long long sPipeN[1024];
static void countPipe(uintptr_t pc) {
    unsigned h = (unsigned)(pc >> 2) * 2654435761u >> 22;
    for (unsigned i = 0; i < 1024; i++, h = (h + 1) & 1023) {
        uintptr_t e = __atomic_load_n(&sPipePc[h], __ATOMIC_RELAXED);
        if (!e && __atomic_compare_exchange_n(&sPipePc[h], &e, pc, false, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) e = pc;
        if (e == pc) { __atomic_fetch_add(&sPipeN[h], 1, __ATOMIC_RELAXED); return; }
    }
}
extern "C" void fe9_wgpipe_report(void) {
    if (!getenv("FE9_TRACE_WGPIPE")) return;
    struct Entry { std::string fn; unsigned long long n; };
    Entry f[1024];
    int nf = 0;
    unsigned long long tot = 0;
    for (int i = 0; i < 1024; i++) {
        if (!sPipePc[i]) continue;
        char name[256];
        winLookupSym(sPipePc[i], name, sizeof name, NULL);
        int j = 0;
        while (j < nf && f[j].fn != name) j++;
        if (j == nf) { f[nf].fn = name; f[nf].n = 0; nf++; }
        f[j].n += sPipeN[i];
        tot += sPipeN[i];
    }
    fprintf(stderr, "fe9: wgpipe fault stores: %llu total\n", tot);
    for (int k = 0; k < nf; k++)
        for (int j = k + 1; j < nf; j++)
            if (f[j].n > f[k].n) { auto t = f[k]; f[k] = f[j]; f[j] = t; }
    for (int k = 0; k < nf; k++) fprintf(stderr, "fe9: wgpipe %12llu %s\n", f[k].n, f[k].fn.c_str());
}

static ZydisDecoder sZydisDecoder;

static DWORD64* gprBasePtr(CONTEXT* ctx, ZydisRegister reg, unsigned* bits, bool* high8) {
    *high8 = false;
    switch (reg) {
        case ZYDIS_REGISTER_RAX: *bits = 64; return &ctx->Rax;
        case ZYDIS_REGISTER_RCX: *bits = 64; return &ctx->Rcx;
        case ZYDIS_REGISTER_RDX: *bits = 64; return &ctx->Rdx;
        case ZYDIS_REGISTER_RBX: *bits = 64; return &ctx->Rbx;
        case ZYDIS_REGISTER_RSP: *bits = 64; return &ctx->Rsp;
        case ZYDIS_REGISTER_RBP: *bits = 64; return &ctx->Rbp;
        case ZYDIS_REGISTER_RSI: *bits = 64; return &ctx->Rsi;
        case ZYDIS_REGISTER_RDI: *bits = 64; return &ctx->Rdi;
        case ZYDIS_REGISTER_R8:  *bits = 64; return &ctx->R8;
        case ZYDIS_REGISTER_R9:  *bits = 64; return &ctx->R9;
        case ZYDIS_REGISTER_R10: *bits = 64; return &ctx->R10;
        case ZYDIS_REGISTER_R11: *bits = 64; return &ctx->R11;
        case ZYDIS_REGISTER_R12: *bits = 64; return &ctx->R12;
        case ZYDIS_REGISTER_R13: *bits = 64; return &ctx->R13;
        case ZYDIS_REGISTER_R14: *bits = 64; return &ctx->R14;
        case ZYDIS_REGISTER_R15: *bits = 64; return &ctx->R15;

        case ZYDIS_REGISTER_EAX:  *bits = 32; return &ctx->Rax;
        case ZYDIS_REGISTER_ECX:  *bits = 32; return &ctx->Rcx;
        case ZYDIS_REGISTER_EDX:  *bits = 32; return &ctx->Rdx;
        case ZYDIS_REGISTER_EBX:  *bits = 32; return &ctx->Rbx;
        case ZYDIS_REGISTER_ESP:  *bits = 32; return &ctx->Rsp;
        case ZYDIS_REGISTER_EBP:  *bits = 32; return &ctx->Rbp;
        case ZYDIS_REGISTER_ESI:  *bits = 32; return &ctx->Rsi;
        case ZYDIS_REGISTER_EDI:  *bits = 32; return &ctx->Rdi;
        case ZYDIS_REGISTER_R8D:  *bits = 32; return &ctx->R8;
        case ZYDIS_REGISTER_R9D:  *bits = 32; return &ctx->R9;
        case ZYDIS_REGISTER_R10D: *bits = 32; return &ctx->R10;
        case ZYDIS_REGISTER_R11D: *bits = 32; return &ctx->R11;
        case ZYDIS_REGISTER_R12D: *bits = 32; return &ctx->R12;
        case ZYDIS_REGISTER_R13D: *bits = 32; return &ctx->R13;
        case ZYDIS_REGISTER_R14D: *bits = 32; return &ctx->R14;
        case ZYDIS_REGISTER_R15D: *bits = 32; return &ctx->R15;

        case ZYDIS_REGISTER_AX:   *bits = 16; return &ctx->Rax;
        case ZYDIS_REGISTER_CX:   *bits = 16; return &ctx->Rcx;
        case ZYDIS_REGISTER_DX:   *bits = 16; return &ctx->Rdx;
        case ZYDIS_REGISTER_BX:   *bits = 16; return &ctx->Rbx;
        case ZYDIS_REGISTER_SP:   *bits = 16; return &ctx->Rsp;
        case ZYDIS_REGISTER_BP:   *bits = 16; return &ctx->Rbp;
        case ZYDIS_REGISTER_SI:   *bits = 16; return &ctx->Rsi;
        case ZYDIS_REGISTER_DI:   *bits = 16; return &ctx->Rdi;
        case ZYDIS_REGISTER_R8W:  *bits = 16; return &ctx->R8;
        case ZYDIS_REGISTER_R9W:  *bits = 16; return &ctx->R9;
        case ZYDIS_REGISTER_R10W: *bits = 16; return &ctx->R10;
        case ZYDIS_REGISTER_R11W: *bits = 16; return &ctx->R11;
        case ZYDIS_REGISTER_R12W: *bits = 16; return &ctx->R12;
        case ZYDIS_REGISTER_R13W: *bits = 16; return &ctx->R13;
        case ZYDIS_REGISTER_R14W: *bits = 16; return &ctx->R14;
        case ZYDIS_REGISTER_R15W: *bits = 16; return &ctx->R15;

        case ZYDIS_REGISTER_AL:   *bits = 8; return &ctx->Rax;
        case ZYDIS_REGISTER_CL:   *bits = 8; return &ctx->Rcx;
        case ZYDIS_REGISTER_DL:   *bits = 8; return &ctx->Rdx;
        case ZYDIS_REGISTER_BL:   *bits = 8; return &ctx->Rbx;
        case ZYDIS_REGISTER_SPL:  *bits = 8; return &ctx->Rsp;
        case ZYDIS_REGISTER_BPL:  *bits = 8; return &ctx->Rbp;
        case ZYDIS_REGISTER_SIL:  *bits = 8; return &ctx->Rsi;
        case ZYDIS_REGISTER_DIL:  *bits = 8; return &ctx->Rdi;
        case ZYDIS_REGISTER_R8B:  *bits = 8; return &ctx->R8;
        case ZYDIS_REGISTER_R9B:  *bits = 8; return &ctx->R9;
        case ZYDIS_REGISTER_R10B: *bits = 8; return &ctx->R10;
        case ZYDIS_REGISTER_R11B: *bits = 8; return &ctx->R11;
        case ZYDIS_REGISTER_R12B: *bits = 8; return &ctx->R12;
        case ZYDIS_REGISTER_R13B: *bits = 8; return &ctx->R13;
        case ZYDIS_REGISTER_R14B: *bits = 8; return &ctx->R14;
        case ZYDIS_REGISTER_R15B: *bits = 8; return &ctx->R15;

        case ZYDIS_REGISTER_AH: *bits = 8; *high8 = true; return &ctx->Rax;
        case ZYDIS_REGISTER_CH: *bits = 8; *high8 = true; return &ctx->Rcx;
        case ZYDIS_REGISTER_DH: *bits = 8; *high8 = true; return &ctx->Rdx;
        case ZYDIS_REGISTER_BH: *bits = 8; *high8 = true; return &ctx->Rbx;
        default: return nullptr;
    }
}

static bool readGpr(CONTEXT* ctx, ZydisRegister reg, uint64_t* outVal) {
    unsigned bits = 0;
    bool high8 = false;
    DWORD64* p = gprBasePtr(ctx, reg, &bits, &high8);
    if (!p) return false;
    if (high8) { *outVal = (*p >> 8) & 0xFFull; return true; }
    switch (bits) {
        case 8:  *outVal = *p & 0xFFull; break;
        case 16: *outVal = *p & 0xFFFFull; break;
        case 32: *outVal = *p & 0xFFFFFFFFull; break;
        case 64: *outVal = *p; break;
        default: return false;
    }
    return true;
}

static bool writeGpr(CONTEXT* ctx, ZydisRegister reg, uint64_t val) {
    unsigned bits = 0;
    bool high8 = false;
    DWORD64* p = gprBasePtr(ctx, reg, &bits, &high8);
    if (!p) return false;
    if (high8) { *p = (*p & ~0xFF00ull) | ((val & 0xFFull) << 8); return true; }
    switch (bits) {
        case 8:  *p = (*p & ~0xFFull) | (val & 0xFFull); break;
        case 16: *p = (*p & ~0xFFFFull) | (val & 0xFFFFull); break;
        case 32: *p = val & 0xFFFFFFFFull; break; /* x86-64: 32-bit write zero-extends to 64-bit */
        case 64: *p = val; break;
        default: return false;
    }
    return true;
}

static M128A* xmmPtr(CONTEXT* ctx, ZydisRegister reg) {
    if (reg >= ZYDIS_REGISTER_XMM0 && reg <= ZYDIS_REGISTER_XMM15)
        return &ctx->FltSave.XmmRegisters[reg - ZYDIS_REGISTER_XMM0];
    return nullptr;
}

static void setFlagsLogic(CONTEXT* ctx, uint64_t res, unsigned bits) {
    uint64_t mask = bits == 64 ? ~0ull : ((1ull << bits) - 1ull);
    uint64_t sign = 1ull << (bits - 1);
    uint64_t r = res & mask;
    DWORD f = ctx->EFlags & ~(0x001u | 0x004u | 0x040u | 0x080u | 0x800u);
    if (r == 0) f |= 0x040u;                                          /* ZF */
    if (r & sign) f |= 0x080u;                                        /* SF */
    if ((__builtin_popcount((unsigned)(r & 0xFFu)) & 1) == 0) f |= 0x004u; /* PF */
    ctx->EFlags = f;
}

static void setFlagsSub(CONTEXT* ctx, uint64_t lhs, uint64_t rhs, unsigned bits) {
    uint64_t mask = bits == 64 ? ~0ull : ((1ull << bits) - 1ull);
    uint64_t sign = 1ull << (bits - 1);
    uint64_t a = lhs & mask, b = rhs & mask, r = (a - b) & mask;
    DWORD f = ctx->EFlags & ~(0x001u | 0x004u | 0x010u | 0x040u | 0x080u | 0x800u);
    if (a < b) f |= 0x001u;                                           /* CF */
    if (r == 0) f |= 0x040u;                                          /* ZF */
    if (r & sign) f |= 0x080u;                                        /* SF */
    if ((__builtin_popcount((unsigned)(r & 0xFFu)) & 1) == 0) f |= 0x004u; /* PF */
    if (((a ^ b) & (a ^ r)) & sign) f |= 0x800u;                      /* OF */
    if ((a ^ b ^ r) & 0x10u) f |= 0x010u;                             /* AF */
    ctx->EFlags = f;
}

static void setFlagsAdd(CONTEXT* ctx, uint64_t lhs, uint64_t rhs, unsigned bits) {
    uint64_t mask = bits == 64 ? ~0ull : ((1ull << bits) - 1ull);
    uint64_t sign = 1ull << (bits - 1);
    uint64_t a = lhs & mask, b = rhs & mask, r = (a + b) & mask;
    DWORD f = ctx->EFlags & ~(0x001u | 0x004u | 0x010u | 0x040u | 0x080u | 0x800u);
    if (r < a) f |= 0x001u;                                           /* CF */
    if (r == 0) f |= 0x040u;                                          /* ZF */
    if (r & sign) f |= 0x080u;                                        /* SF */
    if ((__builtin_popcount((unsigned)(r & 0xFFu)) & 1) == 0) f |= 0x004u; /* PF */
    if ((~(a ^ b) & (a ^ r)) & sign) f |= 0x800u;                     /* OF */
    if ((a ^ b ^ r) & 0x10u) f |= 0x010u;                             /* AF */
    ctx->EFlags = f;
}

static bool emulateHwWin64(PEXCEPTION_POINTERS ep) {
    EXCEPTION_RECORD* er = ep->ExceptionRecord;
    CONTEXT* ctx = ep->ContextRecord;
    if (!er || !ctx || er->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || er->NumberParameters < 2)
        return false;
    ULONG_PTR accessType = er->ExceptionInformation[0];
    uintptr_t a = (uintptr_t)er->ExceptionInformation[1];
    /* Skip instruction-fetch faults (DEP/execute or fault at RIP) */
    if (accessType == 8 || a == (uintptr_t)ctx->Rip) return false;

    /* On x86-64 Windows, #GP(0) from misaligned SSE (movaps/movapd/movdqa on 4/8-byte aligned
       Wii globals like lbl_8036DE28) arrives as ACCESS_VIOLATION with fault address ~0ull.
       Decode the instruction early to compute the true effective address. */
    ZydisDecodedInstruction instr;
    ZydisDecodedOperand operands[ZYDIS_MAX_OPERAND_COUNT];
    bool decoded = false;
    bool gpAlign = false;
    if (a == ~(uintptr_t)0) {
        if (!ZYAN_SUCCESS(ZydisDecoderDecodeFull(&sZydisDecoder, (const void*)ctx->Rip, 15, &instr, operands)))
            return false;
        decoded = true;
        for (ZyanU8 i = 0; i < instr.operand_count_visible; i++) {
            if (operands[i].type == ZYDIS_OPERAND_TYPE_MEMORY) {
                uint64_t ea = 0;
                if (operands[i].mem.base == ZYDIS_REGISTER_RIP) {
                    ea = ctx->Rip + instr.length;
                } else if (operands[i].mem.base != ZYDIS_REGISTER_NONE) {
                    uint64_t b = 0;
                    if (!readGpr(ctx, operands[i].mem.base, &b)) return false;
                    ea = b;
                }
                if (operands[i].mem.index != ZYDIS_REGISTER_NONE) {
                    uint64_t idx = 0;
                    if (!readGpr(ctx, operands[i].mem.index, &idx)) return false;
                    ea += idx * operands[i].mem.scale;
                }
                if (operands[i].mem.disp.has_displacement)
                    ea = (uint64_t)((int64_t)ea + operands[i].mem.disp.value);
                a = (uintptr_t)ea;
                gpAlign = true;
                break;
            }
        }
        if (!gpAlign) return false;
    }

    /* Sign-extended Wii address (an s32 that held a pointer, sign-extended to 64-bit) */
    if ((a >> 32) == 0xFFFFFFFFu && (uint32_t)a >= 0x80000000u && (uint32_t)a < 0xCD000000u) {
        if (getenv("FE9_TRACE_RAWPTR")) {
            static uintptr_t seen[256];
            static int nseen;
            uintptr_t pc = (uintptr_t)ctx->Rip;
            bool found = false;
            for (int i = 0; i < nseen; i++) found |= seen[i] == pc;
            if (!found && nseen < 256) {
                seen[nseen++] = pc;
                char name[256];
                uintptr_t disp = 0;
                if (winLookupSym(pc, name, sizeof name, &disp))
                    fprintf(stderr, "fe9: sign-extended Wii address %#llx used at %s+%#llx\n",
                            (unsigned long long)a, name, (unsigned long long)disp);
            }
        }
        a = (uint32_t)a;
    }

    /* GameCube: MEM1 (with the mod extension up to FE9_MEM1_HI), widened statics, the uncached
       MEM1 mirror; for #GP (misaligned SSE) also host memory and the executable */
    bool ram = (a >= FE9_MEM1_LO && a < FE9_MEM1_HI) ||
               (a >= FE9_WIDE_LO && a < FE9_WIDE_HI) ||
               (a >= 0xC0000000u && a < 0xC0000000u + (FE9_MEM1_HI - FE9_MEM1_LO)) ||
               (gpAlign && ((a >= FE9_HOSTMEM_LO && a < FE9_HOSTMEM_HI) ||
                            (a >= 0x40000000u && a < 0x48000000u)));

    /* NULL + small offset page (reads return 0, writes discarded) */
    bool low = (a >= 0x4u && a < 0x10000u) ||
               (fe9_win && a >= fe9_win && (a - fe9_win) >= 0x4u && (a - fe9_win) < 0x10000u);
    if (low && fe9_win && a >= fe9_win) a -= fe9_win;
    if (low) {
        static uintptr_t seen[64];
        static int nseen;
        uintptr_t pc = (uintptr_t)ctx->Rip;
        bool found = false;
        for (int i = 0; i < nseen; i++) found |= seen[i] == pc;
        if (!found && nseen < 64) {
            seen[nseen++] = pc;
            char name[256];
            uintptr_t disp = 0;
            if (winLookupSym(pc, name, sizeof name, &disp))
                fprintf(stderr, "fe9: null-page access %#llx at %s+%#llx (emulated as a read of 0)\n",
                        (unsigned long long)a, name, (unsigned long long)disp);
        }
    }

    bool hw = (a >= 0xCC000000u && a < 0xCD000000u);
    if (!ram && !low && !hw) return false;

    if (!decoded && !ZYAN_SUCCESS(ZydisDecoderDecodeFull(&sZydisDecoder, (const void*)ctx->Rip, 15, &instr, operands)))
        return false;

    auto memRead = [&](void* dst, size_t n) {
        if (ram) {
            memcpy(dst, (const void*)(fe9_win + a), n);
        } else {
            memset(dst, 0, n);
        }
    };
    auto memWrite = [&](const void* src, size_t n) {
        if (ram) {
            memcpy((void*)(fe9_win + a), src, n);
        } else if (hw && a >= 0xCC008000u && a < 0xCC008008u) {
            unsigned long long v = 0;
            size_t nb = n > 8 ? 8 : n;
            memcpy(&v, src, nb);
            static const bool trace = getenv("FE9_TRACE_WGPIPE") != nullptr;
            if (trace) countPipe((uintptr_t)ctx->Rip);
            fe9_wgpipe_write((unsigned)nb, v);
        }
    };
    auto immVal = [](const ZydisDecodedOperand& op) -> uint64_t {
        return op.imm.is_signed ? (uint64_t)op.imm.value.s : op.imm.value.u;
    };

    /* String instructions (LODS* / STOS*) */
    switch (instr.mnemonic) {
        case ZYDIS_MNEMONIC_LODSB:
        case ZYDIS_MNEMONIC_LODSW:
        case ZYDIS_MNEMONIC_LODSD:
        case ZYDIS_MNEMONIC_LODSQ: {
            size_t sz = instr.mnemonic == ZYDIS_MNEMONIC_LODSB ? 1 :
                        instr.mnemonic == ZYDIS_MNEMONIC_LODSW ? 2 :
                        instr.mnemonic == ZYDIS_MNEMONIC_LODSD ? 4 : 8;
            ZydisRegister dstReg = sz == 1 ? ZYDIS_REGISTER_AL :
                                   sz == 2 ? ZYDIS_REGISTER_AX :
                                   sz == 4 ? ZYDIS_REGISTER_EAX : ZYDIS_REGISTER_RAX;
            bool rep = (instr.attributes & ZYDIS_ATTRIB_HAS_REP) != 0;
            if (rep && ctx->Rcx == 0) { ctx->Rip += instr.length; return true; }
            uint64_t v = 0;
            memRead(&v, sz);
            writeGpr(ctx, dstReg, v);
            int64_t delta = (ctx->EFlags & 0x400u) ? -(int64_t)sz : (int64_t)sz;
            ctx->Rsi = (DWORD64)((int64_t)ctx->Rsi + delta);
            if (!rep || --ctx->Rcx == 0) ctx->Rip += instr.length;
            return true;
        }
        case ZYDIS_MNEMONIC_STOSB:
        case ZYDIS_MNEMONIC_STOSW:
        case ZYDIS_MNEMONIC_STOSD:
        case ZYDIS_MNEMONIC_STOSQ: {
            size_t sz = instr.mnemonic == ZYDIS_MNEMONIC_STOSB ? 1 :
                        instr.mnemonic == ZYDIS_MNEMONIC_STOSW ? 2 :
                        instr.mnemonic == ZYDIS_MNEMONIC_STOSD ? 4 : 8;
            bool rep = (instr.attributes & ZYDIS_ATTRIB_HAS_REP) != 0;
            if (rep && ctx->Rcx == 0) { ctx->Rip += instr.length; return true; }
            uint64_t v = ctx->Rax;
            memWrite(&v, sz);
            int64_t delta = (ctx->EFlags & 0x400u) ? -(int64_t)sz : (int64_t)sz;
            ctx->Rdi = (DWORD64)((int64_t)ctx->Rdi + delta);
            if (!rep || --ctx->Rcx == 0) ctx->Rip += instr.length;
            return true;
        }
        default: break;
    }

    if (instr.operand_count_visible < 2) return false;
    const ZydisDecodedOperand& op0 = operands[0];
    const ZydisDecodedOperand& op1 = operands[1];

    /* Loads: reg <- [mem] */
    if (op0.type == ZYDIS_OPERAND_TYPE_REGISTER && op1.type == ZYDIS_OPERAND_TYPE_MEMORY) {
        size_t bytes = op1.size / 8;
        switch (instr.mnemonic) {
            case ZYDIS_MNEMONIC_MOV:
            case ZYDIS_MNEMONIC_MOVZX: {
                uint64_t v = 0;
                if (bytes == 0 || bytes > 8) return false;
                memRead(&v, bytes);
                if (!writeGpr(ctx, op0.reg.value, v)) return false;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSX:
            case ZYDIS_MNEMONIC_MOVSXD: {
                uint64_t v = 0;
                if (bytes == 0 || bytes > 4) return false;
                memRead(&v, bytes);
                int sh = 64 - 8 * (int)bytes;
                v = (uint64_t)((int64_t)(v << sh) >> sh);
                if (!writeGpr(ctx, op0.reg.value, v)) return false;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSS:
            case ZYDIS_MNEMONIC_VMOVSS:
            case ZYDIS_MNEMONIC_MOVD:
            case ZYDIS_MNEMONIC_VMOVD: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                uint32_t v = 0;
                memRead(&v, 4);
                x->Low = v;
                x->High = 0;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSD:
            case ZYDIS_MNEMONIC_VMOVSD:
            case ZYDIS_MNEMONIC_MOVQ:
            case ZYDIS_MNEMONIC_VMOVQ: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                uint64_t v = 0;
                memRead(&v, 8);
                x->Low = v;
                x->High = 0;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVAPS:
            case ZYDIS_MNEMONIC_VMOVAPS:
            case ZYDIS_MNEMONIC_MOVUPS:
            case ZYDIS_MNEMONIC_VMOVUPS:
            case ZYDIS_MNEMONIC_MOVDQA:
            case ZYDIS_MNEMONIC_VMOVDQA:
            case ZYDIS_MNEMONIC_MOVDQU:
            case ZYDIS_MNEMONIC_VMOVDQU:
            case ZYDIS_MNEMONIC_LDDQU:
            case ZYDIS_MNEMONIC_VLDDQU: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                M128A v{};
                memRead(&v, 16);
                *x = v;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVLPS:
            case ZYDIS_MNEMONIC_MOVLPD: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                uint64_t v = 0;
                memRead(&v, 8);
                x->Low = v;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVHPS:
            case ZYDIS_MNEMONIC_MOVHPD: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                int64_t v = 0;
                memRead(&v, 8);
                x->High = v;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_CMP:
            case ZYDIS_MNEMONIC_TEST:
            case ZYDIS_MNEMONIC_ADD:
            case ZYDIS_MNEMONIC_SUB:
            case ZYDIS_MNEMONIC_AND:
            case ZYDIS_MNEMONIC_OR:
            case ZYDIS_MNEMONIC_XOR: {
                uint64_t lhs = 0, rhs = 0;
                if (bytes == 0 || bytes > 8 || !readGpr(ctx, op0.reg.value, &lhs)) return false;
                memRead(&rhs, bytes);
                unsigned bits = (unsigned)(bytes * 8);
                if (instr.mnemonic == ZYDIS_MNEMONIC_CMP) {
                    setFlagsSub(ctx, lhs, rhs, bits);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_TEST) {
                    setFlagsLogic(ctx, lhs & rhs, bits);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_ADD) {
                    setFlagsAdd(ctx, lhs, rhs, bits);
                    writeGpr(ctx, op0.reg.value, lhs + rhs);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_SUB) {
                    setFlagsSub(ctx, lhs, rhs, bits);
                    writeGpr(ctx, op0.reg.value, lhs - rhs);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_AND) {
                    uint64_t r = lhs & rhs;
                    setFlagsLogic(ctx, r, bits);
                    writeGpr(ctx, op0.reg.value, r);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_OR) {
                    uint64_t r = lhs | rhs;
                    setFlagsLogic(ctx, r, bits);
                    writeGpr(ctx, op0.reg.value, r);
                } else { /* XOR */
                    uint64_t r = lhs ^ rhs;
                    setFlagsLogic(ctx, r, bits);
                    writeGpr(ctx, op0.reg.value, r);
                }
                ctx->Rip += instr.length;
                return true;
            }
            default: break;
        }
    }

    /* Stores and memory-dst compares/ALU: [mem] <- reg / imm */
    if (op0.type == ZYDIS_OPERAND_TYPE_MEMORY) {
        size_t bytes = op0.size / 8;
        switch (instr.mnemonic) {
            case ZYDIS_MNEMONIC_MOV: {
                uint64_t v = 0;
                if (bytes == 0 || bytes > 8) return false;
                if (op1.type == ZYDIS_OPERAND_TYPE_REGISTER) {
                    if (!readGpr(ctx, op1.reg.value, &v)) return false;
                } else if (op1.type == ZYDIS_OPERAND_TYPE_IMMEDIATE) {
                    v = immVal(op1);
                } else {
                    return false;
                }
                memWrite(&v, bytes);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSS:
            case ZYDIS_MNEMONIC_VMOVSS:
            case ZYDIS_MNEMONIC_MOVD:
            case ZYDIS_MNEMONIC_VMOVD: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                uint32_t v = (uint32_t)x->Low;
                memWrite(&v, 4);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSD:
            case ZYDIS_MNEMONIC_VMOVSD:
            case ZYDIS_MNEMONIC_MOVQ:
            case ZYDIS_MNEMONIC_VMOVQ: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                uint64_t v = x->Low;
                memWrite(&v, 8);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVAPS:
            case ZYDIS_MNEMONIC_VMOVAPS:
            case ZYDIS_MNEMONIC_MOVUPS:
            case ZYDIS_MNEMONIC_VMOVUPS:
            case ZYDIS_MNEMONIC_MOVDQA:
            case ZYDIS_MNEMONIC_VMOVDQA:
            case ZYDIS_MNEMONIC_MOVDQU:
            case ZYDIS_MNEMONIC_VMOVDQU: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                memWrite(x, 16);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVLPS:
            case ZYDIS_MNEMONIC_MOVLPD: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                uint64_t v = x->Low;
                memWrite(&v, 8);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVHPS:
            case ZYDIS_MNEMONIC_MOVHPD: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                int64_t v = x->High;
                memWrite(&v, 8);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_CMP:
            case ZYDIS_MNEMONIC_TEST:
            case ZYDIS_MNEMONIC_ADD:
            case ZYDIS_MNEMONIC_SUB:
            case ZYDIS_MNEMONIC_AND:
            case ZYDIS_MNEMONIC_OR:
            case ZYDIS_MNEMONIC_XOR: {
                if (bytes == 0 || bytes > 8) return false;
                uint64_t lhs = 0, rhs = 0;
                memRead(&lhs, bytes);
                if (op1.type == ZYDIS_OPERAND_TYPE_REGISTER) {
                    if (!readGpr(ctx, op1.reg.value, &rhs)) return false;
                } else if (op1.type == ZYDIS_OPERAND_TYPE_IMMEDIATE) {
                    rhs = immVal(op1);
                } else {
                    return false;
                }
                unsigned bits = (unsigned)(bytes * 8);
                if (instr.mnemonic == ZYDIS_MNEMONIC_CMP) {
                    setFlagsSub(ctx, lhs, rhs, bits);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_TEST) {
                    setFlagsLogic(ctx, lhs & rhs, bits);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_ADD) {
                    uint64_t r = lhs + rhs;
                    setFlagsAdd(ctx, lhs, rhs, bits);
                    memWrite(&r, bytes);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_SUB) {
                    uint64_t r = lhs - rhs;
                    setFlagsSub(ctx, lhs, rhs, bits);
                    memWrite(&r, bytes);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_AND) {
                    uint64_t r = lhs & rhs;
                    setFlagsLogic(ctx, r, bits);
                    memWrite(&r, bytes);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_OR) {
                    uint64_t r = lhs | rhs;
                    setFlagsLogic(ctx, r, bits);
                    memWrite(&r, bytes);
                } else { /* XOR */
                    uint64_t r = lhs ^ rhs;
                    setFlagsLogic(ctx, r, bits);
                    memWrite(&r, bytes);
                }
                ctx->Rip += instr.length;
                return true;
            }
            default: break;
        }
    }

    return false;
}

/* Integer division by 0 in game code. PPC divw / divwu do not trap: the quotient is 0, or -1 for a
   negative signed dividend (from memory of Dolphin's divwx, not checked), and the game's remainder (a - q * b) is a. arm64
   returns 0. x86 raises #DE, so give the PPC result and go on; each site is logged once. Only for
   code of this executable: a division by 0 in a DLL is not the game's. */
static bool emulateDivByZero(PEXCEPTION_POINTERS ep) {
    CONTEXT* ctx = ep->ContextRecord;
    static uintptr_t lo, hi;
#ifdef _WIN32
    if (!hi) {
        lo = (uintptr_t)GetModuleHandleW(NULL);
        const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(lo + ((const IMAGE_DOS_HEADER*)lo)->e_lfanew);
        hi = lo + nt->OptionalHeader.SizeOfImage;
    }
#else
    if (!hi) {
        lo = fe9_text_lo;
        hi = fe9_text_hi;
    }
#endif
    if (ctx->Rip < lo || ctx->Rip >= hi) return false;
    ZydisDecodedInstruction in;
    ZydisDecodedOperand ops[ZYDIS_MAX_OPERAND_COUNT];
    if (!ZYAN_SUCCESS(ZydisDecoderDecodeFull(&sZydisDecoder, (const void*)ctx->Rip, 15, &in, ops))) return false;
    if (in.mnemonic != ZYDIS_MNEMONIC_DIV && in.mnemonic != ZYDIS_MNEMONIC_IDIV) return false;
    const unsigned bits = ops[0].size;   /* the divisor; the dividend is twice as wide (ax, dx:ax, edx:eax, rdx:rax) */
    const bool sgn = in.mnemonic == ZYDIS_MNEMONIC_IDIV;
    uint64_t& ax = *(uint64_t*)&ctx->Rax;
    uint64_t& dx = *(uint64_t*)&ctx->Rdx;
    if (bits == 8) {
        const uint64_t q = sgn && (ax & 0x8000) ? 0xFF : 0;
        ax = (ax & ~0xFFFFull) | (ax & 0xFF) << 8 | q;   /* ah = remainder, al = quotient */
    } else if (bits == 16 || bits == 32 || bits == 64) {
        const uint64_t mask = bits == 64 ? ~0ull : (1ull << bits) - 1;
        const uint64_t keep = bits == 16 ? ~mask : 0;   /* 32-bit results clear the upper half */
        const uint64_t q = sgn && (dx >> (bits - 1) & 1) ? mask : 0, rem = ax & mask;
        ax = (ax & keep) | q;
        dx = (dx & keep) | rem;
    } else {
        return false;
    }
    static uintptr_t seen[64];
    static unsigned nSeen;
    bool known = false;
    for (unsigned i = 0; i < nSeen; i++) known |= seen[i] == ctx->Rip;
    if (!known && nSeen < 64) {
        seen[nSeen++] = ctx->Rip;
        char sym[256];
        uintptr_t disp = 0;
        winLookupSym(ctx->Rip, sym, sizeof sym, &disp);
        fprintf(stderr, "fe9: integer division by 0 at %#llx %s+%#llx: PPC result used (reported once)\n",
                (unsigned long long)ctx->Rip, sym, (unsigned long long)disp);
    }
    ctx->Rip += in.length;
    return true;
}

#ifndef _WIN32
/* ucontext <-> the CONTEXT the emulation works on */
static const int kGregOf[17] = {REG_RAX, REG_RCX, REG_RDX, REG_RBX, REG_RSP, REG_RBP, REG_RSI, REG_RDI,
                                REG_R8, REG_R9, REG_R10, REG_R11, REG_R12, REG_R13, REG_R14, REG_R15, REG_RIP};
static void ctxFromUc(CONTEXT* c, const ucontext_t* uc) {
    DWORD64* r = &c->Rax;
    for (int i = 0; i < 17; i++) r[i] = (DWORD64)uc->uc_mcontext.gregs[kGregOf[i]];
    c->EFlags = (DWORD)uc->uc_mcontext.gregs[REG_EFL];
    if (uc->uc_mcontext.fpregs) memcpy(c->FltSave.XmmRegisters, uc->uc_mcontext.fpregs->_xmm, sizeof c->FltSave.XmmRegisters);
    else memset(c->FltSave.XmmRegisters, 0, sizeof c->FltSave.XmmRegisters);
}
static void ctxToUc(const CONTEXT* c, ucontext_t* uc) {
    const DWORD64* r = &c->Rax;
    for (int i = 0; i < 17; i++) uc->uc_mcontext.gregs[kGregOf[i]] = (greg_t)r[i];
    uc->uc_mcontext.gregs[REG_EFL] = (greg_t)((uc->uc_mcontext.gregs[REG_EFL] & ~0xFFFull) | (c->EFlags & 0xFFFu));
    if (uc->uc_mcontext.fpregs) memcpy(uc->uc_mcontext.fpregs->_xmm, c->FltSave.XmmRegisters, sizeof c->FltSave.XmmRegisters);
}
#endif

/* A sign-extended GameCube pointer (0xFFFFFFFF_8xxxxxxx: an s32 that held a pointer) used as the
   base or index of a memory access. With the window at 0 the zero-extended value is the right
   host address: clear the upper half of that register and run the instruction again (the
   arm64 build's rebaseFault). In library code (strlen, memcpy ... called with such a pointer,
   often vectorised instructions the emulation does not know) the argument / scratch registers
   holding such values are fixed too: the routine derived its other pointers from them. */
static bool signExtWii(uint64_t v) {
    if ((v >> 32) == 0xFFFFFFFFu && (uint32_t)v >= FE9_MEM1_LO && (uint32_t)v < 0xC3000000u) return true;
    /* two 32-bit slots read as one 64-bit pointer (`T **p` parameters that point at a slot in
       game memory; os_min.cpp rebaseVal on arm64): the low word (the first slot) is the pointer */
    uint32_t hi = (uint32_t)(v >> 32), lo = (uint32_t)v;
    return hi >= FE9_MEM1_LO && hi < FE9_MEM1_HI && lo >= FE9_MEM1_LO && lo < FE9_MEM1_HI;
}
static unsigned long sSignExtFixes;
static bool fixSignExtended(CONTEXT* ctx) {
    ZydisDecodedInstruction in;
    ZydisDecodedOperand ops[ZYDIS_MAX_OPERAND_COUNT];
    if (!ZYAN_SUCCESS(ZydisDecoderDecodeFull(&sZydisDecoder, (const void*)ctx->Rip, 15, &in, ops))) return false;
    bool fixed = false;
    for (ZyanU8 i = 0; i < in.operand_count; i++) {
        if (ops[i].type != ZYDIS_OPERAND_TYPE_MEMORY) continue;
        for (ZydisRegister r : {ops[i].mem.base, ops[i].mem.index}) {
            uint64_t v = 0;
            if (r == ZYDIS_REGISTER_NONE || r == ZYDIS_REGISTER_RIP || !readGpr(ctx, r, &v)) continue;
            unsigned bits = 0;
            bool hi8 = false;
            DWORD64* p = gprBasePtr(ctx, r, &bits, &hi8);
            if (p && bits == 64 && signExtWii(*p)) { *p = (uint32_t)*p; fixed = true; }
        }
    }
    if (!fixed) return false;
    if (ctx->Rip < fe9_text_lo || ctx->Rip >= fe9_text_hi) {
        DWORD64* regs[] = {&ctx->Rdi, &ctx->Rsi, &ctx->Rdx, &ctx->Rcx, &ctx->R8, &ctx->R9, &ctx->Rax, &ctx->R10, &ctx->R11};
        for (DWORD64* p : regs)
            if (signExtWii(*p)) *p = (uint32_t)*p;
    }
    static const bool tr = getenv("FE9_TRACE_REBASE") != nullptr;
    if (tr) {
        static uintptr_t seen[256];
        static int nseen;
        bool found = false;
        for (int i = 0; i < nseen; i++) found |= seen[i] == ctx->Rip;
        if (!found && nseen < 256) {
            seen[nseen++] = ctx->Rip;
            char sym[256];
            uintptr_t disp = 0;
            winLookupSym(ctx->Rip, sym, sizeof sym, &disp);
            fprintf(stderr, "fe9: sign-extended / paired GameCube pointer at %s+%#lx\n", sym, (unsigned long)disp);
        }
    }
    sSignExtFixes++;
    return true;   /* retry the instruction */
}

/* C library calls with a sign-extended GameCube pointer argument (a 32-bit value cast to a
   pointer through a signed type): fixing the faulting registers in the middle of a libc routine
   is not enough, it may already have mixed the bad pointer with a fixed one (vsnprintf took
   end - start of two such pointers as a length). The link wraps these functions
   (-Wl,--wrap=NAME, CMakeLists.txt FE9_LINUX_WRAP): the arguments are zero-extended first. */
static inline const void* fx(const void* p) {
    uintptr_t a = (uintptr_t)p;
    return ((a >> 32) == 0xFFFFFFFFu && (uint32_t)a >= 0x80000000u) ? (const void*)(uintptr_t)(uint32_t)a : p;
}
#define FX(p) ((__typeof__(p))fx(p))
extern "C" {
void* __real_memcpy(void*, const void*, size_t);
void* __real_memmove(void*, const void*, size_t);
void* __real_memset(void*, int, size_t);
int __real_memcmp(const void*, const void*, size_t);
char* __real_strcpy(char*, const char*);
char* __real_strncpy(char*, const char*, size_t);
char* __real_strcat(char*, const char*);
int __real_strcmp(const char*, const char*);
int __real_strncmp(const char*, const char*, size_t);
size_t __real_strlen(const char*);
char* __real_strchr(const char*, int);
char* __real_strrchr(const char*, int);
unsigned long __real_strtoul(const char*, char**, int);
size_t __real_wcslen(const wchar_t*);
int __real_vsnprintf(char*, size_t, const char*, va_list);
void* __wrap_memcpy(void* d, const void* s, size_t n) { return __real_memcpy(FX(d), FX(s), n); }
void* __wrap_memmove(void* d, const void* s, size_t n) { return __real_memmove(FX(d), FX(s), n); }
void* __wrap_memset(void* d, int c, size_t n) { return __real_memset(FX(d), c, n); }
int __wrap_memcmp(const void* a, const void* b, size_t n) { return __real_memcmp(FX(a), FX(b), n); }
char* __wrap_strcpy(char* d, const char* s) { return __real_strcpy(FX(d), FX(s)); }
char* __wrap_strncpy(char* d, const char* s, size_t n) { return __real_strncpy(FX(d), FX(s), n); }
char* __wrap_strcat(char* d, const char* s) { return __real_strcat(FX(d), FX(s)); }
int __wrap_strcmp(const char* a, const char* b) { return __real_strcmp(FX(a), FX(b)); }
int __wrap_strncmp(const char* a, const char* b, size_t n) { return __real_strncmp(FX(a), FX(b), n); }
size_t __wrap_strlen(const char* a) { return __real_strlen(FX(a)); }
char* __wrap_strchr(const char* a, int c) { return __real_strchr(FX(a), c); }
char* __wrap_strrchr(const char* a, int c) { return __real_strrchr(FX(a), c); }
unsigned long __wrap_strtoul(const char* a, char** e, int b) { return __real_strtoul(FX(a), e ? FX(e) : e, b); }
size_t __wrap_wcslen(const wchar_t* a) { return __real_wcslen(FX(a)); }
int __wrap_vsnprintf(char* d, size_t n, const char* f, va_list ap) { return __real_vsnprintf(FX(d), n, FX(f), ap); }
int __wrap_snprintf(char* d, size_t n, const char* f, ...) {
    va_list ap;
    va_start(ap, f);
    int r = __real_vsnprintf(FX(d), n, FX(f), ap);
    va_end(ap);
    return r;
}
}

/* macOS libc's names of stderr / stdout, used by the port's diagnostics in game files */
extern "C" { FILE* __stderrp = stderr; FILE* __stdoutp = stdout; }

static bool sInit;
#ifdef _WIN32
/* os_min.cpp vehHandler: true when the fault was emulated (the context is updated) */
extern "C" bool fe9_x64_emulate_win(PEXCEPTION_POINTERS ep) {
    if (!sInit) {
        ZydisDecoderInit(&sZydisDecoder, ZYDIS_MACHINE_MODE_LONG_64, ZYDIS_STACK_WIDTH_64);
        sInit = true;
    }
    CONTEXT& ctx = *ep->ContextRecord;
    EXCEPTION_RECORD* er = ep->ExceptionRecord;
    const int savedErrno = errno;
    const DWORD lastErr = GetLastError();
    const uintptr_t pc0 = ctx.Rip, sp0 = ctx.Rsp;
    bool done = false;
    if (er->ExceptionCode == EXCEPTION_INT_DIVIDE_BY_ZERO) {
        done = emulateDivByZero(ep);
    } else if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2 &&
               er->ExceptionInformation[1] == ctx.Rip && ((ctx.Rip >> 32) == 0 || (ctx.Rip >> 32) == 0xFFFFFFFFu) &&
               (uint32_t)ctx.Rip - 0x80003100u < 0x00264980u) {
        /* a call through a GameCube code address: continue in the host function (handle table) */
        void* fn = fe9_wii2fn((uint32_t)ctx.Rip);
        if (fn) {
            static const bool tr = getenv("FE9_TRACE_REBASE") != nullptr;
            if (tr) {
                char sym[256];
                uintptr_t disp = 0, ra = *(const uintptr_t*)ctx.Rsp;
                winLookupSym(ra, sym, sizeof sym, &disp);
                fprintf(stderr, "fe9: call through GameCube address %#x from %s+%#lx\n", (uint32_t)ctx.Rip, sym, (unsigned long)disp);
            }
            ctx.Rip = (DWORD64)(uintptr_t)fn;
            done = true;
        }
    } else if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
        done = fixSignExtended(&ctx) || emulateHwWin64(ep);
    }
    if (done) {
        static const bool cnt = getenv("FE9_TRACE_REBASE") && !strcmp(getenv("FE9_TRACE_REBASE"), "count");
        if (cnt) fe9_count_fault_site(pc0, *(const uintptr_t*)sp0);
    }
    SetLastError(lastErr);
    errno = savedErrno;
    return done;
}
extern "C" void fe9_x64_dump_ctx(const CONTEXT* cp) {
    if (!cp) return;
    const CONTEXT& c = *cp;
#else
/* os_min.cpp crash(): true when the fault was emulated (the context is updated) */
extern "C" bool fe9_x64_emulate(int sig, siginfo_t* si, void* ucv) {
    ucontext_t* uc = (ucontext_t*)ucv;
    if (!uc || !(sig == SIGSEGV || sig == SIGBUS || sig == SIGFPE)) return false;
    if (!sInit) {
        ZydisDecoderInit(&sZydisDecoder, ZYDIS_MACHINE_MODE_LONG_64, ZYDIS_STACK_WIDTH_64);
        sInit = true;
    }
    int savedErrno = errno;
    CONTEXT ctx;
    ctxFromUc(&ctx, uc);
    EXCEPTION_RECORD er;
    memset(&er, 0, sizeof er);
    EXCEPTION_POINTERS ep = {&er, &ctx};
    er.ExceptionAddress = (void*)ctx.Rip;
    bool done = false;
    if (sig == SIGFPE && si && si->si_code == FPE_INTDIV) {
        er.ExceptionCode = EXCEPTION_INT_DIVIDE_BY_ZERO;
        done = emulateDivByZero(&ep);
    } else if ((sig == SIGSEGV || sig == SIGBUS) && si && (uintptr_t)si->si_addr == ctx.Rip &&
               ((ctx.Rip >> 32) == 0 || (ctx.Rip >> 32) == 0xFFFFFFFFu) &&
               (uint32_t)ctx.Rip - 0x80003100u < 0x00264980u) {
        /* a call through a GameCube code address (a function pointer kept in a 32-bit slot that
           did not go through fe9_p32): continue in the host function (handle table). The return
           address is already on the stack, so only rip changes (os_min.cpp rebaseFault on arm64) */
        void* fn = fe9_wii2fn((uint32_t)ctx.Rip);
        if (fn) {
            static const bool tr = getenv("FE9_TRACE_REBASE") != nullptr;
            if (tr) {
                char sym[256];
                uintptr_t disp = 0, ra = *(const uintptr_t*)ctx.Rsp;
                winLookupSym(ra, sym, sizeof sym, &disp);
                fprintf(stderr, "fe9: call through GameCube address %#x from %s+%#lx\n", (uint32_t)ctx.Rip, sym, (unsigned long)disp);
            }
            ctx.Rip = (DWORD64)(uintptr_t)fn;
            done = true;
        }
    } else if (sig == SIGSEGV || sig == SIGBUS) {
        er.ExceptionCode = EXCEPTION_ACCESS_VIOLATION;
        er.NumberParameters = 2;
        /* a #GP (misaligned SSE access, non-canonical address) reports no address: the
           emulation then takes the address from the decoded instruction */
        const bool gp = uc->uc_mcontext.gregs[REG_TRAPNO] == 13 || (si && si->si_code == SI_KERNEL);
        er.ExceptionInformation[0] = (uc->uc_mcontext.gregs[REG_ERR] & 16) ? 8 : ((uc->uc_mcontext.gregs[REG_ERR] & 2) ? 1 : 0);
        er.ExceptionInformation[1] = gp ? ~(ULONG_PTR)0 : (ULONG_PTR)(si ? si->si_addr : 0);
        done = fixSignExtended(&ctx) || emulateHwWin64(&ep);
    }
    if (done) {
        /* FE9_TRACE_REBASE=count: emulated faults per code site (top sites every 10 s, host_main.cpp) */
        static const bool cnt = getenv("FE9_TRACE_REBASE") && !strcmp(getenv("FE9_TRACE_REBASE"), "count");
        if (cnt) fe9_count_fault_site((uintptr_t)uc->uc_mcontext.gregs[REG_RIP], *(const uintptr_t*)uc->uc_mcontext.gregs[REG_RSP]);
        ctxToUc(&ctx, uc);
    }
    errno = savedErrno;
    return done;
}
/* register dump for the crash report */
extern "C" void fe9_x64_dump_regs(void* ucv) {
    if (!ucv) return;
    CONTEXT c;
    ctxFromUc(&c, (const ucontext_t*)ucv);
#endif
    char sym[256];
    uintptr_t disp = 0;
    winLookupSym(c.Rip, sym, sizeof sym, &disp);
    fprintf(stderr, "fe9: rip %016llx (%s+%#llx) rsp %016llx rbp %016llx eflags %08lx\n", (unsigned long long)c.Rip, sym,
            (unsigned long long)disp, (unsigned long long)c.Rsp, (unsigned long long)c.Rbp, (unsigned long)c.EFlags);
    if (c.Rsp && (c.Rip < 0x10000 || c.Rip == (uintptr_t)-1)) {   /* a call through NULL: the caller */
        uintptr_t ra = *(const uintptr_t*)c.Rsp;
        winLookupSym(ra, sym, sizeof sym, &disp);
        fprintf(stderr, "fe9: return address %#lx (%s+%#llx)\n", (unsigned long)ra, sym, (unsigned long long)disp);
    }
    fprintf(stderr, "rax %016llx  rbx %016llx  rcx %016llx  rdx %016llx\n", (unsigned long long)c.Rax,
            (unsigned long long)c.Rbx, (unsigned long long)c.Rcx, (unsigned long long)c.Rdx);
    fprintf(stderr, "rsi %016llx  rdi %016llx  r8  %016llx  r9  %016llx\n", (unsigned long long)c.Rsi,
            (unsigned long long)c.Rdi, (unsigned long long)c.R8, (unsigned long long)c.R9);
    fprintf(stderr, "r10 %016llx  r11 %016llx  r12 %016llx  r13 %016llx\n", (unsigned long long)c.R10,
            (unsigned long long)c.R11, (unsigned long long)c.R12, (unsigned long long)c.R13);
    fprintf(stderr, "r14 %016llx  r15 %016llx\n", (unsigned long long)c.R14, (unsigned long long)c.R15);
}
#endif
