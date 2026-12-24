// Segment 0x80105474-0x80105504 of fepor unit text_80105284 (tools/carve.py).
/* Functions from 0x80103748 to 0x80105504, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#include "unit.h"

extern u32 lbl_802A66D8[];
extern f64 lbl_8036A100;
extern f32 lbl_8036A0F8;
extern u16 lbl_80366E80;

void fn_80105D4C(void *, u8);

/* Init unit-action menu configs if needed, then open the menu on the map UI process. */

#pragma global_optimizer on
#pragma opt_propagation on

#pragma opt_propagation reset
#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer reset

/* Return the packed weapon-rank nibble for kind (0-15); 0 if unused, -1 if out of range. */

extern u32 lbl_8028F210[];

/* Decrement packed skill-rank counters: mode 1 ticks all combat ranks, mode 0 ticks rank slot 5 only. */

extern void* lbl_803679C0;
extern u8 lbl_8032BB44[20];

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern void *lbl_803679C0;

extern u16 lbl_80366E80;

#pragma use_lmw_stmw on

#pragma scheduling on

#pragma scheduling reset

void *fn_80105284(void *arg0, void *arg1);


void *fn_80105334(void *arg0, s16 arg1);


void *fn_801053CC(void *arg0);
#pragma use_lmw_stmw on
s32 fn_801053E4(s32 arg0, s32 arg1, u16 *arg2, u8 (*arg3)(s32, u16));
#pragma use_lmw_stmw on
/* The key is a one-word struct passed by value (its load sits with the parameter copies). */
typedef struct Key_80105474 { s32 v; } Key_80105474;
s32 fn_80105474(s32 arg0, s32 arg1, Key_80105474 k, u8 (*arg3)(s32, u16)) {
    s32 key;
    s32 count;
    s32 mid_ptr;
    s32 mid;

#if TARGET_PC /* the callers pass the address of lbl_80366E80 (the star for unknown characters) */
    (void)k;
    key = 0x8199;
#else
    key = k.v;
#endif
    count = (arg1 - arg0) / 16;
        while (count > 0) {
        mid = count / 2;
        mid_ptr = arg0 + (mid << 4);
#if TARGET_PC
        /* host: window address -> pointer for the comparator (see fn_801053E4) */
        if (((u8 (*)(void *, u16))arg3)(fe9_p32((u32)mid_ptr), (u16)key) != 0) {
#else
        if (arg3(mid_ptr, (u16)key) != 0) {
#endif
            arg0 = 0x10 + mid_ptr;
            count -= 1 + mid;
        } else {
            count = mid;
        }
    }
    return arg0;
}
#pragma use_lmw_stmw off
extern u16 lbl_802734D0;
extern u32 jumptable_8028F290[];
