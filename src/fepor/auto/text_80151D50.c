// Cut from fepor-decomp unit auto__text_8014E3A0.c (tools/cut_fepor.py).
/* Functions from 0x8014E3A0 to 0x801620BC, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void fn_8015C674__pt(s16, s16, s32, s32, u8, s32) __asm__(FE9_SYM_PFX "fn_8015C674");
#endif
extern const f32 lbl_8036A850;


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
extern "C" void *fn_80151D50(void *arg0, s32 arg1, s32 arg2, void *arg3, f32 *arg4, f32 *arg5) {
    extern const char lbl_80277430[];
    extern u8 lbl_80293A88[];
    extern s32 lbl_80367BA8;
    struct Effect {
        u8 pad0[0x40];
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void SetPos(f32, f32, f32) = 0;
        virtual void v8() = 0;
        virtual void SetRot(f32, f32, f32) = 0;
    };
    M2C_UNK name[3];
    M2C_UNK kind[3];
    M2C_UNK alloc1;
    M2C_UNK alloc2;
    void *task;
    s32 id;
    f32 x, y, z;

    fn_800C9ABC(name, lbl_80277430 + 8, &alloc1);
    fn_800C9ABC(kind, lbl_80277430 + 0xF, &alloc2);
    fn_800DBE34(arg0, arg1, name, arg2, kind);
    fn_800C9A60(kind, -1);
    fn_800C9A60(name, -1);
    M2C_FIELD(arg0, void **, 0x40) = lbl_80293A88;
    M2C_FIELD(arg0, f32 *, 0xBC) = lbl_8036A850;
    M2C_FIELD(arg0, f32 *, 0xB8) = lbl_8036A850;
    M2C_FIELD(arg0, f32 *, 0xB4) = lbl_8036A850;
    M2C_FIELD(arg0, u8 *, 0xC4) = 0;
    task = fn_80053C30(fn_800C93EC(arg3), 4);
#if TARGET_PC
    /* the task's sub-object (+0x30) can be NULL; the console wrote the three callbacks and the
       id into low memory (address 0 is RAM there), the host faulted (monkey testing, C26 map) */
    if (task != NULL && M2C_FIELD(task, void **, 0x30) == NULL) {
        M2C_FIELD(arg0, s32 *, 0xAC) = ++lbl_80367BA8;
        fn_80053658(task, 0, arg0);
    } else
#endif
    if (task != NULL) {
        id = ++lbl_80367BA8;
        M2C_FIELD(arg0, s32 *, 0xAC) = id;
        M2C_FIELD(M2C_FIELD(task, void **, 0x30), void **, 0x40) = (void *)fn_8015160C;
        M2C_FIELD(M2C_FIELD(task, void **, 0x30), void **, 0x3C) = (void *)fn_801515F4;
        M2C_FIELD(M2C_FIELD(task, void **, 0x30), void **, 0x44) = (void *)fn_801515B8;
        fn_80053658(task, 0, arg0);
        M2C_FIELD(M2C_FIELD(task, void **, 0x30), s16 *, 0) = M2C_FIELD(arg0, s32 *, 0xAC);
    } else {
        M2C_FIELD(arg0, s32 *, 0xAC) = -1;
    }
    M2C_FIELD(arg0, void **, 0xB0) = task;
    x = arg4[0];
    M2C_FIELD(arg0, s32 *, 0xC0) = 0;
    y = arg4[1];
    z = arg4[2];
    ((Effect *)arg0)->SetPos(x, y, z);
    ((Effect *)arg0)->SetRot(arg5[0], arg5[1], arg5[2]);
    return arg0;
}

