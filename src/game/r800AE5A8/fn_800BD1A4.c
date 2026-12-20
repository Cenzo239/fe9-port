#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad1[0x12]; s8 x; s8 y; u8 pad2[0x280 - 0x1a0]; } Unit;
extern Unit lbl_802B14E4[];
extern u8 lbl_802CA518[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
void fn_8003816C(Unit *, s8, s8);
void fn_8003EA84(Unit *, Unit *);
void fn_8002297C(void *);
s32 fn_800BD1A4(u8 a, u8 b) {
    Unit *ua = GetUnit(a);
    Unit *ub;
    if (ua == 0 || ua->x188 == 0) return 0;
    ub = GetUnit(b);
    if (ub == 0 || ub->x188 == 0) return 0;
    fn_8003816C(ub, ua->x + 1, ua->y);
    fn_8003EA84(ua, ub);
    fn_8002297C(lbl_802CA518);
    return 1;
}
