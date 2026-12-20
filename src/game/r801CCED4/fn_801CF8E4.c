#include "m2c_prelude.h"

M2C_UNK fn_8006EDA0();
extern u8 lbl_80331D00[0x2b8];

void fn_801CF8E4(s8 *arg0) {
    u8 temp_r4;
    s8 *temp_r31;

    temp_r4 = M2C_FIELD(arg0, u8 *, 0x30);
    temp_r31 = lbl_80331D00 + (temp_r4 * 0x15C);
    fn_8006EDA0(temp_r31, temp_r4);
    fn_8006EDA0(temp_r31 + 4);
}
