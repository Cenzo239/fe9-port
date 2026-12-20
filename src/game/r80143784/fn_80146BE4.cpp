#include "m2c_prelude.h"

#pragma use_lmw_stmw on
struct B0 { void **x0; s32 x4; };
struct Ent : B0 { virtual bool v0(); u8 xc; u8 pad[0x23]; };
extern "C" {
extern Ent lbl_803301A8[];
void *fn_8000D2BC(void *);
s8 fn_80146BE4(void *name) {
    Ent *e; s32 i;
    for (i = 0; i < 0x1c; i++) {
        e = &lbl_803301A8[(u8)i];
        bool ok = false;
        if ((e->xc & 1) && e->v0()) ok = true;
        if (ok) { void *a = fn_8000D2BC(name); if (a == fn_8000D2BC(*e->x0)) return i; }
    }
    return -1;
}
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
extern "C" {
extern Ent lbl_8032FF08[];
void *fn_8000D2BC(void *);
s8 fn_80146C94(void *name) {
    Ent *e; s32 i;
    for (i = 0; i < 4; i++) {
        e = &lbl_8032FF08[(u8)i];
        bool ok = false;
        if ((e->xc & 1) && e->v0()) ok = true;
        if (ok) { void *a = fn_8000D2BC(name); if (a == fn_8000D2BC(*e->x0)) return i; }
    }
    return -1;
}
}
#pragma use_lmw_stmw reset
