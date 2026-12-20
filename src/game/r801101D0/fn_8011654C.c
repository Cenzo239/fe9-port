#include "m2c_prelude.h"

s32 fn_801992F0(void *);
s32 fn_8011654C(u8 *p) {
    void *q = *(void **)(p + 0x11c);
    if (q != 0) return fn_801992F0(q);
    return 0;
}

s32 fn_80199310(void *);
s32 fn_80116580(u8 *p) {
    void *q = *(void **)(p + 0x11c);
    if (q != 0) return fn_80199310(q);
    return -1;
}
