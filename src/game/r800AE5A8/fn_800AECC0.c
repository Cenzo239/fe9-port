#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* Stream channel refill: for each of the 3 stream channels, start reading the
 * next chunk into the idle half-buffer of each side (from DVD, or by ARAM DMA
 * when the stream is preloaded, flag 0x400), and keep side 1 in step with side 0. */

typedef struct {
    void *handle;       /* 0x00 */
    u8 req[0x20];       /* 0x04 ARQRequest */
    void *voice;        /* 0x24 */
    u8 *buf;            /* 0x28 */
    void *bufs[2];      /* 0x2c */
    u32 pos;            /* 0x34 */
    s32 x38;            /* 0x38 */
    s32 x3c[2];         /* 0x3c */
    u32 x44;            /* 0x44 */
    u32 chunk;          /* 0x48 */
    u16 cur;            /* 0x4c */
    u8 pad4e[6];
    s16 busy;           /* 0x54 */
    s16 x56, x58, x5a, x5c;
    u8 pad5e[2];
    u32 size;           /* 0x60 */
    s32 loop;           /* 0x64 */
    s16 coef[16];       /* 0x68 */
} Side;
typedef struct {
    u16 flags; u16 slot; u16 base; u16 pan; u16 x8; u8 pad[2];
    f32 xc; f32 vol; f32 target; f32 step;
    u16 rate; u16 nch; u32 x20; u32 x24; u8 pad28[4];
    Side side[2];
} Ch;
typedef struct {
    u8 pad[0xf8]; Ch *ch; s32 cur; u8 pad2[0x24]; u16 lock; u16 pad3; s32 level;
    u8 pad4[8]; u32 aram[2]; u16 nslots; u16 slots[8];
} SoundSys;
extern SoundSys lbl_80317338;
void DCInvalidateRange(void *addr, u32 n);
void ARQPostRequest(void *req, u32 owner, u32 type, u32 prio, u32 src, u32 dst, u32 len, void (*cb)());
void fn_800B49E0(void *, void *, u32, u32, void *);
void fn_800B16EC();
void fn_800B1720();

static inline u32 ChunkSize(u32 pos, u32 size) {
    u32 len;
    u32 off;
    u32 n;

    len = 0x8000;
    if (pos + 0x8000 > size) {
        len = size - pos;
    } else {
        off = 0x10000;
        for (n = 2; n < 6; n++) {
            if (pos + off > size) {
                len -= (0x8000 - (size - (pos + (n - 1) * 0x8000))) / n;
                len += 0x20 - (len & 0x1F);
                break;
            }
            off += 0x8000;
        }
    }
    return len;
}

static inline void KickSide(Ch *e, Side *s, u16 fl, u32 skip) {
    u32 pos;
    u32 len;
    u32 alen;

    pos = s->pos;
    len = ChunkSize(pos, s->size);
    alen = (len + 0x1F) & ~0x1F;

    if (!(fl & 0x400)) {
        fn_800B49E0(s->handle, s->bufs[1 - s->cur], alen, e->base + (pos + skip), fn_800B1720);
    } else {
        u32 aram = lbl_80317338.aram[e->slot];
        u32 src;

        src = pos + skip;
        src += aram;
        src = e->base + src;
        DCInvalidateRange(s->bufs[1 - s->cur], 0x8000);
        ARQPostRequest(s->req, (u32)s, 1, 0, src, (u32)s->bufs[1 - s->cur], alen, fn_800B16EC);
    }
    s->chunk = len;
}

void fn_800AECC0(void) {
    s32 i;
    Ch *e;
    u16 fl;

    for (i = 0; i < 3; i++) {
        e = &lbl_80317338.ch[i];
        fl = e->flags;
        if (!(fl & 8) || (fl & 2)) {
            continue;
        }
        if (fl & 1) {
            if (e->side[0].x44 != 0 && e->side[0].busy == 0 && !(fl & 0x1000)) {
                Side *s = &e->side[0];
                KickSide(e, s, fl, 0);
                e->flags |= 0x1000;
                if (e->flags & 0x400) {
                    e->side[0].busy = 1;
                }
            }
            if (e->nch == 2 && e->side[1].x44 != 0 && e->side[1].busy == 0) {
                fl = e->flags;
                if (!(fl & 0x2000)) {
                    Side *s = &e->side[1];
                    KickSide(e, s, fl, s->size + (0x20 - (s->size & 0x1F)));
                    e->flags |= 0x2000;
                    if (e->flags & 0x400) {
                        e->side[1].busy = 1;
                    }
                }
            }
        }
        if (e->nch == 2 && e->side[0].busy == 0 && e->side[1].busy == 0 && e->side[0].cur != e->side[1].cur) {
            e->side[1].cur = e->side[0].cur;
            e->side[1].x44 = e->side[0].x44;
            e->side[1].x38 = e->side[0].x38;
            e->side[1].pos = e->side[0].pos;
        }
}
}
#pragma use_lmw_stmw reset
