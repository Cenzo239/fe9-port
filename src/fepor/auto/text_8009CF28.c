// Segment 0x8009cf28-0x8009d0e8 of fepor unit text_8009B55C (tools/carve.py).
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

void fn_8009B55C(s32 tex, s32 mode, f32 x, f32 y);


void fn_8009B738(s32 arg0, s32 arg1);


void fn_8009B900(s32 arg0, s32 arg1);


/* Draw the debug guide rectangle and optional T/E markers from lbl_80367110. */
void fn_8009CF28(void) {
    void fn_80007124(u8 *);
    void fn_80007790(f32, f32, f32, f32);
    void fn_80007858(f32, f32);
    void fn_80007898(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_80007884(void);
    extern u8 lbl_8026D568[];
    extern s32 lbl_80367110;
    extern f32 lbl_803698FC;
    extern f32 lbl_80369900;
    extern f32 lbl_8036992C;
    extern f32 lbl_80369930;
    extern f32 lbl_80369934;
    extern f32 lbl_80369938;
    extern f32 lbl_8036993C;
    extern f32 lbl_80369940;
    extern f32 lbl_80369944;
    extern f32 lbl_80369948;
    extern f32 lbl_8036994C;
    extern f32 lbl_80369950;
    extern f32 lbl_80369954;
    extern f32 lbl_80369958;
    extern f32 lbl_8036995C;
    extern f32 lbl_80369960;
    extern f32 lbl_80369964;
    extern f32 lbl_80369968;

    fn_8000A258();
    fn_80009D74(lbl_803698FC, lbl_803698FC, lbl_803698FC, lbl_80369900);
    fn_8000A174(0, 0);
    fn_8000A248();
    fn_80007898(4);
    fn_80007790(lbl_80369930, lbl_80369934, lbl_80369938, lbl_80369934);
    fn_80007884();
    fn_80007898(4);
    fn_80007790(lbl_80369938, lbl_80369934, lbl_80369938, lbl_8036993C);
    fn_80007884();
    fn_80007898(4);
    fn_80007790(lbl_80369938, lbl_8036993C, lbl_80369930, lbl_8036993C);
    fn_80007884();
    fn_80007898(4);
    fn_80007790(lbl_80369930, lbl_80369934, lbl_80369930, lbl_8036993C);
    fn_80007884();
    fn_80007898(4);
    fn_80007790(lbl_80369940, lbl_80369944, lbl_80369948, lbl_80369944);
    fn_80007884();
    fn_80007898(4);
    fn_80007790(lbl_8036992C, lbl_8036994C, lbl_8036992C, lbl_80369950);
    fn_80007884();
    fn_80007898(4);
    fn_80007790(lbl_80369954, lbl_80369944, lbl_80369958, lbl_80369944);
    fn_80007884();
    fn_80007898(4);
    fn_80007790(lbl_8036995C, lbl_80369960, lbl_8036995C, lbl_80369964);
    fn_80007884();
    fn_8000A258();
    fn_8000A174(0, 3);
    fn_8000A248();
    if (lbl_80367110 & 2) {
        fn_80007898(7);
        fn_80007858(lbl_80369930, lbl_80369934);
        fn_80007124(lbl_8026D568 + 0x47);
        fn_80007884();
    }
    if (lbl_80367110 & 1) {
        fn_80007898(7);
        fn_80007858(lbl_80369968, lbl_80369934);
        fn_80007124(lbl_8026D568 + 0x49);
        fn_80007884();
    }
}

void fn_8009D0E8(s32 arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_8009D95C(s32 arg0, s32 arg1);
#pragma use_lmw_stmw reset
void fn_8009E574(void);


void fn_8009E588(void);


void fn_8009E5B4(void);


void fn_8009E5F8(void);


void fn_8009E638(void);


void fn_8009E64C(void);


void fn_8009E688(void);


void fn_8009E6B4(void);


void fn_8009E6F0(void);


void fn_8009E71C(void);


void fn_8009E774(void);


void fn_8009E7A0(void);


void fn_8009E7DC(void);


void fn_8009E808(void);


void fn_8009E844(void);


void fn_8009E870(void);


void fn_8009E9A0(void);


void fn_8009E9D0(void);
