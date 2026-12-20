#include "m2c_prelude.h"

s32 GetTRKConnected();
#if TARGET_PC /* prototype from the definition (C++ host TU) */
u8 fn_8022A4F0(s32, s32);
#else
u8 fn_8022A4F0();
#endif

s32 fn_8022B4AC(s32 arg0) {
    u8 temp_r3;

    if (GetTRKConnected() != 0) {
        goto block_2;
    }
    return 1;
block_2:
    temp_r3 = fn_8022A4F0(0xD3, arg0);
    if ((s32) temp_r3 == 1) {
        goto block_10;
    }
    if ((s32) temp_r3 >= 1) {
        goto block_6;
    }
    if ((s32) temp_r3 >= 0) {
        goto block_8;
    }
    goto block_10;
block_6:
    if ((s32) temp_r3 >= 3) {
        goto block_10;
    }
    goto block_9;
block_8:
    return 0;
block_9:
    return 2;
block_10:
    return 1;
}
