#include "m2c_prelude.h"

void fn_80140E58(s32, s32, s32, s32);
void fn_80140210(s32 a, s32 b, s32 c) { fn_80140E58(a, b, c, 1); }

void fn_80140234(s32 a, s32 b, s32 c) { fn_80140E58(a, b, c, 0); }

void fn_801414F8(s32, s32, s32, s32, s32);
void fn_80140258(s32 a, s32 b, s32 c, s32 d) { fn_801414F8(a, b, c, d, 2); }

void fn_8014027C(s32 a, s32 b, s32 c, s32 d) { fn_801414F8(a, b, c, d, 1); }

void fn_801402A0(s32 a, s32 b, s32 c, s32 d) { fn_801414F8(a, b, c, d, 0); }
