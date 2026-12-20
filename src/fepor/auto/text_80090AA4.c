// Segment 0x80090aa4-0x80090c50 of fepor unit text_80090874 (tools/carve.py).
// Segment 0x80090874-0x800910d8 of fepor unit text_80090480 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_80369754;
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
#pragma push
#pragma use_lmw_stmw on
void fn_80090990(void *arg0);
#pragma pop


#pragma use_lmw_stmw on
void fn_80090AA4(void *arg0, s32 arg1) {
    void fn_8008BA80(void *, s32, s32, s32);
    void fn_8007D044(s32, u8, f32, f32, f32, f32);
    void fn_8008CD64(f32);
    void fn_8008CD34(void);
    s8 fn_8003B2D0(void *);
    void *fn_8000E0E4(char *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_8010418C(void *, s32);
    s32 fn_8010424C(void *);
    void fn_8005AC24(void *, s32, s32, s32);

    extern const f32 lbl_80369764;
    extern f32 lbl_80369780;
    extern f32 lbl_80369784;
    extern f32 lbl_80369790;
    extern f32 lbl_80369768;
    extern char lbl_8026CD60[];
    extern u8 lbl_802F0308[];

    s32 healAmount;
    s32 healedHp;
    s32 maxHp;
    void *text;
    s32 maxHp2;
    u8 *self;
    s32 hp;
    void *text2;
    void *drawer;
    s32 x;
    s32 i;
    u8 *p;
    f32 f1, f2, f3, f4;

    healAmount = arg1;
    self = (u8 *)arg0;

    fn_8008BA80(self, 0, 0, 0);

    p = *(u8 **)(self + 0x190);
    f1 = lbl_80369764;
    f2 = lbl_80369780;
    f3 = lbl_80369784;
    f4 = lbl_80369790;
    fn_8007D044(0xB3, p[8], f1, f2, f3, f4);

    fn_8008CD64(lbl_80369768);
    fn_8008CD34();

    healedHp = healAmount + (s8)self[0x1A8];

    if (healedHp > fn_8003B2D0(self)) {
        healedHp = fn_8003B2D0(self);
    }

    hp = self[0x1A8];
    maxHp = (s8)fn_8003B2D0(self);

    text = fn_8000E0E4(lbl_8026CD60 + 0x111);

    maxHp2 = (s8)fn_8003B2D0(self);
    text2 = fn_8000E0E4(lbl_8026CD60 + 0x111);

    fn_8001003C(
        0x10,
        0x2C,
        1,
        1,
        0,
        (lbl_80369754),
        lbl_80369764,
        lbl_8026CD60 + 0x168,
        text2,
        (s8)hp,
        maxHp2,
        text,
        healedHp,
        maxHp
    );

    text2 = fn_8000E0E4(lbl_8026CD60 + 0x135);

    fn_8001003C(
        0x10,
        0x48,
        1,
        1,
        0,
        (lbl_80369754),
        lbl_80369764,
        lbl_8026CD60 + 0x12D,
        text2
    );

    i = 0;
    x = 0x48;

    while (i < fn_8010424C(self + 0x1A4)) {
        fn_8005AC24(
            lbl_802F0308,
            x,
            0x4A,
            fn_8010418C(self + 0x1A4, i)
        );
        x += 0x1A;
        i++;
    }
}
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
