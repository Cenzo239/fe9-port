#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
extern u8 lbl_80274508[0x101];
u32 fn_8000D354(s8 *);
extern u8 lbl_80367A48;

void fn_8011BDD8(void) {
    fn_8000E0E4(lbl_80274508 + 0x3E1);
}

s8 *fn_8011BE04(void) {
    return lbl_80274508 + 0x3ED;
}

u8 fn_8011BE14(void) {
    if (fn_8000D354(lbl_80274508 + 0x3F9) == 0U) {
        return 3U;
    }
    return (u8) (lbl_80367A48 == 0x84);
}
