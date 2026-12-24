// Segment 0x80007898-0x80008b94 of fepor unit text_80006AF4 (tools/carve.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
#include "process.h"
#if TARGET_PC /* draw node +0x1C / +0x20: 32-bit slots (callback, its argument) */
#define FE9_NODE_CB(node) (*(fe9_anyfn<void> *)((u8 *)(node) + 0x1C))((node)->flags, fe9_p32(*(u32 *)((u8 *)(node) + 0x20)), (void *)((u8 *)(node) + 0x24), (void *)((u8 *)(node) + 0x44), (u8)(node)->x12)
#endif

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

/* Checksum of 28 words: hand-written asm (r11/r12, no frame). */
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


void fn_800072B0(u8 *a, u8 *b, u8 *c, u8 *d);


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
#pragma use_lmw_stmw on
#pragma global_optimizer off
static inline void *FindCached_80007898(void *self) {
    extern void *lbl_80367140;
    s32 fn_80006264(void*, void*, u32);
    void *node;
    void *prev;
    prev = 0;
    node = *(void **)((u8 *)self + 0xC);
    while (node) {
        if (*(u32 *)((u8 *)node + 8) == *(u32 *)((u8 *)self + 0x18) &&
            fn_80006264((u8 *)node + 0x10, (u8 *)self + 0x20, 0x70) == 0) {
            if (*(void **)((u8 *)lbl_80367140 + 0xC) == node) return node;
            if (prev != 0) {
                *(void **)prev = *(void **)node;
            }
            *(void **)node = *(void **)((u8 *)lbl_80367140 + 0xC);
            *(void **)((u8 *)lbl_80367140 + 0xC) = node;
            return node;
        }
        prev = node;
        node = *(void **)node;
    }
    return 0;
}
void fn_80007898(u8 arg0) {
    extern void *lbl_80367140;
    extern f32 lbl_80368B98;
    extern f32 lbl_80368B94;
    extern char lbl_80267C70[];
    s32 fn_80006AF4(void *);
    s32 fn_80006264(void*, void*, u32);
    void fn_800062CC(void *, void *, s32);
#if TARGET_PC
    void OSPanic(const char *, int, const char *, ...);
#else
    void OSPanic(char *, ...);
#endif
    u8 *fn_8018D900(s32);

    void *prev;
    void *node;
    void *self;
    s32 size;

    if (*(u8 *)((u8 *)lbl_80367140 + 0xA8) == 2) {
        s32 tmp;
        tmp = fn_80006AF4((u8 *)lbl_80367140 + 0x20);
        *(s32 *)((u8 *)lbl_80367140 + 0x18) = tmp;
        node = FindCached_80007898(lbl_80367140);
        if (node == 0) {
            void *ctx;
            void *entry;
            ctx = lbl_80367140;
            entry = *(void **)((u8 *)ctx + 8);
            *(void **)((u8 *)ctx + 8) = (u8 *)entry + 0x80;
            *(void **)entry = *(void **)((u8 *)lbl_80367140 + 0xC);
            *(void **)((u8 *)lbl_80367140 + 0xC) = entry;
            *(s32 *)((u8 *)entry + 4) = 0;
            *(s16 *)((u8 *)entry + 0xC) = -1;
            *(s32 *)((u8 *)entry + 8) = *(s32 *)((u8 *)lbl_80367140 + 0x18);
            fn_800062CC((u8 *)entry + 0x10, (u8 *)lbl_80367140 + 0x20, 0x70);
            (*(s16 *)((u8 *)lbl_80367140 + 0x90))++;
        }
        *(u8 *)((u8 *)lbl_80367140 + 0xA8) = 3;
    }
    {
        u32 type;
        register void *entry;
        void *ctx;
        s32 neg1;
        f32 ftmp;
        type = arg0;
        switch (type) {
        case 1:
        case 4:
            size = 0x30;
            break;
        case 2:
            size = 0x50;
            break;
        case 3:
            size = 0x5C;
            break;
        case 5:
        case 6:
        case 7:
        case 10:
            size = 0x28;
            break;
        case 9:
            size = 0x38;
            break;
        case 11:
            size = 0x18;
            break;
        default:
            OSPanic(lbl_80267C70 + 0x1A, 0x54B, lbl_80267C70 + 0x23);
        }
        ftmp = lbl_80368B98;
        entry = *(void **)((u8 *)lbl_80367140 + 8);
        *(void **)((u8 *)lbl_80367140 + 8) = (u8 *)entry + size;
        *(u8 *)((u8 *)entry + 4) = arg0;
        *(u8 *)((u8 *)entry + 5) = size;
        *(f32 *)((u8 *)entry + 8) = ftmp;
        *(s32 *)((u8 *)entry + 0xC) = -1;
        *(void **)entry = *(void **)((u8 *)*(void **)((u8 *)lbl_80367140 + 0xC) + 4);
        *(void **)((u8 *)*(void **)((u8 *)lbl_80367140 + 0xC) + 4) = entry;
#if TARGET_PC   /* 16:9: which picture edge this element belongs to (free byte +6; WIDESCREEN.md) */
        fe9_wide_node_new((u8 *)entry);
#endif
        switch (type) {
        case 5:
        case 6:
        case 7:
        case 10: {
            void *e;
            u8 *p;
            f32 f1 = lbl_80368B94;
            f32 f0 = lbl_80368B98;
            e = *(void **)((u8 *)*(void **)((u8 *)lbl_80367140 + 0xC) + 4);
            *(f32 *)((u8 *)e + 0x1C) = f1;
            *(f32 *)((u8 *)e + 0x20) = f0;
            *(s16 *)((u8 *)e + 0x24) = 0;
            *(s16 *)((u8 *)e + 0x26) = 0;
            p = fn_8018D900(1);
            *(u8 *)((u8 *)e + 0x18) = p[0];
            *(u8 *)((u8 *)e + 0x19) = p[1];
            *(u8 *)((u8 *)e + 0x1A) = p[2];
            *(u8 *)((u8 *)e + 0x1B) = p[3];
            break;
        }
        }
    }
}

