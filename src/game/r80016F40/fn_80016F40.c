#include "m2c_prelude.h"

M2C_UNK __destroy_arr();
extern u8 fn_800169A8[0x94];
extern u8 lbl_802B14E4[0x18d80];
M2C_UNK __construct_array();
extern u8 fn_8001C5F8[0x98];
extern u8 fn_8001C76C[0x84];

void fn_80016F40(void) {
    __destroy_arr(lbl_802B14E4, fn_800169A8, 0x280, 0x9F);
}

s8 *fn_80016F78(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x1A0) = 0;
    __construct_array(arg0 + 0x1CC, fn_8001C76C, fn_8001C5F8, 8, 4);
    __construct_array(arg0 + 0x1EC, fn_8001C76C, fn_8001C5F8, 8, 4);
    M2C_FIELD(arg0, s16 *, 0x228) = 0;
    M2C_FIELD(arg0, s16 *, 0x22A) = 0;
    M2C_FIELD(arg0, s16 *, 0x22C) = 0;
    M2C_FIELD(arg0, s16 *, 0x22E) = 0;
    M2C_FIELD(arg0, s16 *, 0x230) = 0;
    M2C_FIELD(arg0, s16 *, 0x232) = 0;
    M2C_FIELD(arg0, s8 *, 0x234) = 0;
    M2C_FIELD(arg0, s8 *, 0x235) = 0;
    return arg0;
}
