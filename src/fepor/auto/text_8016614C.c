// Segment 0x8016614c-0x801669b0 of fepor unit text_80163200 (tools/carve.py).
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


u32 fn_8016614C(void *arg0, s32 arg1)
{
  extern u8 lbl_80330708[];
  s32 tmp;
  u32 var_r6;
  u32 temp;
  u8 flag;
  tmp = (s32) arg0;
  tmp = tmp + (arg1 << 2);
  var_r6 = *((u32 *) (tmp + 0x14));
  if (arg1 == 2)
  {
    return var_r6;
  }
  if (arg1 == 3)
  {
    arg1 = 2;
  }
  flag = lbl_80330708[0xA6];
  if (flag == 1)
  {
    arg0 = (void *) (((u32 *) arg0) + arg1);
    temp = ((u32 *) arg0)[9];
    if (temp)
    {
      var_r6 = temp;
    }
  }
  else
    if (flag == 2)
  {
    arg0 = (void *) (((u32 *) arg0) + arg1);
    temp = ((u32 *) arg0)[12];
    if (temp)
    {
      var_r6 = temp;
    }
  }
  return var_r6;
}

u8 fn_801661CC(void *arg0) {
    extern u8 lbl_80330708[];
    switch ((s32) lbl_80330708[0xA6]) { /* irregular */
    case 0:
        return M2C_FIELD(arg0, u8 *, 0x3D);
    case 1:
        return M2C_FIELD(arg0, u8 *, 0x3E);
    case 2:
        return M2C_FIELD(arg0, u8 *, 0x3F);
    case 3:
        return M2C_FIELD(arg0, u8 *, 0x40);
    default:
        return 0U;
    }
}

void fn_80166228(void) {
    void fn_8003F670(void *);
    void fn_80013D4C(void);
    void *p = *(void **)&lbl_803680E8;
    if (p != NULL) {
        fn_8003F670(p);
    }
    fn_80013D4C();
}

void fn_80166258(s32 id) {
 extern u8 lbl_802778A8[];
 void *fn_80019F04(int); void sprintf(char *,const char *,...);
 void fn_80013E24(char *); void *fn_8003FCCC(char *);
 void fn_8005C4C4(char *,s32);
 char buffer[0x20]; u8 *obj;
 obj=(u8 *)fn_80019F04(id);
 sprintf(buffer,(char *)(lbl_802778A8+0xCE),*(u32 *)(obj+8));
 fn_80013E24(buffer);
 if(*(u32 *)(obj+0xC)==0U) { lbl_803680E8=(void *)0; }
 else {
 sprintf(buffer,(char *)(lbl_802778A8+0xDD),*(u32 *)(obj+0xC));
 lbl_803680E8=fn_8003FCCC(buffer);
 fn_8005C4C4(buffer,4);
 }
}

void *fn_801662F0(void **arg0) {
    extern u16 lbl_802778A8[];
    void *fn_8000E0E4(void *);
    void *v;

    v = *arg0;
    if (v == NULL) {
        return (u8 *)lbl_802778A8 + 0xE7;
    }
    return fn_8000E0E4(v);
}

