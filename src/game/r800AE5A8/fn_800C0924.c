#include "m2c_prelude.h"

M2C_UNK fn_80089650();
M2C_UNK fn_8008A290();
M2C_UNK fn_800BDBC8();
extern u8 lbl_8026FC78[0xce];
extern u8 lbl_80330708[0x578];
extern s32 lbl_80367110;
M2C_UNK fn_80018AE4();
u16 fn_80089634();
M2C_UNK fn_8000C188();
M2C_UNK fn_80013880();
s32 fn_800142B8();
M2C_UNK fn_80013778();
M2C_UNK fn_80018AF4();
M2C_UNK fn_8000CAA0();
u8 fn_80089640();
extern u8 lbl_8028D4D0[0x28];
extern s8 *lbl_80367240;
M2C_UNK fn_8000BF00();
u32 fn_8000C0C0();
u8 fn_800BDD08();

void fn_800C0924(void) {
    fn_800BDBC8(lbl_80330708 + 0xB4, lbl_8026FC78 + 0x11C, lbl_80330708);
    lbl_80367110 &= 0xFFFFFFFE;
    fn_80089650(0, 0);
    fn_8008A290(0, 0);
}

void fn_800C0980(void) {
    fn_80018AE4();
}

void fn_800C09A0(void) {
    if (fn_80089634() == 6) {
        fn_80089650(2, 0x85);
        fn_8008A290(0, 0);
    }
}

void fn_800C09E4(s32 arg0) {
    fn_80013880();
    if (fn_800142B8() != 6) {
        fn_8000C188(arg0);
    }
}

void fn_800C0A24(s8 *arg0) {
    fn_80013778(0, M2C_FIELD(arg0, s32 *, 0x30));
    fn_80018AF4();
    lbl_80367110 &= 0xFFFFFFFB;
}

void fn_800C0A60(s32 arg0) {
    s32 temp_r4;

    if (!(lbl_80367110 & 0x84)) {
        temp_r4 = M2C_FIELD(lbl_80367240, s32 *, 4);
        if ((temp_r4 & (M2C_FIELD(lbl_80367240, s32 *, 8) ^ temp_r4) & 0x1000) && (fn_80089640() == 0)) {
            fn_8000CAA0(lbl_8028D4D0, arg0);
        }
    }
}

s32 fn_800C0ACC(void) {
    lbl_80367110 &= 0xFFFFFFFB;
    return 1;
}

s32 fn_800C0AE0(void) {
    lbl_80367110 |= 4;
    return 1;
}

s32 fn_800C0AF4(void) {
    if (!(lbl_80367110 & 1) && (fn_800BDD08(lbl_80330708 + 0xB4, lbl_8026FC78 + 0x11C, lbl_80330708) == 0) && (fn_8000C0C0(lbl_8028D4D0) == 0U)) {
        return 0;
    }
    fn_8000BF00(lbl_8028D4D0);
    fn_800BDBC8(lbl_80330708 + 0xB4, lbl_8026FC78 + 0x11C, lbl_80330708);
    lbl_80367110 &= 0xFFFFFFFE;
    fn_80089650(0, 0);
    fn_8008A290(0, 0);
    return 1;
}
