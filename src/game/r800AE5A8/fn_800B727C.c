#include "m2c_prelude.h"

extern u8 lbl_80330708[];
extern void *lbl_80367840;

void fn_800BDED8(void *);
void fn_800162B8(void);
void fn_801E3654(void *, void *);
void fn_800C4588(void *);
s32 fn_800B727C(void) {
    u8 buf[0x78];
    fn_800BDED8(lbl_80330708 + 0xb4);
    fn_800162B8();
    fn_801E3654(buf, lbl_80367840);
    fn_800C4588(lbl_80367840);
    lbl_80367840 = 0;
    return 1;
}
