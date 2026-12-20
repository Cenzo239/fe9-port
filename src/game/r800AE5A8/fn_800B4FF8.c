#include "m2c_prelude.h"

typedef struct { u8 pad[0x92]; u16 x92; u8 pad2[4]; } E98;
extern E98 *lbl_80367820;
u32 fn_800B4FF8(u8 *a, u8 *b) {
    u8 x = lbl_80367820[*a].x92;
    u8 y = lbl_80367820[*b].x92;
    if (x > y) return 1;
    return -(x < y);
}