#pragma cplusplus on
#pragma global_optimizer off
#pragma use_lmw_stmw on
extern "C" void fn_8016632C(void *arg0) {
    extern const f32 lbl_8036A8F0;
    extern const f32 lbl_8036A8F4;
    extern const f32 lbl_8036A8F8;
    extern const f32 lbl_8036A8FC;
    extern const f32 lbl_8036A900;
    extern const f32 lbl_8036A904;
    extern const f32 lbl_8036A908;
    extern const f32 lbl_8036A90C;
    extern const f32 lbl_8036A910;
    extern const f32 lbl_8036A914;
    extern const f32 lbl_8036A918;
    extern const f32 lbl_8036A91C;
    extern const f32 lbl_8036A920;
    extern const f32 lbl_8036A924;
    extern char lbl_80277990[];
    void fn_800C9ABC(void *, void *, void *);
    void fn_800C9A60(void *, s32);
    void *fn_800E7DA4(void *, void *);
    s32 fn_800E4F0C(void *, void *);
    void fn_800E4E7C(void *, void *, void *);
    void fn_800E7D10(void *, void *);
    void fn_800E7C94(void *, void *, f32, s32);
    void fn_800DB9E8(f32 *, void *);
    void fn_800DBA50(f32 *, void *);
    void *GXPeekZ(s32, s32, void *);
    f32 PSVECMag(f32 *);
    void PSVECNormalize(f32 *, f32 *);
    s32 fn_800E7EA0(void *);
    void fn_800DBBC8(f32 *, void *);
    f32 PSVECDistance(f32 *, f32 *);
    void PSVECSubtract(f32 *, f32 *, f32 *);
    u8 *fn_80067440(s32);
    void PSVECScale(f32 *, f32 *, f32);
    void PSVECAdd(f32 *, f32 *, f32 *);
    f32 zero[3];
    f32 pos[3];
    f32 dir[3];
    f32 tmp[3];
    f32 delta[3];
    u8 str0[0xC];
    u8 str1[0xC];
    f32 sun[3];
    u8 str2[0xC];
    f32 view[3];
    f32 proj[3];
    u8 str3[0xC];
    u8 str4[0xC];
    f32 camPos[3];
    s32 screen[2];
    s32 pair[2];
    s32 hit;
    s32 scratch0;
    s32 scratch1;
    s32 scratch2;
    s32 scratch3;
    s32 scratch4;
    void *inner;
    f32 dist;
    f32 sy;
    f32 sx;
    f32 scaleFactor;
    s32 iy;
    s32 ix;
    s32 fade;
    s32 i;
    s32 alpha;
    void *found;
    u8 lr;
    u8 lg;
    u8 lb;

    inner = *(void **)arg0;
    screen[1] = 0;
    screen[0] = 0;
    zero[2] = lbl_8036A8F0;
    zero[1] = lbl_8036A8F0;
    zero[0] = lbl_8036A8F0;

    fn_800C9ABC(str0, lbl_80277990, &scratch0);
    found = fn_800E7DA4(inner, str0);
    fn_800C9A60(str0, -1);

    if (found != 0) {
        if (fn_800E4F0C(found, lbl_80277990 + 5) == -1) {
            fn_800C9ABC(str1, lbl_80277990 + 9, &scratch1);
            fn_800E7D10(inner, str1);
            fn_800C9A60(str1, -1);
            return;
        } else {
            fn_800E4E7C(sun, found, lbl_80277990 + 5);
            {
                ((LensFlareView *)arg0)->setPosition(sun[0], sun[1], sun[2]);
            }
        }
    } else {
        fn_800C9ABC(str2, lbl_80277990 + 9, &scratch2);
        fn_800E7D10(inner, str2);
        fn_800C9A60(str2, -1);
        return;
    }

    fn_800DB9E8(view, arg0);
    fn_800DBA50(proj, arg0);
    {
        f32 zeroF;
        f32 py;
        f32 px;
        py = proj[1];
        px = proj[0];
        zeroF = lbl_8036A8F0;
        sx = lbl_8036A8F4 * px + lbl_8036A8F4;
        sy = lbl_8036A8F8 * (-py) + lbl_8036A8F8;
        pos[0] = px;
        pos[1] = py;
        pos[2] = zeroF;
    }

    if (sx >= lbl_8036A8F0 && sx < lbl_8036A8FC && sy >= lbl_8036A8F0 && sy < lbl_8036A900) {
        GXPeekZ((s32)sx, (s32)sy, &hit);
    } else {
        hit = 0;
    }

#if TARGET_PC
    if (fe9_wide()) { /* 16:9: the camera is widened, the flare's pictures lie in 4:3 space */
        pos[0] *= 4.0f / 3.0f;
        sx = lbl_8036A8F4 * pos[0] + lbl_8036A8F4;
    }
#endif
    if ((u32)hit <= 0xFFC000u) {
        fn_800C9ABC(str3, lbl_80277990 + 9, &scratch3);
        fn_800E7C94(inner, str3, lbl_8036A904, 1);
        fn_800C9A60(str3, -1);
    } else {
        fn_800C9ABC(str4, lbl_80277990 + 9, &scratch4);
        fn_800E7C94(inner, str4, lbl_8036A908, 1);
        fn_800C9A60(str4, -1);
    }

    delta[0] = pos[0] - *(f32 *)((u8 *)arg0 + 0x12C);
    delta[1] = pos[1] - *(f32 *)((u8 *)arg0 + 0x130);
    if (PSVECMag(delta) == lbl_8036A8F0) {
        *(f32 *)((u8 *)arg0 + 0x144) += *(f32 *)((u8 *)arg0 + 0x138);
        *(f32 *)((u8 *)arg0 + 0x148) += *(f32 *)((u8 *)arg0 + 0x13C);
        *(f32 *)((u8 *)arg0 + 0x138) *= lbl_8036A90C;
        *(f32 *)((u8 *)arg0 + 0x13C) *= lbl_8036A90C;
    } else {
        PSVECNormalize(delta, delta);
        *(f32 *)((u8 *)arg0 + 0x138) = lbl_8036A910 * delta[0];
        *(f32 *)((u8 *)arg0 + 0x13C) = lbl_8036A910 * delta[1];
        *(f32 *)((u8 *)arg0 + 0x148) = lbl_8036A8F0;
        *(f32 *)((u8 *)arg0 + 0x144) = lbl_8036A8F0;
    }
    *(f32 *)((u8 *)arg0 + 0x12C) = pos[0];
    *(f32 *)((u8 *)arg0 + 0x130) = pos[1];
    pos[0] += *(f32 *)((u8 *)arg0 + 0x144);
    pos[1] += *(f32 *)((u8 *)arg0 + 0x148);

    {
        void *cam = (void *)fn_800E7EA0(inner);
        fn_800DBBC8(camPos, cam);
    }
    scaleFactor = lbl_8036A914 + camPos[2];
    scaleFactor /= lbl_8036A918;
    dist = PSVECDistance(zero, pos);
    PSVECSubtract(zero, pos, dir);
    if (PSVECMag(dir) == lbl_8036A8F0) {
        return;
    }
    PSVECNormalize(dir, dir);

    {
        u8 *light = fn_80067440(0);
        lr = light[4];
        lg = light[5];
        lb = light[6];
    }
    if (dist > lbl_8036A91C) {
        alpha = 0;
    } else if (dist <= lbl_8036A8F0) {
        alpha = 0xFF;
    } else {
        alpha = (s32)(lbl_8036A920 * (lbl_8036A91C - dist * dist));
    }

    iy = (s32)sy;
    ix = (s32)sx;

    for (i = 0; i < 16; i++) {
        f32 sc = *(f32 *)((u8 *)arg0 + 0xEC);
        if (lbl_8036A8F0 == sc) {
            void *child = *(void **)((u8 *)arg0 + 0xAC);
            if (child != 0) {

                ((LensFlareView *)child)->setScreen(ix, iy);
                child = *(void **)((u8 *)arg0 + 0xAC);

                ((LensFlareView *)child)->setColor(lr, lg, lb, (u8)alpha);
            }
        } else {
            void *child;
            void (**vt)(void);
            PSVECScale(dir, tmp, scaleFactor * (sc * dist));
            PSVECAdd(pos, tmp, tmp);
            tmp[0] = lbl_8036A8F4 * tmp[0] + lbl_8036A8F4;
            tmp[1] = lbl_8036A8F8 * (-tmp[1]) + lbl_8036A8F8;
            screen[0] = (s32)tmp[0];
            screen[1] = (s32)tmp[1];
            child = *(void **)((u8 *)arg0 + 0xAC);
            if (child != 0) {
                pair[0] = screen[0];
                pair[1] = screen[1];

                ((LensFlareView *)child)->setPoint(pair);
                child = *(void **)((u8 *)arg0 + 0xAC);

                ((LensFlareView *)child)->setColor(lr, lg, lb, (u8)alpha);
            }
        }
        arg0 = (void *)((u8 *)arg0 + 4);
    }

    {
        f32 d2 = dist * lbl_8036A924;
        void **vtbl;
        void *rect;
        void (**vt)(void);
        if (d2 > lbl_8036A91C) {
            fade = 0;
        } else if (d2 <= lbl_8036A8F0) {
            fade = 0xFF;
        } else {
            fade = (s32)(lbl_8036A920 * (lbl_8036A91C - d2));
        }

        rect = ((LensFlareOwner *)inner)->find(lbl_80277990 + 0x13, lbl_80277990 + 0x18);

        ((LensFlareView *)rect)->setColor(lr, lg, lb, (u8)fade);
    }
}
#pragma use_lmw_stmw reset
#pragma global_optimizer reset
#pragma cplusplus reset
extern u16 lbl_8028DED0[];
void *fn_80166940(void *arg0, s16 arg1) {
    void fn_800DF724(void *, s32);
    void fn_800C428C(void *);
    extern u8 lbl_80293CD0[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 0x40) = lbl_80293CD0;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 0x40) = lbl_8028DED0;
            fn_800DF724(arg0, 0);
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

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
extern "C" void fn_80180624(void *arg0);
#pragma global_optimizer off
extern "C" void fn_80180928(void *arg0);
#pragma global_optimizer on

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80180AC8(void *arg0);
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
