#include "m2c_prelude.h"

M2C_UNK fn_80025680();
s32 fn_800B864C(const char *);
extern s32 lbl_80367240;
M2C_UNK fn_80025690();

s32 fn_800B85EC(const char *name) {
    fn_80025680(lbl_80367240, fn_800B864C(name));
    return 0;
}

s32 fn_800B861C(const char *name) {
    fn_80025690(lbl_80367240, fn_800B864C(name));
    return 0;
}
