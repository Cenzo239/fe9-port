#include "m2c_prelude.h"

extern u8 lbl_80367304;
extern s32 lbl_80285E88[];

void GXSetTevDirect(s32);
void GXSetNumIndStages(s32);
void fn_80069C98(void) {
    s32 i;
    if (lbl_80367304 != 0) {
        for (i = 0; i < 8; i++) GXSetTevDirect(lbl_80285E88[i]);
        GXSetNumIndStages(0);
    }
}
