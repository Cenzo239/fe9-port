#include "m2c_prelude.h"

#pragma cplusplus on
#pragma use_lmw_stmw on

struct GXColor4 {
    u8 r, g, b, a;
};

struct SpriteObj {
    u8 pad0[4];
    u8 tex[0x20];
    u8 tlut[0x1C];
    u8 hasTlut;
    u8 pad41[3];

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual s32 getCols();   /* 0x38 */
    virtual void v13();      /* 0x3C */
    virtual s32 getCellW();  /* 0x40 */
    virtual s32 getCellH();  /* 0x44 */
};

extern "C" {
void fn_8000A258(void);
void fn_8000A03C(void *, void *, s32, u16);
void fn_8000A174(void *, u16);
void fn_8000A248(void);
void fn_80007898(s32);
void fn_8000770C(f32, f32, f32, f32, f32, f32);
void fn_80007870(f32);
void fn_80007668(u8 *src);
void fn_80007884(void);
extern s32 lbl_80276B10[];
}

extern "C" void fn_8014433C(SpriteObj *self, s16 x, s16 y, s16 z, const GXColor4 *color, u32 flags, s32 idx) {
    s32 cell = lbl_80276B10[idx] - 1;
    f32 u;
    f32 v;

    fn_8000A258();
    if (self->hasTlut != 0) {
        fn_8000A03C(self->tex, self->tlut, 0, (u16)(flags | 1));
    } else {
        fn_8000A174(self->tex, (u16)(flags | 1));
    }
    fn_8000A248();

    u = (f32)((cell % self->getCols()) * self->getCellW());
    v = (f32)((cell / self->getCols()) * self->getCellH());

    fn_80007898(1);
    fn_8000770C((f32)x, (f32)y, u, v, (f32)self->getCellW(), (f32)self->getCellH());
    fn_80007870((f32)z);
    { GXColor4 tmp = *color; fn_80007668((u8 *)&tmp); }
    fn_80007884();
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
