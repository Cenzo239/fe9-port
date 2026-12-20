#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft: fn_800AFF28 -- stream header-loaded callback: sets up the channel whose request matches,
 * starts the first chunk reads, creates the voice(s), applies pan, starts the fade in.
 * EXACT (round 32 B25). Round 32 B22 (35 -> 4): ReadChunk writes
 * chunk/len through pointers into function-scope caller locals (the Side* then gets r28 as in the original).
 * B25 (4 -> 0): the final read's chunk as an if/else (r26 as in the original). */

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
extern const f32 lbl_80369CB4;
void DCInvalidateRange(void *, u32);
void ARQPostRequest(void *, u32, u32, u32, u32, void *, u32, void *);
void fn_800062EC(void *, void *, u32);
u32 fn_800B49C8(void *);
void fn_800B49E0(void *, void *, u32, u32, void *);
u32 fn_8024CE1C(s32, s32);
void *fn_8024C97C(s32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, s32, s16 *);
void fn_8024CE60(void *, s32, u8, u8, s32);
void fn_800B0AEC();
void fn_800B125C();
void fn_800B16EC();
void fn_800B1720();
#if TARGET_PC
/* the .stm header is big-endian (port/dol-extra/musyx_data.cpp) */
void fe9_stm_header_to_host(uintptr_t hdr);
/* the definition (text_8024B3A0: s8, s32 x3, s8 x4, u8, u8, u32, s32 data, s32, s16 *) takes the
   buffer and the callback as 32-bit words, and Apple arm64 packs the stack-passed parameters
   (9th on) by their size: call it with its own types. The callback word is the 32-bit (Wii text)
   address of the host function; the voice id comes back in w0. */
u32 fe9_fn_8024C97C(s8 a, s32 b, s32 c, s32 d, s8 e, s8 f, s8 g, s8 h, u8 p, u8 q, u32 flags, s32 data,
                    s32 extra, s16 *coef) __asm__(FE9_SYM_PFX "fn_8024C97C");
#define fn_8024C97C(a, b, c, d, e, f, g, h, p, q, fl, cb, x, co) \
    ((void *)fe9_i2p(fe9_fn_8024C97C((a), (s32)fe9_c32((const void *)(b)), (c), (d), (e), (f), (g), (h), (p), (q), \
                                     (fl), (s32)fe9_c32((const void *)(cb)), (x), (co))))
#endif

static inline void SetPan(s32 i, u8 pan) {
    Ch *e = &lbl_80317338.ch[i];
    if (e->flags) {
        e->pan = pan;
        if (e->flags & 8) {
            if (e->nch == 1) {
                fn_8024CE60(e->side[0].voice, e->vol, pan, e->x8, 0);
            } else {
                f32 l = e->vol;
                f32 r = l;
                if (pan < 0x40) r = (f32)pan * l / lbl_80369CB4;
                if (!(pan - 0x40 < 0)) l = (f32)(0x7f - pan) * l / lbl_80369CB4;
                fn_8024CE60(e->side[0].voice, l, 0, e->x8, 0);
                fn_8024CE60(e->side[1].voice, r, 0x7f, e->x8, 0);
            }
        }
    }
}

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

static inline void Clear(u8 *p, u32 n) {
    while (n--) *p++ = 0;
}

void fn_800AFF28(s32 result, u32 req) {
    Ch *ch;
    s32 i;
    Hdr *hdr;
    u8 type;
    u32 n;
    s32 pan;
    u32 chunk;
    u32 len;

    if (result < 0) return;
    for (i = 0; i < 3; i++) {
        ch = &lbl_80317338.ch[i];
        if (ch->flags && (u32)ch->side[0].handle + 0x40 == req) break;
    }
    /* note: with no match i == 3 and ch is still channel 2 */
    hdr = (Hdr *)ch->side[0].buf;
#if TARGET_PC   /* the .stm header is big-endian (port/dol-extra/musyx_data.cpp) */
    fe9_stm_header_to_host((uintptr_t)hdr);
#endif
    type = hdr->type;
    ch->rate = hdr->rate;
    ch->nch = hdr->nch;
    ch->x20 = hdr->x8;
    ch->x24 = hdr->xc;
    ch->side[0].size = hdr->size0;
    ch->side[1].size = hdr->size1;
    ch->side[0].loop = hdr->loop0;
    ch->side[1].loop = hdr->loop1;
    if (ch->x24 != 0xFFFFFFFF) {
        ch->flags |= 0x200;
    } else {
        ch->x24 = 0;
    }
    switch (type) {
    case 0:
        ch->side[0].size = ch->x20;
        ch->side[1].size = ch->x20;
        ch->side[0].loop = ch->x24;
        ch->side[1].loop = ch->x24;
        ch->x4 = 0x40;
        break;
    case 1:
        break;
    case 2:
        ch->flags |= 0x100;
        fn_800062EC(ch->side[0].coef, hdr->coef0, 0x20);
        if (ch->nch == 2) fn_800062EC(ch->side[1].coef, hdr->coef1, 0x20);
        ch->x4 = 0x100;
        break;
    }
    ResetSide(&ch->side[0]);
    ResetSide(&ch->side[1]);
    if (!(ch->flags & 0x400)) {
        Side *s;
        ch->side[0].cur = 1;
        s = &ch->side[0];
        ReadChunk(ch, s, 0, &chunk, &len);
        ch->flags |= 0x1000;
        if (ch->nch == 2) {
            ch->side[1].cur = 1;
            s = &ch->side[1];
            ReadChunk(ch, s, s->size + (0x20 - (s->size & 0x1f)), &chunk, &len);
            ch->flags |= 0x2000;
        }
    }
    n = fn_8024CE1C(0xe00, 0);
    Clear(ch->side[0].buf, n);
    if (ch->nch == 2) Clear(ch->side[1].buf, n);
    pan = 0;
    if (ch->nch == 1) pan = 0x40;
    if (!(ch->flags & 0x100)) {
        ch->side[0].voice = fn_8024C97C(0xff, ch->side[0].buf, 0xe00, ch->rate, 0, pan, 0, 0, 0, 0, 0x10000, fn_800B0AEC, i, NULL);
        if (ch->nch == 2)
            ch->side[1].voice = fn_8024C97C(0xff, ch->side[1].buf, 0xe00, ch->rate, 0, 0x7f, 0, 0, 0, 0, 0x10000, fn_800B0AEC, i | 0x100, NULL);
        ch->flags |= 8;
    } else {
        ch->side[0].voice = fn_8024C97C(0xff, ch->side[0].buf, 0xe00, ch->rate, 0, pan, 0, 0, 0, 0, 0x10001, fn_800B0AEC, i, ch->side[0].coef);
        if (ch->nch == 2)
            ch->side[1].voice = fn_8024C97C(0xff, ch->side[1].buf, 0xe00, ch->rate, 0, 0x7f, 0, 0, 0, 0, 0x10001, fn_800B0AEC, i | 0x100, ch->side[1].coef);
    }
    SetPan(i, ch->pan);
    ch->step = ch->xc;
    ch->flags |= 0x10;
    if (ch->flags & 0x400) {
        u32 total = fn_800B49C8(ch->side[0].handle);
        u32 pos = ch->side[0].pos;
        if (pos + 0x8000 >= total) chunk = total - pos;
        else chunk = 0x8000;
        fn_800B49E0(ch->side[0].handle, ch->side[0].bufs[0], (chunk + 0x1f) & ~0x1f, pos, fn_800B125C);
        ch->side[0].chunk = chunk;
    }
}
#pragma use_lmw_stmw reset
