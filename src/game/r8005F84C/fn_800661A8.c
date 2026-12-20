#include "m2c_prelude.h"

/* wip draft (round 32 rewrite: real prototypes, struct views, real locals; the inlined callees written as static inlines:
   LoadLights = fn_80067058, SetFog = fog part of fn_80066D00, SetRenderMode = fn_80066D00 with a constant mode): fn_800661A8.
   Renders a scene: loads the lights and fog, then draws the scene's five layers (order 3, 0, 1, 2, 4) each with its
   render mode, and leaves fog off in render mode 5. Compiles with cflags_game and is EXACT (726 words). Round 32 finisher: the camera load inside the
   GXSetFog argument, and the layer loop as a macro over function-scope `i`/`node` (66 -> 31); the row pointer as a
   function-scope `GScene *s` stepped one list pointer per i (31 -> 0). */

typedef struct Vec { f32 x, y, z; } Vec;
typedef struct GXColor { u8 r, g, b, a; } GXColor;
typedef struct GXLightObj { u32 dummy[16]; } GXLightObj;
typedef struct GXFogAdjTable { u16 r[10]; } GXFogAdjTable;

/* light table entry, stride 0x2C (see fn_80066F64) */
typedef struct LightEntry {
    GXColor color0; /* 0x00 */
    GXColor color;  /* 0x04 */
    Vec pos;        /* 0x08 */
    Vec dir;        /* 0x14 */
    f32 refDist;    /* 0x20 */
    f32 unk24;
    f32 unk28;
} LightEntry;

typedef struct FogParam {
    u8 type;        /* 0: off, else index into lbl_80285E70 */
    u8 r, g, b;
    f32 start;
    f32 end;
} FogParam;

typedef struct GCamera {
    u8 pad0[0x24];
    u8 projection[0x80];    /* 0x24: GXInitFogAdjTable projection matrix */
    f32 view[3][4];         /* 0xA4 */
    u8 padD4[0xAC];
    f32 nearZ;              /* 0x180 */
    f32 farZ;               /* 0x184 */
} GCamera;

typedef struct DrawNode {
    struct DrawNode *next;
    u8 pad4[4];
    void (*draw)(void *arg);    /* 0x08 */
    void *arg;                  /* 0x0C */
} DrawNode;

/* scene: 5 layers of 5 draw lists */
typedef struct GScene {
    u8 pad0[0x11C];
    DrawNode *layers[5][5];     /* 0x11C */
} GScene;

void GXInitFogAdjTable(GXFogAdjTable *table, u16 width, void *projmtx);
void GXInitLightAttn(GXLightObj *lt, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void GXInitLightColor(GXLightObj *lt, GXColor color);
void GXInitLightDistAttn(GXLightObj *lt, f32 refDist, f32 refBrightness, s32 distFunc);
void GXInitLightPos(GXLightObj *lt, f32 x, f32 y, f32 z);
void GXInitLightSpot(GXLightObj *lt, f32 cutoff, s32 spotFunc);
void GXInitSpecularDir(GXLightObj *lt, f32 nx, f32 ny, f32 nz);
void GXLoadLightObjImm(GXLightObj *lt, u32 light);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetAlphaUpdate(u8 enable);
void GXSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 op);
void GXSetColorUpdate(u8 enable);
void GXSetCopyClear(GXColor clearColor, u32 clearZ);
void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXSetFogRangeAdj(u8 enable, u16 center, GXFogAdjTable *table);
void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);
void GXSetZCompLoc(u8 beforeTex);
void GXSetZMode(u8 compareEnable, s32 func, u8 updateEnable);
void PSMTXMultVec(void *m, Vec *src, Vec *dst);
void PSVECScale(Vec *src, Vec *dst, f32 scale);
void fn_80202A18(void *m, Vec *src, Vec *dst); /* PSMTXMultVecSR */
#if TARGET_PC
/* GXColor by value: a 4-byte struct leaves the upper half of the 64-bit register undefined, and
   the GX shims (port/dol-extra/gx_aurora.cpp colorArg) take a value whose upper half looks like a
   window address for a colour passed by address. Pass a zero-extended word of the colour's
   memory bytes (r, g, b, a) instead. */
static inline u64 fe9_colv(GXColor c) {
    return (u64)c.r | ((u64)c.g << 8) | ((u64)c.b << 16) | ((u64)c.a << 24);
}
#define GXSetFog(t, a, b, n, f, c) ((void (*)(s32, f32, f32, f32, f32, u64))GXSetFog)(t, a, b, n, f, fe9_colv(c))
#define GXInitLightColor(lt, c) ((void (*)(GXLightObj *, u64))GXInitLightColor)(lt, fe9_colv(c))
#define GXSetCopyClear(c, z) ((void (*)(u64, u32))GXSetCopyClear)(fe9_colv(c), z)
#endif
extern s32 lbl_80285E70[];          /* fog type per FogParam.type */
extern s8 lbl_80366DD0;             /* current render mode */
extern FogParam *lbl_80366DD4;
extern u8 lbl_80366DD8;             /* fog state: 6 = forced off, 8 = set */
extern LightEntry *lbl_80366DDC;
extern GCamera *lbl_803672F8;
extern const GXColor lbl_8036C440;  /* fog colour when off */
extern const GXColor lbl_8036C44C;  /* copy clear colour */

