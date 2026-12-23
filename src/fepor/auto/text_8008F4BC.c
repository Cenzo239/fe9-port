// Segment 0x8008f4bc-0x8008fe24 of fepor unit text_8008F49C (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_FRAMES fn_800067B4
#endif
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

void fn_8008F49C(void *);


/* fn_800072B0 / fn_80007668 take colour pointers; the original copies each palette entry
   into a stack temporary first (what MWCC does for a struct passed by value). */
typedef struct { u8 r, g, b, a; } fn_8008F4BC_Color;
#if TARGET_PC /* the palette pointer (+0x30) is a 32-bit slot (host_tu does not rewrite macro bodies) */
#define fn_8008F4BC_PAL(arg0) ((fn_8008F4BC_Color *)fe9_p32(*(u32 *)((u8 *)(arg0) + 0x30)))
#else
#define fn_8008F4BC_PAL(arg0) (*(fn_8008F4BC_Color **)((u8 *)(arg0) + 0x30))
#endif
void fn_800072B0(const u8 *a, const u8 *b, const u8 *c, const u8 *d);
void fn_80007668(u8 *src);
/* palette colour i, cycling with the frame counter */
static inline fn_8008F4BC_Color fn_8008F4BC_Cycle(void *self, s32 i) {
    s32 fn_800067B4(void);
    return fn_8008F4BC_PAL(self)[(i - CALM_FRAMES()) & 0x1F];
}

static inline void fn_8008F4BC_Quad(void *self, s32 a, s32 b, s32 c, s32 d) {
    fn_8008F4BC_Color cd = fn_8008F4BC_Cycle(self, d);
    fn_8008F4BC_Color cc = fn_8008F4BC_Cycle(self, c);
    fn_8008F4BC_Color cb = fn_8008F4BC_Cycle(self, b);
    fn_8008F4BC_Color ca = fn_8008F4BC_Cycle(self, a);
    fn_800072B0((const u8 *)&ca, (const u8 *)&cb, (const u8 *)&cc, (const u8 *)&cd);
}

static inline void fn_8008F4BC_Fill(void *self, s32 i) {
    fn_8008F4BC_Color c = fn_8008F4BC_Cycle(self, i);
    fn_80007668((u8 *)&c);
}
#pragma use_lmw_stmw on
void fn_8008F4BC(void *arg0) {
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, u32);
    void fn_8000A248(void);
    s32 fn_80230BCC(s32);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    s32 fn_800067B4(void);
    void fn_800075D8(void);
    void fn_80007884(void);
    extern f32 lbl_80369754;
    extern f32 lbl_80369764;
    extern f64 lbl_80369770;
    extern f32 lbl_80369778;
    extern f32 lbl_8036977C;

    s32 b;
    f32 step;
    f32 y1;
    f32 nstep;
    s32 n;
    s32 idx;
    f32 ty;
    f32 cur;
    f32 x0;
    f32 y0;
    s32 count;
    f32 x1;
    f32 zero;
    s32 i;
    f32 t;
    s32 a;

    fn_8000A258();
    fn_80009D74(lbl_80369764, lbl_80369764, lbl_80369778, lbl_80369754);
    fn_8000A174(0, 0);
    fn_8000A248();

    a = *(s32 *)((u8 *)arg0 + 0x34);
    b = *(s32 *)((u8 *)arg0 + 0x38);
    x0 = (f32)a;
    y0 = (f32)b;
    x1 = (f32)(a + *(s32 *)((u8 *)arg0 + 0x3C));
    y1 = (f32)(b + *(s32 *)((u8 *)arg0 + 0x40));
    t = lbl_8036977C + x0;
    cur = t;
    idx = 1;
    count = fn_80230BCC(0xF);
    zero = lbl_80369764;
    step = (x1 - cur) / (f32)count;
    nstep = -step;
    for (i = 0; i < count; i++) {
        fn_80007898(3);
        if (step >= zero) {
            fn_800077D8(cur, y0, step, lbl_8036977C);
            n = idx + 1;
            fn_8008F4BC_Quad(arg0, idx, n, idx, n);
        } else {
            fn_800077D8(cur + step, y0, nstep, lbl_8036977C);
            n = idx + 1;
            fn_8008F4BC_Quad(arg0, n, idx, n, idx);
        }
        fn_800075D8();
        fn_80007884();
        cur += step;
        idx += 1;
    }

    idx = 0x11;
    ty = lbl_8036977C + y0;
    cur = ty;
    count = fn_80230BCC(0xF);
    zero = lbl_80369764;
    step = (y1 - cur) / (f32)count;
    nstep = -step;
    for (i = 0; i < count; i++) {
        fn_80007898(3);
        if (step >= zero) {
            fn_800077D8(x1, cur, lbl_8036977C, step);
            n = idx + 1;
            fn_8008F4BC_Quad(arg0, idx, idx, n, n);
        } else {
            fn_800077D8(x1, cur + step, lbl_8036977C, nstep);
            n = idx + 1;
            fn_8008F4BC_Quad(arg0, n, n, idx, idx);
        }
        fn_800075D8();
        fn_80007884();
        cur += step;
        idx += 1;
    }

    cur = x1;
    idx = 1;
    count = fn_80230BCC(0xF);
    zero = lbl_80369764;
    step = (t - x1) / (f32)count;
    nstep = -step;
    for (i = 0; i < count; i++) {
        fn_80007898(3);
        if (step >= zero) {
            fn_800077D8(cur, y1, step, lbl_8036977C);
            n = idx + 1;
            fn_8008F4BC_Quad(arg0, idx, n, idx, n);
        } else {
            fn_800077D8(cur + step, y1, nstep, lbl_8036977C);
            n = idx + 1;
            fn_8008F4BC_Quad(arg0, n, idx, n, idx);
        }
        fn_800075D8();
        fn_80007884();
        cur += step;
        idx += 1;
    }

    cur = y1;
    idx = 0x11;
    count = fn_80230BCC(0xF);
    zero = lbl_80369764;
    step = (ty - y1) / (f32)count;
    nstep = -step;
    for (i = 0; i < count; i++) {
        fn_80007898(3);
        if (step >= zero) {
            fn_800077D8(x0, cur, lbl_8036977C, step);
            n = idx + 1;
            fn_8008F4BC_Quad(arg0, idx, idx, n, n);
        } else {
            fn_800077D8(x0, cur + step, lbl_8036977C, nstep);
            n = idx + 1;
            fn_8008F4BC_Quad(arg0, n, n, idx, idx);
        }
        fn_800075D8();
        fn_80007884();
        cur += step;
        idx += 1;
    }

    {
        f32 ox = lbl_80369754 + x0;
        f32 oy = lbl_80369754 + y0;
        fn_80007898(1);
        fn_800077D8(ox, oy, lbl_8036977C, lbl_8036977C);
        fn_8008F4BC_Fill(arg0, 0);
        fn_80007884();
        fn_80007898(1);
        fn_800077D8(x1 - lbl_80369754, oy, lbl_8036977C, lbl_8036977C);
        fn_8008F4BC_Fill(arg0, 0x10);
        fn_80007884();
        fn_80007898(1);
        fn_800077D8(x1 - lbl_80369754, y1 - lbl_80369754, lbl_8036977C, lbl_8036977C);
        fn_8008F4BC_Fill(arg0, 0);
        fn_80007884();
        fn_80007898(1);
        fn_800077D8(ox, y1 - lbl_80369754, lbl_8036977C, lbl_8036977C);
        fn_8008F4BC_Fill(arg0, 0x10);
        fn_80007884();
    }
}
#pragma use_lmw_stmw reset
