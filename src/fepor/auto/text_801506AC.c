// Segment 0x801506ac-0x801512d8 of fepor unit text_8014E3A0 (tools/carve.py).
/* Functions from 0x8014E3A0 to 0x801620BC, found by decomp-toolkit. */
#include "common.h"
extern u32 *lbl_80367140;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { s32 c0, c1, c2, c3; } Color4;
typedef struct { s32 c3, c2, c1, c0; } Color4rev;

s32 fn_8014E3A0(void);


s32 fn_8014E3A8(void);


void *fn_8014E3B0(void);


s32 fn_8014E3C0(void);


void *fn_8014E3C8(void);


s32 fn_8014E414(void);


extern s32 lbl_80367B7C;
extern u32 lbl_80367B78;
extern u8 lbl_80277238[];
extern u32 lbl_80367B70;
void *fn_8014E41C(s32 arg0, void *arg1);


s32 fn_8014E458(void);


s32 fn_8014E4C8(void *arg0, void *arg1, void *arg2);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8014E568(void *unused, void *arg1, void *arg2);
#pragma global_optimizer reset
#pragma cplusplus off
#pragma use_lmw_stmw on

void fn_8014E7F8(void *arg0);


void fn_8014E824(void *arg0);
#pragma use_lmw_stmw on
extern f32 lbl_8036A818;
extern f32 lbl_8036A81C;
extern f32 lbl_8036A820;
extern f64 lbl_8036A828;
extern f64 lbl_8036A830;
extern u8 lbl_80277320[];
#pragma use_lmw_stmw on
void fn_8014E864(void *arg0);

volatile unsigned long long fn_8014EFB8(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);


void fn_801502EC(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_801505A8(void *arg0,void *arg1);


/* Particle-group animation update. work (self+0x54) holds the group table (work+0x34) and one
   output array per group (work+0x38). Keys and positions are s16 fixed point, dequantised with
   psq_l through GQR5 (OSFastCast). */
typedef struct {
    s16 frame;
    s16 value;
} fn_801506AC_Key;

typedef struct {
    u16 type;
    u8 shift; /* GQR5 scale (fraction bits) of this curve's values */
    u8 pad3[3];
    u16 count;
    u32 first;
} fn_801506AC_Curve;

typedef struct {
    u16 id;
    u16 pad2;
    u16 curveFirst;
    u16 curveCount;
} fn_801506AC_Record;

typedef struct {
    u16 pad0;
    s16 start;
    s16 end;
    s16 pos[3];
} fn_801506AC_Entry;

typedef struct {
    u8 pad0[6];
    u16 flags;
    u8 pad8[2];
    s16 colorIndex;
    u8 padC[2];
    s16 sizeA;
    u8 pad10[2];
    s16 sizeB;
    u8 pad14[2];
    s16 sizeC;
    s16 sizeD;
    s16 scale;
    u8 pad1C[2];
    u16 entryCount;
    fn_801506AC_Entry *entries;
    fn_801506AC_Record *records;
    fn_801506AC_Curve *curves;
    fn_801506AC_Key *keys;
    u8 pad30[4];
} fn_801506AC_Group;

typedef struct {
    u8 pad0[6];
    u16 groupCount;
    fn_801506AC_Group groups[1];
} fn_801506AC_Header;

typedef struct {
    f32 pos[3];
    f32 vel[3];
    f32 t;
    f32 sizeX;
    f32 sizeY;
    f32 scale;
    u8 color[4];
} fn_801506AC_Out;

typedef struct {
    u8 pad0[0x30];
    f32 time;
    fn_801506AC_Header *header;
    fn_801506AC_Out **outs;
} fn_801506AC_Work;

#if TARGET_PC
/* Host: the fast-cast / GQR5 helpers through the host GQR model (fe9/gekko.h) */
static inline void fn_801506AC_InitFastCast(void) { fe9_fastcast_init(); }
static inline void fn_801506AC_SetGQR5(u32 v) { fe9_gqr[5] = v; }
static inline void fn_801506AC_SetGQR5Scale(u32 s) { u32 v = (s << 8) | 7; v |= v << 16; fe9_gqr[5] = v; }
static inline f32 fn_801506AC_LoadQ5(const s16 *p) { return fe9_psq_l(p, 5); }
static inline s16 fn_801506AC_F32ToS16(f32 in) { s16 out; fe9_psq_st(&out, in, 5); return out; }
#else
/* OSInitFastCast (OSFastCast.h): GQR2-5 = u8/u16/s8/s16, scale 0 */
static inline void fn_801506AC_InitFastCast(void) {
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr 0x392, r3
        li r3, 5
        oris r3, r3, 5
        mtspr 0x393, r3
        li r3, 6
        oris r3, r3, 6
        mtspr 0x394, r3
        li r3, 7
        oris r3, r3, 7
        mtspr 0x395, r3
    }
}

