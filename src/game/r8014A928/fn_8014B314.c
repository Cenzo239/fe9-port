#include "m2c_prelude.h"

extern s32 *lbl_80367B14;
s8 * fn_8000D2BC();
#if TARGET_PC /* prototype from the definition (C++ host TU) */
s8 fn_80146BE4(void *);
#else
s8 fn_80146BE4();
#endif
M2C_UNK fn_801475FC();

s32 fn_8014B314(void) {
    return 1;
}

s32 fn_8014B31C(void) {
    return *lbl_80367B14;
}

s32 fn_8014B328(void) {
    s32 temp_r31;

    temp_r31 = *lbl_80367B14;
    if (!(M2C_FIELD(fn_8000D2BC(temp_r31), u8 *, 5) & 4) || (fn_80146BE4(temp_r31) < 0)) {
        fn_801475FC(temp_r31, 0x64);
    }
    return 0;
}
