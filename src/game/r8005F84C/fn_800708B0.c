#include "m2c_prelude.h"

extern u8 lbl_80286860[];
extern s8 lbl_80366DE9;

u32 fn_8000C0C0(void *);
void fn_8018DC58(void);
void fn_800708B0(s32 a, u8 *b) {
    u32 v = *(u32 *)(b + 0x18);
    if (v == fn_8000C0C0(lbl_80286860)) fn_8018DC58();
    lbl_80366DE9 = -1;
}
