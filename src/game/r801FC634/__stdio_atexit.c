#include "m2c_prelude.h"

extern u8 __close_all[0xa8];
extern M2C_UNK *__stdio_exit;

void __stdio_atexit(void) {
    __stdio_exit = __close_all;
}
