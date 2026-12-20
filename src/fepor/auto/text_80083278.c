// Segment 0x80083278-0x800832c0 of fepor unit text_80081CF4 (tools/carve.py).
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

#pragma use_lmw_stmw on
void fn_80081CF4(void *arg0);

void fn_80082298(void *arg0, s32 arg1, f32 farg0, f32 farg1);
#pragma use_lmw_stmw on
#pragma global_optimizer on
void fn_80083278(void *arg0) {
extern u8 lbl_80330EAC[];
extern const f32 lbl_80369430, lbl_803695C8;
f64 x=lbl_80369430;
f32 y=lbl_803695C8;
x=(f32)x+*(f32*)((u8*)arg0+0x14);
y+=*(f32*)((u8*)arg0+0x18);
fn_80082298(lbl_80330EAC,1,x,y);
}
  
#pragma opt_common_subs off
#pragma use_lmw_stmw off
void fn_800832C0(void *arg0, f32 farg0, f32 farg1);
