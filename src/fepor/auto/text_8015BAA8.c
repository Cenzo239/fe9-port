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
extern "C" void fn_8014E568(void *unused, void *arg1, void *arg2);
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
static inline void DrawCorner_8015BAA8(s16 x, s16 y, UiRect *r, s32 flags) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    s16 w;
    s16 h;
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

/* Round 32 B27: the parts placed relative to the right/bottom edge or sized from the other rects compute their
   position/size as inline locals; the order of those local assignments is what gives the original's register
   colouring of the corner/stretch temporaries (first-assigned local gets the highest register). */
static inline void DrawCornerR_8015BAA8(s16 xr, s16 y, UiRect *r, s32 flags) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    s16 w;
    s16 h;
    s16 x;
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

static inline void DrawStretchH_8015BAA8(s32 w0, s16 xb, s16 y, UiRect *r, UiRect *rx, s32 flags) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007358(f32, f32);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    s16 w;
    s16 h;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(9);
        fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
        fn_800077B0((f32)r->f0, (f32)r->f2, (f32)(s16)(r->f4 - r->f0), (f32)(s16)(r->f6 - r->f2));
        fn_80007358(0.0f, 0.0f);
        fn_80007884();
    }
}

static inline void DrawStretchY_8015BAA8(s32 w0, s16 xb, s16 yb, UiRect *r, UiRect *rx, s32 flags) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007358(f32, f32);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    y = (s16)(yb - h);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(9);
        fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
        fn_800077B0((f32)r->f0, (f32)r->f2, (f32)(s16)(r->f4 - r->f0), (f32)(s16)(r->f6 - r->f2));
        fn_80007358(0.0f, 0.0f);
        fn_80007884();
    }
}

static inline void DrawStretchV_8015BAA8(s32 h0, s16 x, s16 yb, UiRect *r, UiRect *ry, s32 flags) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007358(f32, f32);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    s16 w;
    s16 h;
    s16 y;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(9);
        fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
        fn_800077B0((f32)r->f0, (f32)r->f2, (f32)(s16)(r->f4 - r->f0), (f32)(s16)(r->f6 - r->f2));
        fn_80007358(0.0f, 0.0f);
        fn_80007884();
    }
}

static inline void DrawStretchVR_8015BAA8(s32 h0, s16 xr, s16 yb, UiRect *r, UiRect *ry, s32 flags) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007358(f32, f32);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(9);
        fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
        fn_800077B0((f32)r->f0, (f32)r->f2, (f32)(s16)(r->f4 - r->f0), (f32)(s16)(r->f6 - r->f2));
        fn_80007358(0.0f, 0.0f);
        fn_80007884();
    }
}

static inline void DrawStretch_8015BAA8(s16 w, s16 h, s16 x, s16 y, UiRect *r, s32 flags) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007358(f32, f32);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(9);
        fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
        fn_800077B0((f32)r->f0, (f32)r->f2, (f32)(s16)(r->f4 - r->f0), (f32)(s16)(r->f6 - r->f2));
        fn_80007358(0.0f, 0.0f);
        fn_80007884();
    }
}

#define DRAW_STRETCH_8015BAA8(w_e, h_e, x_e, y_e, r_e, fl) do { \
    s16 _w = (s16)(w_e); \
    s16 _h = (s16)(h_e); \
    DrawStretch_8015BAA8(_w, _h, (s16)(x_e), (s16)(y_e), (r_e), (fl)); \
} while (0)

#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
void fn_8015BAA8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect lbl_80367EF8;
    extern UiRect lbl_80367ED0;
    extern UiRect lbl_80367F00;
    extern UiRect lbl_80367EC8;
    extern UiRect lbl_80367EE8;
    extern UiRect lbl_80367EF0;
    extern UiRect lbl_80367ED8;
    extern UiRect lbl_80367EE0;
    extern UiRect lbl_80367F08;
    s32 saved;
    f32 sp8;
    s16 x, y, x2, y2;
    s16 t19, t20, t21;
    s32 dw, dh;

    x = arg0;
    y = arg1;
    x2 = (s16)(x + arg2);
    y2 = (s16)(y + arg3);

    dh = (s16)(y2 - (s16)(lbl_80367EF8.f6 - lbl_80367EF8.f2));
    t19 = (s16)(x2 - (s16)(lbl_80367EF8.f4 - lbl_80367EF8.f0));
    t21 = (s16)(y + (s16)(lbl_80367ED0.f6 - lbl_80367ED0.f2));
    t20 = (s16)(x + (s16)(lbl_80367ED0.f4 - lbl_80367ED0.f0));

    saved = fn_80009E44(&sp8);
    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x98);
    DrawCorner_8015BAA8(x, y, &lbl_80367ED0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x9E);
    DrawCornerR_8015BAA8(x2, arg1, &lbl_80367F00, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x97);
    DrawCorner_8015BAA8(arg0, (s16)(y2 - (s16)(lbl_80367EC8.f6 - lbl_80367EC8.f2)), &lbl_80367EC8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x9D);
    DrawCorner_8015BAA8((s16)(x2 - (s16)(lbl_80367EF8.f4 - lbl_80367EF8.f0)), (s16)(y2 - (s16)(lbl_80367EF8.f6 - lbl_80367EF8.f2)), &lbl_80367EF8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x9B);
    dw = t19 - t20;
    DrawStretchH_8015BAA8(dw, x, (s16)(y + 1), &lbl_80367EE8, &lbl_80367ED0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x9C);
    DrawStretchY_8015BAA8(dw, x, y2, &lbl_80367EF0, &lbl_80367EC8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x99);
    dh = dh - t21;
    DrawStretchV_8015BAA8(dh, (s16)(x + 2), y, &lbl_80367ED8, &lbl_80367ED0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x9A);
    DrawStretchVR_8015BAA8(dh, x2, y, &lbl_80367EE0, &lbl_80367F00, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x9F);
    DRAW_STRETCH_8015BAA8(dw, dh, t20, t21, &lbl_80367F08, arg5);

    fn_80009E64(saved, sp8);
}
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
void fn_8015C674(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect lbl_80367EB0;
    extern UiRect lbl_80367E88;
    extern UiRect lbl_80367EB8;
    extern UiRect lbl_80367E80;
    extern UiRect lbl_80367EA0;
    extern UiRect lbl_80367EA8;
    extern UiRect lbl_80367E90;
    extern UiRect lbl_80367E98;
    extern UiRect lbl_80367EC0;
    s32 saved;
    f32 sp8;
    s16 x, y, x2, y2;
    s16 t19, t20, t21;
    s32 dw, dh;

    x = arg0;
    y = arg1;
    x2 = (s16)(x + arg2);
    y2 = (s16)(y + arg3);

    dh = (s16)(y2 - (s16)(lbl_80367EB0.f6 - lbl_80367EB0.f2));
    t19 = (s16)(x2 - (s16)(lbl_80367EB0.f4 - lbl_80367EB0.f0));
    t21 = (s16)(y + (s16)(lbl_80367E88.f6 - lbl_80367E88.f2));
    t20 = (s16)(x + (s16)(lbl_80367E88.f4 - lbl_80367E88.f0));

    saved = fn_80009E44(&sp8);
    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x8F);
    DrawCorner_8015BAA8(x, y, &lbl_80367E88, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x95);
    DrawCornerR_8015BAA8(x2, arg1, &lbl_80367EB8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x8E);
    DrawCorner_8015BAA8(arg0, (s16)(y2 - (s16)(lbl_80367E80.f6 - lbl_80367E80.f2)), &lbl_80367E80, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x94);
    DrawCorner_8015BAA8((s16)(x2 - (s16)(lbl_80367EB0.f4 - lbl_80367EB0.f0)), (s16)(y2 - (s16)(lbl_80367EB0.f6 - lbl_80367EB0.f2)), &lbl_80367EB0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x92);
    dw = t19 - t20;
    DrawStretchH_8015BAA8(dw, x, (s16)(y + 1), &lbl_80367EA0, &lbl_80367E88, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x93);
    DrawStretchY_8015BAA8(dw, x, y2, &lbl_80367EA8, &lbl_80367E80, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x90);
    dh = dh - t21;
    DrawStretchV_8015BAA8(dh, (s16)(x + 2), y, &lbl_80367E90, &lbl_80367E88, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x91);
    DrawStretchVR_8015BAA8(dh, x2, y, &lbl_80367E98, &lbl_80367EB8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x96);
    DRAW_STRETCH_8015BAA8(dw, dh, t20, t21, &lbl_80367EC0, arg5);

    fn_80009E64(saved, sp8);
}
#pragma pop