/* GQR5 = (scale << 8 | type) in both halves */
static inline void fn_801506AC_SetGQR5(register u32 v) {
    asm { mtspr 0x395, v }
}

/* GQR5 = s16 with `s` fraction bits in both halves; the value built inside the inline (own vreg after the curve's
   keys pointer) gives the original's scratch registers (shift r0, gqr r6); record/c colouring by their declaration positions. */
static inline void fn_801506AC_SetGQR5Scale(u32 s) {
    register u32 v = (s << 8) | 7;
    v |= v << 16;
    asm { mtspr 0x395, v }
}
/* s16 * 2^-scale through qr5 */
static inline f32 fn_801506AC_LoadQ5(register const s16 *p) {
    register f32 r;
    asm { psq_l r, 0(p), 1, 5 }
    return r;
}

/* __OSf32tos16 through qr5 */
static inline s16 fn_801506AC_F32ToS16(register f32 in) {
    register s16 out;
    u32 tmp;
    register u32 *tmpPtr = &tmp;
    asm {
        psq_st in, 0(tmpPtr), 1, 5
        lha out, 0(tmpPtr)
    }
    return out;
}

#endif

#pragma push
#pragma readonly_strings on
#pragma pool_strings on
/* string pool of this translation unit: GUtil.h's message pads GParticle.cpp to its offset 0x27 */
static const char *StringPoolPad_80277320(void) { return "GUtil.h\000GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267"; }

/* time went backwards: put every particle back at its rest position */
static inline void fn_801506AC_Restart(u8 *self) {
    u32 fn_80060664(void *);
    u8 *base;
    fn_801506AC_Entry *entry;
    fn_801506AC_Work *work;
    fn_801506AC_Header *header;
    fn_801506AC_Group *group;
    fn_801506AC_Out *out;
    s32 i;
    s32 j;

    base = (u8 *)fn_80060664(self);
    if (base == NULL) {
        return;
    }
    work = *(fn_801506AC_Work **)(self + 0x54);
    if (work == NULL) {
        return;
    }
    work->time = (f32)*(s32 *)(base + 0x14);
    header = work->header;
    group = header->groups;
    for (i = 0; i < header->groupCount; i++, group++) {
        for (j = 0; j < group->entryCount; j++) {
            out = &work->outs[i][j];
            entry = &group->entries[j];
            out->pos[0] = 0.015625f * (f32)entry->pos[0];
            out->pos[1] = 0.015625f * (f32)entry->pos[1];
            out->pos[2] = 0.015625f * (f32)entry->pos[2];
            out->vel[0] = 0.0f;
            out->vel[1] = 0.0f;
            out->vel[2] = 0.0f;
            out->t = -1.0f;
            out->sizeX = 1.0f;
            out->sizeY = 1.0f;
            out->color[0] = 0;
        }
    }
}

