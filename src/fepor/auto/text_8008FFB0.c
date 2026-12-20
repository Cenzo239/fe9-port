// Segment 0x8008ffb0-0x800900f4 of fepor unit text_8008FE5C (tools/carve.py).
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

void fn_8008FE5C(u8 *arg0);
#pragma use_lmw_stmw on
/* Draw up to three fn_8000E0E4 strings centered in a message panel. */
void fn_8008FFB0(s32 x, s32 y, u32 msg1, u32 msg2, u32 msg3) {
    void *fn_8000E0E4(u32);
    void fn_8001019C(s16, s16, u8, void *, ...);
    s32 fn_80010B78(void *, s32, f32);
    s32 fn_8008B1B0(s32, s32);
    extern f32 lbl_80369754;
    void *text;
    void *text2;
    s32 panelW;
    s32 pad;
    s32 pad2;
    s32 pad3;
    panelW = fn_8008B1B0(x, y);
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    if (msg1 != 0U) {
        text = fn_8000E0E4(msg1);
        pad = panelW - fn_80010B78(text, -1, lbl_80369754);
        fn_8001019C((s16) (x + pad / 2), (s16) (y + 0x1E), 2, text);
    }
    if (msg2 != 0U) {
        text2 = fn_8000E0E4(msg2);
        pad2 = panelW - fn_80010B78(text2, -1, lbl_80369754);
        fn_8001019C((s16) (x + pad2 / 2), (s16) (y + 0x3C), 8, text2);
    }
    if (msg3 != 0U) {
        msg3 = (u32) fn_8000E0E4(msg3);
        pad3 = panelW - fn_80010B78((void *) msg3, -1, lbl_80369754);
        fn_8001019C((s16) (x + pad3 / 2), (s16) (y + 0x54), 8, (void *) msg3);
    }
}

#pragma use_lmw_stmw off
#pragma global_optimizer off
#pragma opt_strength_reduction off
void fn_800900F4(u8 *arg0);
#pragma scheduling on
