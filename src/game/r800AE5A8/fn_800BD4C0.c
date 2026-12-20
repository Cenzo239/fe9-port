#include "m2c_prelude.h"

typedef struct { u8 pad[8]; u8 x8; } Class_;
typedef struct { u8 pad[0x188]; void *x188; u8 pad1[4]; Class_ *x190; u8 pad2[4]; u8 x198; u8 pad3[5]; s8 x; s8 y; u32 x1a0; u8 pad4[0x280 - 0x1a4]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
void fn_80015320(s32, u8 *);
u8 fn_800BD4C0(s32 x, s32 y) {
    u8 vis[8];
    Unit *found = 0;
    s32 i;
    fn_80015320(3, vis);
    for (i = 1; i < 0xa0; i++) {
        Unit *u = GetUnit(i);
        if (u->x188 && vis[u->x190->x8] && !(u->x1a0 & 0x1c) && x == u->x && y == u->y) found = u;
    }
    if (found == 0) return 0;
    return found->x198;
}
