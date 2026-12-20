#include "m2c_prelude.h"

M2C_UNK fn_80040844();
M2C_UNK fn_800462FC();
M2C_UNK fn_80046360();
extern u8 fn_800C1730[0x254];
extern u8 lbl_80367289;

void fn_800C1984(void) {
    if ((u8) lbl_80367289 == 0) {
        fn_800462FC(fn_80040844(), 0, fn_800C1730);
        return;
    }
    fn_80046360(fn_80040844(), 0, fn_800C1730, 0, 0, 0x8000);
}
