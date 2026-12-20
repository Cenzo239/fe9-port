// Segment 0x80091b84-0x80091cd8 of fepor unit text_8009197C (tools/carve.py).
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
extern f64 lbl_80369770;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

#pragma scheduling reset

void fn_8009197C(void);


void fn_800919D8(void);
#pragma optimization_level 3
void fn_80091A1C(void *arg0);
#pragma optimization_level reset
void fn_80091B38(void *arg0);


f32 fn_800067BC(s32, f32, f32, f32, f32);
s32 fn_800AA188(void);
void fn_8008B2B0(s32, s32, s32, s32, void *);
void fn_80009B28(void);
void fn_80091B84(void *arg0) {
    if (((u8 *)arg0)[0x54] <= ((u8 *)arg0)[0x55]) {
        *(f32 *)((u8 *)arg0 + 0x30) = fn_800067BC(
            ((u8 *)arg0)[0x56],
            *(f32 *)((u8 *)arg0 + 0x3C),
            *(f32 *)((u8 *)arg0 + 0x48),
            (f32)((u8 *)arg0)[0x54],
            (f32)((u8 *)arg0)[0x55]);
        *(f32 *)((u8 *)arg0 + 0x34) = fn_800067BC(
            ((u8 *)arg0)[0x56],
            *(f32 *)((u8 *)arg0 + 0x40),
            *(f32 *)((u8 *)arg0 + 0x4C),
            (f32)((u8 *)arg0)[0x54],
            (f32)((u8 *)arg0)[0x55]);
        *(f32 *)((u8 *)arg0 + 0x38) = fn_800067BC(
            0,
            *(f32 *)((u8 *)arg0 + 0x44),
            *(f32 *)((u8 *)arg0 + 0x50),
            (f32)((u8 *)arg0)[0x54],
            (f32)((u8 *)arg0)[0x55]);
        ((u8 *)arg0)[0x54]++;
    }
    if ((u8)fn_800AA188()) {
        fn_8008B2B0(
            (s32)*(f32 *)((u8 *)arg0 + 0x30),
            (s32)*(f32 *)((u8 *)arg0 + 0x34),
            (s32)*(f32 *)((u8 *)arg0 + 0x38),
            ((u8 *)arg0)[0x6F],
            (u8 *)arg0 + 0x58);
        fn_80009B28();
    }
}

void fn_80091CD8(void *arg0);


s32 fn_80091D74(void *);


s8 fn_80091DE0(void* arg0, void* arg1);
#pragma global_optimizer off
u8 fn_80091EF0(s32 arg0, void *arg1);
#pragma global_optimizer reset
/* If the item's _UFX resource allows the current game state, invoke it. */
s32 fn_80091F70(s32 unit, s32 item);
#pragma opt_common_subs off
s32 fn_8009204C(void *arg0, void *arg1);
#pragma opt_common_subs reset
/* Find first 0x1EC item slot matching key mask; -2 if status-blocked, -1 if none. */
s32 fn_80092198(u8 *unit, s32 keyMask);


s32 fn_8009226C(u8 *arg0, u8 *arg1);
#pragma global_optimizer off
void fn_8009233C(u8 *arg0, u8 *arg1);
