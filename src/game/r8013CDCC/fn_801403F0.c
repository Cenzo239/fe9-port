#include "m2c_prelude.h"

M2C_UNK fn_80142060();

s8 *fn_801403F0(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0x30) = 0;
    fn_80142060(arg0 + 0x34);
    return arg0;
}
