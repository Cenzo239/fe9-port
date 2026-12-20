#include "m2c_prelude.h"

#pragma cplusplus on

struct Pt_8013F3D0 {
    s16 x;
    s16 y;
};

struct Obj_8013F3D0 {
    u8 pad0[0xA];
    s16 x0A;
    s16 x0C;
    s16 x0E;
    s16 x10;
    s16 x12;
    s16 x14;
    u8 pad16[0xC];
    s16 rotZ; /* 0x22 */
    u8 pad24[0x10];
    u32 x34;  /* 0x34 */
};

extern "C" {
void fn_80009B80(s32);
void fn_80009B8C(s32);
void fn_80009C20(f32, f32, f32, f32, f32, f32, f32, f32);
void fn_8000A174(s32, u16);
void fn_8000A248(void);
void fn_8000A258(void);
s32 fn_80138908(Obj_8013F3D0 *);
void fn_8013F748(Obj_8013F3D0 *, Pt_8013F3D0 *, Pt_8013F3D0 *);
s32 fn_8013FA10(Obj_8013F3D0 *);
f32 fn_8013FA44(Obj_8013F3D0 *);
extern f32 lbl_8036A718;
#if TARGET_PC
void *fn_80009E44(f32 *arg0);
void fe9_mouse_win_drawn(const void *obj, const float *m);   /* mouse.cpp: the window's matrix */
#endif
}

extern "C" void fn_8013F3D0(Obj_8013F3D0 *self) {
    Pt_8013F3D0 pt;
    s16 cx;
    s16 cy;

    pt.x = 0;
    pt.y = 0;
    fn_8013F748(self, &pt, &pt);
    cx = ((s16)(self->x0E - self->x0A) >> 1) - self->x12;
    cy = ((s16)(self->x10 - self->x0C) >> 1) - self->x14;
    fn_8000A258();
    fn_80009C20((f32)pt.x, (f32)pt.y, (f32)self->rotZ, (f32)cx, (f32)cy, fn_8013FA44(self), fn_8013FA44(self), lbl_8036A718);
    fn_8000A174(0, (u16)(self->x34 | 2));
    fn_80009B8C(fn_80138908(self));
    fn_80009B80(fn_8013FA10(self));
    fn_8000A248();
#if TARGET_PC
    fe9_mouse_win_drawn(self, (const float *)fn_80009E44(0));
#endif
}
#pragma cplusplus reset
