// Segment 0x80090e0c-0x800910d8 of fepor unit text_80090874 (tools/carve.py).
// Segment 0x80090874-0x800910d8 of fepor unit text_80090480 (tools/carve.py).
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

#pragma use_lmw_stmw on

#pragma use_lmw_stmw off
#pragma global_optimizer off
#pragma opt_strength_reduction off

#pragma opt_common_subs off
void fn_80090480(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
void fn_80090688(void *arg0, s32 arg1, s32 arg2);
#pragma opt_common_subs on
#pragma use_lmw_stmw off
void fn_800907B8(void *arg0);
#pragma use_lmw_stmw on
void fn_80090874(void *arg0, s32 arg1);
#pragma use_lmw_stmw reset
#pragma push
#pragma use_lmw_stmw on
void fn_80090990(void *arg0);
#pragma pop


#pragma use_lmw_stmw on
void fn_80090AA4(void *arg0, s32 arg1);
#pragma opt_common_subs on
#pragma opt_strength_reduction on
void fn_80090C50(void *arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction off
/* Draw a fixed-size unit-info panel fill tinted by allegiance, plus white translucent edge strips. */
void fn_80090E0C(s32 x, s32 y, s32 allegiance)
{
    void fn_80007668(s32 *);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    extern s32 lbl_80369748;
    extern s32 lbl_8036974C;
    extern s32 lbl_80369750;
    extern const f32 lbl_80369764;
    extern f32 lbl_80369794;
    extern f32 lbl_80369798;
    extern f32 lbl_8036979C;
    extern f32 lbl_803697A0;
    u8 rgbaBytes[4];
    s32 colorPlayer;
    s32 colorOther;
    s32 colorPartner;
    s32 colorPacked;

    switch (allegiance) {
    case 0:
        colorPlayer = lbl_80369748;
        rgbaBytes[0] = *(u8 *)&colorPlayer;
        rgbaBytes[1] = *(u8 *)((u8 *)&colorPlayer + 1);
        rgbaBytes[2] = *(u8 *)((u8 *)&colorPlayer + 2);
        rgbaBytes[3] = *(u8 *)((u8 *)&colorPlayer + 3);
        break;
    case 2:
        colorOther = lbl_8036974C;
        rgbaBytes[0] = *(u8 *)&colorOther;
        rgbaBytes[1] = *(u8 *)((u8 *)&colorOther + 1);
        rgbaBytes[2] = *(u8 *)((u8 *)&colorOther + 2);
        rgbaBytes[3] = *(u8 *)((u8 *)&colorOther + 3);
        break;
    case 3:
        colorPartner = lbl_80369750;
        rgbaBytes[0] = *(u8 *)&colorPartner;
        rgbaBytes[1] = *(u8 *)((u8 *)&colorPartner + 1);
        rgbaBytes[2] = *(u8 *)((u8 *)&colorPartner + 2);
        rgbaBytes[3] = *(u8 *)((u8 *)&colorPartner + 3);
        break;
    }
    fn_8000A258();
    fn_8000A174(0, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, lbl_80369794, lbl_80369798);
    colorPacked = *(s32 *)rgbaBytes;
    fn_80007668(&colorPacked);
    fn_80007884();
    fn_80007898(4);
    fn_800077D8((f32)(x - 3), (f32)y, lbl_8036979C, lbl_80369764);
    fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
    fn_80007884();
    fn_80007898(4);
    fn_800077D8((f32)(x - 3), (f32)(y + 0x62), lbl_8036979C, lbl_80369764);
    fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
    fn_80007884();
    fn_80007898(4);
    fn_800077D8((f32)x, (f32)(y - 3), lbl_80369764, lbl_803697A0);
    fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
    fn_80007884();
    fn_80007898(4);
    fn_800077D8((f32)(x + 0xD0), (f32)(y - 3), lbl_80369764, lbl_803697A0);
    fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
    fn_80007884();
}

#pragma dont_inline on
#pragma global_optimizer off
void fn_800910D8(u8 arg0, s32 parent, s8 kind2, s8 kind3, s8 kind4);
#pragma global_optimizer reset
#pragma dont_inline reset
/* Open a help popup naming which stat on a bonus entry is non-zero. */
void fn_8009127C(void *bonus, s32 parent);
#pragma scheduling on
void fn_800913D4(void **arg0, s32 arg1, s32 arg2);
#pragma scheduling reset
void fn_8009149C(s32 arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
void fn_80091518(void **arg0, s32 arg1, s32 arg2);
#pragma opt_common_subs reset
#pragma use_lmw_stmw reset
void fn_800915E8(void **arg0, s32 arg1, s32 arg2);
#pragma scheduling off
#pragma scheduling reset
#pragma opt_allocation off
void fn_800916B8(void **arg0, s32 arg1, s32 arg2);
#pragma opt_allocation reset
void fn_80091788(void **arg0, s32 arg1, s32 arg2);
