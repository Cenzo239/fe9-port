#include "m2c_prelude.h"
extern const f32 lbl_80369CB4;

typedef struct { u16 flags; u16 x2, x4, x6, x8; u8 pad[2]; f32 xc; f32 x10; f32 x14; f32 x18; u8 pad1[2]; u16 x1e; u8 pad2[0x30]; void *x50; u8 pad3[0x84]; void *xd8; u8 pad4[0x13c - 0xdc]; } Ch;
typedef struct { u8 pad[0xf8]; Ch *ch; } SoundSys;
extern SoundSys lbl_80317338;
void fn_8024CE60(void *, s32, u8, u8, s32);
static inline void SetPan(s32 i, u8 pan) {
    Ch *e = &lbl_80317338.ch[i];
    if (e->flags) {
        e->x6 = pan;
        if (e->flags & 8) {
            if (e->x1e == 1) {
                fn_8024CE60(e->x50, e->x10, pan, e->x8, 0);
            } else {
                f32 l = e->x10;
                f32 r = l;
                if (pan < 0x40) r = (f32)pan * l / lbl_80369CB4;
                if (!(pan - 0x40 < 0)) l = (f32)(0x7f - pan) * l / lbl_80369CB4;
                fn_8024CE60(e->x50, l, 0, e->x8, 0);
                fn_8024CE60(e->xd8, r, 0x7f, e->x8, 0);
            }
        }
    }
}

void fn_800AFAFC(s32 i, u8 pan) { SetPan(i, pan); }
void fn_800AF7F0(s32 i, u8 v) {
    Ch *e = &lbl_80317338.ch[i];
    if (e->flags) {
        e->x8 = v;
        if (e->flags & 8) SetPan(i, e->x6);
    }
}
void fn_800AF96C(s32 i, u8 v) {
    Ch *e = &lbl_80317338.ch[i];
    if (e->flags) {
        e->xc = e->x10 = v;
        if (e->flags & 8) SetPan(i, e->x6);
    }
}

/* in fn_800AF7F0.c */

/* in fn_800AF7F0.c */
