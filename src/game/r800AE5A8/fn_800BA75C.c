#include "m2c_prelude.h"

typedef struct { u8 pad[0x100d]; u8 g[0x1000]; } MapGrid_100D;
extern MapGrid_100D lbl_802CA518;
s32 fn_800BA75C(s8 x, s8 y, s32 v) { lbl_802CA518.g[x + y * 64] = v; return 0; }
