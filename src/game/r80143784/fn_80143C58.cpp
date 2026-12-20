#include "m2c_prelude.h"

struct Obj { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual s32 v10(); u8 pad[0x60]; s16 x64[1]; };
extern "C" s16 fn_80143C58(Obj *o) { s16 r = o->x64[o->v10()]; return r; }