void fn_801506AC(u8 *self)
{
    u8 fn_80064938(void *, s32, u8 *, f32);
    s32 fn_80064BBC(void *, s32, u8 *, f32);
    s32 fn_80064F24(s16 *, s32, s32);
    void fn_8006DA64(const char *, s32, const char *);
    f32 fn_80060468(void *);
    u32 fn_80060638(void *);
    u32 fn_80060664(void *);
    u8 *src;
    u8 *model;
    fn_801506AC_Key *key;
    fn_801506AC_Work *work;
    f32 sizeX;
    fn_801506AC_Group *group;
    f32 v;
    s32 serial;
    s32 g;
    f32 t1;
    s32 e;
    f32 start;
    fn_801506AC_Record *record;
    fn_801506AC_Entry *entry;
    f32 sizeY;
    f32 v0;
    f32 t0;
    fn_801506AC_Out *out;
    fn_801506AC_Header *header;
    f32 end;
    s32 n;
    u8 *base;
    f32 v1;
    f32 time;
    fn_801506AC_Curve *curve;
    s32 c;
    f32 delta;
    s16 frame;
    f32 scale;
    u8 color[4];
    fn_801506AC_Key *keys;

    fn_801506AC_InitFastCast();
    work = *(fn_801506AC_Work **)(self + 0x54);
    model = (u8 *)fn_80060638(self);
    base = (u8 *)fn_80060664(self);
    if (work == NULL) {
        return;
    }
    time = fn_80060468(self);
    frame = fn_801506AC_F32ToS16(time);
    delta = time - work->time;
    work->time = time;

    if (delta < 0.0f) {
        /* time went backwards: restart every particle at its rest position */
        fn_801506AC_Restart(self);
        return;
    }

    serial = 0;
    header = work->header;
    group = header->groups;
    for (g = 0; g < header->groupCount; g++, group++) {
        src = *(u8 **)(model + 0x34) + group->colorIndex * 0x20;
        record = group->records;
        color[0] = src[8];
        color[1] = src[9];
        color[2] = src[10];
        color[3] = src[11];
        fn_80064938(base, group->colorIndex, color, time);
        fn_80064BBC(base, group->colorIndex, color, time);
        if (self[8] < 0x80) {
            color[0] = (self[8] * color[0]) >> 7;
        }
        if (self[9] < 0x80) {
            color[1] = (self[9] * color[1]) >> 7;
        }
        if (self[10] < 0x80) {
            color[2] = (self[10] * color[2]) >> 7;
        }
        color[3] = (color[3] * self[11]) / 255;

        switch (group->flags & 7) {
        case 1:
            sizeX = 0.015625f * (f32)group->sizeA;
            break;
        case 2:
            sizeX = 0.015625f * (f32)group->sizeB;
            break;
        case 4:
            sizeX = 0.015625f * (f32)group->sizeC;
            break;
        default:
            sizeX = 1.0f;
            break;
        }
        switch (group->flags & 7) {
        case 1:
            sizeY = 0.015625f * (f32)group->sizeA;
            break;
        case 2:
            sizeY = 0.015625f * (f32)group->sizeB;
            break;
        case 4:
            sizeY = 0.015625f * (f32)group->sizeD;
            break;
        default:
            sizeY = 1.0f;
            break;
        }
        scale = 0.015625f * (f32)group->scale;

        for (e = 0; e < group->entryCount; e++, record++) {
            if (record->id != serial++) {
                /* "particle anim index is invalid" */
                fn_8006DA64("GParticle.cpp", 0x145, "\203p\201[\203e\203B\203N\203\213\203A\203j\203\201\203C\203\223\203f\203b\203N\203X\202\252\210\331\217\355\202\305\202\267");
            }
            fn_801506AC_SetGQR5(0x00070007);
            out = &work->outs[g][e];
            entry = &group->entries[e];
            start = fn_801506AC_LoadQ5(&entry->start);
            end = fn_801506AC_LoadQ5(&entry->end);
            if (time < start || time > end) {
                /* not alive: park it at its rest position (6 fraction bits) */
                out->t = 0.0f;
                out->color[0] = 0;
                fn_801506AC_SetGQR5(0x06070607);
                out->pos[0] = fn_801506AC_LoadQ5(&entry->pos[0]);
                out->pos[1] = fn_801506AC_LoadQ5(&entry->pos[1]);
                out->pos[2] = fn_801506AC_LoadQ5(&entry->pos[2]);
                continue;
            }
            out->sizeX = sizeX;
            out->sizeY = sizeY;
            out->t = (time - start) / (end - start);
            out->color[0] = (1.0f - out->t) * color[3];
            out->color[1] = color[0];
            out->color[2] = color[1];
            out->color[3] = color[2];
            out->vel[0] = 0.0f;
            out->vel[1] = 0.0f;
            out->vel[2] = 0.0f;
            out->scale = scale;

            curve = &group->curves[record->curveFirst];
            for (c = 0; c < record->curveCount; c++, curve++) {
                keys = &group->keys[curve->first];
                fn_801506AC_SetGQR5Scale(curve->shift);
                n = curve->count;
                key = keys + curve->count;
                if (frame >= key[-1].frame) {
                    v = fn_801506AC_LoadQ5(&key[-1].value);
                } else if (frame < keys[0].frame) {
                    v = fn_801506AC_LoadQ5(&keys[0].value);
                } else {
                    key = &keys[fn_80064F24((s16 *)keys, frame, n)];
                    v0 = fn_801506AC_LoadQ5(&key[0].value);
                    v1 = fn_801506AC_LoadQ5(&key[1].value);
                    fn_801506AC_SetGQR5(0x00070007);
                    t0 = fn_801506AC_LoadQ5(&key[0].frame);
                    t1 = fn_801506AC_LoadQ5(&key[1].frame);
                    v = v0 + ((v1 - v0) * ((f32)frame - t0)) / (t1 - t0);
                }
                switch (curve->type) {
                case 0:
                    out->vel[0] = v;
                    break;
                case 1:
                    out->vel[1] = v;
                    break;
                case 2:
                    out->vel[2] = v;
                    break;
                case 3:
                    out->sizeX = v;
                    out->sizeY = v;
                    break;
                case 8:
                    out->sizeX = v;
                    break;
                case 9:
                    out->sizeY = v;
                    break;
                case 4:
                    out->color[0] = v * color[3];
                    break;
                case 5:
                    out->color[1] = v * color[0];
                    break;
                case 6:
                    out->color[2] = v * color[1];
                    break;
                case 7:
                    out->color[3] = v * color[2];
                    break;
                case 10:
                    out->scale = v;
                    break;
                }
            }
            out->pos[0] = out->vel[0] * delta + out->pos[0];
            out->pos[1] = out->vel[1] * delta + out->pos[1];
            out->pos[2] = out->vel[2] * delta + out->pos[2];
        }
    }
}
#pragma pop

