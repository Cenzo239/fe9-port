#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* Stream channel open: stops channel i if active, optionally takes a free
 * voice slot (fails if none), resets the channel, opens "<name>.stm" twice
 * (one handle per side) and starts reading the header (callback fn_800AFF28). */

typedef struct {
    void *handle;       /* 0x00 */
    u8 req[0x20];       /* 0x04 ARQRequest */
    void *voice;        /* 0x24 */
    u8 *buf;            /* 0x28 */
    void *bufs[2];      /* 0x2c */
    u32 pos;            /* 0x34 */
    s32 x38;            /* 0x38 */
    s32 x3c[2];         /* 0x3c */
    s32 x44;            /* 0x44 */
    u32 chunk;          /* 0x48 */
    u16 cur;            /* 0x4c */
    u8 pad4e[6];
    s16 x54, x56, x58, x5a, x5c; /* 0x54 */
    u8 pad5e[2];
    u32 size;           /* 0x60 */
    s32 loop;           /* 0x64 */
    s16 coef[16];       /* 0x68 */
} Side;
typedef struct {
    u16 flags; u16 slot; u16 x4; u16 pan; u16 x8; u8 pad[2];
    f32 xc; f32 vol; f32 target; f32 step;
    u16 rate; u16 nch; u32 x20; u32 x24; u8 pad28[4];
    Side side[2];
} Ch;
typedef struct {
    u8 pad[0xf8]; Ch *ch; s32 cur; u8 pad2[0x24]; u16 lock; u16 pad3; s32 level;
    u8 pad4[0x10]; u16 nslots; u16 slots[8];
} SoundSys;
extern SoundSys lbl_80317338;
extern char lbl_80319AA8[0x100];
extern const f32 lbl_80369CB0;
extern const f32 lbl_80369CD4;
extern char lbl_8026EB70[]; /* string pool: "%s%s" at 0x1e, ".stm" at 0x23 */
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);
void fn_800B49D0(void *);
void fn_800B49E0(void *, void *, u32, u32, void *);
void *fn_800B4A84(void *path, s32 mode, s32 arg2);
void fn_8024DA2C(void *);
int sprintf(char *, const char *, ...);
void fn_800AFF28();

static inline void SndLock(void) {
    if (lbl_80317338.lock == 0) lbl_80317338.level = OSDisableInterrupts();
    lbl_80317338.lock++;
}
static inline void SndUnlock(void) {
    if (lbl_80317338.lock != 0) {
        if (--lbl_80317338.lock == 0) OSRestoreInterrupts(lbl_80317338.level);
    }
}
static inline void Stop(s32 i) {
    Ch *e = &lbl_80317338.ch[i];
    if (e->flags) {
        u16 fl = e->flags;
        if (!(fl & 8)) {
            e->flags = fl | 4;
            return;
        }
        if (fl & 0x400) lbl_80317338.slots[e->slot] = 0;
        e->flags = 0;
        SndLock();
        fn_800B49D0(e->side[0].handle);
        fn_800B49D0(e->side[1].handle);
        fn_8024DA2C(e->side[0].voice);
        if (e->nch == 2) fn_8024DA2C(e->side[1].voice);
        SndUnlock();
        lbl_80317338.cur = -1;
    }
}
static inline char *MakePath(char *name) {
    sprintf(lbl_80319AA8, lbl_8026EB70 + 0x1e, name, lbl_8026EB70 + 0x23);
    return lbl_80319AA8;
}
static inline void ResetSide(Side *s) {
    s->cur = 0;
    s->x44 = 0;
    s->pos = 0;
    s->x38 = 0;
    s->x54 = 0;
    s->x56 = 0;
    s->x58 = 0;
    s->x5a = 0;
    s->x5c = 0;
}

void fn_800B080C(s32 i, char *name, s32 useSlot) {
    Ch *e = &lbl_80317338.ch[i];
    char *path;

    if (e->flags) Stop(i);
    if (useSlot) {
        s32 n;
        for (n = 0; n < lbl_80317338.nslots; n++) {
            if (lbl_80317338.slots[n] == 0) {
                lbl_80317338.slots[n] = 1;
                e->slot = n;
                break;
            }
        }
        if (n >= lbl_80317338.nslots) return;
    }
    lbl_80317338.cur = i;
    ResetSide(&e->side[0]);
    ResetSide(&e->side[1]);
    e->pan = 0x40;
    e->x8 = 0;
    e->vol = lbl_80369CB0;
    e->xc = lbl_80369CD4;
    e->target = lbl_80369CD4;
    e->flags = 1;
    if (useSlot) e->flags |= 0x400;
    path = MakePath(name);
    if ((e->side[0].handle = fn_800B4A84(path, 0, 0)) == NULL) {
        e->flags = 0;
        return;
    }
    if ((e->side[1].handle = fn_800B4A84(path, 0, 0)) == NULL) {
        e->flags = 0;
        return;
    }
    fn_800B49E0(e->side[0].handle, e->side[0].buf, 0x100, 0, fn_800AFF28);
}
#pragma use_lmw_stmw reset
