#include "m2c_prelude.h"

u16 fn_800AF704(s32);
s32 fn_80149974(s8 *p) { return (fn_800AF704(p[4]) >> 1) & 1; }
