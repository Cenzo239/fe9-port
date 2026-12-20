#include "m2c_prelude.h"

M2C_UNK fn_8000C060();
M2C_UNK fn_8000C070();
M2C_UNK fn_80018AE4();
M2C_UNK fn_800A8478();
u32 fn_8013FF94();
M2C_UNK fn_80140210();
M2C_UNK fn_8018DB4C();
extern u8 fn_80119738[0x30];
extern u8 lbl_802EF4C8[0x18];
extern u8 lbl_803671C0;

void fn_8011A0CC(s8 *arg0) {
    s32 temp_r31;

    goto loop_2;
block_1:
    fn_80018AE4();
loop_2:
    if ((u8) lbl_803671C0 != 0) {
        goto block_1;
    }
    fn_800A8478();
    fn_8018DB4C();
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x44);
    fn_8000C060(temp_r31, fn_80119738);
    fn_8000C070(temp_r31, 1);
    if (fn_8013FF94(arg0, 0x40, 0) == 0U) {
        goto block_5;
    }
    fn_80140210(arg0, fn_8013FF94(arg0, 0x40, 0), 1);
block_5:
    M2C_FIELD(lbl_802EF4C8, s8 *, 0xD) = -1;
    M2C_FIELD(lbl_802EF4C8, s8 *, 0xE) = -1;
    return;
}
