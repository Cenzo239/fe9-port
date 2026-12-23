#include "m2c_prelude.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TICKS OSGetTick
#endif

#pragma use_lmw_stmw on
/* wip draft (m2c, fixed by hand: float prototypes, cos args, tick math, texture stack structs; round 32: C++ via
   #pragma cplusplus for the virtual calls (label width, window offset/height/bar width), Info struct view, colour
   locals in frame order, 0.5*dy kept as its own product (no fmadds); round 33: float-to-int conversions straight into
   the u8/s16 locals (no clrlwi/extsh), the arrow and the bar as static inlines (the bar-width param copy is the
   original's extra mr), cos phase reusing one float local, baseX -= width / 2): fn_8020197C.
   Round 39: Menu struct view for the cursor object. Right size, 21/402 words differ (register colouring in the bar inline). Not built; compiles with cflags_game. */
#pragma cplusplus on

typedef struct {
    u8 obj[0x20]; /* GXTexObj */
    u16 w;
    u16 h;
} TexInfo; /* 0x24 */

struct Label {
    virtual void v0();
    virtual s32 GetWidth();
};
struct Menu {
    u8 pad0[0x2D];
    u8 x2D;        /* 0x2D */
    u8 x2E;        /* 0x2E */
    u8 pad2F[9];
    s16 x;         /* 0x38 */
    s16 y;         /* 0x3A */
    u8 pad3C[4];
    u8 items[0x22]; /* 0x40 */
    s8 sel;        /* 0x62 */
};
struct Info { u8 pad[0x30]; s16 x, y; Label *label; };
struct Win {
    u8 pad[4];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual s16 GetHeight(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual s16 GetBarWidth(); virtual void v36(); virtual void v37(); virtual s16 GetOffset();
};

extern "C" {
u16 GXGetTexObjHeight(void *obj);
u16 GXGetTexObjWidth(void *obj);
u32 OSGetTick(void);
f64 cos(f64);
void fn_80007668(void *color);
void fn_80007698(u8 alpha);
void fn_800076EC(void);
void fn_800077D8(f32 x, f32 y, f32 w, f32 h);
void fn_80007884(void);
void fn_80007898(s32);
void fn_80009C0C(f32);
void fn_8000A174(void *obj, s32);
void fn_8000A248(void);
void fn_8000A258(void);
Info *fn_8000B908(u8);
s16 fn_800102BC(s32, f32);
s16 fn_80010B78(s32, s32, f32);
void fn_8006ECCC(s32, void *obj, s32);
s32 *fn_8018D900(u8);
extern s32 lbl_80368448;
}

#define BUS_CLOCK (*(u32 *)0x800000F8)
#define TICKS_PER_MS ((BUS_CLOCK / 4) / 1000)

static inline void DrawBar(s16 cx, s16 cy, s16 barW, u8 pulse) {
    s32 y0;
    s32 x0;
    s32 col0;
    f32 t;
    u32 ms;
    u8 alpha;
    TexInfo bar;
    s32 col1;
    s16 edgeW;
    s32 col2;
    s32 mid;
    s16 half;

    alpha = 0x19;
    if (pulse) {
        ms = (CALM_TICKS() / TICKS_PER_MS) % 1500;
        t = (f32)ms / 1500.0f;
        t = cos(6.2831855f * t);
        alpha = 51.0f * (0.5f * t + 0.5f) + 25.0f;
    }
    if (barW < 0x50) {
        barW = 0x50;
    }
    half = barW >> 1;

    /* left cap */
    fn_8006ECCC(lbl_80368448, &bar.obj, 1);
    bar.w = GXGetTexObjWidth(&bar.obj);
    bar.h = GXGetTexObjHeight(&bar.obj);
    fn_8000A258();
    fn_8000A174(&bar.obj, 0x10);
    fn_8000A248();
    fn_80007898(1);
    x0 = cx - half;
    y0 = cy - 0xA;
    fn_800077D8(x0, y0, bar.w, bar.h);
    col0 = *fn_8018D900(0x18);
    fn_80007668(&col0);
    fn_80007698(alpha);
    fn_80007884();

    /* right cap (mirrored) */
    fn_80007898(1);
    fn_800077D8((cx + half) - bar.w, y0, bar.w, bar.h);
    fn_800076EC();
    col1 = *fn_8018D900(0x18);
    fn_80007668(&col1);
    fn_80007698(alpha);
    fn_80007884();

    /* middle */
    edgeW = bar.w;
    mid = barW - edgeW * 2;
    if (mid > 0) {
        fn_8006ECCC(lbl_80368448, &bar.obj, 2);
        bar.w = GXGetTexObjWidth(&bar.obj);
        bar.h = GXGetTexObjHeight(&bar.obj);
        fn_8000A258();
        fn_8000A174(&bar.obj, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8(edgeW + x0, y0, mid, bar.h);
        col2 = *fn_8018D900(0x18);
        fn_80007668(&col2);
        fn_80007698(alpha);
        fn_80007884();
    }
}

static inline void DrawArrow(Menu *arg1, f32 dy) {
    s32 x0;
    s16 arrowY;
    TexInfo arrow;
    u32 ms;
    f32 bob;

    x0 = arg1->x;
    arrowY = ((f32)arg1->y + dy);
    fn_8006ECCC(lbl_80368448, &arrow.obj, 0);
    arrow.w = GXGetTexObjWidth(&arrow.obj);
    arrow.h = GXGetTexObjHeight(&arrow.obj);
    fn_8000A258();
    fn_8000A174(&arrow.obj, 0x10);
    fn_8000A248();
    ms = (CALM_TICKS() / TICKS_PER_MS) % 500;
    bob = (f32)ms / 500.0f;
    bob = cos(6.2831855f * bob);
    bob = 4.0f * (1.0f + bob);
    fn_80007898(1);
    fn_800077D8((f32)(x0 - 0x20) - bob, (0.5f) * bob + (f32)(arrowY + 0xC), arrow.w, arrow.h);
    fn_80007884();
}

extern "C" void fn_8020197C(Win *arg0, Menu *arg1) {
    s16 h27;
    s16 barW;
    Info *info;
    s16 baseX;
    f32 dy;
    s16 width;
    s16 cy;
    s16 baseY;
    u8 pulse;
    s32 ref;

    info = fn_8000B908(arg1->items[arg1->sel]);
    baseX = info->x;
    baseY = info->y;
    ref = fn_800102BC(-1, (1.0f));
    width = fn_80010B78(info->label->GetWidth(), -1, (1.0f));
    baseX -= width / 2;
    if (arg1->x < 0 || arg1->y < 0) {
        arg1->x = baseX;
        arg1->y = baseY;
    } else {
        arg1->x = (arg1->x + baseX) / 2;
        arg1->y = (arg1->y + baseY) / 2;
    }
    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();

    /* bouncing arrow */
    dy = (0.5f) * (f32)(arg0->GetOffset() - ref);
    DrawArrow(arg1, dy);

    if (((u8 *)arg0)[0x24] != 0) {
        barW = arg0->GetBarWidth();
        h27 = arg0->GetHeight();
        fn_8000A258();
        fn_80009C0C((1.5f));
        fn_8000A248();
        pulse = 0;
        if (arg1->x2D == 0 && arg1->x2E == 0) {
            pulse = 1;
        }
        cy = arg1->y + (h27 >> 1);
        DrawBar(arg1->x + (width >> 1), cy, barW, pulse);
        fn_8000A258();
        fn_80009C0C((-1.5f));
        fn_8000A248();
    }
}
#pragma use_lmw_stmw reset
