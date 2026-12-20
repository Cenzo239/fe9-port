// Segment 0x8000d354-0x8000d3ec of fepor unit text_8000D354 (tools/carve.py).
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

#if TARGET_PC
/* the resource hash (fn_8000D3EC builds it in the GameCube layout: 32-bit bucket and node
   pointers). The draft indexed the buckets as 8-byte pointers (wrong bucket) and walked the
   chain through raw 32-bit addresses (a fault rebase per node, the top rebase site in menus).
   Returns the value as a window address: callers declare s32 (low half = the value) or a
   pointer. */
void *fn_8000D354(s8 *str) {
    extern u8 lbl_802ADB20[];
    u32 h1 = 0, h2 = 0;
    const u32 *node;

    if (str == NULL) {
        return 0;
    }
    while (*str != 0) {
        h1 = *str + h1 * 37;
        h2 = *str + h2 * 31;
        str++;
    }
    for (node = (const u32 *)fe9_p32(((const u32 *)(lbl_802ADB20 + 8))[h1 % 509]); node != NULL;
         node = (const u32 *)fe9_p32(node[0])) {
        if (h2 == node[1]) {
            /* window + value: the low half stays the game value for the s32 callers (values
               are not only data pointers) */
            return node[3] ? (void *)(fe9_win + node[3]) : (void *)0;
        }
    }
    return 0;
}
#else
s32 fn_8000D354(s8 *str) {
    extern u8 lbl_802ADB20[];
    struct {
        u32 h2;
        u32 h1;
    } key;
    u32 *node;

    if (str == NULL) {
        return 0;
    }
    key.h2 = 0;
    key.h1 = 0;
    key.h2 = key.h1;
    while (*str != 0) {
        key.h1 = *str + key.h1 * 37;
        key.h2 = *str + key.h2 * 31;
        str++;
    }
    for (node = ((u32 **)(lbl_802ADB20 + 8))[key.h1 % 509]; node != NULL; node = (u32 *)node[0]) {
        if (key.h2 == node[1]) {
            return node[3];
        }
    }
    return 0;
}
#endif

#pragma opt_propagation off
void fn_8000D3EC(char *arg0, void *arg1);
#pragma opt_propagation reset
