#include "m2c_prelude.h"

typedef struct { u8 x0, x1; u8 x2[14]; } E;
typedef struct { u8 pad[0x64]; u8 *x64; u8 pad2[0x48]; s32 xb0; u8 pad3[0x14]; E *xc8; u8 pad4[0x24]; u8 xf0; u8 pad5[7]; s32 xf8; } S;
void fn_8011CC04(S *s) { s32 n, m; s->xf0 = 1; n = s->xb0; m = s->xf8; if (n > m) n = m; s->x64 = s->xc8[n].x2; }
