// Cut from fepor-decomp unit auto__text_8011AB98.c (tools/cut_fepor.py).
/* Functions from 0x801101D0 to 0x80120CC0, found by decomp-toolkit. */
#include "common.h"
#include "actor.h"
static inline s32 TalkUi_FindSlot20354(s32 want, void *object) {
    u8 *self = object;
    u8 *child;
    if (want < 0) return -1;
    child = *(u8 **)(self + 0x48);
    if (child && *(s8 *)(child + 0x43) == want) return 0;
    child = *(u8 **)(self + 0x4c);
    if (child && *(s8 *)(child + 0x43) == want) return 1;
    child = *(u8 **)(self + 0x50);
    if (child && *(s8 *)(child + 0x43) == want) return 2;
    child = *(u8 **)(self + 0x54);
    if (child && *(s8 *)(child + 0x43) == want) return 3;
    return -1;
}

typedef struct UiListRect { s32 x0, y0, x1, y1; } UiListRect;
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

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma use_lmw_stmw on
#pragma optimization_level 3
#pragma cplusplus on

#pragma use_lmw_stmw on

#pragma cplusplus reset
#pragma optimization_level reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Parse actor XML at path into self: string-map entries, scalars, then apply defaults. */

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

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

#pragma cplusplus reset

#pragma global_optimizer off

#pragma global_optimizer off

#pragma global_optimizer on
/* Load an actor animation from a relative path under the actor base dir. */

#pragma global_optimizer off

#pragma global_optimizer on

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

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
};
#pragma cplusplus on
#pragma push
#pragma dont_inline on
#pragma optimization_level 3
#pragma global_optimizer off

  #pragma pop
  #pragma cplusplus off

#pragma global_optimizer off

#pragma global_optimizer on

#pragma global_optimizer off
#pragma cplusplus on

#pragma cplusplus reset
#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma peephole off

#pragma peephole reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma global_optimizer off
#pragma cplusplus on

#pragma cplusplus reset
#pragma global_optimizer reset

#pragma optimization_level 1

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

#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus off

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer on

#pragma optimization_level 3

#pragma optimization_level reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma global_optimizer off

#pragma global_optimizer on

void fn_8011AB98(void);


void fn_8011ABC0(s32 arg0);


s32 fn_8011AC10(void);


void fn_8011AC44(void);


void *fn_8011AC78(void *arg0);
#pragma push
#pragma opt_lifetimes off
void fn_8011ACFC(void);
#pragma pop
void fn_8011AE2C(void *arg0);


void fn_8011AE6C(void *arg0);
#pragma global_optimizer off
void fn_8011B204(void *arg0);
#pragma global_optimizer reset
void fn_8011B2EC(void);
#pragma use_lmw_stmw on
void fn_8011B310(void *arg0);
#pragma use_lmw_stmw reset

void fn_8011B570(void);


void fn_8011B574(void);


