#include "m2c_prelude.h"

typedef struct { u32 flags; u8 pad[7]; u8 xb; } Obj_6C9E8;
void fn_8006C2A4(Obj_6C9E8 *, s32);
void fn_8006C9E8(Obj_6C9E8 *o) {
    u32 f;
    u8 b;
    b = o->xb;
    f = o->flags;
    if (b) {
        o->flags = f & 0x8FFF7FDF;
        o->flags |= 0x50006000;
        o->xb = 0xff;
        fn_8006C2A4(o, 0);
        o->xb = b;
        o->flags = f;
    }
}
