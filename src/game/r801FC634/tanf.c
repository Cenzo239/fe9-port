#include "m2c_prelude.h"

#if TARGET_PC
/* the drafts pass f1 through (r3/f1 still hold the argument on the console): on the host the
   argument has to be named (a void function left tan/sin/cos with garbage: a zero cotangent
   gave the map camera an infinite projection) */
f64 tan(f64);
f64 sin(f64);
f64 cos(f64);
f32 tanf(f32 x) {
    return (f32) tan(x);
}
f32 sinf(f32 x) {
    return (f32) sin(x);
}
f32 cosf(f32 x) {
    return (f32) cos(x);
}
#else
f64 tan();

f32 tanf(void) {
    return (f32) tan();
}

f64 sin();

f32 sinf(void) {
    return (f32) sin();
}

f64 cos();

f32 cosf(void) {
    return (f32) cos();
}

#endif

f64 fn_80238788(double);

f32 acosf(f32 x) {
    return (f32) fn_80238788(x);
}

#if TARGET_PC
f64 __ieee754_sqrt(f64);
f64 sqrt(f64 x) {
    return __ieee754_sqrt(x);
}
#else
M2C_UNK __ieee754_sqrt();

void sqrt(void) {
    __ieee754_sqrt();
}
#endif

M2C_UNK fn_8023108C();

#if TARGET_PC
/* itoa: fn_8023108C (MSL, not decompiled; a host stub) - written out (battle HP digits) */
char *fn_80238ABC(s32 value, char *buf, u32 base) {
    char tmp[34];
    char *p = buf;
    u32 v;
    s32 n = 0;
    if (base < 2 || base > 36) base = 10;
    v = (base == 10 && value < 0) ? (u32)-value : (u32)value;
    do {
        u32 d = v % base;
        tmp[n++] = (char)(d < 10 ? '0' + d : 'a' + d - 10);
        v /= base;
    } while (v != 0);
    if (base == 10 && value < 0) *p++ = '-';
    while (n > 0) *p++ = tmp[--n];
    *p = 0;
    return buf;
}
#else
char *fn_80238ABC(s32 value, char *buf, u32 base) {
    char *fn_8023108C(s32, char *, u32);
    return fn_8023108C(value, buf, base);
}
#endif
