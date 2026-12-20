// Cut from fepor-decomp unit auto__text_801EAA2C.c (tools/cut_fepor.py).
/* Functions from 0x801EAA2C to 0x801F18D4, found by decomp-toolkit. */
#include "common.h"


  void fn_800AA3C0(void);

typedef struct AramSlot {
    u8 unk_00[0x20];
    void *cbArg;              /* 0x20 */
    void *cbData;             /* 0x24 */
    char name[0x2B];          /* 0x28 */
    u8 flags;                 /* 0x53 */
    u32 nameHash;             /* 0x54 */
    s32 tick;                 /* 0x58 */
    struct AramSlot *prev;    /* 0x5C */
    struct AramSlot *next;    /* 0x60 */
    s32 size;                 /* 0x64 */
    u32 addr;                 /* 0x68 */
} AramSlot;
typedef AramSlot AramAllocSlot;
static inline void *AramCache_InsertUsed(void *best, void *alloc_list) {
    void *insert_prev;
    void *iter;
    insert_prev = 0;
    iter = alloc_list;
    while (iter != 0) {
    if (insert_prev != 0) {
        if (((AramAllocSlot *)best)->addr <= ((AramAllocSlot *)insert_prev)->addr) {
            goto ins_a;
        }
    }
    if (iter == 0) {
        break;
    }
    if (((AramAllocSlot *)iter)->addr > ((AramAllocSlot *)best)->addr) {
        goto ins_d;
    }
ins_a:
    insert_prev = iter;
    iter = ((AramAllocSlot *)iter)->next;
    }
ins_d:
    ((AramAllocSlot *)best)->next = iter;
    ((AramAllocSlot *)best)->prev = insert_prev;
    if (iter != 0) {
        ((AramAllocSlot *)iter)->prev = best;
    }
    if (insert_prev != 0) {
        ((AramAllocSlot *)insert_prev)->next = best;
    }
    if (insert_prev != 0) return alloc_list;
    return best;
}
static inline void AramCache_ReplaceSlot(AramAllocSlot *cell, AramAllocSlot *best, u32 rem, s32 size) {
    extern void *lbl_803683C4;
    cell->size = rem;
    cell->addr = best->addr + size;
    cell->prev = best->prev;
    cell->next = best->next;
    if (cell->next) cell->next->prev = cell;
    if (cell->prev) cell->prev->next = cell;
    else lbl_803683C4 = cell;
}
static inline void *AramCache_UnlinkSlot(void *head, AramAllocSlot *node) {
    AramAllocSlot *prev;
    AramAllocSlot *next = node->next;
    if (next) next->prev = node->prev;
    prev = node->prev;
    if (prev) {
        prev->next = node->next;
        return head;
    }
    return node->next;
}
static inline void *AramCache_FindUnusedSlot(void *pool) {
    u8 *p = pool;
    s32 i;
    for (i = 255; i >= 0; i--, p += 0x6C) {
        if (*(s32 *)(p + 0x64) == 0) return p;
    }
    return 0;
}
static inline void Fx_801EDFCC_Body(void *p) {
    void fn_80146AF0(void);
    void fn_801487D0(void *, s32);
    void fn_8014876C(void *, s32, s32);
    s32 i;
    for (i = 0; i < 1; i++) {
        fn_80146AF0();
        fn_801487D0(p, 0x3E8);
        fn_8014876C(p, 0x64, 0x3E8);
    }
}

typedef struct CameraAnimVec { f32 x, y, z; } CameraAnimVec;
typedef struct CameraAnimState { CameraAnimVec eye, target; f32 zoom; } CameraAnimState;
typedef struct CameraAnimProc {
    u8 pad[0x34]; void *anim;
    CameraAnimState *prev, *current, *next, *future;
    u16 index, count, duration, elapsed;
} CameraAnimProc;

typedef struct String {
    u32 size;
    u32 cap;
    char *data;
} String;

