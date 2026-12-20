#include "m2c_prelude.h"
extern const f32 lbl_8036A7A0;

typedef struct { u8 pad[0x16]; u8 x16; u8 pad2[0x11]; u8 x28, x29; u8 pad3[2]; s16 x2c, x2e; } S;
void fn_8014876C(S *s, u8 a, s16 ms) { s16 n = (s32)(ms / lbl_8036A7A0); if (n <= 0) n = 1; s->x28 = s->x16; s->x29 = a; s->x2e = n; s->x2c = 0; }
