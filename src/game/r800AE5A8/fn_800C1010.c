#include "m2c_prelude.h"

u32 fn_8000C0C0();
extern u8 lbl_8028D560[0x28];
extern u8 lbl_8028D588[0x30];
M2C_UNK fn_8000CA64();
u8 fn_80040824();
M2C_UNK fn_80016180();

s32 fn_800C1010(void) {
    if (fn_8000C0C0(lbl_8028D560) != 0U) {
        return 1;
    }
    return fn_8000C0C0(lbl_8028D588) != 0U;
}

void fn_800C1060(s32 arg0) {
    if (fn_80040824() != 0) {
        fn_8000CA64(lbl_8028D560, arg0);
        fn_8000CA64(lbl_8028D588, arg0);
    }
}

void fn_800C10B4(void) {
    fn_80016180();
}
