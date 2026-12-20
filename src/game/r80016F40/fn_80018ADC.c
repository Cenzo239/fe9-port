#include "m2c_prelude.h"

extern s32 lbl_803671C4;
extern u8 lbl_803671C0;
extern u8 lbl_80366DB0;

s32 fn_80018ADC(void) {
    return lbl_803671C4;
}

void fn_80018AE4(void) {
    lbl_803671C0 -= 1;
}

void fn_80018AF4(void) {
    lbl_803671C0 += 1;
}

void fn_80018B04(void) {
    lbl_803671C0 = lbl_80366DB0;
    lbl_80366DB0 = 0xFF;
}

void fn_80018B18(void) {
    lbl_80366DB0 = lbl_803671C0;
}
