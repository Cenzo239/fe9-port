#include "m2c_prelude.h"

M2C_UNK OSSetEuRgb60Mode();
extern u8 lbl_802EF4C8[0x18];
extern s32 lbl_803682A4;

void fn_80201534(void) {
    switch ((s32) M2C_FIELD(lbl_802EF4C8, u8 *, 8)) { /* irregular */
    case 0x81:
        lbl_803682A4 |= 0x100;
        OSSetEuRgb60Mode(1);
        return;
    case 0x80:
        lbl_803682A4 &= 0xFFFFFEFF;
        OSSetEuRgb60Mode(0);
        return;
    }
}

void fn_802015A0(void) {

}
