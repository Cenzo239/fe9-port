#include "m2c_prelude.h"

typedef struct { char *names[0x60]; u32 hashes[0x60]; u8 bits[0xc]; } Slots;
void fn_800BE228(Slots *o) {
    s32 i;
    for (i = 0; i < 0x60; i++) {
        o->names[i] = 0;
        o->hashes[i] = 0;
    }
    for (i = 0; i < 0xc; i++) o->bits[i] = 0;
}
