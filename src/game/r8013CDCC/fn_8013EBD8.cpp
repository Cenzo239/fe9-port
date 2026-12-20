#include "m2c_prelude.h"

extern "C" {
void fn_8000A174(s32, u16);
void fn_8000A248(void);
void fn_8000A258(void);
void fn_8015385C(s8, s32, s32, s16, s16, s32, s32, s32);
}

struct Sub {
    virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(s32);
    virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(s32);
};

struct Bar {
    virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(s32);
    virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24();
    virtual void v28(); virtual s16 v2C();
};

extern "C" void fn_8013EBD8(Bar *arg0, s32 arg1) {
    u8 *self = (u8 *)arg0;
    if (*(s16 *)(self + 0x3C) > *(s16 *)(self + 0x3E)) {
        f32 ratio;
        arg0->v14(arg1);
        fn_8000A258();
        fn_8000A174(0, *(s32 *)(self + 0x34) | 0x10);
        fn_8000A248();
        ratio = (f32)arg0->v2C() / (f32)*(s16 *)(self + 0x3C);
        fn_8015385C(
            (s8)*(s32 *)(self + 0x48),
            0, 0,
            (s16)(*(s16 *)(self + 0x16) - *(s16 *)(self + 0x12)),
            (s16)(*(s16 *)(self + 0x18) - *(s16 *)(self + 0x14)),
            (s32)(ratio * (f32)*(s16 *)(self + 0x40)),
            (s32)(ratio * (f32)*(s16 *)(self + 0x3E)),
            *(s32 *)(self + 0x34) | 0x10
        );
        self[0x58] = *(s16 *)(self + 0x40) > 0;
        self[0x80] = *(s16 *)(self + 0x40) < *(s16 *)(self + 0x3C) - *(s16 *)(self + 0x3E);
        ((Sub *)(self + 0x4C))->v2C(*(s32 *)(self + 0x34));
        ((Sub *)(self + 0x74))->v2C(*(s32 *)(self + 0x34));
    }
}
