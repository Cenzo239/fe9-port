#include "m2c_prelude.h"

typedef struct { u16 flags; u8 pad[0xa]; f32 xc; f32 x10; u8 pad2[4]; f32 x18; u8 pad3[0x13c - 0x1c]; } Fade;
typedef struct { u8 pad[0xf8]; Fade *fades; u8 pad2[0x24]; u16 x120; } SoundSys2;
extern SoundSys2 lbl_80317338;
void fn_800AFC54(s32 i) {
    u16 ms = lbl_80317338.x120;
    Fade *e = &lbl_80317338.fades[i];
    if (e->flags) {
        f32 t = (s32)ms / 16.666666f;
        if (t < 1.0f) t = 1.0f;
        e->flags &= ~2;
        e->x18 = (e->xc - e->x10) / t;
        e->flags |= 0x10;
        e->flags &= ~0x20;
        e->flags &= ~0x40;
    }
}
