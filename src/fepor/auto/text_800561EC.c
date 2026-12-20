// Segment 0x800561ec-0x80056580 of fepor unit text_80055C74 (tools/carve.py).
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


void fn_800561EC(void *arg0) {
#pragma opt_common_subs off
    void fn_8000C188(void *);
    extern u32 lbl_80369100;
    extern f64 lbl_80369118;
    extern f64 lbl_80369120;
    extern const f32 lbl_80369108;
    extern f32 lbl_8036910C;
    extern f32 lbl_80369110;
    extern f32 lbl_80369114;
    u8 sp8[4];
    s32 half;
    s32 period;
    s32 pos;
    s32 t;
    f32 f;
    f32 scale;
    f32 zero;
    u8 *dst;
    u8 c0, c1, c2;
    u8 r, g, b;

    *(u32 *)sp8 = lbl_80369100;
    switch (*(u8 *)((u8 *)arg0 + 0x31)) {
    case 0:
        *(s16 *)((u8 *)arg0 + 0x36) += 1;
        if (*(s16 *)((u8 *)arg0 + 0x36) >= *(s16 *)((u8 *)arg0 + 0x34)) {
            *(s16 *)((u8 *)arg0 + 0x36) = *(s16 *)((u8 *)arg0 + 0x34);
            fn_8000C188(arg0);
        }
        period = *(s16 *)((u8 *)arg0 + 0x34);
        pos = *(s16 *)((u8 *)arg0 + 0x36);
        half = period >> 1;
        pos = pos % period;
        if (pos < half) {
            f = lbl_80369108 + (((f32)pos * lbl_8036910C) / (f32)half);
        } else {
            f = lbl_8036910C + (((f32)(pos - half) * lbl_80369110) / (f32)half);
        }
        t = (s32)f;
        c0 = *(u8 *)((u8 *)arg0 + 0x38);
        c1 = *(u8 *)((u8 *)arg0 + 0x39);
        c2 = *(u8 *)((u8 *)arg0 + 0x3A);
        dst = *(u8 **)((u8 *)arg0 + 0x4C);
        scale = lbl_80369114;
        zero = lbl_80369108;
        r = (u8)(((f32)t * ((f32)c0 - zero)) * scale + zero);
        g = (u8)(((f32)t * ((f32)c1 - zero)) * scale + zero);
        b = (u8)(((f32)t * ((f32)c2 - zero)) * scale + zero);
        dst[4] = r;
        sp8[0] = r;
        dst[5] = g;
        sp8[1] = g;
        dst[6] = b;
        sp8[2] = b;
        dst[7] = sp8[3];
        break;
    case 1:
        *(s16 *)((u8 *)arg0 + 0x36) += *(s8 *)((u8 *)arg0 + 0x32);
        if (*(s16 *)((u8 *)arg0 + 0x36) <= 0) {
            *(s16 *)((u8 *)arg0 + 0x36) = 0;
            fn_8000C188(arg0);
        }
        if (*(s16 *)((u8 *)arg0 + 0x36) >= *(s16 *)((u8 *)arg0 + 0x34)) {
            *(s16 *)((u8 *)arg0 + 0x36) = *(s16 *)((u8 *)arg0 + 0x34);
        }
        c1 = *(u8 *)((u8 *)arg0 + 0x39);
        c0 = *(u8 *)((u8 *)arg0 + 0x38);
        pos = *(s16 *)((u8 *)arg0 + 0x36);
        c2 = *(u8 *)((u8 *)arg0 + 0x3A);
        period = *(s16 *)((u8 *)arg0 + 0x34);
        dst = *(u8 **)((u8 *)arg0 + 0x4C);
        r = (u8)(lbl_80369108 + ((f32)pos * ((f32)c0 - lbl_80369108)) / (f32)period);
        g = (u8)(lbl_80369108 + ((f32)pos * ((f32)c1 - lbl_80369108)) / (f32)period);
        b = (u8)(lbl_80369108 + ((f32)pos * ((f32)c2 - lbl_80369108)) / (f32)period);
        dst[4] = r;
        dst[5] = g;
        dst[6] = b;
        sp8[0] = r;
        sp8[1] = g;
        sp8[2] = b;
        dst[7] = sp8[3];
        break;
    }
}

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
