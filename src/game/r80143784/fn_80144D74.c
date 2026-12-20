#include "m2c_prelude.h"



s32 fn_80144D74(s32 arg0) {
    return arg0 + 4;
}

s32 *fn_80144D7C(void *p) {
    /* returns its argument unchanged (the body is a bare blr; callers use the result) */
    return (s32 *)p;
}

void fn_80144D80(void) {

}
