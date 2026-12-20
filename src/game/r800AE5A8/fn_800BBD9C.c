#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0x30]; u8 x1bc[0xc4]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
u8 *fn_80019DD0(s32);
void fn_80105CEC(void *, u8);
s32 fn_800BBD9C(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    fn_80105CEC(u->x1bc, fn_80019DD0(a)[0x18]);
    return 1;
}

s32 fn_80105BC0(void *, u8);
u8 fn_800BBE1C(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    return fn_80105BC0(u->x1bc, fn_80019DD0(a)[0x18]);
}
