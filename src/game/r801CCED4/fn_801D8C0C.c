#include "m2c_prelude.h"

void *memset(void *, int, u32);
typedef struct { s16 x0, x2; s16 x4, x6, x8; } T;
void fn_801D8C0C(T *p, s32 a) {
    memset(p, 0, 0x4c);
    p->x2 = 0;
    p->x0 = 0;
    p->x8 = a;
    p->x2 = 100;
}
