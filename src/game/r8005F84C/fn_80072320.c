#include "m2c_prelude.h"



s32 fn_80072320(void) {
    return 0x54;
}

s16 fn_80072328(s8 *arg0) {
    s16 *var_r3;

    if ((s16) M2C_FIELD(arg0, s16 *, 0x12) < (s16) M2C_FIELD(arg0, s16 *, 0x10)) {
        var_r3 = arg0 + 0x12;
    } else {
        var_r3 = arg0 + 0x10;
    }
    return *var_r3;
}

s32 fn_8007234C(void) {
    return 0x54;
}

s32 fn_80072354(void) {
    return 0x50;
}

s32 fn_8007235C(void) {
    return 0x42;
}

s32 fn_80072364(void) {
    return 0x12C;
}

s32 fn_8007236C(void) {
    return 0x1C;
}

s32 fn_80072374(void) {
    return 0x14;
}

s32 fn_8007237C(void) {
    return 0x1E;
}

s32 fn_80072384(void) {
    return 0x28;
}

s32 fn_8007238C(void) {
    return 0xB4;
}

s32 fn_80072394(void) {
    return 0;
}

s32 fn_8007239C(void) {
    return 0x90;
}
