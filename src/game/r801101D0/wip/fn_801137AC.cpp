/* wip draft (hand, from the m2c draft and the asm): fn_801137AC. Not built. */
#include "m2c_prelude.h"

/* Position of a unit's named model node (string 0x45F of lbl_80273DF8), written to *out:
   (c, c, c) when the node's x is outside (lo, hi), else (x, c, z); y is the node's y when the
   unit's 0x19C is set or `withY` is non-zero. */
struct Vec {
    f32 x, y, z;
    Vec() {}
    Vec(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
};

struct Unit;
extern "C" void fn_80060F70(s32 model, s32 node, Vec *out);
extern "C" s32 fn_800E4F0C(Unit *unit, const char *name);
extern "C" char lbl_80273DF8[];
extern "C" f32 lbl_8036A184;
extern "C" f32 lbl_8036A1B4;
extern "C" f32 lbl_8036A1B8;

extern "C" void fn_801137AC(Vec *out, Unit *unit, u8 withY) {
    Vec v;
    Vec r;
    s32 node = fn_800E4F0C(unit, lbl_80273DF8 + 0x45F);
    fn_80060F70(*(s32 *)((u8 *)unit + 0xE0), node, &v);
    if (v.x > lbl_8036A1B4 && v.x < lbl_8036A1B8) {
        r.x = v.x;
        r.z = v.z;
        r.y = lbl_8036A184;
    } else {
        r.x = r.y = r.z = lbl_8036A184;
    }
    if (*(s32 *)((u8 *)unit + 0x19C) != 0 || withY) {
        r.y = v.y;
    }
    *out = r;
}
