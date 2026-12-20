#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0x280 - 0x18c]; } Unit;
extern Unit lbl_802B14E4[];
extern u8 lbl_803200AC[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
void **fn_80037BD0(Unit *, s32);
void fn_800C35C4(void *, void **);
void fn_8001D580(void **);
void fn_800947E0(Unit *);
s32 fn_800BBFD0(u8 id) {
    Unit *u = GetUnit(id);
    void **it;
    s32 i;
    if (u == 0 || u->x188 == 0) return 0;
    for (i = 0; i < 8; i++) {
        it = fn_80037BD0(u, i);
        if (it && *it) {
            fn_800C35C4(lbl_803200AC, it);
            fn_8001D580(it);
        }
    }
    fn_800947E0(u);
    return 1;
}
