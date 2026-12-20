// Segment 0x801676ac-0x80168d3c of fepor unit text_80166DD0 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_80163200.c (tools/cut_fepor.py).
#include "common.h"
static inline s16 Ui_CursorRowY(s32 height, s32 row, s32 top) { return row * height + top; }
static inline s16 Ui_AverageCursorCoord(s16 target, s16 current) { return (current + (target + 1)) >> 1; }

static inline s16 Ui_GetCursorSlot_80163C98(void *self) { return *(s16 *)((u8 *)self + 0x4C); }
static inline u8 Ui_ItemCanTransfer_801752EC(void *unit, void *item, void *player) {
    u8 fn_80105BC0(void *, u8);
    u32 *fn_8001CB64(u32);
    if (!unit) return 1;
    if (unit == player) return 0;
    if (fn_80105BC0((u8 *)*(void **)((u8 *)unit + 0x18C) + 0x1C, 8)) {
        if ((*(u64 *)fn_8001CB64((u32)item) & 0x200ULL) != 0) return 0;
    }
    return 1;
}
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
    virtual void drawRow(s32, s32, s16, s32, u8);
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
    virtual void v0(); virtual void v1();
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
struct UnitItemListPanel {
    virtual void v0(); virtual void v1();
    virtual void prepDraw(s32);
    virtual void drawChild(s32);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual s32 getRowOffset();
    virtual void v10(); virtual void v11();
    virtual s32 getItemValue(u32 *);
    virtual void drawItem(s16, s32, s32, u32 *, s32);
    u8 pad04[0xA - 0x4];
    s16 left, top, right, bottom;
    s16 innerL, innerT, innerR, innerB;
    u8 pad1A[0x4A - 0x1A];
    u8 showFace;
    u8 showDim;
    u8 pad4C[0x54 - 0x4C];
    s16 rowHeight;
    u8 pad56[0x58 - 0x56];
    s32 unit;
    u8 pad5C[0x60 - 0x5C];
    s32 dimMode;
    s16 itemX;
    s16 itemY;
    s16 scissorRect[4];
    u8 pad70[0x78 - 0x70];
    u8 headerMode;
};
#pragma cplusplus reset
#pragma opt_common_subs off
static inline void init_761F8_base(void *p,s16 x,s16 y,s16 w,s16 h,s16 style) {
 extern u16 lbl_8028FDB0[],lbl_80292230[];
extern const f32 lbl_8036AB6C;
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
  extern const f32 lbl_8036AC2C;
extern const f32 lbl_8036AC30;
extern const f32 lbl_8036AC34;
extern const f32 lbl_8036AC40;
extern const f32 lbl_8036AC48;
extern const f32 lbl_8036AC5C;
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
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs off
extern "C" void fn_80163228(UnitItemListPanel *arg0, s32 arg1);
#pragma pop
#pragma cplusplus off
s32 fn_801635CC(void *arg0, void *arg1);


void fn_80163708(void *arg0);
#pragma push
#pragma cplusplus on
#pragma optimization_level 1
#pragma use_lmw_stmw on
#pragma opt_common_subs off
extern "C" void fn_80163728(void *arg0, void *arg1);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80163974(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma pop

#pragma push
#pragma opt_common_subs off
void fn_80163C98(s32 *arg0, void *arg1);
#pragma pop
s32 fn_80163D14(void *arg0, void *arg1);


void fn_80163E50(void *arg0);
#pragma cplusplus on
extern "C" void fn_80163E70(void *arg0);
#pragma cplusplus reset

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80163E9C(void *arg0);
#pragma pop
#pragma push
#pragma cplusplus on
#pragma optimization_level 2
#pragma opt_propagation off
#pragma use_lmw_stmw on
extern "C" void fn_80164350(void *arg0, void *arg1);
#pragma pop
#pragma cplusplus on
#pragma use_lmw_stmw on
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
#pragma push
#pragma optimization_level 4
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8016533C(void *arg0, s32 arg1);
#pragma pop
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
#pragma push
#pragma opt_propagation off
void *fn_801669B0(void *self,void *owner,void *xml);
#pragma pop
void fn_80166AE8(s32 x, s32 y, void *msg, void *parent);
#pragma use_lmw_stmw reset

void fn_80166CB0(s32 arg0);


s32 fn_80166D8C(void *);
#pragma use_lmw_stmw on
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
#pragma opt_strength_reduction off
void fn_80166DD0(void *arg0, void **arg1, f32 farg0, f32 farg1);
#pragma pop
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_80167190(void *arg0, void *arg1, f32 farg0, f32 farg1);


void fn_801673D0(void *arg0);
#pragma use_lmw_stmw reset

void fn_8016746C(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);


void fn_8016758C(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma push
#pragma use_lmw_stmw on
void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
extern const f32 lbl_8036A92C;
static inline void DrawLines2(u8 *line, s16 tx, s32 ty) {
    s32 n;
    s16 px = ty;
    for (n = 0; n < 2; n++, line += 0x40) {
        if ((u32)line + 4 != 0) {
            fn_8001003C(tx, (s16)(px + (n + 1) * 0x18), 2, 0, 0,
                         (1.0f), lbl_8036A92C, (char *)line + 4);
        }
    }
}
void fn_801676AC(u8 *self, s32 arg1) {
    void *memset(void *, s32, s32);
    void fn_8000C188(s32);
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_8000A258(void);
    void fn_80009B8C(s32);
    void fn_8000A248(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8008BF68(s32, s32, s32);
    u8 * fn_8018D900(u8);
    void **fn_8006EDD8(void *, s32);
    void fn_80009F90(void*, s32, u16);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_800075D8(void);
    void fn_80007884(void);
    void fn_8000A174(s32, u16);
    void fn_80009BC0(void (*)(void), s32);
    void fn_80009B98(void);
    void fn_80168DE0(void);
    void *fn_8001CB64(void *);
    char *fn_8001E5D0(u8, u8);
    char *fn_8000E0E4(void *);
    s32 fn_80010B78(void *, s32, f32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void *fn_8001CDE4(u8);
    u8 fn_8001D37C(void *);
    u8 fn_8001D500(void *);
    u8 fn_8001D47C(void *);
    u8 fn_8001D3FC(void *);
    u8 fn_8001DDB4(void *);
    u8 fn_8001DDBC(void *);
    s32 strcmp(void *, void *);
    s32 sprintf(char *, const char *, ...);
    char *strcpy(char *, const char *);
    extern u8 lbl_80330D68[];
    extern u8 lbl_80277A20[];
    extern const u32 lbl_8036A928;
    extern const f32 lbl_8036A92C, lbl_8036A944;
    extern const f32 lbl_8036A954, lbl_8036A958, lbl_8036A964;
    extern const f32 lbl_8036A970, lbl_8036A974, lbl_8036A978, lbl_8036A97C;
    extern const f32 lbl_8036A980, lbl_8036A984, lbl_8036A988;
    extern const f32 lbl_8036A98C, lbl_8036A990;

    typedef union { u32 word; u8 byte[4]; } PopupColor;
    char text[0x18];
    PopupColor color;
    PopupColor initial;
    volatile PopupColor c9, c0, c1, c2, c3, c4, c5, c6, c7, c8;
    s16 tx, ty, px;
    s32 n;
    u8 *line;
    s32 width;
    register f32 f31, f30, f29, f28, f27, f26, f25, f24, f23, f22;
    u8 *cp;
    u8 *item;
    u8 *data;
    u8 type, maxRange;
    s32 minRange;
    u16 h, w;
    u16 *dim;
    f32 xmax, ymax;
    char *msg;
    void *rank;

    if ((*(u32 *)self & 1) && *(s32 *)(self + 0xCC) <= 0) {
        memset(lbl_80330D68, 0, 0x124);
        fn_8000C188(arg1);
        return;
    }
    if (*(s32 *)(self + 0xCC) > 0) {
        s32 step;
        *(s32 *)(self + 0xCC) -= 1;
        step = 8 - *(s32 *)(self + 0xCC);
        *(f32 *)(self + 0xDC) = fn_800067BC(4, *(f32 *)(self + 0xE4), *(f32 *)(self + 0xEC), (f32)step, lbl_8036A970);
        *(f32 *)(self + 0xE0) = fn_800067BC(4, *(f32 *)(self + 0xE8), *(f32 *)(self + 0xF0), (f32)step, lbl_8036A970);
        *(f32 *)(self + 0xF4) = fn_800067BC(4, *(f32 *)(self + 0xFC), *(f32 *)(self + 0x104), (f32)step, lbl_8036A970);
        *(f32 *)(self + 0xF8) = fn_800067BC(4, *(f32 *)(self + 0x100), *(f32 *)(self + 0x108), (f32)step, lbl_8036A970);
        *(f32 *)(self + 0x10C) = fn_800067BC(4, *(f32 *)(self + 0x114), *(f32 *)(self + 0x11C), (f32)step, lbl_8036A970);
        *(f32 *)(self + 0x110) = fn_800067BC(4, *(f32 *)(self + 0x118), *(f32 *)(self + 0x120), (f32)step, lbl_8036A970);
    }
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
    if (!(*(u32 *)self & 1) && !(*(u32 *)self & 2)) {
        fn_8000A258();
        fn_80009D74(lbl_8036A92C, lbl_8036A92C, lbl_8036A974, (1.0f));
        fn_8000A248();
        fn_8008BF68((s32)(lbl_8036A978 + *(f32 *)(self + 0xDC) - lbl_8036A970),
                           (s32)(lbl_8036A974 + *(f32 *)(self + 0xE0)), 1);
    }

    f27 = (1.0f);
    f26 = f27;
    f25 = *(f32 *)(self + 0x10C);
    f24 = *(f32 *)(self + 0x110);
    switch (*(s16 *)(self + 0xD8)) {
    case 1:
        initial.word = lbl_8036A928;
        color.byte[0] = initial.byte[0];
        color.byte[1] = initial.byte[1];
        color.byte[2] = initial.byte[2];
        color.byte[3] = initial.byte[3];
        break;
    default:
        cp = fn_8018D900(1);
        color.byte[0] = cp[0];
        color.byte[1] = cp[1];
        color.byte[2] = cp[2];
        color.byte[3] = cp[3];
        break;
    }
    fn_8000A258();
    fn_80009D74(lbl_8036A92C, lbl_8036A92C, lbl_8036A97C, (1.0f));
    fn_8000A248();
    if (*(f32 *)(self + 0x10C) < (128.0f)) {
        f25 = (128.0f);
        f27 = *(f32 *)(self + 0x10C) * lbl_8036A980;
    }
    if (*(f32 *)(self + 0x110) < (64.0f)) {
        f24 = (64.0f);
        f26 = *(f32 *)(self + 0x110) * lbl_8036A984;
    }
    if (*(s16 *)(self + 0xD8) == 1) {
        register f32 y = *(f32 *)(self + 0xF8);
        register f32 x = *(f32 *)(self + 0xF4);
        c9.word = color.word;
        dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 9);
        h = dim[1];
        w = dim[0];
        fn_8000A258();
        fn_80009F90(*(void **)(self + 0xC4), 9, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(x, y, lbl_8036A92C, lbl_8036A92C);
        fn_80007818((64.0f) * f27 + x, lbl_8036A964 * f26 + y, (f32)h, (f32)w);
        fn_800076AC(c9.byte[0], c9.byte[1], c9.byte[2], 0xFF);
        fn_800075D8();
        fn_80007884();
    } else {
        register f32 y = *(f32 *)(self + 0xF8);
        register f32 x = *(f32 *)(self + 0xF4);
        c0.word = color.word;
        dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 0);
        h = dim[1];
        w = dim[0];
        fn_8000A258();
        fn_80009F90(*(void **)(self + 0xC4), 0, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(x, y, lbl_8036A92C, lbl_8036A92C);
        fn_80007818((64.0f) * f27 + x, lbl_8036A964 * f26 + y, (f32)h, (f32)w);
        fn_800076AC(c0.byte[0], c0.byte[1], c0.byte[2], 0xFF);
        fn_800075D8();
        fn_80007884();
    }

    {
        register f32 x, y;
        f32 span, border;
        x = (64.0f) * f27 + *(f32 *)(self + 0xF4);
        y = *(f32 *)(self + 0xF8);
        c1.word = color.word;
        dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 1);
        h = dim[1];
        w = dim[0];
        fn_8000A258();
        fn_80009F90(*(void **)(self + 0xC4), 1, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(x, y, lbl_8036A92C, lbl_8036A92C);
        span = lbl_8036A988;
        border = lbl_8036A964;
        span = f25 - span;
        f31 = border * f26;
        fn_80007818(span * f27 + x, y + f31, (f32)h, (f32)w);
        fn_800076AC(c1.byte[0], c1.byte[1], c1.byte[2], 0xFF);
        fn_800075D8();
        fn_80007884();
    }

    {
        register f32 x, y;
        f28 = (f25 - lbl_8036A964) * f27;
        y = *(f32 *)(self + 0xF8);
        x = *(f32 *)(self + 0xF4) + f28;
        c2.word = color.word;
        dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 2);
        h = dim[1];
        w = dim[0];
        fn_8000A258();
        fn_80009F90(*(void **)(self + 0xC4), 2, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(x, y, lbl_8036A92C, lbl_8036A92C);
        ymax = y + f31;
        f30 = lbl_8036A964 * f27;
        fn_80007818(x + f30, ymax, (f32)h, (f32)w);
        fn_800076AC(c2.byte[0], c2.byte[1], c2.byte[2], 0xFF);
        fn_800075D8();
        fn_80007884();
    }

    {
        register f32 x;
        f23 = *(f32 *)(self + 0xF8) + f31;
        x = *(f32 *)(self + 0xF4);
        c3.word = color.word;
        dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 3);
        h = dim[1];
        w = dim[0];
        fn_8000A258();
        fn_80009F90(*(void **)(self + 0xC4), 3, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(x, f23, lbl_8036A92C, lbl_8036A92C);
        xmax = x + f30;
        f29 = (f24 - (64.0f)) * f26;
        fn_80007818(xmax, f23 + f29, (f32)h, (f32)w);
        fn_800076AC(c3.byte[0], c3.byte[1], c3.byte[2], 0xFF);
        fn_800075D8();
        fn_80007884();
    }

    f22 = *(f32 *)(self + 0xF8) + f31;
    f23 = *(f32 *)(self + 0xF4) + f30;
    c4.word = color.word;
    dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 4);
    h = dim[1];
    w = dim[0];
    fn_8000A258();
    fn_80009F90(*(void **)(self + 0xC4), 4, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(f23, f22, lbl_8036A92C, lbl_8036A92C);
    f27 = (f25 - (64.0f)) * f27;
    fn_80007818(f23 + f27, f22 + f29, (f32)h, (f32)w);
    fn_800076AC(c4.byte[0], c4.byte[1], c4.byte[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    f23 = *(f32 *)(self + 0xF8) + f31;
    f22 = *(f32 *)(self + 0xF4) + f28;
    c5.word = color.word;
    dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 5);
    h = dim[1];
    w = dim[0];
    fn_8000A258();
    fn_80009F90(*(void **)(self + 0xC4), 5, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(f22, f23, lbl_8036A92C, lbl_8036A92C);
    fn_80007818(f22 + f30, f23 + f29, (f32)h, (f32)w);
    fn_800076AC(c5.byte[0], c5.byte[1], c5.byte[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    f29 = (f24 - lbl_8036A964) * f26;
    f22 = *(f32 *)(self + 0xF4);
    f23 = *(f32 *)(self + 0xF8) + f29;
    c6.word = color.word;
    dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 6);
    h = dim[1];
    w = dim[0];
    fn_8000A258();
    fn_80009F90(*(void **)(self + 0xC4), 6, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(f22, f23, lbl_8036A92C, lbl_8036A92C);
    fn_80007818(f22 + f30, f23 + f31, (f32)h, (f32)w);
    fn_800076AC(c6.byte[0], c6.byte[1], c6.byte[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    f23 = *(f32 *)(self + 0xF8) + f29;
    f22 = *(f32 *)(self + 0xF4) + f30;
    c7.word = color.word;
    dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 7);
    h = dim[1];
    w = dim[0];
    fn_8000A258();
    fn_80009F90(*(void **)(self + 0xC4), 7, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(f22, f23, lbl_8036A92C, lbl_8036A92C);
    fn_80007818(f22 + f27, f23 + f31, (f32)h, (f32)w);
    fn_800076AC(c7.byte[0], c7.byte[1], c7.byte[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    f23 = *(f32 *)(self + 0xF8) + f29;
    f22 = *(f32 *)(self + 0xF4) + f28;
    c8.word = color.word;
    dim = (u16 *)*fn_8006EDD8(*(void **)(self + 0xC4), 8);
    h = dim[1];
    w = dim[0];
    fn_8000A258();
    fn_80009F90(*(void **)(self + 0xC4), 8, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(f22, f23, lbl_8036A92C, lbl_8036A92C);
    fn_80007818(f22 + f30, f23 + f31, (f32)h, (f32)w);
    fn_800076AC(c8.byte[0], c8.byte[1], c8.byte[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    if (*(u32 *)self & 1) {
        return;
    }
    tx = lbl_8036A98C + *(f32 *)(self + 0xF4);
    ty = lbl_8036A990 + *(f32 *)(self + 0xF8);
    fn_8000A258();
    {
        f32 zero = lbl_8036A92C;
        f32 one = (1.0f);
        fn_80009D74(zero, zero, one, one);
    }
    fn_8000A174(0, 0x13);
    fn_80009BC0(fn_80168DE0, 0);
    fn_8000A248();
    item = *(u8 **)(self + 0xC8);
    if (item != NULL) {
        data = *(u8 **)item;
        if ((type = data != NULL ? data[0x12] : 0xC) == 7 && (*(u64 *)fn_8001CB64(item) & 4ULL) != 0) {
            data = **(u8 ***)(self + 0xC8);
            msg = fn_8000E0E4(fn_8001E5D0(data != NULL ? data[0x12] : 0xC, 0));
            fn_8001003C(tx, ty, 6, 0, 1, (1.0f), lbl_8036A92C, msg);
            data = **(u8 ***)(self + 0xC8);
            msg = fn_8000E0E4(fn_8001E5D0(data != NULL ? data[0x12] : 0xC, 0));
            px = fn_80010B78(msg, -1, (1.0f)) + (s32)tx + 6;
            data = **(u8 ***)(self + 0xC8);
            rank = fn_8001CDE4(data != NULL ? data[0x16] : 0);
            fn_8001003C(px, ty, 2, 0, 0, (1.0f), lbl_8036A92C, (char *)lbl_80277A20 + 0x87, rank);
            sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D37C(*(void **)(self + 0xC8)));
            width = (s16)fn_80010B78(text, -1, (1.0f));
            msg = fn_8000E0E4(lbl_80277A20 + 0x8D);
            fn_8001003C((s16)(px + 0x1E), ty, 6, 0, 1, (1.0f), lbl_8036A92C, msg);
            maxRange = fn_8001D37C(*(void **)(self + 0xC8));
            fn_8001003C((s16)((s16)(px + 0x55) - width / 2), ty, 2, 0, 0,
                         (1.0f), lbl_8036A92C, (char *)lbl_80277A20 + 0x8A, (u8)maxRange);
            msg = fn_8000E0E4(lbl_80277A20 + 0x94);
            fn_8001003C((s16)(px + 0x6E), ty, 6, 0, 1, (1.0f), lbl_8036A92C, msg);
            px += 0xB4;
            data = **(u8 ***)(self + 0xC8);
            if (strcmp(data != NULL ? *(void **)data : NULL, lbl_80277A20 + 0x9B) == 0) {
                strcpy(text, fn_8000E0E4(lbl_80277A20 + 0xAA));
            } else {
                item = *(u8 **)(self + 0xC8);
                data = *(u8 **)item;
                minRange = data != NULL ? data[0x1D] : 0;
                if ((u8)minRange == (u8)fn_8001DDB4(*(void **)item)) {
                    data = **(u8 ***)(self + 0xC8);
                    minRange = data != NULL ? data[0x1D] : 0;
                    sprintf(text, (char *)lbl_80277A20 + 0xB5, (u8)minRange);
                } else {
                    if ((u8)fn_8001DDB4(**(void ***)(self + 0xC8)) != 0xFF) {
                        data = **(u8 ***)(self + 0xC8);
                        minRange = data != NULL ? data[0x1D] : 0;
                        maxRange = fn_8001DDB4(data);
                        sprintf(text, (char *)lbl_80277A20 + 0xB9, (u8)minRange, (u8)maxRange);
                    } else {
                        data = **(u8 ***)(self + 0xC8);
                        minRange = data != NULL ? data[0x1D] : 0;
                        msg = fn_8000E0E4(lbl_80277A20 + 0xC7);
                        sprintf(text, (char *)lbl_80277A20 + 0xC0, (u8)minRange, msg);
                    }
                    px += 0xC;
                }
            }
            width = (s16)fn_80010B78(text, -1, (1.0f));
            fn_8001003C((s16)((s32)px - width / 2), ty, 2, 0, 0, (1.0f), lbl_8036A92C, text);
            DrawLines2(self, tx, ty);
        } else {
            item = *(u8 **)(self + 0xC8);
            data = *(u8 **)item;
            if ((u8)(data != NULL ? data[0x12] : 0xC) == 0xB ||
                (u8)(data != NULL ? data[0x12] : 0xC) == 0xA) {
                line = self;
                px = (s16)ty;
                for (n = 0; n < 3; n++, px += 0x18, line += 0x40) {
                    if ((u32)line + 4 != 0) {
                        fn_8001003C(tx, (s16)px, 2, 0, 0, (1.0f), lbl_8036A92C, (char *)line + 4);
                    }
                }
            } else {
                px = tx;
                if ((u8)(data != NULL ? data[0x12] : 0xC) != 9) {
                    type = data != NULL ? data[0x12] : 0xC;
                    msg = fn_8000E0E4(fn_8001E5D0(type, fn_8001D500(item)));
                    fn_8001003C(tx, ty, 6, 0, 1, (1.0f), lbl_8036A92C, msg);
                    data = **(u8 ***)(self + 0xC8);
                    msg = fn_8000E0E4(fn_8001E5D0(data != NULL ? data[0x12] : 0xC, 0));
                    px = fn_80010B78(msg, -1, (1.0f)) + px;
                    px = (s16)(px + 6);
                    data = **(u8 ***)(self + 0xC8);
                    rank = fn_8001CDE4(data != NULL ? data[0x16] : 0);
                    fn_8001003C(px, ty, 2, 0, 0, (1.0f), lbl_8036A92C, (char *)lbl_80277A20 + 0x87, rank);
                    px += 0x1E;
                }
                sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D500(*(void **)(self + 0xC8)));
                width = (s16)fn_80010B78(text, -1, (1.0f));
                msg = fn_8000E0E4(lbl_80277A20 + 0xD2);
                fn_8001003C(px, ty, 6, 0, 1, (1.0f), lbl_8036A92C, msg);
                fn_8001003C((s16)((s16)((s16)px + 0x37) - width / 2), ty, 2, 0, 0,
                             (1.0f), lbl_8036A92C, text);
                px = (s16)px;
                sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D47C(*(void **)(self + 0xC8)));
                width = (s16)fn_80010B78(text, -1, (1.0f));
                msg = fn_8000E0E4(lbl_80277A20 + 0xD9);
                fn_8001003C((s16)(px + 0x50), ty, 6, 0, 1, (1.0f), lbl_8036A92C, msg);
                fn_8001003C((s16)((s16)(px + 0x87) - width / 2), ty, 2, 0, 0,
                             (1.0f), lbl_8036A92C, text);
                sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D3FC(*(void **)(self + 0xC8)));
                width = (s16)fn_80010B78(text, -1, (1.0f));
                msg = fn_8000E0E4(lbl_80277A20 + 0xE0);
                fn_8001003C((s16)(px + 0xA0), ty, 6, 0, 1, (1.0f), lbl_8036A92C, msg);
                fn_8001003C((s16)((s16)(px + 0xD7) - width / 2), ty, 2, 0, 0,
                             (1.0f), lbl_8036A92C, text);
                sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D37C(*(void **)(self + 0xC8)));
                width = (s16)fn_80010B78(text, -1, (1.0f));
                msg = fn_8000E0E4(lbl_80277A20 + 0x8D);
                fn_8001003C((s16)(px + 0xF0), ty, 6, 0, 1, (1.0f), lbl_8036A92C, msg);
                maxRange = fn_8001D37C(*(void **)(self + 0xC8));
                fn_8001003C((s16)((s16)(px + 0x127) - width / 2), ty, 2, 0, 0,
                             (1.0f), lbl_8036A92C, (char *)lbl_80277A20 + 0x8A, (u8)maxRange);
                msg = fn_8000E0E4(lbl_80277A20 + 0x94);
                fn_8001003C((s16)(px + 0x140), ty, 6, 0, 1, (1.0f), lbl_8036A92C, msg);
                data = **(u8 ***)(self + 0xC8);
                maxRange = data != NULL ? fn_8001DDBC(data) : 0;
                item = *(u8 **)(self + 0xC8);
                data = *(u8 **)item;
                minRange = data != NULL ? data[0x1D] : 0;
                if ((u8)minRange == maxRange) {
                    data = *(u8 **)item;
                    minRange = data != NULL ? data[0x1D] : 0;
                    sprintf(text, (char *)lbl_80277A20 + 0xB5, (u8)minRange);
                } else {
                    data = *(u8 **)item;
                    maxRange = data != NULL ? fn_8001DDBC(data) : 0;
                    data = **(u8 ***)(self + 0xC8);
                    minRange = data != NULL ? data[0x1D] : 0;
                    sprintf(text, (char *)lbl_80277A20 + 0xE8, (u8)minRange, (u8)maxRange);
                }
                width = (s16)fn_80010B78(text, -1, (1.0f));
                fn_8001003C((s16)((s16)(px + 0x17C) - width / 2), ty, 2, 0, 0,
                             (1.0f), lbl_8036A92C, text);
                line = self;
                px = (s16)ty;
                for (n = 0; n < 2; n++, line += 0x40) {
                    if ((u32)line + 4 != 0) {
                        fn_8001003C(tx, (s16)(px + (n + 1) * 0x18), 2, 0, 0,
                                     (1.0f), lbl_8036A92C, (char *)line + 4);
                    }
                }
            }
        }
    } else {
        line = self;
        px = (s16)ty;
        for (n = 0; n < 3; n++, px += 0x18, line += 0x40) {
            if ((u32)line + 4 != 0) {
                fn_8001003C(tx, (s16)px, 2, 0, 0, (1.0f), lbl_8036A92C, (char *)line + 4);
            }
        }
    }
    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
}
#pragma pop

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
#pragma push
#pragma optimization_level 4
extern "C" void *fn_8016915C(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
#pragma pop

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
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void fn_8016A1BC(void *arg0);
#pragma pop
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
#pragma push
#pragma opt_common_subs off
s32 fn_8016ACA8(void *arg0, void *panel, void *entry);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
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
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void fn_8016C3C8(void *arg0);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
void fn_8016CD1C(void *arg0, f32 fx, f32 fy);
#pragma pop
#pragma cplusplus off
static inline s32 SplitNewline2_8016D5A8(const char *src, char *buf, char *line1, char *line2, char **out) {
    char *strcpy(char *, const char *);
    void *memcpy(void *, const void *, s32);
    register char *dst;
    char *p;
    s32 i;
    s32 hasSecond = 0;
    strcpy(buf, src);
    dst = line1;
    strcpy(dst, buf);
    for (p = buf, i = 0; *p != 0; p++, i++) {
        if (*p == '\n') {
            memcpy(dst, buf, i);
            dst[i] = 0;
            strcpy(line2, p + 1);
            hasSecond = 1;
            break;
        }
    }
    *out = dst;
    return hasSecond;
}

void fn_8016D5A8(void *arg0, f32 farg0, f32 farg1);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void fn_8016DBA4(void *arg0, f32 farg0, f32 farg1);
#pragma pop
/* Draw the fullscreen map overlay: dim backdrop, then map and unit markers. */
void fn_8016E0E4(void *self);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma use_lmw_stmw off
void fn_8016E1B4(void *arg0);
#pragma pop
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

#pragma push
#pragma opt_common_subs off
#pragma optimization_level 4
#pragma opt_propagation off
#pragma cplusplus on
struct ConvoyPanel71004 {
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
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801439F0(void *, void *, void *);
static inline void Convoy_AddAllItems(void *panel, u8 *slot) {
    s32 i;
    for (i = 0; i < 0xC8; i++, slot += 8) {
        if (*(u32 *)slot != 0) {
            fn_801439F0(panel, slot, NULL);
        }
    }
}

extern "C" void fn_80171004(void *arg0);
#pragma cplusplus reset
#pragma pop
void *fn_80171218(void *p, s32 x, s32 y, s32 w, s32 style);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
extern "C" void fn_80171374(void *arg0);
#pragma opt_common_subs off
#pragma pop
#pragma cplusplus off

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
#pragma push
#pragma optimization_level 4
#pragma cplusplus on
extern "C" void fn_801723E8(void *arg0);
#pragma pop
#pragma cplusplus off

void fn_80172694(void *panel);
#pragma push
#pragma use_lmw_stmw on
void fn_8017279C(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
void fn_80172B74(void *arg0);


void fn_80172C44(void *arg0);


s32 fn_80172C68(void *arg0);


void fn_80172C9C(void *panel);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma push
#pragma optimization_level 4
extern "C" void fn_80172DA4(void *arg0);
#pragma pop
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
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
extern "C" void fn_8017369C(void *arg0);
#pragma pop
#pragma cplusplus off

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
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
extern "C" void fn_80176BB4(s32 arg0, void *arg1);
#pragma pop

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
#pragma push
#pragma optimize_for_size on
s32 fn_8017762C(void);
#pragma pop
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
#pragma push
#pragma opt_propagation off
s32 fn_801780B8(void *arg0);
#pragma pop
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
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_80178DCC(s32 a0, void *arg1);
#pragma pop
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


s32 fn_801795D0(void *arg0);


s32 fn_801796CC(void *menu, void *parent, void *item);


void *fn_80179800(void *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s16 arg5);


static inline void UiPanelC_SetMidHead(void *r8, s32 z)
{
    *(s32 *)((u8 *)r8 + 4) = z;
}
#pragma push
#pragma cplusplus on
#pragma optimization_level 3
extern "C" void *fn_8017992C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma pop
#pragma cplusplus on
extern "C" void *fn_80179BC8(void *p, s32 x, s32 y, s32 w, s32 h, s32 style);
#pragma opt_lifetimes reset
#pragma cplusplus off

s32 fn_80179D40(s32 arg0);


void *fn_80179D70(void *arg0, s16 arg1);
#pragma cplusplus on
#pragma global_optimizer on
struct Fn_80179DEC_Ctor {
    static inline void *callBase(void *p) {
        extern u8 lbl_80292208[];
        void fn_80142060(void *);
        *(void **)p = lbl_80292208;
        fn_80142060((u8 *)p + 0x3C);
        return p;
    }
    static inline void *initBase(void *p, s32 x, s32 y, s32 z) {
        extern u8 lbl_8028FDB0[], lbl_80292230[];
        extern f32 lbl_8036AB6C;
        s32 e1 = (s16)x;
        s32 e2 = (s16)y;
        *(void **)p = lbl_8028FDB0;
        *(s32 *)((u8 *)p + 4) = 0;
        *(void **)p = lbl_80292230;
        *(s16 *)((u8 *)p + 8) = -1;
        *(s16 *)((u8 *)p + 0xA) = (s16)x;
        *(s16 *)((u8 *)p + 0xC) = (s16)y;
        *(s16 *)((u8 *)p + 0xE) = (s16)(e1 + 0x108);
        *(s16 *)((u8 *)p + 0x10) = (s16)(e2 + 0x110);
        *(s16 *)((u8 *)p + 0x12) = 0;
        *(s16 *)((u8 *)p + 0x14) = 0;
        *(s16 *)((u8 *)p + 0x16) = 0x108;
        *(s16 *)((u8 *)p + 0x18) = 0x110;
        *(s16 *)((u8 *)p + 0x1A) = 0;
        *(s16 *)((u8 *)p + 0x1C) = 0;
        *(u8 *)((u8 *)p + 0x1E) = 0xFF;
        *(u8 *)((u8 *)p + 0x1F) = 0xFF;
        *(u8 *)((u8 *)p + 0x20) = 0xFF;
        *(u8 *)((u8 *)p + 0x21) = 0xFF;
        *(s16 *)((u8 *)p + 0x22) = (s16)z;
        *(s16 *)((u8 *)p + 0x24) = 0;
        *(f32 *)((u8 *)p + 0x28) = lbl_8036AB6C;
        *(f32 *)((u8 *)p + 0x2C) = lbl_8036AB6C;
        *(f32 *)((u8 *)p + 0x30) = lbl_8036AB6C;
        *(s32 *)((u8 *)p + 0x34) = 0;
        *(s32 *)((u8 *)p + 0x38) = 0;
        return callBase(p);
    }
    static inline void initMid(void *p) {
        extern u8 lbl_80293BB8[];
        *(void **)p = lbl_80293BB8;
        *(u8 *)((u8 *)p + 0x48) = 1;
        *(u8 *)((u8 *)p + 0x49) = 0;
        *(u8 *)((u8 *)p + 0x4A) = 1;
        *(u8 *)((u8 *)p + 0x4B) = 0;
        *(s16 *)((u8 *)p + 0x50) = -1;
        *(s16 *)((u8 *)p + 0x52) = -1;
        *(s16 *)((u8 *)p + 0x54) = 0x20;
        *(s32 *)((u8 *)p + 0x58) = 0;
        *(s32 *)((u8 *)p + 0x5C) = 0;
        *(s32 *)((u8 *)p + 0x60) = 3;
        *(s16 *)((u8 *)p + 0x64) = 0x14;
        *(s16 *)((u8 *)p + 0x66) = 0;
        *(s32 *)((u8 *)p + 0x70) = 0;
        (*(void (**)(void *))(*(u8 **)p + 0x28))(p);
    }
};
#pragma cplusplus on
#pragma opt_lifetimes off
extern "C" void *fn_80179DEC(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma opt_lifetimes reset
#pragma cplusplus off

#pragma cplusplus on
extern "C" void *fn_80179F8C(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

extern "C" void fn_80142060(void *);
static inline void UiPanel_InitBase(void *arg0, s16 *arg1, s16 *arg2, s32 arg3) {
    extern u8 lbl_8028FDB0[], lbl_80292230[], lbl_80292208[];
    extern const f32 lbl_8036AB6C;
    void *self;
    s16 y0;
    s16 x1;
    s16 x0;
    s16 y1;
    s32 zero;
    void *baseVtbl;
    f32 one;
    void *tmp;

    zero = 0;
    baseVtbl = lbl_80292230;
    self = arg0;
    y0 = arg1[1];
    x1 = arg2[0];
    x0 = arg1[0];
    *(void **)self = lbl_8028FDB0;
    *(s32 *)((u8 *)self + 4) = zero;
    *(void **)self = baseVtbl;
    one = lbl_8036AB6C;
    tmp = self;
    *(s16 *)((u8 *)self + 8) = -1;
    y1 = arg2[1];
    *(s16 *)((u8 *)self + 0xA) = x0;
    *(s16 *)((u8 *)self + 0xC) = y0;
    *(s16 *)((u8 *)self + 0xE) = (s16)(x0 + x1);
    *(s16 *)((u8 *)self + 0x10) = (s16)(y0 + y1);
    *(s16 *)((u8 *)self + 0x12) = zero;
    *(s16 *)((u8 *)self + 0x14) = zero;
    *(s16 *)((u8 *)self + 0x16) = x1;
    *(s16 *)((u8 *)self + 0x18) = y1;
    *(s16 *)((u8 *)self + 0x1A) = zero;
    *(s16 *)((u8 *)self + 0x1C) = zero;
    *(u8 *)((u8 *)self + 0x1E) = 0xFF;
    *(u8 *)((u8 *)self + 0x1F) = 0xFF;
    *(u8 *)((u8 *)self + 0x20) = 0xFF;
    *(u8 *)((u8 *)self + 0x21) = 0xFF;
    *(s16 *)((u8 *)self + 0x22) = arg3;
    *(s16 *)((u8 *)self + 0x24) = zero;
    *(f32 *)((u8 *)self + 0x28) = one;
    *(f32 *)((u8 *)self + 0x2C) = one;
    *(f32 *)((u8 *)self + 0x30) = one;
    *(s32 *)((u8 *)self + 0x34) = zero;
    *(s32 *)((u8 *)self + 0x38) = zero;
    *(void **)self = lbl_80292208;
    fn_80142060((u8 *)tmp + 0x3C);
}
#pragma push
#pragma optimization_level 4
extern "C" void *fn_8017A000(void *arg0, s16 *arg1, s16 *arg2, s32 arg3);
#pragma pop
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
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma use_lmw_stmw on
extern "C" void fn_8017AACC(void *arg0);
#pragma pop
#pragma push
#pragma optimization_level 3
#pragma opt_loop_invariants off
extern "C" void fn_8017AC8C(void *arg0, void *arg1);
#pragma pop
#pragma cplusplus on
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

#pragma push
#pragma cplusplus off
#pragma use_lmw_stmw on
void fn_8017B5F4(void *arg0, s16 arg1, s16 arg2, s32 arg3, void *arg4, s32 arg5, u8 arg6);
#pragma pop
void fn_8017B728(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5, u8 arg6);
#pragma use_lmw_stmw on
void fn_8017B810(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5, u8 arg6);
#pragma use_lmw_stmw reset
s32 fn_8017B8F8(s32 unused, s32 arg1);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_propagation off
void *fn_8017B908(void *arg0);
#pragma pop
void fn_8017BA98(s32 *arg0, void *arg1);


void fn_8017BB94(void *arg0);
#pragma use_lmw_stmw reset

#pragma scheduling off
s32 fn_8017BC94(void *arg0);
#pragma scheduling on
#pragma cplusplus off
s32 fn_8017BD58(void *arg0);


void fn_8017BE00(void *arg0);
#pragma push
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_8017BE54(void *arg0);
#pragma pop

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
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
static inline s16 GoldCost_CalculateInline(s32 unit, s16 qty) {
    f32 fn_80037818(s32, u8);
    u8 fn_80105BC0(s32, s32);
    extern f32 lbl_8036ABD8;
    s16 cost;
    s32 unitTmp = unit;
    if (qty == 0) return 0;
    cost = (s16)(lbl_8036ABD8 + fn_80037818(unitTmp, (u8)qty));
    if (fn_80105BC0(unitTmp + 0x1BC, 0x4B)) cost = (s16)((cost * 10) / 7);
    if (fn_80105BC0(unitTmp + 0x1BC, 0xB)) cost /= 2;
    if (cost < 1) cost = 1;
    return cost;
}

#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma inline_depth(8)
#pragma dont_inline off
static inline u32 GoldCost_CanIncreaseInline(void *panel) {
    u8 fn_8003D13C(s32);
    extern u8 lbl_80330708[];
    s32 funds;
    s32 unit;
    s16 cost;
    s32 diff;
    u32 can;
    s16 qty;
    s16 next;
    diff = (u8)fn_8003D13C(*(s32 *)((u8 *)panel + 0x40));
    qty = *(s16 *)((u8 *)panel + 0x3E);
    diff -= qty;
    can = (u32)(-diff & ~diff) >> 31;
    if (can) {
        next = qty + 1;
        unit = *(s32 *)((u8 *)panel + 0x40);
        funds = *(s32 *)(lbl_80330708 + 0x1C);
        cost = GoldCost_CalculateInline(unit, next);
        can = cost <= funds;
    }
    return can;
}

#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma inline_depth(8)
#pragma dont_inline off
void fn_8017C4BC(void *arg0);
#pragma dont_inline on
#pragma global_optimizer off
#pragma optimization_level 3
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_8017CC50(void *arg0, void *arg1);
#pragma pop
#pragma cplusplus reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma dont_inline reset

#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma use_lmw_stmw on
extern "C" void fn_8017CE1C(void *self, void *arg1);
#pragma pop
#pragma cplusplus off
typedef struct R_8017D4B8 { u8 pad[0xa]; s16 xa, xc, xe, x10; } R_8017D4B8;
void fn_8017D4B8(s32 *ret, const R_8017D4B8 *r);

s16 fn_8017D52C(void *arg0, s16 arg1);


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
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
#pragma use_lmw_stmw on
void fn_8017E5B0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma pop
#pragma use_lmw_stmw on
void fn_8017E8A0(void *);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_8017E8C0(void *arg0);
#pragma push
#pragma opt_common_subs off
#pragma opt_lifetimes off
void fn_8017EE3C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1);
#pragma pop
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
#pragma push
#pragma optimization_level 4
void fn_8017FEF8(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
#pragma use_lmw_stmw off
#pragma peephole off
#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
extern "C" void fn_80180084(void *self);
#pragma pop

extern "C" void fn_8018054C(void *arg0);
#pragma cplusplus reset
#pragma peephole reset
#pragma use_lmw_stmw reset

void fn_80180620(void);
#pragma push
#pragma cplusplus on
#pragma optimization_level 2
#pragma opt_propagation off
extern "C" void fn_80180624(void *arg0);
#pragma pop
#pragma cplusplus on
extern "C" void fn_80180928(void *arg0);
#pragma global_optimizer on

#pragma push
#pragma cplusplus on
#pragma opt_common_subs off
#pragma opt_propagation off
extern "C" void fn_80180AC8(void *arg0);
#pragma pop
#pragma cplusplus reset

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
#pragma push
#pragma cplusplus on
#pragma opt_common_subs off
extern "C" void fn_80181840(void *arg0, s16 arg1, s16 arg2, s32 unused, void *unit, u8 flag);
#pragma pop
#pragma cplusplus reset

#pragma cplusplus reset

u8 fn_80181B9C(void *arg0, void *arg1);
#pragma scheduling on
#pragma peephole on

