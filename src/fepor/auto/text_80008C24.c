// Cut from fepor-decomp unit auto__text_80006AF4.c (tools/cut_fepor.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
#include "process.h"

static inline u32 Process_CompareName(const s8 *a, const s8 *b)
{
    while (*a | *b) {
        if (*a != *b) return *a - *b;
        a++;
        b++;
    }
    return 0;
}

static inline u32 Process_CompareNameExt(const u8 *a, const u8 *b)
{
    u32 raw1;
    u32 raw2;
    s32 c1;
    s32 c2;
    goto ld;
cmp:
    if ((s8)raw1 != (s8)raw2)
        return (u32)(c1 - c2);
    a++;
    b++;
ld:
    raw1 = *a;
    raw2 = *b;
    c1 = (s8)raw1;
    c2 = (s8)raw2;
    if ((c1 | c2) != 0)
        goto cmp;
    return 0;
}

static inline void *Process_FindName(const s8 *source)
{
    extern u8 lbl_802A66D8[];
    u8 *entry = lbl_802A66D8;
    s32 i;
    for (i = 0; i < 256; i++, entry += 0x70) {
        if (*(u32 *)entry != 0 && Process_CompareName(*(s8 **)(entry + 0x14), source) == 0) return entry;
    }
    return 0;
}

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
} Struct_8000B090;

extern s32 lbl_802AEE20[5]; // array of 5 pointers
extern f64 lbl_80368C28;    // global float constant
extern u16 jumptable_80283AE8[];

#pragma optimization_level 2

#pragma optimization_level reset

#pragma opt_unroll off

#pragma global_optimizer reset

#pragma global_optimizer on
#pragma opt_strength_reduction on

#pragma optimization_level 4
#pragma scheduling on

#pragma scheduling reset
#pragma optimization_level reset

#pragma optimization_level 3

#pragma optimization_level reset

