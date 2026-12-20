// Segment 0x80154c04-0x8015ba88 of fepor unit text_8014E3A0 (tools/carve.py).
/* Functions from 0x8014E3A0 to 0x801620BC, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void fn_8015D240__pt(s16, s16, s32, s32, u8, s32) __asm__(FE9_SYM_PFX "fn_8015D240");
#endif
extern u32 *lbl_80367140;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { s32 c0, c1, c2, c3; } Color4;
typedef struct { s32 c3, c2, c1, c0; } Color4rev;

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
#pragma use_lmw_stmw on
void fn_8014E864(void *arg0);

volatile unsigned long long fn_8014EFB8(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);


void fn_801502EC(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_801505A8(void *arg0,void *arg1);


s32 fn_801506AC(void *arg0);
#pragma use_lmw_stmw on
void fn_80150F38(void *arg0);

void fn_80150FEC(void *arg0);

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


s32 fn_8015160C(void *arg0);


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
#pragma cplusplus off
void fn_80152010(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s32 arg4);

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


void fn_80152DE0(s16 x, s16 y, u8 row, u8 col, u16 texFlags);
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
#pragma use_lmw_stmw on
void fn_8015385C(s8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, u16 arg7);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

void fn_80154004(s16 arg0, s16 arg1, s32 arg2);
#pragma use_lmw_stmw on
void fn_80154138(s16 arg0, s16 arg1, s32 arg2);
#pragma use_lmw_stmw reset
void fn_80154370(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma global_optimizer reset
void fn_801546B0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw on
/* Draw Job/Personal panel: window frame, icon, MD_JOB/MD_PSN labels, and exp gauge. */
void fn_801547E4(s16 x, s16 y, s32 width, s32 height, s32 gaugeMax, s32 alpha, s32 flags, f32 gaugeVal);


void fn_80154A74(s16 x, s32 y, s16 boxW, s32 a, s32 b, s32 flags);
#pragma use_lmw_stmw reset

void fn_80154BE4(s16, s16, s32, s32, u8, s32);
#pragma use_lmw_stmw on
/* Draw panel decor sprites 0x81 and 0x80, centered in the given box. */
void fn_80154C04(s16 x, s16 y, s16 boxW, s16 boxH, s32 unused, s32 flags) {
    void fn_8015D240(void);
    s32 fn_80009E44(f32 *);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80009E64(s32, f32);
    extern s32 lbl_803680C8;
    extern u8 lbl_80330D18[64];
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367F18;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367F10;
    extern f64 lbl_8036A868;
    extern f32 lbl_8036A878;
    extern f32 lbl_8036A884;
    f32 savedZ;
    s16 *uv;
    s16 w;
    s32 bw;
    s16 h;
    s32 bx;
    s32 saved;
    s16 drawX;
    s16 drawY;

#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_8015D240__pt(x, y, boxW, boxH, unused, flags);
#else
    fn_8015D240();
#endif

    saved = fn_80009E44(&savedZ);
    fn_8000A258();
    fn_80009C0C(lbl_8036A878);
    fn_8000A248();
    uv = (s16 *)&lbl_80367F18;
    bw = boxW;
    bx = x;
    drawX = (s16)(bx + ((bw >> 2) - ((s16)(uv[2] - lbl_80367F18.f0) >> 1)));
    drawY = (s16)((f32)y + (lbl_8036A884 * (f32)boxH - (f32)((s16)(uv[3] - uv[1]) >> 1)));
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x81);
    h = (s16)(uv[3] - uv[1]);
    w = (s16)(uv[2] - lbl_80367F18.f0);
    if (w) {
        if (h) {
            fn_8000A258();
            fn_8000A174(lbl_80330D18, (u16)(flags | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)drawX, (f32)drawY, (f32)lbl_80367F18.f0, (f32)uv[1], (f32)w, (f32)h);
            fn_80007884();
        }
    }
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x80);
    uv = (s16 *)&lbl_80367F10;
    drawX = (s16)((bx + (bw - (s16)(uv[2] - lbl_80367F10.f0))) >> 1);
    w = (s16)(uv[2] - lbl_80367F10.f0);
    h = (s16)(uv[3] - uv[1]);
    if (w) {
        if (h) {
            fn_8000A258();
            fn_8000A174(lbl_80330D18, (u16)(flags | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)drawX, (f32)(s16)(y + 0x28), (f32)lbl_80367F10.f0, (f32)uv[1], (f32)w, (f32)h);
            fn_80007884();
        }
    }
    fn_80009E64(saved, savedZ);
}

#pragma optimization_level 3
void fn_80154F1C(s32 x, s32 y, s32 align, s32 value, s32 flags) {
    char * fn_80238ABC(s32, char*, u32);
    u32 strlen(char *);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern u8 lbl_80330D18[64];
    extern struct { s16 x, y, right, bottom; } lbl_80367F98;
    extern s32 lbl_80367F9C;
    s16 h;
    char buf[16];
    s16 rect[4];
    s16 *base;
    char *p;
    s16 w;
    s32 len;
    s16 totalW;
    s32 dig;

    fn_80238ABC(value, buf, 0xA);
    len = strlen(buf);
    base = (s16 *)&lbl_80367F98;
    totalW = (s16)(len * (s16)(base[2] - lbl_80367F98.x));
    switch (align) {
    case 0:
        break;
    case 1:
        x = (s16)(x - (totalW >> 1));
        break;
    case 2:
        x = x - totalW;
        break;
    }
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x21);
    p = buf;
    flags |= 1;
    while ((s8)*p != 0) {
        *(s32 *)&rect[0] = *(s32 *)&lbl_80367F98;
        *(s32 *)&rect[2] = lbl_80367F9C;
        dig = ((s8)*p) - 0x30;
        w = (s16)(rect[2] - rect[0] + 1);
        h = (s16)(rect[3] - rect[1]);
        w = (s16)(dig * w);
        rect[0] = (s16)(rect[0] + w);
        rect[2] = (s16)(rect[2] + w);
        w = (s16)(rect[2] - rect[0]);
        if (w != 0 && h != 0) {
            fn_8000A258();
            fn_8000A174(lbl_80330D18, (u16)flags);
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)(s16)x, (f32)(s16)y, (f32)rect[0], (f32)rect[1], (f32)w, (f32)h);
            fn_80007884();
        }
        p++;
        x += (s16)(base[2] - lbl_80367F98.x);
    }
}
#pragma optimization_level reset

