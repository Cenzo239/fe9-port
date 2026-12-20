// Cut from fepor-decomp unit auto__text_8014E3A0.c (tools/cut_fepor.py).
/* Functions from 0x8014E3A0 to 0x801620BC, found by decomp-toolkit. */
#include "common.h"


#pragma cplusplus on
struct EffectActorVec { f32 x,y,z; };
struct EffectActorMethods {
    u8 pad[0x40];
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void Update();
    virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14();
    virtual void Move(EffectActorVec, s32);
};
#pragma cplusplus off

static inline void Particle_WriteColor(u8 r, u8 g, u8 b, u8 a)
{
    *(volatile u8 *)0xCC008000 = r;
    *(volatile u8 *)0xCC008000 = g;
    *(volatile u8 *)0xCC008000 = b;
    *(volatile u8 *)0xCC008000 = a;
}

static inline void *MsgDebug_FilterText(void *text, u8 *dst)
{
    void *fn_8000E0E4(void *);
    extern u8 lbl_80330C80[];
    u8 *src = (u8 *)fn_8000E0E4(text);
    u8 ch;
    u8 *lim = lbl_80330C80 + 0x46;
    while ((s8)(ch = *src) != 0) {
        if ((s8)ch != 10 && ch >= 0x80) {
            dst[0] = *src;
            dst[1] = *++src;
            dst += 2;
            if (dst >= lim) break;
        }
        src++;
    }
    *dst = 0;
    return lbl_80330C80;
}


extern u32 *lbl_80367140;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { s32 c0, c1, c2, c3; } Color4;
typedef struct { s32 c3, c2, c1, c0; } Color4rev;
typedef struct UiRect { s16 f0, f2, f4, f6; } UiRect;

s32 fn_8014E3A0(void);


s32 fn_8014E3A8(void);


void *fn_8014E3B0(void);


s32 fn_8014E3C0(void);


void *fn_8014E3C8(void);


s32 fn_8014E414(void);


extern s32 lbl_80367B7C;
extern u32 lbl_80367B78;
extern u8 lbl_80277238[];
extern u32 lbl_80367B70;
void *fn_8014E41C(s32 arg0, void *arg1);


s32 fn_8014E458(void);


s32 fn_8014E4C8(void *arg0, void *arg1, void *arg2);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8014E568(void *unused, void *arg1, void *arg2) {
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    void fn_80007124(void *);
    void fn_8000727C(f32);
    void fn_80007290(s32, s32, s32, s32);
    void fn_80007884(void);
    void *fn_8000E0E4(void *);
    extern s32 lbl_80367B7C;
    extern u32 lbl_80367B78;
    extern u8 *lbl_80367B74;
    extern u32 lbl_80367B70;
    extern f32 lbl_8036A800;
    extern f32 lbl_8036A804;
    extern f32 lbl_8036A808;
    extern u8 lbl_80277238[];
    extern u8 lbl_80330C80[];
    struct Obj {
        u8 pad[4];
        virtual f32 v0() = 0; virtual f32 v1() = 0; virtual f32 v2() = 0; virtual f32 v3() = 0;
        virtual f32 v4() = 0; virtual f32 v5() = 0; virtual f32 v6() = 0; virtual f32 v7() = 0;
        virtual f32 v8() = 0; virtual f32 v9() = 0; virtual f32 v10() = 0; virtual f32 v11() = 0;
        virtual f32 v12() = 0; virtual f32 v13() = 0; virtual f32 v14() = 0; virtual f32 v15() = 0;
        virtual f32 v16() = 0; virtual f32 v17() = 0; virtual f32 v18() = 0; virtual f32 v19() = 0;
        virtual f32 v20() = 0; virtual f32 v21() = 0; virtual f32 v22() = 0; virtual f32 v23() = 0;
        virtual f32 v24() = 0; virtual f32 v25() = 0;
    };
    s32 idx;
    s32 r, g, b;
    char *dst;
    u8 *src;
    void *str;
    s32 mul;

    (void)unused;
    mul = lbl_80367B7C * 0x18;
    idx = mul + *(u8 *)((u8 *)arg2 + 0x3A);
    if (idx >= (s32)lbl_80367B78) {
        return;
    }
    fn_8000A258();
    {
        Obj *obj = *(Obj **)((u8 *)arg1 + 0x3C);
        fn_80009D74((f32)*(s16 *)((u8 *)arg1 + 0x30), (f32)*(s16 *)((u8 *)arg1 + 0x32),
                    obj->v25() - lbl_8036A800, lbl_8036A804);
    }
    fn_8000A174(0, 0x13);
    fn_8000A248();
    switch (lbl_80367B74[idx]) {
    case 0:
        r = 0; g = 0; b = 0;
        break;
    case 1:
        r = 0xFF; g = 0xFF; b = 0xFF;
        break;
    case 2:
        r = 0xFF; g = 0; b = 0xFF;
        break;
    case 4:
        r = 0xFF; g = 0; b = 0;
        break;
    }
    fn_80007898(5);
    fn_80007858((f32)*(s16 *)((u8 *)arg2 + 0x30), (f32)*(s16 *)((u8 *)arg2 + 0x32));
    idx <<= 2;
    str = *(void **)(lbl_80367B70 + idx);
    fn_80007124(str);
    fn_8000727C(lbl_8036A808);
    fn_80007290(r, g, b, 0xFF);
    fn_80007884();
    fn_80007898(5);
    fn_80007858((f32)(*(s16 *)((u8 *)arg2 + 0x30) + 0xB0), (f32)*(s16 *)((u8 *)arg2 + 0x32));
    str = *(void **)(lbl_80367B70 + idx);
    if ((u32)str == 0) {
        str = lbl_80277238 + 0x85;
    } else {
        str = MsgDebug_FilterText(str, lbl_80330C80);
    }
    fn_80007124(str);
    fn_8000727C(lbl_8036A808);
    fn_80007290(r, g, b, 0xFF);
    fn_80007884();
}
#pragma global_optimizer reset
#pragma cplusplus off
#pragma use_lmw_stmw on

