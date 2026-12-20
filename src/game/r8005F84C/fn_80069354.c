#include <dolphin/gx.h>
#include <dolphin/mtx.h>

#pragma use_lmw_stmw on
/* fn_80069354 (GMaterial.c): sets up one texture map of a material: allocates a TEV stage,
 * a tex map and a tex coord (asserting the per-material limits), builds the texture matrix
 * from the map's rotation / scale / translation (animated by the model's texture SRT tracks
 * when present: fn_80063C2C..fn_8006469C) or uses the identity coordinates, loads the
 * texture (re-initialised with repeat wrap for flag 0x20, with its palette when it has one) and the
 * TEV order. */

typedef struct TexMapInfo {
    u16 flags;      /* 1: no matrix without animation, 0x20: force repeat wrap */
    u8 pad2[2];
    u16 tex;        /* 0x04 */
    u8 pad6[2];
    f32 transX;     /* 0x08 */
    f32 transY;     /* 0x0C */
    f32 scaleX;     /* 0x10 */
    f32 scaleY;     /* 0x14 */
    f32 rot;        /* 0x18 */
} TexMapInfo;

typedef struct TexEntry {
    void *image;
    void *tlut;
} TexEntry;

typedef struct TexSet {
    u8 pad0[8];
    TexEntry *entries;
} TexSet;

typedef struct SRTTracks {
    u8 pad0[0xC];
    void *transX;   /* 0x0C */
    void *transY;   /* 0x10 */
    void *rot;      /* 0x14 */
    void *scaleX;   /* 0x18 */
    void *scaleY;   /* 0x1C */
} SRTTracks;

typedef struct AnimState {
    u8 pad0[0x58];
    f32 frame;
} AnimState;

typedef struct AnimKey {
    u8 pad0[0xA];
    s16 index;
} AnimKey;

/* GX resource IDs handed out per material (pooled at lbl_80285E88) */
static s32 sTev[16] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
};
static s32 sMap[8] = {
    0, 1, 2, 3, 4, 5, 6, 7,
};
static s32 sCoord[8] = {
    0, 1, 2, 3, 4, 5, 6, 7,
};
static s32 sMtx[10] = {
    0x1E, 0x21, 0x24, 0x27, 0x2A, 0x2D, 0x30, 0x33, 0x36, 0x39,
};

f32 fn_80063C2C(SRTTracks **, s32, f32);
f32 fn_80063EC8(SRTTracks **, s32, f32);
f32 fn_80064164(SRTTracks **, s32, f32);
f32 fn_80064400(SRTTracks **, s32, f32);
f32 fn_8006469C(SRTTracks **, s32, f32);
void fn_8006DA64(const char *file, s32 line, const char *msg);
void fn_8006EBC4(TexSet *, GXTexObj *, GXTlutObj *, s32, u16);
void fn_8006ECCC(TexSet *, GXTexObj *, u16);
extern u8 lbl_80367300;
extern u8 lbl_80367301;
extern u8 lbl_80367302;
extern u8 lbl_80367303;

/* string pool of this unit (lbl_8026B7F8) */
static void StringPool_8026B7F8(const char **p) {
    *p = (const char *)sTev;
    *p = (const char *)sMap;
    *p = (const char *)sCoord;
    *p = (const char *)sMtx;
    *p = "";
    *p = "GMaterial.c";
    *p = "TexMap\x90\x94\x82\xaa" "8\x82\xf0\x89z\x82\xa6\x82\xdc\x82\xb5\x82\xbd";
    *p = "TexCoord\x90\x94\x82\xaa" "8\x82\xf0\x89z\x82\xa6\x82\xdc\x82\xb5\x82\xbd";
    *p = "TEV\x83X\x83" "e\x81[\x83W\x82\xaa" "16\x82\xf0\x89z\x82\xa6\x82\xdc\x82\xb5\x82\xbd";
    *p = "TexMtx\x90\x94\x82\xaa" "10\x82\xf0\x89z\x82\xa6\x82\xdc\x82\xb5\x82\xbd";
}

static inline s32 AllocTexMap(void) {
    if (lbl_80367301 >= 8) {
        fn_8006DA64("GMaterial.c", 0x4F, "TexMap\x90\x94\x82\xaa" "8\x82\xf0\x89z\x82\xa6\x82\xdc\x82\xb5\x82\xbd");
    }
    return sMap[lbl_80367301++];
}

static inline s32 AllocTexCoord(void) {
    if (lbl_80367302 >= 8) {
        fn_8006DA64("GMaterial.c", 0x70, "TexCoord\x90\x94\x82\xaa" "8\x82\xf0\x89z\x82\xa6\x82\xdc\x82\xb5\x82\xbd");
    }
    return sCoord[lbl_80367302++];
}

