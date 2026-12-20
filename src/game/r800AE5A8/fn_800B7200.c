#include "m2c_prelude.h"

extern u8 lbl_8031FFC0[0x10];
M2C_UNK fn_800162B8();
M2C_UNK fn_80016DE0();
M2C_UNK fn_8002297C();
M2C_UNK fn_801A7CDC();
extern u8 lbl_802CA518[0x24ef0];
extern u8 lbl_80330EAC[0xcc4];
M2C_UNK fn_80016180();
M2C_UNK fn_800163F8();

u8 fn_800B7200(void) {
    return M2C_FIELD(lbl_8031FFC0, u8 *, 0xA);
}

s32 fn_800B7210(void) {
    fn_800162B8();
    fn_801A7CDC(lbl_80330EAC);
    fn_80016DE0();
    fn_8002297C(lbl_802CA518);
    return 1;
}

s32 fn_800B7250(void) {
    fn_800162B8();
    fn_800163F8();
    fn_80016180();
    return 1;
}
