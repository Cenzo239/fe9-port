#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* fn_800B1368: ARAM/DVD read-done callback of a streamed sound channel (the channel index is in the request's
 * owner field). At the end of the stream it rewinds both sides and starts reading the first chunk(s) again
 * (ReadChunk as in fn_800AFF28); otherwise it reads the next chunk of side 0 into its first buffer. */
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
    u8 type; u8 pad1; u16 rate; s32 nch; u32 x8; s32 xc;
    u32 size0; u32 size1; s32 loop0; s32 loop1;
    u8 pad20[0x3c]; s16 coef0[16]; u8 pad7c[0x40]; s16 coef1[16];
} Hdr;
typedef struct { u8 pad[0xf8]; Ch *ch; u8 pad2[0x38]; u32 x134[4]; } SoundSys;
extern SoundSys lbl_80317338;
void DCInvalidateRange(void *, u32);
void ARQPostRequest(void *, u32, u32, u32, u32, void *, u32, void *);
u32 fn_800B49C8(void *);
void fn_800B49E0(void *, void *, u32, u32, void *);
void fn_800B125C();
void fn_800B16EC();
void fn_800B1720();
typedef struct {
    u8 pad0[4];
    u32 owner;
} Req;
static inline void ReadChunk(Ch *ch, Side *s, u32 base, u32 *pchunk, u32 *plen) {
    u32 pos = s->pos;
    u32 size = s->size;
    *pchunk = 0x8000;
    if (pos + 0x8000 > size) {
        *pchunk = size - pos;
    } else {
        s32 n;
        for (n = 2; n < 6; n++) {
            if (pos + n * 0x8000 > size) {
                *pchunk -= (0x8000 - (size - (pos + (n - 1) * 0x8000))) / n;
                *pchunk += 0x20 - (*pchunk & 0x1f);
                break;
            }
        }
    }
    *plen = (*pchunk + 0x1f) & ~0x1f;
    if (!(ch->flags & 0x400)) {
        fn_800B49E0(s->handle, s->bufs[1 - s->cur], *plen, ch->x4 + pos + base, fn_800B1720);
    } else {
        u32 src = ch->x4 + pos + base + lbl_80317338.x134[ch->slot];
        DCInvalidateRange(s->bufs[1 - s->cur], 0x8000);
        ARQPostRequest(s->req, (u32)s, 1, 0, src, s->bufs[1 - s->cur], *plen, fn_800B16EC);
    }
    s->chunk = *pchunk;
}

void fn_800B1368(Req *req) {
    Ch *ch = &lbl_80317338.ch[(u8)req->owner];
    u32 chunk;
    u32 len;
    Side *s;

    if (ch->side[0].x38 >= fn_800B49C8(ch->side[0].handle)) {
        ch->side[0].pos = 0;
        ch->side[0].x38 = 0;
        ch->side[1].pos = 0;
        ch->side[1].x38 = 0;
        ch->side[0].cur = 1;
        s = &ch->side[0];
        ReadChunk(ch, s, 0, &chunk, &len);
        if (ch->nch == 2) {
            ch->side[1].cur = 1;
            s = &ch->side[1];
            ReadChunk(ch, s, s->size + (0x20 - (s->size & 0x1f)), &chunk, &len);
        }
    } else {
        u32 size = fn_800B49C8(ch->side[0].handle);
        u32 pos = ch->side[0].pos;
        if (pos + 0x8000 >= size) {
            chunk = size - pos;
        } else {
            chunk = 0x8000;
        }
        fn_800B49E0(ch->side[0].handle, ch->side[0].bufs[0], (chunk + 0x1f) & ~0x1f, pos, fn_800B125C);
        ch->side[0].chunk = chunk;
    }
}
#pragma use_lmw_stmw reset
