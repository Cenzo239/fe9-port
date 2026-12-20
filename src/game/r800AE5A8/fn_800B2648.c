#include "m2c_prelude.h"

typedef struct { s32 x0; s32 x4; u8 pad[8]; } E10;
typedef struct { u8 pad[0xf0]; E10 *tbl; } S;
extern S lbl_80317338;
u8 fn_8024B370(s32);
void fn_8024B420(s32);
void fn_8024B4B0(u8, s32, s32, s32);
void fn_800B2648(s32 i) {
    E10 *e = &lbl_80317338.tbl[i];
    if (fn_8024B370(e->x0)) {
        fn_8024B420(e->x0);
        fn_8024B4B0(e->x4, 0, e->x0, 0);
    }
}
