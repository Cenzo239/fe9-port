#include "m2c_prelude.h"



s32 fn_800C273C(s8 *arg0, u16 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, s8 **, 8), s32 *, 0x24) + arg1;
}