#pragma use_lmw_stmw on
void fn_80150F38(void *arg0) {
    void fn_800C4588(void *);
    void *self;
    void *work;
    void *meta;
    s32 i;

    self = arg0;
    work = *(void **)((u8 *)arg0 + 0x54);
    if (work != NULL) {
        meta = *(void **)((u8 *)work + 0x34);
        if (*(void **)((u8 *)work + 0x38) != NULL) {
            for (i = 0; i < *(u16 *)((u8 *)meta + 6); i++) {
                fn_800C4588((*(void ***)((u8 *)work + 0x38))[i]);
                (*(void ***)((u8 *)work + 0x38))[i] = 0;
                (*(void ***)((u8 *)work + 0x38))[i] = 0;
            }

            fn_800C4588(*(void **)((u8 *)work + 0x38));
            *(void **)((u8 *)work + 0x38) = 0;
            *(void **)((u8 *)work + 0x38) = 0;
        }
        fn_800C4588(*(void **)((u8 *)self + 0x54));
        *(void **)((u8 *)self + 0x54) = 0;
        *(void **)((u8 *)self + 0x54) = 0;
        *(void **)((u8 *)self + 0x54) = 0;
    }
}
void fn_80150FEC(void *arg0) {
    void *fn_80060664(void *);
    void *MemAlloc(s32, u8 *, s32);
    void PSMTXIdentity(void *);
    extern f64 lbl_8036A828;
    extern u8 lbl_80277320[];
    extern f32 lbl_8036A81C;
    extern f32 lbl_8036A848;
    extern f32 lbl_8036A844;

    register void *base;
    void *inner;
    void *zero;
    s32 i;
    u8 *entry;
    register void *obj;
    s32 off;
    u8 *tag;
    f32 f838;
    void *block;
    u8 *src;
    unsigned long off2;
    s32 j;
    s32 off3;
    f32 f844;
    u8 *out;
    f32 scale;
    void *hdr;
    f32 f848;
    u16 count;

    base = fn_80060664(arg0);
    if (base == NULL) return;
    inner = *(void **)base;
    if (inner == NULL) return;
    hdr = *(void **)((u8 *)inner + 0x20);
    if (hdr == NULL) return;
    if (*(u32 *)hdr != 0x12345678U) return;
    if ((*(u16 *)((u8 *)hdr + 4) & 1) == 0) {
        entry = (u8 *)hdr + 8;
        for (i = 0; i < (s32)*(u16 *)((u8 *)hdr + 6); i++, entry += 0x34) {
            if (*(void **)entry != NULL) *(void **)entry = (u8 *)*(void **)entry + (u32)base;
            if (*(void **)(entry + 0x20) != NULL) *(void **)(entry + 0x20) = (u8 *)*(void **)(entry + 0x20) + (u32)base;
            if (*(void **)(entry + 0x24) != NULL) *(void **)(entry + 0x24) = (u8 *)*(void **)(entry + 0x24) + (u32)base;
            if (*(void **)(entry + 0x28) != NULL) *(void **)(entry + 0x28) = (u8 *)*(void **)(entry + 0x28) + (u32)base;
            if (*(void **)(entry + 0x2C) != NULL) *(void **)(entry + 0x2C) = (u8 *)*(void **)(entry + 0x2C) + (u32)base;
        }
        *(u16 *)((u8 *)hdr + 4) = *(u16 *)((u8 *)hdr + 4) | 1;
    }
    if ((u16)*(u16 *)((u8 *)hdr + 6) == 0) return;
    *(void **)((u8 *)arg0 + 0x54) = MemAlloc(0x40, lbl_80277320 + 0x5E, 0);
    tag = lbl_80277320;
    entry = (u8 *)hdr + 8;
    obj = *(void **)((u8 *)arg0 + 0x54);
    *(void **)((u8 *)obj + 0x38) = MemAlloc((s32)*(u16 *)((u8 *)hdr + 6) * 4, tag + 0x5E, 0);
    off = 0;
    zero = (void *)off;
    for (i = 0; i < (s32)*(u16 *)((u8 *)hdr + 6); i++, entry += 0x34) {
        count = *(u16 *)(entry + 0x1E);
        if (!count) *(void **)((u8 *)*(void **)((u8 *)obj + 0x38) + off) = zero;
        else *(void **)((u8 *)*(void **)((u8 *)obj + 0x38) + off) = MemAlloc((s32)count * 0x2C, tag + 0x5E, 0);
        off += 4;
    }
    *(void **)((u8 *)obj + 0x34) = hdr;
    PSMTXIdentity(obj);
    base = fn_80060664(arg0);
    if (base == NULL) return;
    block = *(void **)((u8 *)arg0 + 0x54);
    if (block == NULL) return;
    i = 0;
    off = i;
    scale = lbl_8036A81C;
    f838 = (0.0f);
    f848 = lbl_8036A848;
    f844 = lbl_8036A844;
    *(f32 *)((u8 *)block + 0x30) = (f32)*(s32 *)((u8 *)base + 0x14);
    hdr = *(void **)((u8 *)block + 0x34);
    entry = (u8 *)hdr + 8;
    while (i < (s32)*(u16 *)((u8 *)hdr + 6)) {
        j = 0;
        off2 = j;
        off3 = j;
        while (j < (s32)*(u16 *)(entry + 0x1E)) {
            src = (u8 *)*(void **)(entry + 0x20) + off3;
            out = (u8 *)(*(void **)((u8 *)*(void **)((u8 *)block + 0x38) + off)) + off2;
            off3 += 0xC;
            j += 1;
            off2 += 0x2C;
            *(f32 *)(out + 0) = scale * (f32)*(s16 *)(src + 6);
            *(f32 *)(out + 4) = scale * (f32)*(s16 *)(src + 8);
            *(f32 *)(out + 8) = scale * (f32)*(s16 *)(src + 0xA);
            *(f32 *)(out + 0xC) = f838;
            *(f32 *)(out + 0x10) = f838;
            *(f32 *)(out + 0x14) = f838;
            *(f32 *)(out + 0x18) = f848;
            *(f32 *)(out + 0x1C) = f844;
            *(f32 *)(out + 0x20) = f844;
            out[0x28] = 0;
        }
        off += 4;
        ++i;
        entry += 0x34;
    }
}
s32 fn_801512D8(void);


