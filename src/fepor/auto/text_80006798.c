// Segment 0x80006798-0x800067bc of fepor unit text_80006798 (tools/carve.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
#include "process.h"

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

s64 fn_80006798(void) {
    extern u32 lbl_80367120;
    extern u32 lbl_80367124;
    extern u32 lbl_80367128;
    extern u32 lbl_8036712C;
    s64 prev;
    s64 cur;

#if TARGET_PC
    /* fn_80006754 stores both times as native u64 (low word first on the host): the halves
       read here were swapped, the frame delta was ~2^32 times too large and the play time
       (BMST +0x58 / +0x60, saved in every slot) became garbage */
    return *(s64 *)&lbl_80367128 - *(s64 *)&lbl_80367120;
#else
    cur = lbl_8036712C;
    prev = lbl_80367124;
    cur |= (s64)lbl_80367128 << 32;
    prev |= (s64)lbl_80367120 << 32;
    return cur - prev;
#endif
}

s32 fn_800067B4(void) {
    extern s32 lbl_80367118;
    return lbl_80367118;
}

f32 fn_800067BC(s32 mode, f32 start, f32 end, f32 time, f32 duration);
#pragma optimization_level 3
