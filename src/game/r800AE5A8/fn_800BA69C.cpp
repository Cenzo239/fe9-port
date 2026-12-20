#include "m2c_prelude.h"

struct Item8;
extern "C" {
void fn_8001C76C(Item8 *);
void fn_8001C5F8(Item8 *, s32);
void fn_8001D780(Item8 *, void *);
}
struct Item8 {
    u32 x0, x4;
    Item8() { fn_8001C76C(this); }
    ~Item8() { fn_8001C5F8(this, -1); }
};
struct Unit { u8 pad[0x188]; void *x188; u8 pad2[0x280 - 0x18c]; };
extern "C" {
extern Unit lbl_802B14E4[];
Item8 fn_8001C690(Item8 *);
void *fn_800C0658(void);
void fn_8007386C(Unit *, const Item8 &, void *);
}
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
extern "C" s32 fn_800BA69C(u8 id, void *arg) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    Item8 a;
    fn_8001D780(&a, arg);
    fn_8007386C(u, fn_8001C690(&a), fn_800C0658());
    return 1;
}