asm s32 fn_80006AF4(s32 *arg0);
#pragma opt_unroll reset
void fn_80006B18(s32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_80006E8C(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
#pragma use_lmw_stmw reset
#pragma global_optimizer reset
extern f64 lbl_80368C28;
void fn_800070C8(s32 *arg0, s16 *arg1, s16 *arg2, s32 *arg3);


void fn_80007124(u8 *arg0);


void fn_800071D8(u32 arg0, f32 arg1);


void fn_80007220(u32 arg0, f32 arg1);


void fn_80007268(f32 arg0);


void fn_8000727C(f32 arg0);


void fn_80007290(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
#pragma push
#pragma opt_common_subs off
void fn_800072B0(u8 *a, u8 *b, u8 *c, u8 *d);
#pragma pop
void fn_80007340(s32 arg0, s32 arg1);


void fn_80007358(f32 arg0, f32 arg1);


void fn_80007370(float arg0, float arg1, float arg2);


void fn_80007538(void);


void fn_80007588(void);


void fn_800075D8(void);


void fn_80007628(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007648(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007668(u8 *src);


void fn_80007698(u8 arg0);


void fn_800076AC(u8 arg0, u8 arg1, u8 arg2, u8 arg3);


void fn_800076CC(void);


void fn_800076EC(void);


void fn_8000770C(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);


void fn_80007770(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007790(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_800077B0(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
#pragma global_optimizer off
#pragma scheduling off
void fn_800077D8(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
#pragma scheduling reset
#pragma global_optimizer reset
void fn_80007818(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007838(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007858(f32 arg0, f32 arg1);


void fn_80007870(f32 arg0);


void fn_80007884(void);


static inline void *Prim2D_FindNode(void) {
    extern void *lbl_80367140;
    s32 fn_80006264(void *, void *, s32);
    void *self;
    void *node;
    void *prev;
    prev = 0;
    self = lbl_80367140;
    node = *(void **)((u8 *)self + 0xC);
    while (node != 0) {
        if (*(u32 *)((u8 *)node + 8) == *(u32 *)((u8 *)self + 0x18)) {
            if (fn_80006264((u8 *)node + 0x10, (u8 *)self + 0x20, 0x70) == 0) {
                if (*(void **)((u8 *)lbl_80367140 + 0xC) == node) {
                    return node;
                }
                if (prev != 0) {
                    *(void **)prev = *(void **)node;
                }
                *(void **)node = *(void **)((u8 *)lbl_80367140 + 0xC);
                *(void **)((u8 *)lbl_80367140 + 0xC) = node;
                return node;
            }
        }
        prev = node;
        node = *(void **)node;
    }
    return 0;
}

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void fn_80007898(u8 arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off
void fn_80007B04(void);
#pragma pop
#pragma global_optimizer on
void fn_80008B94(void);


typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    s8 s8;
    s16 s16;
    s32 s32;
    f32 f32;
} PPCWGPipe;
volatile PPCWGPipe GXWGFifo : 0xCC008000;
static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}
static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
static inline void GXTexCoord2f32(const f32 s, const f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}
typedef struct { u8 r, g, b, a; } GXColorP;
void fn_80008C24(GXColorP arg0, GXColorP arg1, s8 *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    void *fn_80005C40(void);
    s32 fn_80011010(s32);
    u8 *fn_801047DC(s8 *);
    s8 *fn_801049E0(s8 *, s32 *, s32 *, s32 *, s32 *, s32 *);
    void PSMTXScale(f32 (*)[4], f32, f32, f32);
    void GXBegin(s32, s32, s32);
    void GXInitTexObj(void *, s32, u16, u16, u16, s32, s32, s32);
    void GXLoadTexObj(void *, s32);
    void GXLoadTexMtxImm(f32 (*)[4], s32, s32);

    s32 saved;
    u8 *font;
    f32 mtx[3][4];
    u32 texObj[8];
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u8 *glyph;
    f32 u;
    f32 v;
    f32 w0;
    f32 w1;
    f32 gw;
    f32 gh;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 x2;
    f32 y2;
    f32 u2;
    f32 v2;

    saved = fn_80011010(-1);
    font = (u8 *)fn_80005C40();
    PSMTXScale(mtx, 1.0f / (f32)*(u16 *)(font + 0x1E), 1.0f / (f32)*(u16 *)(font + 0x20), 1.0f);
    GXLoadTexMtxImm(mtx, 0x1E, 1);

    while (*arg2 != 0) {
        glyph = fn_801047DC(arg2);
        gw = (f32)glyph[8];
        gh = (f32)glyph[9];
        x = farg0 + (f32)(s8)glyph[0xA] * farg3;
        y = (farg1 + (f32)*(u16 *)(font + 8) * farg3) - (f32)(s8)glyph[0xB] * farg3;
        arg2 = fn_801049E0(arg2, &sp18, &sp14, &sp10, &spC, &sp8);
        u = (f32)sp14;
        v = (f32)sp10;
        w0 = (f32)spC;
        w1 = (f32)sp8;
        GXInitTexObj(texObj, sp18, *(u16 *)(font + 0x1E), *(u16 *)(font + 0x20), *(u16 *)(font + 0x18), 0, 0, 0);
        GXLoadTexObj(texObj, 0);
        x += farg3 * (0.5f * (w1 - w0));
        GXBegin(0x80, 0, 4);
        dx = gw * farg3;
        dy = gh * farg3;
        u2 = u + gw;
        x2 = x + dx;
        y2 = y + dy;
        v2 = v + gh;
        GXPosition3f32(x, y, farg2);
        GXColor4u8(arg0.r, arg0.g, arg0.b, arg0.a);
        GXTexCoord2f32(u, v);
        GXPosition3f32(x2, y, farg2);
        GXColor4u8(arg0.r, arg0.g, arg0.b, arg0.a);
        GXTexCoord2f32(u2, v);
        GXPosition3f32(x2, y2, farg2);
        GXColor4u8(arg1.r, arg1.g, arg1.b, arg1.a);
        GXTexCoord2f32(u2, v2);
        GXPosition3f32(x, y2, farg2);
        GXColor4u8(arg1.r, arg1.g, arg1.b, arg1.a);
        GXTexCoord2f32(u, v2);
        farg0 += w1 * farg3;
    }

    fn_80011010(saved);
}

#if TARGET_PC /* above 1x internal resolution the UVs of a sprite cut from an atlas are pulled in
   at its inner edges, so bilinear filtering does not blend in the neighbouring texels (the
   transparent gap in the middle of the talk window, window/talk2.tpl); 1x unchanged
   (gx_aurora.cpp fe9_sprite_uv_fix, fe9_sprite_uv_mode from fn_80009728). With MSAA it also puts
   the edges of a portrait's eyes / mouth (case 1) on pixel edges: no lines around them */
#ifdef __cplusplus
extern "C" {
#endif
const u8 *fe9_sprite_uv_fix(const u8 *node, u8 *buf);
void fe9_sprite_uv_mode(s32 mode);
#ifdef __cplusplus
}
#endif
#define FE9_UV(o) (*(f32 *)(uvn + (o)))
#else
#define FE9_UV(o) (*(f32 *)(node + (o)))
#endif
#pragma use_lmw_stmw on
void fn_80009008(void *list, s32 a, s32 b) {
    void GXBegin(s32, s32, s32);
    void fn_80008C24(GXColorP, GXColorP, void *, f32, f32, f32, f32);
    void fn_8014B388(GXColorP *clr, void *str, f32 x, f32 y, f32 z);
    void fn_8000E684(s32, s32, s32, void*, void*, void*, f32, f32, f32, f32, f32);
    void fn_8000E50C(s16, s16, s32, void *, void *, void *, f32, f32, f32, f32, f32);
    void fn_8000E394(s16, s16, s32, void *, void *, void *, f32, f32, f32, f32, f32);
    void fn_80006E8C(void *, u32, u32, u32, u32);

    u8 scale;
    s32 scale1;
    u8 cr, cg;
    u8 cb;
    u8 ca;
    u8 *node;
    s32 bsave;
    GXColorP c0, c1;
    u8 pr, pg, pb;
    void (*vfn)(s32);
#if TARGET_PC
    const u8 *uvn;
    u8 uvbuf[0x50];
#endif

    bsave = b;
#if TARGET_PC /* the list head can arrive as a raw game address (a fault rebase per node field) */
    node = (u8 *)fe9_i2p((u32)(uintptr_t)list);
#else
    node = list;
#endif
    scale = (u8)b;
    scale1 = (u8)a + 1;

    while (node != NULL) {
        cr = (u8)((node[0xC] * scale) >> 7);
        cg = (u8)((node[0xD] * scale) >> 7);
        cb = (u8)((node[0xE] * scale) >> 7);
        ca = (u8)((node[0xF] * scale1) >> 8);
#if TARGET_PC
        fe9_wide_node_draw(node);
        uvn = fe9_sprite_uv_fix(node, uvbuf);   /* after it: the 16:9 move is part of the pixel position */
#endif
        switch (node[4]) {
            case 1:
                GXBegin(0x98, 0, 4);
                GXPosition3f32(FE9_UV(0x10), FE9_UV(0x14), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(FE9_UV(0x18), FE9_UV(0x1C));
                GXPosition3f32(FE9_UV(0x20), FE9_UV(0x14), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(FE9_UV(0x28), FE9_UV(0x1C));
                GXPosition3f32(FE9_UV(0x10), FE9_UV(0x24), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(FE9_UV(0x18), FE9_UV(0x2C));
                GXPosition3f32(FE9_UV(0x20), FE9_UV(0x24), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(FE9_UV(0x28), FE9_UV(0x2C));
                break;
            case 2:
                GXBegin(0x98, 0, 4);
                GXPosition3f32(*(f32 *)(node + 0x10), *(f32 *)(node + 0x14), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(FE9_UV(0x18), FE9_UV(0x1C));
                GXPosition3f32(*(f32 *)(node + 0x30), *(f32 *)(node + 0x34), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(FE9_UV(0x38), FE9_UV(0x3C));
                GXPosition3f32(*(f32 *)(node + 0x40), *(f32 *)(node + 0x44), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(FE9_UV(0x48), FE9_UV(0x4C));
                GXPosition3f32(*(f32 *)(node + 0x20), *(f32 *)(node + 0x24), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(FE9_UV(0x28), FE9_UV(0x2C));
                break;
            case 3:
                GXBegin(0x98, 0, 4);
                GXPosition3f32(*(f32 *)(node + 0x10), *(f32 *)(node + 0x14), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, (u8)((u32)(node[0xF] * scale1) >> 8));
                GXTexCoord2f32(FE9_UV(0x18), FE9_UV(0x1C));
                pr = (u8)((node[0x50] * scale) >> 7);
                pg = (u8)((node[0x51] * scale) >> 7);
                pb = (u8)((node[0x52] * scale) >> 7);
                GXPosition3f32(*(f32 *)(node + 0x30), *(f32 *)(node + 0x34), *(f32 *)(node + 0x8));
                GXColor4u8(pr, pg, pb, (u8)((u32)(node[0x53] * scale1) >> 8));
                GXTexCoord2f32(FE9_UV(0x38), FE9_UV(0x3C));
                pr = (u8)((node[0x54] * scale) >> 7);
                pg = (u8)((node[0x55] * scale) >> 7);
                pb = (u8)((node[0x56] * scale) >> 7);
                GXPosition3f32(*(f32 *)(node + 0x40), *(f32 *)(node + 0x44), *(f32 *)(node + 0x8));
                GXColor4u8(pr, pg, pb, (u8)((u32)(node[0x57] * scale1) >> 8));
                GXTexCoord2f32(FE9_UV(0x48), FE9_UV(0x4C));
                pr = (u8)((node[0x58] * scale) >> 7);
                pg = (u8)((node[0x59] * scale) >> 7);
                pb = (u8)((node[0x5A] * scale) >> 7);
                GXPosition3f32(*(f32 *)(node + 0x20), *(f32 *)(node + 0x24), *(f32 *)(node + 0x8));
                GXColor4u8(pr, pg, pb, (u8)((u32)(node[0x5B] * scale1) >> 8));
                GXTexCoord2f32(FE9_UV(0x28), FE9_UV(0x2C));
                break;
            case 4:
                ca = (u8)((u32)(node[0xF] * scale1) >> 8);
                GXBegin(0xA8, 0, 2);
                GXPosition3f32(*(f32 *)(node + 0x10), *(f32 *)(node + 0x14), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(*(f32 *)(node + 0x18), *(f32 *)(node + 0x1C));
                GXPosition3f32(*(f32 *)(node + 0x20), *(f32 *)(node + 0x24), *(f32 *)(node + 0x8));
                GXColor4u8(cr, cg, cb, ca);
                GXTexCoord2f32(*(f32 *)(node + 0x28), *(f32 *)(node + 0x2C));
                break;
            case 5:
#if TARGET_PC /* the word is read back byte by byte (r, g, b, a): store it in memory order */
                fe9_st32(&c1, (cr << 24) + (cg << 16) + (cb << 8) + ca);
#else
                *(u32 *)&c1 = (cr << 24) + (cg << 16) + (cb << 8) + ca;
#endif
                c0.r = (u8)((node[0x18] * scale) >> 7);
                c0.g = (u8)((node[0x19] * scale) >> 7);
                c0.b = (u8)((node[0x1A] * scale) >> 7);
                c0.a = (u8)((node[0x1B] * scale1) >> 8);
                fn_80008C24(c0, c1, node + 0x28, *(f32 *)(node + 0x10), *(f32 *)(node + 0x14), *(f32 *)(node + 0x8), *(f32 *)(node + 0x1C));
                break;
            case 10:
#if TARGET_PC /* the word is read back byte by byte (r, g, b, a): store it in memory order */
                fe9_st32(&c1, (cr << 24) + (cg << 16) + (cb << 8) + ca);
#else
                *(u32 *)&c1 = (cr << 24) + (cg << 16) + (cb << 8) + ca;
#endif
                { GXColorP tmp = c1; fn_8014B388(&tmp, node + 0x28, *(f32 *)(node + 0x10), *(f32 *)(node + 0x14), *(f32 *)(node + 0x8)); }
                break;
            case 6:
#if TARGET_PC /* the word is read back byte by byte (r, g, b, a): store it in memory order */
                fe9_st32(&c1, (node[0xC] << 24) + (node[0xD] << 16) + (node[0xE] << 8) + ca);
#else
                *(u32 *)&c1 = (node[0xC] << 24) + (node[0xD] << 16) + (node[0xE] << 8) + ca;
#endif
                c0.r = node[0x18]; c0.g = node[0x19]; c0.b = node[0x1A];
                c0.a = (u8)((node[0x1B] * scale1) >> 8);
                fn_8000E684(*(s16 *)(node + 0x24), *(s16 *)(node + 0x26), bsave, &c0, &c1, node + 0x28,
                    *(f32 *)(node + 0x10), *(f32 *)(node + 0x14), *(f32 *)(node + 0x8), *(f32 *)(node + 0x1C), *(f32 *)(node + 0x20));
                break;
            case 7:
#if TARGET_PC /* the word is read back byte by byte (r, g, b, a): store it in memory order */
                fe9_st32(&c1, (node[0xC] << 24) + (node[0xD] << 16) + (node[0xE] << 8) + ca);
#else
                *(u32 *)&c1 = (node[0xC] << 24) + (node[0xD] << 16) + (node[0xE] << 8) + ca;
#endif
                c0.r = node[0x18]; c0.g = node[0x19]; c0.b = node[0x1A];
                c0.a = (u8)((node[0x1B] * scale1) >> 8);
                fn_8000E50C(*(s16 *)(node + 0x24), *(s16 *)(node + 0x26), bsave, &c0, &c1, node + 0x28,
                    *(f32 *)(node + 0x10), *(f32 *)(node + 0x14), *(f32 *)(node + 0x8), *(f32 *)(node + 0x1C), *(f32 *)(node + 0x20));
                break;
            case 8:
#if TARGET_PC /* the word is read back byte by byte (r, g, b, a): store it in memory order */
                fe9_st32(&c1, (node[0xC] << 24) + (node[0xD] << 16) + (node[0xE] << 8) + ca);
#else
                *(u32 *)&c1 = (node[0xC] << 24) + (node[0xD] << 16) + (node[0xE] << 8) + ca;
#endif
                c0.r = node[0x18]; c0.g = node[0x19]; c0.b = node[0x1A];
                c0.a = (u8)((node[0x1B] * scale1) >> 8);
                fn_8000E394(*(s16 *)(node + 0x24), *(s16 *)(node + 0x26), bsave, &c0, &c1, node + 0x28,
                    *(f32 *)(node + 0x10), *(f32 *)(node + 0x14), *(f32 *)(node + 0x8), *(f32 *)(node + 0x1C), *(f32 *)(node + 0x20));
                break;
            case 9:
                fn_80006E8C(node, cr, cg, cb, ca);
                break;
            case 11:
                vfn = *(void (**)(s32))(node + 0x10);
                vfn(*(s32 *)(node + 0x14));
                break;
            default:
                break;
        }
        node = *(u8 **)node;
    }
#if TARGET_PC
    fe9_wide_node_draw(0);
    fe9_sprite_uv_mode(-1);   /* the next primitive's texture state comes from fn_80009728 again */
#endif
}
#pragma push
#pragma optimization_level 2
#pragma opt_propagation off
void fn_80009728(u32 arg0, void *arg1, s32 arg2, s32 arg3) {
    void PSMTXScale(void *, f32, f32, f32);
    void GXSetNumTexGens(s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXLoadTlut(s32, s32);
    void GXLoadTexObj(void *, s32);
    u32 GXGetTexObjWidth(void *);
    u32 GXGetTexObjHeight(void *);
    s32 GXGetTexObjFmt(void *);
    void GXLoadTexMtxImm(void *, s32, s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetTevOp(s32, s32);
    void GXSetTevColorIn(s32, s32, s32, s32, s32);
    void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
    void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
    void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
    extern f32 lbl_80368B94;
    u8 sp8[0x30];
    u16 temp_r31;
    u8 var_r30;
    f32 temp_f31;
    f32 temp_f1;
    s32 temp_r3;
    s32 a;
    s32 b;

    temp_r31 = (u16)arg0;
    var_r30 = 1;
    switch (arg0 & 3) {
    case 2:
        var_r30 = 0;
        GXSetNumTexGens(0);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        break;
    case 0:
        if (temp_r31 & 0x8000) {
            GXLoadTlut(arg2, arg3);
        }
        GXLoadTexObj(arg1, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        GXSetTevOrder(0, 0, 0, 4);
        break;
    case 1:
        if (temp_r31 & 0x8000) {
            GXLoadTlut(arg2, arg3);
        }
        GXLoadTexObj(arg1, 0);
        temp_f31 = lbl_80368B94 / (f32)(u16)GXGetTexObjHeight(arg1);
        temp_f1 = lbl_80368B94 / (f32)(u16)GXGetTexObjWidth(arg1);
        PSMTXScale(sp8, temp_f1, temp_f31, lbl_80368B94);
        GXLoadTexMtxImm(sp8, 0x1E, 1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
        GXSetTevOrder(0, 0, 0, 4);
        break;
    case 3:
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
        GXSetTevOrder(0, 0, 0, 4);
        break;
    }

#if TARGET_PC
    fe9_sprite_uv_mode((s32)(arg0 & 3));   /* 0 normalised UVs, 1 texel UVs on texture map 0 */
#endif

    switch (temp_r31 & 0xF0) {
    case 0x0:
        GXSetBlendMode(0, 0, 0, 0);
        a = 0;
        b = 4;
        if (var_r30 != 0) {
            b = 0;
        }
        GXSetTevOp(a, b);
        break;
    case 0x10:
        GXSetBlendMode(1, 4, 5, 0);
        if (var_r30 != 0) {
            temp_r3 = GXGetTexObjFmt(arg1);
            switch (temp_r3) {
            case 0:
            case 1:
                GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(0, 7, 4, 5, 7);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                break;
            default:
                GXSetTevOp(0, 0);
                break;
            }
        } else {
            GXSetTevOp(0, 4);
        }
        break;
    case 0x20:
        GXSetBlendMode(1, 4, 1, 0);
        a = 0;
        b = 4;
        if (var_r30 != 0) {
            b = 0;
        }
        GXSetTevOp(a, b);
        break;
    case 0x30:
        GXSetBlendMode(3, 4, 1, 0);
        a = 0;
        b = 4;
        if (var_r30 != 0) {
            b = 0;
        }
        GXSetTevOp(a, b);
        break;
    case 0x40:
        GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        break;
    }
}
#pragma pop
void fn_80009B28(void);


void fn_80009B80(s8 arg0);


extern u16 lbl_80367140;
void fn_80009B8C(s8 arg0);


void fn_80009B98(void);


void fn_80009BC0(s32 arg0, s32 arg1);


void fn_80009BF4(f32 farg0);


f32 fn_80009C00(void);


void fn_80009C0C(f32 farg0);


void fn_80009C20(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);


/* Build XY(Z) translate and optional uniform scale into lbl_80367140's matrix; store z and clear flag 0x800. */
void fn_80009D74(f32 x, f32 y, f32 z, f32 scale);
#pragma peephole off
void *fn_80009E44(f32 *arg0);
#pragma peephole on
void fn_80009E64(void *src, f32 farg0);
#pragma optimization_level 3
void fn_80009EB0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma optimization_level reset
void fn_80009F90(void *arg0, s32 arg1, u16 flags);


void fn_8000A03C(void *arg0, void *arg1, s8 arg2, u16 arg3);
#pragma global_optimizer off
void fn_8000A174(void *arg0, u32 arg1);
#pragma global_optimizer reset
void fn_8000A248(void);


void fn_8000A258(void);


u8 fn_8000A268(void);


void fn_8000A274(u8 arg0);


void fn_8000A280(void);


void fn_8000A284(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
#pragma global_optimizer off
void *fn_8000A2A8(u32 arg0);
#pragma global_optimizer reset
void *MemAlloc(s32, void *, s32);
void fn_8000A358(s32 arg0);


void fn_8000A388(u32 arg0, void (*arg1)(void *, s32), s32 arg2);


void fn_8000A3F8(void *arg0);


void fn_8000A408(void *arg0);


u8 fn_8000A418(void *arg0);


void fn_8000A420(void *arg0);


void fn_8000A430(void *arg0);


void fn_8000A440(s32 arg0, s32 arg1);


void fn_8000A454(Process *node, s32 *arg1, s32 *arg2);


void fn_8000A860(s32, s32, s32);


s32 fn_8000A930(void *arg0);
#pragma peephole on
