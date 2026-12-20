#include "m2c_prelude.h"

s32 fn_8000D354(s8 *);
M2C_UNK fn_800A87D4();
s8 * fn_801A46BC();
extern u8 lbl_80330EAC[0xcc4];

s32 fn_800BA96C(void) {
    s8 *temp_r3;

    temp_r3 = fn_801A46BC(lbl_80330EAC);
    if (temp_r3 == NULL) {
        return 0;
    }
    return fn_8000D354((s8 *)fn_800A87D4(M2C_FIELD(temp_r3, s32 *, 0x188))) != 0;
}