void fn_8015512C(s16 arg0,s16 arg1,u8 arg2,s32 arg3) {
void fn_8006ECCC(s32,void *,s32);
void fn_8000A258(void); void fn_8000A174(void *,u16);
void fn_8000A248(void); void fn_80007898(s32);
void fn_8000770C(f32,f32,f32,f32,f32,f32);
void fn_800076EC(void); void fn_800076CC(void);
void fn_80007588(void); void fn_80007538(void); void fn_80007884(void);
extern s32 lbl_803680C8;
extern u8 lbl_80330D18[64];
extern struct {s16 x,y,right,bottom;} lbl_80367FA0;
s16 x=arg0,y=arg1;
u8 flip=arg2;
s32 flags=arg3;
s16 h,w;
s16 *rect;
s32 uv;
fn_8006ECCC(lbl_803680C8,lbl_80330D18,0x22);
rect=(s16 *)&lbl_80367FA0;
h=(s16)(rect[3]-rect[1]);
w=(s16)(rect[2]-lbl_80367FA0.x);
if(w!=0 && h!=0) {
fn_8000A258(); fn_8000A174(lbl_80330D18,(u16)(flags|1)); fn_8000A248(); fn_80007898(1);
fn_8000770C((f32)x,(f32)y,(f32)lbl_80367FA0.x,(f32)rect[1],(f32)w,(f32)h);
uv=2;if(flip)uv=0;if(uv&1)fn_800076EC();
uv=2;if(flip)uv=0;if(uv&2)fn_800076CC();
uv=2;if(flip)uv=0;if(uv&0x100)fn_80007588();
uv=2;if(flip)uv=0;if(uv&0x200)fn_80007538();
fn_80007884();
}
}

void fn_801552D4(s16 arg0,s16 arg1,u8 arg2,s32 arg3) {
void fn_8006ECCC(s32,void *,s32);
void fn_8000A258(void); void fn_8000A174(void *,u16);
void fn_8000A248(void); void fn_80007898(s32);
void fn_8000770C(f32,f32,f32,f32,f32,f32);
void fn_800076EC(void); void fn_800076CC(void);
void fn_80007588(void); void fn_80007538(void); void fn_80007884(void);
extern s32 lbl_803680C8;
extern u8 lbl_80330D18[64];
extern struct {s16 x,y,right,bottom;} lbl_80367FA0;
s16 x=arg0,y=arg1;
u8 flip=arg2;
s32 flags=arg3;
s16 h,w;
s16 *rect;
s32 uv;
fn_8006ECCC(lbl_803680C8,lbl_80330D18,0x22);
rect=(s16 *)&lbl_80367FA0;
h=(s16)(rect[3]-rect[1]);
w=(s16)(rect[2]-lbl_80367FA0.x);
if(w!=0 && h!=0) {
fn_8000A258(); fn_8000A174(lbl_80330D18,(u16)(flags|1)); fn_8000A248(); fn_80007898(1);
fn_8000770C((f32)x,(f32)y,(f32)lbl_80367FA0.x,(f32)rect[1],(f32)w,(f32)h);
uv=2;if(flip)uv=0;if(uv&1)fn_800076EC();
uv=2;if(flip)uv=0;if(uv&2)fn_800076CC();
uv=2;if(flip)uv=0;if(uv&0x100)fn_80007588();
uv=2;if(flip)uv=0;if(uv&0x200)fn_80007538();
fn_80007884();
}
}

typedef struct UiRect_69C4 { s16 f0, f2, f4, f6; } UiRect_69C4;
typedef struct UiColor_69C4 { u8 r, g, b, a; } UiColor_69C4;

static inline void DrawTile_69C4(s16 w, s16 h, s16 x, s16 y, UiRect_69C4 *r, s32 flags) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

static inline void DrawTinted_69C4(s16 w, s16 h, s16 x, s16 y, UiRect_69C4 *r, s32 flags, UiColor_69C4 *c) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007358(f32, f32);
    void fn_80007668(u8 *src);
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
        { UiColor_69C4 tmp = *c; fn_80007668((u8 *)&tmp); }
        fn_80007884();
    }
}

static inline void DrawFill_69C4(s16 x, s16 y, s16 w, s16 h, s32 flags, UiColor_69C4 *c) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007668(u8 *src);
    void fn_80007884(void);
    fn_8000A258();
    fn_8000A174(NULL, (u16)(flags | 2));
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
    { UiColor_69C4 tmp = *c; fn_80007668((u8 *)&tmp); }
    fn_80007884();
}


/* Round 32 B30: edge-relative corner/edge tiles of fn_801569C4 compute their position/size as inline locals
   (same lever as DrawCornerR_8015BAA8); 185 -> 144 words, rest is whole-function register colouring. */
#define TILE_DECLS_69C4 \
    void fn_8000A258(void); \
    void fn_8000A174(void *, u16); \
    void fn_8000A248(void); \
    void fn_80007898(s32); \
    void fn_8000770C(f32, f32, f32, f32, f32, f32); \
    void fn_80007884(void); \
    extern u8 lbl_80330D18[64];
#define TILE_BODY_69C4 \
    if (w != 0 && h != 0) { \
        fn_8000A258(); \
        fn_8000A174(lbl_80330D18, (u16)(flags | 1)); \
        fn_8000A248(); \
        fn_80007898(1); \
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h); \
        fn_80007884(); \
    }
static inline void TileCorner_69C4(s16 x, s16 y, UiRect_69C4 *r, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_69C4
}
static inline void TileCornerR_69C4(s16 xr, s16 y, UiRect_69C4 *r, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 x;
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_69C4
}
static inline void TileCornerB_69C4(s16 x, s16 yb, UiRect_69C4 *r, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_69C4
}
static inline void TileH_69C4(s32 w0, s16 xb, s16 y, UiRect_69C4 *r, UiRect_69C4 *rx, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    TILE_BODY_69C4
}
static inline void TileY_69C4(s32 w0, s16 xb, s16 yb, UiRect_69C4 *r, UiRect_69C4 *rx, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    y = (s16)(yb - h);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    TILE_BODY_69C4
}
static inline void TileV_69C4(s32 h0, s16 x, s16 yb, UiRect_69C4 *r, UiRect_69C4 *ry, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    TILE_BODY_69C4
}
static inline void TileVR_69C4(s32 h0, s16 xr, s16 yb, UiRect_69C4 *r, UiRect_69C4 *ry, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0) - 1);
    TILE_BODY_69C4
}
#define DRAW_TILE_69C4(w_e, h_e, x_e, y_e, r_e, fl) do { \
    s16 _w = (s16)(w_e); \
    s16 _h = (s16)(h_e); \
    DrawTile_69C4(_w, _h, (s16)(x_e), (s16)(y_e), (r_e), (fl)); \
} while (0)

