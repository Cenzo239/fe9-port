#include "m2c_prelude.h"

#pragma use_lmw_stmw on
#pragma cplusplus on

struct Win_1CD764 {
    virtual void v0();       /* 0x08 */
    virtual void v1();       /* 0x0C */
    virtual void v2();       /* 0x10 */
    virtual void DrawBase(); /* 0x14 */
    u8 pad4[0x30];
    s32 x34;                 /* 0x34 */
    u8 pad38[0x38];
    s16 sel;                 /* 0x70 */
    s16 x;                   /* 0x72 */
    s16 y;                   /* 0x74 */
    u8 pad76[2];
    s32 offsetFlag;          /* 0x78 */
};

struct Color_1CD764 {
    u8 r, g, b, a;
};

extern "C" {
void fn_80009C0C(f32);
void fn_8000A248(void);
void fn_8000A258(void);
void fn_80161AA8(s16, s16, s16, s16, s32, Color_1CD764 *);
extern f32 lbl_8036B4E8;
}

static inline void DrawHLine(s32 x0, s16 y, s32 x1, s32 z, Color_1CD764 *c) {
    fn_80161AA8(x0, y, x1, y, z, c);
}

static inline void DrawVLine(s16 x, s32 y0, s32 y1, s32 z, Color_1CD764 *c) {
    fn_80161AA8(x, y0, x, y1, z, c);
}

extern "C" void fn_801CD764(Win_1CD764 *self) {
    s16 tx;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    Color_1CD764 col;

    self->DrawBase();
    tx = self->sel * 0x16;
    if (self->offsetFlag != 0) {
        tx += 0x18;
    }
    if (self->x < 0 || self->y < 0) {
        self->x = tx;
        self->y = 0;
    } else {
        self->x = (self->x + tx + 1) >> 1;
        self->y = (self->y + 1) >> 1;
    }
    x = self->x;
    y = self->y;
    fn_8000A258();
    fn_80009C0C(lbl_8036B4E8);
    fn_8000A248();
    col.r = 0x9C;
    col.g = 0x2F;
    col.b = 0x12;
    col.a = 0xFF;
    x2 = x + 0x16;
    y2 = y + 0x20;
    DrawHLine(x, y - 1, x2, self->x34, &col);
    DrawHLine(x, y2, x2, self->x34, &col);
    DrawVLine(x - 1, y, y2, self->x34, &col);
    DrawVLine(x2, y, y2, self->x34, &col);
    DrawHLine(x, y, x2, self->x34, &col);
    DrawHLine(x, y2 - 1, x2, self->x34, &col);
    DrawVLine(x, y, y2, self->x34, &col);
    DrawVLine(x2 - 1, y, y2, self->x34, &col);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
