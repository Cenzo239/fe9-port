// Segment 0x80056b0c-0x800576d4 of fepor unit text_80055C74 (tools/carve.py).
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


void fn_80056B0C(void *arg0) {
    void fn_800072B0(s32 *, s32 *, s32 *, s32 *);
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B28(void);
    void fn_80009B8C(u8);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010770(u8 *, s32, f32);
    s32 fn_80010B78(u8 *, s32, f32);
    extern s32 lbl_803690D8;
    extern s32 lbl_803690DC;
    extern s32 lbl_803690E0;
    extern s32 lbl_803690E4;
    extern s32 lbl_803690E8;
    extern s32 lbl_803690EC;
    extern s32 lbl_803690F0;
    extern s32 lbl_803690F4;
    extern s32 lbl_803690F8;
    extern s32 lbl_803690FC;
    extern f32 lbl_80369108;
    extern f32 lbl_8036912C;
    extern f32 lbl_80369138;
    extern s32 lbl_8036C41C;
    extern s32 lbl_8036C420;
    extern s32 lbl_8036C424;
    extern s32 lbl_8036C428;
    extern s32 lbl_8036C42C;
    extern s32 lbl_8036C430;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r30;
    s32 temp_r3_2;
    s32 temp_r5;
    s32 temp_r4;
    u8 *temp_r3;
    u8 temp_r0;

    fn_8000A258();
    fn_80009B8C(*(u8 *)((u8 *)arg0 + 3));
    fn_80009D74(lbl_80369108, *(f32 *)((u8 *)arg0 + 0xC), lbl_8036912C + *(f32 *)((u8 *)arg0 + 0x10), lbl_8036912C);
    fn_8000A174(0, 0x12);
    fn_8000A248();
    temp_r0 = *(u8 *)((u8 *)arg0 + 0);
    temp_r30 = (s16)(*(s16 *)((u8 *)arg0 + 4) / 3);
    switch ((s32)temp_r0) {
    case 0:
        fn_80007898(3);
        fn_80007838(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108);
        fn_80007818(lbl_80369138, (f32)temp_r30, lbl_80369108, lbl_80369108);
        sp38 = lbl_803690DC;
        sp3C = lbl_803690D8;
        sp40 = lbl_8036C420;
        sp44 = lbl_8036C41C;
        fn_800072B0(&sp44, &sp40, &sp3C, &sp38);
        fn_800075D8();
        fn_80007884();
        fn_80007898(1);
        fn_80007838(lbl_80369108, (f32)temp_r30, lbl_80369108, lbl_80369108);
        temp_r30 = temp_r30 + temp_r30;
        fn_80007818(lbl_80369138, (f32)temp_r30, lbl_80369108, lbl_80369108);
        fn_800076AC(0, 0, 0, 0xFF);
        fn_800075D8();
        fn_80007884();
        fn_80007898(3);
        fn_80007838(lbl_80369108, (f32)temp_r30, lbl_80369108, lbl_80369108);
        fn_80007818(lbl_80369138, (f32)*(s16 *)((u8 *)arg0 + 4), lbl_80369108, lbl_80369108);
        sp28 = lbl_8036C428;
        sp2C = lbl_8036C424;
        sp30 = lbl_803690E4;
        sp34 = lbl_803690E0;
        fn_800072B0(&sp34, &sp30, &sp2C, &sp28);
        fn_800075D8();
        fn_80007884();
        break;
    case 1:
        fn_80007898(3);
        fn_80007838(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108);
        fn_80007818(lbl_80369138, (f32)temp_r30, lbl_80369108, lbl_80369108);
        sp18 = lbl_803690EC;
        sp1C = lbl_803690E8;
        sp20 = lbl_8036C430;
        sp24 = lbl_8036C42C;
        fn_800072B0(&sp24, &sp20, &sp1C, &sp18);
        fn_800075D8();
        fn_80007884();
        fn_80007898(1);
        fn_80007838(lbl_80369108, (f32)temp_r30, lbl_80369108, lbl_80369108);
        fn_80007818(lbl_80369138, (f32)*(s16 *)((u8 *)arg0 + 4), lbl_80369108, lbl_80369108);
        fn_800076AC(0, 0, 0, 0xFF);
        fn_800075D8();
        fn_80007884();
        break;
    case 2:
        fn_80007898(1);
        fn_80007838(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108);
        temp_r30 = temp_r30 + temp_r30;
        fn_80007818(lbl_80369138, (f32)temp_r30, lbl_80369108, lbl_80369108);
        fn_800076AC(0, 0, 0, 0xFF);
        fn_800075D8();
        fn_80007884();
        fn_80007898(3);
        fn_80007838(lbl_80369108, (f32)temp_r30, lbl_80369108, lbl_80369108);
        fn_80007818(lbl_80369138, (f32)*(s16 *)((u8 *)arg0 + 4), lbl_80369108, lbl_80369108);
        sp8 = lbl_803690FC;
        spC = lbl_803690F8;
        sp10 = lbl_803690F4;
        sp14 = lbl_803690F0;
        fn_800072B0(&sp14, &sp10, &spC, &sp8);
        fn_800075D8();
        fn_80007884();
        break;
    }
    temp_r3 = *(u8 **)((u8 *)arg0 + 0x14);
    if ((temp_r3 != NULL) && ((s8)*temp_r3 != 0)) {
        fn_8000A258();
        fn_80009D74(*(f32 *)((u8 *)arg0 + 8), *(f32 *)((u8 *)arg0 + 0xC), *(f32 *)((u8 *)arg0 + 0x10), lbl_8036912C);
        fn_8000A174(0, 0x13);
        fn_8000A248();
        temp_r30 = fn_80010B78(*(u8 **)((u8 *)arg0 + 0x14), -1, lbl_8036912C);
        temp_r3_2 = fn_80010770(*(u8 **)((u8 *)arg0 + 0x14), -1, lbl_8036912C);
        fn_8001003C((s16)((0x260 - temp_r30) / 2), (s16)((*(s16 *)((u8 *)arg0 + 4) - temp_r3_2) / 2), 1, 1, 0, lbl_8036912C, lbl_80369108, (const char *)(*(u8 **)((u8 *)arg0 + 0x14)));
    }
    fn_80009B28();
}

