#include "m2c_prelude.h"

typedef f32 Mtx[3][4];
typedef struct { u8 b[0x20]; } TexObj;
void C_MTXLightOrtho(Mtx, f32, f32, f32, f32, f32, f32, f32, f32);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXIdentity(Mtx);
void PSMTXConcat(Mtx, Mtx, Mtx);
void fn_8006A384(Mtx);
s32 fn_80069EA8(void);
s32 fn_80069DBC(void);
s32 fn_80069E18(void);
s32 fn_80069D58(void);
void GXLoadTexObj(void *, s32);
void GXLoadTexMtxImm(Mtx, s32, s32);
void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetTevColorIn(s32, s32, s32, s32, s32);
void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
void GXSetTevKColor(s32, u32 *);
void GXSetTevKColorSel(s32, s32);
extern TexObj lbl_8031FFD0[];
extern s32 lbl_8036785C;
extern u8 lbl_80367289;
extern u32 lbl_80369D20;
void fn_800C15A8(void) {
    Mtx tr, lo, m;
    s32 stage, coord, map, mtx;
    C_MTXLightOrtho(lo, 64.0f, -64.0f, -64.0f, 64.0f, 0.5f, 0.5f, 0.5f, 0.5f);
    PSMTXTrans(tr, -63.0f, -63.0f, 0.0f);
    PSMTXIdentity(m);
    PSMTXConcat(tr, m, m);
    PSMTXConcat(lo, m, m);
    stage = fn_80069EA8();
    coord = fn_80069DBC();
    map = fn_80069E18();
    GXLoadTexObj(&lbl_8031FFD0[lbl_8036785C], map);
    mtx = fn_80069D58();
    GXLoadTexMtxImm(m, mtx, 1);
    GXSetTexCoordGen2(coord, 1, 0, mtx, 0, 0x7d);
    GXSetTevOrder(stage, coord, map, 0xff);
    GXSetTevColorIn(stage, 0xf, 0, 8, 0xf);
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(stage, 7, 7, 7, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
}
s32 fn_800C1730(void) {
    Mtx tr, lo, m;
    s32 stage, coord, map, mtx;
    u32 col;
    if ((s32)lbl_80367289 == 0) return 0;
    C_MTXLightOrtho(lo, 64.0f, -64.0f, -64.0f, 64.0f, 0.5f, 0.5f, 0.5f, 0.5f);
    PSMTXTrans(tr, -63.0f, -63.0f, 0.0f);
    fn_8006A384(m);
    PSMTXConcat(tr, m, m);
    PSMTXConcat(lo, m, m);
    stage = fn_80069EA8();
    coord = fn_80069DBC();
    map = fn_80069E18();
    mtx = fn_80069D58();
    GXLoadTexObj(&lbl_8031FFD0[lbl_8036785C], map);
    GXLoadTexMtxImm(m, mtx, 1);
    GXSetTexCoordGen2(coord, 1, 0, mtx, 0, 0x7d);
    GXSetTevOrder(stage, coord, map, 4);
    switch (lbl_80367289) {
    case 1:
        GXSetTevColorIn(stage, 0xf, 0, 8, 0xf);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        break;
    case 2:
        GXSetTevColorIn(stage, 0xd, 0xf, 8, 0);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        break;
    case 3:
        col = lbl_80369D20;
        GXSetTevKColor(3, &col);
        GXSetTevKColorSel(stage, 0xf);
        GXSetTevColorIn(stage, 0, 0xe, 8, 0);
        GXSetTevColorOp(stage, 0, 0, 3, 1, 0);
        break;
    }
    GXSetTevAlphaIn(stage, 7, 7, 7, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    return 1;
}

/* in fn_800C15A8.c */
