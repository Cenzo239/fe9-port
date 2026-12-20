#include "m2c_prelude.h"

typedef struct { u8 pad[0xc]; u8 flags; u8 pad2[0xf]; f32 x, y, z; u8 pad3[8]; } E30;
extern E30 lbl_8032FFC8[];
s8 fn_80147B9C(s32, u8, s32);
s8 fn_80147B24(s32 a, u8 param, s32 duration, f32 x, f32 y, f32 z) { s8 i = fn_80147B9C(a, param, duration); if (i >= 0) { E30 *e = &lbl_8032FFC8[i]; e->x = x; e->y = y; e->z = z; e->flags |= 2; } return i; }
