// Cut from fepor-decomp unit auto__text_8000B0XX.c (tools/cut_fepor.py).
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
    s32 c2;
    s32 c1;
    u32 raw2;
    u32 raw1;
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

#pragma global_optimizer off
#pragma scheduling off
#pragma opt_common_subs off

#pragma opt_common_subs on
#pragma scheduling on
#pragma global_optimizer on

#pragma global_optimizer off
#pragma opt_strength_reduction off
#pragma opt_common_subs off

#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma global_optimizer reset

#pragma optimization_level 3

#pragma optimization_level reset

extern void *(*lbl_80366DA0)(s32);
extern f32 lbl_80368B94, lbl_80368BB8, lbl_80368B98;
extern u32 lbl_802ADAFC[9];

#pragma use_lmw_stmw on
#pragma inline_depth(0)
#pragma optimization_level 3

#pragma optimization_level 4

#pragma global_optimizer off

#pragma global_optimizer reset

/* Find the first process whose code pointer matches `code`. */

void fn_8000B850(void *);
void fn_8000C188(void *);
/* Recursively tick a process subtree: run scripts/funcs with timers, then post callbacks and children. */

/* Recursively destroy a process tree (next and child), run destructors, and return nodes to the freelist. */

extern void *fn_8000A738(void *, s32);
extern void fn_8000B5F0(void *);
extern void fn_8000B70C(void *);

#pragma global_optimizer off

#pragma global_optimizer off

s32 fn_8000CEE4(s32 arg0)
{
  struct RandSt
  {
    u16 a;
    u16 b;
    u16 c;
  };
  extern struct RandSt lbl_80367150;
  u16 t6;
  s32 t4;
  s32 sum;
  s32 s2;
  s32 s1;
  s32 s0;
  struct RandSt *st;
  st = &lbl_80367150;
  s0 = lbl_80367150.a;
  t4 = st->c;
  s1 = st->b;
  sum = s0 >> 5;
  s2 = (s1 << 11);
  t4 = (t4 << 1) & 0xFFFE;
  st->c = t4;
  sum = s2 + sum;
  t6 = (u16)sum;
  if (s1 & 0x8000) {
    st->c = 1 + t4;
  }
  t6 ^= st->c;
  st->c = st->b;
  st->b = lbl_80367150.a;
  lbl_80367150.a = t6;
  return (arg0 * ((u16)t6)) / 65536;
}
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

