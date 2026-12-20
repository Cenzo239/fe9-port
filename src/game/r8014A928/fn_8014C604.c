#include "m2c_prelude.h"

typedef struct { u8 pad[8]; u8 x8; } Cls;
typedef struct { u8 pad[0x188]; void *x188; u8 pad2[4]; Cls *x190; u8 pad3[0x98]; u16 x22c; u8 pad4[0x52]; } Unit;
extern Unit lbl_802B14E4[];
void fn_80015320(s32, u8 *);
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
Unit *fn_8014C604(void) {
    u8 buf[16];
    Unit *best = 0;
    s32 max = 0;
    s32 i;
    fn_80015320(4, buf);
    for (i = 1; i < 0xa0; i++) {
        Unit *u = GetUnit(i);
        if (u->x188 && buf[u->x190->x8] && max < u->x22c) {
            max = u->x22c;
            best = u;
        }
    }
    return best;
}