void fn_8014E7F8(void *arg0);


void fn_8014E824(void *arg0);
#pragma use_lmw_stmw on
extern f32 lbl_8036A818;
extern f32 lbl_8036A81C;
extern f32 lbl_8036A820;
extern f64 lbl_8036A828;
extern f64 lbl_8036A830;
extern u8 lbl_80277320[];
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void fn_8014E864(void *arg0);
#pragma pop
volatile unsigned long long fn_8014EFB8(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
#pragma opt_propagation on
#pragma global_optimizer off
void fn_801502EC(void *arg0, void *arg1, void *arg2, void *arg3);
#pragma pop
#pragma global_optimizer on
void fn_801505A8(void *arg0,void *arg1);


s32 fn_801506AC(void *arg0);
#pragma use_lmw_stmw on
void fn_80150F38(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void fn_80150FEC(void *arg0);
#pragma pop
s32 fn_801512D8(void);


int fn_80151300(void);
#pragma cplusplus on
extern "C" void fn_80151330(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus reset

void fn_801513A0(void *arg0, void *name);


extern u16 lbl_80367BA0;
void *fn_801513EC(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_801515AC(void);
#pragma cplusplus on
extern "C" s32 fn_801515B8(void *arg0);
#pragma cplusplus reset
s32 fn_801515F4(void *arg0);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
extern "C" s32 fn_8015160C(void *arg0);
#pragma pop
#pragma cplusplus off
u8 fn_801517C0(void *arg0);


void fn_801517C8(void *arg0);


void fn_801517F4(void *arg0);


void fn_80151894(void *arg0);


void fn_801518B4(void *arg0, void *arg1);


s32 fn_801518D0(void *arg0, s32 arg1);


s32 fn_80151948(void *arg0, s32 arg1);


s32 fn_801519C0(void *arg0);


void fn_801519EC(void *arg0);


extern u16 lbl_8028DED0[];
void *fn_80151CE0(void *arg0, s16 arg1);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma readonly_strings on
#pragma pool_strings on
typedef struct Vec {
    f32 x, y, z;
} Vec;
extern "C" M2C_UNK fn_800C9ABC(M2C_UNK *, const char *, M2C_UNK *);
extern "C" M2C_UNK fn_800C9A60(M2C_UNK *, M2C_UNK);
extern "C" void fn_800DBE34(void *, s32, M2C_UNK *, s32, M2C_UNK *);
extern "C" char *fn_800C93EC(void *);
extern "C" void *fn_80053C30(char *, s32);
extern "C" void fn_80053658(void *, s32, void *);
extern "C" s32 fn_8015160C(void *);
extern "C" s32 fn_801515F4(void *);
extern "C" s32 fn_801515B8(void *);
extern "C" void *fn_80151D50(void *arg0, s32 arg1, s32 arg2, void *arg3, f32 *arg4, f32 *arg5);
#pragma cplusplus off
void fn_80151EDC(s16 x, s16 y, s32 texFlags);
#pragma push
#pragma cplusplus off
#pragma optimization_level 4
#pragma use_lmw_stmw on
void fn_80152010(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s32 arg4);
#pragma pop
void fn_80152414(s16 arg0, s16 arg1, s32 arg2);


void fn_80152548(s16 arg0, s16 arg1, s32 arg2);


void fn_8015267C(s16 arg0, s16 arg1, s32 arg2);


extern void fn_8006ECCC(s32*, s32);
void fn_801527B0(s16 arg0, s16 arg1, s32 arg2);


void fn_801528E4(s16 arg0, s16 arg1, s32 arg2);


extern s32 lbl_803680C8;
extern u8 lbl_80330D18[64];
extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367BE8;
void fn_80152A18(s16 arg0, s16 arg1, s32 arg2);


void fn_80152B4C(s16 arg0, s16 arg1, s32 arg2, s32 arg3);


void fn_80152CAC(s16 arg0, s16 arg1, s32 arg2);


void fn_80152DE0(s16 x, s16 y, u8 row, u8 col, s32 texFlags);
#pragma use_lmw_stmw on
void fn_80152F28(s16 arg0, s16 arg1, u8 arg2, s32 arg3);
#pragma use_lmw_stmw reset
void fn_80153190(s16 arg0, s16 arg1, u8 arg2, s32 arg3);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_801533F8(s16 arg0, s16 arg1, u8 arg2, s32 arg3);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
/* Draw UI atlas tile 0x4A as an L-corner: horizontal arm, then vertical with UVs swapped. */
void fn_80153634(s16 x, s16 y, s32 texFlags);
#pragma push
#pragma opt_lifetimes off
void fn_8015385C(s8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, u16 arg7);
#pragma pop

#pragma use_lmw_stmw reset

void fn_80154004(s16 arg0, s16 arg1, s32 arg2);
#pragma use_lmw_stmw on
void fn_80154138(s16 arg0, s16 arg1, s32 arg2);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_80154370(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
#pragma pop
void fn_801546B0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw on
/* Draw Job/Personal panel: window frame, icon, MD_JOB/MD_PSN labels, and exp gauge. */
void fn_801547E4(s16 x, s16 y, s32 width, s32 height, s32 gaugeMax, s32 alpha, s32 flags, f32 gaugeVal);


void fn_80154A74(s16 x, s32 y, s16 boxW, s32 a, s32 b, s32 flags);
#pragma use_lmw_stmw reset

void fn_80154BE4(s16, s16, s32, s32, u8, s32);
#pragma use_lmw_stmw on
/* Draw panel decor sprites 0x81 and 0x80, centered in the given box. */
void fn_80154C04(s16 x, s16 y, s16 boxW, s16 boxH, s32 unused, s32 flags);
#pragma optimization_level 3
void fn_80154F1C(s32 x, s32 y, s32 align, s32 value, s32 flags);
#pragma optimization_level reset

void fn_8015512C(s16 arg0,s16 arg1,u8 arg2,s32 arg3);


void fn_801552D4(s16 arg0,s16 arg1,u8 arg2,s32 arg3);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_8015547C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_80155F20(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma pop
void fn_801569C4(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma pop
void fn_80157700(s16 x, s16 y, s32 a2, s32 flags);
#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
void fn_80157930(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_801583D0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma push
#pragma optimization_level 4
void fn_80158DD8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma pop
void fn_80159898(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
void fn_8015A2D8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma pop
void fn_8015AD7C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);


void fn_8015B820(s16 arg0, s16 arg1, s32 arg2);


/* Draws UI atlas tile 0x75 (lbl_80367BD0) at (x, y) if its UV size is non-zero. */
void fn_8015B954(s16 x, s16 y, s32 texFlags);


void fn_8015BA88(s16, s16, s32, s32, u8, s32);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
void fn_8015BAA8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma pop
void fn_8015C674(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015D240(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma push
#pragma optimization_level 3
#pragma use_lmw_stmw on
#pragma opt_propagation off
void fn_8015DE0C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma pop
void fn_8015E848(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_8015F24C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma optimization_level 3
#pragma opt_strength_reduction off
void fn_8015FC7C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma pop
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
#pragma use_lmw_stmw on
#pragma opt_common_subs on
void fn_8016070C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma pop
void fn_80160F00(s16 x, s16 y, u8 flag, s32 texFlags);
#pragma push
#pragma use_lmw_stmw on
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_801610A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma pop
#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_80161364(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_80161778(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma pop
void fn_80161AA8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 *arg5);
#pragma use_lmw_stmw reset
void fn_80161B98(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s16 *arg5, s32 *arg6, s32 arg7);

/* Draw a colored screen rect sized from uvRect, with optional UV flip/rotate. */
void fn_80161E58(s16 x, s16 y, s32 texFlags, s16 *uvRect, s32 *color, s32 uvFlags);


void fn_80161F7C(void);


s32 fn_8005BA10(char *name);
u8 fn_80161FB8(void);


void fn_80162018(void);


void fn_80162054(void);


s32 fn_801620AC(void);

extern f64 lbl_8036A868;
extern f32 lbl_8036A870;
#include "common.h"
extern u16 lbl_80367E28[];
extern u16 lbl_80367E00[];
extern u16 lbl_80367E30[];
extern u16 lbl_80367DF8[];
extern u16 lbl_80367E18[];
extern u16 lbl_80367E20[];
extern u16 lbl_80367E08[];
extern u16 lbl_80367E10[];
extern s32 lbl_803680C8;
extern f64 lbl_8036A868;
extern f64 lbl_8036A888;
