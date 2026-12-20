#include "m2c_prelude.h"

extern u8 lbl_80286860[];

u32 fn_8000C0C0(void *);
void fn_8018DC58(void);
void fn_80072088(s32 a, u8 *b) {
    u32 v = *(u32 *)(b + 0x18);
    if (v == fn_8000C0C0(lbl_80286860)) fn_8018DC58();
}

void fn_800720C8(s32 a, u8 *b) {
    if ((*(s16 *)(b + 0x32) + *(s16 *)(b + 0x36)) / 2 > 0xe0)
        *(s16 *)(b + 0x32) = (0x1c0 - *(s16 *)(b + 0x36)) / 2;
}