#define DRAW_TINTED_69C4(w_e, h_e, x_e, y_e, r_e, fl, c_e) do { \
    s16 _w = (s16)(w_e); \
    s16 _h = (s16)(h_e); \
    DrawTinted_69C4(_w, _h, (s16)(x_e), (s16)(y_e), (r_e), (fl), (c_e)); \
} while (0)

/* Round 33 C15: Add_69C4 / s32 t20,t21,xl / reassigned dw,dh as in fn_80157930 (Add_7930 comment). */
static inline s16 Add_69C4(s16 a, s32 w) { return (s16)(a + w); }
static inline void TileCornerRB_69C4b(s16 xr, s16 yb, UiRect_69C4 *r, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 x;
    s16 y;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_69C4
}
static inline void TileCornerRB_69C4(s16 xr, s16 yb, UiRect_69C4 *r, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 x;
    s16 y;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_69C4
}
static inline s16 Add_7930(s16 a, s32 w) { return (s16)(a + w); }
#pragma use_lmw_stmw on
/* Round 39: clean rewrite with the window-frame tile inlines of fn_801569C4/fn_80157930 (same frame, other
   tiles; the left/right edge tiles start at x / x2 - w here). */
static inline void TileVR2_547C(s32 h0, s16 xr, s16 yb, UiRect_69C4 *r, UiRect_69C4 *ry, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    TILE_BODY_69C4
}

static inline void TileCornerRB_547C(s16 xr, s16 yb, UiRect_69C4 *r, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_69C4
}

static inline void DrawFillTex_547C(s16 w, s16 h, s16 x, s16 y, UiRect_69C4 *r, s32 flags, UiColor_69C4 *c) {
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
        { UiColor_69C4 tmp = *c; fn_80007668((u8 *)&tmp); }
        fn_80007884();
    }
}

void fn_8015547C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect_69C4 lbl_80367CA8;
    extern UiRect_69C4 lbl_80367CB0;
    extern UiRect_69C4 lbl_80367CB8;
    extern UiRect_69C4 lbl_80367CC0;
    extern UiRect_69C4 lbl_80367CC8;
    extern UiRect_69C4 lbl_80367CD0;
    extern UiRect_69C4 lbl_80367CD8;
    extern UiRect_69C4 lbl_80367CE0;
    extern UiRect_69C4 lbl_80368040;
    s32 saved;
    f32 sp14;
    UiColor_69C4 c1;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 t20;
    s32 t21;
    s32 yt;
    s32 dw;
    s32 dh;

    x = arg0;
    y = arg1;
    x2 = Add_7930(x, arg2);
    y2 = Add_7930(y, arg3);

    dh = (s16)(y2 - (s16)(lbl_80367CD8.f6 - lbl_80367CD8.f2));
    dw = (s16)(x2 - (s16)(lbl_80367CD8.f4 - lbl_80367CD8.f0));
    t21 = (s16)(y + (s16)(lbl_80367CB0.f6 - lbl_80367CB0.f2));
    t20 = (s16)(x + (s16)(lbl_80367CB0.f4 - lbl_80367CB0.f0));

    saved = fn_80009E44(&sp14);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x36);
    TileCorner_69C4(x, y, &lbl_80367CB0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x3C);
    TileCornerR_69C4(x2, arg1, &lbl_80367CE0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x35);
    TileCornerB_69C4(arg0, y2, &lbl_80367CA8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x3B);
    TileCornerRB_547C(x2, y2, &lbl_80367CD8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x39);
    dw = dw - t20;
    TileH_69C4(dw, x, arg1, &lbl_80367CC8, &lbl_80367CB0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x3A);
    TileY_69C4(dw, x, y2, &lbl_80367CD0, &lbl_80367CA8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x37);
    dh = dh - t21;
    TileV_69C4(dh, arg0, y, &lbl_80367CB8, &lbl_80367CB0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x38);
    TileVR2_547C(dh, x2, y, &lbl_80367CC0, &lbl_80367CE0, arg5);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    yt = (s16)(arg1 + 2);
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x74);
    {
        s16 _h;
        s16 _w;
        c1.r = 0xFF;
        c1.g = 0xFF;
        c1.b = 0xFF;
        c1.a = arg4;
        _h = (s16)((s16)(y2 - 2) - yt);
        _w = (s16)(x2 - x);
        DrawFillTex_547C(_w, _h, arg0, yt, &lbl_80368040, arg5, &c1);
    }

    fn_80009E64(saved, sp14);
}

