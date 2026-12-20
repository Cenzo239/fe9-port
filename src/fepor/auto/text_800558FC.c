// Segment 0x800558fc-0x80055ac0 of fepor unit text_80054C14 (tools/carve.py).
/* Functions from 0x800330F8 to 0x80055C70, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    s32 unk30;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    f32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk41;
    s32 unk42;
    s32 unk43;
} UnitStruct;


extern s8 *lbl_80366DC0;

typedef struct {
    u8 pad[0x18];
    s8 c0;
    s8 c1;
    s8 c2;
    s8 c3;
    s8 c4;
    s8 c5;
    s8 c6;
} NameCmpObj;

typedef struct {
    s8 c0;
    s8 c1;
    s8 c2;
    s8 c3;
    s8 c4;
    s8 c5;
    s8 c6;
} NameCmpRef;

extern void* lbl_803672A8;
extern f64 lbl_80368EF8;
extern f32 lbl_80368FC0;
extern f32 lbl_80368FC4;
extern f32 lbl_8036901C;
extern f64 lbl_80368FE0;
extern f64 lbl_80368E80;
extern f32 lbl_80368E24;
extern f32 lbl_80368E28;

#pragma cplusplus on
extern "C" void fn_80009B8C(u8);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" void fn_8000A248(void);
extern "C" void fn_8000A258(void);
extern "C" s32 fn_8002F740(void *);
extern "C" void fn_80090C50(s32);

#pragma cplusplus reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma peephole off

#pragma peephole on

extern f32 lbl_80368EA8;
extern f32 lbl_80368EAC;
extern f32 lbl_80368EB0;
extern f32 lbl_80368EB4;
extern f64 lbl_80368EB8;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
} UnkRet800378CC;

M2C_UNK fn_80165E90(s32 *, s32);

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern u8 lbl_8026A3A8[176];
void *fn_800A88E0(u32);

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma global_optimizer off

#pragma global_optimizer on

void *fn_80037D54(void *);
void *fn_80037C20(void *);

#pragma opt_peephole off

#pragma opt_peephole reset

#pragma opt_peephole reset

extern s32 gGameState;

extern u16 lbl_8026A458[];

void *fn_8000D354(s32);

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

void fn_8005C7E8(void *);

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern f32 lbl_80368EE4;

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma opt_peephole off

#pragma opt_peephole reset
#pragma opt_loop_invariants reset
#pragma use_lmw_stmw reset

extern u16* lbl_803672AC;

extern u16 lbl_8026A9B0[40];
extern u16 lbl_802EFFC8[16];

extern s32 lbl_80367308;
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern double lbl_80368FE0;
extern float lbl_80368FF8;
extern float lbl_80368FD8;

#pragma cplusplus reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern void* jumptable_80285A50;

extern u32 lbl_80369058;
extern u32 lbl_8036905C;
extern u32 lbl_80369060;
extern u32 lbl_80369064;
extern u32 lbl_80369068;
extern u32 lbl_8036906C;
extern u32 lbl_80369070;
extern u32 lbl_80369074;
extern u32 lbl_80369078;
extern u32 lbl_8036907C;
extern u32 jumptable_80285ACC[];

extern u16 *lbl_803672AC;
#include "common.h"
#include "global.h"

extern u16 lbl_8026A660;
extern void* lbl_803672A8;
extern u8 lbl_802CA518[0x24F60];
extern u32* lbl_803672CC;
#include "global.h"
#include "common.h"

extern u32 jumptable_8028561C[];
extern u32 jumptable_802855E4[];
#include "global.h"
extern s32* lbl_803672B0;
extern f32 lbl_80368FCC;
extern f32 lbl_80368FF0;
extern u16* lbl_802B14E4;
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    char pad[0x30 - 0x18];
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Struct_800330F8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    char pad[0x20 - 0x18];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Struct_800330F8_A;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    char pad[0xBC - 0x18];
    s32 unkBC;
} Struct_800330F8_B;

#include "common.h"
extern f32 lbl_80368FD8;
extern u16 lbl_8026AB18;
extern f32 lbl_80368FC4;
extern u16 lbl_802EFE20;

typedef struct { f32 x, y, z; } CameraVec;
typedef struct { u16 buttons[14]; } CameraButtons;
extern CameraButtons lbl_8026ABF0;
extern const f32 lbl_80369098, lbl_8036909C, lbl_80369084;
extern u8 lbl_802859E0[];
static inline void Camera_SetPosition(u8 *proc, f32 x, f32 y, f32 z) {
    *(f32 *)(*(u8 **)(proc+0x30)+0xc)=x;
    *(f32 *)(*(u8 **)(proc+0x30)+0x10)=y;
    *(f32 *)(*(u8 **)(proc+0x30)+0x14)=z;
}
#pragma use_lmw_stmw on
#pragma opt_propagation reset
#pragma peephole on
#pragma global_optimizer on
#pragma optimization_level reset
void fn_80054C14(void *arg0);
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma peephole on
#pragma global_optimizer on
#pragma optimization_level reset
void *fn_80055204(void *arg0, s32 arg1);
#pragma global_optimizer off
/* Walk a GActor link chain and return whether each node's resource path is present. */
u8 fn_80055248(s32 name);


