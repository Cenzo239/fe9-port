#include "m2c_prelude.h"

M2C_UNK fn_800BDC68();
extern u8 lbl_8026FC78[0xce];
extern u8 lbl_80330708[0x578];
extern s32 lbl_80367110;
u16 fn_80089634();
M2C_UNK fn_80089650();
M2C_UNK fn_8000BF00();
u32 fn_8000C0C0();
M2C_UNK fn_8000CAF0();
extern u8 lbl_8028D5B8[0x28];
M2C_UNK fn_800C4588();

void fn_800C0BD8(void) {
    fn_800BDC68(lbl_80330708 + 0xB4, lbl_8026FC78 + 0x11C, lbl_80330708);
    lbl_80367110 |= 1;
}

void fn_800C0C1C(void) {
    if (fn_80089634() != 6) {
        fn_80089650(3, 0x85);
    }
}

void fn_800C0C54(void) {
    if (fn_8000C0C0(lbl_8028D5B8) != 0U) {
        fn_8000BF00(lbl_8028D5B8);
        return;
    }
    fn_8000CAF0(lbl_8028D5B8, 7);
}

void fn_800C0CA4(s8 *arg0) {
    fn_800C4588(M2C_FIELD(arg0, s32 *, 0x50));
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
}
