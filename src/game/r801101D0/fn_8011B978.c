#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
extern u8 lbl_80274508[0x101];
extern u8 lbl_80367A48;

void fn_8011B978(void) {
    fn_8000E0E4(lbl_80274508 + 0x357);
}

s8 *fn_8011B9A4(void) {
    return lbl_80274508 + 0x364;
}

u8 fn_8011B9B4(void) {
    return (u8) (lbl_80367A48 == 0x88);
}
