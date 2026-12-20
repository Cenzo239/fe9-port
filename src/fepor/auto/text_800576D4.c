// Segment 0x800576d4-0x800578a8 of fepor unit text_80055C74 (tools/carve.py).
/* Functions from 0x80055C74 to 0x8005A29C, found by decomp-toolkit. */
#include "common.h"

s32 fn_80055C74(void *arg0);


u8 fn_80055C7C(void *arg0);


s32 fn_80055C84(s32 *arg0);


void *fn_8000CAA0(void *, s32, void *);             /* extern */
s32 strcpy(void *, s32);                       /* extern */
extern u16 lbl_80285BD0[16];
void fn_80055C8C(s32 arg0, s32 arg1, s32 arg2);


void fn_80055CE4(void *arg0);


void fn_80055D68(void *arg0);


s32 fn_80055D94(void);


void fn_80055D9C(void *arg0);


void fn_80055DB0(void *arg0, u8 *arg1);
#pragma optimization_level reset
void *fn_80055DC0(void *arg0, u32 *color, u32 priority, f32 intensity);

void *fn_80055FB4(void *arg0, u32 *color, u32 priority, f32 intensity);


void fn_800561A8(void *);


void fn_800561C8(void *arg0);


void fn_800561EC(void *arg0);
#pragma opt_common_subs off


void fn_80056580(void);


void fn_800565B8(void *arg0);


void fn_80056698(void *arg0);


void fn_800566D4(void *arg0);


void *fn_80056A04(void *arg0, s16 arg1);


void *fn_80056A60(void *arg0);


void fn_80056AE0(void *arg0, u32 arg1);


void fn_80056B0C(void *arg0);


void fn_80057020(void *arg0);


/* Free up/down scroll arrows; if create, alloc new ones (kinds 8 and 4). */
void fn_800576D4(void *scrollBar, u8 create) {
    void fn_8006D8E8(void *);
    void fn_800C428C(void *);
    void *fn_800C42D8(s32);
    s32 fn_8006D948(void *);
    extern u8 lbl_8026AD80[];
    extern f32 lbl_80369108;
    void *arrow;
    f32 zeroF;
    s32 zero;

    arrow = *(void **)((u8 *)scrollBar + 0x24);
    if (arrow != NULL) {
        if (arrow != NULL) {
            fn_8006D8E8(*(void **)((u8 *)arrow + 0x30));
            fn_800C428C(arrow);
        }
        *(void **)((u8 *)scrollBar + 0x24) = NULL;
    }
    arrow = *(void **)((u8 *)scrollBar + 0x28);
    if (arrow != NULL) {
        if (arrow != NULL) {
            fn_8006D8E8(*(void **)((u8 *)arrow + 0x30));
            fn_800C428C(arrow);
        }
        *(void **)((u8 *)scrollBar + 0x28) = NULL;
    }
    if (create != 0) {
        arrow = fn_800C42D8(0x58);
        if (arrow != NULL) {
            *(s32 *)((u8 *)arrow + 0x44) = 8;
            zero = 0;
            *(s32 *)((u8 *)arrow + 0x48) = zero;
            *(s32 *)((u8 *)arrow + 0x30) = fn_8006D948(lbl_8026AD80 + 0xBF);
            *(s32 *)((u8 *)arrow + 0x4C) = zero;
            zeroF = lbl_80369108;
            *(u8 *)((u8 *)arrow + 0x55) = 1;
            *(u8 *)((u8 *)arrow + 0x54) = 1;
            *(s32 *)((u8 *)arrow + 0x50) = 0x30;
            *(f32 *)((u8 *)arrow + 0x38) = zeroF;
            *(f32 *)((u8 *)arrow + 0x3C) = zeroF;
            *(f32 *)((u8 *)arrow + 0x40) = zeroF;
            *(u8 *)((u8 *)arrow + 0x34) = zero;
        }
        *(void **)((u8 *)scrollBar + 0x24) = arrow;
        arrow = fn_800C42D8(0x58);
        if (arrow != NULL) {
            *(s32 *)((u8 *)arrow + 0x44) = 4;
            zero = 0;
            *(s32 *)((u8 *)arrow + 0x48) = zero;
            *(s32 *)((u8 *)arrow + 0x30) = fn_8006D948(lbl_8026AD80 + 0xBF);
            *(s32 *)((u8 *)arrow + 0x4C) = zero;
            zeroF = lbl_80369108;
            *(u8 *)((u8 *)arrow + 0x55) = 1;
            *(u8 *)((u8 *)arrow + 0x54) = 1;
            *(s32 *)((u8 *)arrow + 0x50) = 0x30;
            *(f32 *)((u8 *)arrow + 0x38) = zeroF;
            *(f32 *)((u8 *)arrow + 0x3C) = zeroF;
            *(f32 *)((u8 *)arrow + 0x40) = zeroF;
            *(u8 *)((u8 *)arrow + 0x34) = zero;
        }
        *(void **)((u8 *)scrollBar + 0x28) = arrow;
        *(u8 *)(*(u8 **)((u8 *)scrollBar + 0x24) + 0x34) = 1;
        *(u8 *)(*(u8 **)((u8 *)scrollBar + 0x28) + 0x34) = 1;
        *(u8 *)(*(u8 **)((u8 *)scrollBar + 0x24) + 0x54) = 0;
        *(u8 *)(*(u8 **)((u8 *)scrollBar + 0x28) + 0x54) = 0;
    }
}

