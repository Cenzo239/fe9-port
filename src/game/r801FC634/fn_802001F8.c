#include "m2c_prelude.h"

#pragma use_lmw_stmw on
extern u32 lbl_803392E8[8];
extern s32 lbl_80339308[8];
void fn_8006EDA0(void *);
void fn_802001F8(u32 a, s32 b) { u32 end; s32 i; end = a + b; for (i = 0; i < 8; i++) { if (lbl_803392E8[i] >= a && end > lbl_803392E8[i]) { fn_8006EDA0(&lbl_803392E8[i]); lbl_80339308[i] = 0; } } }
#pragma use_lmw_stmw reset
