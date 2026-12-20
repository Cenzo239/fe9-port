#include "m2c_prelude.h"

typedef struct { u8 pad[0x100d]; u8 g[0x1000]; u8 h[0x1000]; } Map_802CA518;
extern Map_802CA518 lbl_802CA518;
u8 fn_800BBD20(s8 x, s8 y) { return lbl_802CA518.g[x + y * 64]; }
