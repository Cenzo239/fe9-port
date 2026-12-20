#include "m2c_prelude.h"

#pragma cplusplus on
#include "fe_string.h"

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct EffectObj {
    u8 pad0[0x40];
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
    virtual void v10();
    virtual void setScale(f32 x, f32 y, f32 z); /* 0x34 */
    virtual Vec3 getPos(s32);                   /* 0x38 */
};

struct SceneObj {
    u8 pad0[0x10];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void addChild(EffectObj *); /* 0x1C */
};

struct ActorObj {
    u8 pad0[0x40];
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
    virtual void v10();
    virtual void v11();
    virtual Vec3 getPos(bool); /* 0x38 */
    u8 pad44[0xAC - 0x44];
    SceneObj *scene;
    String name;
    u8 padBC[0x1CC - 0xBC];
    s32 terrain;
};

struct GlobalScale {
    u8 pad0[0x104];
    f32 x;
    f32 y;
    f32 z;
};

extern "C" {
u32 strlen(const char *);
void *fn_800C42D8(u32);
s32 fn_800C9400(String *, u32, u32, const char *, u32);
String *fn_800C96F8(String *, const char *, u32);
Vec3 fn_800DBB74(ActorObj *);
void fn_80151894(EffectObj *);
#if TARGET_PC /* MWCC ABI on the host: the Vec3 arguments by reference (the definition takes f32 *) */
EffectObj *fn_80151D50(EffectObj *, SceneObj *, const String *, const String *, const Vec3 &, const Vec3 &, s32);
#else
EffectObj *fn_80151D50(EffectObj *, SceneObj *, const String *, const String *, Vec3, Vec3, s32);
#endif
extern GlobalScale *lbl_80368278;
}

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_4E "no"
#define S_51 "eff"
#define S_109 "amr1"
#define S_10E "amr2"
#define S_113 "gen1"
#define S_118 "gen2"
#define S_11D "geb1"
#define S_122 "EID_CLOUDOFDUST3"
#define S_133 "EID_WATERSPLASH4"
#define S_144 "EID_CLOUDOFSNOW3"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373\000\000EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW";
    *p = S_4E;
    *p = S_51;
    *p = "EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5\000l_hand\000r_hand\000_\000\221\226\202\350\000flash";
    *p = S_109;
    *p = S_10E;
    *p = S_113;
    *p = S_118;
    *p = S_11D;
    *p = S_122;
    *p = S_133;
    *p = S_144;
}

static inline bool StrEq(String &s, const char *lit) {
    u32 n = strlen(lit);
    return fn_800C9400(&s, 0, s.size, lit, n) == 0;
}

static inline void StrAssign(String &s, const char *lit) {
    fn_800C96F8(&s, lit, strlen(lit));
}

static inline void SpawnEffect_80111740(ActorObj *self, String &effName) {
    Vec3 pos;
    pos.x = pos.y = pos.z = 0.0f;
    if (!StrEq(effName, S_4E)) {
        pos = self->getPos(false);
        pos.y = 0.0f;
        EffectObj *obj;
#if TARGET_PC /* clang: no address of a temporary; the String lives to the end of the block */
        String kind(S_51);
        Vec3 dir = fn_800DBB74(self);
        obj = ((obj = (EffectObj *)fn_800C42D8(0xC8)) &&
               (obj = fn_80151D50(obj, self->scene, &kind, &effName, pos, dir, 0)),
               obj);
#else
        obj = ((obj = (EffectObj *)fn_800C42D8(0xC8)) &&
               (obj = fn_80151D50(obj, self->scene, &String(S_51), &effName, pos, fn_800DBB74(self), 0)),
               obj);
#endif
        obj->setScale(lbl_80368278->x, lbl_80368278->y, lbl_80368278->z);
        fn_80151894(obj);
        self->scene->addChild(obj);
    }
}

extern "C" void fn_80111740(ActorObj *self) {
    String effName;

    if (StrEq(self->name, S_109) || StrEq(self->name, S_10E) ||
        StrEq(self->name, S_113) || StrEq(self->name, S_118) ||
        StrEq(self->name, S_11D)) {
        return;
    }

    switch (self->terrain) {
    case 1:
        fn_800C96F8(&effName, S_122, strlen(S_122));
        break;
    case 2:
        fn_800C96F8(&effName, S_133, strlen(S_133));
        break;
    case 3:
        fn_800C96F8(&effName, S_144, strlen(S_144));
        break;
    default:
        return;
    }

    SpawnEffect_80111740(self, effName);
}

#pragma cplusplus reset