#pragma use_lmw_stmw on
/* Round 39: same code as fn_8015547C. */
void fn_80155F20(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect_69C4 lbl_80367CA8;
    extern UiRect_69C4 lbl_80367CB0;
    extern UiRect_69C4 lbl_80367CB8;
    extern UiRect_69C4 lbl_80367CC0;
    extern UiRect_69C4 lbl_80367CC8;
    extern UiRect_69C4 lbl_80367CD0;
    extern UiRect_69C4 lbl_80367CD8;
    extern UiRect_69C4 lbl_80367CE0;
    extern UiRect_69C4 lbl_80368040;
    s32 saved;
    f32 sp14;
    UiColor_69C4 c1;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 t20;
    s32 t21;
    s32 yt;
    s32 dw;
    s32 dh;

    x = arg0;
    y = arg1;
    x2 = Add_7930(x, arg2);
    y2 = Add_7930(y, arg3);

    dh = (s16)(y2 - (s16)(lbl_80367CD8.f6 - lbl_80367CD8.f2));
    dw = (s16)(x2 - (s16)(lbl_80367CD8.f4 - lbl_80367CD8.f0));
    t21 = (s16)(y + (s16)(lbl_80367CB0.f6 - lbl_80367CB0.f2));
    t20 = (s16)(x + (s16)(lbl_80367CB0.f4 - lbl_80367CB0.f0));

    saved = fn_80009E44(&sp14);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x36);
    TileCorner_69C4(x, y, &lbl_80367CB0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x3C);
    TileCornerR_69C4(x2, arg1, &lbl_80367CE0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x35);
    TileCornerB_69C4(arg0, y2, &lbl_80367CA8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x3B);
    TileCornerRB_547C(x2, y2, &lbl_80367CD8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x39);
    dw = dw - t20;
    TileH_69C4(dw, x, arg1, &lbl_80367CC8, &lbl_80367CB0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x3A);
    TileY_69C4(dw, x, y2, &lbl_80367CD0, &lbl_80367CA8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x37);
    dh = dh - t21;
    TileV_69C4(dh, arg0, y, &lbl_80367CB8, &lbl_80367CB0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x38);
    TileVR2_547C(dh, x2, y, &lbl_80367CC0, &lbl_80367CE0, arg5);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    yt = (s16)(arg1 + 2);
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x74);
    {
        s16 _h;
        s16 _w;
        c1.r = 0xFF;
        c1.g = 0xFF;
        c1.b = 0xFF;
        c1.a = arg4;
        _h = (s16)((s16)(y2 - 2) - yt);
        _w = (s16)(x2 - x);
        DrawFillTex_547C(_w, _h, arg0, yt, &lbl_80368040, arg5, &c1);
    }

    fn_80009E64(saved, sp14);
}
void fn_801569C4(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8000A258(void);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A248(void);
    void fn_8000A174(void *, u16);
    void fn_80007668(u8 *src);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007898(s32);
    void fn_80007884(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect_69C4 lbl_80367C68;
    extern UiRect_69C4 lbl_80367C80;
    extern UiRect_69C4 lbl_80367C70;
    extern UiRect_69C4 lbl_80367C78;
    extern UiRect_69C4 lbl_80367C88;
    extern UiRect_69C4 lbl_80367C98;
    extern UiRect_69C4 lbl_80367C90;
    extern UiRect_69C4 lbl_80367FE0;
    extern UiRect_69C4 lbl_80367CA0;
    extern UiRect_69C4 lbl_80367FE8;
    f32 sp8;
    s32 saved;
    s16 x;
    UiColor_69C4 c1;
    s32 t21;
    UiColor_69C4 c2;
    s16 y;
    UiColor_69C4 c3;
    s16 x2;
    s32 t20;
    s32 xr;
    s32 dh;
    s32 xl;
    s32 dw;
    s32 h;
    s16 y2;

    x = arg0;
    x2 = Add_69C4(x, arg2);
    y = arg1;
    y2 = Add_69C4(y, arg3);

    dh = (s16)(y2 - (s16)(lbl_80367C98.f6 - lbl_80367C98.f2));
    dw = (s16)(x2 - (s16)(lbl_80367C98.f4 - lbl_80367C98.f0));
    t21 = (s16)((s16)(lbl_80367C70.f6 - lbl_80367C70.f2) + y);
    t20 = (s16)((s16)(lbl_80367C70.f4 - lbl_80367C70.f0) + x);

    saved = fn_80009E44(&sp8);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x2A);
    TileCorner_69C4(x, y, &lbl_80367C70, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x30);
    TileCornerR_69C4(x2, arg1, &lbl_80367CA0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x29);
    TileCornerB_69C4(arg0, y2, &lbl_80367C68, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x2F);
    TileCornerRB_69C4b(x2, y2, &lbl_80367C98, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x2D);
    dw = dw - t20;
    TileH_69C4(dw, x, arg1, &lbl_80367C88, &lbl_80367C70, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x2E);
    TileY_69C4(dw, x, y2, &lbl_80367C90, &lbl_80367C68, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x2B);
    dh = dh - t21;
    TileV_69C4(dh, (s16)(x + 1), y, &lbl_80367C78, &lbl_80367C70, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x2C);
    TileVR_69C4(dh, x2, y, &lbl_80367C80, &lbl_80367CA0, arg5);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    xr = (s16)(x2 - 1);
    xl = (s16)(x + 1);
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x45);
    h = y2 - y;
    c1.r = 0xFF;
    c1.g = 0xFF;
    c1.b = 0xFF;
    c1.a = arg4;
    DRAW_TINTED_69C4(lbl_80367FE0.f4 - lbl_80367FE0.f0, h, xl, arg1, &lbl_80367FE0, arg5, &c1);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x46);
    c2.r = 0xFF;
    c2.g = 0xFF;
    c2.b = 0xFF;
    c2.a = arg4;
    DRAW_TINTED_69C4(lbl_80367FE8.f4 - lbl_80367FE8.f0, h, (s16)(xr - (s16)(lbl_80367FE8.f4 - lbl_80367FE8.f0)), arg1, &lbl_80367FE8, arg5, &c2);

    {
        s16 wl;
        wl = (s16)(lbl_80367FE0.f4 - lbl_80367FE0.f0);
        if ((s16)(xr - xl) > wl * 2) {
            xr = (s16)(xr - (s16)(lbl_80367FE8.f4 - lbl_80367FE8.f0));
            xl = (s16)(xl + wl);
            c3.r = 0x38;
            c3.g = 0x1F;
            c3.b = 0x16;
            c3.a = arg4;
            DrawFill_69C4(xl, arg1, (s16)(xr - xl), h, arg5, &c3);
        }
    }

    fn_80009E64(saved, sp8);
}