#pragma global_optimizer on
typedef struct {
    u8 *next;          /* 0x00 */
    void *res;         /* 0x04 */
    u8 pad8[4];
    s16 mtx;           /* 0x0C */
    u8 padE[2];
    u16 flags;         /* 0x10 */
    u8 x12, x13, x14;  /* 0x12..0x14 */
} DrawPrim;

static inline void DrawPrim_Setup2D(void)
{
    void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    void GXSetProjection(void *, s32);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    f32 m[4][4];
    C_MTXOrtho(m, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -1000.0f);
    GXSetProjection(m, 1);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetNumTevStages(1);
}

static inline void DrawPrim_SetOpaque(void)
{
    void GXSetZMode(s32, s32, s32);
    void GXSetZCompLoc(s32);
    void GXSetAlphaCompare(s32, s32, s32, s32, s32);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
}

static inline void DrawPrim_SetTranslucent(void)
{
    void GXSetZMode(s32, s32, s32);
    void GXSetZCompLoc(s32);
    void GXSetAlphaCompare(s32, s32, s32, s32, s32);
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
}

typedef void (*DrawPrimCallback)(u32, void *, void *, void *, u8);

/* Draws the primitive at *cursor (scissor restore, callbacks, matrices). */
#if TARGET_PC /* the callbacks: 32-bit slots, game function addresses (FE9_NODE_CB); fe9_prim: the
   function's lbl_80367140 (a macro body is outside the scope host_tu renames conflicting externs in) */
#define DRAW_PRIM_BODY()                                                                   \
    GXGetScissor(&curLeft, &curTop, &curWidth, &curHeight);                                \
    if (left != curLeft || top != curTop || width != curWidth || height != curHeight) {    \
        GXSetScissor(left, top, width, height);                                            \
    }                                                                                      \
    node = *cursor;                                                                        \
    if (node->flags & 0x1000) {                                                            \
        FE9_NODE_CB(node); \
    } else {                                                                               \
        fn_80009728(node->flags, (u8 *)node + 0x24, (u8 *)node + 0x44, node->x12);         \
    }                                                                                      \
    if ((*cursor)->mtx < 0) {                                                              \
        walker = cursor;                                                                   \
        \
        j = 0;                                                                             \
        while (*walker != 0 && j < 10) {                                                   \
            if ((*walker)->flags & 0x400) {                                                \
                (*walker)->mtx = lbl_802837B0[j];                                          \
                GXLoadPosMtxImm((u8 *)*walker + 0x50, lbl_802837B0[j]);                    \
                break;                                                                     \
            }                                                                              \
            (*walker)->mtx = lbl_802837B0[j];                                              \
            GXLoadPosMtxImm((u8 *)*walker + 0x50, lbl_802837B0[j]);                        \
            walker++;                                                                      \
            j++;                                                                           \
        }                                                                                  \
    }                                                                                      \
    GXSetCurrentMtx((*cursor)->mtx);                                                       \
    node = *cursor;                                                                        \
    if (node->flags & 0x2000) {                                                            \
        FE9_NODE_CB(node); \
    }                                                                                      \
    alpha = fe9_prim[0xA9];                                                            \
    if (alpha == 0xFF || ((*cursor)->flags & 0x400)) {                                     \
        fn_80009008((*cursor)->res, (*cursor)->x13, (*cursor)->x14);                       \
    } else if (alpha != 0) {                                                               \
        node = *cursor;                                                                    \
        fn_80009008(node->res, (u8)((s32)(alpha * node->x13) >> 8), node->x14);            \
    }                                                                                      \
    node = *cursor;                                                                        \
    if (node->flags & 0x4000) {                                                            \
        FE9_NODE_CB(node); \
    }                                                                                      \
    flags = (*cursor)->flags;                                                              \
    if (flags & 0x400) {                                                                   \
        if (!(flags & 0xF0)) {                                                             \
            DrawPrim_SetOpaque();                                                          \
        } else {                                                                           \
            DrawPrim_SetTranslucent();                                                     \
        }                                                                                  \
        DrawPrim_Setup2D();                                                                \
    }
