#include "m2c_prelude.h"

typedef struct { s8 x28; void *x2c; } Slot;
typedef struct { u8 pad[8]; s32 x8; u8 pad2[0x1c]; Slot s[7]; } Obj;
void fn_801D0200(Obj *o) {
    s32 i;
    for (i = 0; i < 7; i++) {
        if (o->s[i].x28) o->s[i].x28 = 5;
    }
}
