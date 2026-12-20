#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0xf4]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
void **fn_80037BD0(Unit *, s32);
s32 fn_8001CA2C(void **);
s32 fn_800BC0A4(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    void **p;
    if (u == 0 || u->x188 == 0) return 0;
    p = fn_80037BD0(u, a);
    if (*p == 0) return 0;
    return fn_8001CA2C(p);
}
