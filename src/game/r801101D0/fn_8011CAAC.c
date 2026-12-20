#include "m2c_prelude.h"

M2C_UNK fn_800C9BC4();
M2C_UNK fn_800CA18C();

#if TARGET_PC
/* push_back on the String vector (+0xAC) and the s32 vector (+0xB8): the insert position and
   the String are full-width pointers (s32 positions compared against the window pointers in
   fn_800CA18C ran the copy loops past the end: a ~2 GB allocation) */
void fn_8011CAAC(s8 *arg0, void *arg1, s32 arg2) {
    void fn_800CA18C(void *, void *, u32, void *);
    void fn_800C9BC4(void *, void *, s32, s32 *);
    s32 sp8;

    sp8 = arg2;
    fn_800CA18C(arg0 + 0xAC, (u8 *)fe9_p32(M2C_FIELD(arg0, u32 *, 0xB4)) + (M2C_FIELD(arg0, s32 *, 0xB0) * 0xC), 1, arg1);
    fn_800C9BC4(arg0 + 0xB8, (u8 *)fe9_p32(M2C_FIELD(arg0, u32 *, 0xC0)) + (M2C_FIELD(arg0, s32 *, 0xBC) * 4), 1, &sp8);
}
#else
void fn_8011CAAC(s8 *arg0, s32 arg1, s32 arg2) {
    s32 sp8;

    sp8 = arg2;
    fn_800CA18C(arg0 + 0xAC, M2C_FIELD(arg0, s32 *, 0xB4) + (M2C_FIELD(arg0, s32 *, 0xB0) * 0xC), 1, arg1);
    fn_800C9BC4(arg0 + 0xB8, M2C_FIELD(arg0, s32 *, 0xC0) + (M2C_FIELD(arg0, s32 *, 0xBC) * 4), 1, &sp8);
}
#endif

void fn_8011CB18(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0xF0) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = (s32) M2C_FIELD(arg0, s32 *, 0xC8);
}

void fn_8011CB2C(s8 *arg0) {
    M2C_UNK (*temp_r12)();

    M2C_FIELD(arg0, s8 *, 0xF0) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = (s32) M2C_FIELD(arg0, s32 *, 0xC8);
    temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(), 0xFC);
    if (temp_r12 != NULL) {
        temp_r12();
    }
}
