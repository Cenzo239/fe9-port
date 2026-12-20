#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0x13]; s8 x19f[1]; u32 x1a0; u8 pad3[4]; s8 x1a8; u8 pad4[0xab]; u32 x254; u8 pad5[0x28]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
u32 fn_800BD334(u8 id, u32 f) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    u->x1a0 |= f;
    return u->x1a0;
}
