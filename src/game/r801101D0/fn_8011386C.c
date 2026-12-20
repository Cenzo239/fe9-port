#include "m2c_prelude.h"

u8 fn_8019906C();
s32 fn_80199114();
M2C_UNK fn_801990A4();
M2C_UNK fn_801990DC();

void fn_8011386C(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x14C) = -1;
}

s32 fn_80113878(s8 *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x19C) != 0;
}

u8 fn_8011388C(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x1B4);
}

s32 fn_80113894(s8 *arg0) {
    if ((fn_8019906C(M2C_FIELD(arg0, s32 *, 0x11C)) != 0) && (fn_80199114(M2C_FIELD(arg0, s32 *, 0x11C)) != -1)) {
        return 1;
    }
    return 0;
}

s32 fn_801138E8(s8 *arg0) {
    return fn_801990A4(M2C_FIELD(arg0, s32 *, 0x11C));}

s32 fn_8011390C(s8 *arg0) {
    return fn_801990DC(M2C_FIELD(arg0, s32 *, 0x11C));}
