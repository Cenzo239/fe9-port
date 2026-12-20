#include "m2c_prelude.h"

typedef struct { u8 pad[5]; u8 flag : 1; u8 rest : 7; u8 pad2[2]; } Item8;
typedef struct { u8 pad[0x188]; void *x188; u8 pad1[0x1ec - 0x18c]; Item8 items[8]; u8 pad2[0x280 - 0x22c]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
s8 fn_80037CCC(Unit *);
s32 fn_800BC204(u8 id) {
    Unit *u = GetUnit(id);
    s32 i;
    if (u == 0 || u->x188 == 0) return 0;
    i = (s8)fn_80037CCC(u);
    if (i < 0) return -1;
    u->items[i].flag = 0;
    return i + 4;
}