#else
#define DRAW_PRIM_BODY()                                                                   \
    GXGetScissor(&curLeft, &curTop, &curWidth, &curHeight);                                \
    if (left != curLeft || top != curTop || width != curWidth || height != curHeight) {    \
        GXSetScissor(left, top, width, height);                                            \
    }                                                                                      \
    node = *cursor;                                                                        \
    if (node->flags & 0x1000) {                                                            \
        (*(DrawPrimCallback *)((u8 *)node + 0x1C))(node->flags, *(void **)((u8 *)node + 0x20), (u8 *)node + 0x24, (u8 *)node + 0x44, node->x12); \
    } else {                                                                               \
        fn_80009728(node->flags, (u8 *)node + 0x24, (u8 *)node + 0x44, node->x12);         \
    }                                                                                      \
    if ((*cursor)->mtx < 0) {                                                              \
        walker = cursor;                                                                   \
        \
        j = 0;                                                                             \
        while (*walker != 0 && j < 10) {                                                   \
            if ((*walker)->flags & 0x400) {                                                \
                (*walker)->mtx = lbl_802837B0[j];                                          \
                GXLoadPosMtxImm((u8 *)*walker + 0x50, lbl_802837B0[j]);                    \
                break;                                                                     \
            }                                                                              \
            (*walker)->mtx = lbl_802837B0[j];                                              \
            GXLoadPosMtxImm((u8 *)*walker + 0x50, lbl_802837B0[j]);                        \
            walker++;                                                                      \
            j++;                                                                           \
        }                                                                                  \
    }                                                                                      \
    GXSetCurrentMtx((*cursor)->mtx);                                                       \
    node = *cursor;                                                                        \
    if (node->flags & 0x2000) {                                                            \
        (*(DrawPrimCallback *)((u8 *)node + 0x1C))(node->flags, *(void **)((u8 *)node + 0x20), (u8 *)node + 0x24, (u8 *)node + 0x44, node->x12); \
    }                                                                                      \
    alpha = lbl_80367140[0xA9];                                                            \
    if (alpha == 0xFF || ((*cursor)->flags & 0x400)) {                                     \
        fn_80009008((*cursor)->res, (*cursor)->x13, (*cursor)->x14);                       \
    } else if (alpha != 0) {                                                               \
        node = *cursor;                                                                    \
        fn_80009008(node->res, (u8)((s32)(alpha * node->x13) >> 8), node->x14);            \
    }                                                                                      \
    node = *cursor;                                                                        \
    if (node->flags & 0x4000) {                                                            \
        (*(DrawPrimCallback *)((u8 *)node + 0x1C))(node->flags, *(void **)((u8 *)node + 0x20), (u8 *)node + 0x24, (u8 *)node + 0x44, node->x12); \
    }                                                                                      \
    flags = (*cursor)->flags;                                                              \
    if (flags & 0x400) {                                                                   \
        if (!(flags & 0xF0)) {                                                             \
            DrawPrim_SetOpaque();                                                          \
        } else {                                                                           \
            DrawPrim_SetTranslucent();                                                     \
        }                                                                                  \
        DrawPrim_Setup2D();                                                                \
    }
#endif

