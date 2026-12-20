#include "m2c_prelude.h"



struct Base0 { s32 x0; };
struct Obj : Base0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual s16 v18(); virtual s16 v19(); virtual s16 v20(); virtual s16 v21();
};
extern "C" s16 fn_800722DC(Obj *o) { return 0xe0 - o->v19() / 2; }
