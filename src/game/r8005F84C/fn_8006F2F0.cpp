#include "m2c_prelude.h"

struct Base0 { s32 x0; };
struct Obj : Base0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual s16 v18(); virtual s16 v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
};
extern "C" void fn_8008B09C(s32, s32, s32, s32);
#if TARGET_PC
extern "C" void fn_8006F2F0(Obj *o, void *fe9_r4) {
#else
extern "C" void fn_8006F2F0(Obj *o) {
#endif
#if TARGET_PC /* r4 (the caller's second argument) passes through to this virtual (asm: r4 untouched before the bctrl; the callee reads it); a call without it leaves x1 garbage on the host (monkey campaign 9) */
    fe9_vcall<void>((void *)o, 0x4, 0x7C, fe9_r4);
#else
    o->v29();
#endif
    fn_8008B09C(0, 0, o->v18(), o->v19());
}
