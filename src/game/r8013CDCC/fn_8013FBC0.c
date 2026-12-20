#include "m2c_prelude.h"



s32 fn_8013FBC0(s32 arg0) {
    return arg0 + 0x12;
}

#if TARGET_PC /* callers use the result: r3 = arg0 passes through on the console */
s32 *fn_8013FBC8(s32 *arg0, s32 *arg1) {
    *arg0 = *arg1;
    return arg0;
}
#else
void fn_8013FBC8(s32 *arg0, s32 *arg1) {
    *arg0 = *arg1;
}
#endif

s32 fn_8013FBD4(s32 arg0) {
    return arg0 + 0xA;
}
