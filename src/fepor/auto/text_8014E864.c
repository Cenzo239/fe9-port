// Segment 0x8014e864-0x801505a8 of fepor unit text_8014E3A0 (tools/carve.py).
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
void fn_8014E864(void *arg0) {
    void *fn_80060638(void *);
    void *fn_80060664(void *);
    void *fn_8006060C(void *);
    void fn_8006C748(void *, s32);
    void fn_8006C6F8(void *);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetZMode(s32, s32, s32);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void C_QUATMtx(void *, void *);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXCopy(void *, void *);
    void fn_8006DA64(void *, s32, void *);
    void *fn_80067FDC(void);
    void GXLoadPosMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void fn_801502EC(void *, void *, void *, void *);
    void fn_8014EFB8(void *, void *, void *, void *, void *);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXSetNumTevStages(s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetTevOp(s32, s32);
    void GXSetCullMode(s32);
    void GXSetLineWidth(s32, s32);
    void GXBegin(s32, s32, s32);

    u8 bufF8[0x30];
    u8 bufC8[0x30];
    u8 buf98[0x30];
    u8 buf68[0x30];
    u8 buf38[0x30];
    u8 buf8[0x30];
    void *unk31;
    void *obj54;
    void *mesh;
    u8 *entry;
    void *unk22;
    u8 *mtx;
    s32 i;
    s32 off;
    void *vtx;
    void *base;
    s32 mode;
    f32 scale;
    s32 w;
    s32 vi;
    u8 *vp;

    unk31 = fn_80060638(arg0);
    fn_80060664(arg0);
    obj54 = *(void **)((u8 *)arg0 + 0x54);
    mesh = *(void **)((u8 *)obj54 + 0x34);
    entry = (u8 *)mesh + 8;
    unk22 = fn_8006060C(arg0);
    fn_8006C748(arg0, 2);
    mtx = (u8 *)arg0 + 0x10;
    i = 0;
    off = 0;

    for (;;) {
        if (i >= (s32)*(u16 *)((u8 *)mesh + 6)) {
            break;
        }
        /* asm: a group is skipped only when the model has 0x00400000 set and the group lacks 0x0800
           (the draft drew only when both were set: no effect particles at all) */
        if ((*(u32 *)arg0 & 0x00400000) == 0 || (*(u16 *)(entry + 6) & 0x0800) != 0) {
            {
                vtx = *(void **)(*(u8 **)((u8 *)obj54 + 0x38) + off);
                base = (u8 *)*(void **)((u8 *)unk31 + 0x34) + (*(s16 *)(entry + 0xA) << 5);
                GXSetNumChans(1);
                GXSetChanCtrl(0, 0, 0, 1, 0, 0, 2);
                GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
                GXSetBlendMode(1, 4, 5, 0);
                if (*(u16 *)(entry + 6) & 0x1000) {
                    GXSetBlendMode(1, 4, 1, 0);
                }
                if (*(u16 *)(entry + 6) & 0x2000) {
                    GXSetBlendMode(3, 0, 0, 0);
                }
                if (*(u16 *)(entry + 6) & 0x4000) {
                    GXSetZMode(0, 3, 0);
                }
                if (*(u16 *)(entry + 6) & 0x8000) {
                    GXSetChanCtrl(0, 1, 0, 1, 1, 0, 2);
                }

                switch (*(u32 *)((u8 *)arg0 + 0xC)) {
                case 1:
                    PSMTXRotRad(buf68, 0x58, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x1C));
                    PSMTXRotRad(buf98, 0x59, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x20));
                    PSMTXRotRad(bufC8, 0x5A, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x24));
                    goto perm_join;
                case 2:
                    PSMTXRotRad(buf68, 0x59, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x20));
                    PSMTXRotRad(buf98, 0x5A, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x24));
                    PSMTXRotRad(bufC8, 0x58, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x1C));
                    goto perm_join;
                case 3:
                    PSMTXRotRad(buf68, 0x5A, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x24));
                    PSMTXRotRad(buf98, 0x58, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x1C));
                    PSMTXRotRad(bufC8, 0x59, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x20));
                    goto perm_join;
                case 4:
                    PSMTXRotRad(buf68, 0x58, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x1C));
                    PSMTXRotRad(buf98, 0x5A, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x24));
                    PSMTXRotRad(bufC8, 0x59, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x20));
                    goto perm_join;
                case 5:
                    PSMTXRotRad(buf68, 0x59, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x20));
                    PSMTXRotRad(buf98, 0x58, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x1C));
                    PSMTXRotRad(bufC8, 0x5A, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x24));
                    goto perm_join;
                case 6:
                    PSMTXRotRad(buf68, 0x5A, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x24));
                    PSMTXRotRad(buf98, 0x59, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x20));
                    PSMTXRotRad(bufC8, 0x58, lbl_8036A818 * *(f32 *)((u8 *)arg0 + 0x1C));
                    goto perm_join;
                case 8:
                    PSMTXScale(buf8, *(f32 *)((u8 *)arg0 + 0x28), *(f32 *)((u8 *)arg0 + 0x2C), *(f32 *)((u8 *)arg0 + 0x30));
                    PSMTXTrans(buf38, *(f32 *)((u8 *)arg0 + 0x10), *(f32 *)((u8 *)arg0 + 0x14), *(f32 *)((u8 *)arg0 + 0x18));
                    C_QUATMtx(mtx, buf68);
                    PSMTXConcat(buf68, buf8, bufF8);
                    PSMTXConcat(buf68, bufF8, bufF8);
                    PSMTXConcat(buf38, bufF8, bufF8);
                    goto after_mtx;
                case 7:
                    PSMTXCopy(mtx, bufF8);
                    goto after_mtx;
                case 0:
                default:
                    fn_8006DA64(lbl_80277320, 0xB8, lbl_80277320 + 8);
                perm_join:
                    PSMTXScale(buf8, *(f32 *)((u8 *)arg0 + 0x28), *(f32 *)((u8 *)arg0 + 0x2C), *(f32 *)((u8 *)arg0 + 0x30));
                    PSMTXTrans(buf38, *(f32 *)((u8 *)arg0 + 0x10), *(f32 *)((u8 *)arg0 + 0x14), *(f32 *)((u8 *)arg0 + 0x18));
                    PSMTXConcat(buf68, buf8, bufF8);
                    PSMTXConcat(buf98, bufF8, bufF8);
                    PSMTXConcat(bufC8, bufF8, bufF8);
                    PSMTXConcat(buf38, bufF8, bufF8);
                after_mtx:
                    PSMTXConcat(fn_80067FDC(), bufF8, bufF8);
                    GXLoadPosMtxImm(bufF8, 0);
                    GXSetCurrentMtx(0);

                    mode = *(u16 *)(entry + 6) & 7;
                    switch (mode) {
                    case 1:
                        fn_801502EC(entry, vtx, base, unk22);
                        break;
                    case 2:
                        base = vtx;
                        GXClearVtxDesc();
                        GXSetVtxDesc(9, 1);
                        GXSetVtxDesc(11, 1);
                        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
                        GXSetVtxAttrFmt(0, 11, 1, 5, 0);
                        GXSetNumTexGens(0);
                        GXSetNumTevStages(1);
                        GXSetTevOrder(0, 0xFF, 0xFF, 4);
                        GXSetTevOp(0, 4);
                        GXSetCullMode(0);
                        w = (s32)(lbl_8036A81C * (f32)*(s16 *)(entry + 0x10));
                        scale = lbl_8036A81C * (f32)*(s16 *)(entry + 0x14);
                        if (w > 0x28) {
                            w = 0x28;
                        }
                        GXSetLineWidth((s32)(lbl_8036A820 * (f32)w), 0);
                        for (vi = 0; vi < (s32)*(u16 *)(entry + 0x1E); vi++) {
                            vp = (u8 *)base;
                            base = (u8 *)base + 0x2C;
                            if (vp[0x28] != 0) {
                                GXBegin(0xA8, 0, 2);
                                *(volatile f32 *)0xCC008000 = *(f32 *)(vp + 0);
                                *(volatile f32 *)0xCC008000 = *(f32 *)(vp + 4);
                                *(volatile f32 *)0xCC008000 = *(f32 *)(vp + 8);
                                *(volatile u8 *)0xCC008000 = vp[0x29];
                                *(volatile u8 *)0xCC008000 = vp[0x2A];
                                *(volatile u8 *)0xCC008000 = vp[0x2B];
                                *(volatile u8 *)0xCC008000 = vp[0x28];
                                *(volatile f32 *)0xCC008000 = *(f32 *)(vp + 0) - *(f32 *)(vp + 0xC) * *(f32 *)(vp + 0x1C);
                                *(volatile f32 *)0xCC008000 = *(f32 *)(vp + 4) - *(f32 *)(vp + 0x10) * *(f32 *)(vp + 0x1C);
                                *(volatile f32 *)0xCC008000 = *(f32 *)(vp + 8) - *(f32 *)(vp + 0x14) * *(f32 *)(vp + 0x1C);
                                *(volatile u8 *)0xCC008000 = vp[0x29];
                                *(volatile u8 *)0xCC008000 = vp[0x2A];
                                *(volatile u8 *)0xCC008000 = vp[0x2B];
                                *(volatile u8 *)0xCC008000 = (u8)(s32)((f32)vp[0x28] * scale);
                            }
                        }
                        break;
                    case 4:
                        fn_8014EFB8(arg0, entry, vtx, base, unk22);
                        break;
                    }
                }
            }
        }
        off += 4;
        i++;
        entry += 0x34;
    }

    GXSetZMode(1, 3, 0);
    GXSetBlendMode(1, 4, 5, 7);
    fn_8006C6F8(arg0);
}
/* Sprite-particle renderer: per sprite a textured quad, positioned by one shared matrix (mode 0x600) or by
 * position matrices loaded in batches of up to 10 sprites (mode 0x400: billboards turned to the camera; others). */
