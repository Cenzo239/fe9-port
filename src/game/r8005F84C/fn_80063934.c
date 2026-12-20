#include "m2c_prelude.h"

M2C_UNK fn_8005C7E8(u32);
M2C_UNK fn_8005C5A8();
s32 fn_8005C6A0(char *);
s32 fn_8005C82C(char *, u16);
M2C_UNK fn_80063A14();

void fn_80063934(u32 arg0) {
    void fn_8005C7E8(u32);
    fn_8005C7E8(arg0);
}

s32 fn_80063954(s32 arg0, u16 arg1) {
    s32 temp_r31;

    temp_r31 = fn_8005C82C((char *)arg0, arg1);
    if (!(fn_8005C6A0((char *)arg0) & 0x4000)) {
        fn_80063A14(temp_r31);
        fn_8005C5A8(arg0);
    }
    return temp_r31;
}