#pragma cplusplus off
void fn_80151EDC(s16 x, s16 y, s32 texFlags) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern u8 lbl_80330D18[64];
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_803680A0;
    s16 h;
    s16 w;

    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0xAB);
    h = (s16)(lbl_803680A0.f6 - lbl_803680A0.f2);
    w = (s16)(lbl_803680A0.f4 - lbl_803680A0.f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(texFlags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)lbl_803680A0.f0, (f32)lbl_803680A0.f2, (f32)w, (f32)h);
        fn_80007884();
    }
}
#pragma cplusplus off
void fn_80152010(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s32 arg4)
{
    void fn_8006ECCC(void *, void *, s32);
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007884(void);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_80007668(void *);
    extern u8 lbl_80330D18[];
    extern void *lbl_803680C8;
    extern s16 lbl_80368088[4], lbl_80368090[4], lbl_80368098[4];
    s16 w2;
    u8 color[4];
    u32 c2, c1, c0;
    s16 x1,x2,right,h2,h1,w1,left;
    s32 w0,h0;
    register s32 raw;

    color[0] = 255;
    color[1] = 255;
    color[2] = 255;
    color[3] = arg3;
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0xa8);
    h0 = (s16)(lbl_80368088[3] - lbl_80368088[1]);
    w0 = (s16)(lbl_80368088[2] - lbl_80368088[0]);
    if ((s16)w0 && (s16)h0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(arg4 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(arg0, arg1, lbl_80368088[0], lbl_80368088[1], w0, h0);
        c1 = *(u32 *)color;
        fn_80007668(&c1);
        fn_80007884();
    }
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0xa9);
    left = lbl_80368088[2] - lbl_80368088[0];
    right = lbl_80368098[2] - lbl_80368098[0];
    h1 = lbl_80368090[3] - lbl_80368090[1];
    w1 = arg2 - left - right;
    x1 = arg0 + left;
    if (w1 && h1) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(arg4 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8(x1, arg1, w1, h1);
        fn_800077B0(lbl_80368090[0], lbl_80368090[1], (s16)(lbl_80368090[2] - lbl_80368090[0]), (s16)(lbl_80368090[3] - lbl_80368090[1]));
        c2 = *(u32 *)color;
        fn_80007668(&c2);
        fn_80007884();
    }
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0xaa);
    raw = lbl_80368098[2] - lbl_80368098[0];
    x2 = arg0 + (arg2 - (s16)raw);
    w2 = raw;
    h2 = lbl_80368098[3] - lbl_80368098[1];
    if ((s16)w2 && h2) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(arg4 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(x2, arg1, lbl_80368098[0], lbl_80368098[1], (s16)w2, h2);
        c0 = *(u32 *)color;
        fn_80007668(&c0);
        fn_80007884();
    }
}
void fn_80152414(s16 arg0, s16 arg1, s32 arg2) {
void fn_8006ECCC(s32,void *,s32);
void fn_8000A174(void *,u16);
void fn_8000A258(void);
void fn_8000A248(void);
void fn_80007898(s32);
void fn_8000770C(f32,f32,f32,f32,f32,f32);
void fn_80007884(void);
extern s32 lbl_803680C8;
extern u8 lbl_80330D18[];
extern struct {s16 x,y,right,bottom;} lbl_80368078;
s16 h;
s16 w;
fn_8006ECCC(lbl_803680C8,lbl_80330D18,0xa6);
h=(s16)(lbl_80368078.bottom-lbl_80368078.y);
w=(s16)(lbl_80368078.right-lbl_80368078.x);
if(w!=0 && h!=0) {
fn_8000A258();
fn_8000A174(lbl_80330D18,(u16)(arg2|1));
fn_8000A248();
fn_80007898(1);
fn_8000770C((f32)arg0,(f32)arg1,(f32)lbl_80368078.x,(f32)lbl_80368078.y,(f32)w,(f32)h);
fn_80007884();
}
}

void fn_80152548(s16 arg0, s16 arg1, s32 arg2) {
void fn_8006ECCC(s32,void *,s32);
void fn_8000A174(void *,u16);
void fn_8000A258(void);
void fn_8000A248(void);
void fn_80007898(s32);
void fn_8000770C(f32,f32,f32,f32,f32,f32);
void fn_80007884(void);
extern s32 lbl_803680C8;
extern u8 lbl_80330D18[];
extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80368070;
s16 h;
s16 w;
fn_8006ECCC(lbl_803680C8,(void *)&lbl_80330D18,0xa5);
h=(s16)(lbl_80368070.f6-lbl_80368070.f2);
w=(s16)(lbl_80368070.f4-lbl_80368070.f0);
if(w!=0 && h!=0) {
fn_8000A258();
fn_8000A174((void *)&lbl_80330D18,(u16)(arg2|1));
fn_8000A248();
fn_80007898(1);
fn_8000770C((f32)arg0,(f32)arg1,(f32)lbl_80368070.f0,(f32)lbl_80368070.f2,(f32)w,(f32)h);
fn_80007884();
}
}

void fn_8015267C(s16 arg0, s16 arg1, s32 arg2) {
void fn_8006ECCC(s32,void *,s32);
void fn_8000A174(void *,u16);
void fn_8000A258(void);
void fn_8000A248(void);
void fn_80007898(s32);
void fn_8000770C(f32,f32,f32,f32,f32,f32);
void fn_80007884(void);
extern s32 lbl_803680C8;
extern u8 lbl_80330D18[];
extern struct {s16 x,y,right,bottom;} lbl_80368068;
s16 h;
s16 w;
fn_8006ECCC(lbl_803680C8,lbl_80330D18,0xa4);
h=(s16)(lbl_80368068.bottom-lbl_80368068.y);
w=(s16)(lbl_80368068.right-lbl_80368068.x);
if(w!=0 && h!=0) {
fn_8000A258();
fn_8000A174(lbl_80330D18,(u16)(arg2|1));
fn_8000A248();
fn_80007898(1);
fn_8000770C((f32)arg0,(f32)arg1,(f32)lbl_80368068.x,(f32)lbl_80368068.y,(f32)w,(f32)h);
fn_80007884();
}
}

