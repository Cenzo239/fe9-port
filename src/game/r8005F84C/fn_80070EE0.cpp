#include "m2c_prelude.h"

extern s32 lbl_802EF4C8[];
extern u8 lbl_80330EAC[];

struct Obj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual s32 v16(u8 *); virtual void v17(s32);
};
extern "C" {
void fn_801A6FB4(void *, s32, s32);
s32 fn_80070EE0(Obj *o, s32 a, u8 *b) {
    s32 g = lbl_802EF4C8[0];
    fn_801A6FB4(lbl_80330EAC, g, o->v16(b));
    return 0;
}
}
