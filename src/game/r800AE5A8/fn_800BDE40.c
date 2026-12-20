#include "m2c_prelude.h"

typedef struct { void *arr[0x60]; void *arr2[0x60]; u8 bits[0xc]; } Slots;
void *fn_8000D598(void *);
void fn_800BDE40(Slots *o, void *v) {
    s32 i;
    for (i = 0; i < 0x60; i++) {
        if (o->arr[i] == 0) {
            o->arr[i] = v;
            o->arr2[i] = fn_8000D598(v);
            o->bits[i >> 3] &= ~(1 << (i & 7));
            return;
        }
    }
}
