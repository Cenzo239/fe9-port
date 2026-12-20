#include "m2c_prelude.h"

s8 * fn_8000C0C0();
extern u8 lbl_8028FE50[0x80];

u32 fn_8011D484(void) {
    u32 temp_r3;
    s8 *temp_r3_2;

    temp_r3_2 = fn_8000C0C0(lbl_8028FE50);
    if (temp_r3_2 != NULL) {
        temp_r3 = M2C_FIELD(temp_r3_2, u32 *, 0x58);
        if (temp_r3 != 0U) {
            return temp_r3;
        }
    }
    return 0U;
}
