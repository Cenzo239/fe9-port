#include "m2c_prelude.h"

typedef struct { u8 pad[8]; u8 state; } Cls;
typedef struct { u8 pad[0x188]; void *x188; u8 pad1[4]; Cls *x190; u8 pad2[0xa]; s8 x19e; u8 pad3[1]; u32 x1a0; u8 pad4[0xdc]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
s32 fn_800BCD7C(u8 id) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    switch (u->x190->state) {
    case 0:
    case 5:
        u->x1a0 |= 0x20000;
    }
    return 1;
}

s32 fn_800BCDF0(u8 id) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    switch (u->x190->state) {
    case 0:
    case 5:
        u->x1a0 |= 0x10000;
    }
    return 1;
}
