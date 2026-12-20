#include "m2c_prelude.h"

extern void *lbl_80320030[3];
extern s32 lbl_8036785C;
void fn_800062EC(void *, void *, u32);
void DCFlushRange(void *, u32);
void fn_800C1BDC(void);
void fn_800C14D0(u8 *p) {
    void *dst;
    s32 i;
    *(s32 *)(p + 0x60) = 0;
    for (i = 1; i < 3; i++) {
        dst = lbl_80320030[(lbl_8036785C + i) % 3];
        fn_800062EC(dst, lbl_80320030[lbl_8036785C], 0x2000);
        DCFlushRange(dst, 0x2000);
    }
    fn_800C1BDC();
    lbl_8036785C++;
    lbl_8036785C %= 3;
}
