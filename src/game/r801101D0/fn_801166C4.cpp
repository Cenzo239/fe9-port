#include "m2c_prelude.h"
extern const f32 lbl_8036A184;

struct Model {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void SetPos(f32, f32, f32); virtual void v08();
    virtual void SetRot(f32, f32, f32);
};
struct Owner { u8 pad[0x120]; Model *model; };
extern "C" char lbl_80273DF8[];
extern "C" void fn_800DF670(Model *);
extern "C" void fn_800E4FE8(Model *, Owner *, const char *);
extern "C" void fn_801166C4(Owner *o, Model *m) {
    if (m) o->model = m;
    if (o->model) {
        o->model->SetPos(lbl_8036A184, lbl_8036A184, lbl_8036A184);
        o->model->SetRot(lbl_8036A184, lbl_8036A184, lbl_8036A184);
        fn_800DF670(o->model);
        fn_800E4FE8(o->model, o, lbl_80273DF8 + 0xf5);
    }
}
