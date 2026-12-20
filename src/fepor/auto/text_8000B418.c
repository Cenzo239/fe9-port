// Segment 0x8000b418-0x8000b4e8 of fepor unit text_8000AA60 (tools/carve.py).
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
s32 fn_8000B418(void *arg0)
{
    u32 *ptr;
    u32 node;
    s32 key;
    u32 *base;

    base = *(u32 **)((u8 *)arg0 + 4);
    ptr = *(u32 **)arg0;
    key = (u8)(*base >> 16);
    goto load;
loop:
    if ((node & 0xFFF) == 1 && (s16)(node >> 16) == key) {
        *(u32 **)((u8 *)arg0 + 4) = ptr;
        *(s32 *)((u8 *)arg0 + 0x10) = 0;
        goto done;
    }
    ptr = (u32 *)((u8 *)ptr + ((node >> 10) & 0x3C));
load:
    node = *ptr;
    if (node != 0) {
        goto loop;
    }
done:
    return 1;
}

s32 fn_8000B474(void *arg0) {
    void fn_8000B4D0(void);
    void **temp_r4;

    M2C_FIELD(arg0, void **, 0x10) = (void *)fn_8000B4D0;
    temp_r4 = (void **)M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(arg0, void **, 4) = (void *)((u32)temp_r4 + 4);
    return 0;
}

s32 fn_8000B494(void *arg0) {
    void fn_8000B4D0(void);
    u32 *temp_r4;
    s16 val;

    temp_r4 = M2C_FIELD(arg0, u32 **, 4);
    M2C_FIELD(arg0, u32 **, 4) = (u32 *) ((unsigned)temp_r4 + 4);
    val = (s16) ((u32) *temp_r4 >> 0x10U);
    if (val == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s16 *, 0x28) = val;
    M2C_FIELD(arg0, void **, 0x10) = (void *)fn_8000B4D0;
    return 0;
}

void fn_8000B4D0(void) {

}

s32 fn_8000B4D4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 4);
    return 1;
}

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


s32 fn_8000D1B4(s32 arg0);


typedef struct HashKey {
    u32 h1;
    u32 h2;
} HashKey;

#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset
#pragma inline_depth reset
#pragma global_optimizer on
#pragma optimization_level 4
s32 fn_8000D1D0(s8 *str);

s32 fn_8000D2BC(s8 *str);
#pragma optimization_level reset
#pragma global_optimizer reset
extern struct UnkStruct_802AEE80 gUnk_802AEE80;

extern s32 gUnknown_0x80369C84;
extern s32 gUnknown_0x80369C88;

