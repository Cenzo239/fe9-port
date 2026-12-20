#include "m2c_prelude.h"

struct Txt { u8 pad[0x41]; u8 x41; };
struct Obj { u8 pad[0x48]; Txt *x48[4]; void *x58; u16 x5c; u8 x5e; u8 pad2[6]; u8 x65; };
struct Self { u8 pad[0x18]; Obj *x18; u8 pad2[0x14]; u8 x30[4]; };
extern "C" {
extern u32 lbl_80367110;
u8 **fn_8007C3BC(void *);
Txt *fn_8007BC3C(void *, s32, s32, s32, Obj *);
s32 fn_80109B24(void *);
void fn_80079300(Txt *, u8);
void fn_800791F0(Txt *, Obj *);
void fn_80120F94(void);
}
static inline bool IsL(u8 *q) {
    bool b = false;
    if ((s8)q[3] == (s8)q[5] && (s32)q[4] == 0x4c) b = true;
    return b;
}
static inline void SetSel(Obj *o, s32 v) {
    if ((s8)o->x5e != v) {
        o->x65 = o->x5e;
        o->x5e = v;
        fn_80120F94();
    }
}
static inline s32 Pal(Obj *o) {
    if (o->x58 && (u8)fn_80109B24(o->x58) && (u8)fn_80109B24(o->x58) != 0xff) return fn_80109B24(o->x58);
    return 0xff;
}
extern "C" void fn_8011D2AC(Self *s) {
    Obj *o = s->x18;
    s32 i;
    void *txt = s->x30;
    for (i = 0; i < 4; i++) {
        if (o->x48[i] == 0) {
            if (lbl_80367110 & 3) o->x5c = 0x180;
            if (!IsL(*fn_8007C3BC(txt))) o->x5c |= 0x4000;
            o->x48[i] = fn_8007BC3C(txt, 0, 0, o->x5c, o);
            o->x5c = 0x82;
            o->x48[i]->x41 = Pal(o) - 0x4d;
            fn_80079300(o->x48[i], o->x5e);
            if (!(lbl_80367110 & 3)) fn_800791F0(o->x48[i], o);
            SetSel(o, (s8)o->x5e);
            break;
        }
    }
}