/* Round 33 C9: 1-draw (fn_8000770C) edge tiles of the 0xA90-byte frame family, same shapes as the Tile*_69C4
   inlines in text_80154C04.c. */
#define TILE_DECLS_T \
    void fn_8000A258(void); \
    void fn_8000A174(void *, u16); \
    void fn_8000A248(void); \
    void fn_80007898(s32); \
    void fn_8000770C(f32, f32, f32, f32, f32, f32); \
    void fn_80007884(void); \
    extern u8 lbl_80330D18[64];
#define TILE_BODY_T \
    if (w != 0 && h != 0) { \
        fn_8000A258(); \
        fn_8000A174(lbl_80330D18, (u16)(flags | 1)); \
        fn_8000A248(); \
        fn_80007898(1); \
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h); \
        fn_80007884(); \
    }
static inline void TileCornerB_T(s16 x, s16 yb, UiRect *r, s32 flags) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_T
}
static inline void TileCornerRB_T(s16 xr, s16 yb, UiRect *r, s32 flags) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 x;
    s16 y;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_T
}
static inline void TileH_T(s32 w0, s16 xb, s16 y, UiRect *r, UiRect *rx, s32 flags) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    TILE_BODY_T
}
static inline void TileY_T(s32 w0, s16 xb, s16 yb, UiRect *r, UiRect *rx, s32 flags) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    y = (s16)(yb - h);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    TILE_BODY_T
}
static inline void TileYF_T(s32 w0, s16 xb, s16 yb, UiRect *r, UiRect *rx, s32 flags) {
    TILE_DECLS_T
    void fn_800076CC(void);
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    y = (s16)(yb - h);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h);
        fn_800076CC();
        fn_80007884();
    }
}
static inline void TileV_T(s32 h0, s16 x, s16 yb, UiRect *r, UiRect *ry, s32 flags) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    TILE_BODY_T
}
static inline void TileVR_T(s32 h0, s16 xr, s16 yb, UiRect *r, UiRect *ry, s32 flags) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0) - 1);
    TILE_BODY_T
}
typedef struct UiColor_T { u8 r, g, b, a; } UiColor_T;
static inline void DrawTintedUV_T(s16 w, s16 h, s16 x, s16 y, UiRect *r, s32 flags, UiColor_T *c) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007668(u8 *src);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
        fn_800077B0((f32)r->f0, (f32)r->f2, (f32)(s16)(r->f4 - r->f0), (f32)(s16)(r->f6 - r->f2));
        { UiColor_T tmp = *c; fn_80007668((u8 *)&tmp); }
        fn_80007884();
    }
}

#pragma use_lmw_stmw on
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
/* Round 33 C15: fn_8015D240 needs the bottom-right corner's x declared after y (x then colours above y);
   with the 1-draw TileCornerRB_T the two swap. Add_D240 / s32 t20,t21 / reassigned dw: see Add_7930. */
static inline void TileCornerRB_D240(s16 xr, s16 yb, UiRect *r, s32 flags) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_T
}
static inline s16 Add_D240(s16 a, s32 w) { return (s16)(a + w); }
void fn_8015D240(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect lbl_80367E68;
    extern UiRect lbl_80367E40;
    extern UiRect lbl_80367E70;
    extern UiRect lbl_80367E38;
    extern UiRect lbl_80367E58;
    extern UiRect lbl_80367E60;
    extern UiRect lbl_80367E48;
    extern UiRect lbl_80367E50;
    extern UiRect lbl_80367E78;
    s32 dw;
    s16 y3;
    s16 y2;
    s32 t20;
    s16 x;
    s32 saved;
    s16 y;
    s16 x2;
    s32 dh;
    s32 t21;
    f32 sp8;

    x = arg0;
    y = arg1;
    x2 = Add_D240(x, arg2);
    y2 = Add_D240(y, arg3);

    y3 = (s16)(y2 - (s16)(lbl_80367E68.f6 - lbl_80367E68.f2));
    dw = (s16)(x2 - (s16)(lbl_80367E68.f4 - lbl_80367E68.f0));
    t21 = (s16)(y + (s16)(lbl_80367E40.f6 - lbl_80367E40.f2));
    t20 = (s16)(x + (s16)(lbl_80367E40.f4 - lbl_80367E40.f0));

    saved = fn_80009E44(&sp8);
    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x78);
    DrawCorner_8015BAA8(x, y, &lbl_80367E40, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x7E);
    DrawCornerR_8015BAA8(x2, arg1, &lbl_80367E70, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x77);
    TileCornerB_T(arg0, y2, &lbl_80367E38, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x7D);
    TileCornerRB_D240(x2, y2, &lbl_80367E68, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x7B);
    dw = dw - t20;
    DrawStretchH_8015BAA8(dw, x, arg1, &lbl_80367E58, &lbl_80367E40, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x7C);
    DrawStretchY_8015BAA8(dw, x, y2, &lbl_80367E60, &lbl_80367E38, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x79);
    dh = y3 - t21;
    DrawStretchV_8015BAA8(dh, arg0, y, &lbl_80367E48, &lbl_80367E40, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x7A);
    DrawStretchVR_8015BAA8(dh, x2, y, &lbl_80367E50, &lbl_80367E70, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x7F);
    {
        s16 _h = (s16)dh;
        s16 _w = (s16)dw;
        DrawStretch_8015BAA8(_w, _h, t20, t21, &lbl_80367E78, arg5);
    }

    fn_80009E64(saved, sp8);
}
#pragma pop
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

