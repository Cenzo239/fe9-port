#include "m2c_prelude.h"

M2C_UNK fn_8000C070();
s8 * fn_8000C0C0();
M2C_UNK fn_80120CCC();
extern u8 lbl_8028FE50[0x80];
extern u16 lbl_80367A58;
M2C_UNK fn_8000C5E0();
M2C_UNK fn_8000C60C();
M2C_UNK fn_80013864();
M2C_UNK fn_8011DED8();
M2C_UNK fn_80120CFC();
extern s32 lbl_80367110;

void fn_8011D5EC(void) {
    s32 temp_r5;
    s8 *temp_r31;

    temp_r31 = fn_8000C0C0(lbl_8028FE50);
    fn_80120CCC(&lbl_80367A58);
    temp_r5 = M2C_FIELD(temp_r31, s32 *, 0x30);
    M2C_FIELD(temp_r31, s32 *, 0x30) = (s32) (temp_r5 + 2);
    lbl_80367A58 &= 0xFFFFFFEF;
    fn_8000C070(temp_r31, 1, temp_r5);
}

void fn_8011D650(void) {
    s32 temp_r5;
    s8 *temp_r31;

    temp_r31 = fn_8000C0C0(lbl_8028FE50);
    fn_80120CCC(&lbl_80367A58);
    fn_8000C5E0(temp_r31);
    temp_r5 = M2C_FIELD(temp_r31, s32 *, 0x30);
    M2C_FIELD(temp_r31, s32 *, 0x30) = (s32) (temp_r5 + 2);
    lbl_80367A58 &= 0xFFFFFFEF;
    fn_8000C070(temp_r31, 1, temp_r5);
    fn_80120CFC(&lbl_80367A58);
    if (lbl_80367110 & 3) {
        fn_8011DED8(temp_r31);
        if (!(lbl_80367A58 & 0x10)) {
            fn_8000C60C(temp_r31);
        }
    } else {
        fn_80013864();
    }
}
