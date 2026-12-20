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

void fn_80091858(void) {
    void fn_8000BF00(void *);
    extern u32 lbl_803120A0[8];
    extern u8 lbl_80289A38[];
    extern s32 lbl_803674F8;
    s32 i;

    lbl_803674F8 = 0;
    for (i = 0; i < 8; i++) {
        lbl_803120A0[i] = 0;
    }
    fn_8000BF00(lbl_80289A38);
}

void fn_800918B0(void) {
    /* Assign increasing +0x28 priorities to queued processes (newest first), then clear the queue count. */
    extern void *lbl_803120A0[];
    extern s32 lbl_803674F8;
    s32 priority;
    s32 i;

    if (lbl_803674F8 == 0) {
        return;
    }
    priority = 0x14;
    for (i = lbl_803674F8 - 1; i >= 0; i--) {
        *(s16 *)((u8 *)lbl_803120A0[i] + 0x28) = priority;
        priority += 4;
    }
    lbl_803674F8 = 0;
}

