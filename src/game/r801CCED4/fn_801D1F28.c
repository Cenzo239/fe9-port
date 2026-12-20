#include "m2c_prelude.h"

#pragma cplusplus on
#pragma use_lmw_stmw on

struct CtxSel_801D1F28 {
    u8 pad00[8];
    void *owner;
};

struct Ctx_801D1F28 {
    u8 pad00[0x2D];
    u8 x2d;
    u8 x2e;
    u8 pad2F[5];
    u32 x34;
    CtxSel_801D1F28 *x38;

    void *GetOwner() { return x34 != 0 ? x38->owner : NULL; }
};

struct Win_801D1F28 {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void DrawBase();    /* 0x14 */
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual s16 GetWidth();     /* 0x30 */

    u8 pad04[0x48];
    u8 x4c;         /* 0x4C */
    u8 pad4D;
    s16 cur;        /* 0x4E */
    s16 curX;       /* 0x50 */
    s16 curY;       /* 0x52 */
    s16 top;        /* 0x54 */
    s16 rowH;       /* 0x56 */
    u8 pad58[8];
    s16 baseX;      /* 0x60 */
    s16 baseY;      /* 0x62 */
    u8 pad64[8];
    u32 count;      /* 0x6C */
};

extern "C" {
void PSMTXTransApply(f32 (*src)[4], f32 (*dst)[4], f32 x, f32 y, f32 z);
void fn_80009B80(u8);
void fn_80009B98(void);
void fn_80009C0C(f32);
f32 (*fn_80009E44(f32 *out))[4];
void fn_8000A248(void);
void fn_8000A258(void);
s32 fn_800102BC(s32, f32);
void fn_8008AB7C(s32, s32, s32, s32, s32, s32, u8);
void fn_8008BF68(s32, s32, u8);
extern f32 lbl_8036B5E0;
extern f32 lbl_8036B5E4;
extern f32 lbl_8036B5EC;
extern f32 lbl_8036B5F0;
extern f32 lbl_8036B5F4;
#if TARGET_PC
void fe9_mouse_rows(const void *owner, int first, int n, int x0, int y0, int w, int rowH, int cur, int active);
#endif
}

extern "C" void fn_801D1F28(Win_801D1F28 *self, Ctx_801D1F28 *ctx) {
    f32 sp8;
    f32 (*mtx)[4];
    s16 rowH;
    s16 width;
    s16 x;
    s16 y;

#if TARGET_PC /* the console leaves ctx in r4 for this virtual call (slot 0x14); x86-64 keeps no rsi */
    fe9_vcall<void>((void *)(self), 0x0, 0x14, (void *)(uintptr_t)(ctx));
#else
    self->DrawBase();
#endif
    mtx = fn_80009E44(&sp8);
    PSMTXTransApply(mtx, mtx, lbl_8036B5E4, lbl_8036B5E4, lbl_8036B5EC);
    width = self->GetWidth();
    rowH = self->rowH;
    x = self->baseX - 0x20;
    y = self->baseY + rowH * (s16)(self->cur - self->top);
    if (self->curX < 0 || self->curY < 0) {
        self->curX = x;
        self->curY = y;
    } else {
        self->curX = (self->curX + (x + 1)) >> 1;
        self->curY = (self->curY + (y + 1)) >> 1;
    }
    if (self->x4c != 0 && self->count != 0) {
        u8 active = 0;
        u8 sel = active;
        s32 rh;
        if (ctx->x2d == 0 && ctx->x2e == 0) {
            sel = 1;
        }
        if (sel != 0 && ctx->GetOwner() == self) {
            active = 1;
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036B5F0);
        fn_8000A248();
        rh = (s16)self->rowH;
#if TARGET_PC
        {   /* mouse.cpp: the rows shown (as far as the window reaches) */
            s32 hgt = *(s16 *)((u8 *)self + 0x10) - *(s16 *)((u8 *)self + 0xC), vis = 8, n = (s32)self->count - self->top;
            if (hgt > 0 && rh > 0) vis = (hgt - self->baseY) / rh;
            if (vis < 1) vis = 1;
            fe9_mouse_rows(self, self->top, n < vis ? n : vis, 0, self->baseY, width, rh, self->cur, active);
        }
#endif
        fn_8008BF68(self->curX, self->curY + (s16)(((s16)rh - fn_800102BC(-1, lbl_8036B5E0)) >> 1), active);
        fn_8000A258();
        fn_80009C0C(lbl_8036B5F4);
        fn_8000A248();
        fn_8008AB7C(((x - self->baseX) + (width >> 1)) + 0x20, y + (rowH >> 1), width, 0x18, 0x19, 0x33, active);
    }
    fn_8000A258();
    fn_80009B98();
    fn_80009B80(0x80);
    fn_8000A248();
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
