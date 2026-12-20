#include "m2c_prelude.h"

#pragma cplusplus on

struct Child_70084 {
    u8 pad0[4];
    virtual void v0(); /* 0x08 */
    virtual void v1(); /* 0x0C */
    virtual void v2(); /* 0x10 */
    virtual void v3(); /* 0x14 */
    virtual void v4(); /* 0x18 */
    virtual void v5(); /* 0x1C */
    virtual void v6(); /* 0x20 */
    virtual void v7(); /* 0x24 */
    virtual void v8(); /* 0x28 */
    virtual void v9(); /* 0x2C */
    virtual void v10(); /* 0x30 */
    virtual void v11(); /* 0x34 */
    virtual void v12(); /* 0x38 */
    virtual void v13(); /* 0x3C */
    virtual void v14(); /* 0x40 */
    virtual void v15(); /* 0x44 */
    virtual void v16(); /* 0x48 */
    virtual void v17(); /* 0x4C */
    virtual void v18(); /* 0x50 */
    virtual void v19(); /* 0x54 */
    virtual s16 GetH(); /* 0x58 */
};

struct Arg1_70084 {
    u8 pad0[0x3C];
    Child_70084 *child;
};

struct Arg2_70084 {
    u8 pad0[0x30];
    s16 x;
    s16 y;
};

struct Obj_70084 {
    virtual void v0(); /* 0x08 */
    virtual s32 GetText(Arg1_70084 *a, Arg2_70084 *b); /* 0x0C */
    virtual void v2(); /* 0x10 */
    virtual void v3(); /* 0x14 */
    virtual s32 GetDrawText(Arg2_70084 *b); /* 0x18 */
    virtual void v5(); /* 0x1C */
    virtual void v6(); /* 0x20 */
    virtual void v7(); /* 0x24 */
    virtual void v8(); /* 0x28 */
    virtual void v9(); /* 0x2C */
    virtual void v10(); /* 0x30 */
    virtual void v11(); /* 0x34 */
    virtual void v12(); /* 0x38 */
    virtual void v13(); /* 0x3C */
    virtual void v14(); /* 0x40 */
    virtual void v15(); /* 0x44 */
    virtual void v16(); /* 0x48 */
    virtual void Setup(Arg1_70084 *a); /* 0x4C */
};

extern "C" {
void fn_80007124(s32);
void fn_800076AC(s32, s32, s32, s32);
void fn_80007858(f32, f32);
void fn_80007884(void);
void fn_80007898(s32);
void fn_80009C0C(f32);
void fn_8000A248(void);
void fn_8000A258(void);
s32 fn_800102BC(s32, f32);
s32 fn_80010B78(s32, s32, f32);
extern f32 lbl_803692E0;
}

extern "C" void fn_80070084(Obj_70084 *self, Arg1_70084 *arg1, Arg2_70084 *arg2) {
    s32 w;
    f32 x;
    s32 h;
    s16 y;

    w = fn_80010B78(self->GetText(arg1, arg2), -1, lbl_803692E0) >> 1;
    x = (f32)(arg2->x - w);
    h = arg1->child->GetH();
    y = arg2->y + ((h - fn_800102BC(-1, lbl_803692E0)) >> 1);
    self->Setup(arg1);
    fn_80007898(6);
    fn_80007858(x, (f32)y);
    fn_800076AC(0, 0, 0, 0xFF);
    fn_80007124(self->GetDrawText(arg2));
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_803692E0);
    fn_8000A248();
}
#pragma cplusplus reset
