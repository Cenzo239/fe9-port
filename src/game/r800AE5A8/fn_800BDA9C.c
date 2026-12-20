#include "m2c_prelude.h"



typedef struct { u8 pad[0x300]; u8 bits[0xc]; } S;
u8 fn_8017A9DC(void *);
void fn_800BDA9C(S *s, void *r) {
    s32 i;
    for (i = 0; i < 0xc; i++) s->bits[i] = fn_8017A9DC(r);
}