extern void fn_8006ECCC(s32*, s32);
void fn_801527B0(s16 arg0, s16 arg1, s32 arg2) {
void fn_8006ECCC(s32,void *,s32);
void fn_8000A174(void *,u16);
void fn_8000A258(void);
void fn_8000A248(void);
void fn_80007898(s32);
void fn_8000770C(f32,f32,f32,f32,f32,f32);
void fn_80007884(void);
extern s32 lbl_803680C8;
extern u8 lbl_80330D18[];
extern struct {s16 x,y,right,bottom;} lbl_80368060;
s16 h;
s16 w;
fn_8006ECCC(lbl_803680C8,lbl_80330D18,0xa3);
h=(s16)(lbl_80368060.bottom-lbl_80368060.y);
w=(s16)(lbl_80368060.right-lbl_80368060.x);
if(w!=0 && h!=0) {
fn_8000A258();
fn_8000A174(lbl_80330D18,(u16)(arg2|1));
fn_8000A248();
fn_80007898(1);
fn_8000770C((f32)arg0,(f32)arg1,(f32)lbl_80368060.x,(f32)lbl_80368060.y,(f32)w,(f32)h);
fn_80007884();
}
}

void fn_801528E4(s16 arg0, s16 arg1, s32 arg2) {
void fn_8006ECCC(s32,void *,s32);
void fn_8000A174(void *,u16);
void fn_8000A258(void);
void fn_8000A248(void);
void fn_80007898(s32);
void fn_8000770C(f32,f32,f32,f32,f32,f32);
void fn_80007884(void);
extern s32 lbl_803680C8;
extern u8 lbl_80330D18[];
extern struct {s16 x,y,right,bottom;} lbl_80368058;
s16 h;
s16 w;
fn_8006ECCC(lbl_803680C8,lbl_80330D18,0xa2);
h=(s16)(lbl_80368058.bottom-lbl_80368058.y);
w=(s16)(lbl_80368058.right-lbl_80368058.x);
if(w!=0 && h!=0) {
fn_8000A258();
fn_8000A174(lbl_80330D18,(u16)(arg2|1));
fn_8000A248();
fn_80007898(1);
fn_8000770C((f32)arg0,(f32)arg1,(f32)lbl_80368058.x,(f32)lbl_80368058.y,(f32)w,(f32)h);
fn_80007884();
}
}

extern s32 lbl_803680C8;
extern u8 lbl_80330D18[64];
extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367BE8;
void fn_80152A18(s16 arg0, s16 arg1, s32 arg2) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    s16 h;
    s16 w;

    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x76);
    h = (s16)(lbl_80367BE8.f6 - lbl_80367BE8.f2);
    w = (s16)(lbl_80367BE8.f4 - lbl_80367BE8.f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg2 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)arg0, (f32)arg1, (f32)lbl_80367BE8.f0, (f32)lbl_80367BE8.f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

void fn_80152B4C(s16 arg0, s16 arg1, s32 arg2, s32 arg3) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern u8 lbl_80330D18[64];
    extern struct { s16 x, y, right, bottom; } lbl_80368048;
    s16 h;
    s16 w;
    s16 *rect;
    s32 flags;
    s32 i;
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0xA0);
    flags = arg3 | 1;
    i = 0;
    rect = (s16 *)&lbl_80368048;
    for (; i < arg2; i++) {
        h = (s16)(rect[3] - rect[1]);
        w = (s16)(rect[2] - lbl_80368048.x);
        if (w != 0 && h != 0) {
            fn_8000A258();
            fn_8000A174(lbl_80330D18, (u16)flags);
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)arg0, (f32)arg1, (f32)lbl_80368048.x, (f32)rect[1], (f32)w, (f32)h);
            fn_80007884();
        }
        arg0 += (s16)(rect[2] - lbl_80368048.x);
    }
}

void fn_80152CAC(s16 arg0, s16 arg1, s32 arg2) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80368030;
    s16 h;
    s16 w;

    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x67);
    h = (s16)(lbl_80368030.f6 - lbl_80368030.f2);
    w = (s16)(lbl_80368030.f4 - lbl_80368030.f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg2 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)arg0, (f32)arg1, (f32)lbl_80368030.f0, (f32)lbl_80368030.f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