typedef struct Unk5C {
    void *unk0;
    void *unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    u8 unk21;
    s16 unk22;
    s16 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4C;
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s32 unk58;
} Unk5C;

/* 0x6C-byte ARAM file-cache slot. */


static inline void AramCache_ClearUnusedSlots(void *pool) {
    s32 empty;
    u32 flags;
    AramSlot *scan;
    s32 j;
    scan = (AramSlot *)pool;
    empty = 0;
    for (j = 0; j < 256; scan++, j++) {
        flags = scan->flags;
        if (flags & 1) scan->flags = flags & ~1;
        else { scan->size = empty; scan->flags = empty; }
    }
}
static inline void AramCache_ClearAllSlots(void *pool) {
    AramSlot *scan;
    s32 j;
    scan = (AramSlot *)pool;
    for (j = 0; j < 256; scan++, j++) {
        scan->size = 0;
        scan->flags = 0;
    }
}
static inline void *AramFindFreeSlot(void) {
    extern u8 lbl_80332270[];
    u8 *slot = lbl_80332270;
    s32 i;
    for (i=255; i>=0; i--, slot+=0x6C) {
        if (*(s32 *)(slot+0x64) == 0) return slot;
    }
    return 0;
}

void fn_801EAA2C(s8 *arg0);


void fn_801EAA38(s32 arg0);


extern u16 lbl_8029A164[10];
s32 fn_801EAA88(void);


/* Create BMapAuxiliaryProc with name; child of parent if non-NULL. Requires units on list 5. */
void *fn_801EAABC(char *name, void *parent);
#pragma global_optimizer off
s32 fn_801EAB90(s32 unused, void *obj);
#pragma global_optimizer on
void fn_801EAC14(void *arg0);


void fn_801EAC4C(s32 arg0);


void fn_801EAC90(void *arg0);


void fn_801EAE68(void *arg0);


void fn_801EAEC8(void *arg0);


void fn_801EAF34(s32 arg0);


void fn_801EAFB4(s32 arg0);


void fn_801EAFEC(s32 arg0);


void fn_801EB020(s32 arg0);


void fn_801EB058(s32 arg0);


void fn_801EB08C(void *arg0);


