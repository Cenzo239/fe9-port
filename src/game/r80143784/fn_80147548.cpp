#include "m2c_prelude.h"

struct Vec3 { f32 x, y, z; };
extern "C" s32 fn_80147578(void *, f32, f32, f32, s32);
#if TARGET_PC /* MWCC ABI: the Vec3 argument by reference (callers pass a pointer) */
extern "C" s32 fn_80147548(void *self, const Vec3 *vp, s32 n)
#else
extern "C" s32 fn_80147548(void *self, Vec3 v, s32 n)
#endif
{
#if TARGET_PC
    const Vec3 &v = *vp;
#endif
    return fn_80147578(self, v.x, v.y, v.z, n);
}
