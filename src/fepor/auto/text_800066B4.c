// Segment 0x800066b4-0x80006754 of fepor unit text_800065B0 (tools/carve.py).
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
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma optimization_level reset

#pragma opt_unroll off

#pragma global_optimizer reset

#pragma global_optimizer on
#pragma opt_strength_reduction on

void fn_800065B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_80006608(s16 *arg0);


s32 fn_80006650(s16 *arg0, s16 *arg1);


#pragma push
#pragma optimization_level 4
void fn_800066B4(s64 ticks, s32 *hours, s32 *mins, s32 *secs) {
    u32 total = ticks / (*(u32 *)0x800000F8 / 4);
    *secs = total % 60;
    *mins = (total / 60) % 60;
    *hours = total / 3600;
}
#pragma optimization_level reset
#pragma pop

#pragma optimization_level 4
#pragma scheduling on
