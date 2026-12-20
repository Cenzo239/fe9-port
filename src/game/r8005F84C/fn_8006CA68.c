#include "m2c_prelude.h"

M2C_UNK fn_8006C2A4();

#if TARGET_PC /* draw-list callbacks get the model node as a 32-bit game address: pass a window
   pointer on (otherwise every model draw fault-rebases its node reads, ~20k a second on the map) */
#define FE9_NODE(p) fe9_i2p((u32)(p))
#else
#define FE9_NODE(p) (p)
#endif

void fn_8006CA68(s32 p0) {
    fn_8006C2A4(FE9_NODE(p0), 2);
}

void fn_8006CA8C(s32 p0) {
    fn_8006C2A4(FE9_NODE(p0), 1);
}

void fn_8006CAB0(s32 p0) {
    fn_8006C2A4(FE9_NODE(p0), 0);
}
