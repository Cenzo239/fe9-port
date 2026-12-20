#include "m2c_prelude.h"

M2C_UNK fn_8000C070();
M2C_UNK fn_8013FEC0(s8 *);

void fn_80117F1C(s8 *arg0) {
    fn_8013FEC0((s8 *)arg0);
    fn_8000C070(arg0, M2C_FIELD(arg0, u8 *, 0x48));
}
