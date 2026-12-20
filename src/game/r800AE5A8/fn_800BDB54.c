#include "m2c_prelude.h"



void fn_800BDB54(u8 *p, s32 n) { p[0x300 + (n >> 3)] &= ~(1 << (n & 7)); }
