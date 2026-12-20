#include "m2c_prelude.h"

extern u8 lbl_80367300;
extern s32 lbl_80285E88[];

s32 fn_80069E7C(void) {
    if (lbl_80367300 == 0) return 0;
    return lbl_80285E88[lbl_80367300 - 1];
}
