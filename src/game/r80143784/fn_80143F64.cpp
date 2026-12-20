#include "m2c_prelude.h"

struct Obj { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual s32 v10(); u8 pad[0x20]; s16 x24; };
extern "C" {
extern u8 lbl_80292320[];
u8 *fn_8000CAA0(void *, s32);
void fn_801403F0(void *);
void fn_801400F4(void *, Obj *);
void fn_80143F64(Obj *o, s32 a, s32 b, s32 c) {
    u8 *p;
    if (b == o->v10()) return;
    o->x24 = 6;
    p = fn_8000CAA0(lbl_80292320, a);
    if (p != 0) fn_801403F0(p);
    fn_801400F4(p, o);
    *(s32 *)(p + 0x44) = b;
    *(s32 *)(p + 0x48) = c;
}
}
