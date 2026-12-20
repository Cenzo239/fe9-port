#include "m2c_prelude.h"

typedef struct { u16 flags; u8 pad[0x1a]; u16 vol; u16 x1e; u8 pad2[0x30]; void *x50; u8 pad3[0x84]; void *xd8; u8 pad4[0x13c - 0xdc]; } Fade;
typedef struct { u8 pad[0xf8]; Fade *fades; u8 pad2[0x28]; u16 lock; u16 pad3; s32 level; } SoundSys6;
extern SoundSys6 lbl_80317338;
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);
void fn_8024D3C4(void *, u16);
static inline void SndLock(void) {
    if (lbl_80317338.lock == 0) lbl_80317338.level = OSDisableInterrupts();
    lbl_80317338.lock++;
}
static inline void SndUnlock(void) {
    if (lbl_80317338.lock != 0) {
        if (--lbl_80317338.lock == 0) OSRestoreInterrupts(lbl_80317338.level);
    }
}
void fn_800AF71C(s32 i, u16 vol) {
    Fade *e = &lbl_80317338.fades[i];
    if (e->flags) {
        e->vol = vol;
        if (e->flags & 8) {
            SndLock();
            fn_8024D3C4(e->x50, e->vol);
            if (e->x1e == 2) fn_8024D3C4(e->xd8, e->vol);
            SndUnlock();
        }
    }
}