void fn_80057860(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = arg1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x14) - M2C_FIELD(arg0, s32 *, 0x18);
    if (var_r4 > temp_r0) {
        var_r4 = temp_r0;
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_r4;
}

void fn_80057880(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = arg1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x14);
    if (var_r4 > temp_r0) {
        var_r4 = temp_r0;
    }
    M2C_FIELD(arg0, s32 *, 0x18) = var_r4;
}

void fn_80057898(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x14) = arg1;
}

void fn_800578A0(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0xC) = farg0;
}

void fn_800578A8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_800578F0(void *arg0, s16 arg1);


void *fn_80057998(void *arg0);


void *fn_80057A10(void *arg0, s16 arg1);


void *fn_80057A64(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_80057AE0(void *arg0);
#pragma use_lmw_stmw reset
void fn_80057E54(void *arg0, s8 arg1);


void fn_80057E5C(void *arg0, s8 arg1);


void fn_80057E64(void *arg0, s8 arg1);


void fn_80057E6C(void *arg0);


void fn_80057E90(void *arg0, f32 farg0);


void fn_80057E98(void *arg0, s32 arg1, s32 arg2);


extern u8 lbl_80285B6C[16];
void fn_80057EDC(void);


/* Create a process that links two named nodes on a GActor; assert if either is missing. */
s32 fn_80057F04(s32 actor, s32 nodeNameA, s32 nodeNameB, s32 parent);


void fn_80057FD4(void *arg0, u32 arg1);


void fn_80058008(void *arg0);


void fn_8005806C(void *arg0);
#pragma use_lmw_stmw on
void fn_800581A4(void *arg0);
#pragma use_lmw_stmw reset

void fn_800588EC(s32 arg0);


void fn_80058910(void *arg0, u8 arg1);
#pragma scheduling on
void fn_80058970(void *arg0, u8 *arg1);
#pragma use_lmw_stmw on
void fn_80058A0C(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void fn_80058C6C(void *arg0);
#pragma use_lmw_stmw reset
void fn_80058D84(void *arg0);
#pragma optimization_level reset
void fn_8005902C(s32 arg0, s16 arg1);


void fn_8005906C(void *arg0);


void fn_800590CC(void *arg0);


void *fn_800590D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_80059138(s32 arg0, s32 arg1, s32 arg2, u32 arg3);


void fn_800591A0(void *arg0);


void fn_800591CC(void *arg0);


void *fn_80059208(s32 arg0, s32 arg1);


void fn_80059240(void *arg0);
#pragma use_lmw_stmw on
void fn_8005926C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#pragma use_lmw_stmw reset
f32 fn_80059440(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma optimize_for_size reset
f32 fn_80059500(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma use_lmw_stmw on
void fn_8005956C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0);

void fn_800599D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_80059A4C(s32 x, s32 y, s32 w, s32 h);


void fn_80059C2C(s32 x, s32 y, s32 w, s32 h, u8 *alpha);


f32 fn_80059EB8(s32 arg0, s32 arg1, f32 farg0, f32 farg1);


f32 fn_80059F64(f32 farg0, f32 farg1, f32 farg2, f32 farg3);


f32 fn_80059F78(s32 n, f32 a, f32 b, f32 c, f32 d);


f32 fn_8005A028(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);


void fn_8005A0E0(void *arg0, void *arg1, f32 *arg2);


void fn_8005A1E8(void *arg0, f32 *arg1, f32 *arg2);
#include "global.h"
#include "structs.h"

extern u16 lbl_80285BB0[16];
