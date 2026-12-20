#include "m2c_prelude.h"

extern u8 fragmentinfo_8033DD28[0x1000];

void __unregister_fragment(s32 arg0) {
    s8 *temp_r3;

    if ((arg0 >= 0) && (arg0 < 1)) {
        temp_r3 = fragmentinfo_8033DD28 + (arg0 * 0xC);
        M2C_FIELD(temp_r3, s32 *, 0) = 0;
        M2C_FIELD(temp_r3, s32 *, 4) = 0;
        M2C_FIELD(temp_r3, s32 *, 8) = 0;
    }
}
