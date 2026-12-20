// Cut from fepor-decomp unit auto__text_801101D0.c (tools/cut_fepor.py).
/* Functions from 0x801101D0 to 0x80120CC0, found by decomp-toolkit. */
#include "common.h"
#include "actor.h"
static inline u8 Ui_IsTargetTile(s8 x, s8 y)
{
    extern u8 lbl_802CA518[], lbl_802B14E4[], lbl_802EF4E0[];
    void *fn_8002F658(void *, s32);
    u8 selected = 0;
    u8 id = lbl_802CA518[x + (y << 6) + 0xD];
    s32 i;
    u8 *unit;
    u8 *entry;
    if (id) {
        unit = id ? lbl_802B14E4 + (id - 1) * 0x280 : 0;
        if (*(u32 *)(unit + 0x1A0) & 0x20000) return 0;
    }
    for (i = 0; i < *(s32 *)lbl_802EF4E0; i++) {
        entry = fn_8002F658(lbl_802EF4E0, i);
        if (x == (s8)entry[0] && y == (s8)entry[1]) {
            selected = 1;
            break;
        }
    }
    return selected;
}
static inline u8 Ui_InputLocked(u32 flags) { u8 locked = 0; if ((flags & 0x10) && !(flags & 0x20)) locked = 1; return locked; }


static inline u8 ClearUnitSelections(void *cur)
{
    u8 changed = 0;
    void *next;
    u32 flags;
    while (cur != NULL) {
        flags = *(u32 *)((u8 *)cur + 0x1A0);
        next = *(void **)((u8 *)cur + 0x184);
        if (flags & 0x800) {
            changed = 1;
            *(u32 *)((u8 *)cur + 0x1A0) = flags & ~0x800;
        }
        cur = next;
    }
    return changed;
}
extern u8 lbl_8032FE24[];
extern u16 lbl_80273DF8[];
extern u16 lbl_80296128[];


typedef struct String {
    u32 size;
    u32 cap;
    char *data;
} String;

typedef struct Fn80116F84Args {
    s32 a;
    s32 b;
    s32 c;
} Fn80116F84Args;

extern f32 lbl_8036A1DC;
extern f32 lbl_8036A1A4;
extern f32 lbl_8036A1C8;
extern u16 lbl_8028F6C8[];
void fn_800C9ABC(void *, char *, void *);
void fn_800C9A60(void *, s32);
void fn_800E6418(void *, s32, void *, s32, s32, void *);
void fn_800D6878(void *, void *, void *);
void fn_800C96F8(void *, char *, u32);
s32 fn_800C9400(void *, s32, void *, char *, s32);



void fn_800C9A60(void *, s32);
s32 fn_800D5948(void *, char *, s32, s32);
u8 fn_800E56C4(void *);
void fn_80113298(void *, void *, s32, s32, s32);
void fn_801134EC(void *, void *, void *);
void fn_800C9758(void *, void *, s32, s32);
void *fn_800C93EC(void *);
extern u16 lbl_80367A58;

extern s32 lbl_80367110;

extern s32 lbl_80330708[];
extern f32 lbl_8036A184;
extern f32 lbl_8036A1BC;
extern f32 lbl_8036A1B0;
extern f64 lbl_8036A198;
extern f32 lbl_8036A1D8;
void fn_8005FEE8(void *, f32);
void fn_800608AC(void *);
void PSMTXRotRad(void *, s32, void *, f32, f32);
void PSMTXMultVec(void *, void *, void *);
#define VCALL(ptr, offset) (((void(**)(void *, void *))((u8*)(ptr) + (offset)))[0])

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    void *unkC;
    void *unk10;
    void *unk14;
    void *unk18;
    void *unk1C;
    void *unk20;
    void *unk24;
    void *unk28;
    void *unk2C;
    void *unk30;
    void *unk34;
    void *unk38;
    void *unk3C;
    void *unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    /* ... (more fields if needed)*/
} UnitStruct;

extern u8 lbl_8028FDB0[];
extern u8 lbl_80292230[];
extern u8 lbl_802921E0[];

extern f32 lbl_8036A1E8;
extern f32 lbl_8036A1F8;

extern u8 lbl_80367A48;

void fn_801101D0(void *arg0, s32 arg1);


u8 fn_80110220(void *arg0);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_80110228(void *arg0);
#pragma pop

