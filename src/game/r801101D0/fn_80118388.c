#include "m2c_prelude.h"

M2C_UNK fn_8000C188();
M2C_UNK fn_800A8400();
M2C_UNK fn_8013FEC0(s8 *);

void fn_80118388(s32 arg0) {
#if TARGET_PC /* round 40 made the register argument explicit; an integer for a pointer parameter is the window pointer (as host_tu's zarg pass did) */
    fn_8013FEC0((s8 *)fe9_parg(arg0).p);
#else
    fn_8013FEC0((s8 *)arg0);
#endif
    fn_800A8400();
    fn_8000C188(arg0);
}
