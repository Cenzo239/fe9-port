#include "m2c_prelude.h"

#pragma use_lmw_stmw on
typedef struct Unit { u8 pad[0x184]; struct Unit *x184; u8 pad2[8]; void *x190; u8 pad3[0xc]; u32 x1a0; } Unit;
typedef struct { Unit *head; s32 a, b; } List;
extern List lbl_802CA264;
void fn_8001594C(List *, s32);
void fn_800156A0(void *, Unit *);
void fn_80015718(List *, Unit *);
void fn_8011ACFC(void) {
    List tmp;
    Unit *next; Unit *nx; u32 f; Unit *u; Unit *u2; Unit *v;
    fn_8001594C(&tmp, 0);
    for (u = lbl_802CA264.head; u != NULL; u = next) {
        next = u->x184;
        if (!(u->x1a0 & 0x10000DC)) {
            fn_800156A0(u->x190, u);
            fn_80015718(&tmp, u);
        }
    }
    for (u2 = lbl_802CA264.head; u2 != NULL; u2 = next) {
        next = u2->x184;
        if (!(u2->x1a0 & 0x10000DC)) break;
        fn_800156A0(u2->x190, u2);
        fn_80015718(&tmp, u2);
        u2->x1a0 |= 0x10000DC;
    }
    for (v = tmp.head; v != NULL; v = nx) {
        nx = v->x184;
        f = v->x1a0 & 0x10000DC;
        fn_800156A0(v->x190, v);
        fn_80015718(&lbl_802CA264, v);
        if (f) v->x1a0 |= 0x10000DC;
    }
}
#pragma use_lmw_stmw reset
