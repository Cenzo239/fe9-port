// Segment 0x80083e34-0x80083f08 of fepor unit text_80083DC0 (tools/carve.py).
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

void fn_80083DC0(void *arg0);


void fn_80083E34(s32 arg0) {
    void fn_80081CF4(s32);
    void fn_80083278(s32);
    void fn_80083DC0(s32);
    fn_80083DC0(arg0);
    fn_80083278(arg0);
    fn_80081CF4(arg0);
}

void fn_80083E70(void *arg0) {
    void fn_8000A258(void);
    void fn_80009B8C(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A248(void);
    void fn_80083E34(s32);
    void fn_80081CB0(s32);
    void fn_8007F7F8(s32);
    extern f32 lbl_80369418;
    extern f32 lbl_803695E0;
    extern f32 lbl_80369430;
    s8 temp;

    fn_8000A258();
    fn_80009B8C(*(u8 *)((u8 *)arg0 + 0xa));
    fn_80009D74(lbl_80369418, lbl_80369418, lbl_803695E0, lbl_80369430);
    fn_8000A248();
    temp = *(s8 *)((u8 *)arg0 + 9);
    switch (temp) {
    case 0:
        fn_80083E34((s32)arg0);
        break;
    case 1:
        fn_80081CB0((s32)arg0);
        break;
    case 2:
        fn_8007F7F8((s32)arg0);
        break;
    }
}

#pragma use_lmw_stmw on
void fn_80083F08(void *arg0);
#pragma use_lmw_stmw reset
