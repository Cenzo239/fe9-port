#include "m2c_prelude.h"

extern s32 lbl_80367110;
u8 *fn_800C42D8(s32);
u8 *fn_801D3860(u8 *, s32, s32, s32);
void fn_801400F4(s32, u8 *);
void fn_80140234(s32, u8 *, s32);
void fn_801D36B8(s32 a) {
    u8 *p; s32 t;
    if (!(lbl_80367110 & 3)) {
        p = fn_800C42D8(0xA0);
        if (p != 0) p = fn_801D3860(p, 0x40, 0x10, 0xA);
        *(s16 *)(p + 8) = 0x10;
        t = *(s32 *)(p + 0x34) | 0x10;
        *(s32 *)(p + 0x34) = t;
        *(s16 *)(p + 0x24) = 8;
        fn_801400F4(a, p);
        fn_80140234(a, p, 1);
    }
}
