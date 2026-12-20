#include "m2c_prelude.h"

typedef struct { s32 x0; s32 x4; void *x8; } Ent;
extern Ent lbl_80299A78[];
extern u8 lbl_80299C58[];
void fn_8000BF00(void *);
void fn_8006EDA0(void *);
void fn_801DE074(void) {
    s32 i;
    fn_8000BF00(lbl_80299C58);
    for (i = 0; i < 0x28; i++) {
        if (lbl_80299A78[i].x8) fn_8006EDA0(&lbl_80299A78[i].x8);
        lbl_80299A78[i].x8 = 0;
    }
}