/* Round 33 C15: fn_8015DE0C / fn_8015F24C are the fn_80159898 gradient frame (see the comment there in
   text_80154C04.c) with the 1-draw edge tiles of this unit. The colour pointers into lbl_80330CE8 stay unfolded
   in the original (12-byte size gap); the rest is the Add_7930 recipe plus `saved` from an inline (Push_GR),
   which keeps it in a register so the four edge values are the ones spilled. */
static inline s32 Push_GR(f32 *z) { s32 fn_80009E44(f32 *); return fn_80009E44(z); }
static inline s16 Add_GR(s16 a, s32 w) { return (s16)(a + w); }
#define TILE_BODY_GR \
    if (w != 0 && h != 0) { \
        fn_8000A258(); \
        fn_8000A174(tex, (u16)(flags | 1)); \
        fn_8000A248(); \
        fn_80007898(1); \
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h); \
        fn_80007884(); \
    }
static inline void TileCorner_GR(s16 x, s16 y, UiRect *r, s32 flags, u8 *tex) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_GR
}
static inline void TileCornerR_GR(s16 xr, s16 y, UiRect *r, s32 flags, u8 *tex) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 x;
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_GR
}
static inline void TileCornerB_GR(s16 x, s16 yb, UiRect *r, s32 flags, u8 *tex) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_GR
}
static inline void TileCornerRB_GR(s16 xr, s16 yb, UiRect *r, s32 flags, u8 *tex) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_GR
}
static inline void TileH_GR(s32 w0, s16 xb, s16 y, UiRect *r, UiRect *rx, s32 flags, u8 *tex) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    TILE_BODY_GR
}
static inline void TileY_GR(s32 w0, s16 xb, s16 yb, UiRect *r, UiRect *rx, s32 flags, u8 *tex) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    y = (s16)(yb - h);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    TILE_BODY_GR
}
static inline void TileV_GR(s32 h0, s16 x, s16 yb, UiRect *r, UiRect *ry, s32 flags, u8 *tex) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    TILE_BODY_GR
}
static inline void TileVR_GR(s32 h0, s16 xr, s16 yb, UiRect *r, UiRect *ry, s32 flags, u8 *tex) {
    TILE_DECLS_T
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    TILE_BODY_GR
}
typedef struct GradCol_GR { u32 c[4]; } GradCol_GR;
static inline void DrawGrad_GR(s16 x, s16 y, s16 w, s16 h, s32 flags, GradCol_GR *src) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800072B0(u32 *, u32 *, u32 *, u32 *);
    void fn_80007884(void);
    GradCol_GR c;
    GradCol_GR d;
    fn_8000A258();
    fn_8000A174(NULL, (u16)(flags | 2));
    fn_8000A248();
    c = *src;
    fn_80007898(3);
    fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
    fn_800075D8();
    d = c;
    fn_800072B0(&d.c[0], &d.c[1], &d.c[2], &d.c[3]);
    fn_80007884();
}
#pragma push
#pragma use_lmw_stmw on
void fn_8015DE0C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330CE8[0x40];
    extern s32 lbl_803680C8;
    extern UiRect lbl_80367D68;
    extern UiRect lbl_80367D40;
    extern UiRect lbl_80367D70;
    extern UiRect lbl_80367D38;
    extern UiRect lbl_80367D58;
    extern UiRect lbl_80367D60;
    extern UiRect lbl_80367D48;
    extern UiRect lbl_80367D50;
    s32 saved;
    f32 sp28;
    u8 *base;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s16 t19;
    s16 t20;
    s16 t21;
    s16 y3;
    s32 dw;
    s32 dh;
    s16 yt;
    s16 yb;

    x = arg0;
    y = arg1;
    x2 = Add_GR(x, arg2);
    y2 = Add_GR(y, arg3);
    base = lbl_80330CE8;

    y3 = (s16)(y2 - (s16)(lbl_80367D68.f6 - lbl_80367D68.f2));
    t19 = (s16)(x2 - (s16)(lbl_80367D68.f4 - lbl_80367D68.f0));
    t21 = (s16)(y + (s16)(lbl_80367D40.f6 - lbl_80367D40.f2));
    t20 = (s16)(x + (s16)(lbl_80367D40.f4 - lbl_80367D40.f0));

    saved = Push_GR(&sp28);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x3E);
    TileCorner_GR(x, y, &lbl_80367D40, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x44);
    TileCornerR_GR(x2, arg1, &lbl_80367D70, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x3D);
    TileCornerB_GR(arg0, y2, &lbl_80367D38, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x43);
    TileCornerRB_GR(x2, y2, &lbl_80367D68, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x41);
    dw = t19 - t20;
    TileH_GR(dw, x, arg1, &lbl_80367D58, &lbl_80367D40, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x42);
    TileY_GR(dw, x, y2, &lbl_80367D60, &lbl_80367D38, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x3F);
    dh = y3 - t21;
    TileV_GR(dh, arg0, y, &lbl_80367D48, &lbl_80367D40, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x40);
    TileVR_GR(dh, x2, y, &lbl_80367D50, &lbl_80367D70, arg5, base + 0x30);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    yb = (s16)(y2 - 1);
    yt = (s16)(y + 1);
    {
        UiColor_T *p20 = (UiColor_T *)(base + 0x20);
        UiColor_T *p10 = (UiColor_T *)(base + 0x10);
        p20[0].a = arg4;
        p10[0].a = arg4;
        p20[1].a = arg4;
        p10[1].a = arg4;
        p20[2].a = arg4;
        p10[2].a = arg4;
        p20[3].a = arg4;
        p10[3].a = arg4;
    }
    DrawGrad_GR(arg0, yt, (s16)(x2 - x), (s16)(yb - yt), arg5, (GradCol_GR *)(base + 0x20));

    fn_80009E64(saved, sp28);
}
#pragma pop
void fn_8015E848(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5) {
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    void fn_80009C0C(f32);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_80007668(s32 *);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_8006ECCC(s32, void *, s32);
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CA8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CB0;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CB8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CC0;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CC8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CD0;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CD8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CE0;
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    f32 sp10;
    u8 spC[4];
    s32 sp8;
    s16 sp4E;
    s16 sp4C;
    s16 *p38;
    s16 *p40;
    s16 x;
    s16 y;
    s16 y2;
    s16 x2;
    s16 w;
    s16 h;
    s16 w2;
    s16 h2;
    s16 xa;
    s16 xb;
    s16 midW;
    s16 midH;
    s16 ya;
    s16 yb;
    s32 flags;
    s32 saved;
    s16 *p70;
    s16 *p58;
    s16 *p60r;

    p40 = (s16 *)&lbl_80367CB0;
    x = arg0;
    y = arg1;
    x2 = (s16)(x + arg2);
    y2 = (s16)(y + arg3);
    flags = arg5;

    h = (s16)(((s16 *)&lbl_80367CD8)[3] - ((s16 *)&lbl_80367CD8)[1]);
    w = (s16)(((s16 *)&lbl_80367CD8)[2] - lbl_80367CD8.f0);
    h2 = (s16)(p40[3] - p40[1]);
    w2 = (s16)(p40[2] - lbl_80367CB0.f0);
    sp4C = (s16)(y2 - h);
    xa = (s16)(x2 - w);
    sp4E = (s16)(y + h2);
    xb = (s16)(x + w2);
    saved = fn_80009E44(&sp10);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x36);
    w = (s16)(p40[2] - lbl_80367CB0.f0);
    h = (s16)(p40[3] - p40[1]);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)lbl_80367CB0.f0, (f32)p40[1], (f32)w, (f32)h);
        fn_80007884();
    }

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x3C);
    p70 = (s16 *)&lbl_80367CE0;
    w = (s16)(p70[2] - lbl_80367CE0.f0);
    h = (s16)(p70[3] - p70[1]);
    ya = (s16)(x2 - w);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)ya, (f32)y, (f32)lbl_80367CE0.f0, (f32)p70[1], (f32)w, (f32)h);
        fn_80007884();
    }

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x35);
    p38 = (s16 *)&lbl_80367CA8;
    w = (s16)(p38[2] - lbl_80367CA8.f0);
    h = (s16)(p38[3] - p38[1]);
    yb = (s16)(y2 - h);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)yb, (f32)lbl_80367CA8.f0, (f32)p38[1], (f32)w, (f32)h);
        fn_80007884();
    }

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x3B);
    h = (s16)(((s16 *)&lbl_80367CD8)[3] - ((s16 *)&lbl_80367CD8)[1]);
    w = (s16)(((s16 *)&lbl_80367CD8)[2] - lbl_80367CD8.f0);
    ya = (s16)(y2 - h);
    yb = (s16)(x2 - w);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)yb, (f32)ya, (f32)lbl_80367CD8.f0, (f32)((s16 *)&lbl_80367CD8)[1], (f32)w, (f32)h);
        fn_80007884();
    }

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x39);
    p58 = (s16 *)&lbl_80367CC8;
    midW = (s16)(xa - xb);
    w2 = (s16)(p40[2] - lbl_80367CB0.f0);
    h = (s16)(p58[3] - p58[1]);
    xb = (s16)(x + w2);
    if (midW != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)xb, (f32)y, (f32)lbl_80367CC8.f0, (f32)p58[1], (f32)midW, (f32)h);
        fn_80007884();
    }

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x3A);
    p60r = (s16 *)&lbl_80367CD0;
    h = (s16)(p60r[3] - p60r[1]);
    xb = (s16)(x + ((s16)(p38[2] - lbl_80367CA8.f0)));
    yb = (s16)(y2 - h);
    if (midW != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)xb, (f32)yb, (f32)lbl_80367CD0.f0, (f32)p60r[1], (f32)midW, (f32)h);
        fn_80007884();
    }

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x37);
    midH = (s16)(sp4C - sp4E);
    w = (s16)(((s16 *)&lbl_80367CB8)[2] - lbl_80367CB8.f0);
    h2 = (s16)(p40[3] - p40[1]);
    yb = (s16)(y + h2);
    if (w != 0 && midH != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)yb, (f32)lbl_80367CB8.f0, (f32)((s16 *)&lbl_80367CB8)[1], (f32)w, (f32)midH);
        fn_80007884();
    }

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x38);
    w = (s16)(((s16 *)&lbl_80367CC0)[2] - lbl_80367CC0.f0);
    xa = (s16)(x2 - w);
    h2 = (s16)(p70[3] - p70[1]);
    yb = (s16)(y + h2);
    if (w != 0 && midH != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)xa, (f32)yb, (f32)lbl_80367CC0.f0, (f32)((s16 *)&lbl_80367CC0)[1], (f32)w, (f32)midH);
        fn_80007884();
    }

    fn_8000A258();
    fn_80009C0C((2.0f));
    fn_8000A248();
    spC[0] = arg4[0];
    spC[1] = arg4[1];
    spC[2] = arg4[2];
    spC[3] = arg4[3];
    fn_8000A258();
    fn_8000A174(NULL, (u16)(flags | 2));
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, (f32)(s16)(x2 - x), (f32)(s16)(y2 - y));
    sp8 = *(s32 *)spC;
    fn_80007668(&sp8);
    fn_80007884();
    fn_80009E64(saved, sp10);
}
#pragma push
#pragma use_lmw_stmw on
void fn_8015F24C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330CE8[0x40];
    extern s32 lbl_803680C8;
    extern UiRect lbl_80367CD8;
    extern UiRect lbl_80367CB0;
    extern UiRect lbl_80367CE0;
    extern UiRect lbl_80367CA8;
    extern UiRect lbl_80367CC8;
    extern UiRect lbl_80367CD0;
    extern UiRect lbl_80367CB8;
    extern UiRect lbl_80367CC0;
    s32 saved;
    f32 sp28;
    u8 *base;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s16 t19;
    s16 t20;
    s16 t21;
    s16 y3;
    s32 dw;
    s32 dh;

    x = arg0;
    y = arg1;
    x2 = Add_GR(x, arg2);
    y2 = Add_GR(y, arg3);
    base = lbl_80330CE8;

    y3 = (s16)(y2 - (s16)(lbl_80367CD8.f6 - lbl_80367CD8.f2));
    t19 = (s16)(x2 - (s16)(lbl_80367CD8.f4 - lbl_80367CD8.f0));
    t21 = (s16)(y + (s16)(lbl_80367CB0.f6 - lbl_80367CB0.f2));
    t20 = (s16)(x + (s16)(lbl_80367CB0.f4 - lbl_80367CB0.f0));

    saved = Push_GR(&sp28);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x36);
    TileCorner_GR(x, y, &lbl_80367CB0, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x3C);
    TileCornerR_GR(x2, arg1, &lbl_80367CE0, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x35);
    TileCornerB_GR(arg0, y2, &lbl_80367CA8, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x3B);
    TileCornerRB_GR(x2, y2, &lbl_80367CD8, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x39);
    dw = t19 - t20;
    TileH_GR(dw, x, arg1, &lbl_80367CC8, &lbl_80367CB0, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x3A);
    TileY_GR(dw, x, y2, &lbl_80367CD0, &lbl_80367CA8, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x37);
    dh = y3 - t21;
    TileV_GR(dh, arg0, y, &lbl_80367CB8, &lbl_80367CB0, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x38);
    TileVR_GR(dh, x2, y, &lbl_80367CC0, &lbl_80367CE0, arg5, base + 0x30);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    {
        UiColor_T *p20 = (UiColor_T *)(base + 0x20);
        UiColor_T *p10 = (UiColor_T *)(base + 0x10);
        p20[0].a = arg4;
        p10[0].a = arg4;
        p20[1].a = arg4;
        p10[1].a = arg4;
        p20[2].a = arg4;
        p10[2].a = arg4;
        p20[3].a = arg4;
        p10[3].a = arg4;
    }
    DrawGrad_GR(arg0, arg1, (s16)(x2 - x), (s16)(y2 - y), arg5, (GradCol_GR *)(base + 0x20));

    fn_80009E64(saved, sp28);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
