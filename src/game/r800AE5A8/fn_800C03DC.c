#include "m2c_prelude.h"

typedef struct { u8 pad[0x11]; u8 x11; s16 x12; } G;
extern G lbl_80330708;
u32 fn_800C03DC(u8 *p) {
    if (*(s16 *)(p + 0x18) >= 0 && *(s16 *)(p + 0x18) != lbl_80330708.x11) return 0;
    if (*(s16 *)(p + 0x14) == 0) return 1;
    if (*(s16 *)(p + 0x14) > lbl_80330708.x12) return 0;
    return *(s16 *)(p + 0x16) >= lbl_80330708.x12;
}
