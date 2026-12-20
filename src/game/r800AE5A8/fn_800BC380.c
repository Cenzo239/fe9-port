#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0xf4]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
s8 fn_80037CCC(Unit *);
s32 fn_800BC380(u8 id) {
    Unit *u = GetUnit(id);
    s8 v;
    if (u == 0 || u->x188 == 0) return 0;
    v = fn_80037CCC(u);
    if (v >= 0) v += 4;
    return v;
}

s32 fn_80037E00(Unit *);
s8 fn_800BC3F4(u8 id) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    return fn_80037E00(u);
}
