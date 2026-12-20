#include "m2c_prelude.h"

typedef struct { void *x0; u8 x4; u8 b7 : 1; u8 b6 : 1; u8 rest : 6; } Item8;
typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0x280 - 0x18c]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
Item8 *fn_80037BD0(Unit *, s32);
s32 fn_800BC11C(u8 id, s32 slot) {
    Unit *u = GetUnit(id);
    s32 i;
    Item8 *it;
    if (u == 0 || u->x188 == 0) return 0;
    for (i = 0; i < 8; i++) {
        it = fn_80037BD0(u, i);
        if (it->x0 && it->b6) return 0;
    }
    it = fn_80037BD0(u, slot);
    if (it->x0 == 0) return 0;
    it->b6 = 1;
    return 1;
}
