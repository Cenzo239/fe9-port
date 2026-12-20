#include "m2c_prelude.h"



void OSReport(const char *, ...);
s32 fn_800B6CD8(u32 p) {
    if (p < 0x80000000 || p >= 0x81800000) return 0;
    OSReport((const char *)p);
    return 1;
}
