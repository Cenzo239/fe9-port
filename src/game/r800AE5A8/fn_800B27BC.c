#include "m2c_prelude.h"

u8 fn_8025ED80();
extern u8 lbl_80317338[0x26e0];

void fn_800B27BC(void) {
    s32 var_r6;
    u16 temp_r5;
    u16 temp_r5_2;
    u16 temp_r5_3;

    if ((fn_8025ED80() != 0) && ((u16) M2C_FIELD(lbl_80317338, u16 *, 0x12C) == 1)) {
        var_r6 = 0;
        temp_r5 = M2C_FIELD(M2C_FIELD(lbl_80317338, s8 **, 0xF8), u16 *, 0);
        if ((temp_r5 & 8) && !(temp_r5 & 0x400) && !(temp_r5 & 2)) {
            if (temp_r5 & 0x1000) {
                var_r6 = 1;
            }
            if (((u16) M2C_FIELD(M2C_FIELD(lbl_80317338, s8 **, 0xF8), u16 *, 0x1E) == 2) && (temp_r5 & 0x2000)) {
                var_r6 = 1;
            }
        }
        temp_r5_2 = M2C_FIELD(M2C_FIELD(lbl_80317338, s8 **, 0xF8), u16 *, 0x13C);
        if ((temp_r5_2 & 8) && !(temp_r5_2 & 0x400) && !(temp_r5_2 & 2)) {
            if (temp_r5_2 & 0x1000) {
                var_r6 = 1;
            }
            if (((u16) M2C_FIELD(M2C_FIELD(lbl_80317338, s8 **, 0xF8), u16 *, 0x15A) == 2) && (temp_r5_2 & 0x2000)) {
                var_r6 = 1;
            }
        }
        temp_r5_3 = M2C_FIELD(M2C_FIELD(lbl_80317338, s8 **, 0xF8), u16 *, 0x278);
        if ((temp_r5_3 & 8) && !(temp_r5_3 & 0x400) && !(temp_r5_3 & 2)) {
            if (temp_r5_3 & 0x1000) {
                var_r6 = 1;
            }
            if (((u16) M2C_FIELD(M2C_FIELD(lbl_80317338, s8 **, 0xF8), u16 *, 0x296) == 2) && (temp_r5_3 & 0x2000)) {
                var_r6 = 1;
            }
        }
        if (var_r6 != 0) {
            M2C_FIELD(lbl_80317338, u16 *, 0x12C) = 2U;
            return;
        }
        M2C_FIELD(lbl_80317338, u16 *, 0x12C) = 0U;
    }
}

void fn_800B28DC(void) {
    if ((u16) M2C_FIELD(lbl_80317338, u16 *, 0x12C) == 0) {
        M2C_FIELD(lbl_80317338, u16 *, 0x12C) = 1U;
    }
}
