#include "m2c_prelude.h"

extern s8 lbl_80366DE8;
u8 *fn_8000E0E4(u8 *);

s32 fn_80072150(void) {
    lbl_80366DE8 = 0;
    return 5;
}

s32 fn_80072160(void) {
    lbl_80366DE8 = 1;
    return 5;
}

void fn_80072170(s8 *arg0) {
    fn_8000E0E4((u8 *)M2C_FIELD(arg0, s32 *, 4));
}

s32 fn_80072194(void) {
    return 0xA0;
}

s32 fn_8007219C(void) {
    return 0x100;
}

s32 fn_800721A4(void) {
    return 0x20;
}

s32 fn_800721AC(void) {
    return 0x88;
}

void fn_800721B4(s8 *arg0) {
    fn_8000E0E4((u8 *)M2C_FIELD(arg0, s32 *, 0xC));
}

s32 fn_800721D8(void) {
    return 0x160;
}

s32 fn_800721E0(void) {
    return 0x48;
}

s16 fn_800721E8(s8 *arg0) {
    return M2C_FIELD(arg0, s16 *, 0x10);
}
