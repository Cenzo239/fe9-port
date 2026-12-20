#include "m2c_prelude.h"

extern u8 lbl_80319A68[0x40];

s32 fn_800B2D94(void) {
    M2C_FIELD(lbl_80319A68, s32 *, 0) = 2;
    M2C_FIELD(lbl_80319A68, s32 *, 4) = 3;
    M2C_FIELD(lbl_80319A68, s32 *, 8) = 7;
    M2C_FIELD(lbl_80319A68, s32 *, 0xC) = 8;
    M2C_FIELD(lbl_80319A68, s32 *, 0x10) = 9;
    M2C_FIELD(lbl_80319A68, s32 *, 0x14) = 0xA;
    M2C_FIELD(lbl_80319A68, s32 *, 0x18) = 0xB;
    M2C_FIELD(lbl_80319A68, s32 *, 0x1C) = 0xC;
    return 1;
}
