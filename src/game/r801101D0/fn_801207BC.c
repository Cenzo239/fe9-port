#include "m2c_prelude.h"

extern s32 lbl_80367110;
extern u16 lbl_80367A58;

void fn_801207BC(void) {
    lbl_80367A58 &= 0xFFFFFFFB;
    lbl_80367110 |= 2;
}
