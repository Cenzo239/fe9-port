// Segment 0x80180624-0x80180e2c of fepor unit text_80163200 (tools/carve.py).
#include "common.h"
#pragma cplusplus on
struct UiAnimatedSprite {
    virtual void m08(); virtual void m0C(); virtual void m10();
    virtual s32 getTexId();
    virtual s16 getUvW(); virtual s16 getUvH();
    virtual s16 getW(); virtual s16 getH();
    virtual void m28(); virtual void m2C();
    virtual void draw(s32, s32, f32, f32, f32);
    u32 unk4;
    s32 direction;
    u8 visible, moving;
    s16 x, y, z, frame, movement;
};
struct LensFlareView {
    u8 pad[0x40];
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void setPosition(f32, f32, f32);
    virtual void setPoint(s32 *);
    virtual void setScreen(s32, s32);
    virtual void v10();
    virtual void setColor(u8, u8, u8, u8);
};
struct LensFlareOwner {
    u8 pad[0x10];
    virtual void v0(); virtual void v1();
    virtual LensFlareView *find(char *, char *);
};
struct CursorRenderView {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void update(void *);
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13();
    virtual void drawRow(s32, s16, s16, s16, u8);
};
struct ItemCursorView {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8();
    virtual s32 getRowOffset();
};
struct UnitPanelView {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10();
    virtual void setUnit(u32);
};
struct UnitStatPanel {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void prepDraw();
    virtual void drawChild(void *);
    u8 pad08[0xA - 0x4];
    s16 left, top, right, bottom;
    s16 innerL, innerT, innerR, innerB;
    u8 pad1A[0x34 - 0x1A];
    u32 texFlags;
    u8 pad38[0x3C - 0x38];
    s16 iconId;
    s16 bonus;
    void *unit;
};
#pragma cplusplus reset
#pragma opt_common_subs off
static inline void init_761F8_base(void *p,s16 x,s16 y,s16 w,s16 h,s16 style) {
 extern u16 lbl_8028FDB0[],lbl_80292230[];
 extern f32 lbl_8036AB6C;
 f32 zero;
 M2C_FIELD(p,void * *,0)=lbl_8028FDB0; M2C_FIELD(p,s32 *,4)=0; M2C_FIELD(p,void * *,0)=lbl_80292230; M2C_FIELD(p,s16 *,8)=-1;M2C_FIELD(p,s16 *,10)=x;
M2C_FIELD(p,s16 *,12)=y;
M2C_FIELD(p,s16 *,14)=x+w;
M2C_FIELD(p,s16 *,16)=y+h;
M2C_FIELD(p,s16 *,18)=0;
M2C_FIELD(p,s16 *,20)=0;
M2C_FIELD(p,s16 *,22)=w;
M2C_FIELD(p,s16 *,24)=h;
M2C_FIELD(p,s16 *,26)=0;
M2C_FIELD(p,s16 *,28)=0;M2C_FIELD(p,u8 *,30)=0xFF;
M2C_FIELD(p,u8 *,31)=0xFF;
M2C_FIELD(p,u8 *,32)=0xFF;
M2C_FIELD(p,u8 *,33)=0xFF;M2C_FIELD(p,s16 *,0x22)=style; M2C_FIELD(p,s16 *,0x24)=0;
 zero=lbl_8036AB6C; M2C_FIELD(p,f32 *,0x28)=zero; M2C_FIELD(p,f32 *,0x2C)=zero; M2C_FIELD(p,f32 *,0x30)=zero;
 M2C_FIELD(p,s32 *,0x34)=0; M2C_FIELD(p,s32 *,0x38)=0;
 
}
#pragma opt_common_subs on
extern u32 lbl_802EF4C8[];
extern u16 lbl_80278080[];
void fn_8006D8E8(void *);
extern u16 lbl_80294604[];

typedef struct Unk8016F694_Inner {
    u8 pad0[0x4C];
    s16 field4C;
} Unk8016F694_Inner;

typedef struct Unk8016F694_Outer {
    u8 pad0[0x44];
    void *ptr44;
    u8 pad1[0x4C - 0x44 - 4];
    Unk8016F694_Inner *inner;
} Unk8016F694_Outer;
extern u8 lbl_80330708[];
  extern void *lbl_803680E8;
  extern f32 lbl_8036AC2C;
extern f32 lbl_8036AC30;
extern f32 lbl_8036AC34;
extern f32 lbl_8036AC40;
extern f32 lbl_8036AC48;
extern f32 lbl_8036AC5C;
extern f32 lbl_8036AC60;
extern f32 lbl_8036AC64;
extern f32 lbl_8036AC68;
extern f32 lbl_8036AC6C;
extern f32 lbl_8036AC70;
extern f32 lbl_8036AC74;
extern f32 lbl_8036AC78;
extern f32 lbl_8036AB94;
extern u16 lbl_80294604[];
extern u16 lbl_80295580[10];
extern f32 lbl_8036ABB0;
extern f32 lbl_8036ABBC;
extern f32 lbl_8036ABA0;
extern f32 lbl_8036A9C0;

extern u8 lbl_802B14E4[];

static inline u8 IsSlotFilled(void *obj, s16 slot) {
    u32 *fn_80037BD0(s32, s32);
    s32 idx = slot;
    u32 *item = fn_80037BD0(M2C_FIELD(obj, s32 *, 0x58), idx);

    if (M2C_FIELD(obj, s32 *, 0x5C) == 1 && *item == 0) {
        if (slot == 0 || slot == 4 || *fn_80037BD0(M2C_FIELD(obj, s32 *, 0x58), idx - 1) != 0) {
            return 1;
        }
    }
    return *item != 0;
}

static inline u8 IsSlotAvailable(void *obj, s16 slot) {
    if (slot >= 0 && slot <= 3 && !(M2C_FIELD(obj, s32 *, 0x60) & 1)) {
        return 0;
    }
    if (slot >= 4 && slot <= 7 && !(M2C_FIELD(obj, s32 *, 0x60) & 2)) {
        return 0;
    }
    return IsSlotFilled(obj, slot);
}

void fn_80163200(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4);


void fn_80163214(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);


void fn_80163228(void *arg0, s32 arg1);


s32 fn_801635CC(void *arg0, void *arg1);


