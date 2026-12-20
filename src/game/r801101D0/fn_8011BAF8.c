#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
extern u8 lbl_80274508[0x101];
u8 fn_801E3620();
extern u8 lbl_80330708[0x578];
extern u8 lbl_80331FB8[0x48];
extern s32 lbl_80367110;
extern u8 lbl_80367A48;

void fn_8011BAF8(void) {
    fn_8000E0E4(lbl_80274508 + 0x385);
}

s8 *fn_8011BB24(void) {
    return lbl_80274508 + 0x38F;
}

u8 fn_8011BB34(void) {
    if ((u8) M2C_FIELD(lbl_80330708, u8 *, 0x10) > 0x1FU) {
        return 2U;
    }
    if (!(lbl_80367110 & 0x10) && (fn_801E3620(lbl_80331FB8) == 0)) {
        return 2U;
    }
    return (u8) (lbl_80367A48 == 0x87);
}
