#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
extern u8 lbl_80274508[0x101];
extern u8 lbl_80367A48;

void fn_8011BFB0(void) {
    fn_8000E0E4(lbl_80274508 + 0x44F);
}

s8 *fn_8011BFDC(void) {
    return lbl_80274508 + 0x45C;
}

u8 fn_8011BFEC(void) {
    return (u8) (lbl_80367A48 == 0x80);
}
