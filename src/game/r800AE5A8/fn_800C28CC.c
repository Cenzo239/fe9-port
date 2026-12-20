#include "m2c_prelude.h"

M2C_UNK fn_80013880();
M2C_UNK fn_800138F4();
M2C_UNK fn_80013A90();
M2C_UNK fn_80013E24();
M2C_UNK fn_800AA1CC();
extern u8 lbl_80270000[0x1d];

void fn_800C28CC(void) {
    fn_80013880();
}

void fn_800C28EC(void) {
    fn_800AA1CC();
    fn_80013E24(lbl_80270000 + 0x26);
    fn_80013A90(lbl_80270000 + 0x37);
    fn_800138F4();
}
