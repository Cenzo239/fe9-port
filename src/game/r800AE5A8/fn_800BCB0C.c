#include "m2c_prelude.h"

extern s16 lbl_80330708[];

s16 fn_800BCB0C(s32 i, s16 v) { lbl_80330708[i] = v; return v; }

s16 fn_800BCB24(s32 i) { return lbl_80330708[i]; }
