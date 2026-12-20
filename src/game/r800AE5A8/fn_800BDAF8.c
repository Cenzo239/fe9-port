#include "m2c_prelude.h"



typedef struct { u8 pad[0x300]; u8 bits[0xc]; } S;
void fn_8017A5EC(void *, u8);
void fn_800BDAF8(S *s, void *w) {
    s32 i;
    for (i = 0; i < 0xc; i++) fn_8017A5EC(w, s->bits[i]);
}
