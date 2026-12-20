#include "m2c_prelude.h"

void *fn_800AF704(s32);
s8 fn_80149734(void) { s32 i; for (i = 0; i < 3; i++) { if (fn_800AF704(i) == 0) return i; } return -1; }