void fn_80152DE0(s16 x, s16 y, u8 row, u8 col, s32 texFlags) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern const s32 lbl_802774D0[4][2];
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80368038;
    s16 h;
    s16 w;
    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, lbl_802774D0[row][col]);
    h = (s16)(lbl_80368038.f6 - lbl_80368038.f2);
    w = (s16)(lbl_80368038.f4 - lbl_80368038.f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(texFlags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)lbl_80368038.f0, (f32)lbl_80368038.f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

#pragma use_lmw_stmw on
void fn_80152F28(s16 arg0, s16 arg1, u8 arg2, s32 arg3) {
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80009C0C(f32);
    extern s32 lbl_803680CC;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_803680B0;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_803680B8;
    extern f32 lbl_8036A878;
    f32 sp8;
    s16 *var_r29b;
    s32 temp_r28;
    s16 *var_r29;
    s16 temp_r30;
    s16 temp_r31;

    temp_r28 = fn_80009E44(&sp8);
    fn_8006ECCC(lbl_803680CC, (void *)&lbl_80330D18, 1);
    var_r29 = (s16 *)&lbl_803680B0;
    temp_r31 = (s16)(var_r29[3] - var_r29[1]);
    temp_r30 = (s16)(var_r29[2] - lbl_803680B0.f0);
    if (temp_r30 != 0 && temp_r31 != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg3 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)arg0, (f32)arg1, (f32)lbl_803680B0.f0, (f32)var_r29[1], (f32)temp_r30, (f32)temp_r31);
        fn_80007884();
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036A878);
    fn_8000A248();
    fn_8006ECCC(lbl_803680CC, (void *)&lbl_80330D18, arg2);
    var_r29b = (s16 *)&lbl_803680B8;
    temp_r30 = (s16)(var_r29b[3] - var_r29b[1]);
    temp_r31 = (s16)(var_r29b[2] - var_r29b[0]);
    if (temp_r31 != 0 && temp_r30 != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg3 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)(s16)(arg0 + 8), (f32)(s16)(arg1 + 8), (f32)lbl_803680B8.f0, (f32)var_r29b[1], (f32)temp_r31, (f32)temp_r30);
        fn_80007884();
    }
    fn_80009E64(temp_r28, sp8);
}
#pragma use_lmw_stmw reset
void fn_80153190(s16 arg0, s16 arg1, u8 arg2, s32 arg3) {
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80009C0C(f32);
    extern s32 lbl_803680CC;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_803680A8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_803680B8;
    extern f32 lbl_8036A878;
    f32 sp8;
    s16 *var_r29b;
    s32 temp_r28;
    s16 *var_r29;
    s16 temp_r30;
    s16 temp_r31;

    temp_r28 = fn_80009E44(&sp8);
    fn_8006ECCC(lbl_803680CC, (void *)&lbl_80330D18, 0);
    {
        s16 t2, t6, t0, t4;
        var_r29 = (s16 *)&lbl_803680A8;
        t2 = var_r29[1];
        t6 = var_r29[3];
        t0 = var_r29[0];
        t4 = var_r29[2];
        temp_r31 = (s16)(t6 - t2);
        temp_r30 = (s16)(t4 - t0);
        if (temp_r30 != 0 && temp_r31 != 0) {
            fn_8000A258();
            fn_8000A174((void *)&lbl_80330D18, (u16)(arg3 | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)arg0, (f32)arg1, (f32)lbl_803680A8.f0, (f32)var_r29[1], (f32)temp_r30, (f32)temp_r31);
            fn_80007884();
        }
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036A878);
    fn_8000A248();
    fn_8006ECCC(lbl_803680CC, (void *)&lbl_80330D18, arg2);
    var_r29b = (s16 *)&lbl_803680B8;
    temp_r30 = (s16)(var_r29b[3] - var_r29b[1]);
    temp_r31 = (s16)(var_r29b[2] - lbl_803680B8.f0);
    if (temp_r31 != 0 && temp_r30 != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg3 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)(s16)(arg0 + 0x10), (f32)(s16)(arg1 + 8), (f32)lbl_803680B8.f0, (f32)var_r29b[1], (f32)temp_r31, (f32)temp_r30);
        fn_80007884();
    }
    fn_80009E64(temp_r28, sp8);
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_801533F8(s16 arg0, s16 arg1, u8 arg2, s32 arg3) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80368018;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80368020;
    extern u8 lbl_80330D18[64];
    s16 var_r26;
    s16 var_r27;
    s32 var_r28;
    s16 temp_r30;
    s16 temp_r31;

    var_r26 = arg0;
    var_r27 = arg1;
    var_r28 = arg3;
    if (arg2 != 0) {
        s16 *var_r29;
        fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x4B);
        var_r29 = (s16 *)&lbl_80368018;
        temp_r31 = (s16)(var_r29[3] - var_r29[1]);
        temp_r30 = (s16)(var_r29[2] - lbl_80368018.f0);
        if (temp_r30 != 0) {
            if (temp_r31 != 0) {
                fn_8000A258();
                fn_8000A174((void *)&lbl_80330D18, (u16)(var_r28 | 1));
                fn_8000A248();
                fn_80007898(1);
                fn_8000770C((f32)var_r26, (f32)var_r27, (f32)lbl_80368018.f0, (f32)var_r29[1], (f32)temp_r30, (f32)temp_r31);
                fn_80007884();
            }
        }
    } else {
        s16 *var_r29;
        fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x4C);
        var_r29 = (s16 *)&lbl_80368020;
        temp_r30 = (s16)(var_r29[3] - var_r29[1]);
        temp_r31 = (s16)(var_r29[2] - var_r29[0]);
        if (temp_r31 != 0) {
            if (temp_r30 != 0) {
                fn_8000A258();
                fn_8000A174((void *)&lbl_80330D18, (u16)(var_r28 | 1));
                fn_8000A248();
                fn_80007898(1);
                fn_8000770C((f32)var_r26, (f32)var_r27, (f32)lbl_80368020.f0, (f32)var_r29[1], (f32)temp_r31, (f32)temp_r30);
                fn_80007884();
            }
        }
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
/* Draw UI atlas tile 0x4A as an L-corner: horizontal arm, then vertical with UVs swapped. */
void fn_80153634(s16 x, s16 y, s32 texFlags) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800076EC(void);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern u8 lbl_80330D18[64];
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80368010;
    s16 drawX;
    s16 drawY;
    s32 flags;
    s16 *rect;
    s16 w;
    s16 h;
    s32 raw;

    drawX = x;
    drawY = y;
    flags = texFlags;
    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x4A);
    rect = (s16 *)&lbl_80368010;
    h = (s16)(rect[3] - rect[1]);
    w = (s16)(rect[2] - lbl_80368010.f0);
    if (w != 0) {
        if (h != 0) {
            fn_8000A258();
            fn_8000A174((void *)&lbl_80330D18, (u16)(flags | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)drawX, (f32)drawY, (f32)lbl_80368010.f0, (f32)rect[1], (f32)w, (f32)h);
            fn_80007884();
        }
    }
    raw = rect[2] - lbl_80368010.f0;
    drawX = (s16)(drawX + (s16)raw);
    w = (s16)(rect[3] - rect[1]);
    h = (s16)raw;
    if (h != 0) {
        if (w != 0) {
            fn_8000A258();
            fn_8000A174((void *)&lbl_80330D18, (u16)(flags | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)drawX, (f32)drawY, (f32)lbl_80368010.f0, (f32)rect[1], (f32)h, (f32)w);
            fn_800076EC();
            fn_80007884();
        }
    }
}

