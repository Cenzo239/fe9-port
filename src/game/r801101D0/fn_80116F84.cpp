#include "m2c_prelude.h"

struct Trip { s32 a, b, c; };
/* The original passes the position by value (a stack copy whose address goes in r4) and
   forwards its own f1/f2 untouched: fn_80116F84 overrides fn_800DB7A4's vtable slot. */
extern "C" void fn_800DB7A4(void *arg0, const f32 *arg1, f32 speed, f32 farg1);
extern "C" void fn_80116F84(u8 *self, const Trip &t, f32 speed, f32 farg1) {
    Trip tmp = t;
    fn_800DB7A4(self, (const f32 *)&tmp, speed, farg1);
    if (self[0x195]) {
        *(s32 *)(self + 0x9c) = *(s32 *)(self + 0xc8) * *(s32 *)(self + 0x198);
    }
}
