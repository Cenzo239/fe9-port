#include "m2c_prelude.h"
s32 fn_8003FCCC(s32);
M2C_UNK fn_80162054();
M2C_UNK fn_801620AC();
extern s32 lbl_80367110;

void fn_801D37CC(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = fn_8003FCCC(fn_801620AC());
    fn_80162054();
    lbl_80367110 &= 0xFFFFFFFC;
}

M2C_UNK fn_800C0BAC();
M2C_UNK fn_8013FE0C(void *);
extern s8 *lbl_80367240;

void fn_801D3810(s32 arg0) {
    s32 temp_r4;

#if TARGET_PC /* round 40 made the register argument explicit; an integer for a pointer parameter is the window pointer (as host_tu's zarg pass did) */
    fn_8013FE0C((void *)fe9_parg(arg0).p);
#else
    fn_8013FE0C((void *)arg0);
#endif
    temp_r4 = M2C_FIELD(lbl_80367240, s32 *, 4);
    if (temp_r4 & (M2C_FIELD(lbl_80367240, s32 *, 8) ^ temp_r4) & 0x1000) {
        fn_800C0BAC(arg0);
    }
}
