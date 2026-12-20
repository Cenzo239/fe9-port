#include "m2c_prelude.h"

void fn_8000C60C(void *);
void fn_801C18FC(s32);
typedef struct { u8 x28; void *x2c; } Slot;
typedef struct { u8 pad[8]; s32 x8; u8 pad2[0x1c]; Slot s[7]; } Obj;
static inline void Clr(Obj *o, s32 v) {
    s32 i;
    o->x8 = v;
    for (i = 0; i < 7; i++, o = (Obj *)((u8 *)o + 8)) {
        o->s[0].x28 = v;
        if (o->s[0].x2c) { fn_8000C60C(o->s[0].x2c); o->s[0].x2c = (void *)v; }
    }
}
void fn_801CFA44(Obj *o) {
    Clr(o, 0);
    fn_801C18FC(1);
}
