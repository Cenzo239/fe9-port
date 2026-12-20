#include "m2c_prelude.h"
extern const f32 lbl_8036A184;

#pragma use_lmw_stmw on
#include "fe_string.h"
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_4E "no"
#define S_51 "eff"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373\000\000EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW";
    *p = S_4E;
    *p = S_51;
}
struct Vec { f32 x, y, z; Vec() { x = y = z = lbl_8036A184; }
#if TARGET_PC /* MWCC passes structs by value through a pointer to a copy; a user copy ctor makes
                 clang do the same (not HFA in s-registers), matching the callee's f32 * params */
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
#endif
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct Effect { u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void SetScale(f32, f32, f32);
};
struct Mgr {
    u8 pad[0x10];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Add(Effect *);
};
struct Obj {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual Vec GetPosN(bool); virtual Vec GetPos();
    u8 pad2[0x8]; f32 x4c; u8 pad3[0x5c]; Mgr *xac;
};
extern "C" {
void *fn_800C42D8(u32);
Vec fn_800DBB74(Obj *);
Effect *fn_80151D50(Effect *, Mgr *, const String &, const String &, Vec, Vec, s32);
}
struct Glob { u8 pad[0x104]; f32 x104, x108, x10c; };
extern "C" {
extern Glob *lbl_80368278;
u32 strlen(const char *);
s32 fn_800C9400(const String *, s32, s32, const char *, u32);
void fn_80151894(Effect *);
}
static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
extern "C" void fn_80111AE8(Obj *o, const String &name, u8 flag) {
    Vec pos;
    if (Cmp(&name, S_4E) != 0) {
        Effect *p;
        pos = o->GetPosN(0);
        pos.y = lbl_8036A184;
        ((p = (Effect *)fn_800C42D8(0xc8)) && (p = fn_80151D50(p, o->xac, String(S_51), name, pos, fn_800DBB74(o), 0)));
        p->SetScale(lbl_80368278->x104, lbl_80368278->x108, lbl_80368278->x10c);
        if (flag) fn_80151894(p);
        o->xac->Add(p);
    }
}
#pragma use_lmw_stmw reset
