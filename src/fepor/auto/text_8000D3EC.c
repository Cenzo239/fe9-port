// Segment 0x8000d3ec-0x8000d598 of fepor unit text_8000D354 (tools/carve.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
} Struct_8000B090;

extern s32 lbl_802AEE20[5]; // array of 5 pointers
extern f64 lbl_80368C28;    // global float constant
extern u16 jumptable_80283AE8[];

extern f64 lbl_80368C28;

extern u16 lbl_80367140;

extern void *(*lbl_80366DA0)(s32);
extern f32 lbl_80368B94, lbl_80368BB8, lbl_80368B98;
extern u32 lbl_802ADAFC[9];

extern void *fn_8000A738(void *, s32);
extern void fn_8000B5F0(void *);
extern void fn_8000B70C(void *);

typedef struct ResHashNode {
    struct ResHashNode *next;
    u32 hash;
    char *name;
    void *value;
} ResHashNode;
typedef struct ResHashTable {
    s32 cursor;
    ResHashNode *pool;
    ResHashNode *buckets[509];
    u32 counts[509];
} ResHashTable;

typedef struct HashKey {
    u32 h1;
    u32 h2;
} HashKey;



extern struct UnkStruct_802AEE80 gUnk_802AEE80;

extern s32 gUnknown_0x80369C84;
extern s32 gUnknown_0x80369C88;

s32 fn_8000D354(s8 *str);
#pragma cplusplus on
extern ResHashTable lbl_802ADB20;
/* Next free pool node (a node is free when its name is NULL). */
static inline ResHashNode *ResHash_Alloc(void) {
    ResHashNode *n;
    do {
        n = &lbl_802ADB20.pool[lbl_802ADB20.cursor++];
        lbl_802ADB20.cursor = lbl_802ADB20.cursor % 0x2800;
    } while (n->name != NULL);
    return n;
}
static inline u32 ResHash_31(char *s) {
    u32 h = 0;
    while (*s != 0) {
        h = (s8)*s++ + h * 31;
    }
    return h;
}
static inline u32 ResHash_37(char *s) {
    u32 h37 = 0;
    u32 h31 = h37;
    char c;
    while ((s8)(c = *s) != 0) {
        h37 = (s8)c + h37 * 37;
        h31 = (s8)c + h31 * 31;
        s++;
    }
    return h37;
}
/* Add name -> value to the resource hash table (509 buckets, chained at the tail). */
#pragma opt_propagation off
extern "C" void fn_8000D3EC(char *name, void *value) {
    u32 h37 = ResHash_37(name);
    u8 *b;
    ResHashNode *n, *prev, *e;

    b = (u8 *)&lbl_802ADB20 + (h37 % 509) * 4;
    n = *(ResHashNode **)(b + 8);
    (*(u32 *)(b + 0x7FC))++;
    b += 8;
    if (n == NULL) {
        e = ResHash_Alloc();
        e->next = 0;
        e->hash = ResHash_31(name);
        e->name = name;
        e->value = value;
        *(ResHashNode **)b = e;
        return;
    }
    while (n != NULL) {
        prev = n;
        n = n->next;
    }
    e = ResHash_Alloc();
    e->next = 0;
    e->hash = ResHash_31(name);
    e->name = name;
    e->value = value;
    prev->next = e;
}
#pragma opt_propagation reset
#pragma cplusplus reset
