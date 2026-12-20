#include "m2c_prelude.h"

M2C_UNK PSMTX44Copy();
M2C_UNK PSMTXCopy();

void fn_80068124(s8 *arg0, s8 *arg1) {
    M2C_FIELD(arg1, u16 *, 0) = (u16) M2C_FIELD(arg0, u16 *, 0);
    M2C_FIELD(arg1, u8 *, 2) = (u8) M2C_FIELD(arg0, u8 *, 2);
    M2C_FIELD(arg1, u8 *, 3) = (u8) M2C_FIELD(arg0, u8 *, 3);
    M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg1, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0x10);
    M2C_FIELD(arg1, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 0x14);
    M2C_FIELD(arg1, f32 *, 0x18) = (f32) M2C_FIELD(arg0, f32 *, 0x18);
    M2C_FIELD(arg1, u16 *, 0x1C) = (u16) M2C_FIELD(arg0, u16 *, 0x1C);
    M2C_FIELD(arg1, u16 *, 0x1E) = (u16) M2C_FIELD(arg0, u16 *, 0x1E);
    M2C_FIELD(arg1, u16 *, 0x20) = (u16) M2C_FIELD(arg0, u16 *, 0x20);
    M2C_FIELD(arg1, u16 *, 0x22) = (u16) M2C_FIELD(arg0, u16 *, 0x22);
    PSMTX44Copy(arg0 + 0x24, arg1 + 0x24);
    PSMTX44Copy(arg0 + 0x64, arg1 + 0x64);
    PSMTXCopy(arg0 + 0xA4, arg1 + 0xA4);
    M2C_FIELD(arg1, f32 *, 0xD4) = (f32) M2C_FIELD(arg0, f32 *, 0xD4);
    M2C_FIELD(arg1, f32 *, 0xD8) = (f32) M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(arg1, f32 *, 0xDC) = (f32) M2C_FIELD(arg0, f32 *, 0xDC);
    M2C_FIELD(arg1, f32 *, 0xE0) = (f32) M2C_FIELD(arg0, f32 *, 0xE0);
    M2C_FIELD(arg1, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0xE4);
    M2C_FIELD(arg1, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0xE8);
    M2C_FIELD(arg1, f32 *, 0xEC) = (f32) M2C_FIELD(arg0, f32 *, 0xEC);
    M2C_FIELD(arg1, f32 *, 0xF0) = (f32) M2C_FIELD(arg0, f32 *, 0xF0);
    M2C_FIELD(arg1, f32 *, 0xF4) = (f32) M2C_FIELD(arg0, f32 *, 0xF4);
    M2C_FIELD(arg1, f32 *, 0xF8) = (f32) M2C_FIELD(arg0, f32 *, 0xF8);
    M2C_FIELD(arg1, f32 *, 0xFC) = (f32) M2C_FIELD(arg0, f32 *, 0xFC);
    M2C_FIELD(arg1, f32 *, 0x100) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg1, f32 *, 0x104) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg1, f32 *, 0x180) = (f32) M2C_FIELD(arg0, f32 *, 0x180);
    M2C_FIELD(arg1, f32 *, 0x184) = (f32) M2C_FIELD(arg0, f32 *, 0x184);
    M2C_FIELD(arg1, f32 *, 0x18C) = (f32) M2C_FIELD(arg0, f32 *, 0x18C);
    M2C_FIELD(arg1, f32 *, 0x188) = (f32) M2C_FIELD(arg0, f32 *, 0x188);
}
