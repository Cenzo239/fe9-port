#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0xf4]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
typedef struct { u8 pad[5]; u8 f : 1; u8 g : 7; } Item;
Item *fn_80037BD0(Unit *, s32);
u32 fn_800BC588(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    return fn_80037BD0(u, a)->f != 0;
}
