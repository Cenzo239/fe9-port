#include "m2c_prelude.h"

extern u8 lbl_80311AF8[0xc];
extern M2C_UNK *lbl_80366DD4;

void fn_800675C8(M2C_UNK *arg0) {
    M2C_UNK *var_r3;

    var_r3 = arg0;
    if (var_r3 == NULL) {
        var_r3 = lbl_80311AF8;
    }
    lbl_80366DD4 = var_r3;
}