#pragma push
#pragma opt_lifetimes off
void fn_8015385C(s8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, u16 arg7) {
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80009C0C(f32);
    extern u8 lbl_80277488[];
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern struct { s16 f0, f2, f4, f6; } lbl_80367FC0, lbl_80367FC8, lbl_80367FD0, lbl_80367FA8, lbl_80367FB0, lbl_80367FB8;
    extern f32 lbl_8036A878;
    s32 saved;
    s32 *tbl;
    f32 sp8;
    s16 *p;
    s16 w1, y2, h, w;
    (void)arg3;

    saved = fn_80009E44(&sp8);
    tbl = (s32 *)(lbl_80277488 + (s8)arg0 * 0x18);
    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, *tbl++);
    h = (s16)(lbl_80367FC0.f6 - lbl_80367FC0.f2);
    w1 = (s16)(lbl_80367FC0.f4 - lbl_80367FC0.f0);
    if (w1 != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg7 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)arg1, (f32)arg2, (f32)lbl_80367FC0.f0, (f32)lbl_80367FC0.f2, (f32)w1, (f32)h);
        fn_80007884();
    }
    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, *tbl++);
    p = (s16 *)&lbl_80367FD0;
    {
        s16 h0 = (s16)(lbl_80367FC0.f6 - lbl_80367FC0.f2);
        s16 h1 = (s16)(p[3] - p[1]);
        y2 = (s16)(arg2 + h0);
        w = (s16)(lbl_80367FC8.f4 - lbl_80367FC8.f0);
        h = (s16)(arg4 - (h0 + h1));
        if (w != 0 && h != 0) {
            fn_8000A258();
            fn_8000A174((void *)&lbl_80330D18, (u16)(arg7 | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_800077D8((f32)arg1, (f32)y2, (f32)w, (f32)h);
            fn_800077B0((f32)lbl_80367FC8.f0, (f32)lbl_80367FC8.f2, (f32)(s16)(lbl_80367FC8.f4 - lbl_80367FC8.f0), (f32)(s16)(lbl_80367FC8.f6 - lbl_80367FC8.f2));
            fn_80007884();
        }
    }
    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, *tbl++);
    {
        h = (s16)(p[3] - p[1]);
        y2 = (s16)(arg2 + (arg4 - h));
        w = (s16)(lbl_80367FD0.f4 - lbl_80367FD0.f0);
        if (w != 0 && h != 0) {
            fn_8000A258();
            fn_8000A174((void *)&lbl_80330D18, (u16)(arg7 | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)arg1, (f32)y2, (f32)lbl_80367FD0.f0, (f32)p[1], (f32)w, (f32)h);
            fn_80007884();
        }
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036A878);
    fn_8000A248();
    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, *tbl++);
    h = (s16)(lbl_80367FA8.f6 - lbl_80367FA8.f2);
    w1 = (s16)(lbl_80367FA8.f4 - lbl_80367FA8.f0);
    if (w1 != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg7 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)arg1, (f32)(s16)(arg2 + arg5), (f32)lbl_80367FA8.f0, (f32)lbl_80367FA8.f2, (f32)w1, (f32)h);
        fn_80007884();
    }
    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, *tbl++);
    p = (s16 *)&lbl_80367FB8;
    {
        s16 h0 = (s16)(lbl_80367FA8.f6 - lbl_80367FA8.f2);
        s16 h1 = (s16)(p[3] - p[1]);
        y2 = (s16)(arg2 + (arg5 + h0));
        w = (s16)(lbl_80367FB0.f4 - lbl_80367FB0.f0);
        h = (s16)(arg6 - (h0 + h1));
        if (w != 0 && h != 0) {
            fn_8000A258();
            fn_8000A174((void *)&lbl_80330D18, (u16)(arg7 | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_800077D8((f32)arg1, (f32)y2, (f32)w, (f32)h);
            fn_800077B0((f32)lbl_80367FB0.f0, (f32)lbl_80367FB0.f2, (f32)(s16)(lbl_80367FB0.f4 - lbl_80367FB0.f0), (f32)(s16)(lbl_80367FB0.f6 - lbl_80367FB0.f2));
            fn_80007884();
        }
    }
    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, *tbl);
    {
        h = (s16)(p[3] - p[1]);
        y2 = (s16)(arg2 + ((arg5 + arg6) - h));
        w = (s16)(lbl_80367FB8.f4 - lbl_80367FB8.f0);
        if (w != 0 && h != 0) {
            fn_8000A258();
            fn_8000A174((void *)&lbl_80330D18, (u16)(arg7 | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)arg1, (f32)y2, (f32)lbl_80367FB8.f0, (f32)p[1], (f32)w, (f32)h);
            fn_80007884();
        }
    }
    fn_80009E64(saved, sp8);
}
#pragma pop