#pragma cplusplus on
#pragma push
#pragma optimization_level 4
extern "C" void fn_80111740(void *self);
#pragma pop
#pragma use_lmw_stmw on
#pragma optimization_level 3
#pragma cplusplus on
extern "C" void fn_80111AE8(void *self, String *name, u8 doSomething);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
extern "C" void fn_80111C8C(void *arg0, void *arg1);
#pragma cplusplus reset
#pragma optimization_level reset
#pragma use_lmw_stmw reset
#pragma opt_common_subs off

extern "C" void fn_801126A4(void *arg0, s32 arg1, s32 arg2);
#pragma opt_common_subs reset
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Parse actor XML at path into self: string-map entries, scalars, then apply defaults. */
void fn_80112824(void *arg0, void *arg1) {
    void *fn_800C42D8(s32);
    void fn_800C8CB4(String *, void *);
    void fn_800C8D58(char *, void *);
    void fn_800C8DCC(void *, void *, String *);
    void fn_800C8EFC(void *);
    void fn_800C9120(void *, s32);
    void *fn_800C91EC(void *, void *, String *);
    void fn_800C96F8(String *, char *, u32);
    void fn_800C9758(String *, String *, s32, s32);
    void fn_800C9A60(String *, s32);
    void fn_800C9ABC(String *, char *, void *);
    void *fn_800D59CC(void *, String *);
    u32 strlen(char *);
    extern void *lbl_80368278;
    extern f32 lbl_8036A1A0;

    char sp33C[0x20];
    char sp31C[0x20];
    char sp2FC[0x20];
    char sp2DC[0x20];
    char sp2BC[0x20];
    char sp29C[0x20];
    char sp27C[0x20];
    char sp25C[0x20];
    char sp23C[0x20];
    char sp21C[0x20];
    char sp1FC[0x20];
    char sp1DC[0x20];
    char sp1BC[0x20];
    char sp19C[0x20];
    char sp17C[0x20];
    char sp15C[0x20];
    char sp13C[0x20];
    String str130;
    String str124;
    String sp118;
    String sp10C;
    String sp100;
    String spF4;
    String spE8;
    String spDC;
    String spD0;
    String spC4;
    String spB8;
    String spAC;
    String spA0;
    String sp94;
    String sp88;
    String sp7C;
    String sp70;
    String sp64;
    String sp58;
    String sp4C;
    void *sc48;
    void *sc44;
    void *sc40;
    void *sc3C;
    void *sc38;
    void *sc34;
    void *sc30;
    void *sc2C;
    void *sc28;
    void *sc24;
    void *sc20;
    void *sc1C;
    void *sc18;
    void *sc14;
    void *sc10;
    void *scC;
    void *sc8;
    BattleActor *self;
    void *xml;
    char *nameBuf;
    s32 count;
    s32 i;
    void *path;
    s8 made;
    s32 tmp;
    String *node;

    self = (BattleActor *)arg0;
    path = arg1;
    made = 0;
    str130.cap = 0;
    str124.cap = 0;
    str130.size = 0;
    str130.data = 0;
    str130.cap = 0;
    str124.size = 0;
    str124.data = 0;
    str124.cap = 0;

    xml = fn_800C42D8(0x60);
    if (xml != 0) {
        fn_800C9ABC(&sp118, (char *)lbl_80273DF8 + 0x38E, &sc48);
        made = 1;
        xml = fn_800C91EC(xml, path, &sp118);
    }
    if (made != 0) {
        fn_800C9A60(&sp118, -1);
    }

    fn_800C9ABC(&sp10C, (char *)lbl_80273DF8 + 0x393, &sc44);
    fn_800C8DCC(sp33C, xml, &sp10C);
    count = *(s32 *)sp33C;
    fn_800C9A60(&sp10C, -1);

    nameBuf = sp31C;
    for (i = 0; i < count; i++) {
        fn_800C8EFC(xml);
        fn_800C8CB4(&sp100, xml);
        fn_800C9758(&str130, &sp100, 0, -1);
        fn_800C9A60(&sp100, -1);
        fn_800C8D58(sp31C, xml);
        fn_800C96F8(&str124, nameBuf, strlen(nameBuf));
        node = (String *)((u8 *)fn_800D59CC((u8 *)self + 0x1BC, &str130) + 0xC);
        fn_800C9758(node, &str124, 0, -1);
    }

    fn_800C9ABC(&spF4, (char *)lbl_80273DF8 + 0x39A, &sc40);
    fn_800C8DCC(sp2FC, xml, &spF4);
    self->height = *(f32 *)sp2FC;
    fn_800C9A60(&spF4, -1);

    fn_800C9ABC(&spE8, (char *)lbl_80273DF8 + 0x3A3, &sc3C);
    fn_800C8DCC(sp2DC, xml, &spE8);
    self->radius = *(f32 *)sp2DC;
    fn_800C9A60(&spE8, -1);

    fn_800C9ABC(&spDC, (char *)lbl_80273DF8 + 0x3AA, &sc38);
    fn_800C8DCC(sp2BC, xml, &spDC);
    self->unk_12C = *(s32 *)sp2BC;
    fn_800C9A60(&spDC, -1);

    fn_800C9ABC(&spD0, (char *)lbl_80273DF8 + 0x3B7, &sc34);
    fn_800C8DCC(sp29C, xml, &spD0);
    self->unk_130 = *(s32 *)sp29C;
    fn_800C9A60(&spD0, -1);

    fn_800C9ABC(&spC4, (char *)lbl_80273DF8 + 0x3C6, &sc30);
    fn_800C8DCC(sp27C, xml, &spC4);
    self->unk_134 = *(s32 *)sp27C;
    fn_800C9A60(&spC4, -1);

    fn_800C9ABC(&spB8, (char *)lbl_80273DF8 + 0x3D3, &sc2C);
    fn_800C8DCC(sp25C, xml, &spB8);
    self->unk_138 = *(s32 *)sp25C;
    fn_800C9A60(&spB8, -1);

    fn_800C9ABC(&spAC, (char *)lbl_80273DF8 + 0x3E0, &sc28);
    fn_800C8DCC(sp23C, xml, &spAC);
    self->unk_13C = *(s32 *)sp23C;
    fn_800C9A60(&spAC, -1);

    fn_800C9ABC(&spA0, (char *)lbl_80273DF8 + 0x3ED, &sc24);
    fn_800C8DCC(sp21C, xml, &spA0);
    self->heightFlag = *(s32 *)sp21C;
    fn_800C9A60(&spA0, -1);

    fn_800C9ABC(&sp94, (char *)lbl_80273DF8 + 0x3F4, &sc20);
    fn_800C8DCC(sp1FC, xml, &sp94);
    tmp = *(s32 *)sp1FC;
    self->flag_1A1 = (u8)(tmp != 0);
    fn_800C9A60(&sp94, -1);

    fn_800C9ABC(&sp88, (char *)lbl_80273DF8 + 0x401, &sc1C);
    fn_800C8DCC(sp1DC, xml, &sp88);
    self->rate = *(s32 *)sp1DC;
    fn_800C9A60(&sp88, -1);

    fn_800C9ABC(&sp7C, (char *)lbl_80273DF8 + 0x40A, &sc18);
    fn_800C8DCC(sp1BC, xml, &sp7C);
    self->unk_150 = *(f32 *)sp1BC;
    fn_800C9A60(&sp7C, -1);

    fn_800C9ABC(&sp70, (char *)lbl_80273DF8 + 0x417, &sc14);
    fn_800C8DCC(sp19C, xml, &sp70);
    self->unk_188 = *(s32 *)sp19C;
    fn_800C9A60(&sp70, -1);

    fn_800C9ABC(&sp64, (char *)lbl_80273DF8 + 0x420, &sc10);
    fn_800C8DCC(sp17C, xml, &sp64);
    self->unk_18C = *(s32 *)sp17C;
    fn_800C9A60(&sp64, -1);

    fn_800C9ABC(&sp58, (char *)lbl_80273DF8 + 0x42D, &scC);
    fn_800C8DCC(sp15C, xml, &sp58);
    self->unk_190 = *(s32 *)sp15C;
    fn_800C9A60(&sp58, -1);

    fn_800C9ABC(&sp4C, (char *)lbl_80273DF8 + 0x43A, &sc8);
    fn_800C8DCC(sp13C, xml, &sp4C);
    tmp = *(s32 *)sp13C;
    self->flag_1B6 = (u8)(tmp != 0);
    fn_800C9A60(&sp4C, -1);

    if (lbl_8036A184 == self->height) {
        self->height = lbl_8036A1A0;
    }
    if (lbl_8036A184 == self->radius) {
        self->radius = lbl_8036A1A4;
    }
    if (self->rate == 0) {
        self->rate = 1;
    }
    if (lbl_8036A184 == self->unk_150) {
        self->unk_150 = *(f32 *)((u8 *)lbl_80368278 + 0xEC);
    }
    if (self->unk_188 == 0) {
        self->unk_188 = *(s32 *)((u8 *)lbl_80368278 + 0x180);
    }
    if (self->unk_18C == 0) {
        self->unk_18C = *(s32 *)((u8 *)lbl_80368278 + 0x188);
    }
    if (self->unk_190 == 0) {
        self->unk_190 = *(s32 *)((u8 *)lbl_80368278 + 0x184);
    }

    fn_800C9120(xml, 1);
    fn_800C9A60(&str124, -1);
    fn_800C9A60(&str130, -1);
}
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

