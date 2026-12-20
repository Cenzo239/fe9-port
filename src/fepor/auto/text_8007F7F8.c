/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void fn_8007F410__pt(void *) __asm__(FE9_SYM_PFX "fn_8007F410");
#endif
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

void fn_8007F7F8(s32 arg0) {
    void fn_8007DFE0(s32);
    void fn_8007E2C4(s32);
    void fn_8007E764(s32);
    void fn_8007EAD8(s32);
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_8007F410__pt(fe9_i2p((u32)arg0));
#else
    void fn_8007F410(void *);
    fn_8007F410((void *)arg0);
#endif
    fn_8007EAD8(arg0);
    fn_8007E764(arg0);
    fn_8007E2C4(arg0);
    fn_8007DFE0(arg0);
}

