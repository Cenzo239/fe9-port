#include "m2c_prelude.h"

extern s32 lbl_80331FB8[];
extern u8 lbl_80299CC4[];
extern s32 lbl_803682E0;
u8 *fn_8000CAA0(void *, s32);
#if TARGET_PC /* a checkpoint chosen on the title screen: no file menu (port/dol-extra/restart.cpp) */
s32 fe9_restart_title_done(void);
void fn_80006220(s32 arg0);
#endif
void fn_801D3B7C(s32 a) { u8 *p;
#if TARGET_PC
    if (fe9_restart_title_done()) { lbl_80331FB8[0] = -1; lbl_80331FB8[1] = -1; fn_80006220(0x1D); return; }
#endif
    lbl_80331FB8[0] = -1; lbl_80331FB8[1] = -1; *(u8 *)((u8 *)lbl_80331FB8 + 0x44) = 1; p = fn_8000CAA0(lbl_80299CC4, a); *(s32 *)(p + 0x34) = 0; lbl_803682E0 = 0; }
