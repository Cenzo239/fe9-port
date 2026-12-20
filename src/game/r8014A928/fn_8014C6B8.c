#include "m2c_prelude.h"

M2C_UNK fn_80040844();
M2C_UNK fn_80040854(void *);
u8 fn_80040824();
M2C_UNK fn_800AA134();
M2C_UNK fn_8000CA64();
extern u8 lbl_80293760[0x20];
M2C_UNK fn_80018EC0();
M2C_UNK fn_80042558(void *);

s32 fn_8014C6B8(void) {

#if TARGET_PC /* round 40 made the register argument explicit; an integer for a pointer parameter is the window pointer (as host_tu's zarg pass did) */
    fn_80040854((void *)fe9_parg(fn_80040844()).p);
#else
    fn_80040854((void *)fn_80040844());
#endif
    return 1;
}

s32 fn_8014C6E0(void) {
    if (fn_80040824() == 0) {
        return 0;
    }
    fn_800AA134();
    return 1;
}

void fn_8014C718(s32 p0, u32 arg1) {
    if (fn_80040824(p0) != 0) {
        if (arg1 == 0U) {
            fn_800AA134();

#if TARGET_PC /* round 40 made the register argument explicit; an integer for a pointer parameter is the window pointer (as host_tu's zarg pass did) */
            fn_80040854((void *)fe9_parg(fn_80040844()).p);
#else
            fn_80040854((void *)fn_80040844());
#endif
            return;
        }
        fn_8000CA64(lbl_80293760, arg1);
    }
}

void fn_8014C774(void) {

#if TARGET_PC /* round 40 made the register argument explicit; an integer for a pointer parameter is the window pointer (as host_tu's zarg pass did) */
    fn_80040854((void *)fe9_parg(fn_80040844()).p);
#else
    fn_80040854((void *)fn_80040844());
#endif
}

void fn_8014C798(void) {
    fn_80018EC0();

#if TARGET_PC /* round 40 made the register argument explicit; an integer for a pointer parameter is the window pointer (as host_tu's zarg pass did) */
    fn_80042558((void *)fe9_parg(fn_80040844()).p);
#else
    fn_80042558((void *)fn_80040844());
#endif
}
