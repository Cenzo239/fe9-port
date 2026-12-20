#include "m2c_prelude.h"

typedef struct { u8 pad[8]; u32 x8; u8 pad2[0x18]; char **x24; u8 pad3[0x15c - 0x28]; } E_801CF760;
extern E_801CF760 lbl_80331D00[2];
int strcmp(const char *, const char *);
E_801CF760 *fn_801CF760(char *name) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if ((lbl_80331D00[i].x8 & 1) && strcmp(*lbl_80331D00[i].x24, name) == 0) return &lbl_80331D00[i];
    }
    return 0;
}