static inline s16 Add_FC7C(s16 a, s32 w) { return (s16)(a + w); }
void fn_8015FC7C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect lbl_80367C58;
    extern UiRect lbl_80367C38;
    extern UiRect lbl_80367C60;
    extern UiRect lbl_80367C30;
    extern UiRect lbl_80367C50;
    extern UiRect lbl_80367C40;
    extern UiRect lbl_80367C48;
    extern UiRect lbl_80368080;
    s32 saved;
    f32 sp14;
    UiColor_T c1;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 t20;
    s32 t21;
    s32 xl;
    s32 dw;
    s32 dh;

    x = arg0;
    y = arg1;
    x2 = Add_FC7C(x, arg2);
    y2 = Add_FC7C(y, arg3);

    dh = (s16)(y2 - (s16)(lbl_80367C58.f6 - lbl_80367C58.f2));
    dw = (s16)(x2 - (s16)(lbl_80367C58.f4 - lbl_80367C58.f0));
    t21 = (s16)(y + (s16)(lbl_80367C38.f6 - lbl_80367C38.f2));
    t20 = (s16)(x + (s16)(lbl_80367C38.f4 - lbl_80367C38.f0));

    saved = fn_80009E44(&sp14);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 4);
    DrawCorner_8015BAA8(x, y, &lbl_80367C38, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 9);
    DrawCornerR_8015BAA8(x2, arg1, &lbl_80367C60, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 3);
    TileCornerB_T(arg0, y2, &lbl_80367C30, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 8);
    TileCornerRB_T(x2, y2, &lbl_80367C58, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 7);
    dw = dw - t20;
    TileH_T(dw, x, arg1, &lbl_80367C50, &lbl_80367C38, arg5);
    TileYF_T(dw, x, y2, &lbl_80367C50, &lbl_80367C30, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 5);
    dh = dh - t21;
    TileV_T(dh, (s16)(x + 1), y, &lbl_80367C40, &lbl_80367C38, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 6);
    TileVR_T(dh, x2, y, &lbl_80367C48, &lbl_80367C60, arg5);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    xl = (s16)(x + 1);
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0xA7);
    c1.r = 0xFF;
    c1.g = 0xFF;
    c1.b = 0xFF;
    c1.a = arg4;
    {
        s16 _h = (s16)(y2 - y);
        s16 _w = (s16)((s16)(x2 - 1) - xl);
        DrawTintedUV_T(_w, _h, xl, arg1, &lbl_80368080, arg5, &c1);
    }

    fn_80009E64(saved, sp14);
}
#pragma pop
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
#pragma use_lmw_stmw on
void fn_8016070C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5) {
    void fn_800072B0(s32 *, s32 *, s32 *, s32 *);
    void fn_800075D8(void);
    void fn_80007668(u8 *src);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007790(f32, f32, f32, f32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void *fn_80009E44(f32 *);
    void fn_80009E64(void *, f32);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8006ECCC(s32, void *, s32);
    void fn_80161778(s32, s32, s32, s32);
    extern u8 lbl_80330CE8[0x40];
    extern s32 lbl_803680C8;
    extern s16 lbl_80367BC0;
    extern s16 lbl_80367C10;
    extern s16 lbl_80367C20;
    extern s16 lbl_80367C28;
    extern u32 lbl_803680C0;
    extern f64 lbl_8036A868;

    f32 sp38;
    Color4 corner;
    Color4 fill;
    UiRect box;
    UiRect rect;
    s16 *bc0;
    s16 *c10;
    s16 *c20;
    s16 *c28;
    u32 *colors;
    u8 *base;
    u8 *p20;
    u8 *p10;
    void *saved;
    s32 x;
    s32 y;
    s32 w;
    s16 h;
    s16 t;
    s16 yA;
    s16 yB;
    s16 yC;
    s16 xL;
    s16 xR;
    s16 w28;
    s16 h28;
    s16 bottom, top, right;
    s16 midX;
    s16 midY;
    s32 flags2;
    s8 alpha;
    s32 flags;
    f32 f30;
    f32 f31;
    f32 fx, fy, fw, fh;

    base = lbl_80330CE8;
    x = arg0;
    y = arg1;
    w = arg2;
    flags = arg5;
    alpha = arg4;
    fn_8006ECCC(lbl_803680C8, base + 0x30, 0);
    saved = fn_80009E44(&sp38);
    bc0 = &lbl_80367BC0;
    rect.f0 = x;
    h = (s16)(bc0[3] - bc0[1]);
    rect.f2 = y;
    rect.f4 = (s16)(x + w);
    rect.f6 = (s16)(y + arg3);
    if ((s16)w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(base + 0x30, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fx = (f32)(s16)x;
        fy = (f32)(s16)y;
        fw = (f32)(s16)w;
        fh = (f32)h;
        fn_800077D8(fx, fy, fw, fh);
        fn_800077B0((f32)bc0[0], (f32)bc0[1],
                    (f32)(s16)(bc0[2] - bc0[0]), (f32)(s16)(bc0[3] - bc0[1]));
        fn_80007884();
    }
    c10 = &lbl_80367C10;
    bottom = rect.f6;
    fn_80161778(x, (s16)(bottom - (s16)(c10[3] - c10[1])), w, flags);
    h = (s16)(bc0[3] - bc0[1]);
    top = rect.f2;
    yB = top;
    t = (s16)(bottom - yB);
    yA = (s16)(yB + h);
    xL = rect.f0;
    yC = (s16)((s16)(t - (s16)(h + (s16)(c10[3] - c10[1]))) + 4);
    yC = (s16)(yA + yC);
    xR = (s16)(xL + 1);
    fn_8000A258();
    flags2 = flags | 2;
    fn_8000A174(0, flags2);
    fn_8000A248();
    fn_80007898(4);
    f30 = (0.5f) + (f32)yA;
    f31 = (0.5f) + (f32)yC;
    fn_80007790((0.5f) + (f32)xL, f30, (0.5f) + (f32)xL, f31);
    colors = &lbl_803680C0;
    { Color tmp = ((Color *)colors)[0]; fn_80007668((u8 *)&tmp); }
    fn_80007884();
    fn_8000A258();
    fn_8000A174(0, flags2);
    fn_8000A248();
    fn_80007898(4);
    fn_80007790((0.5f) + (f32)xR, f30, (0.5f) + (f32)xR, f31);
    { Color tmp = ((Color *)colors)[1]; fn_80007668((u8 *)&tmp); }
    fn_80007884();
    c20 = &lbl_80367C20;
    right = rect.f4;
    xR = (s16)(right - 2);
    h = (s16)(bc0[3] - bc0[1]);
    t = (s16)(bottom - top);
    xL = (s16)(xR + 1);
    yC = (s16)(t - (s16)(h + (s16)(c20[3] - c20[1])));
    yA = (s16)(top + (s16)(h - 4));
    yC = (s16)(yA + (s16)(yC + 4));
    fn_8000A258();
    fn_8000A174(0, flags2);
    fn_8000A248();
    fn_80007898(4);
    f31 = (0.5f) + (f32)yA;
    f30 = (0.5f) + (f32)yC;
    fn_80007790((0.5f) + (f32)xR, f31, (0.5f) + (f32)xR, f30);
    { Color tmp = ((Color *)colors)[0]; fn_80007668((u8 *)&tmp); }
    fn_80007884();
    fn_8000A258();
    fn_8000A174(0, flags2);
    fn_8000A248();
    fn_80007898(4);
    fn_80007790((0.5f) + (f32)xL, f31, (0.5f) + (f32)xL, f30);
    { Color tmp = ((Color *)colors)[1]; fn_80007668((u8 *)&tmp); }
    fn_80007884();
    fn_8000A258();
    fn_80009C0C((2.0f));
    fn_8000A248();
    p20 = base + 0x20;
    p10 = base + 0x10;
    box = rect;
    h = (s16)(bc0[3] - bc0[1]);
    t = (s16)(c10[3] - c10[1]);
    box.f2 = (s16)(box.f2 + (h >> 1));
    box.f6 = (s16)(box.f6 - (t >> 1));
    p20[3] = alpha;
    p10[3] = alpha;
    p20[7] = alpha;
    p10[7] = alpha;
    p20[0xB] = alpha;
    p10[0xB] = alpha;
    p20[0xF] = alpha;
    p10[0xF] = alpha;
    fn_8000A258();
    fn_8000A174(0, flags2);
    fn_8000A248();
    fill = *(Color4 *)p20;
    fn_80007898(3);
    fn_800077D8((f32)box.f0, (f32)box.f2,
                (f32)(s16)(box.f4 - box.f0), (f32)(s16)(box.f6 - box.f2));
    fn_800075D8();
    corner.c3 = fill.c3;
    corner.c2 = fill.c2;
    corner.c1 = fill.c1;
    corner.c0 = fill.c0;
    fn_800072B0(&corner.c0, &corner.c1, &corner.c2, &corner.c3);
    fn_80007884();
    fn_8006ECCC(lbl_803680C8, base + 0x30, 1);
    fn_8000A258();
    fn_80009C0C((-2.0f));
    fn_8000A248();
    c28 = &lbl_80367C28;
    yA = (s16)(top + (s16)(bc0[3] - bc0[1]));
    yB = (s16)(bottom - (s16)(c10[3] - c10[1]));
    h28 = (s16)(c28[3] - c28[1]);
    w28 = (s16)(c28[2] - c28[0]);
    box.f2 = top;
    box.f6 = bottom;
    box.f0 = rect.f0;
    box.f4 = right;
    box.f2 = yA;
    box.f6 = yB;
    midY = (s16)(yA + (((s16)(yB - yA) >> 1) - (h28 >> 1)));
    midX = (s16)(rect.f0 + (((s16)(right - rect.f0) - w28) >> 1));
    if (w28 != 0 && h28 != 0) {
        fn_8000A258();
        fn_8000A174(base + 0x30, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)midX, (f32)midY,
                    (f32)c28[0], (f32)c28[1], (f32)w28, (f32)h28);
        fn_80007884();
    }
    fn_80009E64(saved, sp38);
}
#pragma opt_common_subs on
#pragma pop
void fn_80160F00(s16 x, s16 y, u8 flag, s32 texFlags) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    typedef struct UiRect { s16 f0; s16 f2; s16 f4; s16 f6; } UiRect;
    extern UiRect lbl_80367F20;
    extern UiRect lbl_80367F28;
    s16 xl;
    s16 yl;
    s32 tf;
    s16 h;
    s16 w;
    s32 texId;
    u32 scratch;

    xl = x;
    yl = y;
    tf = texFlags;
    scratch = (u32)&lbl_80330D18;

    texId = 0x15;
    if (flag != 0) {
        texId = 0x14;
    }
    fn_8006ECCC(lbl_803680C8, (void *)scratch, texId);

    h = (s16)((flag != 0 ? &lbl_80367F20 : &lbl_80367F28)->f6 -
             (flag != 0 ? &lbl_80367F20 : &lbl_80367F28)->f2);
    w = (s16)((flag != 0 ? &lbl_80367F20 : &lbl_80367F28)->f4 -
             (flag != 0 ? &lbl_80367F20 : &lbl_80367F28)->f0);

    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(tf | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(
            (f32)xl,
            (f32)yl,
            (f32)(flag != 0 ? &lbl_80367F20 : &lbl_80367F28)->f0,
            (f32)(flag != 0 ? &lbl_80367F20 : &lbl_80367F28)->f2,
            (f32)w,
            (f32)h);
        fn_80007884();
    }
}
#pragma push
#pragma use_lmw_stmw on
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_801610A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32,f32,f32,f32);
    void fn_800075D8(void);
    void fn_800072B0(s32 *,s32 *,s32 *,s32 *);
    void fn_80007884(void);
    void fn_80007668(s32 *);
    extern s8 lbl_803680D6;
    extern s8 lbl_803680D7;
    extern u8 lbl_80330D58[];
    extern u8 lbl_803680D8[8];
    extern f64 lbl_8036A868;

    s32 right, bottom, bottom2;
    s32 x, y, w, h, flags;
    s16 h3;
    Color4rev initial;
    Color4 corner;
    Color4 colors;
    s32 finalColor;
    u8 zero;
    Color4 *palette;

    x = (s16)arg0;
    y = (s16)arg1;
    w = (s16)arg2;
    h = (s16)arg3;
    flags = arg4;
    bottom2 = (s16)(y + h);
    h3 = h / 3;
    bottom = (s16)(y + h3);
    right = (s16)(x + w);
    if (lbl_803680D6 == 0) {
        palette = (Color4 *)lbl_80330D58;
        zero = 0;
        ((Color *)&initial.c0)->r = zero; ((Color *)&initial.c0)->g = zero; ((Color *)&initial.c0)->b = zero; ((Color *)&initial.c0)->a = zero;
        ((Color *)&initial.c1)->r = zero; ((Color *)&initial.c1)->g = zero; ((Color *)&initial.c1)->b = zero; ((Color *)&initial.c1)->a = zero;
        ((Color *)&initial.c2)->r = zero; ((Color *)&initial.c2)->g = zero; ((Color *)&initial.c2)->b = zero; ((Color *)&initial.c2)->a = 0xFF;
        ((Color *)&initial.c3)->r = zero; ((Color *)&initial.c3)->g = zero; ((Color *)&initial.c3)->b = zero; ((Color *)&initial.c3)->a = 0xFF;
        palette->c0 = initial.c0;
        palette->c1 = initial.c1;
        palette->c2 = initial.c2;
        palette->c3 = initial.c3;
        lbl_803680D6 = 1;
    }

    if (lbl_803680D7 == 0) {
        lbl_803680D8[0] = 0;
        lbl_803680D8[1] = 0;
        lbl_803680D8[2] = 0;
        lbl_803680D8[3] = 0xFF;
        lbl_803680D7 = 1;
    }

    fn_8000A258();
    flags |= 2;
    fn_8000A174(0, (u16)flags);
    fn_8000A248();

    colors = *(Color4 *)lbl_80330D58;
    fn_80007898(3);

    fn_800077D8((f32)(s16)arg0, (f32)(s16)arg1, (f32)(s16)(right - x), (f32)(s16)(bottom - y));
    fn_800075D8();

    corner.c3 = colors.c3;
    corner.c2 = colors.c2;
    corner.c1 = colors.c1;
    corner.c0 = colors.c0;
    fn_800072B0((s32 *)&corner.c0,
                (s32 *)&corner.c1,
                (s32 *)&corner.c2,
                (s32 *)&corner.c3);

    fn_80007884();
    fn_8000A258();
    fn_8000A174(0, (u16)flags);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)(s16)arg0, (f32)bottom, (f32)(s16)(right - x), (f32)(s16)(bottom2 - bottom));
    finalColor = *(s32 *)lbl_803680D8;
    fn_80007668(&finalColor);
    fn_80007884();
}
#pragma pop
#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_80161364(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    typedef struct {
        u8 r, g, b, a;
    } Color4;
    void fn_8000A258(void);
    void fn_8000A174(s32, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800072B0(Color4 *, Color4 *, Color4 *, Color4 *);
    void fn_80007884(void);
    void fn_80007668(Color4 *);
    extern s8 lbl_803680D4;
    extern s8 lbl_803680D5;
    extern Color4 lbl_80330D38[4];
    extern Color4 lbl_80330D48[4];
    s16 x1;
    s16 yA;
    s16 yB;
    s16 yC;
    s16 y0;
    s16 x0;
    s16 third;
    Color4 a0, a1, a2, a3;
    Color4 b0, b1, b2, b3;
    Color4 rev1_3, rev1_2, rev1_1, rev1_0;
    Color4 c1_3, c1_2, c1_1, c1_0;
    Color4 tip;
    Color4 rev2_3, rev2_2, rev2_1, rev2_0;
    Color4 c2_3, c2_2, c2_1, c2_0;

    x0 = (s16)arg0;
    y0 = (s16)arg1;
    x1 = x0 + (s16)arg2;
    third = (s16)arg3 / 3;
    yA = y0 + third;
    yB = y0 + third * 2;
    yC = y0 + third * 3;

    if (!lbl_803680D4) {
        a0.r = 0; a0.g = 0; a0.b = 0; a0.a = 0;
        lbl_80330D38[0] = a0;
        a1.r = 0; a1.g = 0; a1.b = 0; a1.a = 0;
        lbl_80330D38[1] = a1;
        a2.r = 0; a2.g = 0; a2.b = 0; a2.a = 0xFF;
        lbl_80330D38[2] = a2;
        a3.r = 0; a3.g = 0; a3.b = 0; a3.a = 0xFF;
        lbl_80330D38[3] = a3;
        lbl_803680D4 = 1;
    }
    if (!lbl_803680D5) {
        b0.r = 0; b0.g = 0; b0.b = 0; b0.a = 0xFF;
        b1.r = 0; b1.g = 0; b1.b = 0; b1.a = 0xFF;
        b2.r = 0; b2.g = 0; b2.b = 0; b2.a = 0;
        b3.r = 0; b3.g = 0; b3.b = 0; b3.a = 0;
        lbl_80330D48[0] = b0;
        lbl_80330D48[1] = b1;
        lbl_80330D48[2] = b2;
        lbl_80330D48[3] = b3;
        lbl_803680D5 = 1;
    }

    fn_8000A258();
    arg4 |= 2;
    fn_8000A174(0, (u16)arg4);
    fn_8000A248();
    c1_0 = lbl_80330D38[0];
    c1_1 = lbl_80330D38[1];
    c1_2 = lbl_80330D38[2];
    c1_3 = lbl_80330D38[3];
    fn_80007898(3);
    fn_800077D8((f32)(s16)arg0, (f32)(s16)arg1, (f32)(s16)(x1 - x0), (f32)(s16)(yA - y0));
    fn_800075D8();
    rev1_3 = c1_3; rev1_2 = c1_2; rev1_1 = c1_1; rev1_0 = c1_0;
    fn_800072B0(&rev1_0, &rev1_1, &rev1_2, &rev1_3);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(0, (u16)arg4);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)(s16)arg0, (f32)yA, (f32)(s16)(x1 - x0), (f32)(s16)(yB - yA));
    tip = lbl_80330D48[0];
    fn_80007668(&tip);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(0, (u16)arg4);
    fn_8000A248();
    c2_0 = lbl_80330D48[0];
    c2_1 = lbl_80330D48[1];
    c2_2 = lbl_80330D48[2];
    c2_3 = lbl_80330D48[3];
    fn_80007898(3);
    fn_800077D8((f32)(s16)arg0, (f32)yB, (f32)(s16)(x1 - x0), (f32)(s16)(yC - yB));
    fn_800075D8();
    rev2_3 = c2_3; rev2_2 = c2_2; rev2_1 = c2_1; rev2_0 = c2_0;
    fn_800072B0(&rev2_0, &rev2_1, &rev2_2, &rev2_3);
    fn_80007884();
}
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_80161778(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK fn_80007668(s32 *);
    void fn_80007790(f32, f32, f32, f32);
    M2C_UNK fn_8000A258(void);
    M2C_UNK fn_8000A174(void *, u16);
    M2C_UNK fn_8000A248(void);
    M2C_UNK fn_80007898(s32);
    M2C_UNK fn_8000770C(f32, f32, f32, f32, f32, f32);
    M2C_UNK fn_80007884(void);
    M2C_UNK fn_80161B98(s32, s32, s32, s16, s32, M2C_UNK *, M2C_UNK *, M2C_UNK);
    extern u8 lbl_80330CE8[48];
    extern M2C_UNK lbl_80367C10;
    extern M2C_UNK lbl_80367C18;
    extern M2C_UNK lbl_80367C20;
    extern u8 lbl_80330D18[64];
    extern f64 lbl_8036A868;
    s16 temp_r0;
    s16 temp_r7;
    s16 *left = (s16 *)&lbl_80367C10;
    s16 *right = (s16 *)&lbl_80367C20;
    s16 temp_r3;
    s16 temp_r27;
    u8 color[4];
    s32 sp8;
    f32 temp_f2;

    temp_r7 = left[2] - M2C_FIELD(&lbl_80367C10, s16 *, 0);
    temp_r27 = arg2 - ((s16)(left[2] - M2C_FIELD(&lbl_80367C10, s16 *, 0)) + (s16)(right[2] - M2C_FIELD(&lbl_80367C20, s16 *, 0)));
    temp_r0 = left[3] - left[1];
    if ((temp_r7 != 0) && (temp_r0 != 0)) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(arg3 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)(s16)arg0, (f32)(s16)arg1, (f32)M2C_FIELD(&lbl_80367C10, s16 *, 0), (f32)left[1], (f32)temp_r7, (f32)temp_r0);
        fn_80007884();
    }
    temp_r3 = left[2] - M2C_FIELD(&lbl_80367C10, s16 *, 0);
    color[0] = 0xFF;
    color[1] = 0xFF;
    arg0 = arg0 + temp_r3;
    color[2] = 0xFF;
    color[3] = 0xFF;
    fn_8000A258();
    fn_8000A174(NULL, (u16)(arg3 | 2));
    fn_8000A248();
    fn_80007898(4);
    temp_f2 = (0.5f) + (f32)(s16)arg1;
    fn_80007790((0.5f) + (f32)(s16)arg0, temp_f2, (0.5f) + (f32)(s16)(arg0 + temp_r27), temp_f2);
    sp8 = *(s32 *)color;
    fn_80007668(&sp8);
    fn_80007884();
    fn_80161B98(arg0, arg1, temp_r27, (s16)(M2C_FIELD(&lbl_80367C18, s16 *, 6) - M2C_FIELD(&lbl_80367C18, s16 *, 2)), arg3, &lbl_80367C18, (M2C_UNK *)lbl_80330CE8, 0);
    left = (s16 *)&lbl_80367C20;
    arg0 += temp_r27;
    temp_r7 = left[3] - left[1];
    temp_r0 = right[2] - M2C_FIELD(&lbl_80367C20, s16 *, 0);
    if ((temp_r0 != 0) && (temp_r7 != 0)) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(arg3 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)(s16)arg0, (f32)(s16)arg1, (f32)M2C_FIELD(&lbl_80367C20, s16 *, 0), (f32)left[1], (f32)temp_r0, (f32)temp_r7);
        fn_80007884();
    }
}
#pragma pop
void fn_80161AA8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 *arg5) {
    void fn_8000A258(void);
    void fn_8000A174(s32, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007790(f32, f32, f32, f32);
    void fn_80007668(s32 *);
    void fn_80007884(void);
    extern f64 lbl_8036A868;
    s32 packedColor;

    fn_8000A258();
    fn_8000A174(0, (u16)(arg4 | 2));
    fn_8000A248();
    fn_80007898(4);
    fn_80007790((0.5f) + (f32)arg0, (0.5f) + (f32)arg1, (0.5f) + (f32)arg2, (0.5f) + (f32)arg3);
    packedColor = *arg5;
    fn_80007668(&packedColor);
    fn_80007884();
}
#pragma use_lmw_stmw reset
void fn_80161B98(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s16 *arg5, s32 *arg6, s32 arg7) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800076EC(void);
    void fn_800076CC(void);
    void fn_800075D8(void);
    void fn_80007588(void);
    void fn_80007538(void);
    void fn_800072B0(Color *, Color *, Color *, Color *);
    void fn_80007884(void);
    Color sp2C;
    extern u8 lbl_80330D18[64];
    extern f64 lbl_8036A868;
    Color sp28;
    Color sp24;
    Color sp20;
    Color sp1C;
    Color sp18;
    Color sp14;
    Color sp10;
    Color tmp;
    Color tmp2;
    s32 c3;
    unsigned c2;
    int c1;
    unsigned long c0;
    s16 t1;
    register s16 t0;
    s16 w;
    s16 h;

    w = arg2;
    h = arg3;
    if (w == 0 || h == 0) {
        return;
    }
    fn_8000A258();
    fn_8000A174((void *)&lbl_80330D18, (u16)(arg4 | 1));
    fn_8000A248();
    c0 = arg6[0];
    c1 = arg6[1];
    c2 = arg6[2];
    c3 = arg6[3];
    *(s32 *)&sp2C = c0;
    *(s32 *)&sp28 = c1;
    *(s32 *)&sp24 = c2;
    *(s32 *)&sp20 = c3;
    fn_80007898(3);
    fn_800077D8((f32)arg0, (f32)arg1, (f32)w, (f32)h);
    t1 = arg5[1];
    t0 = arg5[0];
    fn_800077B0((f32)t0, (f32)t1, (f32)(s16)(arg5[2] - t0), (f32)(s16)(arg5[3] - t1));
    if (arg7 & 1) {
        fn_800076EC();
        *(s32 *)&tmp = *(s32 *)&sp2C;
        if (&sp2C != &sp28) {
            sp2C.r = sp28.r;
            sp2C.g = sp28.g;
            sp2C.b = sp28.b;
            sp2C.a = sp28.a;
        }
        if (&sp28 != &tmp) {
            sp28.r = tmp.r;
            sp28.g = tmp.g;
            sp28.b = tmp.b;
            sp28.a = tmp.a;
        }
    }
    if (arg7 & 2) {
        fn_800076CC();
        *(s32 *)&tmp2 = *(s32 *)&sp24;
        if (&sp24 != &sp20) {
            sp24.r = sp20.r;
            sp24.g = sp20.g;
            sp24.b = sp20.b;
            sp24.a = sp20.a;
        }
        if (&sp20 != &tmp2) {
            sp20.r = tmp2.r;
            sp20.g = tmp2.g;
            sp20.b = tmp2.b;
            sp20.a = tmp2.a;
        }
    }
    fn_800075D8();
    if (arg7 & 0x100) {
        fn_80007588();
    }
    if (arg7 & 0x200) {
        fn_80007538();
    }
    *(s32 *)&sp10 = *(s32 *)&sp20;
    *(s32 *)&sp14 = *(s32 *)&sp24;
    *(s32 *)&sp18 = *(s32 *)&sp28;
    *(s32 *)&sp1C = *(s32 *)&sp2C;
    fn_800072B0(&sp1C, &sp18, &sp14, &sp10);
    fn_80007884();
}
/* Draw a colored screen rect sized from uvRect, with optional UV flip/rotate. */
void fn_80161E58(s16 x, s16 y, s32 texFlags, s16 *uvRect, s32 *color, s32 uvFlags) {
    void fn_80007538(void);
    void fn_80007588(void);
    void fn_80007668(s32 *);
    void fn_800076CC(void);
    void fn_800076EC(void);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_8000A174(s32, u16);
    void fn_8000A248(void);
    void fn_8000A258(void);
    extern f64 lbl_8036A868;
    s32 packedColor;

    fn_8000A258();
    fn_8000A174(0, (u16)(texFlags | 2));
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, (f32)(s16)(uvRect[2] - uvRect[0]), (f32)(s16)(uvRect[3] - uvRect[1]));
    if (uvFlags & 1) {
        fn_800076EC();
    }
    if (uvFlags & 2) {
        fn_800076CC();
    }
    if (uvFlags & 0x100) {
        fn_80007588();
    }
    if (uvFlags & 0x200) {
        fn_80007538();
    }
    packedColor = *color;
    fn_80007668(&packedColor);
    fn_80007884();
}

void fn_80161F7C(void);


s32 fn_8005BA10(char *name);
u8 fn_80161FB8(void);


void fn_80162018(void);


void fn_80162054(void);


s32 fn_801620AC(void);

extern f64 lbl_8036A868;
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
