#include "m2c_prelude.h"

void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
void fn_80143490(void *o, s16 x, s16 y, s16 w, s16 h, s32 z) { fn_8008AB7C(x + (w >> 1), y + (h >> 1), w, 0x18, 0x19, 0x4c, z); }
