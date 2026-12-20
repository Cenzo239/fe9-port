#include "m2c_prelude.h"

extern s8 *lbl_803672F8;

void fn_800680AC(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    M2C_FIELD(lbl_803672F8, s16 *, 0x1C) = arg0;
    M2C_FIELD(lbl_803672F8, s16 *, 0x1E) = arg1;
    M2C_FIELD(lbl_803672F8, s16 *, 0x20) = arg2;
    M2C_FIELD(lbl_803672F8, s16 *, 0x22) = arg3;
}
