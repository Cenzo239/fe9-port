#include "m2c_prelude.h"

/* wip draft (hand, from asm): fn_801CDB74, remove entry x70 from the null-terminated pointer list at 0x3c (shifts the tail down) and return its slot. */

#if TARGET_PC
/* Host: the list holds 32-bit slots (GameCube layout: x70 at +0x70); the result is the slot's address */
typedef struct Obj_801CDB74 {
    u8 pad[0x3c];
    u32 items[13];
    s16 x70;
} Obj_801CDB74;

u32 *fn_801CDB74(Obj_801CDB74 *o) {
    s16 n = 0;
    u32 *p = o->items;
    u32 i;
    while (*p) {
        n++;
        p++;
    }
    if ((u32)n == (u32)o->x70) return &o->items[o->x70];
    { u32 *q = &o->items[o->x70]; for (i = o->x70; i < (u32)n; i++, q++) q[0] = q[1]; }
    return &o->items[o->x70];
}
#else
typedef struct Obj_801CDB74 {
    u8 pad[0x3c];
    void *items[13];
    s16 x70;
} Obj_801CDB74;

void **fn_801CDB74(Obj_801CDB74 *o) {
    s16 n = 0;
    void **p = o->items;
    u32 i;
    while (*p) {
        n++;
        p++;
    }
    if ((u32)n == (u32)o->x70) return &o->items[o->x70];
    { void **q = &o->items[o->x70]; for (i = o->x70; i < (u32)n; i++, q++) q[0] = q[1]; }
    return &o->items[o->x70];
}
#endif
