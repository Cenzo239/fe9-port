#include "m2c_prelude.h"

struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(void *, u8 *);
};
extern "C" {
extern void **lbl_80367B00;
extern s32 lbl_80367B04;
extern s8 lbl_80367B0D;
extern s32 lbl_80367B10;
extern void *lbl_80367B14;
extern u8 lbl_80367B34[8];
void *fn_8000D2BC(void *);
void fn_80024398(void *, void *, s32);
s32 fn_8014AA18(Obj *o, void *b, u8 *c) {
    s32 i = c[0x3a] + lbl_80367B0D * 0x18;
    lbl_80367B10 = i;
    if (i >= lbl_80367B04) return 0;
    lbl_80367B14 = fn_8000D2BC(lbl_80367B00[i]);
    o->v9(b, c);
    fn_80024398(lbl_80367B34, b, 0);
    return 0;
}
}
