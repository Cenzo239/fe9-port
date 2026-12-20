#include "m2c_prelude.h"
u8 fn_800EB788(void *);
M2C_UNK fn_801E0D78();
extern u8 lbl_803682F0[0x8];

void fn_801E0D30(s8 *arg0) {
    if (fn_800EB788(arg0) == 0) {
        fn_801E0D78(lbl_803682F0, arg0, M2C_FIELD(arg0, s32 *, 0x60), M2C_FIELD(arg0, s32 *, 0x64));
    }
}
