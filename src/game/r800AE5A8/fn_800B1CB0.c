#include "m2c_prelude.h"

typedef struct { u8 pad[0xf4]; u8 *tbl; } S;
extern S lbl_80317338;
void fn_8024B654(s32, s32, u8);
void fn_800B1CB0(s32 i, u8 v) {
    u32 h = *(s32 *)(lbl_80317338.tbl + i * 0x14 + 0xc);
    if (h != 0xFFFFFFFF) {
        if (v > 0x7f) v = 0x7f;
        fn_8024B654(h, 0x5d, v);
    }
}

void fn_800B1D0C(s32 i, u8 v) {
    u32 h = *(s32 *)(lbl_80317338.tbl + i * 0x14 + 0xc);
    if (h != 0xFFFFFFFF) {
        if (v > 0x7f) v = 0x7f;
        fn_8024B654(h, 0x5b, v);
    }
}
