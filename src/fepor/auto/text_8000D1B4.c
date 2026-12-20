// Segment 0x8000d1b4-0x8000d354 of fepor unit text_8000AA60 (tools/carve.py).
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

#pragma opt_unroll reset

#pragma global_optimizer off
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma global_optimizer reset
extern f64 lbl_80368C28;

#pragma global_optimizer off
#pragma scheduling off

#pragma scheduling reset
#pragma global_optimizer reset

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer on

#pragma use_lmw_stmw on

extern u16 lbl_80367140;

/* Build XY(Z) translate and optional uniform scale into lbl_80367140's matrix; store z and clear flag 0x800. */

#pragma peephole off

#pragma peephole on

#pragma optimization_level 3

#pragma optimization_level reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer reset
void *MemAlloc(s32, void *, s32);

#pragma peephole on

#pragma peephole reset

s32 fn_8000AA60(void *arg0);
#pragma global_optimizer off
s32 fn_8000AB90(void *arg0);
#pragma global_optimizer on
s32 fn_8000ACA0(void *arg0);


s32 fn_8000ACD8(void);
#pragma global_optimizer off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 fn_8000ACE0(void *arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
s32 fn_8000ADA0(void *arg0);


s32 fn_8000ADE4(void *arg0);


s32 fn_8000AEB4(void *arg0);


s32 fn_8000AF04(void *arg0);


s32 fn_8000AF4C(void *arg0);


s32 fn_8000AF94(void *arg0);


s32 fn_8000AFB4(void *arg0);


void fn_8000AFD4(void *arg0);


void fn_8000B018(void *arg0);


void fn_8000B050(void *arg0);


void fn_8000B090(void *arg0);


s32 fn_8000B0D0(void *arg0);


s32 fn_8000B128(void *arg0);


int fn_8000B180(void *arg0);


void fn_8000B1C0(void *arg0);


s32 fn_8000B1F4(void *arg0);


s32 fn_8000B29C(void *arg0);


s32 fn_8000B344(void *arg0);


s32 fn_8000B37C(void *arg0);
#pragma optimization_level 3
s32 fn_8000B39C(void *arg0);
#pragma optimization_level reset
s32 fn_8000B418(void *arg0);


s32 fn_8000B474(void *arg0);


s32 fn_8000B494(void *arg0);


void fn_8000B4D0(void);


s32 fn_8000B4D4(void *arg0);


s32 fn_8000B4E8(void *arg0);


s32 fn_8000B660(void *arg0);


s32 fn_8000B76C(void *arg0);


s32 fn_8000B78C(void *arg0);


s32 fn_8000B7AC(void *arg0);


s32 fn_8000B7CC(void *arg0);


s32 fn_8000B7EC(void *arg0);


s32 fn_8000B80C(void *arg0);


s32 fn_8000B82C(void *);


extern void *(*lbl_80366DA0)(s32);
extern f32 lbl_80368B94, lbl_80368BB8, lbl_80368B98;
extern u32 lbl_802ADAFC[9];
void fn_8000B850(void *arg0);


void *fn_8000B908(u8 arg0);


u8 fn_8000B920(void *arg0);


void fn_8000B950(void *arg0, void (*arg1)(void *));
#pragma use_lmw_stmw on
#pragma inline_depth(0)
#pragma optimization_level 3
void fn_8000B9A4(void *arg0, void (*arg1)(void *));


void *fn_8000BCA4(u8 *arg0);
#pragma optimization_level 4
void fn_8000BD98(u8 *arg0);
#pragma global_optimizer off
void fn_8000BE54(u32 arg0);
#pragma global_optimizer reset
void fn_8000BF00(u32 arg0);


void fn_8000BF6C(u32 arg0, void (*arg1)(void *));


void fn_8000BFEC(void (*arg0)(void *));


void fn_8000C060(void *arg0, s32 arg1);


void fn_8000C068(void *arg0, s32 arg1);


void fn_8000C070(void *arg0, u32 arg1);


/* Find the first process whose code pointer matches `code`. */
Process *fn_8000C0C0(u32 code);


void fn_8000C188(void *arg0);


void fn_8000C194(s32 arg0);


void fn_8000B850(void *);
void fn_8000C188(void *);
/* Recursively tick a process subtree: run scripts/funcs with timers, then post callbacks and children. */
void fn_8000C1CC(void *arg0);


s32 fn_8000C510(void);


void fn_8000C52C(s32 arg0);