void fn_80112DFC(void *arg0, u8 arg1);
#pragma cplusplus on
typedef struct Vec3f {
    f32 x, y, z;
    Vec3f() {}
    Vec3f(f32 _x, f32 _y, f32 _z) {
        x = _x;
        y = _y;
        z = _z;
    }
} Vec3f;
extern "C" f32 PSVECDistance(const Vec3f &, const Vec3f &);
extern "C" void fn_80112E30(void *arg0);
#pragma cplusplus reset

u8 fn_80112F3C(void *arg0);
#pragma global_optimizer off
s32 fn_80112F44(void *actor);
#pragma global_optimizer off
void fn_80113030(void *arg0, s32 arg1, void *arg2, void *arg3);
#pragma global_optimizer on
/* Load an actor animation from a relative path under the actor base dir. */
void fn_80113298(void *actor, void *relPath, s32 flag, s32 arg3, s32 arg4);
#pragma global_optimizer off
void fn_801134EC(void *out, void *actor, void *name);
#pragma global_optimizer on

void fn_80113648(void *arg0, f32 farg0);


f32 fn_80113650(void *arg0);
#pragma cplusplus on
extern "C" void fn_80113658(void *arg0, void *arg1);
#pragma cplusplus reset
void fn_801136EC(f32 *arg0, void *arg1);


