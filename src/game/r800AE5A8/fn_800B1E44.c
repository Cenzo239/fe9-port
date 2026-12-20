#include "m2c_prelude.h"

typedef struct { u16 x0; u8 pad[0xa]; s32 xc; u8 pad2[4]; } E14;
typedef struct { u8 pad[0xf4]; E14 *tbl; } S;
extern S lbl_80317338;
void fn_8024B714(s32);
void fn_800B1E44(s32 i) {
    E14 *e = &lbl_80317338.tbl[i];
    if (e->x0 != 0) {
        fn_8024B714(e->xc);
        e->x0 = 0;
    }
}