#pragma use_lmw_stmw reset

void fn_80154004(s16 arg0, s16 arg1, s32 arg2) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367F58;
    s16 h;
    s16 w;

    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x31);
    h = (s16)(lbl_80367F58.f6 - lbl_80367F58.f2);
    w = (s16)(lbl_80367F58.f4 - lbl_80367F58.f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg2 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)arg0, (f32)arg1, (f32)lbl_80367F58.f0, (f32)lbl_80367F58.f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

#pragma use_lmw_stmw on
void fn_80154138(s16 arg0, s16 arg1, s32 arg2) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800076EC(void);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367F90;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367F80;
    extern u8 lbl_80330D18[64];
    extern f64 lbl_8036A868;
    s16 x;
    s16 y;
    s32 flags;
    s16 *rect;
    s16 temp_r30;
    s16 temp_r31;

    x = arg0;
    y = arg1;
    flags = arg2;
    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x33);
    {
        s16 t2, t6, t0, t4;
        rect = (s16 *)&lbl_80367F90;
        t2 = rect[1];
        t6 = rect[3];
        t0 = lbl_80367F90.f0;
        t4 = rect[2];
        temp_r31 = (s16)(t6 - t2);
        temp_r30 = (s16)(t4 - t0);
        if (temp_r30 != 0 && temp_r31 != 0) {
            fn_8000A258();
            fn_8000A174((void *)&lbl_80330D18, (u16)(flags | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)x, (f32)y, (f32)lbl_80367F90.f0, (f32)rect[1], (f32)temp_r30, (f32)temp_r31);
            fn_80007884();
        }
    }
    {
        s16 off = (s16)(lbl_80367F80.f4 - lbl_80367F80.f0);
        x = (s16)(x + off);
        temp_r30 = (s16)(rect[3] - rect[1]);
        temp_r31 = (s16)(rect[2] - lbl_80367F90.f0);
        if (temp_r31 != 0 && temp_r30 != 0) {
            fn_8000A258();
            fn_8000A174((void *)&lbl_80330D18, (u16)(flags | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)x, (f32)y, (f32)lbl_80367F90.f0, (f32)rect[1], (f32)temp_r31, (f32)temp_r30);
            fn_800076EC();
            fn_80007884();
        }
    }
}
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_80154370(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
#pragma use_lmw_stmw on
    void fn_8015FC7C(s16, s16, s32, s32, u8, s32);
    s32 fn_80009E44(f32 *);
    s32 fn_8000E0E4(void *);
    s32 fn_80010B78(s32, s32, f32);
    s32 fn_80010770(s32, s32, f32);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A174(void*, u32);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007668(s32 *);
    void fn_80007884(void);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_8001019C(s16, s16, s32, s32, s16, ...);
    void fn_80009E64(s32, f32);
    extern u8 lbl_802774F0[];
    extern const f32 lbl_8036A874;
    extern const f32 lbl_8036A87C;
    extern const f32 lbl_8036A878;
    extern f64 lbl_8036A868;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367C40;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CE8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367C50;
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;

    f32 sp10;
    u8 spC[4];
    s32 sp8;
    s16 temp_r20;
    s16 *temp_r25;
    s16 *temp_r26;
    s16 temp_r27;
    s16 temp_r28;
    s16 temp_r29;
    s32 temp_r22;
    s32 width;
    s16 temp_r30;
    s32 temp_r31;
    s32 temp_r21;

    fn_8015FC7C(arg0, arg1, arg2, arg3, arg4, arg5);
    temp_r22 = fn_80009E44(&sp10);
    temp_r21 = fn_8000E0E4(lbl_802774F0 + 0x1DA);
    width = fn_80010B78(temp_r21, -1, lbl_8036A874);
    temp_r31 = fn_80010770(temp_r21, -1, lbl_8036A874);
    fn_8000A258();
    fn_80009C0C(lbl_8036A87C);
    fn_8000A248();

    {
        s16 *rC40 = (s16 *)&lbl_80367C40;
        s16 t4;
        s32 t5;
        s32 t7;
        s16 t8;

        temp_r26 = (s16 *)&lbl_80367CE8;
        temp_r25 = (s16 *)&lbl_80367C50;
        t5 = (s16)(rC40[2] - rC40[0]) + 1;
        t4 = (s16)(temp_r26[2] - temp_r26[0]);
        t7 = (s16)(temp_r25[3] - temp_r25[1]) + 8;
        temp_r30 = arg0 + t5;
        temp_r29 = arg1 + t7;
        temp_r27 = temp_r30 + (s16)(width + t4);
        t8 = (s16)(temp_r26[3] - temp_r26[1]);
        temp_r20 = temp_r29 + t8;
        temp_r28 = temp_r27 - t4;
        spC[0] = 0;
        spC[1] = 0;
        spC[2] = 0;
        spC[3] = 255;
    }

    fn_8000A258();
    fn_8000A174(NULL, 0x12);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)(s16)temp_r30, (f32)temp_r29, (f32)(s16)(temp_r28 - (s16)temp_r30), (f32)(s16)(temp_r20 - temp_r29));
    sp8 = *(s32 *)spC;
    fn_80007668(&sp8);
    fn_80007884();
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0xA);

    {
        s16 t5 = (s16)(lbl_80367CE8.f4 - lbl_80367CE8.f0);
        s16 t0 = (s16)(temp_r26[3] - temp_r26[1]);
        temp_r30 = (s16)(temp_r27 - t5);
        temp_r27 = t5;
        temp_r28 = t0;
        if (temp_r27 != 0) {
            if (temp_r28 != 0) {
                fn_8000A258();
                fn_8000A174(lbl_80330D18, 0x11);
                fn_8000A248();
                fn_80007898(1);
                fn_8000770C((f32)(s16)temp_r30, (f32)temp_r29, (f32)lbl_80367CE8.f0, (f32)temp_r26[1], (f32)temp_r27, (f32)temp_r28);
                fn_80007884();
            }
        }
    }

    temp_r20 = (s16)(((s16)(temp_r26[3] - temp_r26[1]) - temp_r31) >> 1);
    fn_8000A258();
    fn_80009C0C(lbl_8036A878);
    fn_8000A248();
    fn_8001019C(
        (s16)(arg0 + (s16)(temp_r26[2] - lbl_80367CE8.f0)),
        (s16)(arg1 + ((s16)(temp_r25[3] - temp_r25[1]) + 8 + temp_r20)),
        9, temp_r21, lbl_80367CE8.f0);
    fn_80009E64(temp_r22, sp10);
}
#pragma pop
void fn_801546B0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367F30;
    s16 h;
    s16 w;

    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x16);
    h = (s16)(lbl_80367F30.f6 - lbl_80367F30.f2);
    w = (s16)(lbl_80367F30.f4 - lbl_80367F30.f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg4 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)arg0, (f32)arg1, (f32)lbl_80367F30.f0, (f32)lbl_80367F30.f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

