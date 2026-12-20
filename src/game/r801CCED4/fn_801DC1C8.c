#include "m2c_prelude.h"

void fn_801DC1C8(u8 *p) {
    u8 *q = *(u8 **)(p + 0x30);
    *(s16 *)(q + 0x332) = 200;
    *(s16 *)(q + *(s32 *)(p + 0x40) * 0x14 + 0x51a) &= ~1;
}
