#include "m2c_prelude.h"

struct Base0 { s32 x0; };
struct Obj : Base0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual f32 v25();
};
extern "C" void fn_8000A258(void);
extern "C" void fn_8000A248(void);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" void fn_8008B464(void *, s32, s32);
extern "C" void fn_80071740(f32 x, f32 y, Obj *o, void *b) {
    fn_8000A258();
    fn_80009D74(0.0f, 0.0f, o->v25(), 1.0f);
    fn_8000A248();
    fn_8008B464(b, x, y);
}
