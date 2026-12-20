#include "m2c_prelude.h"

M2C_UNK fn_800138F4();
M2C_UNK fn_80013A90();
M2C_UNK fn_800C08AC();
M2C_UNK fn_8014C7C0();
extern u8 lbl_80274508[0x101];
extern u8 lbl_80330708[0x578];

void fn_80117D20(s32 arg0) {
    fn_8014C7C0(lbl_80330708, 0);
    fn_80013A90(lbl_80274508 + 0x138);
    fn_800138F4();
    fn_800C08AC(lbl_80274508 + 0x150, arg0);
}
