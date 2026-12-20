#include "m2c_prelude.h"
extern const f32 lbl_8036A1FC;

struct Unit { u8 pad[0x15c]; s16 x15c; u8 pad1[0x22]; Unit *x180; Unit *x184; u8 pad2[0x18]; u32 x1a0; };
struct List { Unit *head; Unit *x4; u8 pad[0x34]; Unit *x3c; u8 pad2[0x24]; };
extern "C" {
extern List lbl_802CA264;
extern char lbl_80274508[];
extern u8 lbl_802CA518[];
extern u8 lbl_80367289;
void fn_8003D68C(Unit *, s32);
void fn_8003D60C(Unit *, s32);
Unit *fn_80016BDC(const char *);
void fn_8002297C(void *);
void fn_800C1060(s32);
}
static inline bool In(u8 v) { return (u8)(v - 1) <= 1; }
static inline bool InRange(void) {
    bool r = true;
    if (!In(lbl_80367289)) r = false;
    return r;
}
extern "C" void fn_8011A694(void) {
Unit *first; Unit *n3; Unit *n; Unit *n2; Unit *u3; Unit *u; Unit *u2; Unit *t;
    first = lbl_802CA264.head;
    for (u = lbl_802CA264.x4; u != 0; u = n) {
        n = u->x180;
        if (u->x1a0 & 0x10000) {
            fn_8003D68C(u, 0);
            if (u == first) break;
        }
    }
    for (u2 = lbl_802CA264.x3c; u2 != 0; u2 = n2) {
        n2 = u2->x184;
        fn_8003D60C(u2, 0);
        u2->x1a0 |= 0x10000DC;
    }
    t = fn_80016BDC(lbl_80274508 + 0x130);
    for (u3 = lbl_802CA264.head; u3 != 0; u3 = n3) {
        n3 = u3->x184;
        if (u3 != t) u3->x15c = lbl_8036A1FC * ((f32)t->x15c / lbl_8036A1FC);
    }
    fn_8002297C(lbl_802CA518);
    if (InRange()) fn_800C1060(0);
}
