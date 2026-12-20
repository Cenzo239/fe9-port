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

void fn_80095850(void *arg0) {
    void *fn_80018ADC(void);
    void fn_80018AE4(void);
    void fn_80019384(void *, s32);
    extern f32 lbl_803697C0;
    void *temp;

    temp = fn_80018ADC();
    *(f32 *)((u8 *)temp + 8) = *(f32 *)((u8 *)arg0 + 0x30);
    fn_80019384(temp, *(s32 *)((u8 *)arg0 + 0x60));
    *(f32 *)((u8 *)temp + 0x70) = lbl_803697C0;
    fn_80018AE4();
}

s32 fn_800958A4(s32 arg0) { extern u8 lbl_80330EAC[]; s32 *p = (s32 *)lbl_80330EAC; p += (arg0 != 0); return p[0x32F]; }

