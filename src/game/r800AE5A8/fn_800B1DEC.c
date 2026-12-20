#include "m2c_prelude.h"

typedef struct { u8 pad[0xa]; u16 xa; s32 xc; u8 pad2[4]; } E14;
typedef struct { u8 pad[0xf4]; E14 *tbl; } S;
extern S lbl_80317338;
void fn_8024B6B4(s32, s32, u16);
void fn_800B1DEC(s32 i, s32 d) {
    E14 *e = &lbl_80317338.tbl[i];
    if ((u32)e->xc != 0xFFFFFFFF) fn_8024B6B4(e->xc, 0x80, e->xa + d);
}
