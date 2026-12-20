#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
extern u8 lbl_80274508[0x101];
extern u8 lbl_80367A48;

void fn_8011BE78(void) {
    fn_8000E0E4(lbl_80274508 + 0x402);
}

s8 *fn_8011BEA4(void) {
    return lbl_80274508 + 0x412;
}

u8 fn_8011BEB4(void) {
    return (u8) (lbl_80367A48 == 0x83);
}