void fn_801137AC(f32 *out, void *arg1, u8 arg2);


void fn_8011386C(void *arg0);


s32 fn_80113878(void *arg0);


u8 fn_8011388C(void *arg0);


s32 fn_80113894(void *arg0);


s32 fn_801138E8(void *arg0);


s32 fn_8011390C(void *arg0);
#pragma cplusplus on
extern "C" void fn_80113930(void *arg0);


extern "C" void fn_80113A24(void *arg0, u8 arg1);


extern "C" void fn_80113BA0(void *arg0);
#pragma cplusplus reset

#pragma push
#pragma opt_common_subs off
void fn_80113C84(void *self, s32 mode);
#pragma pop
u8 fn_80113F68(void *arg0);
#pragma cplusplus reset
void fn_80113F88(void *arg0);
#pragma push
#pragma optimization_level 1
void fn_80114078(void *arg0);
#pragma pop
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_80114124(void *arg0, s32 arg1);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma global_optimizer on
#pragma opt_propagation off
extern "C" void fn_801146BC(void *arg0);
#pragma pop
#pragma global_optimizer reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_80114840(void *arg0);
#pragma pop
#pragma cplusplus off

typedef struct { f32 x, y, z; } PVector3;
#pragma cplusplus on
struct ActorMotionInterface {
    u8 pad[0x40];
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual PVector3 GetPos(s32) = 0;
    virtual void v13() = 0;
    virtual void Adjust(void *, f32, f32) = 0;
    virtual void v15() = 0;
    virtual u8 IsBusy() = 0;
};
#pragma cplusplus on
#pragma push
#pragma dont_inline on
#pragma optimization_level 3
#pragma global_optimizer off
extern "C" void fn_80114AF0(void *arg0, s32 mode, u8 flag, u8 force);

  #pragma pop
  #pragma cplusplus off
#pragma push
#pragma dont_inline on
#pragma global_optimizer off
void fn_80115264(void *self, s32 mode, s32 flag);
#pragma pop

#pragma global_optimizer off
s32 fn_80115AF0(void *actor);
#pragma global_optimizer on

#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_loop_invariants off
extern "C" s32 fn_80115C0C(void *arg0, s32 arg1);
#pragma pop
#pragma cplusplus off

#pragma global_optimizer off
void fn_8011631C(void *arg0, s8 arg1);
#pragma global_optimizer reset
s32 fn_8011654C(void *arg0);


s32 fn_80116580(void *arg0);
#pragma peephole off
void *fn_801165B4(void *arg0, void *arg1);
#pragma peephole reset
s32 fn_80116604(void *arg0);


void fn_8011660C(void *arg0, s32 arg1);


void fn_8011662C(void *arg0, s32 arg1);
#pragma cplusplus on
extern "C" void fn_801166C4(void *arg0, void *arg1);
#pragma cplusplus reset
void fn_80116760(s32 arg0, s32 arg1);


