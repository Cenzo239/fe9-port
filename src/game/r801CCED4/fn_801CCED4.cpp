#include "m2c_prelude.h"

#pragma use_lmw_stmw on
extern "C" s32 *fn_8013F748(void *, void *, s16 *);
struct O_801CCED4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual s16 v9() const; virtual s16 v10() const; virtual s16 v11() const;
    u8 pad[0x48 - 4]; s16 x48, x4a;
};
extern "C" void fn_801CCED4(s32 *ret, const O_801CCED4 *o) {
    void *spC;
    s16 sp8[2];
    s16 col = o->x48;
    s16 row = o->x4a - o->v11();
    s16 w = o->v9();
    s16 h = o->v10();
    sp8[0] = col * w;
    sp8[1] = row * h;
    *ret = *fn_8013F748((void *)o, &spC, sp8);
}
#pragma use_lmw_stmw reset
