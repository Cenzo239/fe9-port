#include "m2c_prelude.h"

M2C_UNK OSYieldThread();
M2C_UNK fn_800B4C20();

void fn_800B50E4(void) {
loop_1:
    fn_800B4C20();
    OSYieldThread();
    goto loop_1;
}
