#include "m2c_prelude.h"
#include "game/protos.h"

#pragma use_lmw_stmw on
/* wip draft (rewritten from the asm in round 32: real prototypes, Emitter/Particle struct views, FindFree/Spawn/Move/
   Draw/atan2b inlines shared with fn_801FCCA0; the sprite half-size is built as h = size; h *= 0.125f; h += 2.0f to keep
   the unfused fmuls/fadds): fn_801FD3B4. Not built; compiles with cflags_game, right size, 36/405 words differ (register
   colouring: loop counter vs particle pointer, Draw's pointer, fmuls operand order).
   Round 32 B33: EXACT with cflags_game. The spawn loop (Emit) and the per-particle update loop (MoveAll) are inlines with
   their own counter/pointer locals (fixes the counter vs particle pointer colouring), the move step is
   speed * cos(..) / 64.0f and the atan result goes through a local (t; r = t; r *= 40.743664f) for the fmuls operand order. */

f64 atan(f64 x);
f64 cos(f64 x);
f64 sin(f64 x);
void fn_80007698(u8 alpha);
void fn_80007790(f32 x0, f32 y0, f32 x1, f32 y1);
void fn_800077B0(f32 u0, f32 v0, f32 u1, f32 v1);
void fn_80009F90(void *tex, s32 arg1, u16 flags);
u32 fn_8000CD60(void);
void *fn_800C42AC(s32 size);
extern void *lbl_80368418;

typedef struct Particle {      /* 0x10 */
    f32 x;
    f32 y;
    u8 angle;                  /* 256 steps per turn */
    u8 speed;
    u8 padA;
    u8 xB;
    s16 life;
    s16 age;
} Particle;

typedef struct Emitter {
    u8 pad0[0x30];
    Particle *parts;           /* 0x400 of them */
    f32 x;
    f32 y;
    f32 px;
    f32 py;
    s16 phaseX;
    s16 phaseY;
    s8 stepX;
    s8 stepY;
    u8 debug;
    u8 rate;
    s8 speedMin;
    s8 speedRange;
    s8 turnMin;
    s8 turnRange;
} Emitter;

static inline Particle *FindFree(Emitter *o) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        if (o->parts[i].life == 0) {
            return &o->parts[i];
        }
    }
    return NULL;
}

static inline void Move(Emitter *o, s32 i) {
    Particle *p = &o->parts[i];
    if (p->life != 0) {
        f32 vx;
        f32 vy;
        p->age++;
        p->life--;
        vx = p->speed * (f32)cos(0.024543693f * p->angle) / 64.0f;
        vy = p->speed * (f32)sin(0.024543693f * p->angle) / 64.0f;
        p->x += vx;
        p->y += vy;
        p->angle += (s8)(fn_8000CD60() % 9 - 4);
        if (p->x < -64.0f || p->x > 608.0f) {
            p->life = 0;
        }
        if (p->y < -64.0f || p->y > 448.0f) {
            p->life = 0;
        }
    }
}

static inline void Spawn(Particle *p, f32 x, f32 y, u8 angle, u8 speed) {
    p->x = x;
    p->y = y;
    p->angle = angle;
    p->speed = speed;
}

static inline void Draw(Emitter *o, s32 i) {
    Particle *p = &o->parts[i];
    if (p->life != 0) {
        s32 size;
        f32 h;
        s16 alpha;
        fn_8000A258();
        fn_80009D74(0.0f, 0.0f, 898.0f, 1.0f);
        fn_80009F90(lbl_80368418, 10, 0x20);
        fn_8000A248();
        fn_80007898(1);
        size = p->speed < p->life ? p->speed : p->life;
        h = size;
        h *= 0.125f;
        h += 2.0f;
        fn_80007790(p->x - h, p->y - h, p->x + h, p->y + h);
        fn_800077B0(0.0f, 0.0f, 1.0f, 1.0f);
        alpha = p->age - 60;
        if (alpha > 0xFF) {
            alpha = 0xFF;
        }
        if (alpha < 0) {
            alpha = 0;
        }
        fn_80007698(alpha);
        fn_80007884();
    }
}

static inline f32 atan2b(f32 y, f32 x) {
    f32 t = atan(y / x);
    f32 r = t;
    r *= 40.743664f;
    if (x < 0.0f) {
        r += 128.0f;
    }
    return r;
}

static inline void Emit(Emitter *o, f32 ang) {
    s32 i;
    Particle *p;
    s16 life;
    u8 speed;
    for (i = 0; i < o->rate; i++) {
        p = FindFree(o);
        if (p == NULL) {
            break;
        }
        life = fn_8000CD60() % 200 + 400;
        speed = o->speedMin + fn_8000CD60() % o->speedRange;
        Spawn(p, o->x, o->y, ang, speed);
        p->xB = fn_8000CD60();
        p->life = life;
        p->age = 0;
    }
}

static inline void MoveAll(Emitter *o) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        if (o->parts[i].life != 0) {
            Move(o, i);
            Draw(o, i);
        }
    }
}

void fn_801FD3B4(Emitter *o) {
    f32 c;
    f32 ang;
    f32 s;
    f32 dx;
    f32 a;
    o->px = o->x;
    o->py = o->y;
    o->x = 296.0f * (f32)cos(0.0003834952f * o->phaseX) + 304.0f;
    o->y = 216.0f * (f32)sin(0.0003834952f * o->phaseY) + 224.0f;
    o->phaseX += o->stepX;
    o->phaseY += o->stepY;
    if (o->phaseX >= 0x4000) {
        o->phaseX -= 0x4000;
    }
    if (o->phaseY >= 0x4000) {
        o->phaseY -= 0x4000;
    }
    dx = o->x - o->px;
    ang = atan2b(o->y - o->py, dx);
    Emit(o, ang);
    if (o->debug) {
        a = 0.024543693f * ang;
        c = cos(a);
        s = sin(a);
        fn_8000A258();
        fn_80009D74(0.0f, 0.0f, 300.0f, 1.0f);
        fn_8000A174(0, 0);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8(o->x - 4.0f, o->y - 4.0f, 8.0f, 8.0f);
        fn_800076AC(0xFF, 0, 0, 0xFF);
        fn_80007884();
        fn_80007898(4);
        fn_800077D8(o->x, o->y, 32.0f * c, 32.0f * s);
        fn_800076AC(0xFF, 0xFF, 0, 0xFF);
        fn_80007884();
    }
    MoveAll(o);
}
#pragma use_lmw_stmw reset
