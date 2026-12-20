#include "m2c_prelude.h"

/* wip draft (m2c): fn_8013CED0. Not built; compiles with cflags_game but does not match (20/32). */

extern u8 lbl_802845E8[0x80];
extern u8 lbl_80291DA0[0xa8];
extern u8 lbl_802920E0[0x98];
extern f32 lbl_8036A6B8;

void fn_8013CED0(s8 *arg0, s32 arg1) {
    M2C_FIELD(arg0, M2C_UNK **, 4) = lbl_802845E8;
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 4) = lbl_802920E0;
    M2C_FIELD(arg0, s16 *, 8) = 0x80;
    M2C_FIELD(arg0, s16 *, 0xA) = 0x9C;
    M2C_FIELD(arg0, s16 *, 0xC) = 0x160;
    M2C_FIELD(arg0, s16 *, 0xE) = 0x88;
    M2C_FIELD(arg0, s16 *, 0x10) = 0;
    M2C_FIELD(arg0, s16 *, 0x12) = 0;
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_8036A6B8;
    M2C_FIELD(arg0, s16 *, 0x1C) = 0x20;
    M2C_FIELD(arg0, s16 *, 0x1E) = 4;
    M2C_FIELD(arg0, M2C_UNK **, 4) = lbl_80291DA0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 0x24) = 0;
}
