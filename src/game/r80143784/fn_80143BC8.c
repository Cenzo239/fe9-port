#include "m2c_prelude.h"

/* Screen position of the current entry: the point (x88, y8A + (a64[i] - a4E[i]) * 32) of `obj`,
   i = GetIndex(), mapped by fn_8013F748 into *out. The point is a temporary passed by const
   reference (built straight into its stack slot); the result is copied out as a word. */

#pragma cplusplus on

typedef struct Vec2s {
    s16 x, y;
    Vec2s(s16 a, s16 b) : x(a), y(b) {}
} Vec2s;

struct PosBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual s32 GetIndex(); /* vtable +0x30 */
};

struct PosObj : PosBase {
    u8 pad4[0x4E - 4];
    s16 a4E[11];
    s16 a64[18];
    s16 x88;
    s16 y8A;
};

extern "C" s32 *fn_8013F748(void *obj, s32 *out, const Vec2s &in);

extern "C" void fn_80143BC8(s32 *out, PosObj *obj) {
    s32 tmp;
    s32 i = obj->GetIndex();
    *out = *fn_8013F748(obj, &tmp, Vec2s(obj->x88, (s16)(obj->a64[i] - obj->a4E[i]) * 32 + obj->y8A));
}