#pragma use_lmw_stmw on
/* Draw Job/Personal panel: window frame, icon, MD_JOB/MD_PSN labels, and exp gauge. */
void fn_801547E4(s16 x, s16 y, s32 width, s32 height, s32 gaugeMax, s32 alpha, s32 flags, f32 gaugeVal) {
    void fn_8015FC7C(s16, s16, s32, s32, s32, s32);
    s32 fn_80009E44(f32 *);
    void fn_8006ECCC(s32, void *, s32);
    u8 *fn_8018D900(s32);
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007668(s32 *);
    void fn_80007884(void);
    s32 fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void fn_8007CF98(s32, f32, f32, f32);
    void fn_80009E64(s32, f32);
    extern s32 lbl_803680C8;
    extern u8 lbl_80330D18[64];
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367CF8;
    extern f64 lbl_8036A868;
    extern f32 lbl_8036A874;
    extern f32 lbl_8036A880;
    extern u8 lbl_802774F0[];

    f32 savedZ;
    u8 colorBytes[4];
    s32 packedColor;
    s16 posY;
    s16 posX;
    s16 h;
    s16 w;
    s16 *rect;
    s32 saved;
    u8 *color;
    s32 str;

    fn_8015FC7C(x, y, width, height, alpha, flags);
    saved = fn_80009E44(&savedZ);
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0xC);
    color = fn_8018D900(0);
    rect = (s16 *)&lbl_80367CF8;
    colorBytes[0] = color[0];
    w = (s16)(rect[2] - rect[0]);
    colorBytes[1] = color[1];
    colorBytes[2] = color[2];
    colorBytes[3] = color[3];
    h = (s16)(rect[3] - rect[1]);
    if (w != 0) {
        if (h != 0) {
            fn_8000A258();
            fn_8000A174(lbl_80330D18, (u16)(flags | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)(s16)(x + 0x90), (f32)(s16)(y + 0x2D),
                        (f32)lbl_80367CF8.f0, (f32)rect[1], (f32)w, (f32)h);
            packedColor = *(s32 *)colorBytes;
            fn_80007668(&packedColor);
            fn_80007884();
        }
    }
    fn_8000A258();
    fn_8000A174(NULL, 0x13);
    fn_8000A248();
    posX = (s16)x;
    posY = (s16)y;
    str = fn_8000E0E4(lbl_802774F0 + 0x1E8);
    fn_8001003C((s16)(posX + 0xA), (s16)(posY + 0xE), 6, 1, 0, lbl_8036A874, lbl_8036A880, (const char *)str);
    str = fn_8000E0E4(lbl_802774F0 + 0x1EF);
    fn_8001003C((s16)(posX + 0x8C), (s16)(posY + 0x2F), 6, 1, 0, lbl_8036A874, lbl_8036A880, (const char *)str);
    fn_8007CF98(gaugeMax, (f32)(posX + 8), (f32)(posY + 0x2E), gaugeVal);
    fn_80009E64(saved, savedZ);
}