void fn_80157700(s16 x, s16 y, s32 a2, s32 flags) {
    void fn_80006B18(s32, s32, s32, s32, u8);
    void fn_80007668(s32 *);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_8000E0E4(void *);
    void fn_8001019C(s16, s16, s32, s32, ...);
    s32 fn_800102BC(s32, f32);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8008BC94(s32, s32, s32);
    s32 *fn_8018D900(s32);
    extern s32 lbl_803680C8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80368008;
    extern f32 lbl_8036A874;
    extern f32 lbl_8036A878;
    extern u8 lbl_80330D18[64];
    extern u8 lbl_802774F0[];
    int new_var2;
    f32 spC;
    long new_var3;
    s32 sp8;
    s32 str;
    s16 h;
    s16 w;
    s16 *rect;
    s32 saved;
    int new_var;
    long new_var4;

    saved = fn_80009E44(&spC);
    fn_8006ECCC(lbl_803680C8, (void *)lbl_80330D18, 0x49);
    rect = (s16 *)&lbl_80368008;
    h = (s16)(rect[3] - rect[1]);
    w = (s16)(rect[2] - lbl_80368008.f0);
    if (w != 0) {
        new_var2 = h != 0;
        if (new_var2) {
            fn_8000A258();
            fn_8000A174((void *)lbl_80330D18, (u16)(flags | 1));
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C((f32)x, (f32)y, (f32)lbl_80368008.f0, (f32)rect[1], (f32)w, (f32)h);
            fn_80007884();
        }
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036A878);
    fn_8000A248();
    flags = x;
    y = y;
    fn_8008BC94(0x18 + flags, y - 3, 0);
    fn_8000A258();
    fn_80009C0C(lbl_8036A878);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(NULL, 0x13);
    fn_8000A248();
    new_var = rect[3] - rect[1];
    new_var4 = (s16)new_var;
    x = new_var4;
    x = (s16)((x - fn_800102BC(-1, lbl_8036A874)) >> 1);
    str = fn_8000E0E4(lbl_802774F0 + 0x1f6);
    fn_8001019C((s16)(flags + 0x40), (s16)(y + x), 0xF, str);
    fn_80007898(6);
    sp8 = *fn_8018D900(2);
    fn_80007668(&sp8);
    fn_80006B18(0xC0 + flags, new_var3 = (y + x), 0, 0, (u8)a2);
    fn_80007884();
    fn_80009E64(saved, spC);
}

#pragma use_lmw_stmw on
static inline void TileYF_7930(s32 w0, s16 xb, s16 yb, UiRect_69C4 *r, UiRect_69C4 *rx, s32 flags) {
    TILE_DECLS_69C4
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
/* Round 33 C13: x2/y2 come from an inline returning the sum, t20/t21/xl are s32 and the fill tile computes its
   width inside the inline -- these fix the whole-function register colouring.
   Same recipe in fn_801583D0/fn_80158DD8/fn_8015A2D8 (and fn_8015FC7C); where the edge length feeds two tiles
   with a call in between, it is passed as the expression (t19 - t20) rather than via a reassigned local. */
static inline void DrawTV_7930(s32 h0, s16 x, s16 y, UiRect_69C4 *r, s32 flags, UiColor_69C4 *c) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007358(f32, f32);
    void fn_80007668(u8 *src);
    void fn_80007884(void);
    extern u8 lbl_80330D18[64];
    s16 w;
    s16 h;
    h = (s16)h0;
    w = (s16)(r->f4 - r->f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174(lbl_80330D18, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(9);
        fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
        fn_800077B0((f32)r->f0, (f32)r->f2, (f32)(s16)(r->f4 - r->f0), (f32)(s16)(r->f6 - r->f2));
        fn_80007358(0.0f, 0.0f);
        { UiColor_69C4 tmp = *c; fn_80007668((u8 *)&tmp); }
        fn_80007884();
    }
}
void fn_80157930(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect_69C4 lbl_80367C58;
    extern UiRect_69C4 lbl_80367C38;
    extern UiRect_69C4 lbl_80367C60;
    extern UiRect_69C4 lbl_80367C30;
    extern UiRect_69C4 lbl_80367C50;
    extern UiRect_69C4 lbl_80367C40;
    extern UiRect_69C4 lbl_80367C48;
    extern UiRect_69C4 lbl_80368050;
    s32 saved;
    f32 sp14;
    UiColor_69C4 c1;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 t20;
    s32 t21;
    s32 xl;
    s32 dw;
    s32 dh;
    s32 h;

    x = arg0;
    y = arg1;
    x2 = Add_7930(x, arg2);
    y2 = Add_7930(y, arg3);

    dh = (s16)(y2 - (s16)(lbl_80367C58.f6 - lbl_80367C58.f2));
    dw = (s16)(x2 - (s16)(lbl_80367C58.f4 - lbl_80367C58.f0));
    t21 = (s16)(y + (s16)(lbl_80367C38.f6 - lbl_80367C38.f2));
    t20 = (s16)(x + (s16)(lbl_80367C38.f4 - lbl_80367C38.f0));

    saved = fn_80009E44(&sp14);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 4);
    TileCorner_69C4(x, y, &lbl_80367C38, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 9);
    TileCornerR_69C4(x2, arg1, &lbl_80367C60, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 3);
    TileCornerB_69C4(arg0, y2, &lbl_80367C30, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 8);
    TileCornerRB_69C4(x2, y2, &lbl_80367C58, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 7);
    dw = dw - t20;
    TileH_69C4(dw, x, arg1, &lbl_80367C50, &lbl_80367C38, arg5);
    TileYF_7930(dw, x, y2, &lbl_80367C50, &lbl_80367C30, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 5);
    dh = dh - t21;
    TileV_69C4(dh, (s16)(x + 1), y, &lbl_80367C40, &lbl_80367C38, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 6);
    TileVR_69C4(dh, x2, y, &lbl_80367C48, &lbl_80367C60, arg5);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    xl = (s16)(x + 1);
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x66);
    h = y2 - y;
    c1.r = 0xFF;
    c1.g = 0xFF;
    c1.b = 0xFF;
    c1.a = arg4;
    DrawTV_7930(h, xl, arg1, &lbl_80368050, arg5, &c1);

    fn_80009E64(saved, sp14);
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_801583D0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect_69C4 lbl_80367DE8;
    extern UiRect_69C4 lbl_80367DC0;
    extern UiRect_69C4 lbl_80367DF0;
    extern UiRect_69C4 lbl_80367DB8;
    extern UiRect_69C4 lbl_80367DD8;
    extern UiRect_69C4 lbl_80367DE0;
    extern UiRect_69C4 lbl_80367DC8;
    extern UiRect_69C4 lbl_80367DD0;
    s32 saved;
    f32 sp14;
    UiColor_69C4 c1;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 t20;
    s32 t21;
    s32 xl;
    s32 t19;
    s32 dh;

    x = arg0;
    y = arg1;
    x2 = Add_7930(x, arg2);
    y2 = Add_7930(y, arg3);

    dh = (s16)(y2 - (s16)(lbl_80367DE8.f6 - lbl_80367DE8.f2));
    t19 = (s16)(x2 - (s16)(lbl_80367DE8.f4 - lbl_80367DE8.f0));
    t21 = (s16)(y + (s16)(lbl_80367DC0.f6 - lbl_80367DC0.f2));
    t20 = (s16)(x + (s16)(lbl_80367DC0.f4 - lbl_80367DC0.f0));

    saved = fn_80009E44(&sp14);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x57);
    TileCorner_69C4(x, y, &lbl_80367DC0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x5D);
    TileCornerR_69C4(x2, arg1, &lbl_80367DF0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x56);
    TileCornerB_69C4(arg0, y2, &lbl_80367DB8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x5C);
    TileCornerRB_69C4(x2, y2, &lbl_80367DE8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x5A);
    TileH_69C4(t19 - t20, x, arg1, &lbl_80367DD8, &lbl_80367DC0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x5B);
    TileY_69C4(t19 - t20, x, y2, &lbl_80367DE0, &lbl_80367DB8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x58);
    dh = dh - t21;
    TileV_69C4(dh, (s16)(x + 1), y, &lbl_80367DC8, &lbl_80367DC0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x59);
    TileVR_69C4(dh, x2, y, &lbl_80367DD0, &lbl_80367DF0, arg5);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    xl = (s16)(x + 1);
    c1.r = 0x24;
    c1.g = 0x16;
    c1.b = 3;
    c1.a = arg4;
    DrawFill_69C4(xl, arg1, (s16)((s16)(x2 - 1) - xl), (s16)(y2 - y), arg5, &c1);

    fn_80009E64(saved, sp14);
}

