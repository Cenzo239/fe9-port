#include "m2c_prelude.h"

extern u8 lbl_8028D4F8[];
extern u8 lbl_80330708[];
extern char lbl_8026FC78[];
extern u32 lbl_80367110;
void *fn_8000D354(s8 *);
u8 *fn_8000CAA0(void *, s32);
void fn_800BDBC8(void *, const char *);
void fn_800C08AC(s32 a, s32 b) {
    void *r = fn_8000D354((s8 *)a);
    if (r != 0) {
        *(void **)(fn_8000CAA0(lbl_8028D4F8, b) + 0x30) = r;
        fn_800BDBC8(lbl_80330708 + 0xb4, lbl_8026FC78 + 0x11c);
        lbl_80367110 &= ~1;
    }
}
