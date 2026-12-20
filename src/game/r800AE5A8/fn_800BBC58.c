#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; void *x18c; u8 pad2[0xf0]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
typedef struct { u8 pad[0x14214]; u16 cost[1]; } Map_802CA518;
extern Map_802CA518 lbl_802CA518;
void fn_800227F8(void *, void *);
s32 fn_800BBC58(u8 id, s32 i) {
    Unit *u = GetUnit(id);
    s32 v;
    if (u == 0 || u->x188 == 0) return 0;
    fn_800227F8(&lbl_802CA518, u->x18c);
    v = (s16)lbl_802CA518.cost[i];
    if (v > 30000) v = -1;
    return v;
}
