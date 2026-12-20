#include "m2c_prelude.h"

void fn_800B1E44(s32);
void fn_80149D1C(s8 *p, s32 a) { if (p[4] >= 0) fn_800B1E44(p[4]); }

s32 fn_800B1B24(s32);
s32 fn_80149D4C(s8 *p) { if (p[4] < 0) return 0; return fn_800B1B24(p[4]); }
