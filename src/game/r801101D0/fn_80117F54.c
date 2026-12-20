#include "m2c_prelude.h"

extern s32 lbl_802EF4C8[];
void fn_8013FED0(void *);
void fn_8007D064(s32, void *, s32);
void fn_80117F54(void *p) {
    fn_8013FED0(p);
    fn_8007D064(lbl_802EF4C8[0], p, 0);
}
