// Segment 0x8008f400-0x8008f49c of fepor unit text_8008DA60 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

typedef struct BorderColor { u32 rgba; } BorderColor;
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

void fn_8008DA60(void *);
#pragma optimization_level 3
#pragma use_lmw_stmw on
void fn_8008DA80(void *self);
#pragma optimization_level reset
s32 fn_8008F400(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *fn_8000C0C0(void *);
    void *fn_8000CAF0(void *, s32);
    void *var_r4;

    if (fn_8000C0C0(lbl_80289A60) != NULL) {
        var_r4 = fn_8000C0C0(lbl_80289A60);
    } else {
        var_r4 = fn_8000CAF0(lbl_80289A60, 3);
    }
    *(s32 *)((u8 *)var_r4 + 0x34) = arg0;
    *(s32 *)((u8 *)var_r4 + 0x38) = arg1;
    *(s32 *)((u8 *)var_r4 + 0x3C) = arg2;
    *(s32 *)((u8 *)var_r4 + 0x40) = arg3;
    return 0;
}

