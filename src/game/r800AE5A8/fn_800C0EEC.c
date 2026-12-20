#include "m2c_prelude.h"

s32 GXGetTexBufferSize();
M2C_UNK GXInitTexObj();
M2C_UNK GXInitTexObjLOD();
s32 fn_800C45B8();
extern u8 lbl_8026FDC0[0x1d];
extern f32 lbl_80369D28;

void fn_800C0EEC(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x50) = fn_800C45B8(-GXGetTexBufferSize(0x260, 0x1E0, 4, 0, 0), lbl_8026FDC0 + 0x53, 0);
    GXInitTexObj(arg0 + 0x30, M2C_FIELD(arg0, s32 *, 0x50), 0x260, 0x1E0, 4, 0, 0, 0);
    GXInitTexObjLOD(arg0 + 0x30, 1, 1, 0, 0, 0, lbl_80369D28, lbl_80369D28, lbl_80369D28);
}
