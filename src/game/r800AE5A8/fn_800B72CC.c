#include "m2c_prelude.h"

extern char lbl_8026ECB8[];
extern u8 lbl_80330EAC[], lbl_802CA518[], lbl_80330708[], lbl_8032BB58[], lbl_803200AC[], lbl_803206EC[];
extern void *lbl_80367840;
void *MemAlloc(u32, const char *, s32);
void fn_801E38E0(void *, void *);
void fn_800162B8(void);
void fn_801A7CDC(void *);
void fn_80016DE0(void);
void fn_8002297C(void *);
void fn_800BDED8(void *);
void fn_8010FF90(void *);
void fn_800C341C(void *);
void fn_800C32A4(void *);
s32 fn_800B72CC(void) {
    u8 buf[0x74];
    lbl_80367840 = MemAlloc(0xa000, lbl_8026ECB8 + 0x996, 0);
    fn_801E38E0(buf, lbl_80367840);
    fn_800162B8();
    fn_801A7CDC(lbl_80330EAC);
    fn_80016DE0();
    fn_8002297C(lbl_802CA518);
    fn_800BDED8(lbl_80330708 + 0xb4);
    fn_8010FF90(lbl_8032BB58);
    fn_800C341C(lbl_803200AC);
    fn_800C32A4(lbl_803206EC);
    fn_8002297C(lbl_802CA518);
    return 1;
}
