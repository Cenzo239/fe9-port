// Cut from fepor-decomp unit text_800894F8.c (tools/cut_fepor.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
static inline void *MenuCreateAt(u8 *base, s32 offset) {
    void *fn_8000CAF0(void *, s32);
    return fn_8000CAF0(base + offset, 7);
}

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
typedef struct {
    void *f00;
    u8 pad04[0x44];
    void *f48;
    u8 pad50[8];
    void *f58;
    u8 pad60[0x1C];
    void *f7C;
} Struct_80089490;

extern s32 lbl_803682F0;
extern u8 lbl_8026CC58[];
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

/* Draw the unit info panel: child widgets, gradient bar, and status text. */

#pragma use_lmw_stmw on

#pragma optimization_level 3
#pragma opt_strength_reduction off

#pragma optimization_level reset

#pragma scheduling on

#pragma scheduling reset

void fn_8000BFEC(void (*arg0)(void *));
void fn_80089490(void *);

#pragma opt_strength_reduction off

#pragma opt_strength_reduction on

void fn_8008A5AC(void *);
void fn_80089FA8(void *);
void fn_80089A28(void *);
void fn_800898E4(void *);
void fn_80089680(void *);
extern u8 lbl_8026CC5F[];
extern u8 lbl_8026CC67[];
extern u8 lbl_8026CC6E[];

void fn_80089554(void);
void fn_800893E0(void *);
void fn_800892E8(void *);
void fn_80089460(void *);
void fn_80088FFC(void *);
void fn_80088F8C(void *);
extern u8 lbl_8026CC7A[];

#pragma force_active on
u32 lbl_80289950[] = {
    0x2003, (u32)lbl_8026CC58, 0x54911001,
    0x201A, (u32)fn_8008A5AC, 0,
};
static u32 colorFadeScript[] = {
    0x2003, (u32)lbl_8026CC5F, 0x54911001,
    0x201A, (u32)fn_80089FA8, 0,
};
static u32 overlayScript[] = {
    0x2003, (u32)lbl_8026CC67, 0x54911001,
    0x201A, (u32)fn_80089A28, 0,
};
u32 lbl_80289998[] = {
    0x100A, 0x200F, (u32)fn_800898E4, 0,
};
static u32 panelScript[] = {
    0x2003, (u32)lbl_8026CC6E, 0x54911001,
    0x201A, (u32)fn_80089680, 0,
};
u32 lbl_802899C0[] = {
    0x201A, (u32)fn_80089554, 0,
};
u32 lbl_802899CC[] = {
    0x2003, (u32)lbl_8026CC7A, 0x54911001,
    0x2004, (u32)fn_800893E0, 0x200F, (u32)fn_800892E8,
    0x100A, 0x200F, (u32)fn_80089460, 0x100A,
    0x2005, (u32)fn_80088FFC, 0x6101B, 0x201A, (u32)fn_80088F8C,
    0x100B, 0,
};
#pragma force_active reset

void fn_80089490(void *proc);


s32 fn_800894F8(void);


s32 fn_80089524(void);


void fn_80089554(void);
#pragma push
#pragma opt_lifetimes off
void fn_800895B8(void) {
    void *fn_8000CAF0(void *, s32);
    extern u16 *lbl_803674E0;
    extern void *lbl_803674E4;
    extern void *lbl_803674E8;
    extern void *lbl_803674EC;
    void *tmp;

    lbl_803674E0 = fn_8000CAF0(lbl_80289950, 7);
    lbl_803674E4 = fn_8000CAF0(panelScript, 7);
    tmp = fn_8000CAF0(colorFadeScript, 7);
    lbl_803674E8 = tmp;
    *(s16 *)((u8 *)tmp + 0x32) = 0;
    tmp = fn_8000CAF0(overlayScript, 7);
    lbl_803674EC = tmp;
    *(s16 *)((u8 *)tmp + 0x32) = 0;
}
#pragma pop
u16 fn_80089634(void);


u32 fn_80089640(void);


void fn_80089650(s32 arg0, s32 arg1);


void fn_80089680(void *arg0);


void fn_800898E4(void *arg0);


u32 fn_80089948(void);


void fn_80089970(void);
#pragma global_optimizer reset
#pragma peephole off

