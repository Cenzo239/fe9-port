#include "m2c_prelude.h"

extern s32 lbl_80367B68;
void fn_8001520C(void *, s32);
void *fn_8014C5A8(u8 *p, u8 i) { if (i == 0) return p + 0x94; if (i == 3) return p + 0x98; fn_8001520C(&lbl_80367B68, 1); return &lbl_80367B68; }