void fn_801EB23C(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_801EB294(void *arg0);
#pragma pop
void fn_801EB72C(void *arg0);


void fn_801EB7A8(s32 arg0);


void fn_801EB81C(s32 arg0);
#pragma global_optimizer off
#pragma opt_common_subs off
void fn_801EB98C(void *arg0);
#pragma opt_common_subs reset
#pragma global_optimizer reset
void fn_801EBB00(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801EBBB8(void *arg0);
#pragma global_optimizer on
void fn_801EBE00(void *arg0);


void fn_801EBE60(void);
#pragma optimization_level 3
void fn_801EBE88(void);
#pragma optimization_level reset
void fn_801EBF7C(void);


void fn_801EBFA0(void);


void fn_801EBFA4(void);


s32 fn_801EBFA8(void);
#pragma cplusplus on
extern "C" void fn_801EBFB0(void *arg0, void *arg1);


extern "C" void fn_801EC02C(void *self, void *ctx);
#pragma cplusplus on
extern "C" s16 fn_801EC140(void *arg0);
#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_801EC17C(void);


s32 fn_801EC184(void *unused, u8 *obj);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801EC370(void);


void **fn_801EC39C(void);


u8 fn_801EC3AC(void);


s32 fn_801EC3C0(s32 unused, u8 *arg1);
#pragma use_lmw_stmw on
void fn_801EC3E4(void *self, void *panel, void *entry);
#pragma cplusplus on
#pragma cplusplus reset

void fn_801EC4F0(void);


void *fn_801EC51C(void);


u8 fn_801EC52C(void);


s32 fn_801EC540(void);


void fn_801EC558(void);


void *fn_801EC584(void);


u8 fn_801EC594(void);


s32 fn_801EC5A8(void);


void fn_801EC5C0(void);


void *fn_801EC5EC(void);


u8 fn_801EC5FC(void);


s32 fn_801EC610(void);


void fn_801EC628(void);


void *fn_801EC654(void);


u8 fn_801EC664(void);


s32 fn_801EC678(void);


void fn_801EC690(void);


void *fn_801EC6BC(void);


s32 fn_801EC6CC(void);
#pragma global_optimizer off
s32 fn_801EC6D4(s32 unused, void *a, void *b);
#pragma global_optimizer reset
void fn_801EC74C(void);


void *fn_801EC778(void);


u8 fn_801EC788(void);


s32 fn_801EC79C(void);


void fn_801EC7B4(void);
#pragma push
#pragma use_lmw_stmw on
#pragma opt_propagation off
#pragma push
#pragma optimization_level 3
#pragma use_lmw_stmw on
#pragma opt_propagation off
void fn_801EC7B8(void);
#pragma pop
extern void *lbl_803683C0;
void *fn_801ECE40(s32 arg0);


static inline void AramCache_EvictByFlag(u8 *node, s32 i) {
    void *fn_801ED6D4(void *, void *);
    extern void *lbl_803683C0;
    extern void *lbl_803683C4;

    for (; i < 0x100; i++, node += 0x6C) {
        if ((*(u8 *)(node + 0x53) & 2) && *(s32 *)(node + 0x64) != 0) {
            void *temp = lbl_803683C0;
            if (*(void **)(node + 0x60) != 0) {
                *(void **)((u8 *)*(void **)(node + 0x60) + 0x5C) = *(void **)(node + 0x5C);
            }
            if (*(void **)(node + 0x5C) != 0) {
                *(void **)((u8 *)*(void **)(node + 0x5C) + 0x60) = *(void **)(node + 0x60);
            } else {
                temp = *(void **)(node + 0x60);
            }
            lbl_803683C0 = temp;
            lbl_803683C4 = fn_801ED6D4(lbl_803683C4, node);
        }
    }
}

#pragma use_lmw_stmw on
s32 fn_801ECECC(s32 path, s32 buf, s32 size, s32 a3, s32 a4) {
    void *fn_801ED12C(s32);
    s32 fn_8000D598(s32);
    s32 fn_8005E55C(void);
    void DCFlushRange(s32, s32);
    void ARQPostRequest(void *, s32, s32, s32, s32, s32, s32, void *);
    void *strrchr(s32, s32);
    s32 strcmp(void *, void *);
    void strcpy(void *, s32, s32);
    extern void fn_801ED800;
    extern u8 lbl_8027F1D0[];
    extern u8 lbl_80332270[];
    extern s32 lbl_803683CC;
    extern s32 lbl_803683D0;
    void *cell;
    s32 flag;
    void *name;

    if (lbl_803683CC < size) {
        return 0;
    }
    if (AramFindFreeSlot() == NULL) {
        return 0;
    }
    flag = 0;
    name = strrchr(path, 0x2F);
    if (name != 0 && strcmp(name, lbl_8027F1D0 + 0x35) == 0) {
        AramCache_EvictByFlag(lbl_80332270, 0);
        flag = 2;
        size = 0x180000;
    }
    cell = fn_801ED12C(size);
    if (cell == 0) {
        return 0;
    }
    *(u8 *)((u8 *)cell + 0x53) = *(u8 *)((u8 *)cell + 0x53) | flag;
    {
        s32 id = lbl_803683D0;
        lbl_803683D0 = id + 1;
        strcpy((u8 *)cell + 0x28, path, id);
    }
    *(s32 *)((u8 *)cell + 0x24) = a4;
    *(s32 *)((u8 *)cell + 0x20) = a3;
    *(s32 *)((u8 *)cell + 0x54) = fn_8000D598(path);
    *(s32 *)((u8 *)cell + 0x58) = fn_8005E55C();
    DCFlushRange(buf, *(s32 *)((u8 *)cell + 0x64));
    ARQPostRequest(cell, 0, 0, 0, buf, *(s32 *)((u8 *)cell + 0x68), *(s32 *)((u8 *)cell + 0x64), &fn_801ED800);
    return 1;
}
#pragma push
#pragma opt_common_subs off
void *fn_801ED12C(s32 arg0) {
    void fn_801EC7B8(void);
    void *fn_801ED6D4(void *, void *);
    extern void *lbl_803683C0;
    extern void *lbl_803683C4;
    extern u8 lbl_80332270[];
    u32 best_size;
    void *best;
    void *cell;
    void *next;
    void *prev;
    void *node;
    void *alloc_list;
    void *iter;
    void *insert_prev;
    s32 size;
    u32 rem;
    s32 var_ctr;
    s32 temp_r0;

    best = 0;
    best_size = 0x80000000u - 1u;
    cell = lbl_803683C4;
    goto test1;
body1:
    size = ((AramAllocSlot *)cell)->size;
    if (size >= arg0 && (u32)size <= best_size) {
        best_size = (u32)size;
        best = cell;
    }
    cell = ((AramAllocSlot *)cell)->next;
test1:
    if (cell != 0) {
        goto body1;
    }

    if (best != 0) {
        goto have;
    }
    fn_801EC7B8();
reclaim:
    best = lbl_803683C4;
    if (((AramAllocSlot *)best)->size >= (u32)arg0) {
        goto have;
    }
    node = lbl_803683C0;
    lbl_803683C0 = AramCache_UnlinkSlot(node, node);
    lbl_803683C4 = fn_801ED6D4(lbl_803683C4, node);
    goto reclaim;

have:
    rem = ((AramAllocSlot *)best)->size - (u32)arg0;
    if (rem >= 0x20U) {
        goto split;
    }
    next = ((AramAllocSlot *)best)->next;
    cell = lbl_803683C4;
    if (next != 0) {
        ((AramAllocSlot *)next)->prev = ((AramAllocSlot *)best)->prev;
    }
    prev = ((AramAllocSlot *)best)->prev;
    if (prev != 0) {
        ((AramAllocSlot *)prev)->next = ((AramAllocSlot *)best)->next;
    } else {
        cell = ((AramAllocSlot *)best)->next;
    }
    lbl_803683C4 = cell;
    goto insert;

split:
    cell = lbl_80332270;
    ((AramAllocSlot *)best)->size = arg0;
    cell = AramCache_FindUnusedSlot(cell);
    AramCache_ReplaceSlot(cell, best, rem, arg0);

insert:
    lbl_803683C0 = AramCache_InsertUsed(best, lbl_803683C0);
    return best;
}
#pragma pop
void fn_801ED3D4(void) {
    extern u8 lbl_80332270[];
    extern void *lbl_803683C0;
    extern AramSlot *lbl_803683C4;
    extern s32 lbl_803683C8;
    extern s32 lbl_803683CC;
    AramSlot *p;
    s32 i;

    p = (AramSlot *)lbl_80332270;
    for (i = 0; i < 256; i++, p++) {
        p->size = 0;
        p->flags = 0;
    }

    lbl_803683C0 = 0;
    lbl_803683C4 = (AramSlot *)AramFindFreeSlot();
    lbl_803683C4->next = 0;
    lbl_803683C4->prev = 0;
    lbl_803683C4->size = lbl_803683CC;
    lbl_803683C4->addr = lbl_803683C8;
}

#pragma push
#pragma optimization_level 4
void fn_801ED52C(s32 arg0) {
    s32 ARAlloc(s32);
    void ARQInit(void);
    s32 ARQCheckInit(void);
    extern u8 lbl_80332270[];
    extern void *lbl_803683C0;
    extern AramSlot *lbl_803683C4;
    extern s32 lbl_803683C8;
    extern s32 lbl_803683CC;
    AramSlot *p;
    s32 i;
    if (ARQCheckInit() == 0) ARQInit();
    p = (AramSlot *)lbl_80332270;
    for (i = 0; i < 256; i++, p++) {
        p->size = 0;
        p->flags = 0;
    }
    if (arg0 == 0) arg0 = 0x400000;
    lbl_803683C8 = ARAlloc(arg0);
    lbl_803683CC = arg0;
    lbl_803683C0 = 0;
    lbl_803683C4 = (AramSlot *)AramFindFreeSlot();
    lbl_803683C4->next = 0;
    lbl_803683C4->prev = 0;
    lbl_803683C4->size = lbl_803683CC;
    lbl_803683C4->addr = lbl_803683C8;
}
#pragma pop
AramSlot *fn_801ED6D4(AramSlot *list, AramSlot *cell);


void fn_801ED7D0(void *arg0);


void fn_801ED800(void *arg0);


void fn_801ED838(void);


void fn_801ED848(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_801ED8CC(void *arg0);


void fn_801ED940(s32 arg0);


void fn_801ED970(void *arg0, void *arg1);


void fn_801ED9DC(void *arg0, void *arg1);


void fn_801EDA48(s32 arg0, s32 arg1);


void fn_801EDA88(s32 arg0, s32 arg1);


void fn_801EDAC8(void *arg0);


void fn_801EDB38(void *arg0);


void fn_801EDB70(void *arg0);


extern u32 jumptable_8029A7AC[9];
void fn_801EDBC0(void *arg0);


void fn_801EDDF0(void *arg0);


void fn_801EDEC8(void *arg0);


void fn_801EDEE4(void *arg0);


void fn_801EDF7C(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
#pragma opt_lifetimes off
void fn_801EDFCC(void);
#pragma pop
void fn_801EE018(void *arg0);


void fn_801EE054(void *arg0);


void fn_801EE098(void);


void fn_801EE0C8(u8 *selfArg);
#pragma use_lmw_stmw on
void fn_801EE76C(void *arg0);

void fn_801EEBC0(void *arg0);


void fn_801EED74(u8 *);


void fn_801EED94(void *);


void fn_801EEDB4(void *arg0);


/* Build asset paths for entry arg1 and load model/tex/anim into a new GActor hierarchy. */
void fn_801EEF74(void *arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801EF39C(String *arg0, u8 *arg1, s32 arg2);
#pragma pop
void fn_801EF6BC(void *arg0);

void fn_801EFB2C(void *arg0, char *name);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801EFDC8(void *arg0);
#pragma global_optimizer reset
void fn_801F0718(void *arg0);


void fn_801F09E8(CameraAnimProc *);
#pragma cplusplus on
extern "C" void fn_801F0A08(void *arg0);


extern "C" void fn_801F0A74(void *arg0);


extern "C" void fn_801F0BC4(CameraAnimProc *p);
#pragma cplusplus reset
#pragma use_lmw_stmw off
void fn_801F0E4C(void *arg0);
#pragma use_lmw_stmw on
void fn_801F109C(void *arg0);


void fn_801F10D4(void);


s32 fn_801F1100(void);


s32 fn_801F1108(void);
#pragma cplusplus on
extern "C" void fn_801F1110(void *arg0, void *arg1);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma peephole off
extern "C" void fn_801F11A4(void *arg0, void *arg1);
#pragma pop
#pragma cplusplus off

s32 fn_801F1644(void *arg0, s32 unused, s8 arg2);


void fn_801F16A0(void *arg0);


s32 fn_801F16D4(s32 arg0, s32 arg1, void *arg2);


void fn_801F16EC(void *arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801F1848(void *arg0, void *arg1);


void fn_801F1888(void *arg0);
#include "common.h"
extern u16 lbl_8029A5FC;
extern u16 lbl_802EF4C8;
#include "common.h"

extern f32 lbl_8036B780; 
extern void* lbl_8028FDB0;
extern void* lbl_80292230;
extern void* lbl_80293C84;
extern void* lbl_80293C58;
extern void* lbl_8027EE08;
/* Functions from 0x801EAA2C to 0x801F18D4, found by decomp-toolkit. */
#include "common.h"

extern s32 lbl_80367110;

