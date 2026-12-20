/* wip draft (hand, from the m2c draft and the asm): fn_801136EC. Not built. */
#include "m2c_prelude.h"

/* Position of a unit's named model node (string 0x45B of lbl_80273DF8), returned by value
   (hidden result pointer in r3; the C callers in fepor declare it as `void (f32 *out, void *unit)`,
   the same ABI). The fallback passes the result pointer straight on to the virtual, so the
   original returns a Vec here; an out-pointer version copies through a temporary. Falls back to the unit's virtual at vtable +0x38 when the
   node does not exist, and to (c, c, c) when the node's x is outside (lo, hi). */
struct Vec {
    f32 x, y, z;
    Vec() {}
    Vec(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
};

struct UnitData {
    u8 x00[0x40];
};

struct Unit : UnitData {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual Vec GetPosition(s32 mode); /* vtable +0x38 */
};

extern "C" void fn_80060F70(s32 model, s32 node, Vec *out);
extern "C" s32 fn_800E4F0C(Unit *unit, const char *name);
extern "C" char lbl_80273DF8[];
extern "C" f32 lbl_8036A184;
extern "C" f32 lbl_8036A1B4;
extern "C" f32 lbl_8036A1B8;

#if TARGET_PC
/* MWCC returns the Vec through a hidden first argument: callers (fn_800D06BC) call
   fn(&v, unit), and the vtable +0x38 functions take (Vec *, unit, mode) */
extern "C" void fn_801136EC(Vec *ret, Unit *unit) {
    Vec v;
    f32 x, y, z;
    s32 node = fn_800E4F0C(unit, lbl_80273DF8 + 0x45B);
    if (node == -1) {
        ((void (*)(Vec *, Unit *, s32))fe9_vslot(*(u32 *)((u8 *)unit + 0x40), 0x38))(ret, unit, 0);
        return;
    }
    fn_80060F70(*(s32 *)((u8 *)unit + 0xE0), node, &v);
    x = v.x;
    if (x > lbl_8036A1B4 && x < lbl_8036A1B8) {
        y = v.y;
        z = v.z;
    } else {
        z = lbl_8036A184;
        y = z;
        x = z;
    }
    ret->x = x; ret->y = y; ret->z = z;
}
#else
extern "C" Vec fn_801136EC(Unit *unit) {
    Vec v;
    Vec r;
    s32 node = fn_800E4F0C(unit, lbl_80273DF8 + 0x45B);
    if (node == -1) {
        return unit->GetPosition(0);
    }
    fn_80060F70(*(s32 *)((u8 *)unit + 0xE0), node, &v);
    if (v.x > lbl_8036A1B4 && v.x < lbl_8036A1B8) {
        r.x = v.x;
        r.z = v.z;
        r.y = v.y;
    } else {
        r.x = r.y = r.z = lbl_8036A184;
    }
    return r;
}
#endif
