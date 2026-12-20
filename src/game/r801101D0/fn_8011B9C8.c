#include "m2c_prelude.h"

extern u8 lbl_802EF4C8[];
s32 fn_8011B9C8(s32 a, u8 *b) {
    (*(u8 **)(b + 0x18))[0x48] = 1;
    lbl_802EF4C8[8] = 0x88;
    return 5;
}
