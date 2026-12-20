#include "m2c_prelude.h"



typedef struct { u8 pad[0x300]; u8 bits[0x100]; } S;
u32 fn_800BDB9C(S *p, s32 n) { return (p->bits[n >> 3] & (1 << (n & 7))) != 0; }