void *fn_8000C540(void);


void fn_8000C5B8(void *arg0);


void fn_8000C5E0(void *arg0);


int fn_8000C60C(void *arg0);


/* Recursively destroy a process tree (next and child), run destructors, and return nodes to the freelist. */
void fn_8000C6AC(Process *proc);


void fn_8000CA64(u32 unused, u32 arg1);


void *fn_8000CAA0(void *arg0, s32 arg1, void *arg2);


void *fn_8000CAF0(u32 *code, s32 parent);


extern void *fn_8000A738(void *, s32);
extern void fn_8000B5F0(void *);
extern void fn_8000B70C(void *);
void fn_8000CC88(void);


u32 fn_8000CD60(void);


void fn_8000CD80(s32 arg0);


s32 fn_8000CD88(s32 arg0);
#pragma global_optimizer off
s32 fn_8000CE68(s32 arg0);
#pragma global_optimizer off
s32 fn_8000CEE4(s32 arg0);
#pragma global_optimizer reset
void fn_8000CF4C(u32 arg0);


void fn_8000D048(void);


s32 fn_8000D1B4(s32 arg0) {
extern u8 lbl_802ADB20[];
s32 off=arg0*16;
u8 *p=*(u8 **)(lbl_802ADB20+4);
p+=off;
return *(s32 *)(p+8);
}

typedef struct HashKey {
    u32 h1;
    u32 h2;
} HashKey;

#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset
#pragma inline_depth reset
#pragma global_optimizer on
#pragma optimization_level 4
s32 fn_8000D1D0(s8 *str) {
    extern u8 lbl_802ADB20[];
    HashKey key;
    u32 **bucket;
    u32 *node;
    u32 *prev;
    u32 index;

    key.h2 = 0;
    key.h1 = 0;
    key.h2 = key.h1;
    while (*str != 0) {
        key.h1 = *str + key.h1 * 37;
        key.h2 = *str + key.h2 * 31;
        str++;
    }
    index = key.h1 % 509;
    bucket = (u32 **)(lbl_802ADB20 + 8) + index;
#if TARGET_PC
    /* the bucket and chain words are 32-bit window addresses: index the buckets in 4-byte
       steps, compare the words as such and follow them with fe9_p32 (a zero-extended
       `(u32 *)prev[0]` never equals the window pointer `node`) */
    {
        u32 *bw = (u32 *)(lbl_802ADB20 + 8) + index;
        for (node = (u32 *)fe9_p32(*bw); node != NULL; node = (u32 *)fe9_p32(node[0])) {
            if (key.h2 == node[1]) {
                *(s32 *)(lbl_802ADB20 + index * 4 + 0x7fc) -= 1;
                if (*bw == fe9_c32(node)) {
                    *bw = node[0];
                    node[2] = 0;
                    return 1;
                }
                for (prev = (u32 *)fe9_p32(*bw); prev[0] != fe9_c32(node); prev = (u32 *)fe9_p32(prev[0])) {
                }
                prev[0] = node[0];
                node[2] = 0;
                return 1;
            }
        }
        return 0;
    }
#else
    for (node = *bucket; node != NULL; node = (u32 *)node[0]) {
        if (key.h2 == node[1]) {
            *(s32 *)(lbl_802ADB20 + index * 4 + 0x7fc) -= 1;
            if (*bucket == node) {
                *bucket = (u32 *)node[0];
                node[2] = 0;
                return 1;
            }
            for (prev = *bucket; (u32 *)prev[0] != node; prev = (u32 *)prev[0]) {
            }
            prev[0] = node[0];
            node[2] = 0;
            return 1;
        }
    }
    return 0;
#endif
}
s32 fn_8000D2BC(s8 *str) {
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
#if TARGET_PC /* 32-bit chain links: follow them as window pointers (no fault rebase per node) */
    for (node = ((u32 **)(lbl_802ADB20 + 8))[key.h1 % 509]; node != NULL; node = (u32 *)fe9_i2p(node[0])) {
#else
    for (node = ((u32 **)(lbl_802ADB20 + 8))[key.h1 % 509]; node != NULL; node = (u32 *)node[0]) {
#endif
        if (key.h2 == node[1]) {
            return node[3];
        }
    }
    return 0;
}
#pragma optimization_level reset
#pragma global_optimizer reset
extern struct UnkStruct_802AEE80 gUnk_802AEE80;

extern s32 gUnknown_0x80369C84;
extern s32 gUnknown_0x80369C88;

