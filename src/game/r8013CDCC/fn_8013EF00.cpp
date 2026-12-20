#include "m2c_prelude.h"

extern "C" {
void fn_80007668(void *);
void fn_800077D8(f32, f32, f32, f32);
void fn_80007884(void);
void fn_80007898(s32);
void fn_8000A174(s32, u16);
void fn_8000A248(void);
void fn_8000A258(void);
}

struct Win {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    u8 pad4[0xe];
    s16 x12, x14, x16, x18;
    u8 pad1a[0x34 - 0x1a];
    s32 x34;
};

extern "C" void fn_8013EF00(Win *w) {
    s32 sp8;
    w->v3();
    fn_8000A258();
    fn_8000A174(0, w->x34 | 2);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(0.0f, 0.0f, (s16)(w->x16 - w->x12), (s16)(w->x18 - w->x14));
    sp8 = *(s32 *)((u8 *)w + 0x1e);
    fn_80007668(&sp8);
    fn_80007884();
}
