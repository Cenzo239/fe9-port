#include "m2c_prelude.h"

M2C_UNK fn_8003816C();
M2C_UNK fn_80050C90();

void fn_8011AE2C(s8 *arg0) {
    fn_8003816C(M2C_FIELD(arg0, s32 *, 0x30), M2C_FIELD(arg0, u8 *, 0x58), M2C_FIELD(arg0, u8 *, 0x59));
    fn_80050C90(M2C_FIELD(arg0, s32 *, 0x30));
}
