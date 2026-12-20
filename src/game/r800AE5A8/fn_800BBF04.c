#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0x280 - 0x18c]; } Unit;
extern Unit lbl_802B14E4[];
extern u8 lbl_80330708[];
extern u8 lbl_803200AC[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
u8 fn_8014D8DC(void *);
void **fn_80037BD0(Unit *, s32);
void fn_800C35C4(void *, void **);
void fn_800949A4(Unit *, s8);
s32 fn_800BBF04(u8 id, s32 slot) {
    Unit *u = GetUnit(id);
    void **item;
    if (u == 0 || u->x188 == 0) return 0;
    if (!fn_8014D8DC(lbl_80330708)) return 0;
    item = fn_80037BD0(u, slot);
    if (*item == 0) return 0;
    fn_800C35C4(lbl_803200AC, item);
    fn_800949A4(u, slot);
    return 1;
}