int fn_80151300(void);
#pragma cplusplus on
extern "C" void fn_80151330(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus reset

void fn_801513A0(void *arg0, void *name);


extern u16 lbl_80367BA0;
void *fn_801513EC(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_801515AC(void);
#pragma cplusplus on
extern "C" s32 fn_801515B8(void *arg0);
#pragma cplusplus reset
s32 fn_801515F4(void *arg0);


s32 fn_8015160C(void *arg0);


u8 fn_801517C0(void *arg0);


void fn_801517C8(void *arg0);


void fn_801517F4(void *arg0);


void fn_80151894(void *arg0);


void fn_801518B4(void *arg0, void *arg1);


s32 fn_801518D0(void *arg0, s32 arg1);


s32 fn_80151948(void *arg0, s32 arg1);


s32 fn_801519C0(void *arg0);


void fn_801519EC(void *arg0);


extern u16 lbl_8028DED0[];
void *fn_80151CE0(void *arg0, s16 arg1);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma readonly_strings on
#pragma pool_strings on
typedef struct Vec {
    f32 x, y, z;
} Vec;
extern "C" M2C_UNK fn_800C9ABC(M2C_UNK *, const char *, M2C_UNK *);
extern "C" M2C_UNK fn_800C9A60(M2C_UNK *, M2C_UNK);
extern "C" void fn_800DBE34(void *, s32, M2C_UNK *, s32, M2C_UNK *);
extern "C" char *fn_800C93EC(void *);
extern "C" void *fn_80053C30(char *, s32);
extern "C" void fn_80053658(void *, s32, void *);
extern "C" s32 fn_8015160C(void *);
extern "C" s32 fn_801515F4(void *);
extern "C" s32 fn_801515B8(void *);
extern "C" void *fn_80151D50(void *arg0, s32 arg1, s32 arg2, void *arg3, f32 *arg4, f32 *arg5);
#pragma cplusplus off
void fn_80151EDC(s16 x, s16 y, s32 texFlags);
#pragma cplusplus off
void fn_80152010(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s32 arg4);

void fn_80152414(s16 arg0, s16 arg1, s32 arg2);


void fn_80152548(s16 arg0, s16 arg1, s32 arg2);


void fn_8015267C(s16 arg0, s16 arg1, s32 arg2);


extern void fn_8006ECCC(s32*, s32);
void fn_801527B0(s16 arg0, s16 arg1, s32 arg2);


void fn_801528E4(s16 arg0, s16 arg1, s32 arg2);


extern s32 lbl_803680C8;
extern u8 lbl_80330D18[64];
extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367BE8;
void fn_80152A18(s16 arg0, s16 arg1, s32 arg2);


void fn_80152B4C(s16 arg0, s16 arg1, s32 arg2, s32 arg3);


void fn_80152CAC(s16 arg0, s16 arg1, s32 arg2);


void fn_80152DE0(s16 x, s16 y, u8 row, u8 col, u16 texFlags);
#pragma use_lmw_stmw on
void fn_80152F28(s16 arg0, s16 arg1, u8 arg2, s32 arg3);
#pragma use_lmw_stmw reset
void fn_80153190(s16 arg0, s16 arg1, u8 arg2, s32 arg3);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_801533F8(s16 arg0, s16 arg1, u8 arg2, s32 arg3);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
/* Draw UI atlas tile 0x4A as an L-corner: horizontal arm, then vertical with UVs swapped. */
void fn_80153634(s16 x, s16 y, s32 texFlags);
#pragma use_lmw_stmw on
void fn_8015385C(s8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, u16 arg7);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

void fn_80154004(s16 arg0, s16 arg1, s32 arg2);
#pragma use_lmw_stmw on
void fn_80154138(s16 arg0, s16 arg1, s32 arg2);
#pragma use_lmw_stmw reset
void fn_80154370(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma global_optimizer reset
void fn_801546B0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw on
/* Draw Job/Personal panel: window frame, icon, MD_JOB/MD_PSN labels, and exp gauge. */
void fn_801547E4(s16 x, s16 y, s32 width, s32 height, s32 gaugeMax, s32 alpha, s32 flags, f32 gaugeVal);


void fn_80154A74(s16 x, s32 y, s16 boxW, s32 a, s32 b, s32 flags);
#pragma use_lmw_stmw reset

void fn_80154BE4(s16, s16, s32, s32, u8, s32);
#pragma use_lmw_stmw on
/* Draw panel decor sprites 0x81 and 0x80, centered in the given box. */
void fn_80154C04(s16 x, s16 y, s16 boxW, s16 boxH, s32 unused, s32 flags);
#pragma optimization_level 3
void fn_80154F1C(s32 x, s32 y, s32 align, s32 value, s32 flags);
#pragma optimization_level reset

void fn_8015512C(s16 arg0,s16 arg1,u8 arg2,s32 arg3);


void fn_801552D4(s16 arg0,s16 arg1,u8 arg2,s32 arg3);
#pragma use_lmw_stmw on
void fn_8015547C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_80155F20(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);

void fn_801569C4(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);


void fn_80157700(s16 x, s16 y, s32 a2, s32 flags);
#pragma use_lmw_stmw on
void fn_80157930(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_801583D0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_80158DD8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);

void fn_80159898(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma use_lmw_stmw reset
void fn_8015A2D8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015AD7C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);


void fn_8015B820(s16 arg0, s16 arg1, s32 arg2);


/* Draws UI atlas tile 0x75 (lbl_80367BD0) at (x, y) if its UV size is non-zero. */
void fn_8015B954(s16 x, s16 y, s32 texFlags);


void fn_8015BA88(s16, s16, s32, s32, u8, s32);
#pragma use_lmw_stmw on
void fn_8015BAA8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015C674(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015D240(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_8015DE0C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015E848(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015F24C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_8015FC7C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);

void fn_8016070C(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma optimization_level 3
void fn_80160F00(s16 x, s16 y, u8 flag, s32 texFlags);
#pragma optimization_level reset
void fn_801610A8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
#pragma use_lmw_stmw on
void fn_80161364(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_80161778(s16 arg0, s16 arg1, s32 arg2, s32 arg3);
#pragma use_lmw_stmw on
void fn_80161AA8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 *arg5);
#pragma use_lmw_stmw reset
void fn_80161B98(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s16 *arg5, s32 *arg6, s32 arg7);

/* Draw a colored screen rect sized from uvRect, with optional UV flip/rotate. */
void fn_80161E58(s16 x, s16 y, s32 texFlags, s16 *uvRect, s32 *color, s32 uvFlags);


void fn_80161F7C(void);


s32 fn_8005BA10(char *name);
u8 fn_80161FB8(void);


void fn_80162018(void);


void fn_80162054(void);


s32 fn_801620AC(void);

extern f64 lbl_8036A868;
extern f32 lbl_8036A870;
#include "common.h"
extern u16 lbl_80367E28[];
extern u16 lbl_80367E00[];
extern u16 lbl_80367E30[];
extern u16 lbl_80367DF8[];
extern u16 lbl_80367E18[];
extern u16 lbl_80367E20[];
extern u16 lbl_80367E08[];
extern u16 lbl_80367E10[];
extern s32 lbl_803680C8;
extern f64 lbl_8036A868;
extern f64 lbl_8036A888;
