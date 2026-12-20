#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0x13]; s8 x19f[1]; u32 x1a0; u8 pad3[4]; s8 x1a8; u8 pad4[0xab]; u32 x254; u8 pad5[0x28]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
void fn_8003868C(Unit *, s32);
s32 fn_800BCF44(u8 id, s32 v) {
    Unit *u = GetUnit(id);
    if (u == 0) return 0;
    fn_8003868C(u, v);
    return 0;
}