static inline s32 AllocTev(void) {
    if (lbl_80367300 >= 16) {
        fn_8006DA64("GMaterial.c", 0x2C, "TEV\x83X\x83" "e\x81[\x83W\x82\xaa" "16\x82\xf0\x89z\x82\xa6\x82\xdc\x82\xb5\x82\xbd");
    }
    return sTev[lbl_80367300++];
}

static inline s32 AllocTexMtx(void) {
    if (lbl_80367303 >= 0x3C) {
        fn_8006DA64("GMaterial.c", 0x96, "TexMtx\x90\x94\x82\xaa" "10\x82\xf0\x89z\x82\xa6\x82\xdc\x82\xb5\x82\xbd");
    }
    return sMtx[lbl_80367303++];
}

void fn_80069354(AnimState *anim, SRTTracks **srt, AnimKey *key, TexMapInfo *info, TexSet *texSet) {
    s32 mapId;
    s32 coordId;
    s32 tevId;
    GXTlutObj tlut;
    GXTexObj tex;
    Mtx s;
    Mtx r;
    Mtx t;
    Mtx m;
    f32 rot;
    f32 tx;
    f32 ty;
    f32 sx;
    f32 sy;
    SRTTracks *tr;
    s32 mtxId;

    fn_8006ECCC(texSet, &tex, info->tex);
    mapId = AllocTexMap();
    coordId = AllocTexCoord();
    tevId = AllocTev();
    if ((srt == NULL || *srt == NULL) && (info->flags & 1)) {
        GXSetTexCoordGen2(coordId, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    } else {
        rot = info->rot;
        tx = info->transX;
        ty = info->transY;
        sx = info->scaleX;
        sy = info->scaleY;
        if (srt != NULL) {
            tr = *srt;
            if (tr != NULL) {
                if (tr->rot != NULL) {
                    rot = fn_80064164(srt, key->index, anim->frame);
                }
                if (tr->transX != NULL) {
                    tx = fn_8006469C(srt, key->index, anim->frame);
                }
                if (tr->transY != NULL) {
                    ty = fn_80064400(srt, key->index, anim->frame);
                }
                if (tr->scaleX != NULL) {
                    sx = fn_80063EC8(srt, key->index, anim->frame);
                }
                if (tr->scaleY != NULL) {
                    sy = fn_80063C2C(srt, key->index, anim->frame);
                }
            }
        }
        PSMTXIdentity(m);
        if (0.0f != rot) {
            PSMTXTrans(t, -0.5f, -0.5f, 0.0f);
            PSMTXRotRad(r, 'z', 0.017453292f * -rot);
            PSMTXConcat(r, t, r);
            PSMTXTrans(t, 0.5f, 0.5f, 0.0f);
            PSMTXConcat(t, r, m);
        }
        if (1.0f != sx || 1.0f != sy) {
            PSMTXTrans(t, 0.0f, -1.0f, 0.0f);
            PSMTXScale(s, sx, sy, 1.0f);
            PSMTXConcat(s, t, s);
            PSMTXTrans(t, 0.0f, 1.0f, 0.0f);
            PSMTXConcat(t, s, s);
            PSMTXConcat(s, m, m);
        }
        if (0.0f != tx || 0.0f != ty) {
            PSMTXTrans(t, tx, -ty, 0.0f);
            PSMTXConcat(t, m, m);
        }
        mtxId = AllocTexMtx();
        GXLoadTexMtxImm(m, mtxId, GX_MTX2x4);
        GXSetTexCoordGen2(coordId, GX_TG_MTX2x4, GX_TG_TEX0, mtxId, GX_FALSE, GX_PTIDENTITY);
    }
    if (info->flags & 0x20) {
        GXInitTexObj(&tex, GXGetTexObjData(&tex), GXGetTexObjWidth(&tex), GXGetTexObjHeight(&tex),
                     GXGetTexObjFmt(&tex), GX_REPEAT, GX_REPEAT, GXGetTexObjMipMap(&tex));
    }
    {
        s32 texIdx = info->tex;
        if (texSet->entries[texIdx].tlut != NULL) {
            fn_8006EBC4(texSet, &tex, &tlut, 0, texIdx);
            GXLoadTlut(&tlut, 0);
        }
    }
    GXLoadTexObj(&tex, mapId);
    GXSetTevOrder(tevId, coordId, mapId, GX_COLOR0A0);
    GXSetTevOp(tevId, GX_MODULATE);
}
#pragma use_lmw_stmw reset
