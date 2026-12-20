#include "m2c_prelude.h"



typedef struct { s32 a, b; } P;
typedef struct { s32 x0, x4; P x8; s32 x10; P x14; s32 x1c; f32 x20, x24, x28; } S;
void fn_800673E4(S *s, S *d) {
    d->x0 = s->x0; d->x4 = s->x4; d->x8 = s->x8; d->x10 = s->x10;
    d->x14 = s->x14; d->x1c = s->x1c; d->x20 = s->x20; d->x24 = s->x24; d->x28 = s->x28;
}
