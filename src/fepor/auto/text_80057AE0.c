// Segment 0x80057ae0-0x80057e54 of fepor unit text_80055C74 (tools/carve.py).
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
void fn_800576D4(void *scrollBar, u8 create);


void fn_80057860(void *arg0, s32 arg1);


void fn_80057880(void *arg0, s32 arg1);


void fn_80057898(void *arg0, s32 arg1);


void fn_800578A0(void *arg0, f32 farg0);


void fn_800578A8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_800578F0(void *arg0, s16 arg1);


void *fn_80057998(void *arg0);


void *fn_80057A10(void *arg0, s16 arg1);


void *fn_80057A64(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_80057AE0(void *arg0) {
    void fn_80007538(void);
    void fn_800075D8(void);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    extern const f32 lbl_80369108;
    extern const f32 lbl_8036912C;
    extern const f32 lbl_80369134;
    extern const f32 lbl_80369150;
    extern const f32 lbl_80369154;
    s32 var_r27;
    s32 var_r26;
    void *temp_r28;
    s32 temp_r31;
    s32 var_r30;
    s32 var_r29;
    s32 temp_r0;
    s32 temp_r3;
    f32 temp_f6;
    f32 temp_f0;
    f32 temp_f3;

    temp_r28 = arg0;
    *(s32 *)((u8 *)temp_r28 + 0x48) = *(s32 *)((u8 *)temp_r28 + 0x48) + 1;
    if (*(s32 *)((u8 *)temp_r28 + 0x4C) > 0) {
        *(s32 *)((u8 *)temp_r28 + 0x48) = *(s32 *)((u8 *)temp_r28 + 0x48) + 1;
        *(s32 *)((u8 *)temp_r28 + 0x4C) = *(s32 *)((u8 *)temp_r28 + 0x4C) - 1;
    }
    temp_r0 = *(s32 *)((u8 *)temp_r28 + 0x48);
    temp_r3 = *(s32 *)((u8 *)temp_r28 + 0x50);
    if (temp_r0 >= temp_r3) {
        *(s32 *)((u8 *)temp_r28 + 0x48) = temp_r0 - temp_r3;
    }
    temp_r31 = (s32)(lbl_80369108 + (((f32)*(s32 *)((u8 *)temp_r28 + 0x48) * lbl_80369150) / (f32)*(s32 *)((u8 *)temp_r28 + 0x50)));
    if (*(u8 *)((u8 *)temp_r28 + 0x55) != 0) {
        var_r30 = 0x10;
        var_r29 = 0x20;
        var_r27 = 0;
        if (*(u8 *)((u8 *)temp_r28 + 0x34) == 1) {
            var_r27 = 1;
            var_r30 = var_r30 / 2;
            var_r29 = var_r29 / 2;
        }
        fn_8000A258();
        fn_80009D74(*(f32 *)((u8 *)temp_r28 + 0x38), *(f32 *)((u8 *)temp_r28 + 0x3C), *(f32 *)((u8 *)temp_r28 + 0x40), lbl_8036912C);
        fn_80009F90(*(s32 *)((u8 *)temp_r28 + 0x30), var_r27, 0x11);
        fn_8000A248();
        var_r27 = (-var_r30) / 2;
        var_r26 = (-var_r29) / 2;
        if (*(u8 *)((u8 *)temp_r28 + 0x54) != 0) {
            temp_r0 = *(s32 *)((u8 *)temp_r28 + 0x4C);
            temp_r3 = *(s32 *)((u8 *)temp_r28 + 0x44);
            temp_f6 = lbl_80369154 * lbl_80369154;
            temp_f0 = lbl_80369154 - (f32)temp_r0;
            temp_f3 = lbl_80369134;
            temp_r3 = (s32)(lbl_80369108 + (temp_f3 - ((temp_f3 * (temp_f0 * temp_f0)) / temp_f6)));
            if (temp_r3 != 4) { /* WRONG - using adj */ }
            switch (*(s32 *)((u8 *)temp_r28 + 0x44)) {
            case 8:
                var_r27 -= temp_r3;
                break;
            case 4:
                var_r27 += temp_r3;
                break;
            case 1:
                var_r27 -= temp_r3;
                break;
            case 2:
                var_r27 += temp_r3;
                break;
            }
        }
        fn_80007898(2);
        switch (*(s32 *)((u8 *)temp_r28 + 0x44)) {
        case 8:
        case 4:
            fn_800077D8((f32)var_r26, (f32)var_r27, (f32)var_r29, (f32)var_r30);
            break;
        default:
            fn_800077D8((f32)var_r27, (f32)var_r26, (f32)var_r30, (f32)var_r29);
            break;
        }
        fn_800077B0((f32)(temp_r31 * var_r30), lbl_80369108, (f32)var_r30, (f32)var_r29);
        fn_800075D8();
        switch (*(s32 *)((u8 *)temp_r28 + 0x44)) {
        case 4:
            fn_80007538();
        case 2:
            fn_80007538();
        case 8:
            fn_80007538();
            break;
        case 1:
            break;
        }
        fn_80007884();
    }
}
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
