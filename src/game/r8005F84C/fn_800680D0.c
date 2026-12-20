#include "m2c_prelude.h"

typedef struct { u16 flags; u8 pad[0x22]; f32 mtx[4][4]; } S;
extern S *lbl_803672F8;
void PSMTX44Copy(void *, void *);
void fn_800680D0(void *m, u8 on) {
    if (on) lbl_803672F8->flags |= 1;
    else lbl_803672F8->flags &= ~1;
    PSMTX44Copy(m, lbl_803672F8->mtx);
}
