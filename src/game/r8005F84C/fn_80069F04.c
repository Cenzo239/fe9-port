#include "m2c_prelude.h"

M2C_UNK fn_80069F2C();

void fn_80069F04(s32 arg0) {
#if TARGET_PC /* the node arrives as a 32-bit game address: hand fn_80069F2C a window pointer
   (otherwise every model draw below it fault-rebases its node reads, ~20k a second on the map) */
    void fe9_bm_ui_begin(void *), fe9_bm_ui_end(void *); /* battle models in the menus: size, weapon */
    fe9_bm_ui_begin(fe9_i2p((u32)arg0));
    fn_80069F2C(-1, fe9_i2p((u32)arg0));
    fe9_bm_ui_end(fe9_i2p((u32)arg0));
#else
    fn_80069F2C(-1, arg0);
#endif
}
