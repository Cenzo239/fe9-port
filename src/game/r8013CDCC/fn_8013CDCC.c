#include "m2c_prelude.h"

extern u8 lbl_802EF4C8[];
extern char lbl_80276908[];
void fn_801475FC(const char *, s32);
s32 fn_8013CDCC(void) {
    lbl_802EF4C8[8] = 0x80;
    fn_801475FC(lbl_80276908 + 0x73, 0x64);
    return 1;
}
