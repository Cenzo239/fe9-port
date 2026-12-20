#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
extern u8 lbl_80274508[0x101];
extern u8 lbl_80367A48;

void fn_8011BEE0(void) {
    fn_8000E0E4(lbl_80274508 + 0x41D);
}

s8 *fn_8011BF0C(void) {
    return lbl_80274508 + 0x429;
}

u8 fn_8011BF1C(void) {
    return (u8) (lbl_80367A48 == 0x82);
}
