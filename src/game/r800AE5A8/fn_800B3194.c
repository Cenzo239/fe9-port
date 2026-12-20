#include "m2c_prelude.h"

typedef struct { u8 pad[0xc4]; u32 xc4; u8 pad2[0x37c]; void *x444; } SoundSys5;
extern SoundSys5 lbl_80317338;
extern u8 lbl_80319A58[16];
void fn_802590E0(void);
s32 fn_800B3194(void) {
    s32 i;
    while (lbl_80317338.xc4) {
        fn_802590E0();
        lbl_80317338.xc4--;
    }
    for (i = 0; i < 16; i++) lbl_80319A58[i] = 0;
    if (lbl_80317338.x444) lbl_80317338.x444 = 0;
    return 1;
}
