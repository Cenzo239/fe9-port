#include "m2c_prelude.h"

s32 fn_8000C0C0();
extern u8 lbl_8029B7FC[0x68];

s32 fn_8020055C(void) {
    return fn_8000C0C0(lbl_8029B7FC) != 0;
}
