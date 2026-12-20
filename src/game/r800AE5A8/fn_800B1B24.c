#include "m2c_prelude.h"

typedef struct { u16 x0; u8 pad[0xa]; s32 xc; u8 pad2[4]; } E14;
typedef struct { u8 pad[0xf4]; E14 *tbl; } S;
extern S lbl_80317338;
s32 fn_8024B7DC(s32);
u32 fn_800B1B24(s32 i) {
    E14 *e = &lbl_80317338.tbl[i];
    if (e->x0 == 0) return 0;
    return fn_8024B7DC(e->xc) != -1;
}
