#include "m2c_prelude.h"

u32 fn_8000BCA4();
u32 fn_8000D354(s8 *);
s32 fn_800A87D4();
s32 fn_800C0658();
u8 fn_80105BC0();
M2C_UNK fn_8011D79C();
M2C_UNK fn_8011D908();
M2C_UNK fn_80146B00();
#if TARGET_PC /* prototype from the definition (C++ host TU) */
void fn_80147FA8(s32);
#else
M2C_UNK fn_80147FA8();
#endif
M2C_UNK fn_80148618();
#if TARGET_PC /* prototype from the definition (C++ host TU) */
void fn_80148980(void *, s16);
#else
M2C_UNK fn_80148980();
#endif
s8 * fn_801A46BC();
extern u8 lbl_8026ECB8[0x101];
extern u8 lbl_8032FF08[0xc0];
extern u8 lbl_80330EAC[0xcc4];

s32 fn_800BA9BC(void) {
    s32 temp_r30;
    u8 temp_r0;
    s8 *temp_r3;

    temp_r3 = fn_801A46BC(lbl_80330EAC);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r30 = fn_800A87D4(M2C_FIELD(temp_r3, s32 *, 0x188));
    if (fn_8000D354((s8 *)temp_r30) == 0U) {
        return 0;
    }
    if (fn_8000BCA4(lbl_8026ECB8 + 0xA50) != 0U) {
        fn_8011D79C(temp_r30);
    } else {
        fn_8011D908(temp_r30, fn_800C0658());
    }
    temp_r0 = M2C_FIELD(M2C_FIELD(temp_r3, s8 **, 0x190), u8 *, 8);
    if ((temp_r0 == 0) || (temp_r0 == 6)) {
        fn_80147FA8(1);
        fn_80148980(lbl_8032FF08 + 0x30, 0xFA);
        if (fn_80105BC0(temp_r3 + 0x1BC, 0) != 0) {
            fn_80148618(lbl_8026ECB8 + 0xA57, 1);
        } else {
            fn_80148618(lbl_8026ECB8 + 0xA61, 1);
        }
        fn_80146B00();
    }
    return 1;
}
