#include "m2c_prelude.h"



void *fn_8005C82C(void *, s32);
u32 fn_8005C6A0(void *);
void fn_80063A14(void *);
void fn_8005C5A8(void *);
static inline void *Get_8005C82C(void *a) { return fn_8005C82C(a, 0); }
void *fn_800639B4(void *a) {
    void *r = Get_8005C82C(a);
    if (!(fn_8005C6A0(a) & 0x4000)) {
        fn_80063A14(r);
        fn_8005C5A8(a);
    }
    return r;
}
