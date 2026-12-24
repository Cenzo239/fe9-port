#include "m2c_prelude.h"

/* wip draft: fn_800C1360 (rewritten in port-prep round 8; check_regs: sched). Blends two
   4-bit-per-texel buffers into the current one. Not built; compiles with cflags_game. */

void DCFlushRange(void *addr, u32 size);
void fn_8000C188(void *self);
extern u8 lbl_80320030[0x10];
extern s32 lbl_8036785C;
#if TARGET_PC
extern u8 lbl_8031FFD0[]; /* GXTexObj[3] */
void fe9_tex_rewritten(void *obj); /* port/dol-extra/gx_aurora.cpp */
#endif

void fn_800C1360(u8 *self) {
    s32 t;
    s32 inv;
    s32 i;
    s32 j;
    u8 *dst;
    u8 *a;
    u8 *b;
    u8 x;
    u8 y;

    i = 0;
    (*(s32 *)(self + 0x60))++;
    t = *(s32 *)(self + 0x60);
    dst = *(u8 **)(lbl_80320030 + lbl_8036785C * 4);
    inv = 0x10 - t;
    a = *(u8 **)(lbl_80320030 + ((lbl_8036785C + 2) % 3) * 4);
    b = *(u8 **)(lbl_80320030 + ((lbl_8036785C + 1) % 3) * 4);
    do {
        for (j = 0; j < 0x20; j++) {
            x = b[0];
            y = a[0];
            dst[0] = (s8)((((y & 0xF) * t + (x & 0xF) * inv) >> 4) + ((((u32)((y & 0xF0) * t + (x & 0xF0) * inv)) >> 4) & 0xF0));
            x = b[1];
            b += 2;
            y = a[1];
            a += 2;
            dst[1] = (s8)((((y & 0xF) * t + (x & 0xF) * inv) >> 4) + ((((u32)((y & 0xF0) * t + (x & 0xF0) * inv)) >> 4) & 0xF0));
            dst += 2;
        }
        i++;
    } while (i < 0x80);
    DCFlushRange(*(void **)(lbl_80320030 + lbl_8036785C * 4), 0x2000);
#if TARGET_PC
    fe9_tex_rewritten(lbl_8031FFD0 + lbl_8036785C * 0x20);
#endif
    if (*(s32 *)(self + 0x60) == 0x10) {
        fn_8000C188(self);
    }
}
