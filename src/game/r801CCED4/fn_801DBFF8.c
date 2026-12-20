#include "m2c_prelude.h"

extern u8 lbl_803682F0;
u8 *fn_801E2324(void *, s32);
static inline u8 *A(u8 *p) { if (p != 0 && p[0x60] == 2) return p; return 0; }
s32 fn_801DBFF8(void) { s32 i; s32 n; n = 0; for (i = 0; i < 5; i++) { if (A(fn_801E2324(&lbl_803682F0, i)) != 0) n++; } return n; }
