// Segment 0x80090874-0x80090990 of fepor unit text_80090874 (tools/carve.py).
// Segment 0x80090874-0x800910d8 of fepor unit text_80090480 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;

extern u8 lbl_80330708[1400];

extern u16 *lbl_803674E0;

#pragma inline

extern f32 lbl_8036A118;
extern f32 lbl_8036A120;
extern f32 lbl_8036A130;
extern f32 lbl_8036A154;

extern f32 lbl_80369768;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

#pragma scheduling reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw off
#pragma global_optimizer off
#pragma opt_strength_reduction off

#pragma opt_common_subs off
void fn_80090480(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
void fn_80090688(void *arg0, s32 arg1, s32 arg2);
#pragma opt_common_subs on
#pragma use_lmw_stmw off
void fn_800907B8(void *arg0);
#pragma use_lmw_stmw on
void fn_80090874(void *arg0, s32 arg1) {
    void fn_8008BA80(void *, s32, s32, u8);
    void fn_8008BBF8(s32, s32, s32, s32, u8, s32);
    void fn_8008CD64(f32);
    s32 fn_8003DAC4(s32, void *);
    void *fn_80037BD0(void *, s32);
    s32 fn_80037BBC(void *, s32);
    void fn_8008D510(s32, s32, s32, s32);
    u8 flags[8];
    s32 i;
    s32 y;
    u8 *write;
    s32 receiver;
    s32 j;
    u8 *p;
    u8 *base;
    u8 *unit;

    receiver = arg1;
    fn_8008BA80(arg0, 0, 0, 1);
    fn_8008BBF8(0, 0x20, 0x108, 0x110, *(u8 *)(*(u8 **)((u8 *)arg0 + 0x190) + 8), 0x9A);
    base = flags;
    j = 0;
    write = base;
    do {
        void *item = fn_80037BD0(arg0, j);
        if (*(u32 *)item) {
            *write = fn_8003DAC4(receiver, item);
        }
        j++;
        write++;
    } while (j < 8);
    fn_8008CD64(0.0f);
    p = base;
    y = 0x2C;
    i = 0;
    do {
        fn_8008D510(fn_80037BBC(arg0, i), *p, 0x1C, y);
        i++;
        y += 0x1C;
        p++;
    } while (i < 4);
    unit = arg0;
    i = 0;
    y += 0x18;
    do {
        fn_8008D510((s32)(unit + 0x1EC), base[4], 0x1C, y);
        i++;
        y += 0x1C;
        unit += 8;
        base++;
    } while (i < 4);
}
#pragma use_lmw_stmw reset
#pragma push
#pragma use_lmw_stmw on
void fn_80090990(void *arg0);
#pragma pop


#pragma use_lmw_stmw on
void fn_80090AA4(void *arg0, s32 arg1);
#pragma opt_common_subs on
#pragma opt_strength_reduction on
void fn_80090C50(void *arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction off
/* Draw a fixed-size unit-info panel fill tinted by allegiance, plus white translucent edge strips. */
void fn_80090E0C(s32 x, s32 y, s32 allegiance);
#pragma dont_inline on
#pragma global_optimizer off
void fn_800910D8(u8 arg0, s32 parent, s8 kind2, s8 kind3, s8 kind4);
#pragma global_optimizer reset
#pragma dont_inline reset
/* Open a help popup naming which stat on a bonus entry is non-zero. */
void fn_8009127C(void *bonus, s32 parent);
#pragma scheduling on
void fn_800913D4(void **arg0, s32 arg1, s32 arg2);
#pragma scheduling reset
void fn_8009149C(s32 arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
void fn_80091518(void **arg0, s32 arg1, s32 arg2);
#pragma opt_common_subs reset
#pragma use_lmw_stmw reset
void fn_800915E8(void **arg0, s32 arg1, s32 arg2);
#pragma scheduling off
#pragma scheduling reset
#pragma opt_allocation off
void fn_800916B8(void **arg0, s32 arg1, s32 arg2);
#pragma opt_allocation reset
void fn_80091788(void **arg0, s32 arg1, s32 arg2);
