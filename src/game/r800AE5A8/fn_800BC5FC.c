#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0x280 - 0x18c]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
s32 fn_80092F38(Unit *);
s32 fn_80092F9C(Unit *);
s32 fn_800BC5FC(u8 id) {
    Unit *u = GetUnit(id);
    s32 a;
    if (u == 0 || u->x188 == 0) return 0;
    a = (u8)fn_80092F38(u);
    { s32 b = (u8)fn_80092F9C(u); return b + a; }
}