#pragma use_lmw_stmw on
static inline void TileYo_8DD8(s32 w0, s16 xb, s16 yb, UiRect_69C4 *r, UiRect_69C4 *rx, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    y = (s16)(yb - h - 4);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    TILE_BODY_69C4
}
static inline void TileVRF_8DD8(s32 h0, s16 xr, s16 yb, UiRect_69C4 *r, UiRect_69C4 *ry, s32 flags) {
    TILE_DECLS_69C4
    void fn_800076EC(void);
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
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h);
        fn_800076EC();
        fn_80007884();
    }
}
static inline void TileCornerRB_8DD8(s16 xr, s16 yb, UiRect_69C4 *r, s32 flags) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_69C4
}
void fn_80158DD8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect_69C4 lbl_80367E28;
    extern UiRect_69C4 lbl_80367E00;
    extern UiRect_69C4 lbl_80367E30;
    extern UiRect_69C4 lbl_80367DF8;
    extern UiRect_69C4 lbl_80367E18;
    extern UiRect_69C4 lbl_80367E20;
    extern UiRect_69C4 lbl_80367E08;
    extern UiRect_69C4 lbl_80367E10;
    extern UiRect_69C4 lbl_80368028;
    s32 saved;
    f32 sp14;
    UiColor_69C4 c1;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 t20;
    s32 t21;
    s32 yt;
    s32 dw;
    s32 dh;
    s32 h;

    x = arg0;
    y = arg1;
    x2 = Add_7930(x, arg2);
    y2 = Add_7930(y, arg3);

    dh = (s16)(y2 - (s16)(lbl_80367E28.f6 - lbl_80367E28.f2));
    dw = (s16)(x2 - (s16)(lbl_80367E28.f4 - lbl_80367E28.f0));
    t21 = (s16)(y + (s16)(lbl_80367E00.f6 - lbl_80367E00.f2));
    t20 = (s16)(x + (s16)(lbl_80367E00.f4 - lbl_80367E00.f0));

    saved = fn_80009E44(&sp14);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x5F);
    TileCorner_69C4(x, y, &lbl_80367E00, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x65);
    TileCornerR_69C4(x2, arg1, &lbl_80367E30, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x5E);
    TileCornerB_69C4(arg0, y2, &lbl_80367DF8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x64);
    TileCornerRB_8DD8(x2, y2, &lbl_80367E28, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x62);
    dw = dw - t20;
    TileH_69C4(dw, x, (s16)(arg1 + 4), &lbl_80367E18, &lbl_80367E00, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x63);
    TileYo_8DD8(dw, x, y2, &lbl_80367E20, &lbl_80367DF8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x60);
    dh = dh - t21;
    TileV_69C4(dh, arg0, y, &lbl_80367E08, &lbl_80367E00, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x61);
    TileVRF_8DD8(dh, x2, y, &lbl_80367E10, &lbl_80367E30, arg5);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    yt = (s16)(arg1 + 4);
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x66);
    h = (s16)(y2 - 4) - yt;
    c1.r = 0xFF;
    c1.g = 0xFF;
    c1.b = 0xFF;
    c1.a = arg4;
    DrawTV_7930(h, arg0, yt, &lbl_80368028, arg5, &c1);

    fn_80009E64(saved, sp14);
}
/* Round 33 C15: fn_80159898 is the fn_80158DD8 frame drawn from the texture at lbl_80330CE8+0x30, plus an
   alpha-faded gradient (colours at +0x10/+0x20). The original addresses all three through one base register
   with the colour pointers kept unfolded (pooled statics of its own unit, apparently), which accounts for the
   0xC size gap; the rest follows the Add_7930 recipe. */
static inline s16 Add_9898(s16 a, s32 w) { return (s16)(a + w); }
#define TILE_BODY_9898 \
    if (w != 0 && h != 0) { \
        fn_8000A258(); \
        fn_8000A174(tex, (u16)(flags | 1)); \
        fn_8000A248(); \
        fn_80007898(1); \
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h); \
        fn_80007884(); \
    }
