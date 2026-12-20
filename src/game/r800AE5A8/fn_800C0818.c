#include "m2c_prelude.h"

extern u8 lbl_8028D4F8[];
extern u8 lbl_80330708[];
extern char lbl_8026FC78[];
extern u32 lbl_80367110;
void *fn_8000C0C0(void *);
void fn_800BDBC8(void *, char *);
void fn_80089650(s32, s32);
void fn_8008A290(s32, s32);
void fn_8000C60C(void *);
void fn_800C0818(u8 flag) {
    void *p = fn_8000C0C0(lbl_8028D4F8);
    if (p) {
        if (flag) {
            fn_800BDBC8(lbl_80330708 + 0xb4, lbl_8026FC78 + 0x11c);
            lbl_80367110 &= ~1;
            fn_80089650(0, 0);
            fn_8008A290(0, 0);
        }
        fn_8000C60C(p);
    }
}
