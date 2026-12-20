#include "m2c_prelude.h"

extern u8 lbl_802999D0[];
u8 *fn_8000CAA0(void *, s32);
void fn_801403F0(void *);
u8 *fn_801D322C(s32 a) { u8 *p = fn_8000CAA0(lbl_802999D0, a); if (p) { fn_801403F0(p); *(s32 *)(p + 0x40) = 0; *(s32 *)(p + 0x48) = 0; *(s32 *)(p + 0x4c) = 0; *(s32 *)(p + 0x50) = 0; *(s32 *)(p + 0x4c) = 0; } return p; }
