#include "m2c_prelude.h"

typedef struct { u8 pad[8]; u32 flags; u8 pad2[0x148]; s16 x154, x156; u8 x158, x159; } S;
void fn_801CFC4C(S *s, s32 n) {
    if (n <= 0) n = 1;
    s->x158 = 0xff;
    s->x159 = 0;
    s->x154 = 0;
    s->x156 = n;
    s->flags |= 2;
}

void fn_801CFC80(S *s, s32 n) {
    if (n <= 0) n = 1;
    s->x158 = 0;
    s->x159 = 0xff;
    s->x154 = 0;
    s->x156 = n;
    s->flags |= 2;
}