void fn_80163708(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma opt_peephole off
void fn_80163728(void *arg0, void *arg1);
#pragma opt_peephole reset
#pragma global_optimizer reset
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80163974(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma global_optimizer off
void fn_80163C98(s32 *arg0, void *arg1);
#pragma global_optimizer reset
s32 fn_80163D14(void *arg0, void *arg1);


void fn_80163E50(void *arg0);
#pragma cplusplus on
extern "C" void fn_80163E70(void *arg0);
#pragma cplusplus reset

void fn_80163E9C(void *arg0);
#pragma use_lmw_stmw on
void fn_80164350(void *arg0, void *arg1);
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_801645D8(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
void fn_80164940(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);


void fn_80164994(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5);


s32 fn_801649C8(void *self, s32 *arg1);


s32 fn_80164A24(void *arg0, s16 idx);


void fn_80164A48(void *arg0);


s32 fn_80164A74(void *arg0, void *arg1);
#pragma global_optimizer off
s32 fn_80164BB0(void *arg0);
#pragma global_optimizer on
void fn_80164BF0(s32 *arg0, void *arg1);


s16 fn_80164CAC(void *arg0);


s16 fn_80164D24(void *arg0);


/* First empty item slot in the range selected by inv+0x60&3 (1:0-3, 2:4-7, 3:0-7), or -1. */
s16 fn_80164D9C(void *inv);


volatile unsigned int fn_80164E78(void *inv, s16 startSlot);
#pragma scheduling reset
/* Find the next filled inventory slot at or below startSlot, or -1 if none. */
s16 fn_80164FBC(void *inv, s16 startSlot);


void fn_801650DC(void *arg0);


void *fn_80165100(void *arg0, s16 arg1);


void *fn_80165160(void *arg0, s16 arg1);


s32 fn_801651D0(void);


s32 fn_801651D8(void);


void *fn_801651E0(void *arg0, s16 arg1);


s32 fn_80165250(void);
#pragma cplusplus on
extern "C" void fn_80165258(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80165300(void *arg0);
#pragma cplusplus on
extern "C" void fn_8016533C(void *arg0, s32 arg1);
#pragma cplusplus on
extern "C" void fn_8016562C(void *arg0);


extern "C" void fn_801656E4(void *arg0, s32 arg1);
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
void fn_801658DC(s32 arg0, s32 arg1);


void *fn_8016592C(void *arg0, s16 arg1);


void *fn_801659D4(void *arg0, s16 arg1);


void *fn_80165A6C(void *arg0, s16 arg1);


void *fn_80165B04(void *arg0);


s32 fn_80165B0C(void *arg0);


s32 fn_80165B14(void *arg0);


void fn_80165B1C(void);


void *fn_80165B40(void *arg0, s16 arg1);


void *fn_80165BAC(void *self, void *owner, void *xml);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Construct a BattleTerrain: base strings, load map path, parse param.dbx room/foot fields. */
void *fn_80165C84(void *arg0, void *arg1, void *arg2, void *arg3);
#pragma optimization_level 2
void fn_80165E90(u8 *arg0, void *unit, f32 arg2);
#pragma optimization_level reset

s32 fn_801660A8(void *);


f32 fn_801660C4(s32 arg0, s32 arg1, u16 arg2, u8 arg3);


u32 fn_8016614C(void *arg0, s32 arg1);


u8 fn_801661CC(void *arg0);


void fn_80166228(void);


void fn_80166258(s32);


void *fn_801662F0(void **arg0);
#pragma cplusplus on
#pragma global_optimizer off
#pragma use_lmw_stmw on
extern "C" void fn_8016632C(void *arg0);
#pragma use_lmw_stmw reset
#pragma global_optimizer reset
#pragma cplusplus reset
extern u16 lbl_8028DED0[];
void *fn_80166940(void *arg0, s16 arg1);


void *fn_801669B0(void *self,void *owner,void *xml);
#pragma use_lmw_stmw on
void fn_80166AE8(s32 x, s32 y, void *msg, void *parent);
#pragma use_lmw_stmw reset

void fn_80166CB0(s32 arg0);


s32 fn_80166D8C(void *);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_80166DD0(void *arg0, void **arg1, f32 farg0, f32 farg1);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_80167190(void *arg0, void *arg1, f32 farg0, f32 farg1);
#pragma dont_inline on
void fn_801673D0(void *arg0);
#pragma dont_inline reset

#pragma use_lmw_stmw reset

void fn_8016746C(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);


void fn_8016758C(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);


void fn_801676AC(void *arg0, register s32 arg1);
#pragma push
#pragma opt_common_subs off
#pragma pop


void fn_80168D3C(s32 arg0);
#pragma opt_common_subs off
void fn_80168D68(s32 arg0);


void fn_80168DE0(void);


s32 fn_80168E90(s32 arg0);
#pragma opt_common_subs reset
void fn_80168ED4(void *arg0);


void fn_80168F1C(void *arg0);


void fn_80168F54(s32 arg0);


void fn_80168F90(void *arg0);


void fn_801690B0(s32 arg0);
#pragma cplusplus on
  extern "C" void *fn_8016915C(void *, s16, s16, s16, s16);
  extern "C" u8 lbl_80291AC8[];
  extern "C" void *fn_80169104(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
#pragma cplusplus on
extern "C" void *fn_8016915C(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);


extern "C" void fn_80169394(void);


extern "C" void fn_80169414(s32 arg0);
#pragma cplusplus reset

extern "C" u32 fn_8016947C(void);
#pragma cplusplus reset
void fn_80169498(void);


void fn_801694AC(s32 arg0, s32 arg1);


void fn_801694E4(void);


void fn_80169514(void);


void fn_80169550(void *arg0);


void fn_80169580(void);


void fn_801695BC(s32 arg0, s32 arg1, s32 arg2);


void fn_80169604(void);


void fn_80169640(void);


void fn_80169644(void *arg0);


void fn_8016969C(void);


s32 fn_801696E0(void);


void *fn_80169714(s32 arg0);


void *fn_8016978C(s32 arg0);


void *fn_80169804(s32 arg0);


void fn_80169870(void *arg0);


void fn_801698EC(void *arg0);
#pragma global_optimizer off
void *fn_80169948(void);
#pragma global_optimizer reset
void fn_80169AF0(void);


void fn_80169AF4(void *arg0);


void fn_80169B34(void *arg0);


void fn_80169B74(void *arg0);


void fn_80169BB4(void *arg0);


void fn_80169BF4(void *arg0);


void fn_80169C54(void *arg0);


void fn_80169C94(void *arg0);


void fn_80169CF4(void *arg0);


void fn_80169D58(void *arg0);


void fn_80169DAC(void *arg0);


void fn_80169DEC(void *arg0);


void fn_80169E2C(void *arg0);


void fn_80169E50(void *arg0);


void fn_80169E74(void *arg0);


void fn_80169EB4(void *arg0);


void fn_80169F30(void *arg0);


void fn_80169FC0(void *arg0);


void fn_8016A028(void);


void fn_8016A0CC(void *arg0);


void fn_8016A1BC(void *arg0);


void fn_8016A400(void *arg0);


void fn_8016A57C(void *arg0);


void fn_8016A5AC(void *arg0);


void fn_8016A5DC(void *arg0, void *arg1, f32 arg2);


s32 fn_8016A650(s32 arg0, s16 arg1);


void *fn_8016A6A4(void *arg0);


void *fn_8016A6DC(void *arg0, s16 arg1);


void fn_8016A738(void);


void fn_8016A788(s32 arg0, s32 arg1);


void fn_8016A7F8(void);


void *fn_8016A824(void);


s32 fn_8016A834(s32 unused, s32 arg1);


void fn_8016A888(void);


void *fn_8016A8B4(void);


s32 fn_8016A8C4(s32 unused, s32 arg1);


void *fn_8016A918(void *arg0, s16 arg1);


s32 fn_8016A984(void);
#pragma cplusplus on
extern "C" void fn_8016A9D4(void *unused, u8 *obj);
#pragma cplusplus reset

void fn_8016ABB0(void);


void *fn_8016ABDC(void);


s32 fn_8016ABEC(s32 unused, s32 arg1);


void fn_8016AC30(void);


void *fn_8016AC5C(void);


u8 fn_8016AC6C(void);


s32 fn_8016ACA8(void *arg0, void *panel, void *entry);
#pragma cplusplus on
#pragma cplusplus reset


void fn_8016ADAC(void);


void *fn_8016ADD8(void);


s32 fn_8016ADE8(s32 arg0, s32 arg1, void *arg2);


void fn_8016AE40(void);


void *fn_8016AE6C(void);


s32 fn_8016AE7C(s32 unused, s32 parent, void *item);


void fn_8016AFC4(void);


void *fn_8016AFF0(void);


u8 fn_8016B000(void *arg0);
#pragma cplusplus on
/* Draw a centered menu-slot label and its selection frame. */
extern "C" void fn_8016B060(void *self, void *unused, void *slot);
#pragma cplusplus reset
s32 fn_8016B25C(void *arg0, void *arg1, void *arg2);


void fn_8016B30C(void);


void *fn_8016B338(void);
#pragma cplusplus on
extern "C" void fn_8016B348(void *self, void *unused, void *slot);
#pragma cplusplus reset
s32 fn_8016B538(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset
void fn_8016B5E8(void);


void fn_8016B60C(void);


void fn_8016B64C(void);


void fn_8016B68C(void);


extern u8 lbl_80294514[16];
void fn_8016B6D4(s32 arg0);


void fn_8016B700(void);


extern u8 lbl_80294460[16];
void fn_8016B730(s32 arg0);


void fn_8016B75C(void);


extern void fn_8005376C(void);
extern void fn_8006EDA0(void *);
extern void fn_800C4588(void);
void fn_8016B79C(void *arg0);
#pragma global_optimizer off
#pragma opt_strength_reduction off
void fn_8016B800(void *arg0);
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
void fn_8016B9EC(void *arg0);


void fn_8016BA5C(void *arg0);


/* One-shot E_Jyokyo teardown: clear map disp, refresh face, free nodes/cache, unlink process. */
void fn_8016BADC(void *arg0);
#pragma global_optimizer off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void fn_8016BBB8(void *self);


void fn_8016C168(void *arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
void fn_8016C1EC(void *arg0);
#pragma scheduling off
#pragma scheduling reset


void fn_8016C3C8(void *arg0);


void fn_8016CD1C(void *arg0, f32 farg0, f32 farg1);
#pragma use_lmw_stmw off
void fn_8016D5A8(void *arg0, f32 farg0, f32 farg1);
#pragma use_lmw_stmw reset
void fn_8016DBA4(void *arg0, f32 farg0, f32 farg1);
#pragma use_lmw_stmw reset
#pragma global_optimizer on
/* Draw the fullscreen map overlay: dim backdrop, then map and unit markers. */
void fn_8016E0E4(void *self);
#pragma use_lmw_stmw off
#pragma global_optimizer off
void fn_8016E1B4(void *arg0);


void *fn_8016E92C(u32 arg0);
#pragma global_optimizer on
void *fn_8016E9DC(u32 arg0);
#pragma cplusplus on
/* Release a list panel's seven child refs and destroy the panel base. */
extern "C" void fn_8016EA78(void *panel);
#pragma cplusplus reset

void fn_8016EC70(void);


void fn_8016EC74(void *arg0);


void fn_8016ECDC(void);


void fn_8016ED6C(s32 arg0);


void fn_8016EE14(void *arg0);


void fn_8016EE7C(void);


void fn_8016EEA8(void *arg0);
#pragma cplusplus on
extern "C" void fn_8016EF58(void *arg0);

extern "C" void fn_8016F014(void *arg0);
#pragma cplusplus reset

void fn_8016F0C4(void *arg0);


void fn_8016F0E8(void *arg0);


void fn_8016F194(void *arg0);


void fn_8016F1D4(void *arg0);


/* Pop a nested UI menu: rebuild the parent list, retreat a step, restore MU blend and portrait, then clear this process. */
void fn_8016F220(void *panel);


void fn_8016F2EC(void *arg0);


void fn_8016F32C(void *arg0);


void fn_8016F378(void *arg0);


void fn_8016F404(void *arg0);


void fn_8016F484(void *arg0);


void fn_8016F4D0(void *arg0);


void fn_8016F55C(void *arg0);


void fn_8016F5DC(void *arg0);


void fn_8016F628(void *arg0);
#pragma cplusplus on
extern "C" void fn_8016F694(void *arg0);
#pragma cplusplus reset
void fn_8016F790(void *proc);
#pragma cplusplus on
extern "C" void fn_8016F8CC(void *arg0);


extern "C" void fn_8016FD08(void *arg0);


extern "C" u8 fn_8016FDA4(u32 *arg0);
#pragma cplusplus reset

void fn_8016FE5C(void);


void fn_8016FE60(void *panel);
#pragma use_lmw_stmw on
void fn_8016FF34(void *arg0);
#pragma use_lmw_stmw reset
void fn_80170034(void *arg0);
#pragma cplusplus on
extern "C" void fn_80170058(void *panel);


extern "C" void fn_80170160(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8017021C(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
/* Tick map-cursor unit-info: follow the hovered unit and handle A/B/X popup input. */
extern "C" void fn_801703FC(void *proc);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

void fn_8017073C(void *arg0);


void fn_80170794(void *arg0);


void fn_801707D4(void *arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80170894(void *arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
/* Handle unit-list pad input: help text, unit-info popup, confirm/cancel, and back. */
extern "C" void fn_80170AD0(void *panel);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_80170DB0(void *arg0);


void fn_80170E08(void *arg0);


void fn_80170E18(void *arg0);
#pragma global_optimizer off
void fn_80170EB0(void *arg0);
#pragma global_optimizer reset

void fn_80171004(void *arg0);


void *fn_80171218(void *p, s32 x, s32 y, s32 w, s32 style);
#pragma cplusplus on
extern "C" void fn_80171374(void *arg0);
#pragma opt_common_subs off
#pragma cplusplus reset
#pragma opt_common_subs on

/* Slide the unit list back on, reset the inventory panel, slide detail widget 0x107 off, dismiss 0x106, and raise the inventory. */
void fn_80171B18(void *panel);
#pragma cplusplus on
extern "C" void fn_80171C0C(void *proc);
#pragma cplusplus reset

void fn_80171D04(void *proc);


void fn_80171DD0(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_80171F00(void *arg0);


extern "C" void fn_80172268(void *arg0);
#pragma cplusplus off
#pragma cplusplus on
#pragma cplusplus off

u8 fn_801723A0(u32 *arg0, s32 arg1);
#pragma cplusplus on
extern "C" void fn_801723E8(void *arg0);
#pragma cplusplus reset

void fn_80172694(void *panel);


void fn_8017279C(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma use_lmw_stmw reset
#pragma cplusplus reset


void fn_80172B74(void *arg0);


void fn_80172C44(void *arg0);


s32 fn_80172C68(void *arg0);


void fn_80172C9C(void *panel);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80172DA4(void *arg0);


extern "C" void fn_8017312C(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_801731FC(void *arg0);


u8 fn_80173220(u32 *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_801732B0(void *panel);
#pragma cplusplus reset

void fn_80173440(void *arg0);
#pragma cplusplus on
extern "C" void fn_801734D8(void *arg0);
#pragma cplusplus reset
void fn_801735F0(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8017369C(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

/* Bring the unit inventory forward for taking the selected list item, limiting slots by item flags. */
void fn_80173C24(void *panel);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80173D1C(void *arg0);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_80174204(void);


void fn_80174208(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_801743B4(void *arg0);


extern "C" void *fn_80174998(void *p, s32 x, s32 y, s32 style);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80174B10(void *panel);


extern "C" void fn_80174C5C(void *arg0);


extern "C" void fn_80174CF4(void *arg0);
#pragma cplusplus reset

void fn_80174E0C(s32 arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
/* Handle A/B/X/Y while choosing a trade partner from the unit list. */
extern "C" void fn_80174E4C(void *arg0);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80175124(void *arg0);

extern "C" void fn_801752EC(void *arg0);
#pragma cplusplus reset

s32 fn_801758C4(u32 arg0, u32 arg1);


u8 fn_80175924(s32 **arg0, s32 arg1);


void fn_80175954(void *arg0);


void *fn_80175A2C(void);


void *fn_80175C34(void *arg0, s16 arg1);


void *fn_80175CA0(void);
#pragma cplusplus on
extern "C" void fn_80175E3C(void *panel);
#pragma dont_inline on
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_80176024(void *arg0);
#pragma cplusplus reset
#pragma global_optimizer reset
#pragma dont_inline reset

#pragma cplusplus on
extern "C" void fn_801761F8(void *arg0);
#pragma opt_common_subs off
#pragma cplusplus reset

#pragma cplusplus reset

#pragma opt_common_subs on
#pragma global_optimizer on
void fn_801766C0(void *arg0);


void fn_80176888(s32 arg0, s32 arg1, f32 farg0, f32 farg1);


void fn_801768E4(s32 arg0);


void fn_80176968(void *arg0);


void *fn_801769C0(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void fn_8015AD7C(s32, s32, s32, s16, s32, s32);
extern "C" void fn_80161AA8(s32, s32, s16, s32, s32, void *);
extern "C" s32 fn_80009B80(u8);
/* Draw a list panel's window chrome and a faint horizontal separator above the footer. */
extern "C" void fn_80176A3C(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80176BB4(s32 arg0, void *arg1);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

extern "C" void fn_80176DDC(s32 arg0, void *arg1);
#pragma cplusplus reset

void fn_80176E24(s32 arg0, void *arg1);


void fn_80176E78(void);


void *fn_80176EA4(void);


s32 fn_80176EB4(s32 unused, s32 parent);
#pragma cplusplus on
extern "C" void fn_80177028(void *self, void *host, void *slot);
#pragma cplusplus reset
void fn_801771FC(void);


void fn_8017724C(void *);


void fn_8017729C(void);


extern u16 lbl_80278080[257];
void *fn_801772C8(void);


u8 fn_801772D8(void);


s32 fn_801772FC(s32 unused, void *parent, void *entry);


void fn_80177404(void);


void *fn_80177430(void);


s32 fn_80177440(s32 arg0, s32 arg1);


void fn_801774A8(void);


void *fn_801774D4(void);


s32 fn_801774E4(s32 arg0, s32 arg1);


void fn_8017754C(void);


void *fn_80177578(void);


s32 fn_80177588(s32 arg0, s32 arg1);


void fn_801775F0(void);


void *fn_8017761C(void);
#pragma use_lmw_stmw on
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw on
static inline u8 Chk_8017762C(u8 *unit, u64 a, u64 b) {
    u32 *fn_80037BD0(u8 *, s32);
    u64 *fn_8001CB64(u32 *);
    u8 fn_80105BC0(void *, u32);
    u8 un = 1;
    if (fn_80105BC0(unit + 0x1bc, 8)) {
        s8 i;
        for (i = 0; i < 8; i++) {
            u32 *slot = fn_80037BD0(unit, i);
            if (*slot != 0 && (*fn_8001CB64(slot) & a) == 0 && (*fn_8001CB64(slot) & b) == 0) { un = 0; break; }
        }
    } else {
        s8 i;
        for (i = 0; i < 8; i++) {
            u32 *slot = fn_80037BD0(unit, i);
            if (*slot != 0 && (*fn_8001CB64(slot) & a) == 0) { un = 0; break; }
        }
    }
    return un;
}
s32 fn_8017762C(void);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
/* If entry type is 2, show a lock-message popup at parent+entry pos; else set UI command 0x87. */
s32 fn_80177784(s32 unused, void *parent, void *entry);
#pragma use_lmw_stmw on
#pragma cplusplus on
/* Draw a centered UI slot label, with optional leading icon. */
extern "C" void fn_80177854(void *self, void *host, void *slot);
#pragma cplusplus reset
void fn_80177AD4(void);


void *fn_80177B00(void);


u8 fn_80177B10(void);


/* If the menu entry is locked, show a popup; otherwise set UI command 0x86. */
s32 fn_80177BA8(s32 unused, void *parent, void *entry);


void fn_80177C78(void);


void *fn_80177CA4(void);


u8 fn_80177CB4(void);


/* If the menu entry is locked, show a popup; otherwise set UI command 0x85 and advance the list panel. */
s32 fn_80177D50(s32 unused, void *parent, void *entry);


void fn_80177E48(void);


void *fn_80177E74(void);


s32 fn_80177E84(void);


/* If the menu entry is locked, show a popup; otherwise open the list panel. */
s32 fn_80177F84(s32 unused, void *parent, void *entry);


void fn_8017807C(void);


void *fn_801780A8(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw on
static inline u8 Chk_801780B8(u8 *unit, u64 m) {
    u32 *fn_80037BD0(u8 *, s32);
    u64 *fn_8001CB64(u32 *);
    u8 fn_80105BC0(void *, u32);
    u8 fn_80093088(void *);
    u8 un = 1;
    if (fn_80105BC0(unit + 0x1bc, 8)) {
        s8 i;
        for (i = 0; i < 8; i++) {
            u32 *slot = fn_80037BD0(unit, i);
            if (*slot != 0 && (*fn_8001CB64(slot) & m) == 0) { un = 0; break; }
        }
    } else un = fn_80093088(unit);
    return un;
}
s32 fn_801780B8(u8 *o);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

/* If the list option is disabled (state 2), show a help popup for the selected submenu index; otherwise set UI command 0x83 and advance the list panel. */
s32 fn_801781DC(void *menu, void *parent, void *item);


void fn_80178350(void);


void *fn_8017837C(void);
#pragma opt_strength_reduction off
s32 fn_8017838C(void);


/* If the menu entry is locked, show a popup; otherwise set UI command 0x82. */
s32 fn_801783CC(s32 unused, void *parent, void *entry);
#pragma opt_strength_reduction reset
void fn_8017849C(void);


void *fn_801784C8(void);
#pragma opt_peephole off
s32 fn_801784D8(void);
#pragma opt_peephole reset
/* If entry type is 2, show a lock-message popup at parent+entry pos; else set UI command 0x81. */
s32 fn_80178558(s32 unused, void *parent, void *entry);

void fn_80178628(void);


void *fn_80178654(void);


s32 fn_80178664(void);


/* If the menu entry is locked, show a popup; otherwise set UI command 0x80. */
s32 fn_8017866C(s32 unused, void *parent, void *entry);
#pragma cplusplus on
extern "C" void fn_8017873C(void *arg0);
#pragma cplusplus on
extern "C" void fn_80178778(void *widget, s32 flags);
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801788A0(void *arg0);

extern "C" void fn_8017899C(void *arg0);
#pragma cplusplus reset

void *fn_80178A08(void *arg0, s16 arg1);


s32 fn_80178A64(void);


s32 fn_80178A6C(void);


s32 fn_80178A74(void);
#pragma cplusplus on
extern "C" s16 fn_80178A7C(void *arg0);


extern "C" void fn_80178AFC(void *unused, u8 *arg1);
#pragma cplusplus on
/* Space each child gfx ent evenly across parent width (v18); y = 0. */
extern "C" void fn_80178B98(void *unused, void *group);
#pragma cplusplus reset
extern "C" M2C_UNK fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_80009B8C(u8);
extern "C" M2C_UNK fn_80009B80(u8);
extern "C" void fn_80178C5C(void *obj, void *node);
#pragma cplusplus on
extern "C" void fn_80178D88(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80178DCC(void *arg0, void *arg1);
#pragma use_lmw_stmw reset
#pragma cplusplus reset
/* Move a horizontal UI row cursor with left/right, refresh unit-info text, and focus/unfocus slots. */
extern "C" void fn_80178FFC(void *unused, void *menu);
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

void fn_80179248(void);


void *fn_80179274(void);
#pragma global_optimizer off
u8 fn_80179284(void);
#pragma global_optimizer on
s32 fn_801792C8(s32 unused, void *parent, void *entry);


void fn_801793B4(void);
#pragma cplusplus on
extern "C" void fn_801793EC(void *self, void *unused, void *slot);
#pragma cplusplus reset
void fn_80179594(void);


void *fn_801795C0(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw on
static inline u8 Chk_801795D0(u8 *unit, u64 m) {
    u32 *fn_80037BD0(u8 *, s32);
    u64 *fn_8001CB64(u32 *);
    u8 fn_80105BC0(void *, u32);
    u8 fn_80093088(void *);
    u8 un = 1;
    if (fn_80105BC0(unit + 0x1bc, 8)) {
        s8 i;
        for (i = 0; i < 8; i++) {
            u32 *slot = fn_80037BD0(unit, i);
            if (*slot != 0 && (*fn_8001CB64(slot) & m) == 0) { un = 0; break; }
        }
    } else un = fn_80093088(unit);
    return un;
}
s32 fn_801795D0(u8 *o);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

s32 fn_801796CC(void *menu, void *parent, void *item);


void *fn_80179800(void *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s16 arg5);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void *fn_8017992C(void *arg0, s16 arg1, s16 arg2, s16 arg3);


extern "C" void *fn_80179BC8(void *p,s32 x,s32 y,s32 w,s32 h,s32 style);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

s32 fn_80179D40(s32 arg0);


void *fn_80179D70(void *arg0, s16 arg1);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void *fn_80179DEC(void *arg0, s16 arg1, s16 arg2, s16 arg3);
#pragma global_optimizer reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *fn_80179F8C(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);

extern "C" void *fn_8017A000(void *arg0, s16 *arg1, s16 *arg2, s16 arg3);
#pragma cplusplus reset

void *fn_8017A238(void *arg0, s16 arg1);


void *fn_8017A294(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void fn_8017A310(void *arg0, void *arg1);
#pragma cplusplus reset

void fn_8017A38C(u8 **arg0, u8 *arg1);


void fn_8017A3E0(void *arg0, s32 arg1, u8 arg2);


void fn_8017A430(void *arg0, s32 arg1, s32 arg2);


void fn_8017A480(void *arg0, s32 arg1, s32 arg2);


void fn_8017A4CC(u8 **arg0, unsigned long long arg1);


void fn_8017A574(u8 **arg0, u32 arg1);


void fn_8017A5C4(u8 **arg0, u16 arg1);


void fn_8017A5EC(void *arg0, s8 arg1);


s32 fn_8017A600(void *stream, void *path);


s32 fn_8017A6C4(void *arg0, void *arg1);


void *fn_8017A764(void *arg0, void *arg1);


static inline void Stream_InitBase(void *self) {
    extern u8 lbl_802842A4[];
    *(void **)((u8 *)self + 0x10) = lbl_802842A4;
    *(s32 *)((u8 *)self + 4) = 0;
    *(s32 *)self = 0;
    *(s32 *)((u8 *)self + 8) = 0;
    *(u8 *)((u8 *)self + 0xC) = 0;
}
#pragma cplusplus on
extern "C" void *fn_8017A7D4(void *arg0, s32 arg1);
#pragma cplusplus reset
void fn_8017A810(void *arg0, s32 arg1, s32 arg2);


u64 fn_8017A860(s8 **arg0);


u32 fn_8017A950(u8 **arg0);


s32 fn_8017A9B0(void *arg0);


u8 fn_8017A9DC(void *arg0);


void fn_8017A9F0(s32 arg0, s32 arg1, void *arg2);


void fn_8017AA48(s32 arg0, s32 arg1, void *arg2);
#pragma cplusplus on
extern "C" void fn_8017AAA0(void *arg0);
#pragma use_lmw_stmw on
extern "C" void fn_8017AACC(void *arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_8017AC8C(void *arg0, void *arg1);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" void fn_8017AF30(void *arg0, void *arg1);
#pragma global_optimizer on
#pragma cplusplus reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

s32 fn_80105A5C(void *);
#pragma cplusplus on
extern "C" void fn_801547E4(s16, s16, s16, s16, s32, s32, s32, f32);
extern "C" void fn_8017B4A8(void *arg0, s32 arg1);
#pragma cplusplus reset

#pragma use_lmw_stmw on
void fn_8017B5F4(void *arg0, s16 arg1, s16 arg2, u8 arg3, void *arg4, s32 arg5, u8 arg6);
#pragma use_lmw_stmw reset
void fn_8017B728(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5, u8 arg6);
#pragma use_lmw_stmw on
void fn_8017B810(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5, u8 arg6);
#pragma use_lmw_stmw reset
s32 fn_8017B8F8(s32 unused, s32 arg1);
#pragma use_lmw_stmw on
void *fn_8017B908(void *arg0);

void fn_8017BA98(s32 *arg0, void *arg1);


void fn_8017BB94(void *arg0);
#pragma use_lmw_stmw reset

#pragma scheduling off
s32 fn_8017BC94(void *arg0);
#pragma scheduling on
#pragma cplusplus off
s32 fn_8017BD58(const void *arg0_c);


void fn_8017BE00(void *arg0);
#pragma global_optimizer off
void fn_8017BE54(void *arg0);
#pragma global_optimizer on

void fn_8017BF6C(void *arg0);


void fn_8017C028(void *arg0);


void fn_8017C05C(void *arg0);


void fn_8017C0EC(void *arg0);


void fn_8017C140(void *arg0);


void fn_8017C170(void *arg0);
#pragma global_optimizer off
s32 fn_8017C22C(void *arg0);
#pragma global_optimizer on
void fn_8017C304(void *arg0);


void fn_8017C338(void *arg0);


s32 fn_8017C3C8(u8 *arg0);


void *fn_8017C40C(void *arg0, s16 arg1);


void fn_8017C478(void *arg0);


void fn_8017C4BC(void *arg0);
#pragma dont_inline on
#pragma global_optimizer off
#pragma optimization_level 3
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8017CC50(void *arg0, void *arg1);
#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma dont_inline reset

void fn_8017CE1C(void *self, void *arg1);
#pragma cplusplus on
void fn_8017D4B8(s32 *arg0, void *arg1);
#pragma cplusplus off
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
typedef struct { u8 pad[0x40]; s32 x40; } S_8017D52C;
s16 fn_8017D52C(S_8017D52C o, s16 arg1);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

/* Gold cost for qty after base calc, status 0x4B markup (*10/7), and 0xB half-price. */
s16 fn_8017D604(s32 unit, s16 qty);


u32 fn_8017D6D8(void *panel);
#pragma cplusplus on
extern "C" void *fn_8017D800(void *self, s16 doFree);


extern "C" void fn_8017D8CC(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
/* Draw a UI sprite quad with frame UVs, color, and optional UV rotation. */
extern "C" void fn_8017D9D8(void *arg0, s32 flags, s32 frame, f32 x, f32 y, f32 primParam);


extern "C" void fn_8017DC60(UiAnimatedSprite *arg0, s32 arg1);
#pragma cplusplus reset

void fn_8017DEE8(void *arg0);


void fn_8017DF14(void *arg0);


s32 fn_8017DF4C(void);


void fn_8017DF54(u32 arg0, void *arg1, void *arg2);


s32 fn_8017E08C(void);
#pragma opt_strength_reduction off
/* Start a process that lerps target's float at +4 by amount (duration from amount). */
void fn_8017E0C0(void *target, s32 amount, void *parent);
#pragma opt_strength_reduction reset
void fn_8017E1B8(void *arg0, u32 arg1);


/* Advance FloatAnim: tick, lerp target's float at +4, play rise SE on odd frames, clear when duration elapses. */
void fn_8017E1E4(void *proc);


void fn_8017E2AC(void *arg0);
#pragma global_optimizer off
void fn_8017E2BC(void);
#pragma global_optimizer on
s32 fn_8017E328(void);


void fn_8017E35C(void);


void fn_8017E394(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_8017E3F8(void *arg0);


void fn_8017E49C(void *arg0);


void fn_8017E540(u8 *arg0);
#pragma use_lmw_stmw on
void fn_8017E5B0(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void fn_8017E8A0(void *);


void fn_8017E8C0(void *arg0);


void fn_8017EE3C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1);


void fn_8017F040(s32 arg0, s32 arg1, s32 arg2);


void fn_8017F098(void *arg0);


void fn_8017F120(void *arg0);


void fn_8017F1D4(void *arg0);


void fn_8017F1F8(void *arg0);


void fn_8017F258(void *arg0);


void fn_8017F474(s32 arg0, void *parent);


void fn_8017F4B0(void *arg0);


void fn_8017F540(void *arg0);


void fn_8017F5C8(void *arg0);


void fn_8017F5EC(void *arg0);


void fn_8017F650(void *arg0);


void fn_8017F70C(s32 arg0, s32 arg1);


void fn_8017F744(void *arg0);


void fn_8017F7D4(void *arg0);


void fn_8017F86C(void *arg0);


void fn_8017F890(void *arg0);


void fn_8017F8EC(void *arg0);


void fn_8017F9A8(void);


u32 fn_8017F9D4(void);


void *fn_8017FB80(u32 arg0);


void fn_8017FC00(void *arg0);


void fn_8017FC38(void *arg0);


void fn_8017FC70(void *arg0);
#pragma use_lmw_stmw on
void fn_8017FD84(void *arg0);
#pragma use_lmw_stmw reset

void fn_8017FE84(void *arg0);


void fn_8017FEF8(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw off
#pragma peephole off
#pragma cplusplus on
extern "C" void fn_80180084(void *arg0);


extern "C" void fn_8018054C(void *arg0);
#pragma cplusplus reset
#pragma peephole reset
#pragma use_lmw_stmw reset

void fn_80180620(void);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80180624(void *arg0) {
    void fn_8000C070(void*, u32);
    void fn_8000C188(void *);
    void *fn_80037004(void *, u8);
    u8 fn_8003701C(void *);
    void fn_80136F2C(void *, void *, s32 *, void **);
    void *fn_8013AC54(void *);
    void fn_8013FCE0(void *, void *, void **, void **);
    void fn_8013FDA0(void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801475FC(void *, s32);
    void fn_801694AC(void *, void *);
    void fn_801695BC(void *, void *, s32);
    void fn_80176888(void *, void *, f32, f32);
    void fn_80181DF0(void *, void * const *);
    extern u8 lbl_802789F0[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    struct PairBig {
        s16 x;
        s16 y;
        s32 _pad;
        s32 _pad2;
    };
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual PairBig v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual u8 v14(void *) = 0;
    };
    s32 sp8;
    void *spC;
    void *spArgs[3];
    s32 sp1C;
    s32 sp20;
    void *sp24;
    void *sp28;
    void *sp2C;
    s16 sp30[2];
    s16 sp34[2];
    s16 sp38[2];
    void *obj81;
    void *obj82;
    void *unit;
    void *listHd;
    s32 i;
    u8 idx;
    register u32 flags;
    register u8 gate;
    s32 a;
    s32 btn;
    s16 t0, t1;
    void *tmp;

    obj81 = fn_8013FF94(arg0, 0x81, 0);
    obj82 = fn_8013FF94(arg0, 0x82, 0);
    unit = fn_8013AC54(obj81);
    fn_8013FDA0(arg0);
    if (unit != fn_8013AC54(obj81)) {
        unit = fn_8013AC54(obj81);
        if (*(void **)((u8 *)obj82 + 0x48) != unit) {
            *(void **)((u8 *)obj82 + 0x48) = unit;
            listHd = (u8 *)obj82 + 0x60;
            sp24 = listHd;
            sp20 = *(s32 *)((u8 *)obj82 + 0x64);
            fn_80136F2C(&sp1C, (void *)((u32)obj82 + 0x5Cu), &sp20, &sp24);
            i = 0;
            goto loop_test;
        loop:
            idx = i;
            if (fn_80037004(unit, idx) != 0) {
                sp28 = fn_80037004(unit, idx);
                spC = listHd;
                fn_8013FCE0(&sp8, (void *)((s32)obj82 + 0x5C), &spC, &sp28);
            }
            i += 1;
        loop_test:
            if ((u8)i < fn_8003701C(unit)) {
                goto loop;
            }
            sp2C = unit;
            spArgs[2] = unit;
            spArgs[1] = unit;
            spArgs[0] = unit;
            fn_80181DF0((void *)((u8 *)obj82 + 92), spArgs);
        }
        *(s16 *)((u8 *)obj82 + 0x4E) = 0;
        *(s16 *)((u8 *)obj82 + 0x50) = -1;
        *(s16 *)((u8 *)obj82 + 0x52) = -1;
    }
    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        a = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = a & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ a);
        if ((btn & 0x100) && unit != 0) {
            if (((Obj *)obj81)->v14(unit) == 0) {
#if TARGET_PC /* v9 returns a 12-byte PairBig: assigned through the 4-byte sp30 it overran the
                   neighbouring locals on the host (the "no units" box got position 0,0: top left) */
                { PairBig pb = ((Obj *)obj81)->v9(); sp38[0] = pb.x; sp38[1] = pb.y; }
#else
                *(PairBig *)sp30 = ((Obj *)obj81)->v9();
                *(u32 *)sp38 = *(u32 *)sp30;
#endif
                fn_80176888(lbl_802789F0 + 0xCB, arg0, (f32)sp38[0], (f32)sp38[1]);
            } else {
                tmp = fn_8013FF94(arg0, 0x82, 0);
                *(s32 *)&sp34[0] = *(s32 *)((u8 *)obj81 + 0x52);
                t0 = *(s16 *)((u8 *)tmp + 0xA);
                t1 = sp34[0] + (*(s16 *)((u8 *)obj81 + 0xA) - t0);
                *(s16 *)((u8 *)tmp + 0x50) = t1;
                *(s16 *)((u8 *)tmp + 0x52) = sp34[1];
                sp34[0] = t1;
                fn_8000C188(arg0);
                fn_801475FC(lbl_802789F0 + 0x84, 0x64);
            }
        } else if ((btn & 0x800) && unit != 0) {
            fn_801695BC(unit, arg0, 0x1000000);
            fn_8000C070(arg0, 8);
        } else if ((btn & 0x400) && unit != 0) {
            fn_801694AC(unit, arg0);
            fn_8000C070(arg0, 9);
        } else if (btn & 0x200) {
            fn_8000C070(arg0, 0xA);
            fn_801475FC(lbl_802789F0 + 0x94, 0x64);
        }
    }
}

#pragma global_optimizer off
extern "C" void *fn_8013FF94(void*, s16, u8);
static inline void fn_80180928_set_help(void *arg0, void *msg) {
    void *obj = fn_8013FF94(arg0, -0x1000, 0);
    if (obj != 0) {
        fn_801658DC((s32)obj, (s32)msg);
    }
}

extern "C" void fn_80180928(void *arg0) {
    void * fn_8013FF94(void*, s16, u8);
    void *fn_8013AC54(void *);
    void fn_80136F2C(void *, void *, s32 *, void **);
    void fn_8013FCE0(void *, void *, void **, void **);
    void *fn_80037004(void *, u8);
    u8 fn_8003701C(void *);
    void fn_80181DF0(void *, void * const *);
    void fn_801658DC(void *, void *);
    void fn_8013FF00(void *, void *);
    void *fn_8000E0E4(void *);
    extern u8 lbl_802789F0[];
    struct {
        s32 sp8;
        void *spC;
        void *sp10;
        void *sp14;
        void *sp18;
        s32 sp1C;
        s32 sp20;
        void *sp24;
        void *sp28;
        void *sp2C;
    } st;
    s32 i;
    void *unit;
    void *listHd;
    u8 idx;
    void *obj82;
    void *obj81;

    obj81 = fn_8013FF94(arg0, 0x81, 0);
    obj82 = fn_8013FF94(arg0, 0x82, 0);
    *(u8 *)((u8 *)obj81 + 0x4C) = 1;
    *(u8 *)((u8 *)obj82 + 0x4C) = 0;
    unit = fn_8013AC54(obj81);
    if (*(void **)((u8 *)obj82 + 0x48) != unit) {
        *(void **)((u8 *)obj82 + 0x48) = unit;
        listHd = (u8 *)obj82 + 0x60;
        st.sp24 = listHd;
        st.sp20 = *(s32 *)((u8 *)obj82 + 0x64);
        fn_80136F2C(&st.sp1C, (void *)((u32)obj82 + 0x5Cu), &st.sp20, &st.sp24);
        i = 0;
        goto loop_test;
    loop:
        idx = i;
        if (fn_80037004(unit, idx) != 0) {
            st.sp28 = fn_80037004(unit, idx);
            st.spC = listHd;
            fn_8013FCE0(&st.sp8, (void *)((s32)obj82 + 0x5C), &st.spC, &st.sp28);
        }
        i += 1;
    loop_test:
        if ((u8)i < fn_8003701C(unit)) {
            goto loop;
        }
        st.sp2C = unit;
        st.sp18 = unit;
        st.sp14 = unit;
        st.sp10 = unit;
        fn_80181DF0((void *)((u8 *)obj82 + 92), &st.sp10);
    }
    *(s16 *)((u8 *)obj82 + 0x4E) = 0;
    *(s16 *)((u8 *)obj82 + 0x50) = -1;
    *(s16 *)((u8 *)obj82 + 0x52) = -1;
    {
        void *obj80 = fn_8013FF94(arg0, 0x80, 0);
        fn_801658DC(obj80, lbl_802789F0 + 0xDD);
        *(s32 *)((u8 *)obj80 + 0x48) = 1;
    }
    fn_8013FF00(arg0, obj81);
    fn_80180928_set_help(arg0, fn_8000E0E4(lbl_802789F0 + 0xF3));
}
#pragma global_optimizer on

#pragma use_lmw_stmw on
#pragma cplusplus on
#if TARGET_PC
/* a member function pointer in MWCC's layout, read from the script object's data: {this delta,
   vtable offset (-1: not virtual), function / vtable slot}; clang's layout differs */
static u8 fe9_mwcc_pmf(void *o, s32 d, s32 vofs, s32 f) {
    u8 *t = (u8 *)o + d;
    void *fn = vofs < 0 ? fe9_wii2fn((u32)f) : fe9_vslot(*(u32 *)(t + vofs), (u32)f);
    return ((u8 (*)(void *))fn)(t);
}
#endif
extern "C" void fn_80180AC8(void *arg0) {
    void * fn_800C42D8(s32);
    void *fn_80181D88(void *, s32, s32, s32, s32);
    void fn_8013B064(void *, void *);
    void fn_801400F4(void *, void *);
    void fn_80142060(void *);
    void *fn_8013AC54(void *);
    void fn_80136F2C(void *, void *, void *, void *);
   void * fn_80037004(void*, s32);;
    u8 fn_8003701C(void *);
    void fn_8013FCE0(void *, void *, void *, void *);
    void fn_80181DF0(void *, void *);
    extern u8 lbl_802955A8[];
    extern u8 lbl_802CA264[];
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80292230[];
    extern u8 lbl_80292208[];
    extern void fn_80180E2C(void);
    struct Node {
        u8 pad[0x184];
        Node *next;
        u8 check(void);
    };
    struct VObj {
        virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
        virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
        virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
        virtual void v9() = 0;
    };
    typedef u8 (Node::*Pred)(void);
    Node *node;
    s32 pm2;
    s32 pm1;
    void *obj;
    s32 pm0;
    void *base;
    Pred pred;
    Pred predDup;
    Pred live0;
    Pred live1;
    Pred live2;
    Pred live3;
    void *ret;
    void *link;
    u8 i;
    s32 sp8;
    void *spC;
    void *sp10;
    void *sp14;
    void *sp18;
    s32 sp1C;
    void *sp20;
    void *sp24;
    void *sp28;
    void *sp2C;

    base = lbl_802955A8;
    obj = fn_800C42D8(0xD4);
    if (obj != NULL) {
        obj = fn_80181D88(obj, 0x20, 0x6C, 0x120, 0x1F4);
    }
    *(s16 *)((u8 *)obj + 8) = 0x81;

    pm0 = *(s32 *)((u8 *)base + 0xF8);
    pm1 = *(s32 *)((u8 *)base + 0xFC);
    pm2 = *(s32 *)((u8 *)base + 0x100);
    ((s32 *)&pred)[0] = pm0;
    ((s32 *)&pred)[1] = pm1;
    ((s32 *)&pred)[2] = pm2;
    ((s32 *)&predDup)[0] = pm0;
    ((s32 *)&predDup)[1] = pm1;
    ((s32 *)&predDup)[2] = pm2;
    live0 = pred;
    live1 = predDup;
    live2 = pred;
    live3 = predDup;
    node = *(Node **)lbl_802CA264;
    while (node != NULL) {
        Pred tmp;
        ((s32 *)&tmp)[0] = pm0;
        ((s32 *)&tmp)[1] = pm1;
        ((s32 *)&tmp)[2] = pm2;
#if TARGET_PC
        if (fe9_mwcc_pmf(node, pm0, pm1, pm2)) {
#else
        if ((node->*tmp)()) {
#endif
            fn_8013B064(obj, node);
        }
        node = node->next;
    }

    pm2 = *(s32 *)((u8 *)base + 0x104);
    pm1 = *(s32 *)((u8 *)base + 0x108);
    pm0 = *(s32 *)((u8 *)base + 0x10C);
    ((s32 *)&pred)[0] = pm2;
    ((s32 *)&pred)[1] = pm1;
    ((s32 *)&pred)[2] = pm0;
    ((s32 *)&predDup)[0] = pm2;
    ((s32 *)&predDup)[1] = pm1;
    ((s32 *)&predDup)[2] = pm0;
    live0 = pred;
    live1 = predDup;
    node = *(Node **)(lbl_802CA264 + 0x3C);
    while (node != NULL) {
        Pred tmp;
        ((s32 *)&tmp)[0] = pm2;
        ((s32 *)&tmp)[1] = pm1;
        ((s32 *)&tmp)[2] = pm0;
#if TARGET_PC
        if (fe9_mwcc_pmf(node, pm2, pm1, pm0)) {
#else
        if ((node->*tmp)()) {
#endif
            fn_8013B064(obj, node);
        }
        node = node->next;
    }

    *(void **)((u8 *)obj + 0x7C) = (void *)&fn_80180E2C;
    *(u32 *)((u8 *)obj + 0x80) = 0;
    fn_801400F4(arg0, obj);

    pm0 = (s32)fn_800C42D8(0x70);
    if ((void *)pm0 != NULL) {
        void *panel = (void *)pm0;
        void *r12;
        *(void **)panel = lbl_8028FDB0;
        *(u32 *)((u8 *)panel + 4) = 0;
        *(void **)panel = lbl_80292230;
        *(s16 *)((u8 *)panel + 8) = -1;
        *(s16 *)((u8 *)panel + 0xA) = 0x140;
        r12 = panel;
        *(s16 *)((u8 *)panel + 0xC) = 0x6C;
        *(s16 *)((u8 *)panel + 0xE) = 0x218;
        *(s16 *)((u8 *)panel + 0x10) = 0x176;
        *(s16 *)((u8 *)panel + 0x12) = 0;
        *(s16 *)((u8 *)panel + 0x14) = 0;
        *(s16 *)((u8 *)panel + 0x16) = 0xD8;
        *(s16 *)((u8 *)panel + 0x18) = 0x10A;
        *(s16 *)((u8 *)panel + 0x1A) = 0;
        *(s16 *)((u8 *)panel + 0x1C) = 0;
        *(u8 *)((u8 *)panel + 0x1E) = 0xFF;
        *(u8 *)((u8 *)panel + 0x1F) = 0xFF;
        *(u8 *)((u8 *)panel + 0x20) = 0xFF;
        *(u8 *)((u8 *)panel + 0x21) = 0xFF;
        *(s16 *)((u8 *)panel + 0x22) = 0x1F4;
        *(s16 *)((u8 *)panel + 0x24) = 0;
        *(f32 *)((u8 *)panel + 0x28) = 1.0f;
        *(f32 *)((u8 *)panel + 0x2C) = 1.0f;
        *(f32 *)((u8 *)panel + 0x30) = 1.0f;
        *(u32 *)((u8 *)panel + 0x34) = 0;
        *(u32 *)((u8 *)panel + 0x38) = 0;
        *(void **)panel = lbl_80292208;
        fn_80142060((u8 *)r12 + 0x3C);
        *(void **)panel = (u8 *)base + 0x110;
        *(u32 *)((u8 *)panel + 0x48) = 0;
        *(u8 *)((u8 *)panel + 0x4C) = 1;
        *(s16 *)((u8 *)panel + 0x4E) = 0;
        *(s16 *)((u8 *)panel + 0x50) = -1;
        *(s16 *)((u8 *)panel + 0x52) = -1;
        *(s16 *)((u8 *)panel + 0x54) = 0x20;
        *(s16 *)((u8 *)panel + 0x56) = 0x10;
        *(s16 *)((u8 *)panel + 0x58) = 0;
        fn_80142060((u8 *)panel + 0x5C);
        ((VObj *)panel)->v8();
    }
    {
        void *panel = (void *)pm0;
        *(s16 *)((u8 *)panel + 8) = 0x82;
        *(u8 *)((u8 *)panel + 0x4C) = 0;
        ret = fn_8013AC54(obj);
        if (*(void **)((u8 *)panel + 0x48) != ret) {
            *(void **)((u8 *)panel + 0x48) = ret;
            link = (u8 *)panel + 0x60;
            sp24 = link;
            sp20 = *(void **)((u8 *)panel + 0x64);
            fn_80136F2C(&sp1C, (u8 *)panel + 0x5C, &sp20, &sp24);
            i = 0;
            while (i < fn_8003701C(ret)) {
                if (fn_80037004(ret, i) != NULL) {
                    sp28 = fn_80037004(ret, i);
                    spC = link;
                    fn_8013FCE0(&sp8, (u8 *)panel + 0x5C, &spC, &sp28);
                }
                i = (u8)(i + 1);
            }
            sp2C = ret;
            sp18 = ret;
            sp14 = ret;
            sp10 = ret;
            fn_80181DF0((u8 *)panel + 0x5C, &sp10);
        }
        *(u32 *)((u8 *)panel + 0x34) |= 0x10;
        fn_801400F4(arg0, panel);
    }
    if (((s32 *)&live2)[0] == ((s32 *)&live3)[0]) {
        /* keep live2/live3 across function */
    }
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

s32 fn_80180E2C(s32 arg0);
#pragma cplusplus on
extern "C" void fn_80180ED4(void *arg0);


extern "C" void *fn_80180F24(void *arg0, s16 arg1);
#pragma cplusplus reset
/* Create the unit-info title (id 0x80) and caption (id -0x1000) widgets and attach them to parent. */
void fn_80180F84(void *parent);


void fn_801812A0(void);
#pragma opt_common_subs off
void fn_801812CC(void *arg0);
#pragma cplusplus on
extern "C" void fn_80181328(void *arg0);


extern "C" void fn_80181354(void *arg0);
#pragma use_lmw_stmw on
extern "C" void fn_80181454(void *arg0, void *arg1);

extern "C" void fn_80181608(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma scheduling off
#pragma scheduling reset
#pragma cplusplus reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_80036A24(s32, s16);
extern "C" void fn_80157700(s32, s16, u8, s32);
extern "C" void fn_80157930(s32, s32, s16, s16, s32, s32);
extern "C" void fn_8018179C(void *arg0);
#pragma use_lmw_stmw on
extern "C" void fn_80181840(void *arg0, s16 arg1, s16 arg2, s32 unused, void *unit, u8 flag);
#pragma use_lmw_stmw reset

#pragma cplusplus reset

u8 fn_80181B9C(void *arg0, void *arg1);
#pragma scheduling on
#pragma peephole on
