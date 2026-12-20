#include "m2c_prelude.h"

typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0xf4]; } Unit;
extern Unit lbl_802B14E4[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
s32 fn_80092F9C(Unit *);
u8 fn_800BC684(u8 id) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    return fn_80092F9C(u);
}

void *fn_80037BD0(Unit *, s32);
void fn_8001D780(void *, s32);
s32 fn_800BC6E8(u8 id, s32 a, s32 b) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    fn_8001D780(fn_80037BD0(u, a), b);
    return 1;
}

void fn_800949A4(Unit *, s8);
s32 fn_800BC760(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    fn_800949A4(u, a);
    return 1;
}

void fn_80094A54(Unit *, s32 a);
s32 fn_800BC7C8(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    fn_80094A54(u, a);
    return 1;
}

s32 fn_80019E04(s32);
s32 fn_80093010(Unit *, s32);
static inline s32 Wrap_80019E04(s32 a) { return fn_80019E04(a); }
s32 fn_800BC82C(u8 id, s32 a) { Unit *u = GetUnit(id); if (u == 0 || u->x188 == 0) return 0; { s32 b = fn_80019E04(a); return fn_80093010(u, b); } }

void fn_8003C56C(Unit *, s32 a);
s32 fn_800BC8A8(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    fn_8003C56C(u, a);
    return 1;
}

void fn_8003C5AC(Unit *, s32 a);
s32 fn_800BC90C(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    fn_8003C5AC(u, a);
    return 1;
}

void fn_8003C5EC(Unit *, s32 a);
s32 fn_800BC970(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    fn_8003C5EC(u, a);
    return 1;
}

void fn_8003C634(Unit *, s32 a);
s32 fn_800BC9D4(u8 id, s32 a) {
    Unit *u = GetUnit(id);
    if (u == 0 || u->x188 == 0) return 0;
    fn_8003C634(u, a);
    return 1;
}