static inline void TileCorner_9898(s16 x, s16 y, UiRect_69C4 *r, s32 flags, u8 *tex) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_9898
}
static inline void TileCornerR_9898(s16 xr, s16 y, UiRect_69C4 *r, s32 flags, u8 *tex) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 x;
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_9898
}
static inline void TileCornerB_9898(s16 x, s16 yb, UiRect_69C4 *r, s32 flags, u8 *tex) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_9898
}
static inline void TileCornerRB_9898(s16 xr, s16 yb, UiRect_69C4 *r, s32 flags, u8 *tex) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    y = (s16)(yb - (s16)(r->f6 - r->f2));
    x = (s16)(xr - (s16)(r->f4 - r->f0));
    h = (s16)(r->f6 - r->f2);
    w = (s16)(r->f4 - r->f0);
    TILE_BODY_9898
}
static inline void TileH_9898(s32 w0, s16 xb, s16 y, UiRect_69C4 *r, UiRect_69C4 *rx, s32 flags, u8 *tex) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    TILE_BODY_9898
}
static inline void TileYo_9898(s32 w0, s16 xb, s16 yb, UiRect_69C4 *r, UiRect_69C4 *rx, s32 flags, u8 *tex) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    s16 x;
    w = (s16)w0;
    h = (s16)(r->f6 - r->f2);
    y = (s16)(yb - h - 4);
    x = (s16)(xb + (s16)(rx->f4 - rx->f0));
    TILE_BODY_9898
}
static inline void TileV_9898(s32 h0, s16 x, s16 yb, UiRect_69C4 *r, UiRect_69C4 *ry, s32 flags, u8 *tex) {
    TILE_DECLS_69C4
    s16 w;
    s16 h;
    s16 y;
    w = (s16)(r->f4 - r->f0);
    h = (s16)h0;
    y = (s16)(yb + (s16)(ry->f6 - ry->f2));
    TILE_BODY_9898
}
static inline void TileVRF_9898(s32 h0, s16 xr, s16 yb, UiRect_69C4 *r, UiRect_69C4 *ry, s32 flags, u8 *tex) {
    TILE_DECLS_69C4
    void fn_800076EC(void);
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
        fn_8000A174(tex, (u16)(flags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)r->f0, (f32)r->f2, (f32)w, (f32)h);
        fn_800076EC();
        fn_80007884();
    }
}
typedef struct GradCol_9898 { u32 c[4]; } GradCol_9898;
static inline void DrawGrad_9898(s16 x, s16 y, s16 w, s16 h, s32 flags, GradCol_9898 *src) {
    void fn_8000A258(void);
    void fn_8000A174(void *, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800072B0(u32 *, u32 *, u32 *, u32 *);
    void fn_80007884(void);
    u32 c0, c1, c2, c3;
    GradCol_9898 c;
    fn_8000A258();
    fn_8000A174(NULL, (u16)(flags | 2));
    fn_8000A248();
    c = *src;
    fn_80007898(3);
    fn_800077D8((f32)x, (f32)y, (f32)w, (f32)h);
    fn_800075D8();
    c3 = c.c[3];
    c2 = c.c[2];
    c1 = c.c[1];
    c0 = c.c[0];
    fn_800072B0(&c0, &c1, &c2, &c3);
    fn_80007884();
}
void fn_80159898(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330CE8[0x40];
    extern s32 lbl_803680C8;
    extern UiRect_69C4 lbl_80367E28;
    extern UiRect_69C4 lbl_80367E00;
    extern UiRect_69C4 lbl_80367E30;
    extern UiRect_69C4 lbl_80367DF8;
    extern UiRect_69C4 lbl_80367E18;
    extern UiRect_69C4 lbl_80367E20;
    extern UiRect_69C4 lbl_80367E08;
    extern UiRect_69C4 lbl_80367E10;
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
    x2 = Add_9898(x, arg2);
    y2 = Add_9898(y, arg3);
    base = lbl_80330CE8;

    y3 = (s16)(y2 - (s16)(lbl_80367E28.f6 - lbl_80367E28.f2));
    t19 = (s16)(x2 - (s16)(lbl_80367E28.f4 - lbl_80367E28.f0));
    t20 = (s16)(x + (s16)(lbl_80367E00.f4 - lbl_80367E00.f0));
    t21 = (s16)(y + (s16)(lbl_80367E00.f6 - lbl_80367E00.f2));

    saved = fn_80009E44(&sp28);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x5F);
    TileCorner_9898(x, y, &lbl_80367E00, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x65);
    TileCornerR_9898(x2, arg1, &lbl_80367E30, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x5E);
    TileCornerB_9898(arg0, y2, &lbl_80367DF8, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x64);
    TileCornerRB_9898(x2, y2, &lbl_80367E28, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x62);
    dw = t19 - t20;
    TileH_9898(dw, x, (s16)(y + 4), &lbl_80367E18, &lbl_80367E00, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x63);
    TileYo_9898(dw, x, y2, &lbl_80367E20, &lbl_80367DF8, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x60);
    dh = y3 - t21;
    TileV_9898(dh, arg0, y, &lbl_80367E08, &lbl_80367E00, arg5, base + 0x30);

    fn_8006ECCC(lbl_803680C8, base + 0x30, 0x61);
    TileVRF_9898(dh, x2, y, &lbl_80367E10, &lbl_80367E30, arg5, base + 0x30);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    yb = (s16)(y2 - 4);
    yt = (s16)(y + 4);
    {
        s32 i;
        UiColor_69C4 *p20 = (UiColor_69C4 *)(base + 0x20);
        UiColor_69C4 *p10 = (UiColor_69C4 *)(base + 0x10);
        for (i = 0; i < 4; i++) {
            p20[i].a = arg4;
            p10[i].a = arg4;
        }
    }
    DrawGrad_9898(arg0, yt, (s16)(x2 - x), (s16)(yb - yt), arg5, (GradCol_9898 *)(base + 0x20));

    fn_80009E64(saved, sp28);
}
#pragma use_lmw_stmw reset
static inline void DrawTintedUV_A2D8(s16 w, s16 h, s16 x, s16 y, UiRect_69C4 *r, s32 flags, UiColor_69C4 *c) {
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
        { UiColor_69C4 tmp = *c; fn_80007668((u8 *)&tmp); }
        fn_80007884();
    }
}
void fn_8015A2D8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect_69C4 lbl_80367DA8;
    extern UiRect_69C4 lbl_80367D80;
    extern UiRect_69C4 lbl_80367DB0;
    extern UiRect_69C4 lbl_80367D78;
    extern UiRect_69C4 lbl_80367D98;
    extern UiRect_69C4 lbl_80367DA0;
    extern UiRect_69C4 lbl_80367D88;
    extern UiRect_69C4 lbl_80367D90;
    extern UiRect_69C4 lbl_80368000;
    s32 saved;
    f32 sp14;
    UiColor_69C4 c1;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 t20;
    s32 t21;
    s32 xl;
    s32 t19;
    s32 dh;
    s32 h;

    x = arg0;
    y = arg1;
    x2 = Add_7930(x, arg2);
    y2 = Add_7930(y, arg3);

    dh = (s16)(y2 - (s16)(lbl_80367DA8.f6 - lbl_80367DA8.f2));
    t19 = (s16)(x2 - (s16)(lbl_80367DA8.f4 - lbl_80367DA8.f0));
    t21 = (s16)(y + (s16)(lbl_80367D80.f6 - lbl_80367D80.f2));
    t20 = (s16)(x + (s16)(lbl_80367D80.f4 - lbl_80367D80.f0));

    saved = fn_80009E44(&sp14);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x4E);
    TileCorner_69C4(x, y, &lbl_80367D80, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x54);
    TileCornerR_69C4(x2, arg1, &lbl_80367DB0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x4D);
    TileCornerB_69C4(arg0, y2, &lbl_80367D78, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x53);
    TileCornerRB_69C4(x2, y2, &lbl_80367DA8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x51);
    TileH_69C4(t19 - t20, x, arg1, &lbl_80367D98, &lbl_80367D80, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x52);
    TileY_69C4(t19 - t20, x, y2, &lbl_80367DA0, &lbl_80367D78, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x4F);
    dh = dh - t21;
    TileV_69C4(dh, (s16)(x + 1), y, &lbl_80367D88, &lbl_80367D80, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x50);
    TileVR_69C4(dh, x2, y, &lbl_80367D90, &lbl_80367DB0, arg5);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    xl = (s16)(x + 1);
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x74);
    h = y2 - y;
    c1.r = 0xFF;
    c1.g = 0xFF;
    c1.b = 0xFF;
    c1.a = arg4;
    {
        s16 _h = (s16)h;
        s16 _w = (s16)((s16)(x2 - 1) - xl);
        DrawTintedUV_A2D8(_w, _h, xl, arg1, &lbl_80368000, arg5, &c1);
    }

    fn_80009E64(saved, sp14);
}

