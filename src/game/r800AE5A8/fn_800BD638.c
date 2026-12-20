#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad1[0xe]; u8 x19a; u8 pad2; u8 x19c; u8 pad3[0x228 - 0x19d]; s16 x228; u8 pad4[0x280 - 0x22a]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
void fn_8003868C(Unit *, s32);
void fn_800381EC(Unit *, s32);
void fn_8003D5FC(Unit *, u8);
s32 fn_800BD638(u8 id, u32 field, s32 v) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    switch (field) {
    case 0:
        return 0;
    case 6:
        u->x19a = v;
        break;
    case 7:
        fn_8003868C(u, v);
        break;
    case 8:
        u->x19c = v;
        break;
    case 13:
        fn_800381EC(u, v);
        break;
    case 24:
        u->x228 = v;
        break;
    case 38:
        fn_8003D5FC(u, v);
        break;
    }
    return v;
}
