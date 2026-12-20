#include "m2c_prelude.h"

M2C_UNK OSSetProgressiveMode();
extern u8 lbl_802EF4C8[0x18];
extern s32 lbl_803682A4;

void fn_801FF2D0(void) {
    switch ((s32) M2C_FIELD(lbl_802EF4C8, u8 *, 8)) { /* irregular */
    case 0x81:
        lbl_803682A4 |= 0x40;
        OSSetProgressiveMode(1);
        return;
    case 0x80:
        lbl_803682A4 &= 0xFFFFFFBF;
        OSSetProgressiveMode(0);
        return;
    }
}

void fn_801FF33C(void) {

}