typedef f32 SprMtx[3][4];
typedef struct { f32 x, y, z; } SprVec;


/* GX FIFO writes (GXPosition3f32 / GXColor4u8 / GXTexCoord2f32) */
static inline void fn_8014EFB8_pos(f32 x, f32 y, f32 z)
{
    *(volatile f32 *)0xCC008000 = x;
    *(volatile f32 *)0xCC008000 = y;
    *(volatile f32 *)0xCC008000 = z;
}

static inline void fn_8014EFB8_color(u8 r, u8 g, u8 b, u8 a)
{
    *(volatile u8 *)0xCC008000 = r;
    *(volatile u8 *)0xCC008000 = g;
    *(volatile u8 *)0xCC008000 = b;
    *(volatile u8 *)0xCC008000 = a;
}

static inline void fn_8014EFB8_tex(f32 s, f32 t)
{
    *(volatile f32 *)0xCC008000 = s;
    *(volatile f32 *)0xCC008000 = t;
}

static inline u8 fn_8014EFB8_hasAnim(u8 *geometry)
{
    u8 *anim;
    if (geometry == 0)
        return 0;
    anim = *(u8 **)geometry;
    if (anim == 0)
        return 0;
    if (*(void **)(anim + 0x14) != 0)
        return 1;
    if (*(void **)(anim + 0xC) != 0)
        return 1;
    if (*(void **)(anim + 0x10) != 0)
        return 1;
    if (*(void **)(anim + 0x18) != 0)
        return 1;
    if (*(void **)(anim + 0x1C) != 0)
        return 1;
    return 0;
}