void fn_800555EC(s32 name, s32 arg1);


void fn_800558D8(s32 arg0);


u32 fn_800558FC(u8 *arg0) {
    extern u32 lbl_80369058;
    extern u32 lbl_8036905C;
    extern u32 lbl_80369060;
    extern u32 lbl_80369064;
    extern u32 lbl_80369068;
    extern u32 lbl_8036906C;
    extern u32 lbl_80369070;
    extern u32 lbl_80369074;
    extern u32 lbl_80369078;
    extern u32 lbl_8036907C;
    typedef struct Color { u8 r, g, b, a; } Color;
    Color result;
    Color t0, t1, t2, t3, t4, t5, t6, t7, t8;

    *(u32 *)&result = lbl_80369058;
    switch (arg0[6]) {
    case 0:
        *(u32 *)&t0 = lbl_8036905C;
        result.r = t0.r; result.g = t0.g; result.b = t0.b; result.a = t0.a;
        break;
    case 1:
        *(u32 *)&t1 = lbl_80369060;
        result.r = t1.r; result.g = t1.g; result.b = t1.b; result.a = t1.a;
        break;
    case 2:
        *(u32 *)&t2 = lbl_80369064;
        result.r = t2.r; result.g = t2.g; result.b = t2.b; result.a = t2.a;
        break;
    case 3:
        *(u32 *)&t3 = lbl_80369068;
        result.r = t3.r; result.g = t3.g; result.b = t3.b; result.a = t3.a;
        break;
    case 4:
        *(u32 *)&t4 = lbl_8036906C;
        result.r = t4.r; result.g = t4.g; result.b = t4.b; result.a = t4.a;
        break;
    case 5:
        *(u32 *)&t5 = lbl_80369070;
        result.r = t5.r; result.g = t5.g; result.b = t5.b; result.a = t5.a;
        break;
    case 6:
        *(u32 *)&t6 = lbl_80369074;
        result.r = t6.r; result.g = t6.g; result.b = t6.b; result.a = t6.a;
        break;
    case 7:
        *(u32 *)&t7 = lbl_80369078;
        result.r = t7.r; result.g = t7.g; result.b = t7.b; result.a = t7.a;
        break;
    case 8:
        *(u32 *)&t8 = lbl_8036907C;
        result.r = t8.r; result.g = t8.g; result.b = t8.b; result.a = t8.a;
        break;
    }
    return *(u32 *)&result;
}

s32 fn_80055AC0(s32 *arg0, s32 arg1);


void fn_80055B0C(s32 arg0);
