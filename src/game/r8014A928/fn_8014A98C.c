#include "m2c_prelude.h"

extern void **lbl_80367B00;
extern s32 lbl_80367B04;
extern s8 lbl_80367B0D;
u8 *fn_8000D2BC(void *);
s8 fn_80146BE4(void *);
void fn_801475FC(void *, s32);
s32 fn_8014A98C(void *a, void *b, u8 *c) {
    s32 i = c[0x3a] + lbl_80367B0D * 0x18;
    void *o;
    if (i >= lbl_80367B04) return 0;
    o = lbl_80367B00[i];
    if (!(fn_8000D2BC(o)[5] & 4) || fn_80146BE4(o) < 0) {
        fn_801475FC(o, 100);
    }
    return 0;
}
