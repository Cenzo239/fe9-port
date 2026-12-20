#include "m2c_prelude.h"

M2C_UNK fn_8002297C();
M2C_UNK fn_8003DFB8();
M2C_UNK fn_801A251C();
extern u8 lbl_802B14E4[0x18d80];
extern u8 lbl_802CA518[0x24ef0];

s32 fn_800BA8F8(u8 arg0) {
    s8 *var_r3;

    if (arg0 != 0) {
        var_r3 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r3 = NULL;
    }
    if ((var_r3 == NULL) || ((u32) M2C_FIELD(var_r3, u32 *, 0x188) == 0U)) {
        return 0;
    }
#if TARGET_PC
    ((void (*)(void *))fn_8003DFB8)(var_r3);   /* the console passes the unit through r3 */
#else
    fn_8003DFB8();
#endif
    fn_8002297C(lbl_802CA518);
    fn_801A251C();
    return 1;
}
