#include "m2c_prelude.h"

s32 fn_80019E04(s8 *id);

u16 fn_800BBD68(s8 *iid) {
    s8 *temp_r3;

    temp_r3 = (s8 *)fn_80019E04(iid);
    if (temp_r3 == NULL) {
        return 0U;
    }
    return M2C_FIELD(temp_r3, u16 *, 0xE);
}
