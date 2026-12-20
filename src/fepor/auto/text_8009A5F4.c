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

void fn_8009A5F4(void) {
    void fn_8000BF00(void *);
    extern u8 lbl_80289EB8[16];
    fn_8000BF00(lbl_80289EB8);
}

void fn_8009A61C(s32 arg0) {
    void *fn_8000CAF0(void *, s32);
    extern u8 lbl_80289EB8[16];
    fn_8000CAF0(lbl_80289EB8, arg0);
}

#pragma scheduling off
#pragma global_optimizer off
void fn_8009A648(void *arg0) {
    extern f32 lbl_803697E0;
    s32 z;
    f32 f;

    z = 0;
    f = lbl_803697E0;
    ((u8 *)arg0)[0x3E] = (u8)z;
    *(f32 *)((u8 *)arg0 + 0x30) = f;
    ((u8 *)arg0)[0x3D] = (u8)z;
}
#pragma scheduling off
#pragma global_optimizer off
void fn_8009A660(u8 *arg0) {
    extern f32 lbl_803697E4;
    u8 t;
    f32 f;

    t = arg0[0x40];
    f = lbl_803697E4;
    arg0[0x3E] = t;
    *(f32 *)(arg0 + 0x30) = f;
    arg0[0x3D] = arg0[0x3F];
}
#pragma global_optimizer reset
#pragma scheduling on
