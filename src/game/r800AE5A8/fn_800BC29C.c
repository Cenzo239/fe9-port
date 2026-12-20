#include "m2c_prelude.h"

typedef struct { void *x0; u8 x4; u8 b7 : 1; u8 b6 : 1; u8 rest : 6; } Item8;
typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0x280 - 0x18c]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
u8 fn_80105BC0(void *, s32);
s8 fn_80037E00(Unit *);
Item8 *fn_80037BBC(Unit *, s32);
void fn_80184C7C(Unit *, s32, s32, s32);
s32 fn_800BC29C(u8 id) {
    Unit *u = GetUnit(id);
    s32 i;
    if (u == 0 || u->x188 == 0) return 0;
    if (fn_80105BC0((u8 *)u + 0x1bc, 8)) return -1;
    i = fn_80037E00(u);
    if (i < 0) return -1;
    { Item8 *it = fn_80037BBC(u, i); it->b7 = 0; }
    if (i >= 0 && i <= 3) fn_80184C7C(u, 0, 4, 0);
    return i;
}
