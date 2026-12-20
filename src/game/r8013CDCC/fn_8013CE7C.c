#include "m2c_prelude.h"

extern u8 lbl_80276908[0xf0];
extern u8 lbl_8028459C[0x4c];
extern u8 lbl_80291BEC[0x64];
extern u8 lbl_80291EAC[0x64];
extern u8 lbl_80292090[0x50];

void fn_8013CE7C(s8 *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = lbl_8028459C;
    M2C_FIELD(arg0, M2C_UNK **, 0) = lbl_80292090;
    M2C_FIELD(arg0, M2C_UNK **, 0) = lbl_80291BEC;
    M2C_FIELD(arg0, s8 **, 4) = (s8 *) (lbl_80276908 + 0x46);
    M2C_FIELD(arg0, s8 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = lbl_80291EAC;
}