#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80057020(void *arg0) {
    struct Obj80057020 {
        u8 pad[0x2C];
        virtual u8 v0() = 0;
        virtual u8 v1() = 0;
        virtual u8 v2() = 0;
        virtual u8 v3() = 0;
        virtual u8 v4() = 0;
        virtual u8 v5() = 0;
    };
    void fn_800075D8(void);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, u8, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_80057AE0(void *);
    extern f32 lbl_80369108;
    extern f64 lbl_80369118;
    extern f32 lbl_8036912C;
    extern f32 lbl_80369148;
    extern f32 lbl_8036914C;
    typedef u8 (*VFn)(void *);
    s32 temp_r25;
    s32 var_r31;
    s32 temp_r30;
    s32 temp_r29;
    s32 var_r28;
    s32 var_r27;
    s32 temp_r4;
    void *temp_r3;

    (void)lbl_80369118;
    var_r31 = *(s32 *)((u8 *)arg0 + 0x10);
    temp_r29 = (s32)*(f32 *)((u8 *)arg0 + 4);
    var_r28 = (s32)*(f32 *)((u8 *)arg0 + 8);
    if (*(void **)((u8 *)arg0 + 0x24) != NULL) {
        var_r28 += 8;
        var_r31 -= 0x10;
    }
    if (var_r31 < 0x10) {
        return;
    }
    fn_8000A258();
    fn_80009D74((f32)temp_r29, (f32)var_r28, lbl_8036912C + *(f32 *)((u8 *)arg0 + 0xC), lbl_8036912C);
    fn_80009F90(*(s32 *)arg0, (u8)((Obj80057020 *)arg0)->v3(), 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_8000770C(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369148, lbl_8036914C);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009D74((f32)temp_r29, (f32)(var_r28 + 8), lbl_8036912C + *(f32 *)((u8 *)arg0 + 0xC), lbl_8036912C);
    fn_80009F90(*(s32 *)arg0, (u8)((Obj80057020 *)arg0)->v4(), 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_8000770C(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369148, (f32)(var_r31 - 0x10));
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    temp_r30 = var_r28 + var_r31;
    fn_80009D74((f32)temp_r29, (f32)(temp_r30 - 8), lbl_8036912C + *(f32 *)((u8 *)arg0 + 0xC), lbl_8036912C);
    fn_80009F90(*(s32 *)arg0, (u8)((Obj80057020 *)arg0)->v5(), 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_8000770C(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369148, lbl_8036914C);
    fn_800075D8();
    fn_80007884();
    temp_r4 = *(s32 *)((u8 *)arg0 + 0x14);
    temp_r25 = (var_r31 * *(s32 *)((u8 *)arg0 + 0x1C)) / temp_r4;
    var_r27 = (var_r31 * *(s32 *)((u8 *)arg0 + 0x18)) / temp_r4;
    if (temp_r25 + var_r27 > var_r31) {
        var_r27 = var_r31 - var_r27;
    }
    if (var_r27 < 0x10) {
        if (var_r27 <= 4) {
            var_r27 = 4;
        }
        fn_8000A258();
        fn_80009D74((f32)temp_r29, (f32)(var_r28 + temp_r25), *(f32 *)((u8 *)arg0 + 0xC), lbl_8036912C);
        fn_80009F90(*(s32 *)arg0, (u8)((Obj80057020 *)arg0)->v1(), 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369148, (f32)var_r27);
        fn_800075D8();
        fn_80007884();
    } else {
        s32 mid;
        fn_8000A258();
        mid = var_r28 + temp_r25;
        fn_80009D74((f32)temp_r29, (f32)mid, *(f32 *)((u8 *)arg0 + 0xC), lbl_8036912C);
        fn_80009F90(*(s32 *)arg0, (u8)((Obj80057020 *)arg0)->v0(), 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369148, lbl_8036914C);
        fn_800075D8();
        fn_80007884();
        fn_8000A258();
        fn_80009D74((f32)temp_r29, (f32)(mid + 8), *(f32 *)((u8 *)arg0 + 0xC), lbl_8036912C);
        fn_80009F90(*(s32 *)arg0, (u8)((Obj80057020 *)arg0)->v1(), 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369148, (f32)(var_r27 - 0x10));
        fn_800075D8();
        fn_80007884();
        fn_8000A258();
        fn_80009D74((f32)temp_r29, (f32)(var_r27 + mid - 8), *(f32 *)((u8 *)arg0 + 0xC), lbl_8036912C);
        fn_80009F90(*(s32 *)arg0, (u8)((Obj80057020 *)arg0)->v2(), 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369108, lbl_80369148, lbl_8036914C);
        fn_800075D8();
        fn_80007884();
    }
    temp_r3 = *(void **)((u8 *)arg0 + 0x24);
    if (temp_r3 != NULL) {
        if (*(s32 *)((u8 *)arg0 + 0x1C) <= 0) {
            *((u8 *)temp_r3 + 0x55) = 0;
        } else {
            *((u8 *)temp_r3 + 0x55) = 1;
        }
        if (*(s32 *)((u8 *)arg0 + 0x1C) + *(s32 *)((u8 *)arg0 + 0x18) >= *(s32 *)((u8 *)arg0 + 0x14)) {
            *((u8 *)*(void **)((u8 *)arg0 + 0x28) + 0x55) = 0;
        } else {
            *((u8 *)*(void **)((u8 *)arg0 + 0x28) + 0x55) = 1;
        }
        {
            void *b = *(void **)((u8 *)arg0 + 0x24);
            *(f32 *)((u8 *)b + 0x38) = (f32)(temp_r29 + 5);
            *(f32 *)((u8 *)b + 0x3C) = (f32)(var_r28 - 8);
            *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x24) + 0x40) = *(f32 *)((u8 *)arg0 + 0xC);
            fn_80057AE0(*(void **)((u8 *)arg0 + 0x24));
        }
        {
            void *b = *(void **)((u8 *)arg0 + 0x28);
            *(f32 *)((u8 *)b + 0x38) = (f32)(temp_r29 + 5);
            *(f32 *)((u8 *)b + 0x3C) = (f32)(temp_r30 + 8);
            *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x28) + 0x40) = *(f32 *)((u8 *)arg0 + 0xC);
            fn_80057AE0(*(void **)((u8 *)arg0 + 0x28));
        }
        if (*(s32 *)((u8 *)arg0 + 0x1C) < *(s32 *)((u8 *)arg0 + 0x20)) {
            void *b = *(void **)((u8 *)arg0 + 0x24);
            if (*((u8 *)b + 0x54) != 0) {
                *(s32 *)((u8 *)b + 0x4C) = 0x1E;
            } else {
                *(s32 *)((u8 *)b + 0x4C) = 1;
            }
        }
        if (*(s32 *)((u8 *)arg0 + 0x1C) > *(s32 *)((u8 *)arg0 + 0x20)) {
            void *b = *(void **)((u8 *)arg0 + 0x28);
            if (*((u8 *)b + 0x54) != 0) {
                *(s32 *)((u8 *)b + 0x4C) = 0x1E;
            } else {
                *(s32 *)((u8 *)b + 0x4C) = 1;
            }
        }
    }
    *(s32 *)((u8 *)arg0 + 0x20) = *(s32 *)((u8 *)arg0 + 0x1C);
}
#pragma cplusplus reset
#pragma pop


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
