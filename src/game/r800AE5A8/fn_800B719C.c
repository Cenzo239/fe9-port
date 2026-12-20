#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0xf4]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
s32 fn_800F32A4(Unit *);
u8 fn_800B719C(u8 id) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    return fn_800F32A4(u);
}
