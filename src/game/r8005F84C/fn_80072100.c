#include "m2c_prelude.h"

extern u8 lbl_80286860[];
extern u8 lbl_80330708[];

u32 fn_8000C0C0(void *);
void fn_8018DBD8(void);
void fn_80072100(s32 a, u8 *b) {
    u32 v;
    lbl_80330708[0x51d] = 0xf;
    v = *(u32 *)(b + 0x18);
    if (v == fn_8000C0C0(lbl_80286860)) fn_8018DBD8();
}
