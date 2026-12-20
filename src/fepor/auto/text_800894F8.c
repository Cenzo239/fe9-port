// Segment 0x800894f8-0x800895b8 of fepor unit text_800852BC (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
typedef struct {
    f32 x, y;
    u8 unk8[4];
    s8 next;
    u8 type;
    u8 unkE[6];
} Menu888Entry;
extern void* lbl_803674E8;
extern f64 lbl_80369688;
extern f32 lbl_803696C8;
typedef struct { u16 a, b, c; } Fn89980Struct;
typedef struct { f32 a, b; } FloatPair892E8;

extern s32 lbl_803682F0;
extern u8 lbl_8026CC58[];
extern u8 lbl_80289998[];
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;
extern f64 lbl_803696C0;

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


void fn_800852BC(s32 arg0);


void fn_8008532C(s32 unused, s16 *p);


/* Draw the unit info panel: child widgets, gradient bar, and status text. */
void fn_80085360(void *proc);


void fn_8008563C(u8 *arg0, f32 x, f32 y, f32 w, f32 h);
// hoisted
#pragma cplusplus off
void fn_8000A258(void);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void fn_8000A174(s32, s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void fn_8000A248(void);
#pragma cplusplus reset


void fn_80086020(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);


void fn_80086C14(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);


void fn_800875B4(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);
#pragma use_lmw_stmw on
void fn_80087F50(s32 arg0, f32 farg0, f32 farg1);


void fn_80088300(void *arg0);
#pragma optimization_level 3
#pragma opt_strength_reduction off
void fn_800888A4(void *arg0);
#pragma optimization_level reset
void fn_80088CC4(void *arg0);


void fn_80088D0C(void *arg0);


void fn_80088F34(void);
// hoisted
#pragma cplusplus off
void *fn_8000CAF0(void *, s32);
#pragma cplusplus reset


void fn_80088F8C(void *arg0);
#pragma scheduling on
void fn_80088FFC(void *arg0);


void fn_800892E8(void *arg0);


void fn_800893E0(void *arg0);
#pragma scheduling reset
void fn_80089424(s32 arg0);


void fn_8000BFEC(void (*arg0)(void *));
void fn_80089490(void *);
void fn_80089460(void *arg0);
#pragma optimization_level 2
void fn_80089490(void *arg0);
#pragma optimization_level reset
s32 fn_800894F8(void) {
    void fn_8000BF00(void *);
    extern u8 lbl_802899C0[];
    fn_8000BF00(lbl_802899C0);
    return 1;
}

s32 fn_80089524(void) {
    extern u16 lbl_802899C0[];
    fn_8000CAF0(lbl_802899C0, 4);
    return 1;
}

void fn_80089554(void) {
    M2C_UNK fn_800077D8(f32, f32, f32, f32);
    M2C_UNK fn_80007884();
    M2C_UNK fn_80007898(M2C_UNK);
    M2C_UNK fn_80009D74(f32, f32, f32, f32);
    extern f32 lbl_80369690;
    extern f32 lbl_803696B0;
    extern f32 lbl_803696B4;
    extern f32 lbl_803696B8;
    fn_8000A258();
    fn_80009D74(lbl_80369690, lbl_80369690, lbl_80369690, lbl_803696B0);
    fn_8000A174(0, 0x800);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(lbl_80369690, lbl_80369690, lbl_803696B4, lbl_803696B8);
    fn_80007884();
}

#pragma global_optimizer off
void fn_800895B8(void);
#pragma global_optimizer reset
u16 fn_80089634(void);


u32 fn_80089640(void);


void fn_80089650(s32 arg0, s32 arg1);


void fn_80089680(void *arg0);


void fn_800898E4(void *arg0);


u32 fn_80089948(void);


void fn_80089970(void);
#pragma global_optimizer reset
#pragma peephole off
