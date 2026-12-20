#include "m2c_prelude.h"

typedef struct { u8 pad[0x8c]; s16 x8c, x8e; } T;
typedef struct { u8 pad[8]; T *t; } U;
typedef struct { u8 pad[0x34]; void *x34; U *x38; } S;
void fn_80140304(S *, s32);
void fn_801426C0(S *s) {
    T *t = s->x34 ? s->x38->t : 0;
    t->x8c = 0;
    t->x8e = 0;
    if (s != 0) fn_80140304(s, 0);
}
