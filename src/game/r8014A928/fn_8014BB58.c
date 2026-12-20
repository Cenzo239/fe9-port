#include "m2c_prelude.h"
#include "game/protos.h"

M2C_UNK fn_80007124();
M2C_UNK fn_80007668();
M2C_UNK fn_80007858();

void fn_8014BB58(s32 arg0, s32 arg1, s32 *arg2, s32 arg3) {
    s32 sp8;

    fn_8000A258();
    fn_8000A174(0, 0x23);
    fn_8000A248();
    fn_80007898(0xA);
    fn_80007858((f32) arg0, (f32) arg1);
    sp8 = *arg2;
    fn_80007668(&sp8);
    fn_80007124(arg3);
    fn_80007884();
}