s32 fn_8011B578(void);
#pragma cplusplus on
extern "C" void fn_8011B580(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_8011B5FC(void *self, void *ctx);
#pragma cplusplus reset
extern "C" s16 fn_8011B710(void *arg0);
#pragma cplusplus reset
s32 fn_8011B74C(void);


extern u8 lbl_80330D68[];
s32 fn_8011B754(void);
#pragma cplusplus on
extern "C" void *fn_8000B908(u8);
extern "C" u8 fn_80166D8C(void *);
extern "C" s32 fn_8011B78C(void *arg0, u8 *arg1);
#pragma cplusplus reset
void fn_8011B978(void);


void *fn_8011B9A4(void);


u8 fn_8011B9B4(void);


s32 fn_8011B9C8(s32 unused, u8 *arg1);
#pragma cplusplus on
extern "C" void fn_8011B9EC(void *self, void *panel, void *entry);
#pragma cplusplus reset

void fn_8011BAF8(void);


void *fn_8011BB24(void);


u8 fn_8011BB34(void);
#pragma cplusplus on
extern "C" s32 fn_8011BBA4(void *arg0, void *panel, void *entry);
#pragma cplusplus reset
void fn_8011BD08(void);


void *fn_8011BD34(void);


u8 fn_8011BD44(void);


s32 fn_8011BD58(void);


void fn_8011BD70(void);


void *fn_8011BD9C(void);


u8 fn_8011BDAC(void);


extern u8 lbl_802EF4C8[24];
s32 fn_8011BDC0(void);


void fn_8011BDD8(void);


void *fn_8011BE04(void);


s32 fn_8011BE14(void);


s32 fn_8011BE60(void);


void fn_8011BE78(void);


void *fn_8011BEA4(void);


u8 fn_8011BEB4(void);


s32 fn_8011BEC8(void);


void fn_8011BEE0(void);


void *fn_8011BF0C(void);


u8 fn_8011BF1C(void);


s32 fn_8011BF30(void);


void fn_8011BF48(void);


void *fn_8011BF74(void);


u8 fn_8011BF84(void);


s32 fn_8011BF98(void);


void fn_8011BFB0(void);


void *fn_8011BFDC(void);


u8 fn_8011BFEC(void);


s32 fn_8011C000(void);
#pragma push
#pragma optimization_level 3
s32 fn_8011C018(void *self);
#pragma use_lmw_stmw on
#pragma pop
s32 fn_8011C164(void *self);
#pragma push
#pragma opt_propagation off
s32 fn_8011C2B8(void *self);
#pragma pop
s32 fn_8011C404(void *self);
#pragma global_optimizer on
void *fn_8011C558(void *arg0, s16 arg1);


s32 fn_8011C5B4(void);


s32 fn_8011C5DC(void);


void fn_8011C64C(void *arg0, s32 arg1);


void fn_8011C674(void *arg0, s32 arg1);


void *fn_8011C69C(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_8011C8DC(void *arg0, s16 arg1);
#pragma global_optimizer off
#pragma global_optimizer reset


void *fn_8011C984(void *arg0, u32 arg1);


void fn_8011C9A8(void *arg0, s32 arg1);


s32 fn_8011C9E4(void *arg0);


s32 fn_8011C9EC(s32 arg0);


M2C_UNK *fn_8011C9F4(void *arg0);


extern void fn_800CA91C(void *arg0);
extern void fn_800DD598(s32 arg0, s32 arg1, u8 *arg2);
#pragma global_optimizer off
void fn_8011CA3C(void *arg0, void *arg1);
#pragma global_optimizer on
void fn_8011CAAC(void *arg0, void *arg1, void *arg2);


void fn_8011CB18(void *arg0);


void fn_8011CB2C(void *arg0);


void fn_8011CB6C(void *arg0, s32 arg1, s32 arg2);
#pragma global_optimizer off
void fn_8011CC04(u8 *arg0);
#pragma push
#pragma opt_strength_reduction off
void fn_8011CC38(void *arg0, s32 arg1);
#pragma pop
#pragma optimization_level reset
void fn_8011D014(void *list);
#pragma optimization_level 3
void *fn_8011D118(void *arg0, void *arg1, void *xml);
#pragma optimization_level reset
void fn_8011D2AC(void *arg0);


void fn_8011D428(void *arg0);


u32 fn_8011D484(void);


typedef struct { u16 flags; u16 pad; } Flags;
typedef struct { u8 pad[0x30]; void *x30; void *x34[4]; s32 x44; void *x48[4]; void *x58; } Obj_8011D4C8;
static inline void Shutdown(Obj_8011D4C8 *o) {
    extern u16 lbl_80367A58;
    extern s32 lbl_80367110;
    extern u32 lbl_80367A5C;
    void fn_80122C84(void *);
    void fn_8007AD6C(void *);
    void fn_80109020(void *);
    void fn_8000C60C(void *);
    void fn_80120F0C(void);
    void fn_800AA208(void);
    s32 i;
    for (i = 0; i < 4; i++) {
        if (o->x34[i]) {
            fn_80122C84(o->x34[i]);
            o->x34[i] = NULL;
        }
    }
    for (i = 0; i < 4; i++) {
        if (o->x48[i]) {
            fn_8007AD6C(o->x48[i]);
            o->x48[i] = NULL;
        }
    }
    o->x30 = NULL;
    if ((*(void * *)&lbl_80367A5C)) {
        fn_80109020((*(void * *)&lbl_80367A5C));
        (*(void * *)&lbl_80367A5C) = NULL;
    }
    if (o->x58) {
        fn_8000C60C(o->x58);
        o->x58 = NULL;
    }
    fn_80120F0C();
    if ((*(Flags *)&lbl_80367A58).flags & 0x80) {
        fn_800AA208();
        (*(Flags *)&lbl_80367A58).flags &= ~0x80;
    }
    (*(u32 *)&lbl_80367110) &= ~2;
    (*(Flags *)&lbl_80367A58).flags = 0;
}
void fn_8011D4C8(void);


void fn_8011D5EC(void);


void fn_8011D650(void);


void fn_8011D6F4(s32 arg0);


extern u16 lbl_80274BB0[];
extern u16 lbl_8032FE04[];
extern u16 lbl_8028FE50[];
/* Expand msg, show it on the UI panel, then finish sync or yield. */
void fn_8011D79C(void *msg);


void fn_8011D87C(void *arg0);


void fn_8011D908(void *msg, void *parent);


void fn_8011DA48(void *owner, void *parent);


typedef struct { u8 pad[0x30]; void *x30; void *x34[4]; void *x44; void *x48[4]; void *x58; u8 pad2[7]; u8 x63; u8 pad3[4]; s16 x68; } Obj_8011DB48;
typedef struct { u8 pad[0x6a]; u8 x6a, x6b; } Win;
typedef struct { u8 pad[8]; void *x8; void *xc; void *x10; s16 x14, x16, x18, x1a, x1c; u8 x1e, x1f, x20, x21, x22, x23, x24, x25; } Cfg;
static inline Win *New(Obj_8011DB48 *o) {
    void *fn_80122998(Obj_8011DB48 *);
    Win *fn_80122CE0(void *); Win *w = NULL; s32 i;
    for (i = 0; i < 4; i++) {
        if (o->x34[i] == NULL) {
            o->x34[i] = fn_80122998(o);
            w = fn_80122CE0(o->x34[i]);
            o->x44 = o->x34[i];
            break;
        }
    }
    return w; }
void fn_8011DB48(void *c_);


void fn_8011DCB4(void);


void fn_8011DCDC(void *arg0);


void fn_8011DD08(void *arg0);


void fn_8011DD80(void *arg0);


extern u32 lbl_80367A5C;
typedef struct { u8 pad[0x30]; void *x30; void *x34[4]; s32 x44; void *x48[4]; void *x58; } Obj_8011DDCC;
static inline void Free1(Obj_8011DDCC *o, void *z) {
    void fn_80122C84(void *); s32 i; for (i = 0; i < 4; i++) { if (o->x34[i]) { fn_80122C84(o->x34[i]); o->x34[i] = z; } } }
static inline void Free3(Obj_8011DDCC *o, void *z) {
    void fn_8007AD6C(void *); s32 i; for (i = 0; i < 4; i++) { if (o->x48[i]) { fn_8007AD6C(o->x48[i]); o->x48[i] = z; } } }
void fn_8011DDCC(void *o_);


void fn_8011DED8(void *arg0);
#pragma push
#pragma optimization_level 4
s32 fn_8011E12C(void *arg0);
#pragma pop

#pragma push
#pragma opt_strength_reduction off
u8 fn_8011E4B8(void *arg0, void *arg1, u16 arg2);
#pragma pop
typedef struct TalkUi {
    u8 pad0[0x48];
    void *slots[4];
    u8 pad58[4];
    u16 flags;
    s8 curSlot;
    u8 pad5F[6];
    u8 prevSlot;
} TalkUi;

static inline s8 TalkUi_FindSlot(TalkUi *self) {
    s32 want = self->curSlot;
    if (want < 0) return -1;
    if (self->slots[0] && M2C_FIELD(self->slots[0], s8 *, 0x43) == want) return 0;
    if (self->slots[1] && M2C_FIELD(self->slots[1], s8 *, 0x43) == want) return 1;
    if (self->slots[2] && M2C_FIELD(self->slots[2], s8 *, 0x43) == want) return 2;
    if (self->slots[3] && M2C_FIELD(self->slots[3], s8 *, 0x43) == want) return 3;
    return -1;
}

static inline void *TalkUi_GetCurrentSlot(TalkUi *self) {
    s8 slot = TalkUi_FindSlot(self);
#if TARGET_PC /* (void *): ptr32 slot vs NULL in a conditional is ambiguous in C++ */
    return slot < 0 ? NULL : (void *)self->slots[slot];
#else
    return slot < 0 ? NULL : self->slots[slot];
#endif
}

static inline void TalkUi_CopyToken(u8 *dst, u8 **text) {
    while ((s32)**text != '|') {
        *dst++ = *(*text)++;
    }
    *dst = 0;
    ++*text;
}

s32 fn_8011F184(TalkUi *self, u8 **text) {
    void fn_80120F94(void);
    s32 fn_80049DA4(void *, void *, s32);
    void fn_8011FB58(void *, s32);
    void fn_800790D4(void *, void *);
    void fn_8007AD6C(void *);
    void fn_8007AD08(void *, s32, s32);
    extern u8 lbl_8032FE24[];

    void *child;
    s8 slot;
    s32 c;
    s32 want;
    s8 previous;

    previous = self->curSlot;
    want = previous;
    if (want < 0) slot = -1;
    else if (self->slots[0] && M2C_FIELD(self->slots[0], s8 *, 0x43) == want) slot = 0;
    else if (self->slots[1] && M2C_FIELD(self->slots[1], s8 *, 0x43) == want) slot = 1;
    else if (self->slots[2] && M2C_FIELD(self->slots[2], s8 *, 0x43) == want) slot = 2;
    else if (self->slots[3] && M2C_FIELD(self->slots[3], s8 *, 0x43) == want) slot = 3;
    else slot = -1;
#if TARGET_PC /* (void *): ptr32 slot vs NULL in a conditional is ambiguous in C++ */
    child = slot < 0 ? NULL : (void *)self->slots[slot];
#else
    child = slot < 0 ? NULL : self->slots[slot];
#endif

    c = (s8)**text;
    if (c >= '0' && c <= '9') {
        if (want != c - '0') {
            self->prevSlot = previous;
            self->curSlot = c - '0';
            fn_80120F94();
        }
        ++*text;
        return 1;
    }
    c = (s8)*(*text)++;
    switch (c) {
        case 'C':
            if (TalkUi_GetCurrentSlot(self)) {
                *text -= 2;
            } else {
                TalkUi_CopyToken(lbl_8032FE24, text);
                fn_8011FB58(self, fn_80049DA4((u8 *)lbl_80274BB0 + 0x6f, lbl_8032FE24, 0));
                return 2;
            }
        case 'D':
            slot = TalkUi_FindSlot(self);
            if (!(lbl_80367110 & 3)) {
                fn_800790D4(self->slots[slot], self);
                fn_80120F94();
            } else {
                fn_8007AD6C(self->slots[slot]);
            }
            self->slots[slot] = 0;
            self->curSlot = -1;
            return 2;
        case 'S':
            if (child) M2C_FIELD(child, u16 *, 0x46) &= ~0x202;
            else self->flags &= ~0x202;
            return 1;
        case 'A':
            if (child) {
                M2C_FIELD(child, u16 *, 0x46) &= ~0x202;
                M2C_FIELD(child, u16 *, 0x46) |= 2;
            } else {
                self->flags &= ~0x202;
                self->flags |= 2;
            }
            return 1;
        case 'f':
            fn_8007AD08(TalkUi_GetCurrentSlot(self), 2, -1);
            return 1;
        case 's':
            fn_8007AD08(TalkUi_GetCurrentSlot(self), 1, -1);
            return 1;
        case 'd':
            fn_8007AD08(TalkUi_GetCurrentSlot(self), 1, 1);
            return 1;
        case 'c':
            if (child) {
                fn_8007AD08(TalkUi_GetCurrentSlot(self), -1, 3);
            } else {
                self->flags |= 4;
            }
            return 1;
        case 'h':
            if (child) {
                fn_8007AD08(TalkUi_GetCurrentSlot(self), -1, 4);
            } else {
                self->flags |= 8;
            }
            return 1;
        case 'o':
            if (child) {
                fn_8007AD08(TalkUi_GetCurrentSlot(self), 5, 5);
            } else {
                self->flags |= 12;
            }
            return 1;
    }
    return 2;
}

static inline void *TalkUi_ResolveNamedUnit(s32 arg) {
    s32 strcmp(s32, void *);
    void *fn_80016BDC(void *);
    void *fn_8003A114(void *);
    void *fn_8003A064(void *);
    extern u16 lbl_80274BB0[];
    void *tmp;
    if (strcmp(arg, (u8 *)lbl_80274BB0 + 0x9F) == 0) {
        tmp = fn_80016BDC((u8 *)lbl_80274BB0 + 0xA7);
        if (tmp) return fn_8003A114(tmp);
    }
    if (strcmp(arg, (u8 *)lbl_80274BB0 + 0xAF) == 0) {
        tmp = fn_80016BDC((u8 *)lbl_80274BB0 + 0xA7);
        if (tmp) return fn_8003A064(tmp);
    }
    if (strcmp(arg, (u8 *)lbl_80274BB0 + 0xB9) == 0) {
        tmp = fn_80016BDC((u8 *)lbl_80274BB0 + 0xC2);
        if (tmp) return fn_8003A114(tmp);
    }
    if (strcmp(arg, (u8 *)lbl_80274BB0 + 0xCB) == 0) {
        tmp = fn_80016BDC((u8 *)lbl_80274BB0 + 0xC2);
        if (tmp) return fn_8003A064(tmp);
    }
    return (void *)arg;
}

void fn_8011FB58(void *arg0, s32 arg1);
#pragma global_optimizer off
s32 fn_8011FFE0(void *talk, u32 slot);
#pragma global_optimizer reset
void fn_80120354(void *);

void fn_80120304(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_80120354(void *arg0);
#pragma pop
void fn_8012075C(void *arg0);


void fn_801207BC(void);


void fn_801207D8(void *arg0);


extern s32 fn_80010710(u8* arg0);
extern s32 lbl_803671C4;
#pragma scheduling on
/* TODO: verify command mappings after table index 23. read_data truncates
 * jumptable_80290110 relocations there; cases s/n/w remain provisional.
 * Instruction match alone does not validate those jump-table entries. */
static inline s8 Text_NextChar(s8 **text)
{
    return *(*text)++;
}

static inline void Text_CopyDelimited(s8 **text, u8 *out)
{
    while ((s32)(u8)**text != '|') {
        *out++ = *(*text)++;
    }
    *out = 0;
    ++*text;
}

#pragma scheduling on
#pragma peephole on
s32 fn_801208BC(s8 *text, s32 wanted);
#include "common.h"

extern u16 lbl_8028F6C8[];
extern u16 lbl_80296128[];
extern void *lbl_802CA264;
extern u16 lbl_802EF4E0[];

s32 fn_80120C2C(void);
