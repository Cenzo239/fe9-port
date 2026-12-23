#include "m2c_prelude.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TIME OSGetTime
#endif

#pragma use_lmw_stmw on
/* wip draft (m2c, rewritten in round 32: real prototypes, no fake arguments, state struct view, GXColor locals, sprite inline helper, indexed loops): fn_801D8E80. Not built; compiles with cflags_game EXACT (round 33: literal float constants, `0x2D + ...` slot y,
   SetDepth/DrawClock inlines, `s8 nSlots` field read into an s32, clock `off` as a function-scope local written through a
   pointer by DrawClock and an s32 `frame`, DrawSprite w/h through function-scope locals (ha/wa for the first draw,
   wb/hb shared by the other two), `f32 tw`, the marker sine in its own f32 local before the *4). */

typedef struct GXColor { u8 r; u8 g; u8 b; u8 a; } GXColor;
typedef struct TexSize { u16 h; u16 w; } TexSize;

s32 CARDProbeEx(s32 chan, s32 *memSize, s32 *sectorSize);
s64 OSGetTime(void);
f32 fn_800067BC(s32 type, f32 from, f32 to, f32 t, f32 dur);
void fn_80007370(f32 x, f32 y, f32 angle);
void fn_800075D8(void);
void fn_800076AC(u8 r, u8 g, u8 b, u8 a);
void fn_800077D8(f32 x, f32 y, f32 w, f32 h);
void fn_80007818(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void fn_80007838(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void fn_80007870(f32 arg0);
void fn_80007884(void);
void fn_80007898(s32 arg0);
void fn_80009B80(u8 alpha);
void fn_80009C0C(f32 arg0);
void fn_80009D74(f32 x, f32 y, f32 z, f32 scale);
void fn_80009F90(void *arg0, s32 arg1, u16 flags);
void fn_8000A174(s32 arg0, u16 arg1);
void fn_8000A248(void);
void fn_8000A258(void);
void fn_8000BF00(void *arg0);
void fn_8001003C(s16 x, s16 y, u8 color, u8 mode, u8 flags, f32 scale, f32 angle, const char *fmt, ...);
s32 fn_80010B78(const char *str, s32 arg1, f32 scale);
TexSize **fn_8006EDD8(void *arg0, s32 arg1);
void fn_8007CB3C(void *text, u8 leftAlign);
void fn_8008AB7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_8008BF68(s32 arg0, s32 arg1, u8 arg2);
GXColor *fn_8018D900(u8 arg0);
void fn_801D9FA4(void *arg0);
void fn_801DB5B4(void *arg0, void *arg1);
void fn_801DC588(void *arg0);
void fn_801DCD3C(void *arg0);
f64 sin(f64 x);
extern u8 lbl_80299C88[0x3c];
extern s32 lbl_80367110;
extern void *lbl_803682E4;
extern f32 lbl_8036B628;
extern f32 lbl_8036B62C;
extern f32 lbl_8036B630;
extern f32 lbl_8036B634;
extern f32 lbl_8036B638;
extern f32 lbl_8036B63C;
extern f32 lbl_8036B640;
extern f32 lbl_8036B644;
extern f32 lbl_8036B648;
extern f32 lbl_8036B64C;
extern f32 lbl_8036B650;
extern f32 lbl_8036B654;
extern f32 lbl_8036B658;
extern f32 lbl_8036B65C;
extern f32 lbl_8036B660;
extern f32 lbl_8036B664;
extern f32 lbl_8036B668;
extern f32 lbl_8036B66C;

typedef struct Slot {          /* 0x34, at 0x7C */
    s16 flags;
    s16 state;
    s16 timer;
    s16 duration;
    u8 pad8[2];
    s16 index;
    s16 x;
    s16 y;
    s16 from;
    u8 pad12[2];
    s16 to;
    u8 pad16[2];
    char name[0x1C];
} Slot;

typedef struct Marker {        /* 0x14, at 0x51A */
    s16 flags;
    s16 state;
    s16 timer;
    s16 duration;
    s16 x;
    s16 y;
    s16 fromX;
    s16 fromY;
    s16 toX;
    s16 toY;
} Marker;

typedef struct MenuState {
    s32 x0;
    u8 pad4[0x11];
    s8 nSlots;
    s16 card;
    u8 pad18[2];
    s8 help[0x42];
    u8 fade;
    u8 pad5D;
    s16 fadeLayer;
    s16 clockFlags;
    s16 clockState;
    s16 clockTimer;
    s16 clockDuration;
    s16 clockX;
    s16 clockY;
    f32 clockFrame;
    u16 clockAngle;
    u8 pad72[2];
    f32 clockScale;
    u8 clockAlpha;
    u8 pad79[3];
    Slot slot[6];
    u8 item[5][0x4C];
    u8 dialog[0x1EA];
    Marker marker[2];
} MenuState;

static inline void SetDepth(f32 z) {
    fn_8000A258();
    fn_80009C0C(z);
    fn_8000A248();
}

static inline void SetAlpha(u8 a) {
    fn_8000A258();
    fn_80009B80(a);
    fn_8000A248();
}

static inline void SetView(void) {
    fn_8000A258();
    fn_80009D74(0.0f, 0.0f, 120.0f, 1.0f);
    fn_8000A248();
}

static inline void SetBlend(s32 a, u16 b) {
    fn_8000A258();
    fn_8000A174(a, b);
    fn_8000A248();
}

static inline void DrawClock(MenuState *st, f32 *off) {
    s32 frame;
    s16 u;
    s16 v;
    SetDepth((-5.0f));
    fn_8000A258();
    fn_80009F90(lbl_803682E4, 8, 0x11);
    fn_80009B80(st->clockAlpha);
    fn_8000A248();
    frame = (u8)st->clockFrame;
    *off = (20.0f) * ((1.0f) - st->clockScale);
    u = (frame % 15) * 0x28;
    v = (frame / 15) * 0x28;
    fn_80007898(2);
    fn_80007838(st->clockX + *off, st->clockY + *off, u, v);
    fn_80007818((st->clockX + 0x28) - *off, (st->clockY + 0x28) - *off, u + 0x28, v + 0x28);
    fn_800075D8();
    fn_80007370(st->clockX + 0x14, st->clockY + 0x18, st->clockAngle);
    fn_80007884();
}

/* w/h are returned through caller locals (function-scope ha/wa, wb/hb): that is what gives the
   original f28-f31 colouring of the three sprite draws */
static inline void DrawSprite(s32 id, f32 x, f32 y, f32 *w, f32 *h) {
    TexSize *size;
    GXColor c;
    TexSize *size2;
    u16 w2;
    u16 h2;
    size = *fn_8006EDD8(lbl_803682E4, id);
    *h = size->h;
    *w = size->w;
    c = *fn_8018D900(1);
    size2 = *fn_8006EDD8(lbl_803682E4, id);
    w2 = size2->w;
    h2 = size2->h;
    fn_8000A258();
    fn_80009F90(lbl_803682E4, id, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(0.0f);
    fn_80007838(x, y, (0.0f), (0.0f));
    fn_80007818(x + *w, y + *h, w2, h2);
    fn_800076AC(c.r, c.g, c.b, 0xFF);
    fn_800075D8();
    fn_80007884();
}
void fn_801D8E80(s8 *arg0) {
    MenuState *st;
    s32 i;
    f32 off;
    f32 ha, wa, wb, hb;

    st = *(MenuState **)(arg0 + 0x30);
    if (!(lbl_80367110 & 0x10)) {
        s32 card = CARDProbeEx(0, NULL, NULL);
        if (card == -0x80) {
            st->x0 = 0x28;
        }
        if (card != -1) {
            if (st->card != 0xFFFF) {
                if (st->card == -3 && (card == -2 || card == 0)) {
                    st->x0 = 0;
                    fn_8000BF00(lbl_80299C88);
                }
                if ((st->card == -2 || st->card == 0) && card == -3) {
                    st->x0 = 0;
                    fn_8000BF00(lbl_80299C88);
                }
            }
            st->card = card;
        }
    }

    switch (st->clockState) {
    case 0:
        st->clockFlags = 0;
        break;
    case 100:
        st->clockFrame += (0.35f);
        if (st->clockFrame >= (30.0f)) {
            st->clockFrame = st->clockFrame - (30.0f);
        }
        st->clockAngle = 0;
        st->clockScale = (1.0f);
        break;
    case 300:
        st->clockTimer++;
        st->clockAngle = fn_800067BC(0, (0.0f), (360.0f), st->clockTimer, st->clockDuration);
        st->clockScale = fn_800067BC(0, (1.0f), (0.0f), st->clockTimer, st->clockDuration);
        if (st->clockTimer >= st->clockDuration) {
            st->clockState = 0;
        }
        break;
    }

    for (i = 0; i < 6; i++) {
        Slot *s = &st->slot[i];
        s32 n = st->nSlots;
        switch (s->state) {
        case 0:
            s->flags = 0;
            break;
        case 100:
            s->flags |= 1;
            s->state = 105;
            s->y = 0x2D + (6 - n) * 0x1E + s->index * 0x3C;
            if (s->index % 2 == 0) {
                s->from = -0x156;
                s->x = -0x156;
                s->to = 0x9E;
            } else {
                s->from = 0x292;
                s->x = 0x292;
                s->to = 0x9E;
            }
            s->timer = 0;
            s->duration = 0xF;
            /* fallthrough */
        case 105:
            s->timer++;
            s->x = fn_800067BC(4, s->from, s->to, s->timer, s->duration);
            if (s->timer >= s->duration) {
                s->state = 110;
            }
            break;
        case 110:
            break;
        case 200:
            s->flags |= 1;
            s->state = 205;
            s->y = 0x2D + (6 - n) * 0x1E + s->index * 0x3C;
            if (s->index % 2 == 0) {
                s->from = 0x9E;
                s->x = 0x9E;
                s->to = 0x292;
            } else {
                s->from = 0x9E;
                s->x = 0x9E;
                s->to = -0x156;
            }
            s->timer = 0;
            s->duration = 0xF;
            /* fallthrough */
        case 205:
            s->timer++;
            s->x = fn_800067BC(4, s->from, s->to, s->timer, s->duration);
            if (s->timer >= s->duration) {
                s->state = 210;
            }
            break;
        case 210:
            break;
        case 300:
            s->flags |= 1;
            s->state = 105;
            s->y = 0x28;
            s->from = 0x292;
            s->x = 0x292;
            s->to = 0x9E;
            s->timer = 0;
            s->duration = 0xF;
            break;
        case 400:
            s->flags |= 1;
            s->state = 205;
            s->y = 0x28;
            s->from = 0x9E;
            s->x = 0x9E;
            s->to = -0x156;
            s->timer = 0;
            s->duration = 0xF;
            break;
        }
    }

    for (i = 0; i < 5; i++) {
        fn_801DB5B4(st->item[i], st);
    }

    switch (*(s16 *)(st->dialog + 2)) {
    case 0:
        *(s16 *)(st->dialog + 0) = 0;
        break;
    case 100:
        *(s16 *)(st->dialog + 0) |= 1;
        *(s16 *)(st->dialog + 2) = 110;
        /* fallthrough */
    case 110:
        (*(s16 *)(st->dialog + 0x1E))++;
        if (*(s16 *)(st->dialog + 0x1E) >= 5) {
            *(s16 *)(st->dialog + 0x1E) = 5;
        }
        break;
    case 200:
        *(s16 *)(st->dialog + 0) |= 1;
        *(s16 *)(st->dialog + 2) = 210;
        /* fallthrough */
    case 210:
        (*(s16 *)(st->dialog + 0x1E))--;
        if (*(s16 *)(st->dialog + 0x1E) < 1) {
            *(s16 *)(st->dialog + 0x1E) = 0;
            *(s16 *)(st->dialog + 2) = 0;
            *(s16 *)(st->dialog + 0) = 0;
        }
        break;
    }
    fn_801DC588(st->dialog);

    for (i = 0; i < 2; i++) {
        Marker *m = &st->marker[i];
        switch (m->state) {
        case 100:
            break;
        case 0:
            m->flags = 0;
            break;
        case 200:
            m->timer++;
            m->x = fn_800067BC(4, m->fromX, m->toX, m->timer, m->duration);
            m->y = fn_800067BC(4, m->fromY, m->toY, m->timer, m->duration);
            if (m->timer >= m->duration) {
                m->state = 100;
            }
            break;
        }
    }

    fn_8000A258();
    fn_80009D74((0.0f), (0.0f), (120.0f), (1.0f));
    fn_8000A248();
    if (st->fade != 0) {
        SetDepth(st->fadeLayer);
        fn_8000A258();
        fn_8000A174(0, 0x12);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((0.0f), (0.0f), (608.0f), (480.0f));
        fn_800076AC(0, 0, 0, st->fade);
        fn_80007884();
    }

    fn_8000A258();
    fn_80009D74((0.0f), (0.0f), (120.0f), (1.0f));
    fn_8000A248();
    if (st->clockFlags & 1) {
        DrawClock(st, &off);
        SetDepth((5.0f));
        fn_8000A258();
        fn_80009B80(0x80);
        fn_8000A248();
    }

    for (i = 0; i < 6; i++) {
        Slot *s = &st->slot[i];
        fn_8000A258();
        fn_80009D74((0.0f), (0.0f), (120.0f), (1.0f));
        fn_8000A248();
        if (s->flags & 1) {
            f32 tw;
            char *name;
            if (s->flags & 2) {
                fn_8000A258();
                fn_80009B80(0x80);
                fn_8000A248();
            } else {
                fn_8000A258();
                fn_80009B80(0x40);
                fn_8000A248();
            }
            DrawSprite(0, s->x, s->y, &wa, &ha);
            SetDepth((-1.0f));
            DrawSprite(1, s->x, s->y, &wb, &hb);
            fn_8000A258();
            fn_8000A174(0, 0x13);
            fn_8000A248();
            name = s->name;
            tw = fn_80010B78(name, -1, (1.0f));
            fn_8001003C((f32)(s->x + 0x90) - (0.5f) * (f32)tw, s->y + 4, 1, 1, 0, (1.0f), (0.0f), name);
            SetDepth((1.0f));
            fn_8000A258();
            fn_80009B80(0x80);
            fn_8000A248();
        }
    }

    for (i = 0; i < 5; i++) {
        fn_801D9FA4(st->item[i]);
    }
    fn_801DCD3C(st->dialog);

    for (i = 0; i < 2; i++) {
        Marker *m = &st->marker[i];
        fn_8000A258();
        fn_80009D74((0.0f), (0.0f), (120.0f), (1.0f));
        fn_8000A248();
        if (m->flags & 1) {
            if (m->flags & 2) {
                f32 t;
                f32 s;
                f32 bob;
                SetDepth((-5.0f));
                t = (f32)(CALM_TIME() / ((*(u32 *)0x800000F8 / 4) / 1000) % 2000) / (2000.0f);
                s = sin((3.141592f) * ((2.0f) * t));
                bob = (4.0f) * s;
                DrawSprite(7, m->x - 0x18, (f32)(m->y + 4) + bob, &wb, &hb);
                SetDepth((5.0f));
            } else {
                SetDepth((-20.0f));
                fn_8008BF68(m->x, m->y, 1);
                fn_8008AB7C(m->x + 0x1E, m->y + 0x12, 0x6C, 0x18, 0x19, 0x4B, 1);
                SetDepth((20.0f));
            }
        }
    }
    if (st->help[0] != 0) {
        fn_8007CB3C(st->help, 0);
    }
}
#pragma use_lmw_stmw reset
