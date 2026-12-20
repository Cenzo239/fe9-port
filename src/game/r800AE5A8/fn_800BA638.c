#include "m2c_prelude.h"

typedef struct { u8 pad[0x18]; s32 x18; } G;
extern G lbl_80330708;
extern s32 lbl_802EF4C8[];
void fn_8014D268(G *, s32);
s32 fn_800C0658(void);
void fn_8009149C(s32, s32, s32);
s32 fn_800BA638(s32 a) {
    fn_8014D268(&lbl_80330708, a + lbl_80330708.x18);
    {
        s32 g = lbl_802EF4C8[0];
        fn_8009149C(a, fn_800C0658(), g);
    }
    return 0;
}
