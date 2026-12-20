#include "m2c_prelude.h"

struct Tag {};
struct Elem { s32 a, b, c; };
struct Vec { s32 x0; s32 n; Elem *data; };
extern "C" void fn_800CA91C(Vec *);
extern "C" void fn_800DD598(Vec *, Elem *, Elem *, Tag);
struct Obj { u8 pad[0xac]; Vec xac; u8 pad2[4]; s32 xbc; };
extern "C" void fn_8011CA3C(Obj *o, Vec *v) {
    Vec *d;
    fn_800CA91C(&o->xac);
    o->xbc = 0;
    d = &o->xac;
    if (d != v) {
        Tag t;
        fn_800DD598(d, v->data, v->data + v->n, t);
    }
}
