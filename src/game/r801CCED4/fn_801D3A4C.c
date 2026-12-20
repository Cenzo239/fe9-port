#include "m2c_prelude.h"

typedef struct { u8 pad[0xa]; s16 xa, xc, xe, x10, x12, x14, x16, x18; u8 pad2[0x5e - 0x1a]; s16 x5e, x60, x62; u8 pad3[0x86 - 0x64]; s16 x86, x88, x8a; } O_801D3A4C;
static inline s16 W(O_801D3A4C *o) { return o->xe - o->xa; }
static inline s16 H(O_801D3A4C *o) { return o->x10 - o->xc; }
static inline void Set(O_801D3A4C *o, s16 a, s16 b, s16 c, s16 d) { o->x12 = a; o->x14 = b; o->x16 = c; o->x18 = d; }
static inline s16 W2(O_801D3A4C *o) { return o->x16 - o->x12; }
static inline s16 H2(O_801D3A4C *o) { return o->x18 - o->x14; }
static inline void Set3(s16 *p, s16 a, s16 b, s16 c) { p[0] = a; p[1] = b; p[2] = c; }
void fn_801D3A4C(O_801D3A4C *o) {
    Set(o, 4, 8, W(o) - 4, H(o) - 8);
    Set3(&o->x5e, W2(o) >> 1, 0, 0);
    Set3(&o->x86, W2(o) >> 1, H2(o), 0);
}
