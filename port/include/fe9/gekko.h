/* fe9/gekko.h: host model of the Gekko paired-single quantization registers (GQR0-7).
 *
 * Game code sets GQRs with `mtspr 912+i` and loads/stores quantized values with
 * `psq_l`/`psq_st` (the SDK's OSFastCast pattern: GQR2-5 = u8/u16/s8/s16, scale 0). On the
 * host those asm sequences are replaced (under TARGET_PC) by these helpers. One global
 * register file, as on the CPU: a GQR set in one function is used by another.
 *
 * GQR layout: store type bits 0-2, store scale bits 8-13; load type bits 16-18, load scale
 * bits 24-29. Types: 0 f32, 4 u8, 5 u16, 6 s8, 7 s16. Scale is a signed 6-bit exponent:
 * load = raw * 2^-scale, store = v * 2^scale, converted with saturation (toward zero).
 * Memory is accessed in host byte order (the quantized data is runtime data).
 */
#ifndef FE9_GEKKO_H
#define FE9_GEKKO_H
#if TARGET_PC
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
extern uint32_t fe9_gqr[8];   /* port/rvl-extra/os_min.cpp */
#ifdef __cplusplus
}
#endif

static inline float fe9_gqr_pow2(int s) {
    s &= 0x3F;
    if (s & 0x20) s -= 0x40;
    /* 2^s for s in -32..31 is a normal float: build it from the exponent (same value as
       ldexpf(1, s), which was the hot spot of the CPU skinning paths) */
    uint32_t b = (uint32_t)(127 + s) << 23;
    float f;
    __builtin_memcpy(&f, &b, 4);
    return f;
}

/* psq_l with W=1: one value through GQR i */
static inline float fe9_psq_l(const void* p, int i) {
    uint32_t g = fe9_gqr[i];
    float k = 1.0f / fe9_gqr_pow2((int)((g >> 24) & 0x3F));   /* exact: a power of two */
    switch ((g >> 16) & 7) {
    case 4: return (float)*(const uint8_t*)p * k;
    case 5: { uint16_t v; __builtin_memcpy(&v, p, 2); return (float)v * k; }
    case 6: return (float)*(const int8_t*)p * k;
    case 7: { int16_t v; __builtin_memcpy(&v, p, 2); return (float)v * k; }
    default: { float v; __builtin_memcpy(&v, p, 4); return v; }
    }
}

static inline int32_t fe9_q_sat(float v, float lo, float hi) {
    if (!(v == v)) return 0;
    if (v < lo) return (int32_t)lo;
    if (v > hi) return (int32_t)hi;
    return (int32_t)v;   /* toward zero */
}

/* psq_st with W=1: one value through GQR i */
static inline void fe9_psq_st(void* p, float v, int i) {
    uint32_t g = fe9_gqr[i];
    float x = v * fe9_gqr_pow2((int)((g >> 8) & 0x3F));
    switch (g & 7) {
    case 4: *(uint8_t*)p = (uint8_t)fe9_q_sat(x, 0.0f, 255.0f); break;
    case 5: { uint16_t q = (uint16_t)fe9_q_sat(x, 0.0f, 65535.0f); __builtin_memcpy(p, &q, 2); break; }
    case 6: *(int8_t*)p = (int8_t)fe9_q_sat(x, -128.0f, 127.0f); break;
    case 7: { int16_t q = (int16_t)fe9_q_sat(x, -32768.0f, 32767.0f); __builtin_memcpy(p, &q, 2); break; }
    default: __builtin_memcpy(p, &v, 4); break;
    }
}

/* OSInitFastCast: GQR2 u8, GQR3 u16, GQR4 s8, GQR5 s16, scale 0 */
static inline void fe9_fastcast_init(void) {
    fe9_gqr[2] = 0x00040004;
    fe9_gqr[3] = 0x00050005;
    fe9_gqr[4] = 0x00060006;
    fe9_gqr[5] = 0x00070007;
}

#endif /* TARGET_PC */
#endif /* FE9_GEKKO_H */
