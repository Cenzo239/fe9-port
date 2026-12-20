/* fe9/host.h: host-side services of port/dol-extra (copied from RD port/rvl-extra, renamed fe10 -> fe9) (not seen by game code). */
#ifndef FE9_HOST_H
#define FE9_HOST_H
#include <stddef.h>
#include <stdint.h>

/* P3 memory model (RD docs/port/P3_BOOT.md 1): the 4 GB game window is at a fixed host
   address, and a 32-bit game pointer is the Wii virtual address itself:
   host pointer = FE9_WIN_BASE + wii address. The generated data objects are absolute
   symbols in it (tools/port/gen_data.py WIN_BASE must match: both follow the CMake option
   FE9_WIN_BASE). */
/* FE9_LOWWIN: the window starts at address 0 and the executable is linked at 0x40000000
   (Linux x86-64, docs/port/LINUX.md; the RD port's Windows/Linux model) */
#if (defined(__linux__) || defined(_WIN32)) && defined(__x86_64__) && !defined(FE9_LOWWIN)
#define FE9_LOWWIN 1
#endif
#ifndef FE9_WIN_BASE
#ifdef FE9_LOWWIN
#define FE9_WIN_BASE 0ull
#else
#define FE9_WIN_BASE 0x500000000000ull
#endif
#endif
#define FE9_MEM1_LO 0x80000000u
/* MEM1 is 24 MB (0x81800000); the window commits 32 MB more above it so that a mod can
   raise the arena top (os_min.cpp OSGetArenaHi, fe9_mod_arena_extra) */
#define FE9_MEM1_HI 0x83800000u
/* GameCube: 24 MB MEM1 only, no MEM2. Arena bounds of GFEE01's linker script
   (build/GFEE01/ldscript.lcf): __ArenaLo = after .sbss2 + stack 0x10000 + db stack 0x2000,
   __ArenaHi = 0x81700000. ARAM (16 MB) is not CPU memory: host buffer outside the window. */
#define FE9_MEM1_ARENA_LO 0x8037E540u
#define FE9_MEM1_ARENA_HI 0x81700000u
#define FE9_ARAM_SIZE 0x01000000u
#define FE9_WIDE_LO 0x84000000u   /* widened static data (gen_data.py WIDE_BASE) */
#define FE9_WIDE_HI 0x88000000u
#define FE9_HOSTMEM_LO 0x10000000u /* fe9_alloc: host-only allocations, stacks */
#define FE9_HOSTMEM_HI 0x30000000u
#define FE9_ALIAS_LO 0x60000000u   /* alias of the host image's __DATA_CONST/__DATA segments */
#define FE9_ALIAS_HI 0x80000000u
#define FE9_WII(a) ((void*)(uintptr_t)(FE9_WIN_BASE + (uint32_t)(a)))
/* Pointer arguments that reach the SDK layer as truncated 32-bit values (m2c / draft code
   passes `u32 lo = OSGetMEM1ArenaLo()` on): under the identity model the low 32 bits are the
   Wii address, so a value below 4 GB or sign-extended from 32 bits is rebased into the
   window. Real host pointers pass unchanged. */
static inline void* fe9_wptr(const void* p) {
    uintptr_t a = (uintptr_t)p;
    if (a && ((a >> 32) == 0 || (a >> 32) == 0xFFFFFFFFu)) return FE9_WII(a);
    return (void*)p;
}

#ifdef __cplusplus
extern "C" {
#endif
extern uintptr_t fe9_win;
#ifdef FE9_LOWWIN
extern uintptr_t fe9_text_lo, fe9_text_hi; /* ELF .text bounds: function pointers map via fe9_fn2wii */
#endif
void fe9_host_init(void);                 /* window, arena, lock objects, static data */
void fe9_crash_handlers(void);            /* os_min.cpp: (re)install the crash handler */
void fe9_locks_init(void);
void* fe9_alloc(size_t size, size_t align); /* zeroed memory inside the window */
uint32_t fe9_fn_register(void* fn);       /* host function -> code address the game can call */
void fe9_stub_called(const char* name);   /* abort-on-call stubs (generated) */
void fe9_stub_inert(const char* name);    /* log-once stubs of SDK groups not needed to boot */
void fe9_set_files_root(const char* dir); /* dvd_folder.cpp */
void fe9_irq_post(void (*fn)(void*), void* arg); /* os_dol.cpp: run fn(arg) as an interrupt handler */
void fe9_os_run_main(int (*fn)(void));    /* os_dol.cpp: run fn as the default OS thread (never returns) */
uint32_t fe9_retrace_count(void);         /* os_dol.cpp: VI retraces so far */
uint32_t fe9_vi_flushes(void);            /* os_dol.cpp: VIFlush calls (frames the game finished) */
void fe9_dvd_set_root(const char* files); /* dvd_dol.cpp */
unsigned fe9_dvd_reads(void);             /* dvd_dol.cpp: file reads so far */
unsigned long fe9_rebase_count(void);     /* os_min.cpp: truncated pointers rebased at fault time */
uint32_t fe9_fn2wii(const void* fn);      /* handle table: host function -> Wii address (0: none) */
void* fe9_wii2fn(uint32_t wii);           /* Wii function address -> host function (NULL: none) */
void fe9_dump_fe8(void);                  /* host_main.cpp: FE9_DUMP_FE8 table dump (once) */
#ifdef __cplusplus
}
#endif
#endif
