#include "m2c_prelude.h"

u8 fn_8008A59C();
M2C_UNK fn_80120354();
M2C_UNK fn_80120CFC();
extern u8 lbl_80367A58[0x2];

void fn_80120304(s8 *arg0) {
    fn_80120CFC(lbl_80367A58);
    if (((u8) M2C_FIELD(arg0, u8 *, 0x63) == 0) || (fn_8008A59C() == 0)) {
        fn_80120354(arg0);
    }
}
