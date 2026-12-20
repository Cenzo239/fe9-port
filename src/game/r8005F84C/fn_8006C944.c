#include "m2c_prelude.h"

typedef struct { u32 flags; u8 pad[7]; u8 xb; } S;
void GXSetZCompLoc(s32);
void GXSetAlphaCompare(s32, s32, s32, s32, s32);
void fn_8006C2A4(S *, s32);
void fn_8006C944(S *s) {
    u32 f;
    u8 b;
    b = s->xb;
    f = s->flags;
    if (b != 0) {
        s->flags = f & 0x8FFF7FDF;
        s->flags |= 0x50004000;
        s->xb = 0xff;
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        fn_8006C2A4(s, 1);
        s->xb = b;
        s->flags = f;
    }
}
