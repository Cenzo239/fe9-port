#include "m2c_prelude.h"

struct Base0 { s32 x0; };
struct Inner : Base0 { virtual void w00(); virtual void w01(); virtual void w02(); virtual void w03(); virtual void w04(); virtual void w05(); virtual void w06(); virtual void w07(); virtual void w08(); virtual void w09(); virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17(); virtual void w18(); virtual void w19(); virtual s16 w20(); };
struct Obj : Base0 { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); };
struct Arg { u8 pad[0x3c]; Inner *x3c; u8 pad2[0x20]; s8 x60; };
extern "C" {
void fn_8008C1D8(s32, s32, s32, s32, s32);
void fn_8011B580(Obj *o, Arg *a) {
    s32 n = a->x60;
#if TARGET_PC /* slot 29 (window draw, fn_80071F5C ...) reads the window in r4: pass it */
    fe9_vcall<void>((void *)o, 0x4, 0x7C, (void *)a);
#else
    o->v29();
#endif
    fn_8008C1D8(0, 0, 0, n * a->x3c->w20() + 0x20, 2);
}
}
