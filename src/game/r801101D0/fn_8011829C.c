#include "m2c_prelude.h"

M2C_UNK fn_8000C070();
M2C_UNK fn_80018AE4();
extern u8 lbl_802EF4C8[0x18];

void fn_8011829C(s8 *arg0) {
    fn_80018AE4();
    switch ((s32) M2C_FIELD(lbl_802EF4C8, u8 *, 8)) { /* irregular */
    case 0x81:
        fn_8000C070(arg0, 0x13U);
        return;
    case 0x80:
        fn_8000C070(arg0, M2C_FIELD(arg0, u8 *, 0x48));
        return;
    }
}
