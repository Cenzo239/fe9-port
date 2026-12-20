/* mwcc_compat.h: force-included (-include) into every game translation unit of the
 * native host build (PoR, from RD port/include/mwcc_compat.h). Keeps the game sources
 * compiling with clang: MWCC-only keywords, pragmas and types are mapped or neutralised
 * here, the rest is done by compiler flags in port/CMakeLists.txt. The MWCC build never
 * sees this file; everything game-side that differs is under #if TARGET_PC.
 */
#ifndef MWCC_COMPAT_H
#define MWCC_COMPAT_H

#define TARGET_PC 1   /* Dusklight convention: host-only code paths */

/* assembler name prefix of C symbols: '_' in Mach-O, none in ELF (Linux, docs/port/LINUX.md);
   game files name host symbols as __asm__(FE9_SYM_PFX "fn_8003712C") */
/* retthis pass (tools/port/retthis.py): a `void` function leaves its first argument in the
   return register, as MWCC constructors leave `this` in r3 */
#if defined(__x86_64__)
#define FE9_SET_RET0(v) __asm__ volatile("movq %0, %%rax" :: "r"((unsigned long long)(v)) : "rax")
#else
#define FE9_SET_RET0(v) __asm__ volatile("mov x0, %0" :: "r"((unsigned long)(v)) : "x0")
#endif
#ifdef __APPLE__
#define FE9_SYM_PFX "_"
#else
#define FE9_SYM_PFX ""
#endif

/* Linux: -fms-compatibility leaves __GNUC__ (and in C++ __GNUC_STDC_INLINE__) undefined, so glibc's
   <sys/cdefs.h> does not define these, which its C++ <string.h> overloads use */
#if defined(__linux__) && defined(__cplusplus) && !defined(__extern_always_inline)
#define __extern_inline extern __inline __attribute__((__gnu_inline__))
#define __extern_always_inline extern __inline __attribute__((__always_inline__)) __attribute__((__gnu_inline__))
#endif
/* Windows (MinGW): every MinGW header pulls in <vadefs.h>, which typedefs va_list; the game's
   own varargs files typedef their GameCube va_list (__va_list[1]) as on the console. Without
   va_list from the system headers the two do not clash (glibc's <stdint.h> has none). */
#if defined(_WIN32) && !defined(_VA_LIST_DEFINED)
#define _VA_LIST_DEFINED
#endif
#define AVOID_UB 1   /* Dusklight convention: UB the GameCube build tolerates */

/* 32-bit pointer helpers and big-endian types (RD fe10/*, renamed). No libc headers
   here: the game declares its own strlen/strcmp/memcpy prototypes. */
#include "fe9/endian.h"
#include "fe9/convert.h"
#include "fe9/gekko.h"
#include "fe9/abi.h"
#include "fe9/vcall.h"
#include "fe9/wgpipe.h"

#define FE9_PROTO

/* MWCC keywords */
#define __declspec(x)
#define __attribute_section(x)
#define __sync() ((void)0)
#define __isync() ((void)0)
/* MWCC intrinsics */
#define __fabs(x) __builtin_fabs(x)
#define __fabsf(x) __builtin_fabsf(x)
#define __abs(x) __builtin_abs(x)
#define __alloca(n) __builtin_alloca(n)
#define __cntlzw(x) ((x) ? __builtin_clz((unsigned)(x)) : 32)

#endif
