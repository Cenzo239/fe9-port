#include "m2c_prelude.h"

typedef struct { s32 x0; u8 pad[0xc]; } E10;
typedef struct { u8 pad[0xf0]; E10 *tbl; } S;
extern S lbl_80317338;
u8 fn_8024B370(s32);
u32 fn_800B2494(s32 i) { return fn_8024B370(lbl_80317338.tbl[i].x0) != 0; }
