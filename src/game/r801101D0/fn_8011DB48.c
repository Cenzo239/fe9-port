#include "m2c_prelude.h"

extern u8 lbl_8028FE50[];
extern void *lbl_80367A5C;
typedef struct { u8 pad[0x30]; void *x30; void *x34[4]; void *x44; void *x48[4]; void *x58; u8 pad2[7]; u8 x63; u8 pad3[4]; s16 x68; } Obj;
typedef struct { u8 pad[0x6a]; u8 x6a, x6b; } Win;
typedef struct { u8 pad[8]; void *x8; void *xc; void *x10; s16 x14, x16, x18, x1a, x1c; u8 x1e, x1f, x20, x21, x22, x23, x24, x25; } Cfg;
Obj *fn_8000C0C0(void *);
void *fn_80122998(Obj *);
Win *fn_80122CE0(void *);
void fn_80122E34(Win *, void *);
void fn_80122E28(Win *, s32, s32);
void fn_80122E10(Win *, s32);
void fn_80122E04(Win *, s32, s32);
void fn_80122E20(Win *, s32);
void fn_80122E18(Win *, s32);
void fn_80122DFC(Win *, s32);
void fn_80122DEC(Win *, void *, s32, s32);
void *fn_80109180(void *, Obj *);
void fn_80109C80(void *, s32);
static inline Win *New(Obj *o) { Win *w = NULL; s32 i;
    for (i = 0; i < 4; i++) {
        if (o->x34[i] == NULL) {
            o->x34[i] = fn_80122998(o);
            w = fn_80122CE0(o->x34[i]);
            o->x44 = o->x34[i];
            break;
        }
    }
    return w; }
void fn_8011DB48(Cfg *c) {
    Obj *o = fn_8000C0C0(lbl_8028FE50);
    Win *w = New(o);
    fn_80122E34(w, c->x8);
    fn_80122E28(w, c->x14, c->x16);
    fn_80122E10(w, c->x1c);
    fn_80122E04(w, c->x1e, c->x1f);
    fn_80122E20(w, c->x20);
    fn_80122E18(w, c->x21);
    fn_80122DFC(w, c->x22);
    w->x6a = c->x23;
    fn_80122DEC(w, c->x10, c->x18, c->x1a);
    w->x6b = c->x25;
    lbl_80367A5C = c->xc;
    o->x63 = c->x24 != 0;
    if (c->x24 == 0 && c->xc != NULL) {
        fn_80109C80(fn_80109180(c->xc, o), (u8)o->x68);
    }
}
