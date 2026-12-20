#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
extern u8 lbl_80274508[0x101];
extern u8 lbl_80367A48;

void fn_8011BD08(void) {
    fn_8000E0E4(lbl_80274508 + 0x3BE);
}

s8 *fn_8011BD34(void) {
    return lbl_80274508 + 0x3C6;
}

u8 fn_8011BD44(void) {
    return (u8) (lbl_80367A48 == 0x86);
}