void fn_8014EFB8(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4)
{
    void *fn_80060664(void *);
    void GXSetCullMode(s32);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void fn_8006ECCC(void *, void *, u16);
    void GXLoadTexObj(void *, s32);
    void GXSetNumTexGens(s32);
    void GXSetNumTevStages(s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetTevOp(s32, s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void C_QUATMtx(void *, void *);
    void PSMTXCopy(void *, void *);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXIdentity(void *);
    void *fn_80067FDC(void);
    void *fn_80068548(void);
    void PSMTXTranspose(void *, void *);
    void fn_8006C100(void *, void *);
    void PSMTXMultVec(void *, void *, void *);
    void PSVECSubtract(void *, void *, void *);
    f64 atan(f64);
    void GXLoadPosMtxImm(void *, u32);
    void GXSetCurrentMtx(u32);
    void GXLoadTexMtxImm(void *, s32, s32);
    void GXBegin(s32, s32, s32);
    f32 fn_80064164(void *, s16, f32);
    f32 fn_8006469C(void *, s16, f32);
    f32 fn_80064400(void *, s16, f32);
    f32 fn_80063EC8(void *, s16, f32);
    f32 fn_80063C2C(void *, s16, f32);
    void fn_8006DA64(void *, s32, void *);
    extern f32 lbl_8036A818; /* degrees to radians */
    extern const f32 lbl_8036A838; /* 0.0f */
    extern const f32 lbl_8036A83C; /* -0.5f */
    extern const f32 lbl_8036A840; /* 0.5f */
    extern const f32 lbl_8036A844; /* 1.0f */
    extern const f32 lbl_8036A848; /* -1.0f */
    extern const f32 lbl_8036A84C; /* pi / 2 */
    extern u8 lbl_80277320[];
    extern s16 lbl_802939F0[];
    u8 *transform = (u8 *)arg0;
    u8 *renderFlags = (u8 *)arg1;
    u8 *sprite;
    u8 *renderData = (u8 *)arg3;
    SprMtx work;
    SprMtx model;
    SprMtx view;
    SprMtx center;
    SprMtx inv;
    SprMtx billboard;
    SprMtx rot2;
    SprMtx rot1;
    SprMtx rot0;
    SprMtx trans;
    SprMtx scale;
    SprMtx tex1;
    SprMtx texTrans1;
    SprMtx texRot1;
    SprMtx texScale1;
    SprMtx tmp2;
    SprMtx pos2;
    SprMtx tex2;
    SprMtx texTrans2;
    SprMtx texRot2;
    SprMtx texScale2;
    SprMtx tmp3;
    SprMtx pos3;
    SprMtx tex3;
    SprMtx texTrans3;
    SprMtx texRot3;
    SprMtx texScale3;
    u8 texObj[0x20];
    SprVec camDir;
    SprVec bbPos;
    SprVec pos;
    u8 *geometry;
    u8 *effect;
    u8 *anim;
    u8 *camera;
    u8 *p;
    s32 i;
    s32 n;
    s32 remaining;
    s32 slot;
    u8 hasEffects;
    f32 v0, v1, v2, v3, v4, factor, angle;
    f32 x, y, z, hw, hh;

    if (*(u32 *)(renderData + 0x14) == 0)
        return;
    geometry = (u8 *)fn_80060664(transform);
    effect = *(u8 **)(renderData + 0x14);
    hasEffects = 0;
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    fn_8006ECCC(arg4, texObj, *(u16 *)(effect + 4));
    GXLoadTexObj(texObj, 0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    if (!fn_8014EFB8_hasAnim(geometry) && (*(u16 *)effect & 1)) {
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    } else {
        hasEffects = 1;
        GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    }

    sprite = (u8 *)arg2;
    remaining = 0;
    slot = 0;
    switch (*(u32 *)(transform + 0xC)) {
    case 1:
        PSMTXRotRad(rot0, 'X', lbl_8036A818 * *(f32 *)(transform + 0x1C));
        PSMTXRotRad(rot1, 'Y', lbl_8036A818 * *(f32 *)(transform + 0x20));
        PSMTXRotRad(rot2, 'Z', lbl_8036A818 * *(f32 *)(transform + 0x24));
        break;
    case 2:
        PSMTXRotRad(rot0, 'Y', lbl_8036A818 * *(f32 *)(transform + 0x20));
        PSMTXRotRad(rot1, 'Z', lbl_8036A818 * *(f32 *)(transform + 0x24));
        PSMTXRotRad(rot2, 'X', lbl_8036A818 * *(f32 *)(transform + 0x1C));
        break;
    case 3:
        PSMTXRotRad(rot0, 'Z', lbl_8036A818 * *(f32 *)(transform + 0x24));
        PSMTXRotRad(rot1, 'X', lbl_8036A818 * *(f32 *)(transform + 0x1C));
        PSMTXRotRad(rot2, 'Y', lbl_8036A818 * *(f32 *)(transform + 0x20));
        break;
    case 4:
        PSMTXRotRad(rot0, 'X', lbl_8036A818 * *(f32 *)(transform + 0x1C));
        PSMTXRotRad(rot1, 'Z', lbl_8036A818 * *(f32 *)(transform + 0x24));
        PSMTXRotRad(rot2, 'Y', lbl_8036A818 * *(f32 *)(transform + 0x20));
        break;
    case 5:
        PSMTXRotRad(rot0, 'Y', lbl_8036A818 * *(f32 *)(transform + 0x20));
        PSMTXRotRad(rot1, 'X', lbl_8036A818 * *(f32 *)(transform + 0x1C));
        PSMTXRotRad(rot2, 'Z', lbl_8036A818 * *(f32 *)(transform + 0x24));
        break;
    case 6:
        PSMTXRotRad(rot0, 'Z', lbl_8036A818 * *(f32 *)(transform + 0x24));
        PSMTXRotRad(rot1, 'Y', lbl_8036A818 * *(f32 *)(transform + 0x20));
        PSMTXRotRad(rot2, 'X', lbl_8036A818 * *(f32 *)(transform + 0x1C));
        break;
    case 8:
        PSMTXScale(scale, *(f32 *)(transform + 0x28), *(f32 *)(transform + 0x2C), *(f32 *)(transform + 0x30));
        PSMTXTrans(trans, *(f32 *)(transform + 0x10), *(f32 *)(transform + 0x14), *(f32 *)(transform + 0x18));
        C_QUATMtx(transform + 0x10, rot0);
        PSMTXConcat(rot0, scale, model);
        PSMTXConcat(rot0, model, model);
        PSMTXConcat(trans, model, model);
        goto haveModel;
    case 7:
        PSMTXCopy(transform + 0x10, model);
        goto haveModel;
    case 0:
    default:
        fn_8006DA64(lbl_80277320, 0xB8, lbl_80277320 + 8);
        break;
    }
    PSMTXScale(scale, *(f32 *)(transform + 0x28), *(f32 *)(transform + 0x2C), *(f32 *)(transform + 0x30));
    PSMTXTrans(trans, *(f32 *)(transform + 0x10), *(f32 *)(transform + 0x14), *(f32 *)(transform + 0x18));
    PSMTXConcat(rot0, scale, model);
    PSMTXConcat(rot1, model, model);
    PSMTXConcat(rot2, model, model);
    PSMTXConcat(trans, model, model);
haveModel:
    PSMTXTranspose(fn_80067FDC(), view);
    fn_8006C100(model, inv);
    PSMTXConcat(view, inv, view);

    switch (*(u16 *)(renderFlags + 6) & 0x600) {
    case 0x600:
        /* one matrix for all sprites: positions are in model space */
        PSMTXTrans(center, model[0][3], model[1][3], model[2][3]);
        PSMTXConcat(center, view, work);
        PSMTXConcat(fn_80067FDC(), work, work);
        GXLoadPosMtxImm(work, 0);
        for (i = 0; i < *(u16 *)(renderFlags + 0x1E); i++, sprite += 0x2C) {
            if (sprite[0x28] == 0 || lbl_8036A838 == *(f32 *)(sprite + 0x18))
                continue;
            if (hasEffects) {
                v0 = *(f32 *)(effect + 0x18);
                v1 = *(f32 *)(effect + 0x8);
                v2 = *(f32 *)(effect + 0xC);
                v3 = *(f32 *)(effect + 0x10);
                v4 = *(f32 *)(effect + 0x14);
                anim = *(u8 **)geometry;
                if (anim != 0) {
                    factor = (f32)*(s32 *)(geometry + 0x18) * *(f32 *)(sprite + 0x18);
                    if (*(u32 *)(anim + 0x14) != 0)
                        v0 = fn_80064164(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0xC) != 0)
                        v1 = fn_8006469C(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0x10) != 0)
                        v2 = fn_80064400(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0x18) != 0)
                        v3 = fn_80063EC8(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0x1C) != 0)
                        v4 = fn_80063C2C(geometry, *(s16 *)(renderFlags + 0xA), factor);
                }
                PSMTXIdentity(tex1);
                if (lbl_8036A838 != v0) {
                    PSMTXTrans(texTrans1, lbl_8036A83C, lbl_8036A83C, lbl_8036A838);
                    PSMTXRotRad(texRot1, 'z', lbl_8036A818 * -v0);
                    PSMTXConcat(texRot1, texTrans1, texRot1);
                    PSMTXTrans(texTrans1, lbl_8036A840, lbl_8036A840, lbl_8036A838);
                    PSMTXConcat(texTrans1, texRot1, tex1);
                }
                if (lbl_8036A844 != v3 || lbl_8036A844 != v4) {
                    PSMTXTrans(texTrans1, lbl_8036A838, lbl_8036A848, lbl_8036A838);
                    PSMTXScale(texScale1, v3, v4, lbl_8036A844);
                    PSMTXConcat(texScale1, texTrans1, texScale1);
                    PSMTXTrans(texTrans1, lbl_8036A838, lbl_8036A844, lbl_8036A838);
                    PSMTXConcat(texTrans1, texScale1, texScale1);
                    PSMTXConcat(texScale1, tex1, tex1);
                }
                if (lbl_8036A838 != v1 || lbl_8036A838 != v2) {
                    PSMTXTrans(texTrans1, v1, -v2, 0.0f);
                    PSMTXConcat(texTrans1, tex1, tex1);
                }
                GXLoadTexMtxImm(tex1, 0x1E, 1);
            }
            hh = *(f32 *)(sprite + 0x20) * lbl_8036A840;
            hw = *(f32 *)(sprite + 0x1C) * lbl_8036A840;
            z = *(f32 *)(sprite + 0x8);
            y = *(f32 *)(sprite + 0x4);
            x = *(f32 *)(sprite + 0x0);
            GXBegin(0x80, 0, 4);
            fn_8014EFB8_pos(x - hw, y - hh, z);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A838, lbl_8036A838);
            fn_8014EFB8_pos(x + hw, y - hh, z);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A844, lbl_8036A838);
            fn_8014EFB8_pos(x + hw, y + hh, z);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A844, lbl_8036A844);
            fn_8014EFB8_pos(x - hw, y + hh, z);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A838, lbl_8036A844);
        }
        break;
    case 0x400:
        /* billboards: turned about Y towards the camera */
        camera = (u8 *)fn_80068548();
        PSVECSubtract(camera + 0xE0, camera + 0xD4, &camDir);
        PSMTXTranspose(model, work);
        PSMTXMultVec(work, &camDir, &camDir);
        angle = lbl_8036A838;
        if (lbl_8036A838 != camDir.x) {
            angle = atan(camDir.z / camDir.x);
            if (camDir.x < lbl_8036A838)
                angle = lbl_8036A84C - angle;
            else
                angle = -angle - lbl_8036A84C;
        }
        PSMTXRotRad(billboard, 'Y', angle);
        for (i = 0; i < *(u16 *)(renderFlags + 0x1E); i++, sprite += 0x2C) {
            if (sprite[0x28] == 0 || lbl_8036A838 == *(f32 *)(sprite + 0x18))
                continue;
            if (remaining == 0) {
                /* load the matrices of the visible sprites among the next 10 */
                slot = 0;
                p = sprite;
                for (n = 0; n + i < *(u16 *)(renderFlags + 0x1E) && n < 10; n++, p += 0x2C) {
                    if (p[0x28] == 0 || lbl_8036A838 == *(f32 *)(p + 0x18))
                        continue;
                    bbPos = *(SprVec *)p;
                    PSMTXMultVec(billboard, &bbPos, &bbPos);
                    PSMTXTrans(tmp2, bbPos.x, bbPos.y, bbPos.z);
                    PSMTXConcat(model, tmp2, pos2);
                    PSMTXTrans(tmp2, pos2[0][3], pos2[1][3], pos2[2][3]);
                    PSMTXConcat(tmp2, view, pos2);
                    PSMTXConcat(fn_80067FDC(), pos2, pos2);
                    if (lbl_8036A838 != *(f32 *)(p + 0x24)) {
                        PSMTXRotRad(tmp2, 'z', lbl_8036A818 * *(f32 *)(p + 0x24));
                        PSMTXConcat(pos2, tmp2, pos2);
                    }
                    GXLoadPosMtxImm(pos2, lbl_802939F0[slot]);
                    slot++;
                }
                remaining = slot;
                slot = 0;
            }
            if (hasEffects) {
                v0 = *(f32 *)(effect + 0x18);
                v1 = *(f32 *)(effect + 0x8);
                v2 = *(f32 *)(effect + 0xC);
                v3 = *(f32 *)(effect + 0x10);
                v4 = *(f32 *)(effect + 0x14);
                anim = *(u8 **)geometry;
                if (anim != 0) {
                    factor = (f32)*(s32 *)(geometry + 0x18) * *(f32 *)(sprite + 0x18);
                    if (*(u32 *)(anim + 0x14) != 0)
                        v0 = fn_80064164(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0xC) != 0)
                        v1 = fn_8006469C(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0x10) != 0)
                        v2 = fn_80064400(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0x18) != 0)
                        v3 = fn_80063EC8(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0x1C) != 0)
                        v4 = fn_80063C2C(geometry, *(s16 *)(renderFlags + 0xA), factor);
                }
                PSMTXIdentity(tex2);
                if (lbl_8036A838 != v0) {
                    PSMTXTrans(texTrans2, lbl_8036A83C, lbl_8036A83C, lbl_8036A838);
                    PSMTXRotRad(texRot2, 'z', lbl_8036A818 * -v0);
                    PSMTXConcat(texRot2, texTrans2, texRot2);
                    PSMTXTrans(texTrans2, lbl_8036A840, lbl_8036A840, lbl_8036A838);
                    PSMTXConcat(texTrans2, texRot2, tex2);
                }
                if (lbl_8036A844 != v3 || lbl_8036A844 != v4) {
                    PSMTXTrans(texTrans2, lbl_8036A838, lbl_8036A848, lbl_8036A838);
                    PSMTXScale(texScale2, v3, v4, lbl_8036A844);
                    PSMTXConcat(texScale2, texTrans2, texScale2);
                    PSMTXTrans(texTrans2, lbl_8036A838, lbl_8036A844, lbl_8036A838);
                    PSMTXConcat(texTrans2, texScale2, texScale2);
                    PSMTXConcat(texScale2, tex2, tex2);
                }
                if (lbl_8036A838 != v1 || lbl_8036A838 != v2) {
                    PSMTXTrans(texTrans2, v1, -v2, 0.0f);
                    PSMTXConcat(texTrans2, tex2, tex2);
                }
                GXLoadTexMtxImm(tex2, 0x1E, 1);
            }
            GXSetCurrentMtx(lbl_802939F0[slot]);
            hh = *(f32 *)(sprite + 0x20) * lbl_8036A840;
            hw = *(f32 *)(sprite + 0x1C) * lbl_8036A840;
            GXBegin(0x80, 0, 4);
            remaining--;
            slot++;
            fn_8014EFB8_pos(lbl_8036A838 - hw, lbl_8036A838 - hh, lbl_8036A838);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A838, lbl_8036A838);
            fn_8014EFB8_pos(lbl_8036A838 + hw, lbl_8036A838 - hh, lbl_8036A838);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A844, lbl_8036A838);
            fn_8014EFB8_pos(lbl_8036A838 + hw, lbl_8036A838 + hh, lbl_8036A838);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A844, lbl_8036A844);
            fn_8014EFB8_pos(lbl_8036A838 - hw, lbl_8036A838 + hh, lbl_8036A838);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A838, lbl_8036A844);
        }
        break;
    default:
        /* one matrix per sprite, sprites keep the view orientation */
        for (i = 0; i < *(u16 *)(renderFlags + 0x1E); i++, sprite += 0x2C) {
            if (sprite[0x28] == 0 || lbl_8036A838 == *(f32 *)(sprite + 0x18))
                continue;
            if (remaining == 0) {
                slot = 0;
                p = sprite;
                for (n = 0; n + i < *(u16 *)(renderFlags + 0x1E) && n < 10; n++, p += 0x2C) {
                    if (p[0x28] == 0 || lbl_8036A838 == *(f32 *)(p + 0x18))
                        continue;
                    pos = *(SprVec *)p;
                    PSMTXTrans(tmp3, pos.x, pos.y, pos.z);
                    PSMTXConcat(model, tmp3, pos3);
                    PSMTXTrans(tmp3, pos3[0][3], pos3[1][3], pos3[2][3]);
                    PSMTXConcat(tmp3, view, pos3);
                    PSMTXConcat(fn_80067FDC(), pos3, pos3);
                    if (lbl_8036A838 != *(f32 *)(p + 0x24)) {
                        PSMTXRotRad(tmp3, 'z', lbl_8036A818 * *(f32 *)(p + 0x24));
                        PSMTXConcat(pos3, tmp3, pos3);
                    }
                    GXLoadPosMtxImm(pos3, lbl_802939F0[slot]);
                    slot++;
                }
                remaining = slot;
                slot = 0;
            }
            GXSetCurrentMtx(lbl_802939F0[slot]);
            if (hasEffects) {
                v0 = *(f32 *)(effect + 0x18);
                v1 = *(f32 *)(effect + 0x8);
                v2 = *(f32 *)(effect + 0xC);
                v3 = *(f32 *)(effect + 0x10);
                v4 = *(f32 *)(effect + 0x14);
                anim = *(u8 **)geometry;
                if (anim != 0) {
                    factor = (f32)*(s32 *)(geometry + 0x18) * *(f32 *)(sprite + 0x18);
                    if (*(u32 *)(anim + 0x14) != 0)
                        v0 = fn_80064164(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0xC) != 0)
                        v1 = fn_8006469C(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0x10) != 0)
                        v2 = fn_80064400(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0x18) != 0)
                        v3 = fn_80063EC8(geometry, *(s16 *)(renderFlags + 0xA), factor);
                    if (*(u32 *)(anim + 0x1C) != 0)
                        v4 = fn_80063C2C(geometry, *(s16 *)(renderFlags + 0xA), factor);
                }
                PSMTXIdentity(tex3);
                if (lbl_8036A838 != v0) {
                    PSMTXTrans(texTrans3, lbl_8036A83C, lbl_8036A83C, lbl_8036A838);
                    PSMTXRotRad(texRot3, 'z', lbl_8036A818 * -v0);
                    PSMTXConcat(texRot3, texTrans3, texRot3);
                    PSMTXTrans(texTrans3, lbl_8036A840, lbl_8036A840, lbl_8036A838);
                    PSMTXConcat(texTrans3, texRot3, tex3);
                }
                if (lbl_8036A844 != v3 || lbl_8036A844 != v4) {
                    PSMTXTrans(texTrans3, lbl_8036A838, lbl_8036A848, lbl_8036A838);
                    PSMTXScale(texScale3, v3, v4, lbl_8036A844);
                    PSMTXConcat(texScale3, texTrans3, texScale3);
                    PSMTXTrans(texTrans3, lbl_8036A838, lbl_8036A844, lbl_8036A838);
                    PSMTXConcat(texTrans3, texScale3, texScale3);
                    PSMTXConcat(texScale3, tex3, tex3);
                }
                if (lbl_8036A838 != v1 || lbl_8036A838 != v2) {
                    PSMTXTrans(texTrans3, v1, -v2, 0.0f);
                    PSMTXConcat(texTrans3, tex3, tex3);
                }
                GXLoadTexMtxImm(tex3, 0x1E, 1);
            }
            hh = *(f32 *)(sprite + 0x20) * lbl_8036A840;
            hw = *(f32 *)(sprite + 0x1C) * lbl_8036A840;
            GXBegin(0x80, 0, 4);
            remaining--;
            slot++;
            fn_8014EFB8_pos(lbl_8036A838 - hw, lbl_8036A838 - hh, lbl_8036A838);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A838, lbl_8036A838);
            fn_8014EFB8_pos(lbl_8036A838 + hw, lbl_8036A838 - hh, lbl_8036A838);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A844, lbl_8036A838);
            fn_8014EFB8_pos(lbl_8036A838 + hw, lbl_8036A838 + hh, lbl_8036A838);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A844, lbl_8036A844);
            fn_8014EFB8_pos(lbl_8036A838 - hw, lbl_8036A838 + hh, lbl_8036A838);
            fn_8014EFB8_color(sprite[0x29], sprite[0x2A], sprite[0x2B], sprite[0x28]);
            fn_8014EFB8_tex(lbl_8036A838, lbl_8036A844);
        }
    }
}

