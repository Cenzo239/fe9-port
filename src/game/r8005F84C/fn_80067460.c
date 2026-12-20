#include "m2c_prelude.h"

extern u8 lbl_80311B04[0x164];
extern M2C_UNK *lbl_80366DDC;

void fn_80067460(M2C_UNK *arg0) {
    M2C_UNK *var_r3;

    var_r3 = arg0;
    if (var_r3 == NULL) {
        var_r3 = lbl_80311B04;
    }
    lbl_80366DDC = var_r3;
}
