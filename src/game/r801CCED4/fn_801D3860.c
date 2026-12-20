#include "m2c_prelude.h"

#pragma cplusplus on

extern "C" {
extern void *lbl_8028FDB0[];
extern void *lbl_80292230[];
extern void *lbl_80295478[];
extern void *lbl_80299D90[];
}

struct Base0_1D3860 {
    void **vtbl; /* 0x00 */
    s32 refs;    /* 0x04 */
    void Init0() {
        vtbl = lbl_8028FDB0;
        refs = 0;
    }
};

struct Base1_1D3860 : Base0_1D3860 {
    s16 x08;
    s16 x0A;
    s16 x0C;
    s16 x0E;
    s16 x10;
    s16 x12;
    s16 x14;
    s16 x16;
    s16 x18;
    s16 x1A;
    s16 x1C;
    u8 r, g, b, a; /* 0x1E */
    s16 x22;
    s16 x24;
    u8 pad26[2];
    f32 sx;      /* 0x28 */
    f32 sy;      /* 0x2C */
    f32 sz;      /* 0x30 */
    s32 x34;
    s32 x38;

    void Init1(s16 x, s16 y, s16 rot) {
        Init0();
        vtbl = lbl_80292230;
        x08 = -1;
        x0A = x;
        x0C = y;
        x0E = x + 0x1E0;
        x10 = y + 0x100;
        x12 = 0;
        x14 = 0;
        x16 = 0x1E0;
        x18 = 0x100;
        x1A = 0;
        x1C = 0;
        r = 0xFF;
        g = 0xFF;
        b = 0xFF;
        a = 0xFF;
        x22 = rot;
        x24 = 0;
        sx = 1.0f;
        sy = 1.0f;
        sz = 1.0f;
        x34 = 0;
        x38 = 0;
    }
};

struct Sub_1D3860 {
    void **vtbl; /* 0x00 */
    s32 x04;
    s32 x08;
    s8 x0C;
    s8 x0D;
    u8 pad0E[6];
    s16 x14;
    s16 x16;
    f32 x18;
    f32 x1C;
    u8 r, g, b, a; /* 0x20 */
    f32 x24;

    void Init(s32 kind, s32 v) {
        vtbl = lbl_80295478;
        x04 = 0;
        x08 = kind;
        x0C = 1;
        x0D = 1;
        x14 = 0;
        x16 = 0;
        x18 = 1.0f;
        x1C = 1.0f;
        r = 0xFF;
        g = 0xFF;
        b = 0xFF;
        a = 0xFF;
        x24 = 0.0f;
        ((void (*)(Sub_1D3860 *, s32))vtbl[0xC / 4])(this, v);
    }
};

struct Obj_1D3860 : Base1_1D3860 {
    s16 x3C;
    s16 x3E;
    s16 x40;
    u8 pad42[2];
    f32 x44;
    u8 pad48[8];
    Sub_1D3860 sub1; /* 0x50 */
    Sub_1D3860 sub2; /* 0x78 */
};

extern "C" Obj_1D3860 *fn_801D3860(Obj_1D3860 *self, s16 x, s16 y, s16 rot) {
    self->Init1(x, y, rot);
    self->vtbl = lbl_80299D90;
    self->x3C = 0x20;
    self->x3E = 8;
    self->x40 = 0;
    self->x44 = 0.0f;
    self->sub1.Init(2, 2);
    self->sub2.Init(3, 1);
    ((void (*)(Obj_1D3860 *))self->vtbl[0x28 / 4])(self);
    return self;
}
#pragma cplusplus reset
