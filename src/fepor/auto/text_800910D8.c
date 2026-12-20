// Segment 0x800910d8-0x800913d4 of fepor unit text_80090480 (tools/carve.py).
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
void fn_80090874(void *arg0, s32 arg1);
#pragma use_lmw_stmw reset
void fn_80090990(void *arg0);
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
void fn_800910D8(u8 arg0, s32 parent, s8 kind2, s8 kind3, s8 kind4) {
    s32 fn_8005A310(void *, u8, u8);
    s32 sprintf(char *, const char *, ...);
    char *strcat(char *, const char *);
    void fn_8000D864(s32, char *);
    s32 fn_8000E0E4(void *);
    void fn_801B79A0(s32, void *, s32, s32);

    extern u8 lbl_802F0308[];
    extern u8 lbl_8026CD60[];

    char text[0x40];
    char part1[0x10];
    char part2[0x10];
    char part3[0x10];
    char part4[0x10];
    u16 kind;

    text[0] = 0;

    kind = (u16)fn_8005A310(lbl_802F0308, (u8)arg0, 0);
    sprintf(part1, (char *)lbl_8026CD60 + 0x19B, kind - 1);
    strcat(text, part1);

    if (kind2 >= 0) {
        kind = (u16)fn_8005A310(lbl_802F0308, (u8)kind2, 0);
        sprintf(part2, (char *)lbl_8026CD60 + 0x19B, kind - 1);
        strcat(text, part2);
    }

    if (kind3 >= 0) {
        kind = (u16)fn_8005A310(lbl_802F0308, (u8)kind3, 0);
        sprintf(part3, (char *)lbl_8026CD60 + 0x19B, kind - 1);
        strcat(text, part3);
    }

    if (kind4 >= 0) {
        kind = (u16)fn_8005A310(lbl_802F0308, (u8)kind4, 0);
        sprintf(part4, (char *)lbl_8026CD60 + 0x19B, kind - 1);
        strcat(text, part4);
    }

    fn_8000D864(0, text);

    fn_801B79A0(
        fn_8000E0E4(lbl_8026CD60 + 0x1A2),
        lbl_8026CD60 + 0x1AC,
        parent,
        1
    );
}
#pragma global_optimizer reset
#pragma dont_inline reset
/* Open a help popup naming which stat on a bonus entry is non-zero. */
void fn_8009127C(void *bonus, s32 parent) {
    s32 fn_8000E0E4(void *);
    void fn_801B79A0(s32, void *, s32, s8);
    extern u8 lbl_8026CD60[];
    void *msg;

    if ((s8)*(u8 *)((u8 *)bonus + 0x1F) != 0) {
        msg = lbl_8026CD60 + 0x1BD;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x20) != 0) {
        msg = lbl_8026CD60 + 0x1C4;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x21) != 0) {
        msg = lbl_8026CD60 + 0x1CC;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x22) != 0) {
        msg = lbl_8026CD60 + 0x1D5;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x23) != 0) {
        msg = lbl_8026CD60 + 0x1DE;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x24) != 0) {
        msg = lbl_8026CD60 + 0x1E8;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x25) != 0) {
        msg = lbl_8026CD60 + 0x1F1;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x26) != 0) {
        msg = lbl_8026CD60 + 0x1F9;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x28) != 0) {
        msg = lbl_8026CD60 + 0x202;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x27) != 0) {
        msg = lbl_8026CD60 + 0x20C;
    } else {
        msg = bonus;
    }
    fn_801B79A0(fn_8000E0E4(msg), lbl_8026CD60 + 0x1AC, parent, 1);
}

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
