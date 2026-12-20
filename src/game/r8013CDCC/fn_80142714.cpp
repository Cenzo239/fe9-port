#include "m2c_prelude.h"

struct Obj { virtual void v00(); virtual void v01(); virtual void v02(); s16 x4, x6, x8, xa, xc, xe, x10; };
extern "C" {
void fn_801569C4(s32, s32, s16, s16, s32, s32);
void fn_80142714(Obj *o) {
    o->v02();
    fn_801569C4(0, 0, o->xe - o->xa, o->x10 - o->xc, 0xe6, 0x10);
}
}
