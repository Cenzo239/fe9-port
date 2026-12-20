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
void fn_80112824(void *arg0, void *arg1);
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
void fn_8011A7FC(void *arg0) {
    extern u8 lbl_802CA264[], lbl_802EF4E0[], lbl_8028F790[], lbl_80274508[], lbl_80293C84[], lbl_80293C58[];
    extern u8 lbl_80367A48;
    void fn_8003D68C(void *, s32);
    void fn_8002F728(void *);
    void fn_8002F6E8(void *, s8, s8, s32, s32);
    void *fn_8002F658(void *, s32);
    void *fn_8002F62C(void *);
    void fn_8011C404(void *, void *);
    void fn_8011C2B8(void *, void *);
    void fn_8011C164(void *, void *);
    void fn_8011C018(void *, void *);
    void *fn_8000CAF0(void *, void *);
    void fn_8000BD98(char *);
    void *fn_800C42D8(s32);
    s32 strlen(char *);
    void fn_801400F4(void *, void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_8014832C(s32,char *,s32,s32);
    void fn_80018B18(void);
    s32 d,c,b,a;
    s32 count;
    void *entry;
    s32 j;
    u8 *next, *unit, *coords;
    s32 i;
    s32 len;
    u8 *p;
    lbl_80367A48=0;
    lbl_80367110 &= ~1;
    for(unit=*(u8 **)(lbl_802CA264+4);unit;unit=next) {
        next=*(u8 **)(unit+0x180);
        if(*(u32 *)(unit+0x1A0)&0x010000DC) fn_8003D68C(unit,5);
    }
    count=(s8)((u8 *)lbl_80330708)[0x544];
    fn_8002F728(lbl_802EF4E0);
    coords=(u8 *)lbl_80330708+0x545;
    for(i=0;i<count;coords+=2,i++) fn_8002F6E8(lbl_802EF4E0,(s8)coords[0],(s8)coords[1],0,0);
    for(j=0;j<*(s32 *)lbl_802EF4E0;j++) {
        entry=fn_8002F658(lbl_802EF4E0,j);
        fn_8011C404(entry,&a); fn_8011C2B8(entry,&b);
        fn_8011C164(entry,&c); fn_8011C018(entry,&d);
    }
    p=fn_8000CAF0(lbl_8028F790,arg0);
    if(p) *(void **)(p+0x30)=fn_8002F62C(lbl_802EF4E0);
    *(u8 **)((u8 *)arg0+0x44)=p;
    p=*(u8 **)((u8 *)arg0+0x44); p[0x2c]|=4;
    fn_8000BD98((char *)lbl_80274508+0x115);
    p=fn_800C42D8(0x5C);
    if(p) {
            M2C_FIELD(p, void * *, 0x0) = lbl_8028FDB0;
            M2C_FIELD(p, s32 *, 0x4) = 0;
            M2C_FIELD(p, void * *, 0x0) = lbl_80292230;
            M2C_FIELD(p, s16 *, 0x8) = -1;
            M2C_FIELD(p, s16 *, 0xA) = 0;
            M2C_FIELD(p, s16 *, 0xC) = 0x190;
            M2C_FIELD(p, s16 *, 0xE) = 0x260;
            M2C_FIELD(p, s16 *, 0x10) = 0x1C0;
            M2C_FIELD(p, s16 *, 0x12) = 0;
            M2C_FIELD(p, s16 *, 0x14) = 0;
            M2C_FIELD(p, s16 *, 0x16) = 0x260;
            M2C_FIELD(p, s16 *, 0x18) = 0x30;
            M2C_FIELD(p, s16 *, 0x1A) = 0;
            M2C_FIELD(p, s16 *, 0x1C) = 0;
            M2C_FIELD(p, u8 *, 0x1E) = 0xFF;
            M2C_FIELD(p, u8 *, 0x1F) = 0xFF;
            M2C_FIELD(p, u8 *, 0x20) = 0xFF;
            M2C_FIELD(p, u8 *, 0x21) = 0xFF;
            M2C_FIELD(p, s16 *, 0x22) = 0x316;
            M2C_FIELD(p, s16 *, 0x24) = 0;
            M2C_FIELD(p, f32 *, 0x28) = 1.0f;
            M2C_FIELD(p, f32 *, 0x2C) = 1.0f;
            M2C_FIELD(p, f32 *, 0x30) = 1.0f;
            M2C_FIELD(p, s32 *, 0x34) = 0;
            M2C_FIELD(p, s32 *, 0x38) = 0;
            M2C_FIELD(p, void * *, 0x0) = lbl_80293C84;
            M2C_FIELD(p, s32 *, 0x3C) = 0;
            M2C_FIELD(p, s32 *, 0x40) = 0;
            M2C_FIELD(p, s32 *, 0x44) = 0;
            M2C_FIELD(p, s32 *, 0x40) = 0;
            M2C_FIELD(p, s32 *, 0x48) = 0;
            M2C_FIELD(p, u8 *, 0x4C) = 1;
            M2C_FIELD(p, s16 *, 0x4E) = 0;
            M2C_FIELD(p, s16 *, 0x50) = 0;
            M2C_FIELD(p, s16 *, 0x52) = 0;
            M2C_FIELD(p, s16 *, 0x54) = 0;
            M2C_FIELD(p, void * *, 0x0) = lbl_80293C58;
            M2C_FIELD(p, s32 *, 0x58) = 1;
            M2C_FIELD(p, s16 *, 0x4E) = 0x30;
            M2C_FIELD(p, s16 *, 0x52) = 0x30;
    }
    *(s16 *)(p+8)=-0x1000; *(s32 *)(p+0x48)=1;
    len=strlen(&((char *)lbl_80274508)[353]);
    fn_800C96F8(&p[0x3C],(char *)&lbl_80274508[353],len);
    *(u32 *)(p+0x34)|=0x10; *(s32 *)(p+0x58)=1;
    fn_801400F4(arg0,p);
    p=fn_8013FF94(arg0,-0x1000,0);
    if(p) *(s32 *)(p+0x58)=0;
    ((u8 *)lbl_80330708)[0xA9]=0; ((u8 *)lbl_80330708)[0xAA]=0; *(s32 *)((u8 *)lbl_80330708+0xB0)=0;
    if(!(lbl_80367110&0x10)) fn_8014832C(0,(char *)lbl_80274508+0x2E9,100,1);
    fn_80018B18();
}

#pragma global_optimizer off
