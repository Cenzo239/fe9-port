#include "m2c_prelude.h"

void fn_801CFDD4(u8 *o) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if ((s8)o[0x61 + i * 14] != 0) o[0x61 + i * 14] = 0x63;
    }
}
