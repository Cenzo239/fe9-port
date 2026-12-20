#include "m2c_prelude.h"

typedef struct { u16 flags; u16 slot; u8 pad[0x18]; u16 vol; u16 x1e; u8 pad1[0xc]; void *x2c; u8 pad2[0x20]; void *x50; u8 pad3[0x60]; void *xb4; u8 pad4[0x20]; void *xd8; u8 pad5[0x13c - 0xdc]; } Fade;
typedef struct { u8 pad[0xf8]; Fade *fades; s32 xfc; u8 pad2[0x24]; u16 lock; u16 pad3; s32 level; u8 pad4[0x12]; u16 slots[8]; } SoundSys7;
extern SoundSys7 lbl_80317338;
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);
void fn_800B49D0(void *);
void fn_8024DA2C(void *);
static inline void SndLock(void) {
    if (lbl_80317338.lock == 0) lbl_80317338.level = OSDisableInterrupts();
    lbl_80317338.lock++;
}
static inline void SndUnlock(void) {
    if (lbl_80317338.lock != 0) {
        if (--lbl_80317338.lock == 0) OSRestoreInterrupts(lbl_80317338.level);
    }
}
void fn_800AFE0C(s32 i) {
    Fade *e = &lbl_80317338.fades[i];
    if (e->flags) {
        u16 fl = e->flags;
        if (!(fl & 8)) {
            e->flags = fl | 4;
            return;
        }
        if (fl & 0x400) lbl_80317338.slots[e->slot] = 0;
        e->flags = 0;
        SndLock();
        fn_800B49D0(e->x2c);
        fn_800B49D0(e->xb4);
        fn_8024DA2C(e->x50);
        if (e->x1e == 2) fn_8024DA2C(e->xd8);
        SndUnlock();
        lbl_80317338.xfc = -1;
    }
}
