#include "m2c_prelude.h"

M2C_UNK fn_8006EDA0();
M2C_UNK fn_800C426C(void *);
extern u8 lbl_80368418[0x4];

void fn_801FDA08(s8 *arg0) {
    fn_8006EDA0(lbl_80368418);
    fn_800C426C((void *)M2C_FIELD(arg0, s32 *, 0x30));
}
