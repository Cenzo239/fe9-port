#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (m2c, rewritten in round 32: real prototypes, dialog struct view, colour temporaries, string literals, body-text loop as an inline with s16 parameters, line-split loop restructured): fn_801DCD3C. Not built; compiles with cflags_game but does not match (489/865 words differ, 8 bytes short; diff ~420 ops: button positions reassociated (y0 + yOff shared in ours), register colouring, string-pool offsets). */

typedef struct GXColor { u8 r; u8 g; u8 b; u8 a; } GXColor;
typedef struct TexSize { u16 h; u16 w; } TexSize;

f32 fn_800067BC(s32 type, f32 from, f32 to, f32 t, f32 dur);
void fn_800076AC(u8 r, u8 g, u8 b, u8 a);
void fn_800077D8(f32 x, f32 y, f32 w, f32 h);
void fn_80007818(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void fn_80007838(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void fn_80007884(void);
void fn_80007898(s32 arg0);
void fn_80009C0C(f32 arg0);
void fn_80009D74(f32 x, f32 y, f32 z, f32 scale);
void fn_80009F90(void *arg0, s32 arg1, u16 flags);
void fn_8000A174(s32 arg0, u16 arg1);
void fn_8000A248(void);
void fn_8000A258(void);
char *fn_8000E0E4(const char *id);
void fn_8001003C(s16 x, s16 y, u8 color, u8 mode, u8 flags, f32 scale, f32 angle, const char *fmt, ...);
s32 fn_80010B78(const char *str, s32 arg1, f32 scale);
TexSize **fn_8006EDD8(void *arg0, s32 arg1);
void fn_8007CFD8(GXColor *color, f32 x, f32 y, f32 w, f32 h);
void fn_8015A2D8(s16 x, s16 y, s32 w, s32 h, u8 alpha, s32 arg5);
void *memcpy(void *dst, const void *src, u32 n);
extern void *lbl_803674F4;
extern GXColor lbl_8036B620;
extern GXColor lbl_8036B624;

typedef struct Vec2s { s16 x; s16 y; } Vec2s;


typedef struct Dialog {
    s16 flags;
    u8 pad2[2];
    s16 type;
    s16 originX;
    s16 originY;
    s16 width;
    s16 height;
    Vec2s button[4];
    s16 timer;
    char text[7][0x41];
    s8 nLines;
    s8 cursor;
} Dialog;

static inline u8 HasIcon(Dialog *d) { return (d->flags & 4) != 0; }

static inline void DrawLines(Dialog *dlg, s16 x0, s16 y0, s16 yOff) {
    s32 i;

    for (i = 0; i < dlg->nLines; i++) {
        s32 tw = fn_80010B78(dlg->text[i], -1, 1.0f);
        fn_8001003C((f32)(x0 + dlg->width / 2) - 0.5f * (f32)tw, yOff + (y0 + 0xE + i * 0x14), 1, 1, 0, 1.0f, 0.0f, dlg->text[i]);
    }
}

void fn_801DCD3C(Dialog *dlg) {
    char lines[7][0x41];
    const char *msg;
    f32 scale;
    s16 x0;
    s16 y0;
    s32 yOff;
    s32 i;
    u8 color;

    msg = NULL;
    fn_8000A258();
    fn_80009D74(0.0f, 0.0f, 120.0f, 1.0f);
    fn_8000A248();
    if (!(dlg->flags & 1)) {
        return;
    }
    scale = fn_800067BC(0, 0.0f, 1.0f, (f32)dlg->timer, 5.0f);
    fn_8000A258();
    fn_80009D74(304.0f, 244.0f, 120.0f, scale);
    fn_8000A248();
    x0 = 0.5f * (f32)-dlg->width;
    y0 = 0.5f * (f32)-dlg->height;
    fn_8000A258();
    fn_80009C0C(-10.0f);
    fn_8000A248();
    if (dlg->type == 0) {
        GXColor c;
        GXColor a;
        GXColor b;
        GXColor *p;
        if (dlg->flags & 4) {
            a = lbl_8036B620;
            p = &a;
        } else {
            b = lbl_8036B624;
            p = &b;
        }
        c = *p;
        fn_8007CFD8(&c, x0, y0, dlg->width, dlg->height);
    } else {
        fn_8015A2D8(x0, y0, dlg->width, dlg->height, 0xFF, 0x10);
        if (dlg->type == 1 || dlg->type == 2) {
            s16 bx;
            s16 by;
            s16 bw;
            s16 bh;
            fn_8000A258();
            fn_80009C0C(-1.0f);
            fn_8000A248();
            bx = x0 + 0x18;
            by = y0 + 0x4C;
            bw = dlg->width - 0x30;
            bh = dlg->height - 0x60;
            fn_8000A258();
            fn_8000A174(0, 0x12);
            fn_8000A248();
            fn_80007898(4);
            fn_800077D8(bx, by, bw, 0.0f);
            fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
            fn_80007884();
            fn_80007898(4);
            fn_800077D8(bx, by + bh, bw, 0.0f);
            fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
            fn_80007884();
            fn_80007898(4);
            fn_800077D8(bx, by, 0.0f, bh);
            fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
            fn_80007884();
            fn_80007898(4);
            fn_800077D8(bx + bw, by, 0.0f, bh);
            fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
            fn_80007884();
            fn_8000A258();
            fn_80009C0C(-1.0f);
            fn_8000A248();
            fn_80007898(1);
            fn_800077D8(bx + 1, by + 1, bw - 2, bh - 2);
            fn_800076AC(0, 0, 0, 0x4D);
            fn_80007884();
            fn_8000A258();
            fn_80009C0C(2.0f);
            fn_8000A248();
        }
    }
    fn_8000A258();
    fn_80009C0C(-3.0f);
    fn_8000A248();
    yOff = (HasIcon(dlg) == 1) ? 0x28 : 0;
    if (HasIcon(dlg) == 1) {
        void *tex = lbl_803674F4;
        TexSize *size = *fn_8006EDD8(tex, 0x4D);
        s16 iy = y0 + 0x10;
        u16 w = size->w;
        u16 h = size->h;
        s16 ix = x0 + (dlg->width / 2 - 0x18);
        fn_8000A258();
        fn_80009F90(tex, 0x4D, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(ix, iy, 0.0f, 0.0f);
        fn_80007818(ix + w, iy + h, w, h);
        fn_80007884();
    }
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    DrawLines(dlg, x0, y0, yOff);
    if (dlg->flags & 2) {
        switch (dlg->type) {
        case 0:
            fn_8001003C((x0 + dlg->button[0].x) - dlg->originX, (y0 + (dlg->button[0].y + yOff)) - dlg->originY, 1, 1, 0, 1.0f, 0.0f, fn_8000E0E4("FM_YES"));
            fn_8001003C((x0 + dlg->button[1].x) - dlg->originX, (y0 + (dlg->button[1].y + yOff)) - dlg->originY, 1, 1, 0, 1.0f, 0.0f, fn_8000E0E4("FM_NO"));
            break;
        case 1:
            color = 1;
            if (dlg->cursor == 0) {
                color = 7;
            }
            fn_8001003C((x0 + dlg->button[0].x) - dlg->originX, (y0 + (dlg->button[0].y + yOff)) - dlg->originY, color, 1, 0, 1.0f, 0.0f, fn_8000E0E4("FM_NORMAL"));
            /* the original tests the cursor here but uses colour 1 either way */
            color = 1;
            if (dlg->cursor == 1) {
                color = 1;
            }
            fn_8001003C((x0 + dlg->button[1].x) - dlg->originX, (y0 + (dlg->button[1].y + yOff)) - dlg->originY, color, 1, 0, 1.0f, 0.0f, fn_8000E0E4("FM_HARD"));
            color = 1;
            if (dlg->cursor == 2) {
                color = 1;
            }
            fn_8001003C((x0 + dlg->button[2].x) - dlg->originX, (y0 + (dlg->button[2].y + yOff)) - dlg->originY, color, 1, 0, 1.0f, 0.0f, fn_8000E0E4("FM_MANIAC"));
            break;
        case 2:
            color = 1;
            if (dlg->cursor == 0) {
                color = 7;
            }
            fn_8001003C((x0 + dlg->button[0].x) - dlg->originX, (y0 + (dlg->button[0].y + yOff)) - dlg->originY, color, 1, 0, 1.0f, 0.0f, fn_8000E0E4("FM_RND"));
            color = 1;
            if (dlg->cursor == 1) {
                color = 7;
            }
            fn_8001003C((x0 + dlg->button[1].x) - dlg->originX, (y0 + (dlg->button[1].y + yOff)) - dlg->originY, color, 1, 0, 1.0f, 0.0f, fn_8000E0E4("FM_HASUU"));
            break;
        case 3:
            color = 1;
            if (dlg->cursor == 0) {
                color = 7;
            }
            fn_8001003C((x0 + dlg->button[0].x) - dlg->originX, (y0 + (dlg->button[0].y + yOff)) - dlg->originY, color, 1, 0, 1.0f, 0.0f, fn_8000E0E4("Prologue"));
            color = 1;
            if (dlg->cursor == 1) {
                color = 7;
            }
            fn_8001003C((x0 + dlg->button[1].x) - dlg->originX, (y0 + (dlg->button[1].y + yOff)) - dlg->originY, color, 1, 0, 1.0f, 0.0f, fn_8000E0E4("Chapter9"));
            color = 1;
            if (dlg->cursor == 2) {
                color = 7;
            }
            fn_8001003C((x0 + dlg->button[2].x) - dlg->originX, (y0 + (dlg->button[2].y + yOff)) - dlg->originY, color, 1, 0, 1.0f, 0.0f, fn_8000E0E4("Chapter13"));
            color = 1;
            if (dlg->cursor == 3) {
                color = 7;
            }
            fn_8001003C((x0 + dlg->button[3].x) - dlg->originX, (y0 + (dlg->button[3].y + yOff)) - dlg->originY, color, 1, 0, 1.0f, 0.0f, fn_8000E0E4("Chapter16"));
            break;
        }
    }
    switch (dlg->type) {
    case 1:
        switch (dlg->cursor) {
        case 0:
            msg = "FM_NORMAL_EX";
            break;
        case 1:
            msg = "FM_HARD_EX";
            break;
        case 2:
            msg = "FM_MANIAC_EX";
            break;
        }
        break;
    case 2:
        switch (dlg->cursor) {
        case 0:
            msg = "FM_RND_EX";
            break;
        case 1:
            msg = "FM_HASUU_EX";
            break;
        }
        break;
    }
    if (msg != NULL) {
        s32 len = 0;
        char *p = fn_8000E0E4(msg);
        char *start = p;
        char *dst = lines[len];
        s32 n = 0;
        for (;;) {
            if (*p == '\0' || *p == '\n') {
                if (len > 0) {
                    memcpy(dst, start, len);
                }
                n++;
                dst[len] = '\0';
                dst += 0x41;
                if (*p == '\0') {
                    break;
                }
                p++;
                len = 0;
                start = p;
            } else {
                p++;
                len++;
            }
        }
        for (i = 0; i < n; i++) {
            fn_8001003C(x0 + 0x28, yOff + (y0 + 0x52 + i * 0x18), 7, 1, 0, 1.0f, 0.0f, lines[i]);
        }
    }
    fn_8000A258();
    fn_80009C0C(13.0f);
    fn_8000A248();
    fn_8000A258();
    fn_80009D74(0.0f, 0.0f, 120.0f, 1.0f);
    fn_8000A248();
}
#pragma use_lmw_stmw reset
