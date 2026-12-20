#include "m2c_prelude.h"
extern const f32 lbl_803692E0;
extern const f32 lbl_803692F8;

struct Base0 { s32 x0; };
struct Obj : Base0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual f32 v25();
};
struct Win { u8 pad[0x2d]; u8 x2d, x2e; u8 pad2; s16 x30, x32; u8 pad3[8]; Obj *obj; };
enum { ALPHA_DIM = 0x58, ALPHA_FULL = 0x80 };
extern "C" void fn_8000A258(void);
extern "C" void fn_8000A248(void);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" f32 fn_80023EE0(Win *);
extern "C" void fn_80009B8C(s32);
extern "C" void fn_80009B80(u8);
extern "C" void fn_8006F710(void *a, Win *w) {
    u8 idle;
    fn_8000A258();
    fn_80009D74(w->x30, w->x32, w->obj->v25(), lbl_803692E0);
    fn_80009B8C(lbl_803692F8 * fn_80023EE0(w));
    idle = 0;
    if (!w->x2d && !w->x2e) idle = 1;
    fn_80009B80(idle ? ALPHA_FULL : ALPHA_DIM);
    fn_8000A248();
}
