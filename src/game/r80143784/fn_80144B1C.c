#include "m2c_prelude.h"



void fn_80144B1C(s8 **arg0, s8 *arg1) {
    M2C_FIELD(*arg0, s8 ***, 4) = (s8 **) M2C_FIELD(arg1, s8 ***, 4);
    *M2C_FIELD(arg1, s8 ***, 4) = *arg0;
}
