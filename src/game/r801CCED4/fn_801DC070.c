#include "m2c_prelude.h"

extern u8 lbl_803682F0;
u8 *fn_801E2324(void *, s32);
static inline u8 *A(u8 *p) { if (p != 0) { if (p[0x60] == 2) return p; } return 0; } static inline u8 *B(u8 *p) { if (p != 0) { if (p[0x64] != 0x20) p = 0; } return p; }
u8 *fn_801DC070(s32 a) { u8 *p = A(fn_801E2324(&lbl_803682F0, a)); return B(p); }
