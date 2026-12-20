#include "m2c_prelude.h"

typedef struct { u16 x0; u8 pad[2]; u16 x4; u8 pad2[6]; s32 xc; u8 pad3[4]; } E14;
typedef struct { u8 pad[0xf4]; E14 *tbl; u8 pad2[0x34]; u16 x12c; } S;
extern S lbl_80317338;
void fn_8024B654(s32, s32, s32);
void fn_800B1D68(s32 i, s32 v) {
    E14 *e = &lbl_80317338.tbl[i];
    s32 h = e->xc;
    if ((u32)h != 0xFFFFFFFF) {
        e->x4 = (u8)v;
        fn_8024B654(h, 7, v);
        if (lbl_80317338.x12c) fn_8024B654(h, 7, 0);
    }
}
