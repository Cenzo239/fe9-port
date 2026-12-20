/* PPC32 big-endian compile of the game C (differential tests): the MWCC view (TARGET_PC 0) */
#define TARGET_PC 0
#define AVOID_UB 1
#define __declspec(x)
#define __attribute_section(x)
#define __sync() ((void)0)
#define __isync() ((void)0)
#define __fabs(x) __builtin_fabs(x)
#define __fabsf(x) __builtin_fabsf(x)
#define __abs(x) __builtin_abs(x)
#define __alloca(n) __builtin_alloca(n)
#define __cntlzw(x) ((x) ? __builtin_clz((unsigned)(x)) : 32)
#define fe9_p32(v) ((void*)(v))
#define fe9_c32(p) ((u32)(p))

#ifdef __cplusplus
template <class R> struct fe9_anyfn {
    unsigned int v;
    template <class... A> R operator()(A... a) const { return ((R(*)(A...))(unsigned long)v)(a...); }
    template <class F> operator F*() const { return (F*)(unsigned long)v; }
    explicit operator bool() const { return v != 0; }
};
#endif
#define fe9_i2p(v) ((void*)(unsigned long)(v))
#define fe9_wgp_1(x) (*(volatile unsigned char*)0xCC008000 = (unsigned char)(x))
#define fe9_wgp_2(x) (*(volatile unsigned short*)0xCC008000 = (unsigned short)(x))
#define fe9_wgp_4(x) (*(volatile unsigned int*)0xCC008000 = (unsigned int)(x))
#define fe9_wgp_f(x) (*(volatile float*)0xCC008000 = (float)(x))
/* types host_tu's rewrites use (slot reads) */
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