void fn_801167BC(void *actor, u32 arg1);


void fn_801168F4(void *arg0, char *arg1);
#pragma cplusplus on
extern "C" void fn_80116944(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer on
#pragma opt_common_subs off
#pragma opt_lifetimes off
extern "C" void fn_80116988(void *arg0, s32 arg1, f32 farg0);
#pragma pop
#pragma cplusplus on
#pragma global_optimizer reset
#pragma optimization_level 1

#pragma optimization_level 1
extern "C" void fn_80116F84(void *arg0, s32 *arg1, f32 speed, f32 farg1);
#pragma optimization_level reset
#pragma cplusplus off
#pragma cplusplus on
#pragma cplusplus on
static inline s32 ActorUpdate_Compare(void *str, char *text) {
 s32 strlen(char *);
 return fn_800C9400(str,0,*(void **)str,text,strlen(text));
}
static inline void ActorUpdate_CopyVector(Vec3f *dst, const Vec3f *src) {
 const u32 *in=(const u32 *)src;
 u32 *out=(u32 *)dst;
 out[0]=in[0];out[1]=in[1];out[2]=in[2];
}
static inline void ActorUpdate_ReadPosition(Vec3f *out, void *actor) {
 typedef void (*Callback)(Vec3f *,void *,s32);
 Callback *vtable=*(Callback **)((u8 *)actor+0x40);
 Callback callback=vtable[14];
 callback(out,actor,0);
}
struct ActorUpdateSceneInterface {
 u8 pad[0x10];
 virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void v3()=0;virtual void v4()=0;
 virtual void Add(void *)=0;
};
struct ActorUpdateInterface {
 u8 pad[0x40];
 virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0;
 virtual void v4()=0; virtual void v5()=0; virtual void v6()=0;
 virtual void SetScale(f32,f32,f32)=0;
 virtual void v8()=0; virtual void v9()=0; virtual void v10()=0; virtual void v11()=0;
 virtual Vec3f GetPos(s32)=0;
 virtual void v13()=0; virtual void v14()=0; virtual void v15()=0;
 virtual u8 IsBusy()=0;
};
#pragma cplusplus off
#pragma cplusplus on
#pragma global_optimizer off
#pragma optimization_level reset
#pragma global_optimizer off
extern "C" void fn_80116FE8(void *self);
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus off

void *fn_801179DC(void *arg0, s16 arg1);
#pragma push
#pragma global_optimizer on
#pragma opt_common_subs off
void *fn_80117A94(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s8 arg5);
#pragma pop

s32 fn_80117CC0(void *arg0, s32 arg1);


void fn_80117CCC(void);


void fn_80117D20(s32 arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
s32 fn_80117D80(void *arg0, void *unit);
#pragma global_optimizer on
void fn_80117F1C(void *arg0);


void fn_80117F54(s32 arg0);


void fn_80117F98(void *arg0);


void fn_80118170(void *arg0);


void fn_801181D0(void);


void fn_801181F8(s32 arg0);


void fn_8011824C(s32 arg0);


void fn_8011829C(void *arg0);


void fn_80118308(s32 arg0);


void fn_80118388(s32 arg0);


void fn_801183C0(s32 arg0);


void fn_80118404(s32 arg0);


void fn_8011843C(s32 arg0);


void fn_80118470(s32 arg0);


void fn_801184A8(s32 arg0);


void fn_801184DC(void *arg0);


void fn_8011868C(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_801186E4(void *arg0);
#pragma pop
void fn_80118B7C(void *arg0);


void fn_80118C1C(void);
#pragma push
#pragma optimization_level 3
void fn_80118C84(void *arg0);
#pragma pop

void fn_801196A8(void *arg0);


void fn_80119738(void *arg0);
#pragma use_lmw_stmw on
void fn_80119768(void);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_80119884(void *arg0);
#pragma pop
void fn_8011A0CC(void *arg0);


void fn_8011A184(void *arg0);
#pragma use_lmw_stmw reset
void fn_8011A2FC(void *arg0);


void fn_8011A470(s32 arg0);


void fn_8011A4E4(s32 arg0);


static inline u8 Map_IsBlendMode(u8 mode) {
    u8 enabled = 1;
    if (!(1 >= (u8)(mode - 1))) enabled = 0;
    return enabled;
}

#pragma push
#pragma opt_lifetimes off
void fn_8011A694(void);
#pragma pop
void fn_8011A7FC(void *arg0);
#pragma global_optimizer off
