#include "m2c_prelude.h"

extern u8 *lbl_802EF4C8[];

u8 fn_800BCD58(void) {
    u8 *p = lbl_802EF4C8[0];
    if (p != 0) return p[0x198];
    return 0;
}
