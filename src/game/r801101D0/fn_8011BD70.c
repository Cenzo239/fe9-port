#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
extern u8 lbl_80274508[0x101];
extern u8 lbl_80367A48;

void fn_8011BD70(void) {
    fn_8000E0E4(lbl_80274508 + 0x3CF);
}

s8 *fn_8011BD9C(void) {
    return lbl_80274508 + 0x3D8;
}

u8 fn_8011BDAC(void) {
    return (u8) (lbl_80367A48 == 0x85);
}
