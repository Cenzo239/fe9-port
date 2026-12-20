#include "m2c_prelude.h"

struct Win { u8 pad[0x68]; u8 x68; u8 pad2[2]; u8 x6b; };
struct P3 { s16 x, y, z; };
struct Obj { u8 pad[0x30]; void *x30; Win *w[4]; Win *x44; };
extern "C" {
extern char lbl_80274BB0[];
extern P3 lbl_80312060[];
s32 fn_801208BC(void *, u8);
void fn_80108BD0(const char *, s32, s32, s32);
void fn_80122DD0(Win *, s16, s32);
void fn_80122E28(Win *, s16, s32);
void fn_801222A4(Win *, Obj *);
}
static inline void Case0(Obj *o, s32 v) {
    if (o->w[0] && o->w[0]->x6b) {
        if (v < 0x170) v = 0x170;
        if (v > 0x230) v = 0x230;
        fn_80108BD0(lbl_80274BB0 + 0xd6, 0x18, 0x14, v);
        if (o->w[0]) fn_80122DD0(o->w[0], v - 0x40, 0x7c);
    }
}
static inline void Case1(Obj *o, s32 v) {
    if (o->w[1] && o->w[1]->x6b) {
        if (v < 0x170) v = 0x170;
        if (v > 0x230) v = 0x230;
        fn_80108BD0(lbl_80274BB0 + 0xdf, 0x248 - v, 0x13c, v);
        fn_80122E28(o->w[1], 0x278 - v, 0x14c);
        if (o->w[1]) fn_80122DD0(o->w[1], 0x288 - v, 0x1a4);
    }
}
static inline void Case2(Obj *o, s32 v) {
    if (o->w[2] && o->w[2]->x6b) {
        s32 d = 0x60;
        if (v < 0x170) v = 0x170;
        if (v > 0x230) v = 0x230;
        if (v + 0x60 > 0x230) d = 0x230 - v;
        fn_80108BD0(lbl_80274BB0 + 0xe8, d + 0x18, 0xa0, v);
        fn_80122E28(o->w[2], d + 0xc0, 0xb0);
        lbl_80312060[2].x = d + 0x70;
        lbl_80312060[2].y = 0x10f;
        lbl_80312060[2].z = 1;
        if (o->w[2]) fn_80122DD0(o->w[2], d + v - 0x40, 0x108);
    }
}
static inline void Case3(Obj *o, s32 v) {
    if (o->w[3] && o->w[3]->x6b) {
        s32 d = 0x60;
        if (v < 0x170) v = 0x170;
        if (v > 0x230) v = 0x230;
        if (v + 0x60 > 0x230) d = 0x230 - v;
        fn_80108BD0(lbl_80274BB0 + 0xf1, 0x248 - v - d, 0xb4, v);
        fn_80122E28(o->w[3], 0x278 - v - d, 0xc4);
        lbl_80312060[3].x = 0x1f0 - d;
        lbl_80312060[3].y = 0x123;
        lbl_80312060[3].z = 0;
        if (o->w[3]) fn_80122DD0(o->w[3], 0x288 - v - d, 0x11c);
    }
}
extern "C" s32 fn_8011FFE0(Obj *o, u8 k0) {
    s32 k = k0;
    o->x44 = o->w[k0];
    if (o->x44 && o->x44->x68 == 0) {
        s32 v = fn_801208BC(o->x30, k) + 0xe0;
        switch (k) {
        case 0: Case0(o, v); break;
        case 1: Case1(o, v); break;
        case 2: Case2(o, v); break;
        case 3: Case3(o, v); break;
        }
        fn_801222A4(o->x44, o);
        return 1;
    }
    return 0;
}