/* fn_80067058 */
static inline void LoadLights(void) {
    GXLightObj obj;
    Vec pos;
    Vec dir;
    LightEntry *light;
    s32 i;

    if ((light = lbl_80366DDC) != NULL) {
        for (i = 0; i < 8; i++, light++) {
            switch (i) {
            case 0:
            case 1:
                PSVECScale(&light->dir, &pos, -10000.0f);
                fn_80202A18(lbl_803672F8->view, &pos, &pos);
                GXInitLightPos(&obj, pos.x, pos.y, pos.z);
                GXInitLightDistAttn(&obj, 0.0f, 0.5f, 0);
                GXInitLightSpot(&obj, 30.0f, 0);
                break;
            case 2:
            case 3:
                fn_80202A18(lbl_803672F8->view, &light->dir, &dir);
                GXInitSpecularDir(&obj, dir.x, dir.y, dir.z);
                GXInitLightDistAttn(&obj, 0.0f, 0.5f, 0);
                GXInitLightSpot(&obj, 30.0f, 0);
                GXInitLightAttn(&obj, 0.0f, 0.0f, 1.0f, 64.0f, 0.0f, -63.0f);
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                PSMTXMultVec(lbl_803672F8->view, &light->pos, &pos);
                GXInitLightPos(&obj, pos.x, pos.y, pos.z);
                GXInitLightDistAttn(&obj, light->refDist, 0.5f, 2);
                GXInitLightSpot(&obj, 30.0f, 0);
                break;
            }
            GXInitLightColor(&obj, light->color);
            GXLoadLightObjImm(&obj, 1 << i);
        }
    }
}

/* fog part of fn_80066D00 */
static inline void SetFog(FogParam *fog) {
    GXFogAdjTable table;
    GCamera *cam;
    s32 type;

    type = fog->type;
    lbl_80366DD8 = 8;
    if (type == 0) {
        GXSetFog(0, 10.0f, 30.0f, 1.0f, 500.0f, lbl_8036C440);
        GXSetFogRangeAdj(0, 0, NULL);
    } else {
        GXColor color = { 0, 0, 0, 0xFF };
        color.r = fog->r;
        color.g = fog->g;
        color.b = fog->b;
        GXSetFog(lbl_80285E70[type], fog->start, fog->end, (cam = lbl_803672F8)->nearZ, cam->farZ, color);
        GXInitFogAdjTable(&table, 0x280, cam->projection);
        GXSetFogRangeAdj(1, 0x140, &table);
    }
}

/* fn_80066D00 */
static inline void SetRenderMode(s32 mode) {
    FogParam *fog;

    lbl_80366DD0 = mode;
    switch (mode) {
    case 0:
    case 3:
        GXSetBlendMode(0, 1, 0, 7);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(0, 0, 1, 7, 0);
        GXSetZMode(1, 3, 1);
        break;
    case 1:
        GXSetBlendMode(0, 4, 5, 7);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(1, 3, 1);
        break;
    case 2:
    case 4:
        GXSetBlendMode(1, 4, 5, 7);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(4, 0, 1, 0, 0);
        GXSetZMode(1, 3, 0);
        break;
    case 5:
        GXSetAlphaCompare(7, 0, 1, 7, 0);
        GXSetZMode(1, 3, 0);
        break;
    }
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    GXSetTevSwapMode(0, 0, 0);
    fog = lbl_80366DD4;
    if (lbl_80366DD8 != 6) {
        SetFog(fog);
    }
}

static inline void SetFogOff(void) {
    lbl_80366DD8 = 6;
    GXSetFog(0, 10.0f, 30.0f, 1.0f, 500.0f, lbl_8036C440);
    GXSetFogRangeAdj(0, 0, NULL);
}

/* draws the five lists of a layer; i, node and s are fn_800661A8's locals. s walks the scene one list
   pointer at a time (s->layers[layer][0] == scene->layers[layer][i]): the original's row pointer starts as a
   plain copy of scene (`mr`) and is a real local, coloured before node. */
#if TARGET_PC /* one 32-bit list pointer per step (layers are ptr32 slots; DrawNode ** stepped 8 bytes) */
#define DrawLayer(scene, layer) do { \
    for (i = 0, s = (scene); i < 5; i++, s = (GScene *)((u8 *)s + 4)) { \
        for (node = s->layers[layer][0]; node != NULL; node = node->next) { \
            node->draw(node->arg); \
        } \
    } \
} while (0)
#else
#define DrawLayer(scene, layer) do { \
    for (i = 0, s = (scene); i < 5; i++, s = (GScene *)((DrawNode **)s + 1)) { \
        for (node = s->layers[layer][0]; node != NULL; node = node->next) { \
            node->draw(node->arg); \
        } \
    } \
} while (0)
#endif

void fn_800661A8(GScene *scene) {
    s32 i;
    DrawNode *node;
    GScene *s;
    LoadLights();
    SetFog(lbl_80366DD4);
    GXSetCopyClear(lbl_8036C44C, 0xFFFFFF);

    SetRenderMode(3);
    DrawLayer(scene, 3);
    SetRenderMode(0);
    DrawLayer(scene, 0);
    SetRenderMode(1);
    DrawLayer(scene, 1);
    SetRenderMode(2);
    DrawLayer(scene, 2);
    SetRenderMode(4);
    DrawLayer(scene, 4);

    SetFogOff();
    SetRenderMode(5);
}