static inline void fn_801502EC_color(const u8 r, const u8 g, const u8 b, const u8 a)
{
    *(volatile u8 *)0xCC008000 = r;
    *(volatile u8 *)0xCC008000 = g;
    *(volatile u8 *)0xCC008000 = b;
    *(volatile u8 *)0xCC008000 = a;
}

void fn_801502EC(void *arg0, void *arg1, void *arg2, void *arg3) {
    void GXSetCullMode(s32);
    void GXClearVtxDesc(void);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetVtxDesc(s32, s32);
    void fn_8006ECCC(void *, void *, u16);
    void GXLoadTexObj(void *, s32);
    void GXSetNumTexGens(s32);
    void GXSetNumTevStages(s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetTevOp(s32, s32);
    void GXEnableTexOffsets(s32, s32, s32);
    void GXBegin(s32, s32, s32);
    void GXSetPointSize(u8, s32);
    extern f32 lbl_8036A820;
    extern const f32 lbl_8036A838;
    u8 texObj[0x20];
    u8 *emitter = arg0;
    u8 *p = arg1;
    u8 *desc = arg2;
    u8 *cur;
    s32 i;

    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    if (desc[6] != 0) {
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fn_8006ECCC(arg3, texObj, *(u16 *)(*(u8 **)(desc + 0x14) + 4));
        GXLoadTexObj(texObj, 0);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        GXEnableTexOffsets(0, 0, 1);
        for (i = 0; i < *(u16 *)(emitter + 0x1E); i++) {
            cur = p;
            p += 0x2C;
            if (cur[0x28]) {
                GXSetPointSize(lbl_8036A820 * *(f32 *)(cur + 0x1C), 5);
                GXBegin(0xB8, 0, 1);
                fn_8014EFB8_pos(*(f32 *)(cur + 0), *(f32 *)(cur + 4), *(f32 *)(cur + 8));
                fn_801502EC_color(cur[0x29], cur[0x2A], cur[0x2B], cur[0x28]);
                fn_8014EFB8_tex(lbl_8036A838, lbl_8036A838);
            }
        }
    } else {
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
        for (i = 0; i < *(u16 *)(emitter + 0x1E); i++) {
            desc = p;
            p += 0x2C;
            if (desc[0x28]) {
                GXSetPointSize(lbl_8036A820 * *(f32 *)(desc + 0x1C), 5);
                GXBegin(0xB8, 0, 1);
                fn_8014EFB8_pos(*(f32 *)(desc + 0), *(f32 *)(desc + 4), *(f32 *)(desc + 8));
                fn_801502EC_color(desc[0x29], desc[0x2A], desc[0x2B], desc[0x28]);
            }
        }
    }
}

void fn_801505A8(void *arg0,void *arg1);


s32 fn_801506AC(void *arg0);
#pragma use_lmw_stmw on
void fn_80150F38(void *arg0);

void fn_80150FEC(void *arg0);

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
