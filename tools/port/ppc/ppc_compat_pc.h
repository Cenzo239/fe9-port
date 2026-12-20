/* PPC32 big-endian compile of the game C, host view (TARGET_PC 1): used by ppcdiff.py when a file's
 * C++-only fixes exist only under TARGET_PC. The host helpers become their 32-bit big-endian
 * meaning (window address == console address, data already big-endian). */
#define TARGET_PC 1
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
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef int int32_t;
typedef short int16_t;
typedef signed char int8_t;
#define fe9_p32(v) ((void*)(unsigned long)(unsigned int)(v))
#define fe9_i2p(v) ((void*)(unsigned long)(unsigned int)(v))
#define fe9_c32(p) ((unsigned int)(unsigned long)(p))
#define FE9_PTRINT(p) ((unsigned int)(unsigned long)(p))
#define FE9_ABS(a) ((unsigned char*)(unsigned long)(a))
static inline unsigned short fe9_ld16(const void* p) { return *(const unsigned short*)p; }
static inline unsigned int fe9_ld32(const void* p) { return *(const unsigned int*)p; }
static inline void fe9_st16(void* p, unsigned short v) { *(unsigned short*)p = v; }
static inline void fe9_st32(void* p, unsigned int v) { *(unsigned int*)p = v; }
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned int fe9_gqr[8];
#ifdef __cplusplus
}
#endif
static inline float fe9_gqr_scale(int s) { s &= 0x3F; if (s & 0x20) s -= 0x40; float f = 1.0f; if (s > 0) while (s--) f *= 2.0f; else while (s++) f *= 0.5f; return f; }
static inline float fe9_psq_l(const void* p, int i) {
    unsigned int g = fe9_gqr[i]; float k = 1.0f / fe9_gqr_scale((int)((g >> 24) & 0x3F));
    switch ((g >> 16) & 7) {
    case 4: return (float)*(const unsigned char*)p * k;
    case 5: return (float)*(const unsigned short*)p * k;
    case 6: return (float)*(const signed char*)p * k;
    case 7: return (float)*(const short*)p * k;
    default: return *(const float*)p;
    }
}
#define FE9_P32(T) T*
#define FE9_SLOT(T, lv) *(T**)&lv
#define FE9_BP32(T) T*
#define FE9_BE32 unsigned int
#define FE9_BE16 unsigned short
#define FE9_BES16 short
#define FE9_BES32 int
#define FE9_BEF32 float
#define FE9_BE64 unsigned long long
#define fe9_wgp_1(x) (*(volatile unsigned char*)0xCC008000 = (unsigned char)(x))
#define fe9_wgp_2(x) (*(volatile unsigned short*)0xCC008000 = (unsigned short)(x))
#define fe9_wgp_4(x) (*(volatile unsigned int*)0xCC008000 = (unsigned int)(x))
#define fe9_wgp_f(x) (*(volatile float*)0xCC008000 = (float)(x))
#ifdef __cplusplus
template <class R> struct fe9_anyfn {
    unsigned int v;
    template <class... A> R operator()(A... a) const { return ((R(*)(A...))(unsigned long)v)(a...); }
    template <class F> operator F*() const { return (F*)(unsigned long)v; }
    explicit operator bool() const { return v != 0; }
};
#endif
