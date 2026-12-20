#include "m2c_prelude.h"
extern const f32 lbl_80369224;
extern const f32 lbl_80369228;

typedef struct { u8 pad[4]; f32 a, b, c, d, e, f; } S;
extern S *lbl_803672F8;
void fn_80068070(f32 a, f32 b, f32 c, f32 d) {
    lbl_803672F8->a = a;
    lbl_803672F8->b = b;
    lbl_803672F8->c = c;
    lbl_803672F8->d = d;
    lbl_803672F8->e = lbl_80369228;
    lbl_803672F8->f = lbl_80369224;
}
