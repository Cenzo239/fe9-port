#include "m2c_prelude.h"
extern const f32 lbl_8036BAD8;
extern const f32 lbl_8036BADC;

/* strings of other functions in this translation unit (pool padding, see docs/MATCHING.md) */
static const char *StringPoolPad_80281EC8(void) { return "E_S2D\000E_C2D\000E_Sand"; }
typedef struct { u8 pad[0x34]; s16 x34, x36; u8 x38, x39; u8 pad2[4]; s16 x3e, x40; u8 x42, x43; f32 x44; } ScrollObj;
extern u8 lbl_8029B5B0[];
extern u8 lbl_80368418[8];
ScrollObj *fn_8000CAF0(void *, void *);
void fn_8006EEFC(void *, const char *);
void fn_801FC634(void *parent, f32 t) {
    ScrollObj *o;
    if (parent == 0) parent = (void *)3;
    o = fn_8000CAF0(lbl_8029B5B0, parent);
    if (t <= lbl_8036BADC) t = lbl_8036BAD8;
    o->x44 = t;
    o->x34 = -2;
    o->x36 = 0;
    o->x38 = 0;
    o->x39 = 69;
    o->x3e = -6;
    o->x40 = 0;
    o->x42 = 0;
    o->x43 = 85;
    fn_8006EEFC(lbl_80368418, "zmap/common.tpl");
}

/* strings of other functions in this translation unit (pool padding, see docs/MATCHING.md) */
void fn_801FC6E0(void *parent, f32 t) {
    ScrollObj *o;
    if (parent == 0) parent = (void *)3;
    o = fn_8000CAF0(lbl_8029B5B0, parent);
    if (t <= lbl_8036BADC) t = lbl_8036BAD8;
    o->x44 = t;
    o->x34 = -16;
    o->x36 = 0;
    o->x38 = 16;
    o->x39 = 32;
    o->x3e = -44;
    o->x40 = 0;
    o->x42 = 32;
    o->x43 = 64;
    fn_8006EEFC(lbl_80368418, "zmap/common.tpl");
}