void fn_80154A74(s16 x, s32 y, s16 boxW, s32 a, s32 b, s32 flags) {
    void fn_8015C674(void);
    s32 fn_80009E44(f32 *);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32,f32,f32,f32,f32,f32);
    void fn_80007884(void);
    void fn_80009E64(s32,f32);
    extern s32 lbl_803680C8;
    extern u8 lbl_80330D18[64];
    extern struct { s16 f0,f2,f4,f6; } lbl_80367F10;
    f32 savedZ;
    s16 *uv;
    s16 drawY;
    s16 h;
    s16 w;
    s32 saved;
    s16 drawX;
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_8015C674__pt(x, y, boxW, a, b, flags);
#else
    fn_8015C674();
#endif

    saved = fn_80009E44(&savedZ);
    fn_8006ECCC(lbl_803680C8,lbl_80330D18,0x80);
    uv = (s16 *)&lbl_80367F10;
    drawY = y + 0x30;
    drawX = (x + (boxW - (s16)(uv[2]-lbl_80367F10.f0))) >> 1;
    w = uv[2]-lbl_80367F10.f0;
    h = uv[3]-uv[1];
    if(w) { if(h) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18,(u16)(flags|1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(drawX,drawY,lbl_80367F10.f0,uv[1],w,h);
        fn_80007884();
    }}
    fn_80009E64(saved,savedZ);
}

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