void fn_80007B04(void)
{
    extern u8 *lbl_80367140;
    extern s16 lbl_802837B0[];
    u32 OSGetTick(void);
    void GXSetViewport(f32, f32, f32, f32, f32, f32);
    void GXSetScissor(u32, u32, u32, u32);
    void GXLoadPosMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void GXGetScissor(u32 *, u32 *, u32 *, u32 *);
    void fn_80009728(u32, void *, void *, s32);
    void fn_80009008(void *, u8, u8);

    u32 left, top, width, height;
    u32 curLeft, curTop, curWidth, curHeight;
    DrawPrim *node, *a, *b;
#if TARGET_PC
    /* the sorted draw list is allocated from the primitive arena with 4-byte entries (bump
       pointer +8 advances by count + 1 words); 8-byte entries overran it (chapter bases with many
       sprites: garbage node in the depth sort) */
    ptr32<DrawPrim> *items, *cursor, *walker;
#else
    DrawPrim **items, **cursor, **walker;
#endif
    u32 flags, alpha;
    u8 changed;
    s32 j, k;
    u8 *prim;
#if TARGET_PC
    u8 *const fe9_prim = lbl_80367140;
#endif

    *(u32 *)(lbl_80367140 + 0xA4) = OSGetTick();
    DrawPrim_Setup2D();

#if TARGET_PC
    items = (ptr32<DrawPrim> *)fe9_p32(*(u32 *)(lbl_80367140 + 8));
    *(u32 *)(lbl_80367140 + 8) = fe9_c32(items + (*(s16 *)(lbl_80367140 + 0x90) + 1));
#else
    items = *(DrawPrim ***)(lbl_80367140 + 8);
    *(DrawPrim ***)(lbl_80367140 + 8) = items + (*(s16 *)(lbl_80367140 + 0x90) + 1);
#endif
    cursor = items;
    changed = 1;
    for (node = *(DrawPrim **)(lbl_80367140 + 0xC); node != 0; node = (DrawPrim *)node->next) {
        *cursor++ = node;
        flags = node->flags;
        if ((flags & 0xF0) == 0) {
            if (flags & 0x800)
                *(f32 *)((u8 *)node + 0x18) = 2000.0f;
            else
                *(f32 *)((u8 *)node + 0x18) = 2001.0f;
        } else if (flags & 0x800) {
            *(f32 *)((u8 *)node + 0x18) += 1000.0f;
        }
    }
#if TARGET_PC
    /* the base -> chapter transition (C22 / C23 bases) left the count at several hundred with
       ~40 linked nodes; the console sorts stale but readable arena words there, the host read
       garbage pointers: sort and draw the nodes actually in the list */
    if (cursor - items < *(s16 *)(lbl_80367140 + 0x90)) *(s16 *)(lbl_80367140 + 0x90) = (s16)(cursor - items);
#endif

    while (changed) {
        changed = 0;
        cursor = items;
        for (k = 0; k < *(s16 *)(lbl_80367140 + 0x90) - 1; cursor++, k++) {
            a = cursor[0];
            b = cursor[1];
            if (*(f32 *)((u8 *)a + 0x18) < *(f32 *)((u8 *)b + 0x18)) {
                cursor[0] = b;
                changed = 1;
                cursor[1] = a;
            }
        }
    }

    items[*(s16 *)(lbl_80367140 + 0x90)] = 0;
    cursor = items;
    GXGetScissor(&left, &top, &width, &height);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, *(f32 *)(lbl_80367140 + 0x9C), *(f32 *)(lbl_80367140 + 0xA0));
    DrawPrim_SetOpaque();
    while (*cursor != 0) {
        flags = (*cursor)->flags;
        if (flags & 0xF0) goto pass3;
        if (flags & 0x800) goto pass2;
        DRAW_PRIM_BODY()
        cursor++;
    }
pass2:
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, *(f32 *)(lbl_80367140 + 0x94), *(f32 *)(lbl_80367140 + 0x98));
    while (*cursor != 0) {
        if ((*cursor)->flags & 0xF0) goto pass3;
        DRAW_PRIM_BODY()
        cursor++;
    }
pass3:
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, *(f32 *)(lbl_80367140 + 0x94), *(f32 *)(lbl_80367140 + 0x98));
    DrawPrim_SetTranslucent();
    while (*cursor != 0) {
        if (!((*cursor)->flags & 0x800)) goto pass4;
        DRAW_PRIM_BODY()
        cursor++;
    }
pass4:
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, *(f32 *)(lbl_80367140 + 0x9C), *(f32 *)(lbl_80367140 + 0xA0));
    while (*cursor != 0) {
        DRAW_PRIM_BODY()
        cursor++;
    }
    prim = lbl_80367140;
    *(u32 *)(prim + 0xA4) = OSGetTick() - *(u32 *)(prim + 0xA4);
    lbl_80367140[0xA9] = 0xFF;
}

#pragma global_optimizer on
void fn_80008B94(void);


void fn_80008C24(void *arg0, void *arg1, u8 *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma use_lmw_stmw on
void fn_80009008(void *list, s32 a, s32 b);

void fn_80009728(u32 arg0, void *arg1, s32 arg2, s32 arg3);
#pragma scheduling off
#pragma scheduling reset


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


void fn_8000A03C(void *arg0, void *arg1, s8 arg2, u32 arg3);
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


void fn_8000A454(void *arg0, s32 *arg1, s32 *arg2);


void fn_8000A860(s32, s32, s32);


s32 fn_8000A930(void *arg0);
#pragma peephole on
