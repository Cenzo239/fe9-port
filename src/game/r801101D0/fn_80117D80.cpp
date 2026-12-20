#include "m2c_prelude.h"

#pragma use_lmw_stmw on
struct Unit { u8 pad[0x1a0]; u32 x1a0; };
struct Map { u8 pad[0xd]; u8 g0[0x1000]; };
struct Cnt { s32 count; u8 pad[0x20]; };
extern "C" {
extern Map lbl_802CA518;
extern Cnt lbl_802EF4E0;
extern u8 lbl_80367289;
void fn_8002297C(void *);
void fn_800C1060(s32);
u8 *fn_8002F658(Cnt *, s32);
void fn_8003816C(Unit *, u8, u8);
void fn_80050C90(Unit *);
}
static inline bool In(u8 v) { return (u8)(v - 1) <= 1; }
static inline bool InRange(void) {
    bool r = true;
    if (!In(lbl_80367289)) r = false;
    return r;
}
static inline void Refresh(void) {
    fn_8002297C(&lbl_802CA518);
    if (InRange()) fn_800C1060(0);
}
extern "C" s32 fn_80117D80(void *self, Unit *u) {
    s32 r = 0;
    if (!(u->x1a0 & 0x10000DC)) {
        if (u->x1a0 & 0x10000) return 0;
        u->x1a0 |= 0x10000DC;
        Refresh();
        r = 1;
    } else {
        s32 i;
        if (u->x1a0 & 0x200000) return 0;
        for (i = 0; i < lbl_802EF4E0.count; i++) {
            u8 *p = fn_8002F658(&lbl_802EF4E0, i);
            if (lbl_802CA518.g0[(s8)p[0] + ((s8)p[1] << 6)] == 0) {
                u->x1a0 &= ~0x10000DC;
                fn_8003816C(u, p[0], p[1]);
                fn_80050C90(u);
                Refresh();
                r = 1;
                break;
            }
        }
    }
    return r;
}
#pragma use_lmw_stmw reset
