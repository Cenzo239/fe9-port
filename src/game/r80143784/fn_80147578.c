#include "m2c_prelude.h"

typedef struct { u8 pad[0xc]; u8 flags; u8 pad2[0xf]; f32 x, y, z; u8 pad3[8]; } E30;
extern E30 lbl_803301A8[];
s8 fn_801475FC(s32, s32);
s8 fn_80147578(s32 a, s32 b, f32 x, f32 y, f32 z) {
    s8 i = fn_801475FC(a, b);
    if (i == -1) return -1;
    {
        E30 *e = &lbl_803301A8[(u8)i];
        e->x = x;
        e->y = y;
        e->z = z;
        e->flags |= 2;
    }
    return i;
}