#pragma use_lmw_stmw on
/* Round 39: same code as fn_8015A2D8 except the fill texture (0x55). */
void fn_8015AD7C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    s32 fn_80009E44(f32 *);
    void fn_80009E64(s32, f32);
    extern u8 lbl_80330D18[64];
    extern s32 lbl_803680C8;
    extern UiRect_69C4 lbl_80367DA8;
    extern UiRect_69C4 lbl_80367D80;
    extern UiRect_69C4 lbl_80367DB0;
    extern UiRect_69C4 lbl_80367D78;
    extern UiRect_69C4 lbl_80367D98;
    extern UiRect_69C4 lbl_80367DA0;
    extern UiRect_69C4 lbl_80367D88;
    extern UiRect_69C4 lbl_80367D90;
    extern UiRect_69C4 lbl_80368000;
    s32 saved;
    f32 sp14;
    UiColor_69C4 c1;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 t20;
    s32 t21;
    s32 xl;
    s32 t19;
    s32 dh;
    s32 h;

    x = arg0;
    y = arg1;
    x2 = Add_7930(x, arg2);
    y2 = Add_7930(y, arg3);

    dh = (s16)(y2 - (s16)(lbl_80367DA8.f6 - lbl_80367DA8.f2));
    t19 = (s16)(x2 - (s16)(lbl_80367DA8.f4 - lbl_80367DA8.f0));
    t21 = (s16)(y + (s16)(lbl_80367D80.f6 - lbl_80367D80.f2));
    t20 = (s16)(x + (s16)(lbl_80367D80.f4 - lbl_80367D80.f0));

    saved = fn_80009E44(&sp14);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x4E);
    TileCorner_69C4(x, y, &lbl_80367D80, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x54);
    TileCornerR_69C4(x2, arg1, &lbl_80367DB0, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x4D);
    TileCornerB_69C4(arg0, y2, &lbl_80367D78, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x53);
    TileCornerRB_69C4(x2, y2, &lbl_80367DA8, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x51);
    TileH_69C4(t19 - t20, x, arg1, &lbl_80367D98, &lbl_80367D80, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x52);
    TileY_69C4(t19 - t20, x, y2, &lbl_80367DA0, &lbl_80367D78, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x4F);
    dh = dh - t21;
    TileV_69C4(dh, (s16)(x + 1), y, &lbl_80367D88, &lbl_80367D80, arg5);

    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x50);
    TileVR_69C4(dh, x2, y, &lbl_80367D90, &lbl_80367DB0, arg5);

    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    xl = (s16)(x + 1);
    fn_8006ECCC(lbl_803680C8, lbl_80330D18, 0x55);
    h = y2 - y;
    c1.r = 0xFF;
    c1.g = 0xFF;
    c1.b = 0xFF;
    c1.a = arg4;
    {
        s16 _h = (s16)h;
        s16 _w = (s16)((s16)(x2 - 1) - xl);
        DrawTintedUV_A2D8(_w, _h, xl, arg1, &lbl_80368000, arg5, &c1);
    }

    fn_80009E64(saved, sp14);
}

void fn_8015B820(s16 arg0, s16 arg1, s32 arg2) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367BD8;
    s16 h;
    s16 w;

    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x76);
    h = (s16)(lbl_80367BD8.f6 - lbl_80367BD8.f2);
    w = (s16)(lbl_80367BD8.f4 - lbl_80367BD8.f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(arg2 | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)arg0, (f32)arg1, (f32)lbl_80367BD8.f0, (f32)lbl_80367BD8.f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

/* Draws UI atlas tile 0x75 (lbl_80367BD0) at (x, y) if its UV size is non-zero. */
void fn_8015B954(s16 x, s16 y, s32 texFlags) {
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, u16);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803680C8;
    extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367BD0;
    s16 h;
    s16 w;

    fn_8006ECCC(lbl_803680C8, (void *)&lbl_80330D18, 0x75);
    h = (s16)(lbl_80367BD0.f6 - lbl_80367BD0.f2);
    w = (s16)(lbl_80367BD0.f4 - lbl_80367BD0.f0);
    if (w != 0 && h != 0) {
        fn_8000A258();
        fn_8000A174((void *)&lbl_80330D18, (u16)(texFlags | 1));
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x, (f32)y, (f32)lbl_80367BD0.f0, (f32)lbl_80367BD0.f2, (f32)w, (f32)h);
        fn_80007884();
    }
}

void fn_8015BA88(s16, s16, s32, s32, u8, s32);
#pragma use_lmw_stmw on
void fn_8015BAA8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015C674(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015D240(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_8015DE0C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015E848(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015F24C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_8015FC7C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);

void fn_8016070C(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma optimization_level 3
void fn_80160F00(s16 x, s16 y, u8 flag, s32 texFlags);
#pragma optimization_level reset
void fn_801610A8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
#pragma use_lmw_stmw on
void fn_80161364(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_80161778(s16 arg0, s16 arg1, s32 arg2, s32 arg3);
#pragma use_lmw_stmw on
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
