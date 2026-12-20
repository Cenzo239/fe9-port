#include "m2c_prelude.h"

void fn_801CFD40(u8 *p, s32 i) { i = i * 8 + 0xec; if ((s8)p[i] != 0) p[i] = 3; }

void fn_801CFD60(u8 *p, s32 i, s16 a, s16 b, u8 c) { u8 *q = p + i * 8 + 0xec; q[0] = 1; *(s16 *)(q + 2) = a; *(s16 *)(q + 4) = b; q[6] = c; q[7] = 0; }

void fn_801CFD8C(u8 *p, s32 i, u8 f) { s32 o = i * 0xe + 0x60; if (f) p[o] |= 2; else p[o] &= ~2; }

void fn_801CFDBC(u8 *p, s32 i) { i = i * 0xe + 0x60; p[i] |= 1; }
