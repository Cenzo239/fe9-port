#include "m2c_prelude.h"

void fn_801CFCB4(u8 *o) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if ((s8)o[0xec + i * 8] != 0) o[0xec + i * 8] = 3;
    }
}
