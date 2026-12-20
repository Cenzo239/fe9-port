#include "m2c_prelude.h"

typedef struct { s32 x0; u8 pad[0xc]; } E10;
typedef struct { u8 pad[0xf0]; E10 *tbl; u8 pad2[0x2e]; u16 x122; } S;
extern S lbl_80317338;
u8 fn_8024B370(s32);
void fn_8024B4B0(s32, u16, s32, s32);
void fn_800B2584(s32 i) {
    E10 *t = lbl_80317338.tbl;
    if (fn_8024B370(t[i].x0)) fn_8024B4B0(0, lbl_80317338.x122, t[i].x0, 2);
}
