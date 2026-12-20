#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft: fn_800AF0B4 -- per-frame update of the 3 sound fade channels (fade out/in/to target).
 * Not built: 62/404 words differ -- only r29/r30 swapped (outer index IV vs inlined channel pointer).
 * Round 32 B33: EXACT with cflags_game. FadeStop/FadeSetPan take the channel pointer; the caller computes it into its own
 * local f (declared after i) as &fades[(u32)i] (the u32 index keeps the separate IV the inlined copies use in the asm). */

typedef struct {
    u16 flags; u16 slot; u16 x4; u16 pan; u16 x8; u8 pad[2];
    f32 xc; f32 vol; f32 target; f32 step;
    u8 pad1[2]; u16 x1e; u8 pad2[0xc]; void *x2c; u8 pad3[0x20]; void *x50;
    u8 pad4[0x60]; void *xb4; u8 pad5[0x20]; void *xd8; u8 pad6[0x13c - 0xdc];
} Fade;
typedef struct { u8 pad[0xf8]; Fade *fades; s32 xfc; u8 pad2[0x24]; u16 lock; u16 pad3; s32 level; u8 pad4[0x12]; u16 slots[8]; } SoundSys;
extern SoundSys lbl_80317338;
extern const f32 lbl_80369CB0;
extern const f32 lbl_80369CB4;
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);
void fn_800B49D0(void *);
void fn_8024DA2C(void *);
void fn_8024CE60(void *, s32, u8, u8, s32);

static inline void SndLock(void) {
    if (lbl_80317338.lock == 0) lbl_80317338.level = OSDisableInterrupts();
    lbl_80317338.lock++;
}
static inline void SndUnlock(void) {
    if (lbl_80317338.lock != 0) {
        if (--lbl_80317338.lock == 0) OSRestoreInterrupts(lbl_80317338.level);
    }
}
/* = fn_800AFE0C */
static inline void FadeStop(Fade *e) {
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
/* = fn_800AFAFC */
static inline void FadeSetPan(Fade *e, u8 pan) {
    if (e->flags) {
        e->pan = pan;
        if (e->flags & 8) {
            if (e->x1e == 1) {
                fn_8024CE60(e->x50, e->vol, pan, e->x8, 0);
            } else {
                f32 l = e->vol;
                f32 r = l;
                if (pan < 0x40) r = (f32)pan * l / lbl_80369CB4;
                if (!(pan - 0x40 < 0)) l = (f32)(0x7f - pan) * l / lbl_80369CB4;
                fn_8024CE60(e->x50, l, 0, e->x8, 0);
                fn_8024CE60(e->xd8, r, 0x7f, e->x8, 0);
            }
        }
    }
}

void fn_800AF0B4(void) {
    s32 i;
    Fade *f;
    for (i = 0; i < 3; i++) {
        Fade *e = &lbl_80317338.fades[i];
        if (!(e->flags & 8) || (e->flags & 2)) continue;
        if (e->flags & 4) {
            e->flags &= ~4;
            f = &lbl_80317338.fades[(u32)i];
            FadeStop(f);
            continue;
        }
        if (e->flags & 0x40) {
            if (e->vol == e->target) {
                if (lbl_80369CB0 == e->vol) e->flags |= 2;
                e->flags &= ~0x40;
                continue;
            }
            e->vol -= e->step;
            if (e->vol <= e->target) e->vol = e->target;
            f = &lbl_80317338.fades[(u32)i];
            FadeSetPan(f, e->pan);
        }
        if (e->flags & 0x20) {
            if (lbl_80369CB0 == e->vol) {
                e->flags &= ~0x20;
                f = &lbl_80317338.fades[(u32)i];
                FadeStop(f);
                continue;
            }
            e->vol -= e->step;
            if (e->vol <= lbl_80369CB0) e->vol = lbl_80369CB0;
            f = &lbl_80317338.fades[(u32)i];
            FadeSetPan(f, e->pan);
        }
        if (e->flags & 0x10) {
            e->vol += e->step;
            if (e->vol >= e->xc) {
                e->vol = e->xc;
                e->step = lbl_80369CB0;
                e->flags &= ~0x10;
            }
            f = &lbl_80317338.fades[(u32)i];
            FadeSetPan(f, e->pan);
        }
    }
}
#pragma use_lmw_stmw reset
