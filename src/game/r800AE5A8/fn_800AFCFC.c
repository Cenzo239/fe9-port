#include "m2c_prelude.h"

typedef struct { u16 flags; u8 pad[0xa]; f32 xc; f32 x10; f32 x14; f32 x18; u8 pad3[0x13c - 0x1c]; } Fade;
typedef struct { u8 pad[0xf8]; Fade *fades; u8 pad2[0x26]; u16 x122; } SoundSys8;
extern SoundSys8 lbl_80317338;
extern f32 lbl_80369CB0;
void fn_800AFCFC(s32 i) {
    u16 ms = lbl_80317338.x122;
    Fade *e = &lbl_80317338.fades[i];
    if (e->flags) {
        f32 t = (s32)ms / 16.666666f;
        s32 v;
        if (t < 1.0f) t = 1.0f;
        v = e->xc * lbl_80369CB0 / 100.0f;
        {
            f32 mx = e->x10;
            if (v > mx) v = mx;
        }
        e->x14 = v;
        e->x18 = (e->x10 - e->x14) / t;
        e->flags |= 0x40;
        e->flags &= ~0x10;
        e->flags &= ~0x20;
    }
}
