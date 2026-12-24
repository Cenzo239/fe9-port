// Segment of fepor unit text_80163200: the cut-down source does not compile, so this is the whole source it was cut from.
#include "common.h"
#if TARGET_PC /* a 32-bit game address that is compared with real pointers: a raw cast only works for
   loads and stores (rebased at the fault, docs/port/P3_BOOT.md 1), never for == on the Mac */
#define FE9_PTR(v) fe9_p32((u32)(v))
#else
#define FE9_PTR(v) (v)
#endif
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

void fn_80163200(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4) {
    *(s8*)((u8*)arg0 + 0) = arg1;
    *(s8*)((u8*)arg0 + 1) = arg2;
    *(s8*)((u8*)arg0 + 2) = arg3;
    *(s8*)((u8*)arg0 + 3) = arg4;
}

void fn_80163214(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    *(s16*)((u8*)arg0 + 0) = arg1;
    *(s16*)((u8*)arg0 + 2) = arg2;
    *(s16*)((u8*)arg0 + 4) = arg3;
    *(s16*)((u8*)arg0 + 6) = arg4;
}

void fn_80163228(void *arg0, s32 arg1) {
extern f32 lbl_8036A890,lbl_8036A894,lbl_8036A898;
void fn_80009C0C(f32);
void fn_8013F920(void *);
void *fn_8007BA4C(s32,s32);
u32 *fn_80037BD0(s32,s32);
s16 rect[4]; u8 color[4];
s16 i, step, x, mid, y;
u32 *item;
s32 offset;
void *face;
((void (*)(void *))(*(void ***)arg0)[4])(arg0);
fn_8008BBF8(0,0,(s16)(M2C_FIELD(arg0,s16 *,14)-M2C_FIELD(arg0,s16 *,10)),(s16)(M2C_FIELD(arg0,s16 *,16)-M2C_FIELD(arg0,s16 *,12)),0,255);
switch(M2C_FIELD(arg0,u8 *,0x78)) {
case 1: fn_8008B464(M2C_FIELD(arg0,s32 *,0x58),0,-98); break;
case 2: fn_8008BA80(M2C_FIELD(arg0,s32 *,0x58),0,-38,1); break;
}
((void (*)(void *,s32))(*(void ***)arg0)[5])(arg0,arg1);
{
s16 height=M2C_FIELD(arg0,s16 *,0x18)-M2C_FIELD(arg0,s16 *,0x14);
s16 width=M2C_FIELD(arg0,s16 *,0x16)-M2C_FIELD(arg0,s16 *,0x12);
M2C_FIELD(arg0,s16 *,0x68)=0;
M2C_FIELD(arg0,s16 *,0x6a)=0;
M2C_FIELD(arg0,s16 *,0x6c)=width;
M2C_FIELD(arg0,s16 *,0x6e)=height;
}
fn_8013F748(arg0,(u8 *)arg0+0x68,(u8 *)arg0+0x68);
fn_8013F748(arg0,(u8 *)arg0+0x6c,(u8 *)arg0+0x6c);
fn_8000A258(); fn_80009C0C(lbl_8036A890);
fn_80009BC0(fn_8013F920,(u8 *)arg0+0x68); fn_8000A248();
step=M2C_FIELD(arg0,s16 *,0x54); i=0; x=M2C_FIELD(arg0,s16 *,0x64); offset=0; mid=(step-24)>>1;
for(;i<8;i++,offset+=step) {
y=mid+(offset+M2C_FIELD(arg0,s16 *,0x66));
if(i>=4 && i<=7) y+=((s32 (*)(void *))(*(void ***)arg0)[11])(arg0);
item=fn_80037BD0(M2C_FIELD(arg0,s32 *,0x58),i);
if(*item) {
s32 value=((s32 (*)(void *,void *))(*(void ***)arg0)[14])(arg0,item);
((void (*)(void *,s16,s16,s32,void *,s32))(*(void ***)arg0)[15])(arg0,x,y,0,item,value);
}
}
if(M2C_FIELD(arg0,u8 *,0x4a)){
fn_8000A258(); fn_80009C0C(lbl_8036A894); fn_8000A248();
face=fn_8007BA4C(fn_8003A064(M2C_FIELD(arg0,s32 *,0x58)),256);
{ s16 left=M2C_FIELD(arg0,s16 *,10); s16 width=M2C_FIELD(arg0,s16 *,14)-left;
M2C_FIELD(face,u16 *,0x46)&=0xfffe;
M2C_FIELD(face,u16 *,0x46)|=(s16)(left+(width>>1))<304; }
fn_8007B4D8((s16)((s16)(M2C_FIELD(arg0,s16 *,22)-M2C_FIELD(arg0,s16 *,18))>>1),(s16)((s16)(M2C_FIELD(arg0,s16 *,24)-M2C_FIELD(arg0,s16 *,20))+M2C_FIELD(M2C_FIELD(face,void **,0x34),s16 *,30)),127,face);
fn_8007B990(face);
}
fn_8000A258(); fn_80009B98(); fn_8000A248();
if(M2C_FIELD(arg0,u8 *,0x4b)&&M2C_FIELD(arg0,s32 *,0x60)!=3){
s16 h;
((void (*)(void *,s32))(*(void ***)arg0)[4])(arg0,arg1);
fn_8000A258();fn_80009C0C(lbl_8036A898);fn_8000A248();
h=M2C_FIELD(arg0,s16 *,16)-M2C_FIELD(arg0,s16 *,12);
{ s16 w=M2C_FIELD(arg0,s16 *,14)-M2C_FIELD(arg0,s16 *,10); rect[0]=0;rect[1]=0;rect[2]=w;rect[3]=h>>1; }
if(M2C_FIELD(arg0,s32 *,0x60)==1){rect[1]=h>>1;rect[3]+=rect[1];}
color[0]=0;color[1]=0;color[2]=0;color[3]=128;
fn_80161E58(rect[0],rect[1],16,rect,color,0,0);
}
}

s32 fn_801635CC(void *arg0, void *arg1)
{
  u8 *ctx = (u8 *) arg0;
  s16 i = 0;
  s32 index;
  u8 found;
  u32 *item;
  s32 result;
  *((void **) (ctx + 0x58)) = arg1;
  while (i < 8)
  {
    if (((i >= 0) && (i <= 3)) && (!((*((u32 *) (ctx + 0x60))) & 1)))
    {
      found = 0;
    }
    else
      if (((i >= 4) && (i <= 7)) && (!((*((u32 *) (ctx + 0x60))) & 2)))
    {
      found = 0;
    }
    else
    {
      index = i;
      item = (u32 *) fn_80037BD0(*((void **) (ctx + 0x58)), index);
      if ((((*((s32 *) (ctx + 0x5C))) == 1) && ((*item) == 0)) && (((i == 0) || (i == 4)) || ((*((u32 *) fn_80037BD0(*((void **) (ctx + 0x58)), index - 1))) != 0)))
      {
        found = 1;
      }
      else
      {
        found = (*item) != 0;
      }
    }
    if (found)
    {
      break;
    }
    i++;
  }

  result = -1;
  if (i < 8)
  {
    result = i;
  }
  *((s16 *) (ctx + 0x4C)) = result;
  return result;
}

void fn_80163708(void *arg0) {
    s16 a;
    s16 b;
    s16 c;
    a = 2;
    b = 0x106;
    *(s16 *)((char *)arg0 + 0x12) = a;
    c = 0x10E;
    *(s16 *)((char *)arg0 + 0x14) = a;
    *(s16 *)((char *)arg0 + 0x16) = b;
    *(s16 *)((char *)arg0 + 0x18) = c;
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma opt_peephole off
void fn_80163728(void *arg0, void *arg1) {
    extern f32 lbl_8036A89C;
    extern f32 lbl_8036A8A0;
    extern f32 lbl_8036A890;
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    s32 fn_800102BC(s32, f32);
    void fn_8008BF68(s16, s32, u8);
    void fn_80009B80(s32);
    s32 var_r29;
    s16 temp_r31;
    s32 var_r3;
    s32 temp_r5;
    u8 var_r30;
    s16 temp_r0;
    s16 var_r28;
    u8 var_r3_2;
    u32 var_r0;
    s16 temp_r24;
    s32 temp_r25_2;
    s32 var_r3_3;
    s32 temp_r4;
    s16 temp_r25;
    s16 temp_r24_2;
    s32 temp_r25_2_val;
    s16 temp_r25_2_final;

    ((void (*)(void *))((void **)M2C_FIELD(arg0, u32 *, 0x00))[5])(arg0);

    var_r3 = M2C_FIELD(arg0, s16 *, 0x4C);
    if ((s16)var_r3 >= 0) {
        temp_r31 = M2C_FIELD(arg0, s16 *, 0x54);
        var_r29 = temp_r31;
        var_r3 = (s16)var_r3;

        if (M2C_FIELD(arg0, s32 *, 0x60) == 2) {
            var_r3 -= 4;
        }

        temp_r5 = M2C_FIELD(arg0, s16 *, 0x64);
        var_r28 = temp_r5;
        temp_r0 = (s16)((s32)var_r3 * temp_r31 + M2C_FIELD(arg0, s16 *, 0x66));

        if (M2C_FIELD(arg0, s16 *, 0x52) < 0) {
            M2C_FIELD(arg0, s16 *, 0x50) = temp_r5;
            M2C_FIELD(arg0, s16 *, 0x52) = temp_r0;
        } else {
            M2C_FIELD(arg0, s16 *, 0x50) = (s16)((s32)(M2C_FIELD(arg0, s16 *, 0x50) + ((s16)temp_r5 + 1)) >> 1);
            M2C_FIELD(arg0, s16 *, 0x52) = (s16)((s32)(M2C_FIELD(arg0, s16 *, 0x52) + (temp_r0 + 1)) >> 1);
        }

        if (M2C_FIELD(arg0, u8 *, 0x48) != 0) {
            var_r30 = 0;
            var_r3_2 = 0;

            if (M2C_FIELD(arg1, u8 *, 0x2D) == 0 && M2C_FIELD(arg1, u8 *, 0x2E) == 0) {
                var_r3_2 = 1;
            }

            if (var_r3_2 != 0) {
                if (M2C_FIELD(arg1, u32 *, 0x34) != 0) {
                    var_r0 = (u32)M2C_FIELD((void *)M2C_FIELD(arg1, u32 *, 0x38), u32 *, 0x08);
                } else {
                    var_r0 = 0;
                }
                if (var_r0 == (u32)arg0) {
                    var_r30 = 1;
                }
            }

            fn_8000A258();
            fn_80009C0C(lbl_8036A89C);
            fn_8000A248();

            temp_r24 = M2C_FIELD(arg0, s16 *, 0x54);
            temp_r25_2 = fn_800102BC(-1, lbl_8036A8A0);
            fn_8008BF68(M2C_FIELD(arg0, s16 *, 0x50),
                       M2C_FIELD(arg0, s16 *, 0x52) + (s16)((temp_r24 - temp_r25_2) >> 1),
                       var_r30);

            fn_8000A258();
            fn_80009C0C(lbl_8036A8A0);
            fn_8000A248();

            ((void (*)(void *, s32, s16, s16, s16, u8))((void **)M2C_FIELD(arg0, u32 *, 0x00))[0x40/4])(arg0, 0, temp_r0,
                      (s16)(M2C_FIELD(arg0, s16 *, 0x16) - M2C_FIELD(arg0, s16 *, 0x12)),
                      temp_r31, var_r30);
        }
    }

    if (M2C_FIELD(arg0, u8 *, 0x49) != 0) {
        ((void (*)(void *, void *))((void **)M2C_FIELD(arg0, u32 *, 0x00))[5])(arg0, arg1);

        fn_8000A258();
        fn_80009C0C(lbl_8036A890);
        fn_8000A248();

        var_r3_3 = M2C_FIELD(arg0, s16 *, 0x4E);
        if (M2C_FIELD(arg0, s32 *, 0x60) == 2) {
            var_r3_3 -= 4;
        }

        temp_r4 = var_r3_3 * var_r29;
        temp_r25 = M2C_FIELD(arg0, s16 *, 0x54);
        temp_r24_2 = (s16)(temp_r4 + M2C_FIELD(arg0, s16 *, 0x66));
        temp_r25_2 = fn_800102BC(-1, lbl_8036A8A0);
        temp_r25_2_final = (s16)((s32)(temp_r25 - temp_r25_2) >> 1);

        fn_8000A258();
        fn_80009B80(0x40);
        fn_8000A248();
        fn_8008BF68(var_r28, temp_r24_2 + temp_r25_2_final, 0);
        fn_8000A258();
        fn_80009B80(0x80);
        fn_8000A248();
    }
}
#pragma opt_peephole reset
#pragma global_optimizer reset
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80163974(void *arg0, s32 arg1) {
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3(s32) = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual s32 v12(u32 *) = 0;
        virtual void v13(s16, s16, s32, u32 *, s32) = 0;
        u8 pad4[6];
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        s16 unk12;
        s16 unk14;
        s16 unk16;
        s16 unk18;
        u8 pad1A[0x4A - 0x1A];
        u8 unk4A;
        u8 pad4B[0x54 - 0x4B];
        s16 unk54;
        u8 pad56[2];
        s32 unk58;
        s32 unk5C;
        u32 unk60;
        s16 unk64;
        s16 unk66;
        s16 unk68;
        s16 unk6A;
        s16 unk6C;
        s16 unk6E;
    };
    void fn_8008BBF8(s32, s32, s32, s32, s32, s32);
    void fn_8013F748(void *, s16 *, s16 *);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_80009BC0(void (*)(void *), s16 *);
    void fn_8000A248(void);
    void fn_8013F920(void *);
    u32 *fn_80037BD0(s32, s32);
    void *fn_8003A114(void *);
    void *fn_8007BA4C(void *, s32);
    void fn_8007B4D8(s16, s16, s32, void *, s16, s16);
    void fn_8007B990(void *);
    void fn_80009B98(void);
    extern f32 lbl_8036A890;
    extern f32 lbl_8036A894;
    s16 row_h;
    s16 x;
    s16 y;
    s16 slot;
    Obj *self;
    u32 *item;
    s32 idx;
    s16 *rect;
    s16 w;
    s16 h;
    u8 ok;
    void *obj;
    s16 mid;
    s16 dw;
    s16 dh;
    void *info;
    register s32 lim;

    self = (Obj *)arg0;
    idx = arg1;
    self->v2();
    fn_8008BBF8(0, 0, (s16)(self->unkE - self->unkA), (s16)(self->unk10 - self->unkC), 0, 0xFF);
    self->v3(idx);

    h = (s16)(self->unk18 - self->unk14);
    rect = &self->unk68;
    w = (s16)(self->unk16 - self->unk12);
    self->unk68 = 0;
    self->unk6A = 0;
    self->unk6C = w;
    self->unk6E = h;
    fn_8013F748(self, rect, rect);
    rect = &self->unk6C;
    fn_8013F748(self, rect, rect);

    fn_8000A258();
    fn_80009C0C(lbl_8036A890);
    fn_80009BC0(fn_8013F920, &self->unk68);
    fn_8000A248();

    row_h = self->unk54;
    slot = 0;
    x = self->unk64;
    y = (s16)(((s32)(row_h - 0x18) >> 1) + self->unk66);
    goto loop_test;
loop_body:
    if ((slot >= 0) && (slot <= 3) && !(self->unk60 & 1)) {
        ok = 0;
    } else if ((slot >= 4) && (slot <= 7) && !(self->unk60 & 2)) {
        ok = 0;
    } else {
        idx = slot;
        item = fn_80037BD0(self->unk58, idx);
        if ((self->unk5C == 1) && (*item == 0U) &&
            ((slot == 0) || (idx == 4) ||
             (*fn_80037BD0(self->unk58, idx - 1) != 0U))) {
            ok = 1;
        } else {
            ok = *item != 0U;
        }
    }
    if (ok != 0) {
        item = fn_80037BD0(self->unk58, slot);
        if (*item != 0U) {
            self->v13(x, y, 0, item, self->v12(item));
            y += row_h;
        }
    }
    slot += 1;
loop_test:
    if (slot < 8) {
        goto loop_body;
    }

    if (self->unk4A != 0) {
        s16 x0, x1, y0, y1, t;
        s16 a, b;
        fn_8000A258();
        fn_80009C0C(lbl_8036A894);
        fn_8000A248();
        obj = fn_8007BA4C(fn_8003A114(*(void **)&self->unk58), 0x100);
        lim = 0x130;
        a = self->unkA;
        b = self->unkE;
        mid = (s16)(a + ((s16)(b - a) >> 1));
        *(u16 *)((u8 *)obj + 0x46) &= (u16)~1;
        *(u16 *)((u8 *)obj + 0x46) |= (u16)(mid < lim);
        x0 = self->unk12;
        x1 = self->unk16;
        info = *(void **)((u8 *)obj + 0x34);
        dw = (s16)(x1 - x0);
        y0 = self->unk14;
        y1 = self->unk18;
        t = *(s16 *)((u8 *)info + 0x1E);
        dh = (s16)(y1 - y0);
        fn_8007B4D8((s16)(dw >> 1), (s16)(dh + t), 0x7F, obj, y0, dw);
        fn_8007B990(obj);
    }

    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_80163C98(s32 *arg0, void *arg1) {
    s32 *fn_8013F748(void *, s32 *, s16 *);
    s32 spC;
    struct { s16 x; s16 y; } sp8;
    s16 var0;
    s16 var5;
    s16 temp;
    temp = *(s16 *)((u8 *)arg1 + 0x4C);
    if (temp < 0) { var0 = 0; var5 = 0; }
    else {
        var5 = *(s16 *)((u8 *)arg1 + 0x64);
        var0 = (s16)((temp & 3) * *(s16 *)((u8 *)arg1 + 0x54) + *(s16 *)((u8 *)arg1 + 0x66));
    }
    sp8.x = var5; sp8.y = var0;
    *arg0 = *fn_8013F748(arg1, &spC, &sp8.x);
}
s32 fn_80163D14(void *arg0, void *arg1)
{
  u8 *ctx = (u8 *) arg0;
  s16 i = 0;
  s32 index;
  u8 found;
  u32 *item;
  s32 result;
  *((void **) (ctx + 0x58)) = arg1;
  while (i < 8)
  {
    if (((i >= 0) && (i <= 3)) && (!((*((u32 *) (ctx + 0x60))) & 1)))
    {
      found = 0;
    }
    else
      if (((i >= 4) && (i <= 7)) && (!((*((u32 *) (ctx + 0x60))) & 2)))
    {
      found = 0;
    }
    else
    {
      index = i;
      item = (u32 *) fn_80037BD0(*((void **) (ctx + 0x58)), index);
      if ((((*((s32 *) (ctx + 0x5C))) == 1) && ((*item) == 0)) && (((i == 0) || (i == 4)) || ((*((u32 *) fn_80037BD0(*((void **) (ctx + 0x58)), index - 1))) != 0)))
      {
        found = 1;
      }
      else
      {
        found = (*item) != 0;
      }
    }
    if (found)
    {
      break;
    }
    i++;
  }

  result = -1;
  if (i < 8)
  {
    result = i;
  }
  *((s16 *) (ctx + 0x4C)) = result;
  return result;
}

void fn_80163E50(void *arg0) {
    s16 a;
    s16 b;
    s16 c;
    a = 2;
    b = 0x106;
    *(s16 *)((char *)arg0 + 0x12) = a;
    c = 0x86;
    *(s16 *)((char *)arg0 + 0x14) = a;
    *(s16 *)((char *)arg0 + 0x16) = b;
    *(s16 *)((char *)arg0 + 0x18) = c;
}

#pragma cplusplus on
extern "C" void fn_80163E70(void *arg0) {
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
    };
    ((Obj *)arg0)->v6();
}
#pragma cplusplus reset

void fn_80163E9C(void *arg0) {
    u32 *fn_80037BD0(s32, s16);
    void fn_801475FC(void *, s32);
    extern s32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_802776F8[];
    s32 temp_r26;
    u32 *temp_r27;
    s32 temp_r30;
    s16 temp_r29;
    s16 var_r31;
    s16 var_r5;
    s32 temp_r4;
    s32 temp_r6;
    void *pad_base;
    u8 var_r0;
    u8 var_r3;

    var_r3 = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) {
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        pad_base = lbl_80367240;
        temp_r29 = M2C_FIELD(arg0, s16 *, 0x4C);
        temp_r4 = *(s32 *)((u8 *)pad_base + 0xC);
        temp_r6 = *(s32 *)((u8 *)pad_base + 4);
        temp_r30 = temp_r6 & (*(s32 *)((u8 *)pad_base + 8) ^ temp_r6);
        var_r5 = temp_r29;
        if (temp_r4 & 0x08000008) {
            var_r31 = temp_r29 - 1;
            goto loop_23_check;
        loop_23:
            if ((var_r31 >= 0) && (var_r31 <= 3) && !(M2C_FIELD(arg0, s32 *, 0x60) & 1)) {
                var_r0 = 0;
            } else if ((var_r31 >= 4) && (var_r31 <= 7) && !(M2C_FIELD(arg0, s32 *, 0x60) & 2)) {
                var_r0 = 0;
            } else {
                temp_r26 = var_r31;
                temp_r27 = fn_80037BD0(M2C_FIELD(arg0, s32 *, 0x58), (s16)temp_r26);
                if (((s32) M2C_FIELD(arg0, s32 *, 0x5C) == 1) && (*temp_r27 == 0) && ((var_r31 == 0) || ((s16)temp_r26 == 4) || (*fn_80037BD0(M2C_FIELD(arg0, s32 *, 0x58), (s16)(temp_r26 - 1)) != 0))) {
                    var_r0 = 1;
                } else {
                    var_r0 = *temp_r27 != 0;
                }
            }
            if (var_r0 != 0) {
                goto loop_23_found;
            }
            var_r31 -= 1;
        loop_23_check:
            if (var_r31 >= 0) {
                goto loop_23;
            }
        loop_23_found:
            var_r5 = var_r31;
            if (var_r31 < 0) {
                if (temp_r30 & 0x08000008) {
                    var_r31 = 7;
                    goto loop_44_check;
                loop_44:
                    if ((var_r31 >= 0) && (var_r31 <= 3) && !(M2C_FIELD(arg0, s32 *, 0x60) & 1)) {
                        var_r0 = 0;
                    } else if ((var_r31 >= 4) && (var_r31 <= 7) && !(M2C_FIELD(arg0, s32 *, 0x60) & 2)) {
                        var_r0 = 0;
                    } else {
                        temp_r26 = var_r31;
                        temp_r27 = fn_80037BD0(M2C_FIELD(arg0, s32 *, 0x58), (s16)temp_r26);
                        if (((s32) M2C_FIELD(arg0, s32 *, 0x5C) == 1) && (*temp_r27 == 0) && ((var_r31 == 0) || ((s16)temp_r26 == 4) || (*fn_80037BD0(M2C_FIELD(arg0, s32 *, 0x58), (s16)(temp_r26 - 1)) != 0))) {
                            var_r0 = 1;
                        } else {
                            var_r0 = *temp_r27 != 0;
                        }
                    }
                    if (var_r0 != 0) {
                        goto loop_44_found;
                    }
                    var_r31 -= 1;
                loop_44_check:
                    if (var_r31 >= 0) {
                        goto loop_44;
                    }
                loop_44_found:
                    var_r5 = var_r31;
                } else {
                    var_r5 = temp_r29;
                }
            }
        } else if (temp_r4 & 0x04000004) {
            var_r31 = temp_r29 + 1;
            if (var_r31 < 0) {
                var_r31 = 0;
            }
            goto loop_67_check;
        loop_67:
            if ((var_r31 >= 0) && (var_r31 <= 3) && !(M2C_FIELD(arg0, s32 *, 0x60) & 1)) {
                var_r0 = 0;
            } else if ((var_r31 >= 4) && (var_r31 <= 7) && !(M2C_FIELD(arg0, s32 *, 0x60) & 2)) {
                var_r0 = 0;
            } else {
                temp_r26 = var_r31;
                temp_r27 = fn_80037BD0(M2C_FIELD(arg0, s32 *, 0x58), (s16)temp_r26);
                if (((s32) M2C_FIELD(arg0, s32 *, 0x5C) == 1) && (*temp_r27 == 0) && ((var_r31 == 0) || ((s16)temp_r26 == 4) || (*fn_80037BD0(M2C_FIELD(arg0, s32 *, 0x58), (s16)(temp_r26 - 1)) != 0))) {
                    var_r0 = 1;
                } else {
                    var_r0 = *temp_r27 != 0;
                }
            }
            if (var_r0 != 0) {
                goto loop_67_found;
            }
            var_r31 += 1;
        loop_67_check:
            if (var_r31 < 8) {
                goto loop_67;
            }
        loop_67_found:
            {
                s16 tmp = -1;
                if (var_r31 < 8) {
                    tmp = var_r31;
                }
                var_r5 = tmp;
            }
            if (var_r5 < 0) {
                if (temp_r30 & 0x04000004) {
                    var_r31 = 0;
                    goto loop_90_check;
                loop_90:
                    if ((var_r31 >= 0) && (var_r31 <= 3) && !(M2C_FIELD(arg0, s32 *, 0x60) & 1)) {
                        var_r0 = 0;
                    } else if ((var_r31 >= 4) && (var_r31 <= 7) && !(M2C_FIELD(arg0, s32 *, 0x60) & 2)) {
                        var_r0 = 0;
                    } else {
                        temp_r26 = var_r31;
                        temp_r27 = fn_80037BD0(M2C_FIELD(arg0, s32 *, 0x58), (s16)temp_r26);
                        if (((s32) M2C_FIELD(arg0, s32 *, 0x5C) == 1) && (*temp_r27 == 0) && ((var_r31 == 0) || ((s16)temp_r26 == 4) || (*fn_80037BD0(M2C_FIELD(arg0, s32 *, 0x58), (s16)(temp_r26 - 1)) != 0))) {
                            var_r0 = 1;
                        } else {
                            var_r0 = *temp_r27 != 0;
                        }
                    }
                    if (var_r0 != 0) {
                        goto loop_90_found;
                    }
                    var_r31 += 1;
                loop_90_check:
                    if (var_r31 < 8) {
                        goto loop_90;
                    }
                loop_90_found:
                    {
                        s16 tmp = -1;
                        if (var_r31 < 8) {
                            tmp = var_r31;
                        }
                        var_r5 = tmp;
                    }
                } else {
                    var_r5 = temp_r29;
                }
            }
        }
        if (temp_r29 != var_r5) {
            M2C_FIELD(arg0, s16 *, 0x4C) = var_r5;
            fn_801475FC(lbl_802776F8 + 8, 0x64);
        }
    }
}

#pragma use_lmw_stmw on
void fn_80164350(void *arg0, void *arg1) {
    extern f32 lbl_8036A89C;
    extern f32 lbl_8036A8A0;
    extern f32 lbl_8036A890;
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    s32 fn_800102BC(s32, f32);
    void fn_8008BF68(s16, s32, u8);
    void fn_80009B80(s32);
    s16 temp_r24;
    s16 temp_r27;
    s16 var_r28;
    s16 var_r29;
    u8 var_r30;
    s32 var_r0;
    s16 temp_r0;
    s16 temp_r31;
    s16 var_r24;
    s16 temp_r26_2;
    s32 var_r3;

    /* the same draw method as below: it takes arg1 too (r4 is still arg1 here) */
    ((void (*)(void *, void *))((void **)M2C_FIELD(arg0, void **, 0x00))[5])(arg0, arg1);

    if (M2C_FIELD(arg0, s16 *, 0x4C) >= 0) {
        var_r29 = 0;
        var_r28 = 0;
        temp_r31 = M2C_FIELD(arg0, s16 *, 0x54);
        var_r29 = temp_r31;
        temp_r24 = M2C_FIELD(arg0, s16 *, 0x64);
        var_r28 = temp_r24;
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x4C);
        temp_r27 = (s16)((s32)((s32)temp_r0 * (s32)temp_r31) + (s32)M2C_FIELD(arg0, s16 *, 0x66));
        if (temp_r0 >= 4 && temp_r0 <= 7) {
            temp_r27 = (s16)((s32)temp_r27 + (s32)(s16)((s16 (*)(void *))((void **)M2C_FIELD(arg0, void **, 0x00))[11])(arg0));
        }
        if (M2C_FIELD(arg0, s16 *, 0x52) < 0) {
            M2C_FIELD(arg0, s16 *, 0x50) = temp_r24;
            M2C_FIELD(arg0, s16 *, 0x52) = temp_r27;
        } else {
            M2C_FIELD(arg0, s16 *, 0x50) = (s16)((s32)(M2C_FIELD(arg0, s16 *, 0x50) + temp_r24 + 1) >> 1);
            M2C_FIELD(arg0, s16 *, 0x52) = (s16)((s32)(M2C_FIELD(arg0, s16 *, 0x52) + temp_r27 + 1) >> 1);
        }
        if (M2C_FIELD(arg0, u8 *, 0x48) != 0) {
            var_r30 = 0;
            var_r3 = 0;
            if (M2C_FIELD(arg1, u8 *, 0x2D) == 0 && M2C_FIELD(arg1, u8 *, 0x2E) == 0) {
                var_r3 = 1;
                if (M2C_FIELD(arg1, u32 *, 0x34) != 0) {
                    var_r0 = (u32)M2C_FIELD((void *)M2C_FIELD(arg1, u32 *, 0x38), u32 *, 0x08);
                } else {
                    var_r0 = 0;
                }
                if (var_r0 == (u32)arg0) {
                    var_r30 = 1;
                }
            }
            fn_8000A258();
            fn_80009C0C(lbl_8036A89C);
            fn_8000A248();
            fn_8008BF68(M2C_FIELD(arg0, s16 *, 0x50),
                        (s32)(s16)M2C_FIELD(arg0, s16 *, 0x52) + ((s32)(s16)M2C_FIELD(arg0, s16 *, 0x64) - (s32)var_r3) >> 1,
                        var_r30);
            fn_8000A258();
            fn_80009C0C(lbl_8036A8A0);
            fn_8000A248();
            ((void (*)(void *, s16, s16, s16, s16, u8))((void **)M2C_FIELD(arg0, void **, 0x00))[16])(arg0, 0, temp_r27,
                             (s16)(M2C_FIELD(arg0, s16 *, 0x16) - M2C_FIELD(arg0, s16 *, 0x12)),
                             temp_r31, var_r30);
        }
    }

    if (M2C_FIELD(arg0, u8 *, 0x49) != 0) {
        ((void (*)(void *, void *))((void **)M2C_FIELD(arg0, void **, 0x00))[5])(arg0, arg1);
        fn_8000A258();
        fn_80009C0C(lbl_8036A890);
        fn_8000A248();
        temp_r27 = M2C_FIELD(arg0, s16 *, 0x4E);
        var_r24 = (s16)((s32)((s32)temp_r27 * (s32)var_r29) + (s32)M2C_FIELD(arg0, s16 *, 0x66));
        var_r3 = fn_800102BC(-1, lbl_8036A8A0);
        temp_r26_2 = (s16)(((s32)M2C_FIELD(arg0, s16 *, 0x54) - var_r3) >> 1);
        if (temp_r27 >= 4 && temp_r27 <= 7) {
            var_r24 = (s16)((s32)var_r24 + (s32)(s16)((s16 (*)(void *))((void **)M2C_FIELD(arg0, void **, 0x00))[11])(arg0));
        }
        fn_8000A258();
        fn_80009B80(0x40);
        fn_8000A248();
        fn_8008BF68(var_r28, (s32)(s16)var_r24 + (s32)(s16)temp_r26_2, 0);
        fn_8000A258();
        fn_80009B80(0x80);
        fn_8000A248();
    }
}

#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_801645D8(void *arg0, s32 arg1) {
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3(s32) = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual s16 v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual s32 v12(u32 *) = 0;
        virtual void v13(s16, s16, s32, u32 *, s32) = 0;
        u8 pad4[6];
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        s16 unk12;
        s16 unk14;
        s16 unk16;
        s16 unk18;
        u8 pad1A[0x34 - 0x1A];
        u32 unk34;
        u8 pad38[0x4A - 0x38];
        u8 unk4A;
        u8 pad4B[0x54 - 0x4B];
        s16 unk54;
        u8 pad56[2];
        s32 unk58;
        s32 unk5C;
        u32 unk60;
        s16 unk64;
        s16 unk66;
        s16 unk68;
        s16 unk6A;
        s16 unk6C;
        s16 unk6E;
    };
    void fn_8016070C(s32, s32, s32, s32, s32, s32);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, u16);
    void fn_8000A248(void);
    void *fn_800A8A88(s32);
    s32 fn_80010B78(void *, s32, f32);
    s32 fn_800102BC(s32, f32);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    s32 *fn_8018D900(s32);
    void fn_80007668(s32 *);
    void fn_80007124(void *);
    void fn_80007884(void);
    void fn_8013F748(void *, s16 *, s16 *);
    void fn_80009BC0(void (*)(void *), s16 *);
    void fn_8013F920(void *);
    u32 *fn_80037BD0(s32, s32);
    void *fn_8003A064(void *);
    void *fn_8007BA4C(void *, s32);
    void fn_8007B4D8(s32, s32, s32, void *);
    void fn_8007B990(void *);
    void fn_80009B98(void);
    extern f32 lbl_8036A890;
    extern f32 lbl_8036A8A0;
    extern f32 lbl_8036A8A4;
    s16 y;
    s16 half;
    s16 slot;
    void *text;
    s16 t;
    s16 ox;
    s16 x;
    s32 accum;
    s16 row_h;
    u32 *item;
    s16 *rect;
    s16 w;
    s16 h;
    void *obj;
    s16 mid;
    s16 dw;
    s16 dh;
    void *info;
    long thresh;
    s32 sp8;
    Obj *self;
    s32 idx;

    self = (Obj *)arg0;
    idx = arg1;
    self->v2();
    fn_8016070C(0, 0, (s16)(self->unkE - self->unkA), (s16)(self->unk10 - self->unkC), 0xb3, 0x10);

    fn_8000A258();
    fn_80009C0C(lbl_8036A890);
    fn_8000A174(0, (u16)(self->unk34 | 0x13));
    fn_8000A248();
    text = fn_800A8A88(*(s32 *)((u8 *)self->unk58 + 0x188));
    t = (s16)(self->unkE - self->unkA);
    ox = (s16)((t - fn_80010B78(text, -1, lbl_8036A8A0)) >> 1);
    t = (s16)((0x1a - fn_800102BC(-1, lbl_8036A8A0)) >> 1);
    fn_80007898(6);
    fn_80007858((f32)ox, (f32)t);
    sp8 = *fn_8018D900(2);
    fn_80007668(&sp8);
    fn_80007124(text);
    fn_80007884();

    self->v3(idx);

    h = (s16)(self->unk18 - self->unk14);
    rect = &self->unk68;
    w = (s16)(self->unk16 - self->unk12);
    self->unk68 = 0;
    self->unk6A = 0;
    self->unk6C = w;
    self->unk6E = h;
    fn_8013F748(self, rect, rect);
    rect = &self->unk6C;
    fn_8013F748(self, rect, rect);

    fn_8000A258();
    fn_80009C0C(lbl_8036A890);
    fn_80009BC0(fn_8013F920, &self->unk68);
    fn_8000A248();

    row_h = self->unk54;
    slot = 0;
    x = self->unk64;
    accum = 0;
    half = (s16)((row_h - 0x18) >> 1);
    goto loop_test;
loop_body:
    y = (s16)(accum + self->unk66 + half);
    if ((slot >= 4) && (slot <= 7)) {
        y += self->v9();
    }
    item = fn_80037BD0(self->unk58, slot);
    if (*item != 0U) {
        self->v13(x, y, 0, item, self->v12(item));
    }
    accum += row_h;
    slot += 1;
loop_test:
    if (slot < 8) {
        goto loop_body;
    }

    if (self->unk4A != 0) {
        fn_8000A258();
        fn_80009C0C(lbl_8036A8A4);
        fn_8000A248();
        obj = fn_8007BA4C(fn_8003A064(*(void **)&self->unk58), 0x100);
        thresh = 0x130;
        mid = (s16)(self->unkA + ((s16)(self->unkE - self->unkA) >> 1));
        *(u16 *)((u8 *)obj + 0x46) = (u16)(*(u16 *)((u8 *)obj + 0x46) & ~1);
        *(u16 *)((u8 *)obj + 0x46) =
            (u16)(*(u16 *)((u8 *)obj + 0x46) | (thresh > mid));
        dw = (s16)(self->unk16 - self->unk12);
        dh = (s16)(self->unk18 - self->unk14);
        info = *(void **)((u8 *)obj + 0x34);
        fn_8007B4D8((s16)(dw >> 1), (s16)(dh + *(s16 *)((u8 *)info + 0x1E)), 0xFF, obj);
        fn_8007B990(obj);
    }

    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
}
#pragma cplusplus reset
#pragma global_optimizer reset
void fn_80164940(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5) {
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    s32 w = arg3;
    s32 h = arg4;
    s32 x = arg1;
    s32 y = arg2;
    fn_8008AB7C(x + (w >> 1), y + (h >> 1), w, 0x18, 0x19, 0x4C, arg5);
}

void fn_80164994(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5) {
    void fn_8008D510(void *, s32, s16, s16);
    s16 t1;
    s16 t2;
    void *p = arg4;
    t2 = (s16)arg2;
    t1 = (s16)arg1;
    fn_8008D510(p, arg5, t1, t2);
}

s32 fn_801649C8(void *self, s32 *arg1) {
    s32 fn_80093DA8(s32, s32);
    u8 (*cb)(s32 *, s32);
    u8 result;

    cb = *(u8 (**)(s32 *, s32))((u8 *)self + 0x70);
    if (cb != NULL) {
        result = cb(arg1, *(s32 *)((u8 *)self + 0x74));
        return result != 0;
    }
    return fn_80093DA8(*(s32 *)((u8 *)self + 0x58), *arg1);
}

s32 fn_80164A24(void *arg0, s16 idx) {
    u32 *fn_80037BD0(s32, s16); /* defined (s32, s32); s32 here adds an extsh */
    return (s32)fn_80037BD0(M2C_FIELD(arg0, s32 *, 0x58), idx);
}

void fn_80164A48(void *arg0) {
    void fn_800947E0(void *);
    void *x = *(void **)((u8 *)arg0 + 0x58);
    if (x != NULL) {
        fn_800947E0(x);
    }
}

s32 fn_80164A74(void *arg0, void *arg1)
{
  u8 *ctx = (u8 *) arg0;
  s16 i = 0;
  s32 index;
  u8 found;
  u32 *item;
  s32 result;
  *((void **) (ctx + 0x58)) = arg1;
  while (i < 8)
  {
    if (((i >= 0) && (i <= 3)) && (!((*((u32 *) (ctx + 0x60))) & 1)))
    {
      found = 0;
    }
    else
      if (((i >= 4) && (i <= 7)) && (!((*((u32 *) (ctx + 0x60))) & 2)))
    {
      found = 0;
    }
    else
    {
      index = i;
      item = (u32 *) fn_80037BD0(*((void **) (ctx + 0x58)), index);
      if ((((*((s32 *) (ctx + 0x5C))) == 1) && ((*item) == 0)) && (((i == 0) || (i == 4)) || ((*((u32 *) fn_80037BD0(*((void **) (ctx + 0x58)), index - 1))) != 0)))
      {
        found = 1;
      }
      else
      {
        found = (*item) != 0;
      }
    }
    if (found)
    {
      break;
    }
    i++;
  }

  result = -1;
  if (i < 8)
  {
    result = i;
  }
  *((s16 *) (ctx + 0x4C)) = result;
  return result;
}

#pragma global_optimizer off
s32 fn_80164BB0(void *arg0) {
    u32 *fn_80037BD0(s32, s32);
    s16 slot = *(s16 *)((u8 *)arg0 + 0x4C);
    s32 idx = slot;

    if ((idx < 0) || (idx > 7)) {
        return 0;
    }
    return (s32)fn_80037BD0(*(s32 *)((u8 *)arg0 + 0x58), idx);
}
#pragma global_optimizer on
void fn_80164BF0(s32 *arg0, void *arg1) {
struct Point { s16 x; s16 y; };
struct Point *fn_8013F748(void *,struct Point *,struct Point *);
struct Point out,in;
s32 *dst;
void *self;
s16 x;
s32 y;
s32 temp;
s32 cls;
temp=*(s16 *)((u8 *)arg1+0x4C);
dst=arg0;
self=arg1;
cls=(s16)temp;
if(cls<0) { x=0; y=0; }
else {
y=cls * *(s16 *)((u8 *)self+0x54);
x=*(s16 *)((u8 *)self+0x64);
y+=*(s16 *)((u8 *)self+0x66);
y=(s16)y;
if(cls>=4 && cls<=7) y+=(*(s32 (**)(void *))(*(u8 **)self+0x2C))(self);
}
in.x=x; in.y=y;
*dst=*(s32 *)fn_8013F748(self,&out,&in);
}

s16 fn_80164CAC(void *arg0) {
    u32 *fn_80037BD0(s32, s32);
    s8 i;
    s32 ret;

    i = 4;
    while (i < 8) {
        if (*fn_80037BD0(*(s32 *)((u8 *)arg0 + 0x58), i) == 0) {
            break;
        }
        i++;
    }
    ret = -1;
    if (i < 8) {
        ret = i;
    }
    return ret;
}

s16 fn_80164D24(void *arg0) {
    u32 *fn_80037BD0(s32, s32);
    s8 i;
    s32 ret;

    i = 0;
    while (i < 4) {
        if (*fn_80037BD0(*(s32 *)((u8 *)arg0 + 0x58), i) == 0) {
            break;
        }
        i++;
    }
    ret = -1;
    if (i < 4) {
        ret = i;
    }
    return ret;
}

/* First empty item slot in the range selected by inv+0x60&3 (1:0-3, 2:4-7, 3:0-7), or -1. */
s16 fn_80164D9C(void *inv) {
    u32 *fn_80037BD0(s32, s8);
    void *self;
    s32 i;
    s8 end;
    s8 lim;
    s32 start;
    s32 result;

    self = inv;
    switch (*(u32 *)((u8 *)self + 0x60) & 3) {
    case 1:
        start = 0;
        end = 4;
        break;
    case 2:
        start = 4;
        end = 8;
        break;
    case 3:
        start = 0;
        end = 8;
        break;
    }
    i = start;
    lim = end;
    while ((s8)i < lim) {
        if (*fn_80037BD0(*(s32 *)((u8 *)self + 0x58), (s8)i) == 0) {
            break;
        }
        i += 1;
    }
    result = -1;
    if ((s8)i < end) {
        result = (s8)i;
    }
    return (s16)result;
}

volatile unsigned int fn_80164E78(void *inv, s16 startSlot)
{
  s16 result;
  if (startSlot < 0)
  {
    startSlot = 0;
  }
  result = 8;
  for (; startSlot < result; startSlot++)
  {
    if (IsSlotAvailable(inv, startSlot))
    {
      break;
    }
  }

  result = -1;
  if (startSlot < 8)
  {
    result = startSlot & 0xFFFFFFFFu;
  }
  return result;
}

#pragma scheduling reset
/* Find the next filled inventory slot at or below startSlot, or -1 if none. */
s16 fn_80164FBC(void *inv, s16 startSlot) {
    for (; startSlot >= 0; startSlot--) {
        if (IsSlotAvailable(inv, startSlot)) {
            break;
        }
    }
    return startSlot;
}

void fn_801650DC(void *arg0) {
    *(s16 *)((char *)arg0 + 0x12) = 2;
    *(s16 *)((char *)arg0 + 0x14) = 0x1A;
    *(s16 *)((char *)arg0 + 0x16) = 0x106;
    *(s16 *)((char *)arg0 + 0x18) = 0x12A;
}

void *fn_80165100(void *arg0, s16 arg1) {
    void fn_8013F2A4(void *, s32);
    void fn_800C428C(void *);
    extern u8 lbl_80293BB8[];
    if (arg0 != NULL) {
        *(void **)arg0 = lbl_80293BB8;
        fn_8013F2A4(arg0, 0);
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void *fn_80165160(void *arg0, s16 arg1) {
    M2C_UNK fn_8013F2A4(void *, s32);
    M2C_UNK fn_800C428C(void *);
    extern u8 lbl_80293B30[];
    extern u8 lbl_80293BB8[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 0) = lbl_80293B30;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 0) = lbl_80293BB8;
            fn_8013F2A4(arg0, 0);
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

s32 fn_801651D0(void) {
    return 0x18;
}

s32 fn_801651D8(void) {
    return 0x10;
}

void *fn_801651E0(void *arg0, s16 arg1) {
    M2C_UNK fn_8013F2A4(void *, s32);
    M2C_UNK fn_800C428C(void *);
    extern u8 lbl_80293B74[];
    extern u8 lbl_80293BB8[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 0) = lbl_80293B74;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 0) = lbl_80293BB8;
            fn_8013F2A4(arg0, 0);
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

s32 fn_80165250(void) {
    return 0;
}

#pragma cplusplus on
extern "C" void fn_80165258(void *arg0) {
    void fn_80009C0C(f32);
    void fn_80152F28(s16, s32, u8, s32);
    void fn_80153190(s16, s32, u8, s32);
    void fn_80154138(s32, s32, s32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    extern f32 lbl_8036A8B0;
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
    };
    s32 temp;

    ((Obj *)arg0)->v2();
    fn_80154138(0, 0, 0x10);
    fn_8000A258();
    fn_80009C0C(lbl_8036A8B0);
    fn_8000A248();
    temp = *(s32 *)((u8 *)arg0 + 0x58);
    switch (temp) {
    case 0:
        fn_80152F28(*(s16 *)((u8 *)arg0 + 0x5E), -0x18, (u8)*(s16 *)((u8 *)arg0 + 0x5C), 0x10);
        break;
    case 1:
        fn_80153190(*(s16 *)((u8 *)arg0 + 0x5E), -0x18, (u8)*(s16 *)((u8 *)arg0 + 0x5C), 0x10);
        break;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80165300(void *arg0) {
    void fn_80154138(s32, s32, s32);
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
    };
    ((Obj *)arg0)->v2();
    fn_80154138(0, 0, 0x10);
}

#pragma cplusplus on
extern "C" void fn_8016533C(void *arg0, s32 arg1) {
    void fn_80007124(void *);
    void fn_80007668(s32 *);
    void fn_80007858(f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, u16);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    s32 fn_800102BC(s32, f32);
    s32 fn_80010B78(void *, s32, f32);
    void *fn_800C93EC(void *);
    void fn_800C96F8(void *, void *, s32);
    void fn_800C9A60(void *, s32);
    void fn_800C9ABC(void *, void *, void *);
    u8 fn_80166D8C(void *);
    s32 *fn_8018D900(u8);
    void *fn_80234198(void *, void *);
    void strcat(void *, void *);
    char *strcpy(char *, char *);
    s32 strlen(char *);
    extern u8 lbl_80277720[];
    extern u8 lbl_80330D68[];
    extern f32 lbl_8036A8B4;
    extern f32 lbl_8036A8B8;

    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3(s32) = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8(s32) = 0;
        u8 pad4[6];
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        u8 pad12[0x34 - 0x12];
        u32 unk34;
        u8 pad38[0x3C - 0x38];
        u8 str_obj[0xC];
        s32 unk48;
        u8 unk4C;
        u8 pad4D;
        s16 unk4E;
        s16 unk50;
        s16 unk52;
    };

    char sp1C[0x104];
    char sp10[0xC];
    s32 spC;
    char sp8[4];
    s16 x;
    s32 a1;
    s16 avail;
    Obj *self;
    s16 t;
    s16 y;
    s16 r;
    void *str;
    void *p;
    char *s;

    self = (Obj *)arg0;
    a1 = arg1;
    fn_800C9ABC(sp10, fn_800C93EC(&self->str_obj), sp8);
    if (fn_80166D8C(lbl_80330D68) != 0) {
        if (*(s16 *)(lbl_80330D68 + 0xd8) == 0) {
            strcpy(sp1C, (char *)fn_800C93EC(sp10));
            p = fn_80234198(sp1C, (u8 *)lbl_80277720 + 0x1d);
            if (p != NULL) {
                *(u8 *)((u8 *)p + 5) = 0;
                strcat(sp1C, fn_8000E0E4((u8 *)lbl_80277720 + 0x22));
                goto do_set;
            }
        } else {
            strcpy(sp1C, (char *)((u8 *)lbl_80277720 + 0x36));
        do_set:
            fn_800C96F8(&self->str_obj, sp1C, strlen(sp1C));
        }
    }
    self->v8(a1);
    self->v3(a1);
    fn_8000A258();
    fn_80009C0C(lbl_8036A8B4);
    fn_8000A174(0, (u16)(self->unk34 | 0x13));
    fn_8000A248();
    avail = (s16)(self->unkE - self->unkA);
    avail = (s16)(avail - (self->unk4E + self->unk52));
    if (fn_800C93EC(&self->str_obj) != NULL) {
        switch (self->unk48) {
        case 0:
            x = self->unk4E;
            break;
        case 1:
            str = fn_800C93EC(&self->str_obj);
            t = self->unk4E;
            x = (s16)(t + ((avail - fn_80010B78(str, -1, lbl_8036A8B8)) >> 1));
            break;
        case 2:
            str = fn_800C93EC(&self->str_obj);
            x = (s16)(self->unkE - self->unkA);
            r = self->unk52;
            x = (s16)(x - (r + fn_80010B78(str, -1, lbl_8036A8B8)));
            break;
        }
        y = (s16)(self->unk10 - self->unkC);
        t = self->unk50;
        y = (s16)((t + (y - fn_800102BC(-1, lbl_8036A8B8))) >> 1);
        fn_80007898(6);
        fn_80007858((f32)x, (f32)y);
        spC = *fn_8018D900(self->unk4C);
        fn_80007668(&spC);
        fn_80007124(fn_800C93EC(&self->str_obj));
        fn_80007884();
    }
    s = (char *)fn_800C93EC(sp10);
    fn_800C96F8(&self->str_obj, s, strlen(s));
    fn_800C9A60(sp10, -1);
}

#pragma cplusplus on
extern "C" void fn_8016562C(void *arg0) {
    void fn_80161364(s32, s32, s16, s16, s32);
    void fn_801610A8(s32, s32, s16, s16, s32);
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
    };
    s32 temp;

    ((Obj *)arg0)->v2();
    temp = *(s32 *)((u8 *)arg0 + 0x58);
    switch (temp) {
    case 0:
        fn_80161364(0, 0,
            (s16)(*(s16 *)((u8 *)arg0 + 0xE) - *(s16 *)((u8 *)arg0 + 0xA)),
            (s16)(*(s16 *)((u8 *)arg0 + 0x10) - *(s16 *)((u8 *)arg0 + 0xC)),
            0x10);
        break;
    case 1:
        fn_801610A8(0, 0,
            (s16)(*(s16 *)((u8 *)arg0 + 0xE) - *(s16 *)((u8 *)arg0 + 0xA)),
            (s16)(*(s16 *)((u8 *)arg0 + 0x10) - *(s16 *)((u8 *)arg0 + 0xC)),
            0x10);
        break;
    }
}

extern "C" void fn_801656E4(void *arg0, s32 arg1) {
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, u32);
    void fn_8000A248(void);
    void *fn_800C93EC(void *);
    s32 fn_80010B78(void *, s32, f32);
    s32 fn_800102BC(s32, f32);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    s32 *fn_8018D900(u8);
    void fn_80007668(s32 *);
    void fn_80007124(void *);
    void fn_80007884(void);
    extern f32 lbl_8036A8B4;
    extern f32 lbl_8036A8B8;

    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3(s32) = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8(s32) = 0;
        u8 pad4[6];
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        u8 pad12[0x34 - 0x12];
        u32 unk34;
        u8 pad38[0x3C - 0x38];
        u8 str_obj[0xC];
        s32 unk48;
        u8 unk4C;
        u8 pad4D;
        s16 unk4E;
        s16 unk50;
        s16 unk52;
    };

    s32 sp8;
    s16 x;
    Obj *self;
    s16 t;
    s32 a1;
    s16 avail;
    s16 y;
    s16 r;
    void *str;

    self = (Obj *)arg0;
    a1 = arg1;
    self->v8(a1);
    self->v3(a1);
    fn_8000A258();
    fn_80009C0C(lbl_8036A8B4);
    fn_8000A174(0, (u16)(self->unk34 | 0x13));
    fn_8000A248();
    avail = (s16)(self->unkE - self->unkA);
    avail = (s16)(avail - (self->unk4E + self->unk52));
    if (fn_800C93EC(&self->str_obj) != NULL) {
        switch (self->unk48) {
        case 0:
            x = self->unk4E;
            break;
        case 1:
            str = fn_800C93EC(&self->str_obj);
            t = (s16)self->unk4E;
            x = (s16)((s16)t + ((avail - fn_80010B78(str, -1, lbl_8036A8B8)) >> 1));
            break;
        case 2:
            str = fn_800C93EC(&self->str_obj);
            x = (s16)(self->unkE - self->unkA);
            t = (s16)self->unk52;
            x = (s16)(x - ((s16)t + fn_80010B78(str, -1, lbl_8036A8B8)));
            break;
        }
        r = (s16)(self->unk10 - self->unkC);
        t = (s16)self->unk50;
        y = (s16)((t + (r - fn_800102BC(-1, lbl_8036A8B8))) >> 1);
        fn_80007898(6);
        fn_80007858((f32)x, (f32)y);
        sp8 = *fn_8018D900(self->unk4C);
        fn_80007668(&sp8);
        fn_80007124(fn_800C93EC(&self->str_obj));
        fn_80007884();
    }
}

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
void fn_801658DC(s32 arg0, s32 arg1) {
    s32 fn_8000E0E4(s32);
    s32 strlen(void);
    void fn_800C96F8(s32, s32, s32);

    s32 temp_r31 = fn_8000E0E4(arg1);
#if TARGET_PC /* strlen of the string fn_8000E0E4 returned: still in r3 on the console, not in rdi on x86-64 */
    fn_800C96F8(arg0 + 0x3C, temp_r31, (s32)__builtin_strlen((const char *)fe9_p32((u32)temp_r31)));
#else
    fn_800C96F8(arg0 + 0x3C, temp_r31, strlen());
#endif
}

void *fn_8016592C(void *arg0, s16 arg1) {
    M2C_UNK fn_800C428C(void *);
    M2C_UNK fn_800C9A60(void *, s32);
    extern u16 lbl_8028FDB0[];
    extern u16 lbl_80292230[];
    extern u8 lbl_80293C00[];
    extern u8 lbl_80293C2C[];
    extern u8 lbl_80293C84[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 0) = lbl_80293C00;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 0) = lbl_80293C2C;
            if (arg0 != NULL) {
                M2C_FIELD(arg0, void **, 0) = lbl_80293C84;
                fn_800C9A60((u8 *)arg0 + 0x3C, -1);
                if (arg0 != NULL) {
                    M2C_FIELD(arg0, void **, 0) = lbl_80292230;
                    if (arg0 != NULL) {
                        M2C_FIELD(arg0, void **, 0) = lbl_8028FDB0;
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void *fn_801659D4(void *arg0, s16 arg1) {
    M2C_UNK fn_800C428C(void *);
    M2C_UNK fn_800C9A60(void *, s32);
    extern u16 lbl_8028FDB0[];
    extern u16 lbl_80292230[];
    extern u8 lbl_80293C2C[];
    extern u8 lbl_80293C84[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 0) = lbl_80293C2C;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 0) = lbl_80293C84;
            fn_800C9A60((u8 *)arg0 + 0x3C, -1);
            if (arg0 != NULL) {
                M2C_FIELD(arg0, void **, 0) = lbl_80292230;
                if (arg0 != NULL) {
                    M2C_FIELD(arg0, void **, 0) = lbl_8028FDB0;
                }
            }
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void *fn_80165A6C(void *arg0, s16 arg1) {
    M2C_UNK fn_800C428C(void *);
    M2C_UNK fn_800C9A60(void *, s32);
    extern u16 lbl_8028FDB0[];
    extern u16 lbl_80292230[];
    extern u8 lbl_80293C58[];
    extern u8 lbl_80293C84[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 0) = lbl_80293C58;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 0) = lbl_80293C84;
            fn_800C9A60((u8 *)arg0 + 0x3C, -1);
            if (arg0 != NULL) {
                M2C_FIELD(arg0, void **, 0) = lbl_80292230;
                if (arg0 != NULL) {
                    M2C_FIELD(arg0, void **, 0) = lbl_8028FDB0;
                }
            }
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void *fn_80165B04(void *arg0) {
    return *(void **)((char *)arg0 + 0x50);
}

s32 fn_80165B0C(void *arg0) {
    return *(s32 *)((char *)arg0 + 0x4C);
}

s32 fn_80165B14(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x48);
}

void fn_80165B1C(void) {
    M2C_UNK fn_80040844();
    M2C_UNK fn_800472D4();
    fn_80040844();
    fn_800472D4();
}

void *fn_80165B40(void *arg0, s16 arg1) {
    void *fn_80040844(void);
    void fn_80041254(void *);
    void fn_800DF724(void *, s32);
    void fn_800C428C(void *);
    extern void *lbl_80293CB0[];

    if (arg0 != NULL) {
        *(void **)((u8 *)arg0 + 0x40) = lbl_80293CB0;
        fn_80041254(fn_80040844());
        fn_800DF724(arg0, 0);
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void *fn_80165BAC(void *self, void *owner, void *xml) {
    /* Construct BattleTerrain from XML "terrain" path and load it into the map. */
    s32 fn_80040844(void);
    void fn_80041514(s32, void *);
    void fn_800C8DCC(void *, void *, void *);
    void *fn_800C93EC(void *);
    void fn_800C9A60(void *, s16);
    void fn_800C9ABC(void *, void *, void *);
    void fn_800C96F8(void *, void *, s32);
    void fn_800DF7A0(void *, void *, void *);
    s32 strlen(char *);
    extern u8 lbl_802777C8[];
    extern void *lbl_80293CB0[];
    extern s8 lbl_803680E0;

    typedef struct {
        u32 size;
        u32 cap;
        char *data;
    } String;

    char valueBuf[0x24];
    String pathStr;
    String tagStr;
    u8 scratch[4];
    void *thisPtr;
    void *node;
    void *path;

    thisPtr = self;
    node = xml;
    fn_800DF7A0(self, owner, xml);
    *(void **)((u8 *)thisPtr + 0x40) = lbl_80293CB0;
    pathStr.cap = 0;
    pathStr.size = 0;
    pathStr.data = 0;
    pathStr.cap = 0;
    fn_800C9ABC(&tagStr, lbl_802777C8 + 0x2D, scratch);
    fn_800C8DCC(valueBuf, node, &tagStr);
    node = valueBuf;
    fn_800C96F8(&pathStr, node, strlen((char *)node));
    fn_800C9A60(&tagStr, -1);
    path = fn_800C93EC(&pathStr);
    fn_80041514(fn_80040844(), path);
    lbl_803680E0 = 1;
    fn_800C9A60(&pathStr, -1);
    return thisPtr;
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Construct a BattleTerrain: base strings, load map path, parse param.dbx room/foot fields. */
void *fn_80165C84(void *arg0, void *arg1, void *arg2, void *arg3) {
    s32 fn_80040844(void);
    void fn_80041514(s32, void *);
    void *fn_800C42D8(s32);
    void fn_800C8DCC(void *, void *, void *);
    void fn_800C9120(void *, s32);
    void *fn_800C91EC(void *, void *, void *);
    void *fn_800C93EC(void *);
    void fn_800C9A60(void *, s16);
    void fn_800C9ABC(void *, void *, void *);
    void fn_800CB90C(void *, void *, void *);
    void fn_800DFAE0(void *, void *, void *, void *, void *);
    extern u8 lbl_802777C8[];
    extern void *lbl_80293CB0[];
    extern s8 lbl_803680E0;

    typedef struct {
        u32 size;
        u32 cap;
        char *data;
    } String;

    u8 foot_sound_val[0x20];
    u8 foot_effect_val[0x20];
    u8 room_flag_val[0x20];
    String name_bt;
    String name_default;
    String tag_foot_sound;
    String tag_foot_effect;
    String tag_room_flag;
    String path_dbx;
    String xml_type;
    u8 scratch_bt[4];
    u8 scratch_def[4];
    u8 scratch_fs[4];
    u8 scratch_fe[4];
    u8 scratch_rf[4];
    u8 scratch_type[4];
    void *path;
    void *host;
    s8 destroyed_path;
    void *self;
    void *xml;

    self = arg0;
    host = arg1;
    xml = arg2;
    path = arg3;
    fn_800C9ABC(&name_bt, lbl_802777C8 + 0x35, &scratch_bt);
    fn_800C9ABC(&name_default, lbl_802777C8 + 0x43, &scratch_def);
    fn_800DFAE0(self, host, &name_bt, xml, &name_default);
    fn_800C9A60(&name_default, -1);
    fn_800C9A60(&name_bt, -1);
    *(void **)((u8 *)self + 0x40) = lbl_80293CB0;
    xml = fn_800C93EC(path);
    fn_80041514(fn_80040844(), xml);
    host = (void *)0;
    lbl_803680E0 = 1;
    destroyed_path = 0;
    xml = fn_800C42D8(0x60);
    if ((s32)xml != 0) {
        fn_800C9ABC(&xml_type, lbl_802777C8, &scratch_type);
        host = (void *)1;
        fn_800CB90C(&path_dbx, path, lbl_802777C8 + 5);
        destroyed_path = 1;
        xml = fn_800C91EC(xml, &path_dbx, &xml_type);
    }
    if (destroyed_path != 0) {
        fn_800C9A60(&path_dbx, -1);
    }
    if ((s8)(s32)host != 0) {
        fn_800C9A60(&xml_type, -1);
    }
    fn_800C9ABC(&tag_room_flag, lbl_802777C8 + 0xF, &scratch_rf);
    fn_800C8DCC(&room_flag_val, xml, &tag_room_flag);
    *(void **)((u8 *)self + 0x48) = *(void **)room_flag_val;
    fn_800C9A60(&tag_room_flag, -1);
    fn_800C9ABC(&tag_foot_effect, lbl_802777C8 + 0x18, &scratch_fe);
    fn_800C8DCC(&foot_effect_val, xml, &tag_foot_effect);
    *(void **)((u8 *)self + 0x4C) = *(void **)foot_effect_val;
    fn_800C9A60(&tag_foot_effect, -1);
    fn_800C9ABC(&tag_foot_sound, lbl_802777C8 + 0x23, &scratch_fs);
    fn_800C8DCC(&foot_sound_val, xml, &tag_foot_sound);
    *(void **)((u8 *)self + 0x50) = *(void **)foot_sound_val;
    fn_800C9A60(&tag_foot_sound, -1);
    fn_800C9120(xml, 1);
    return self;
}
void fn_80165E90(u8 *arg0, void *unit, f32 arg2)
{
    extern u8 lbl_80277888[];
    extern const f32 lbl_8036A8C8;
    extern f32 lbl_8036A8CC;
    extern f32 lbl_8036A8D0;
    extern f32 lbl_8036A8D4;
    u8 fn_80105BC0(void *, s32);

    u8 table[25];
    u8 *rom;
    u8 *dst;
    u8 index;
    u32 off;
    s8 s;
    f32 f;

    f = lbl_8036A8C8;
    rom = lbl_80277888;
    dst = arg0;
    index = 0;

    *(u32 *)(table + 0) = *(u32 *)(rom + 0);
    *(u32 *)(table + 4) = *(u32 *)(rom + 4);
    *(u32 *)(table + 8) = *(u32 *)(rom + 8);
    *(u32 *)(table + 12) = *(u32 *)(rom + 12);
    *(u32 *)(table + 16) = *(u32 *)(rom + 16);
    *(u32 *)(table + 20) = *(u32 *)(rom + 20);
    table[24] = rom[24];

    dst[4] = 0;
    dst[3] = 0;
    dst[2] = 0;
    dst[1] = 0;
    dst[0] = 0;

    if (arg2 <= f) {
        index = 1;
    }
    if (arg2 <= lbl_8036A8CC) {
        index = (u8)((u8)index + 1);
    }
    if (arg2 <= lbl_8036A8D0) {
        index = (u8)((u8)index + 1);
    }
    if (arg2 <= lbl_8036A8D4) {
        index = (u8)((u8)index + 1);
    }

    off = (u8)index * 5;
    dst[0] = table[off + 0];
    dst[1] = table[off + 1];
    dst[2] = table[off + 2];
    dst[3] = table[off + 3];
    dst[4] = table[off + 4];

    if (fn_80105BC0(unit, 0x12) != 0) {
        /* the stat bonuses are signed bytes */
        ((s8 *)dst)[0] *= 2;
        ((s8 *)dst)[1] *= 2;
        ((s8 *)dst)[2] *= 2;
        ((s8 *)dst)[3] *= 2;
        ((s8 *)dst)[4] *= 2;
    }

    if (fn_80105BC0(unit, 0x13) != 0) {
        s = dst[0];
        dst[0] = s / 2;
        s = dst[1];
        dst[1] = s / 2;
        s = dst[2];
        dst[2] = s / 2;
        s = dst[3];
        dst[3] = s / 2;
        s = dst[4];
        dst[4] = s / 2;
    }
}
#pragma optimization_level 2
#pragma optimization_level reset

s32 fn_801660A8(void *unused0) {
    return (M2C_FIELD(&lbl_80330708, u8 *, 0x10) * 7) + 0x39A81;
}

f32 fn_801660C4(s32 arg0, s32 arg1, u16 arg2, u8 arg3) {
    f64 sin(f32);
    extern f32 lbl_8036A8D8;
    s32 t;

    t = arg0 + (s32)(arg2 / 10) - arg1;
    return (f32)sin((lbl_8036A8D8 * (f32)t) / (f32)arg3);
}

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

void *fn_801669B0(void *self,void *owner,void *xml) {
void fn_800DBBE4(void *,void *,void *);
void fn_800C9ABC(void *,void *,void *);
void fn_800C9A60(void *,s16);
void fn_800C8DCC(void *,void *,void *);
void fn_800C8EFC(void *);
void fn_800C8D58(void *,void *);
void *fn_800E7DF8(void *,void *);
int sprintf(char *,const char *,...);
extern u8 lbl_80293CD0[],lbl_80277990[];
u32 named[8];
f32 child[8];
char name[16];
u32 tag[3];
u32 str[3];
u8 scratchTag[4];
u8 scratchStr[4];
s32 i;
u32 off;
char *fmt;
fn_800DBBE4(self,owner,xml);
M2C_FIELD(self,void **,0x40)=lbl_80293CD0;
M2C_FIELD(self,f32 *,0x134)=0.0f;
M2C_FIELD(self,f32 *,0x130)=0.0f;
M2C_FIELD(self,f32 *,0x12C)=0.0f;
M2C_FIELD(self,f32 *,0x140)=0.0f;
M2C_FIELD(self,f32 *,0x13C)=0.0f;
M2C_FIELD(self,f32 *,0x138)=0.0f;
M2C_FIELD(self,f32 *,0x14C)=0.0f;
M2C_FIELD(self,f32 *,0x148)=0.0f;
M2C_FIELD(self,f32 *,0x144)=0.0f;
fn_800C9ABC(tag,lbl_80277990+0x21,scratchTag);
fn_800C8DCC(named,xml,tag);
fn_800C9A60(tag,-1);
fmt=(char *)lbl_80277990;
for(i=0;i<16;i++) {
off=i*4;
sprintf(name,fmt+0x2A,i);
fn_800C9ABC(str,name,scratchStr);
*(void **)((u8 *)self+0xAC+off)=fn_800E7DF8(owner,str);
fn_800C9A60(str,-1);
fn_800C8EFC(xml);
fn_800C8D58(child,xml);
*(f32 *)((u8 *)self+0xEC+off)=child[0];
}
M2C_FIELD(self,f32 *,0x13C)=0.0f;
M2C_FIELD(self,f32 *,0x138)=0.0f;
M2C_FIELD(self,f32 *,0x148)=0.0f;
M2C_FIELD(self,f32 *,0x144)=0.0f;
return self;
}

#pragma use_lmw_stmw on
void fn_80166AE8(s32 x, s32 y, void *msg, void *parent) {
    void *fn_8000CAA0(void *, void *);
    void *fn_8000E0E4(void *);
    void *fn_8000CAF0(void *, void *);
    void *fn_8000C0C0(void *);
    void *memset(void *, s32, s32);
    void fn_8005C8B4(void *);
    void fn_801475FC(void *, s32);
    void fn_80167190(void *, void *, f32, f32);
    extern u8 lbl_80293D40[];
    extern u8 lbl_80293D20[];
    extern u8 lbl_80330D68[];
    extern f32 lbl_8036A92C;
    extern s32 lbl_80368DC4;
    extern u8 lbl_80277A20[];
    void *p;
    u8 *popup;
    u8 open;
    u8 *base;
    void *expanded;

    fn_8000CAA0(lbl_80293D40, parent);
    expanded = fn_8000E0E4(msg);
    p = fn_8000C0C0(lbl_80293D20);
    if (p == NULL) {
        open = 0;
    } else if (*(u8 *)((u8 *)p + 0x2E) != 0) {
        open = 0;
    } else {
        open = 1;
    }
    if (!open) {
        fn_8000CAF0(lbl_80293D20, parent);
        memset(lbl_80330D68, 0, 0x124);
        popup = lbl_80330D68;
        base = lbl_80277A20;
        *(f32 *)(popup + 0xDC) = (f32)x;
        *(f32 *)(popup + 0xE0) = (f32)y;
        *(f32 *)(popup + 0xF4) = (f32)x;
        *(f32 *)(popup + 0xF8) = (f32)y;
        *(f32 *)(popup + 0x10C) = lbl_8036A92C;
        *(f32 *)(popup + 0x110) = lbl_8036A92C;
        fn_8005C8B4(base + 0x42);
        fn_801475FC(base + 0x52, 0x64);
        fn_80167190(lbl_80330D68, expanded, (f32)x, (f32)y);
    }
    popup = lbl_80330D68;
    *(s16 *)(popup + 0xD8) = 1;
    *(s32 *)popup = *(s32 *)popup | lbl_80368DC4;
}
#pragma use_lmw_stmw reset

void fn_80166CB0(s32 arg0) {
    void fn_801475FC(void *, s32);
    void fn_8000C188(s32);
    extern void *lbl_80367240;
    extern f32 lbl_8036A92C;
    extern u8 lbl_80330D68[];
    extern s32 lbl_8036A938;
    extern f32 lbl_8036A93C;
    extern u8 lbl_80277A20[];
    extern f32 lbl_8036A940;
    unsigned int buttons;
    register unsigned long flags;
    f32 f5, f6, f7, f3;
    u8 *p;

    buttons = *(s32 *)((u8 *)lbl_80367240 + 4);
    if (buttons & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ buttons) & 0x0F001F7F) {
        p = lbl_80330D68;
        flags = *(s32 *)p;
        if (!(flags & 1)) {
            f5 = lbl_8036A93C + *(f32 *)(p + 0xDC);
            f7 = *(f32 *)(p + 0xF4);
            f6 = *(f32 *)(p + 0xF8);
            *(s32 *)p = flags | lbl_8036A938;
            f3 = lbl_8036A940 + *(f32 *)(p + 0xE0);
            *(f32 *)(p + 0xFC) = f7;
            *(f32 *)(p + 0x100) = f6;
            *(f32 *)(p + 0x104) = f5;
            *(f32 *)(p + 0x108) = f3;
            *(f32 *)(p + 0x114) = *(f32 *)(p + 0x10C);
            *(f32 *)(p + 0x118) = *(f32 *)(p + 0x110);
            *(f32 *)(p + 0x11C) = lbl_8036A92C;
            *(f32 *)(p + 0x120) = lbl_8036A92C;
            *(s32 *)(p + 0xCC) = 8;
            fn_801475FC(lbl_80277A20 + 0x6C, 0x64);
        }
        fn_8000C188(arg0);
    }
}

s32 fn_80166D8C(void *unused0) {
    void *fn_8000C0C0(void *);
    extern u8 lbl_80293D20[];
    void *p;

    p = fn_8000C0C0(lbl_80293D20);
    if (p == NULL) {
        return 0;
    }
    return *(u8 *)((u8 *)p + 0x2E) == 0;
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_80166DD0(void *arg0, void **arg1, f32 farg0, f32 farg1) {
    u8 *fn_8000E0E4(void *);
    void *fn_8001ED1C(void *);
    s32 fn_80010B78(void *, s32, f32);
    void *fn_8001CB64(void **);
    void *memcpy(void *, void *, u32);
    extern f32 lbl_8036A93C;
    extern f32 lbl_8036A940;
    extern f32 lbl_8036A944;
    extern f32 lbl_8036A948;
    extern f32 lbl_8036A94C;
    extern f32 lbl_8036A950;
    extern f32 lbl_8036A954;
    extern f32 lbl_8036A958;
    extern f32 lbl_8036A95C;
    extern f32 lbl_8036A960;
    extern f32 lbl_8036A964;
    extern f32 lbl_8036A968;
    extern f32 lbl_8036A96C;

    u8 *var_r29;
    s32 var_r28;
    s32 var_r27;
    s32 var_r26;
    u8 *var_r25;
    u8 *var_r4;
    f32 var_f7;
    f32 var_f6;
    f32 var_f5;
    f32 var_f2;
    u8 temp_r3;
    s32 temp_r3_2;
    u8 var_r0;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r0_4;
    s32 var_idx;
    u8 var_z;
    s32 lim;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    u64 flags;

    lim = -1;
    if (!(*(u32 *)arg0 & 1)) {
        *(f32 *)((u8 *)arg0 + 0xe4) = *(f32 *)((u8 *)arg0 + 0xdc);
        *(f32 *)((u8 *)arg0 + 0xe8) = *(f32 *)((u8 *)arg0 + 0xe0);
        *(f32 *)((u8 *)arg0 + 0xec) = farg0;
        *(f32 *)((u8 *)arg0 + 0xf0) = farg1;
        *(void **)((u8 *)arg0 + 0xc8) = arg1;
        var_r29 = fn_8000E0E4(fn_8001ED1C(*arg1));
        var_r28 = 0;
        ((u8 *)arg0)[4] = var_r28;
        var_r27 = 0;
        var_r4 = var_r29;
        ((u8 *)arg0)[0x44] = var_r28;
        var_r26 = var_r27;
        var_r25 = (u8 *)arg0 + (var_r28 << 6);
        ((u8 *)arg0)[0x84] = var_r28;
loop_3:
        temp_r3 = *var_r29;
        if ((s8)temp_r3 != 0) {
            if ((s8)temp_r3 != 0xa) {
                goto advance_char;
            }
        }
        if (var_r27 > 0) {
            memcpy(var_r25 + 4, var_r4, (u32)var_r27);
        }
        var_idx = var_r27 + 4;
        var_z = 0;
        var_r25[var_idx] = var_z;
        temp_r3_2 = fn_80010B78(var_r25 + 4, lim, lbl_8036A944);
        var_r25 += 0x40;
        var_r26 += 1;
        if (temp_r3_2 > var_r28) {
            var_r28 = temp_r3_2;
        }
        if ((s8)var_r29[0] == 0) {
            goto loop_done;
        }
        var_r29 += 1;
        var_r27 = 0;
        var_r4 = var_r29;
        goto loop_3;
advance_char:
        var_r29 += 1;
        var_r27 += 1;
        goto loop_3;
loop_done:
        *(s32 *)((u8 *)arg0 + 0xd0) = var_r26;
        *(s32 *)((u8 *)arg0 + 0xd4) = var_r28;
        temp_r3_3 = *arg1;
        if (temp_r3_3 != 0) {
            var_r0 = *(u8 *)((u8 *)temp_r3_3 + 0x12);
        } else {
            var_r0 = 0xc;
        }
        if (var_r0 == 7) {
            temp_r3_4 = fn_8001CB64(arg1);
            flags = *(u64 *)temp_r3_4;
            if (flags & 4ULL) {
                if ((f32)*(s32 *)((u8 *)arg0 + 0xd4) < lbl_8036A948) {
                    *(s32 *)((u8 *)arg0 + 0xd4) = (s32)lbl_8036A948;
                }
                *(s32 *)((u8 *)arg0 + 0xd0) += 1;
                goto after_type;
            }
        }
        temp_r3_5 = *arg1;
        if (temp_r3_5 != 0) {
            var_r0_2 = *(u8 *)((u8 *)temp_r3_5 + 0x12);
        } else {
            var_r0_2 = 0xc;
        }
        if (var_r0_2 != 0xb) {
            if (temp_r3_5 != 0) {
                var_r0_3 = *(u8 *)((u8 *)temp_r3_5 + 0x12);
            } else {
                var_r0_3 = 0xc;
            }
            if (var_r0_3 != 0xa) {
                if (temp_r3_5 != 0) {
                    var_r0_4 = *(u8 *)((u8 *)temp_r3_5 + 0x12);
                } else {
                    var_r0_4 = 0xc;
                }
                if (var_r0_4 == 9) {
                    if ((f32)*(s32 *)((u8 *)arg0 + 0xd4) < lbl_8036A94C) {
                        *(s32 *)((u8 *)arg0 + 0xd4) = (s32)lbl_8036A94C;
                    }
                } else {
                    if ((f32)*(s32 *)((u8 *)arg0 + 0xd4) < lbl_8036A950) {
                        *(s32 *)((u8 *)arg0 + 0xd4) = (s32)lbl_8036A950;
                    }
                }
                *(s32 *)((u8 *)arg0 + 0xd0) += 1;
            }
        }
after_type:
        var_f6 = (f32)(*(s32 *)((u8 *)arg0 + 0xd4) + 0x1e);
        var_f7 = (lbl_8036A93C * (f32)*(s32 *)((u8 *)arg0 + 0xd0)) + lbl_8036A954;
        if (var_f6 < lbl_8036A958) {
            var_f6 = lbl_8036A958;
        }
        if (var_f7 < lbl_8036A954) {
            var_f7 = lbl_8036A954;
        }
        var_f5 = lbl_8036A940 + farg1;
        var_f2 = -((lbl_8036A960 * var_f6) - (lbl_8036A95C + farg0));
        if (var_f2 < lbl_8036A964) {
            var_f2 = lbl_8036A95C;
        }
        if ((var_f2 + var_f6) > lbl_8036A968) {
            var_f2 = lbl_8036A968 - var_f6;
        }
        if ((var_f5 + var_f7) > lbl_8036A96C) {
            var_f5 = (var_f5 - lbl_8036A940) - var_f7;
        }
        *(f32 *)((u8 *)arg0 + 0xfc) = *(f32 *)((u8 *)arg0 + 0xf4);
        *(f32 *)((u8 *)arg0 + 0x100) = *(f32 *)((u8 *)arg0 + 0xf8);
        *(f32 *)((u8 *)arg0 + 0x104) = var_f2;
        *(f32 *)((u8 *)arg0 + 0x108) = var_f5;
        *(f32 *)((u8 *)arg0 + 0x114) = *(f32 *)((u8 *)arg0 + 0x10c);
        *(f32 *)((u8 *)arg0 + 0x118) = *(f32 *)((u8 *)arg0 + 0x110);
        *(f32 *)((u8 *)arg0 + 0x11c) = var_f6;
        *(f32 *)((u8 *)arg0 + 0x120) = var_f7;
        *(s32 *)((u8 *)arg0 + 0xcc) = 8;
    }
}
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma push
#pragma global_optimizer off
/* Split arg1's text at newlines into 64-byte line buffers at r31+4; store the line count (+0xD0) and widest line (+0xD4). */
static inline void MeasureTextLines_80167190(void *r31, void *arg1) {
    u8 *fn_8000E0E4(void *);
    s32 fn_80010B78(void *, s32, f32);
    void *memcpy(void *, void *, u32);
    u8 *var_r26;
    s32 var_r27;
    s32 var_r28;
    s32 var_r29;
    u8 *var_r30;
    u8 *var_r4;
    u8 temp_r3;
    s32 temp_r3_2;

    var_r30 = fn_8000E0E4(arg1);
    var_r29 = 0;
    var_r26 = ((u8 *)r31) + (var_r29 << 6);
    ((u8 *)r31)[4] = var_r29;
    /* copy chain (inline, global optimizer off): li r28; mr r27,r28 */
    var_r28 = var_r29;
    var_r4 = var_r30;
    ((u8 *)r31)[0x44] = var_r29;
    var_r27 = var_r28;
    ((u8 *)r31)[0x84] = var_r29;
    goto loop_3;
loop_3:
    temp_r3 = var_r30[0];
    /* the text's last line (ended by NUL, not '\n') is measured too */
    if ((s8)temp_r3 != 0 && (s8)var_r30[0] != 0xa) goto advance_char;
    if (var_r28 > 0) {
        memcpy(var_r26 + 4, var_r4, (u32)var_r28);
    }
    (var_r26 + 4)[var_r28] = 0;
    temp_r3_2 = fn_80010B78(var_r26 + 4, -1, (1.0f));
    var_r26 += 0x40;
    var_r27 += 1;
    if (temp_r3_2 > var_r29) {
        var_r29 = temp_r3_2;
    }
    if ((s8)var_r30[0] == 0) goto done;
    var_r30 += 1;
    var_r28 = 0;
    var_r4 = var_r30;
    goto loop_3;
advance_char:
    var_r30 += 1;
    var_r28 += 1;
    goto loop_3;
done:
    *(s32 *)((u8 *)r31 + 0xd0) = var_r27;
    *(s32 *)((u8 *)r31 + 0xd4) = var_r29;
}

void fn_80167190(void *arg0, void *arg1, f32 farg0, f32 farg1) {
    extern f32 lbl_8036A93C;
    extern f32 lbl_8036A940;
    extern f32 lbl_8036A954;
    extern f32 lbl_8036A958;
    extern f32 lbl_8036A95C;
    extern f32 lbl_8036A960;
    extern f32 lbl_8036A964;
    extern f32 lbl_8036A968;
    extern f32 lbl_8036A96C;
    void *r31;
    f32 var_f5;
    f32 var_f6;
    f32 var_f7;
    f32 var_f2;

    r31 = arg0;
    if (!(*(u32 *)r31 & 1)) {
        *(f32 *)((u8 *)r31 + 0xe4) = *(f32 *)((u8 *)r31 + 0xdc);
        *(f32 *)((u8 *)r31 + 0xe8) = *(f32 *)((u8 *)r31 + 0xe0);
        *(f32 *)((u8 *)r31 + 0xec) = farg0;
        *(f32 *)((u8 *)r31 + 0xf0) = farg1;
        *(s32 *)((u8 *)r31 + 0xc8) = 0;
        if (arg1 != 0) {
            MeasureTextLines_80167190(r31, arg1);
        } else {
            ((u8 *)r31)[4] = 0;
        }
        var_f6 = (f32)(*(s32 *)((u8 *)r31 + 0xd4) + 0x1e);
        var_f7 = (lbl_8036A93C * (f32)*(s32 *)((u8 *)r31 + 0xd0)) + lbl_8036A954;
        if (var_f6 < lbl_8036A958) {
            var_f6 = lbl_8036A958;
        }
        if (var_f7 < lbl_8036A954) {
            var_f7 = lbl_8036A954;
        }
        var_f2 = (lbl_8036A95C + farg0) - (lbl_8036A960 * var_f6);
        var_f5 = lbl_8036A940 + farg1;
        if (var_f2 < lbl_8036A964) {
            var_f2 = lbl_8036A95C;
        }
        if ((var_f2 + var_f6) > lbl_8036A968) {
            var_f2 = lbl_8036A968 - var_f6;
        }
        if ((var_f5 + var_f7) > lbl_8036A96C) {
            var_f5 = (var_f5 - lbl_8036A940) - var_f7;
        }
        *(f32 *)((u8 *)r31 + 0xfc) = *(f32 *)((u8 *)r31 + 0xf4);
        *(f32 *)((u8 *)r31 + 0x100) = *(f32 *)((u8 *)r31 + 0xf8);
        *(f32 *)((u8 *)r31 + 0x104) = var_f2;
        *(f32 *)((u8 *)r31 + 0x108) = var_f5;
        *(f32 *)((u8 *)r31 + 0x114) = *(f32 *)((u8 *)r31 + 0x10c);
        *(f32 *)((u8 *)r31 + 0x118) = *(f32 *)((u8 *)r31 + 0x110);
        *(f32 *)((u8 *)r31 + 0x11c) = var_f6;
        *(f32 *)((u8 *)r31 + 0x120) = var_f7;
        *(s32 *)((u8 *)r31 + 0xcc) = 8;
    }
}
#pragma global_optimizer reset
#pragma pop

#pragma dont_inline on
void fn_801673D0(void *arg0) {
 void fn_801475FC(void *,s32);
 extern u8 lbl_80277A20[]; extern s32 lbl_8036A938;
 extern f32 lbl_8036A93C; extern f32 lbl_8036A940; extern f32 lbl_8036A92C;
 s32 flags; s32 mask; s32 eight; u8 *base;
 f32 t; f32 zero = lbl_8036A92C; f32 dy; f32 dx;
 flags=*(s32 *)arg0;
 if(!(flags&1)) {
 mask=lbl_8036A938; dx=lbl_8036A93C; eight=8;
 *(s32 *)arg0=flags|mask; dy=lbl_8036A940;
 base=lbl_80277A20;
 t=*(f32 *)((u8 *)arg0+0xF4); *(f32 *)((u8 *)arg0+0xFC)=t;
 t=*(f32 *)((u8 *)arg0+0xF8); *(f32 *)((u8 *)arg0+0x100)=t;
 t=*(f32 *)((u8 *)arg0+0xDC); *(f32 *)((u8 *)arg0+0x104)=dx+t;
 t=*(f32 *)((u8 *)arg0+0xE0); *(f32 *)((u8 *)arg0+0x108)=dy+t;
 t=*(f32 *)((u8 *)arg0+0x10C); *(f32 *)((u8 *)arg0+0x114)=t;
 t=*(f32 *)((u8 *)arg0+0x110); *(f32 *)((u8 *)arg0+0x118)=t;
 *(f32 *)((u8 *)arg0+0x11C)=zero; *(f32 *)((u8 *)arg0+0x120)=zero;
 *(s32 *)((u8 *)arg0+0xCC)=eight;
 fn_801475FC(base+0x6C,0x64);
 }
}
#pragma dont_inline reset

#pragma use_lmw_stmw reset

void fn_8016746C(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1) {
    void *fn_8000C0C0(void *);
    void *fn_8000CAF0(void *, s32);
    void fn_8005C8B4(void *);
    void fn_801475FC(void *, s32);
    void fn_80166DD0(void *, s32, f32, f32);
    void *memset(void *, s32, s32);
    extern u8 lbl_80293D20[];
    extern u8 lbl_80330D68[];
    extern u8 lbl_80277A20[];
    extern f32 lbl_8036A92C;
    void *proc;
    u8 flag;
    f32 z;
    u8 *sfx;

    proc = fn_8000C0C0(lbl_80293D20);
    if (proc == NULL) {
        flag = 0;
    } else if (*(u8 *)((u8 *)proc + 0x2E) != 0) {
        flag = 0;
    } else {
        flag = 1;
    }
    if (flag == 0) {
        fn_8000CAF0(lbl_80293D20, arg1);
        memset(lbl_80330D68, 0, 0x124);
        *(f32 *)((u8 *)arg0 + 0xDC) = farg0;
        z = lbl_8036A92C;
        sfx = lbl_80277A20;
        *(f32 *)((u8 *)arg0 + 0xE0) = farg1;
        *(f32 *)((u8 *)arg0 + 0xF4) = farg0;
        *(f32 *)((u8 *)arg0 + 0xF8) = farg1;
        *(f32 *)((u8 *)arg0 + 0x10C) = z;
        *(f32 *)((u8 *)arg0 + 0x110) = z;
        fn_8005C8B4(sfx + 0x42);
        fn_801475FC(lbl_80277A20 + 0x52, 0x64);
        fn_80166DD0(arg0, arg2, farg0, farg1);
    }
}

void fn_8016758C(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1) {
    void *fn_8000C0C0(void *);
    void *fn_8000CAF0(void *, s32);
    void fn_8005C8B4(void *);
    void fn_801475FC(void *, s32);
    void fn_80167190(void *, s32, f32, f32);
    void *memset(void *, int, s32);

    extern u8 lbl_80293D20[];
    extern u8 lbl_80330D68[];
    extern u8 lbl_80277A20[];
    extern f32 lbl_8036A92C;

    void *temp_r3;
    u8 var_r0;
    f32 f0;
    u8 *base;

    temp_r3 = fn_8000C0C0(lbl_80293D20);
    if (temp_r3 == NULL) {
        var_r0 = 0;
    } else if (*(u8 *)((u8 *)temp_r3 + 0x2E) != 0) {
        var_r0 = 0;
    } else {
        var_r0 = 1;
    }
    if (var_r0 == 0) {
        fn_8000CAF0(lbl_80293D20, arg1);
        memset(lbl_80330D68, 0, 0x124);
        *(f32 *)((u8 *)arg0 + 0xDC) = farg0;
        base = lbl_80277A20;
        f0 = lbl_8036A92C;
        *(f32 *)((u8 *)arg0 + 0xE0) = farg1;
        *(f32 *)((u8 *)arg0 + 0xF4) = farg0;
        *(f32 *)((u8 *)arg0 + 0xF8) = farg1;
        *(f32 *)((u8 *)arg0 + 0x10C) = f0;
        *(f32 *)((u8 *)arg0 + 0x110) = f0;
        fn_8005C8B4(base + 0x42);
        fn_801475FC(base + 0x52, 0x64);
        fn_80167190(arg0, arg2, farg0, farg1);
    }
}

void fn_801676AC(void *arg0, register s32 arg1) {
#ifdef __MWERKS__
#pragma push
#pragma opt_common_subs off
#endif
    void *memset(void *, s32, s32);
    void fn_8000C188(s32);
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_8000A258(void);
    void fn_80009B8C(s32);
    void fn_8000A248(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8008BF68(s32, s32, s32);
    u8 *fn_8018D900(s32);
    void **fn_8006EDD8(void *, s32);
    void fn_80009F90(void *, s32, s32);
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
    extern u32 lbl_8036A928;
    extern f32 lbl_8036A92C, lbl_8036A944;
    extern f32 lbl_8036A954, lbl_8036A958, lbl_8036A964;
    extern f32 lbl_8036A970, lbl_8036A974, lbl_8036A978, lbl_8036A97C;
    extern f32 lbl_8036A980, lbl_8036A984, lbl_8036A988;
    extern f32 lbl_8036A98C, lbl_8036A990;

    typedef union { u32 word; u8 byte[4]; } PopupColor;
    char text[0x18];
    PopupColor color;
    PopupColor initial;
    volatile PopupColor c9, c0, c1, c2, c3, c4, c5, c6, c7, c8;
    register u8 *self;
    register s16 tx, ty, px;
    register s32 n;
    register u8 *line;
    register f32 f31, f30, f29, f28, f27, f26, f25, f24, f23, f22;
    u8 *cp;
    u8 *item;
    u8 *data;
    u8 type, minRange, maxRange;
    u16 h, w;
    u16 *dim;
    f32 xmax, ymax;
    char *msg;
    void *rank;

    self = (u8 *)arg0;
    if ((*(u32 *)self & 1) && *(s32 *)(self + 0xCC) <= 0) {
        memset(lbl_80330D68, 0, 0x124);
        fn_8000C188(arg1);
        return;
    }
    if (*(s32 *)(self + 0xCC) > 0) {
        *(s32 *)(self + 0xCC) -= 1;
        arg1 = 8 - *(s32 *)(self + 0xCC);
        *(f32 *)(self + 0xDC) = fn_800067BC(4, *(f32 *)(self + 0xE4), *(f32 *)(self + 0xEC), (f32)arg1, lbl_8036A970);
        *(f32 *)(self + 0xE0) = fn_800067BC(4, *(f32 *)(self + 0xE8), *(f32 *)(self + 0xF0), (f32)arg1, lbl_8036A970);
        *(f32 *)(self + 0xF4) = fn_800067BC(4, *(f32 *)(self + 0xFC), *(f32 *)(self + 0x104), (f32)arg1, lbl_8036A970);
        *(f32 *)(self + 0xF8) = fn_800067BC(4, *(f32 *)(self + 0x100), *(f32 *)(self + 0x108), (f32)arg1, lbl_8036A970);
        *(f32 *)(self + 0x10C) = fn_800067BC(4, *(f32 *)(self + 0x114), *(f32 *)(self + 0x11C), (f32)arg1, lbl_8036A970);
        *(f32 *)(self + 0x110) = fn_800067BC(4, *(f32 *)(self + 0x118), *(f32 *)(self + 0x120), (f32)arg1, lbl_8036A970);
    }
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
    if (!(*(u32 *)self & 1) && !(*(u32 *)self & 2)) {
        fn_8000A258();
        fn_80009D74(lbl_8036A92C, lbl_8036A92C, lbl_8036A974, lbl_8036A944);
        fn_8000A248();
        fn_8008BF68((s32)(lbl_8036A978 + *(f32 *)(self + 0xDC) - lbl_8036A970),
                           (s32)(lbl_8036A974 + *(f32 *)(self + 0xE0)), 1);
    }

    f27 = lbl_8036A944;
    f26 = f27;
    f25 = *(f32 *)(self + 0x10C);
    f24 = *(f32 *)(self + 0x110);
    if (*(s16 *)(self + 0xD8) == 1) {
        initial.word = lbl_8036A928;
        color.byte[0] = initial.byte[0];
        color.byte[1] = initial.byte[1];
        color.byte[2] = initial.byte[2];
        color.byte[3] = initial.byte[3];
    } else {
        cp = fn_8018D900(1);
        color.byte[0] = cp[0];
        color.byte[1] = cp[1];
        color.byte[2] = cp[2];
        color.byte[3] = cp[3];
    }
    fn_8000A258();
    fn_80009D74(lbl_8036A92C, lbl_8036A92C, lbl_8036A97C, lbl_8036A944);
    fn_8000A248();
    if (*(f32 *)(self + 0x10C) < lbl_8036A958) {
        f25 = lbl_8036A958;
        f27 = *(f32 *)(self + 0x10C) * lbl_8036A980;
    }
    if (*(f32 *)(self + 0x110) < lbl_8036A954) {
        f24 = lbl_8036A954;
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
        fn_80007818(lbl_8036A954 * f27 + x, lbl_8036A964 * f26 + y, (f32)h, (f32)w);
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
        fn_80007818(lbl_8036A954 * f27 + x, lbl_8036A964 * f26 + y, (f32)h, (f32)w);
        fn_800076AC(c0.byte[0], c0.byte[1], c0.byte[2], 0xFF);
        fn_800075D8();
        fn_80007884();
    }

    {
        register f32 x, y;
        f32 span, border;
        x = lbl_8036A954 * f27 + *(f32 *)(self + 0xF4);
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
        span = *(volatile f32 *)&lbl_8036A988;
        border = *(volatile f32 *)&lbl_8036A964;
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
        f29 = (f24 - lbl_8036A954) * f26;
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
    f27 = (f25 - lbl_8036A954) * f27;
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
    tx = (s32)(lbl_8036A98C + *(f32 *)(self + 0xF4));
    ty = (s32)(lbl_8036A990 + *(f32 *)(self + 0xF8));
    fn_8000A258();
    {
        f32 zero = *(volatile f32 *)&lbl_8036A92C;
        f32 one = *(volatile f32 *)&lbl_8036A944;
        fn_80009D74(zero, zero, one, one);
    }
    fn_8000A174(0, 0x13);
    fn_80009BC0(fn_80168DE0, 0);
    fn_8000A248();
    item = *(u8 **)(self + 0xC8);
    if (item != NULL) {
        data = *(u8 **)item;
        type = data != NULL ? data[0x12] : 0xC;
        if (type == 7 && (*(u64 *)fn_8001CB64(item) & 4ULL) != 0) {
            data = **(u8 ***)(self + 0xC8);
            msg = fn_8000E0E4(fn_8001E5D0(data != NULL ? data[0x12] : 0xC, 0));
            fn_8001003C(tx, ty, 6, 0, 1, lbl_8036A944, lbl_8036A92C, (const char *)msg);
            data = **(u8 ***)(self + 0xC8);
            msg = fn_8000E0E4(fn_8001E5D0(data != NULL ? data[0x12] : 0xC, 0));
            px = fn_80010B78(msg, -1, lbl_8036A944) + tx;
            px = (s16)(px + 6);
            data = **(u8 ***)(self + 0xC8);
            rank = fn_8001CDE4(data != NULL ? data[0x16] : 0);
            fn_8001003C(px, ty, 2, 0, 0, lbl_8036A944, lbl_8036A92C, (const char *)((char *)lbl_80277A20 + 0x87), rank);
            sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D37C(*(void **)(self + 0xC8)));
            arg1 = (s16)fn_80010B78(text, -1, lbl_8036A944);
            msg = fn_8000E0E4(lbl_80277A20 + 0x8D);
            fn_8001003C((s16)(px + 0x1E), ty, 6, 0, 1, lbl_8036A944, lbl_8036A92C, (const char *)msg);
            maxRange = fn_8001D37C(*(void **)(self + 0xC8));
            fn_8001003C((s16)((s16)(px + 0x55) - arg1 / 2), ty, 2, 0, 0,
                         lbl_8036A944, lbl_8036A92C, (const char *)((char *)lbl_80277A20 + 0x8A), (u8)maxRange);
            msg = fn_8000E0E4(lbl_80277A20 + 0x94);
            fn_8001003C((s16)(px + 0x6E), ty, 6, 0, 1, lbl_8036A944, lbl_8036A92C, (const char *)msg);
            px += 0xB4;
            data = **(u8 ***)(self + 0xC8);
            if (strcmp(data != NULL ? *(void **)data : NULL, lbl_80277A20 + 0x9B) == 0) {
                strcpy(text, fn_8000E0E4(lbl_80277A20 + 0xAA));
            } else {
                item = *(u8 **)(self + 0xC8);
                data = *(u8 **)item;
                minRange = data != NULL ? data[0x1D] : 0;
                if (minRange == (u8)fn_8001DDB4(*(void **)item)) {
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
            arg1 = (s16)fn_80010B78(text, -1, lbl_8036A944);
            fn_8001003C((s16)(px - arg1 / 2), ty, 2, 0, 0, lbl_8036A944, lbl_8036A92C, (const char *)text);
            line = self;
            px = (s16)ty;
            for (n = 0; n < 2; n++, line += 0x40) {
                if ((u32)line + 4 != 0) {
                    fn_8001003C(tx, (s16)(px + (n + 1) * 0x18), 2, 0, 0,
                                 lbl_8036A944, lbl_8036A92C, (const char *)((char *)line + 4));
                }
            }
        } else {
            item = *(u8 **)(self + 0xC8);
            data = *(u8 **)item;
            if ((u8)(data != NULL ? data[0x12] : 0xC) == 0xB ||
                (u8)(data != NULL ? data[0x12] : 0xC) == 0xA) {
                line = self;
                px = (s16)ty;
                for (n = 0; n < 3; n++, px += 0x18, line += 0x40) {
                    if ((u32)line + 4 != 0) {
                        fn_8001003C(tx, (s16)px, 2, 0, 0, lbl_8036A944, lbl_8036A92C, (const char *)((char *)line + 4));
                    }
                }
            } else {
                px = tx;
                if ((u8)(data != NULL ? data[0x12] : 0xC) != 9) {
                    type = data != NULL ? data[0x12] : 0xC;
                    msg = fn_8000E0E4(fn_8001E5D0(type, fn_8001D500(item)));
                    fn_8001003C(tx, ty, 6, 0, 1, lbl_8036A944, lbl_8036A92C, (const char *)msg);
                    data = **(u8 ***)(self + 0xC8);
                    msg = fn_8000E0E4(fn_8001E5D0(data != NULL ? data[0x12] : 0xC, 0));
                    px = fn_80010B78(msg, -1, lbl_8036A944) + px;
                    px = (s16)(px + 6);
                    data = **(u8 ***)(self + 0xC8);
                    rank = fn_8001CDE4(data != NULL ? data[0x16] : 0);
                    fn_8001003C(px, ty, 2, 0, 0, lbl_8036A944, lbl_8036A92C, (const char *)((char *)lbl_80277A20 + 0x87), rank);
                    px += 0x1E;
                }
                sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D500(*(void **)(self + 0xC8)));
                arg1 = (s16)fn_80010B78(text, -1, lbl_8036A944);
                msg = fn_8000E0E4(lbl_80277A20 + 0xD2);
                fn_8001003C(px, ty, 6, 0, 1, lbl_8036A944, lbl_8036A92C, (const char *)msg);
                fn_8001003C((s16)((s16)((s16)px + 0x37) - arg1 / 2), ty, 2, 0, 0,
                             lbl_8036A944, lbl_8036A92C, (const char *)text);
                px = (s16)px;
                sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D47C(*(void **)(self + 0xC8)));
                arg1 = (s16)fn_80010B78(text, -1, lbl_8036A944);
                msg = fn_8000E0E4(lbl_80277A20 + 0xD9);
                fn_8001003C((s16)(px + 0x50), ty, 6, 0, 1, lbl_8036A944, lbl_8036A92C, (const char *)msg);
                fn_8001003C((s16)((s16)(px + 0x87) - arg1 / 2), ty, 2, 0, 0,
                             lbl_8036A944, lbl_8036A92C, (const char *)text);
                sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D3FC(*(void **)(self + 0xC8)));
                arg1 = (s16)fn_80010B78(text, -1, lbl_8036A944);
                msg = fn_8000E0E4(lbl_80277A20 + 0xE0);
                fn_8001003C((s16)(px + 0xA0), ty, 6, 0, 1, lbl_8036A944, lbl_8036A92C, (const char *)msg);
                fn_8001003C((s16)((s16)(px + 0xD7) - arg1 / 2), ty, 2, 0, 0,
                             lbl_8036A944, lbl_8036A92C, (const char *)text);
                sprintf(text, (char *)lbl_80277A20 + 0x8A, (u8)fn_8001D37C(*(void **)(self + 0xC8)));
                arg1 = (s16)fn_80010B78(text, -1, lbl_8036A944);
                msg = fn_8000E0E4(lbl_80277A20 + 0x8D);
                fn_8001003C((s16)(px + 0xF0), ty, 6, 0, 1, lbl_8036A944, lbl_8036A92C, (const char *)msg);
                maxRange = fn_8001D37C(*(void **)(self + 0xC8));
                fn_8001003C((s16)((s16)(px + 0x127) - arg1 / 2), ty, 2, 0, 0,
                             lbl_8036A944, lbl_8036A92C, (const char *)((char *)lbl_80277A20 + 0x8A), (u8)maxRange);
                msg = fn_8000E0E4(lbl_80277A20 + 0x94);
                fn_8001003C((s16)(px + 0x140), ty, 6, 0, 1, lbl_8036A944, lbl_8036A92C, (const char *)msg);
                data = **(u8 ***)(self + 0xC8);
                maxRange = data != NULL ? fn_8001DDBC(data) : 0;
                item = *(u8 **)(self + 0xC8);
                data = *(u8 **)item;
                minRange = data != NULL ? data[0x1D] : 0;
                if (minRange == maxRange) {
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
                arg1 = (s16)fn_80010B78(text, -1, lbl_8036A944);
                fn_8001003C((s16)((s16)(px + 0x17C) - arg1 / 2), ty, 2, 0, 0,
                             lbl_8036A944, lbl_8036A92C, (const char *)text);
                line = self;
                px = (s16)ty;
                for (n = 0; n < 2; n++, line += 0x40) {
                    if ((u32)line + 4 != 0) {
                        fn_8001003C(tx, (s16)(px + (n + 1) * 0x18), 2, 0, 0,
                                     lbl_8036A944, lbl_8036A92C, (const char *)((char *)line + 4));
                    }
                }
            }
        }
    } else {
        line = self;
        px = (s16)ty;
        for (n = 0; n < 3; n++, px += 0x18, line += 0x40) {
            if ((u32)line + 4 != 0) {
                fn_8001003C(tx, (s16)px, 2, 0, 0, lbl_8036A944, lbl_8036A92C, (const char *)((char *)line + 4));
            }
        }
    }
    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
#ifdef __MWERKS__
#pragma pop
#endif
}

void fn_80168D3C(s32 arg0) {
    void fn_801676AC(void *, s32);
    extern u8 lbl_80330D68[16];
    fn_801676AC(lbl_80330D68, arg0);
}

#pragma opt_common_subs off
void fn_80168D68(s32 arg0) {
    u32 fn_8005C6A0(void *);
    void fn_8006EEFC(void *, void *);
    M2C_UNK fn_8000C188(s32);
    extern u8 lbl_80277A20[];
    extern u8 lbl_80330D68[];
    u8 ok;

    if (!(fn_8005C6A0(lbl_80277A20 + 0x42) & 0x2000)) {
        ok = 0;
    } else {
        fn_8006EEFC(lbl_80330D68 + 0xC4, lbl_80277A20 + 0x42);
        ok = 1;
    }
    if (ok) {
        fn_8000C188(arg0);
    }
}

void fn_80168DE0(void) {
    void GXSetScissor(s32, s32, s32, s32);
    s32 __cvt_fp2unsigned(f32);
    extern u8 lbl_80330D68[];
    extern f32 lbl_8036A95C;
    extern const f32 lbl_8036A964;
    extern f32 lbl_8036A970;

    unsigned long c;
    s32 b;
    f32 t;
    s32 d;
    s32 a;

    t = lbl_8036A964;
    a = __cvt_fp2unsigned(*(f32 *)(lbl_80330D68 + 0x110) - t);
    b = __cvt_fp2unsigned(*(f32 *)(lbl_80330D68 + 0x10C) - lbl_8036A95C);
    c = __cvt_fp2unsigned(lbl_8036A970 + *(f32 *)(lbl_80330D68 + 0xF8));
    d = __cvt_fp2unsigned(lbl_8036A970 + *(f32 *)(lbl_80330D68 + 0xF4));

    GXSetScissor(d, c, b, a);
}

s32 fn_80168E90(s32 arg0) {
    s32 fn_8000CAA0(void *, s32);
    void fn_8016A6A4(void);
    extern u8 lbl_80277B10[];
    s32 result;

    result = fn_8000CAA0(lbl_80277B10, arg0);
    if (result != 0) {
        fn_8016A6A4();
    }
    return result;
}

#pragma opt_common_subs reset
void fn_80168ED4(void *arg0) {
    M2C_UNK fn_8003F670(s32);
    M2C_UNK fn_80161F7C(void *);
    M2C_UNK fn_8016A650(void *, M2C_UNK);
    fn_80161F7C(arg0);
    fn_8003F670(M2C_FIELD(arg0, s32 *, 0x44));
    if (arg0 != NULL) {
        fn_8016A650(arg0, 0);
    }
}

void fn_80168F1C(void *arg0) {
    s32 fn_8003FCCC(s32);
    M2C_UNK fn_80162018(void *);
    M2C_UNK fn_801620AC();
    fn_80162018(arg0);
    M2C_FIELD(arg0, s32 *, 0x44) = fn_8003FCCC(fn_801620AC());
}

void fn_80168F54(s32 arg0) {
    M2C_UNK fn_8000C188(s32);
    s32 fn_80161FB8();
    if (fn_80161FB8() != 0) {
        fn_8000C188(arg0);
    }
}

void fn_80168F90(void *arg0) {
void fn_80162054(void);
void *fn_8014D8FC(void *);
void fn_8016A5DC(void *,s32,f32);
void fn_80176888(void *,void *,f32,f32);
void fn_8000C070(void *,s32);
void *fn_800C42D8(s32);
void *fn_80169104(void *,s16,s16,s16,s16);
void fn_8013B064(void *,void *);
void fn_801400F4(void *,void *);
extern u8 lbl_80277B7C[],lbl_802CA264[];
extern f32 lbl_8036A9A0,lbl_8036A9A4,lbl_8036A9A8;
void *panel,*unit;
fn_80162054();
fn_8016A5DC(arg0,M2C_FIELD(fn_8014D8FC(lbl_80330708),s32 *,0x44),lbl_8036A9A0);
if(M2C_FIELD(lbl_802EF4C8,u8 *,0x14)==0) {
fn_80176888(lbl_80277B7C+0x2B,arg0,lbl_8036A9A4,lbl_8036A9A8);
fn_8000C070(arg0,1);
} else {
panel=fn_800C42D8(0xD8);
if(panel) panel=fn_80169104(panel,0x138,0x50,0xD3,0x1F4);
M2C_FIELD(panel,s16 *,0x58)=2;
unit=M2C_FIELD(lbl_802CA264,void **,0);
while(unit) { fn_8013B064(panel,unit); unit=M2C_FIELD(unit,void **,0x184); }
unit=M2C_FIELD(lbl_802CA264,void **,0x3C);
while(unit) { fn_8013B064(panel,unit); unit=M2C_FIELD(unit,void **,0x184); }
fn_801400F4(arg0,panel);
}
}

void fn_801690B0(s32 arg0) {
 void fn_8000C070(s32, s32);
 void fn_8013FDA0(s32);
 extern void *lbl_80367240;
 u32 temp;
 u32 *p;
 p = lbl_80367240;
 temp = p[2];
 if ((temp ^ p[1]) & temp & 0x200) fn_8000C070(arg0, 1);
 fn_8013FDA0(arg0);
}

#pragma cplusplus on
  extern "C" void *fn_8016915C(void *, s32, s32, s32, s32);
  extern "C" u8 lbl_80291AC8[];
  extern "C" void *fn_80169104(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
      struct Obj {
          virtual void m08() = 0;
          virtual void m0C() = 0;
          virtual void m10() = 0;
          virtual void m14() = 0;
          virtual void m18() = 0;
          virtual void m1C() = 0;
          virtual void m20() = 0;
          virtual void m24() = 0;
          virtual void m28() = 0;
      };
      fn_8016915C(arg0, arg1, arg2, arg3, arg4);
      M2C_FIELD(arg0, void **, 0) = lbl_80291AC8;
      M2C_FIELD(arg0, s16 *, 0xD4) = 1;
      ((Obj *) arg0)->m28();
      return arg0;
  }

#pragma cplusplus on
extern "C" void *fn_8016915C(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void fn_80142060(void *);
    void fn_8013BBF8(void *);
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80292230[];
    extern u8 lbl_80292208[];
    extern u8 lbl_80291B70[];
    extern u8 lbl_80295478[];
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
    };
    struct Sub {
        virtual void v0() = 0;
        virtual void v1() = 0;
    };
    void *self;
    u8 *self2;
    f32 one;

    self = arg0;
    self2 = (u8 *)arg0;
    init_761F8_base(self, arg1, arg2, 0x108, arg3, arg4);
    *(void **)self = lbl_80292208;
    fn_80142060(self2 + 0x3C);
    *(void **)self = lbl_80291B70;
    *(s32 *)((u8 *)self + 0x48) = 0;
    *(u8 *)((u8 *)self + 0x4C) = 1;
    *(u8 *)((u8 *)self + 0x4D) = 0;
    *(s16 *)((u8 *)self + 0x4E) = 0;
    *(s16 *)((u8 *)self + 0x52) = -1;
    *(s16 *)((u8 *)self + 0x54) = -1;
    *(s16 *)((u8 *)self + 0x56) = 0;
    *(s16 *)((u8 *)self + 0x58) = 1;
    *(s16 *)((u8 *)self + 0x5A) = 0x20;
    *(f32 *)((u8 *)self + 0x5C) = (0.0f);
    *(s16 *)((u8 *)self + 0x60) = 0;
    *(s16 *)((u8 *)self + 0x62) = 0x10;
    *(s16 *)((u8 *)self + 0x64) = 0;
    fn_8013BBF8((u8 *)self + 0x70);
    *(s32 *)((u8 *)self + 0x7C) = 0;
    *(void **)((u8 *)self + 0x84) = lbl_80295478;
    {
        f32 f0 = (0.0f);
        f32 f1 = (1.0f);
        *(s32 *)((u8 *)self + 0x88) = 0;
        *(s32 *)((u8 *)self + 0x8C) = 2;
        *(u8 *)((u8 *)self + 0x90) = 1;
        *(u8 *)((u8 *)self + 0x91) = 1;
        *(s16 *)((u8 *)self + 0x98) = 0;
        *(s16 *)((u8 *)self + 0x9A) = 0;
        *(f32 *)((u8 *)self + 0x9C) = f1;
        *(f32 *)((u8 *)self + 0xA0) = f1;
        *(u8 *)((u8 *)self + 0xA4) = 0xFF;
        *(u8 *)((u8 *)self + 0xA5) = 0xFF;
        *(u8 *)((u8 *)self + 0xA6) = 0xFF;
        *(u8 *)((u8 *)self + 0xA7) = 0xFF;
        *(f32 *)((u8 *)self + 0xA8) = f0;
        ((Sub *)((u8 *)self + 0x84))->v1();
    }
    *(void **)((u8 *)self + 0xAC) = lbl_80295478;
    {
        f32 f0 = (0.0f);
        f32 f1 = (1.0f);
        *(s32 *)((u8 *)self + 0xB0) = 0;
        *(s32 *)((u8 *)self + 0xB4) = 3;
        *(u8 *)((u8 *)self + 0xB8) = 1;
        *(u8 *)((u8 *)self + 0xB9) = 1;
        *(s16 *)((u8 *)self + 0xC0) = 0;
        *(s16 *)((u8 *)self + 0xC2) = 0;
        *(f32 *)((u8 *)self + 0xC4) = f1;
        *(f32 *)((u8 *)self + 0xC8) = f1;
        *(u8 *)((u8 *)self + 0xCC) = 0xFF;
        *(u8 *)((u8 *)self + 0xCD) = 0xFF;
        *(u8 *)((u8 *)self + 0xCE) = 0xFF;
        *(u8 *)((u8 *)self + 0xCF) = 0xFF;
        *(f32 *)((u8 *)self + 0xD0) = f0;
        ((Sub *)((u8 *)self + 0xAC))->v1();
    }
    ((Obj *)self)->v8();
    return self;
}

extern "C" void fn_80169394(void) {
    extern u8 lbl_80330708[];
    void fn_8014C798(void *);
    void fn_800163F8(void);
    void fn_80016180(void);
    void fn_8014CBD8(void *, f32, f32);
    void fn_800187F0(void);

    fn_8014C798(lbl_80330708);
    fn_800163F8();
    fn_80016180();
    fn_8014CBD8(lbl_80330708, (f32)(s8)lbl_80330708[0x52], (f32)(s8)lbl_80330708[0x53]);
    fn_800187F0();
}

extern "C" void fn_80169414(s32 arg0) {
    void fn_8014C7C0(void *, s32);
    void fn_801455B8(s32);
    void fn_80013A90(void *);
    void fn_800138F4(void);
    void fn_800C08AC(void *, s32);
    extern u8 lbl_80330708[];
    extern u8 lbl_80277BC0[];

    fn_8014C7C0(lbl_80330708, 0);
    fn_801455B8(0);
    fn_80013A90(lbl_80277BC0 + 0x85);
    fn_800138F4();
    fn_800C08AC(lbl_80277BC0 + 0x9d, arg0);
}

#pragma cplusplus reset

extern "C" u32 fn_8016947C(void) {
    return lbl_80330708[0x55] != 0;
}

#pragma cplusplus reset
void fn_80169498(void) {
    M2C_FIELD(&lbl_80330708, s8 *, 0x55) = 1;
}

void fn_801694AC(s32 arg0, s32 arg1) {
    extern u8 lbl_80294060[];
    void *fn_8000CAA0(u8 *, s32);
    s32 *obj;
    obj = (s32 *)fn_8000CAA0(lbl_80294060, arg1);
    obj[0x30 / 4] = arg0;
}

void fn_801694E4(void) {
    extern u16 lbl_80277BC0[];
    fn_801475FC((u8 *)&lbl_80277BC0 + 0xAE, 0x64);
}

void fn_80169514(void) {
    extern u8 lbl_80277BC0[];
    u32 fn_8000BCA4(void *);
    void fn_8000A408(void);
    void fn_8013FEF0(void);
    fn_8013FEF0();
    if (fn_8000BCA4(lbl_80277BC0 + 0xBE) != 0) {
        fn_8000A408();
    }
}

void fn_80169550(void *arg0) {
    void fn_8012C964(void *);
    extern u8 lbl_80330708[];
    *(s32 *)(lbl_80330708 + 0xB0) = *(s32 *)((u8 *)arg0 + 0x30);
    fn_8012C964(arg0);
}

void fn_80169580(void) {
    extern u8 lbl_80277BC0[];
    u32 fn_8000BCA4(void *);
    void fn_8000A3F8(void);
    void fn_8013FEE0(void);
    fn_8013FEE0();
    if (fn_8000BCA4(lbl_80277BC0 + 0xBE) != 0) {
        fn_8000A3F8();
    }
}

void fn_801695BC(s32 arg0, s32 arg1, s32 arg2) {
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_80294030[];
    void *temp_r3;

    temp_r3 = fn_8000CAA0(lbl_80294030, arg1);
    *(s32 *)((u8 *)temp_r3 + 0x30) = arg0;
    *(s32 *)((u8 *)temp_r3 + 0x34) = arg2;
}

void fn_80169604(void) {
    extern u8 lbl_80277BC0[];
    u32 fn_8000BCA4(void *);
    void fn_8000A3F8(void);
    void fn_8013FEE0(void);
    fn_8013FEE0();
    if (fn_8000BCA4(lbl_80277BC0 + 0xBE) != 0) {
        fn_8000A3F8();
    }
}

void fn_80169640(void) {
    return;
}

void fn_80169644(void *arg0) {
    u32 fn_8000BCA4(void *);
    void fn_8000A408(void);
    void fn_8007D064(s32, void *, s32);
    void fn_8013FEF0(void);
    extern u8 lbl_80277BC0[];

    fn_8013FEF0();
    if (fn_8000BCA4(lbl_80277BC0 + 0xBE) != 0) {
        fn_8000A408();
    }
    fn_8007D064(*(s32 *)((u8 *)arg0 + 0x30), arg0, *(s32 *)((u8 *)arg0 + 0x34));
}

void fn_8016969C(void) {
    void *fn_8000C0C0(void *);
    void fn_800AA208(void);
    void fn_8000C60C(void *);
    extern u8 lbl_80293D8C[];
    void *temp_r31;

    temp_r31 = fn_8000C0C0(lbl_80293D8C);
    if (temp_r31 != NULL) {
        fn_800AA208();
        fn_8000C60C(temp_r31);
    }
}

s32 fn_801696E0(void) {
    extern u16 lbl_80293D8C[];
    s32 v = fn_8000C0C0(lbl_80293D8C);
    return v != 0;
}

void *fn_80169714(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    void *fn_8000CAF0(void *, void *);
    void fn_8000C070(void *, s32);
    void fn_801403F0(void);
    extern u16 lbl_80293D50[];
    extern u16 lbl_80293D8C[];
    void *temp_r3;

    temp_r3 = fn_8000CAA0(lbl_80293D8C, arg0);
    if (temp_r3 != NULL) {
        fn_801403F0();
        *(s32 *)((char *)temp_r3 + 0x40) = 0;
        *(s32 *)((char *)temp_r3 + 0x44) = 0;
        *(s32 *)((char *)temp_r3 + 0x48) = 0;
        *(s32 *)((char *)temp_r3 + 0x4C) = 0;
        *(s32 *)((char *)temp_r3 + 0x50) = 0;
    }
    fn_8000CAF0(lbl_80293D50, temp_r3);
    fn_8000C070(temp_r3, 0x8);
    return temp_r3;
}

void *fn_8016978C(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    void *fn_8000CAF0(void *, void *);
    void fn_8000C070(void *, s32);
    void fn_801403F0(void);
    extern u16 lbl_80293D50[];
    extern u16 lbl_80293D8C[];
    void *temp_r3;

    temp_r3 = fn_8000CAA0(lbl_80293D8C, arg0);
    if (temp_r3 != NULL) {
        fn_801403F0();
        *(s32 *)((char *)temp_r3 + 0x40) = 0;
        *(s32 *)((char *)temp_r3 + 0x44) = 0;
        *(s32 *)((char *)temp_r3 + 0x48) = 0;
        *(s32 *)((char *)temp_r3 + 0x4C) = 0;
        *(s32 *)((char *)temp_r3 + 0x50) = 0;
    }
    fn_8000CAF0(lbl_80293D50, temp_r3);
    fn_8000C070(temp_r3, 0x10);
    return temp_r3;
}

void *fn_80169804(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    void *fn_8000CAF0(void *, void *);
    void fn_801403F0(void);
    extern u16 lbl_80293D8C[];
    extern u16 lbl_80293D50[];
    void *temp_r3;

    temp_r3 = fn_8000CAA0(lbl_80293D8C, arg0);
    if (temp_r3 != NULL) {
        fn_801403F0();
        *(s32 *)((char *)temp_r3 + 0x40) = 0;
        *(s32 *)((char *)temp_r3 + 0x44) = 0;
        *(s32 *)((char *)temp_r3 + 0x48) = 0;
        *(s32 *)((char *)temp_r3 + 0x4C) = 0;
        *(s32 *)((char *)temp_r3 + 0x50) = 0;
    }
    fn_8000CAF0(lbl_80293D50, temp_r3);
    return temp_r3;
}

void fn_80169870(void *arg0) {
    void fn_80140304(void *, s32);
    void fn_80145520(void);
    void fn_80148980(void *, s32);
    extern u8 lbl_8032FF08[];
    extern s32 lbl_80367110;
    extern s32 lbl_80367AE0;
    s32 flags;

    fn_80161F7C();
    fn_8003F670(*(s32 *)((u8 *)arg0 + 0x44));
    fn_8003F670(*(s32 *)((u8 *)arg0 + 0x48));
    if (arg0 != NULL) {
        if (arg0 != NULL) {
            fn_80140304(arg0, 0);
        }
    }
    flags = lbl_80367110;
    lbl_80367AE0 = 0;
    if (!(flags & 0x10)) {
        fn_80145520();
        fn_80148980(lbl_8032FF08, 0x1F4);
    }
}

void fn_801698EC(void *arg0) {
    M2C_UNK fn_8000C5B8();
    s32 fn_80024398(void *, void *, s32);
    void *fn_80169948();
    extern f32 lbl_8036A9C0;
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = fn_80169948();
    M2C_FIELD(temp_r3, f32 *, 0x18) = lbl_8036A9C0;
    M2C_FIELD(temp_r3, s16 *, 0x1E) = 0;
    temp_r31 = fn_80024398(temp_r3, arg0, 0);
    fn_8000C5B8();
    M2C_FIELD(arg0, s32 *, 0x4C) = temp_r31;
}

#pragma global_optimizer off
void *fn_80169948(void) {
    void *fn_800C42D8(u32);
    extern u8 lbl_802845E8[], lbl_802920E0[], lbl_80293D70[], lbl_80291F60[], lbl_802941E4[];
    extern u8 lbl_8029440C[], lbl_8028459C[], lbl_80292090[], lbl_80291F10[], lbl_802943BC[];
    extern u8 lbl_8029436C[], lbl_8029431C[], lbl_802942CC[], lbl_8029427C[];
    extern s8 lbl_80368100, lbl_80368108, lbl_80368114, lbl_8036811C, lbl_80368124, lbl_8036812C;
    extern void *lbl_80368104, *lbl_80368118, *lbl_80368120, *lbl_80368128, *lbl_80368130;
    extern void * volatile lbl_8036810C;
    void *p;

    if (!lbl_80368100) {
        lbl_80368104 = lbl_8029440C;
        lbl_80368100 = 1;
    }
    if (!lbl_80368108) {
        lbl_8036810C = lbl_8028459C;
        lbl_8036810C = lbl_80292090;
        lbl_8036810C = lbl_80291F10;
        lbl_8036810C = lbl_802943BC;
        lbl_80368108 = 1;
    }
    if (!lbl_80368114) {
        lbl_80368118 = lbl_8029436C;
        lbl_80368114 = 1;
    }
    if (!lbl_8036811C) {
        lbl_80368120 = lbl_8029431C;
        lbl_8036811C = 1;
    }
    if (!lbl_80368124) {
        lbl_80368128 = lbl_802942CC;
        lbl_80368124 = 1;
    }
    if (!lbl_8036812C) {
        lbl_80368130 = lbl_8029427C;
        lbl_8036812C = 1;
    }
    p = fn_800C42D8(0x20);
    if (p) {
        M2C_FIELD(p, void **, 4) = lbl_802845E8;
        M2C_FIELD(p, void **, 0) = lbl_80293D70;
        M2C_FIELD(p, void **, 4) = lbl_802920E0;
        M2C_FIELD(p, s16 *, 8) = 0x1A;
        M2C_FIELD(p, s16 *, 0xA) = 0;
        M2C_FIELD(p, s16 *, 0xC) = 0x94;
        M2C_FIELD(p, s16 *, 0xE) = 0x1C0;
        M2C_FIELD(p, s16 *, 0x10) = 0;
        M2C_FIELD(p, s16 *, 0x12) = 0x75;
        M2C_FIELD(p, s16 *, 0x14) = -2;
        M2C_FIELD(p, s16 *, 0x16) = 0;
        M2C_FIELD(p, f32 *, 0x18) = 10.0f;
        M2C_FIELD(p, s16 *, 0x1C) = 0x20;
        M2C_FIELD(p, s16 *, 0x1E) = 4;
        M2C_FIELD(p, void **, 4) = lbl_80291F60;
        M2C_FIELD(p, s16 *, 0x1C) = 0x28;
        M2C_FIELD(p, s16 *, 0x1E) = 0;
        M2C_FIELD(p, void **, 4) = lbl_802941E4;
    }
    return p;
}
#pragma global_optimizer reset
void fn_80169AF0(void) {
    return;
}

void fn_80169AF4(void *arg0) {
    M2C_UNK fn_8000A408(s32);
    M2C_UNK fn_8013FED0(void *);
    M2C_UNK fn_801BE748(void *);
    fn_8000A408(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FED0(arg0);
    fn_801BE748(arg0);
}

void fn_80169B34(void *arg0) {
    M2C_UNK fn_8000A3F8(s32);
    M2C_UNK fn_8013FEC0(void *);
    M2C_UNK fn_8000C188(void *);
    fn_8000A3F8(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FEC0(arg0);
    fn_8000C188(arg0);
}

void fn_80169B74(void *arg0) {
    M2C_UNK fn_8000A408(s32);
    M2C_UNK fn_8013FED0(void *);
    M2C_UNK fn_801BE6A8(void *);
    fn_8000A408(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FED0(arg0);
    fn_801BE6A8(arg0);
}

void fn_80169BB4(void *arg0) {
    M2C_UNK fn_8000A408(s32);
    M2C_UNK fn_8013FED0(void *);
    M2C_UNK fn_8017FB80(void *);
    fn_8000A408(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FED0(arg0);
    fn_8017FB80(arg0);
}

void fn_80169BF4(void *arg0) {
    M2C_UNK fn_8000A3F8(s32);
    M2C_UNK fn_8013FEC0(void *);
    M2C_UNK fn_80023FF4(void *);
    M2C_UNK fn_8000C188(void *);
    s32 temp_r31;
    void *temp_r3;

    fn_8000A3F8(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FEC0(arg0);
    temp_r3 = M2C_FIELD(arg0, void **, 0x50);
    temp_r31 = M2C_FIELD(temp_r3, s8 *, 0x62);
    fn_80023FF4(temp_r3);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), s8 *, 0x62) = temp_r31;
    fn_8000C188(arg0);
}

void fn_80169C54(void *arg0) {
    M2C_UNK fn_801C1464(void *);
    fn_8000A408(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FED0(arg0);
    fn_801C1464(arg0);
}

void fn_80169C94(void *arg0) {
    M2C_UNK fn_8000A3F8(s32);
    M2C_UNK fn_8013FEC0(void *);
    M2C_UNK fn_80023FF4(void *);
    M2C_UNK fn_8000C188(void *);
    s32 temp_r31;
    void *temp_r3;

    fn_8000A3F8(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FEC0(arg0);
    temp_r3 = M2C_FIELD(arg0, void **, 0x50);
    temp_r31 = M2C_FIELD(temp_r3, s8 *, 0x62);
    fn_80023FF4(temp_r3);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), s8 *, 0x62) = temp_r31;
    fn_8000C188(arg0);
}

void fn_80169CF4(void *arg0) {
    void *fn_801090C0(void *);
    void fn_8000A430(void *);
    void fn_8013FED0(void *);
    void fn_801D3B14(void *);
    void fn_8000A408(void *);
    extern u8 lbl_80330708[];
    void *temp;

    fn_8000A408(M2C_FIELD(arg0, void **, 0x4C));
    temp = M2C_FIELD(arg0, void **, 0x40);
    if (temp != NULL) {
        fn_8000A430(fn_801090C0(temp));
    }
    fn_8013FED0(arg0);
    lbl_80330708[0x54] = 1;
    fn_801D3B14(arg0);
}

void fn_80169D58(void *arg0) {
    void *fn_801090C0(void *);
    void fn_8000A420(void *);
    void *temp;

    fn_8000A3F8(M2C_FIELD(arg0, void **, 0x4C));
    temp = M2C_FIELD(arg0, void **, 0x40);
    if (temp != NULL) {
        fn_8000A420(fn_801090C0(temp));
    }
    fn_8013FEC0(arg0);
    fn_8000C188(arg0);
}

void fn_80169DAC(void *arg0) {
    M2C_UNK fn_8016E9DC(void *);
    fn_8000A408(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FED0(arg0);
    fn_8016E9DC(arg0);
}

void fn_80169DEC(void *arg0) {
    M2C_UNK fn_8000A3F8(s32);
    M2C_UNK fn_8013FEC0(void *);
    fn_8000A3F8(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FEC0(arg0);
    fn_8000C188(arg0);
}

void fn_80169E2C(void *arg0) {
    fn_8000A420(M2C_FIELD(arg0, s32 *, 0x50));
}

void fn_80169E50(void *arg0) {
    fn_8000A430(M2C_FIELD(arg0, s32 *, 0x50));
}

void fn_80169E74(void *arg0) {
    M2C_UNK fn_8016E92C(void *);
    fn_8000A408(M2C_FIELD(arg0, s32 *, 0x4C));
    fn_8013FED0(arg0);
    fn_8016E92C(arg0);
}

void fn_80169EB4(void *arg0) {
    void fn_8000A430(void *);
    void *fn_8013BFFC(void *);
    void fn_80024398(void *, void *, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, void *);
    extern u8 lbl_80277BC0[];
    void *tmp;
    u32 result;

    fn_8000A430(*(void **)((u8 *)arg0 + 0x4C));
    tmp = fn_8013BFFC(lbl_80277BC0 + 0xC5);
    *((u8 *)tmp + 0x24) = 1;
    fn_80024398(tmp, arg0, 0);
    result = fn_8013FF94(arg0, -0x1000, 0);
    if (result != 0) {
        fn_801658DC(result, lbl_80277BC0 + 0xDD);
    }
}

void fn_80169F30(void *arg0) {
    M2C_UNK fn_8000C070(void *, s32);
    M2C_UNK fn_8000A420(void *);
    M2C_UNK fn_8013FF94(void *, s32, s32);
    M2C_UNK fn_801658DC(u32, void *);
    M2C_UNK fn_8000C188(void *);
    extern u8 lbl_80277BC0[];
    u32 temp;
    switch ((s32)((u8 *)lbl_802EF4C8)[8]) {
    case 0x81:
        fn_8000C070(arg0, 0x11);
        return;
    case 0x80:
        fn_8000A420((void *)M2C_FIELD(arg0, s32 *, 0x4C));
        temp = fn_8013FF94(arg0, -0x1000, 0);
        if (temp != 0) {
            fn_801658DC(temp, lbl_80277BC0 + 0xF0);
        }
        fn_8000C188(arg0);
        return;
    }
}

void fn_80169FC0(void *arg0) {
    void fn_8000C5B8(void);
    void *fn_80024398(void *, void *, s32);
    void *fn_80169948(void);
    extern f32 lbl_8036A9C0;
    void *temp_r31;
    void *temp_r3;

    temp_r3 = fn_80169948();
    M2C_FIELD(temp_r3, f32 *, 0x18) = lbl_8036A9C0;
    M2C_FIELD(temp_r3, s16 *, 0x1E) = 0;
    temp_r31 = fn_80024398(temp_r3, arg0, 0);
    fn_8000C5B8();
    M2C_FIELD(temp_r31, u8 *, 0x61) = 0;
    M2C_FIELD(arg0, void **, 0x4C) = temp_r31;
    M2C_FIELD(arg0, void **, 0x50) = temp_r31;
}

void fn_8016A028(void) {
char *strcpy(char *, char *);
void fn_8005C8B4(s32);
s32 fn_801620AC(void);
void fn_80162018(void);
extern u8 lbl_80277BC0[];
extern u8 lbl_80330708[];
char sp8[0x48];
fn_80162018();
fn_8005C8B4(fn_801620AC());
switch ((s32)lbl_80330708[0xA6]) {
case 0:
case 3: strcpy(sp8, (char *)lbl_80277BC0 + 0x103); break;
case 1: strcpy(sp8, (char *)lbl_80277BC0 + 0x117); break;
case 2: strcpy(sp8, (char *)lbl_80277BC0 + 0x12B); break;
}
fn_8005C8B4((s32)sp8);
}

void fn_8016A0CC(void *arg0) {
    char *strcpy(char *, char *);
    s32 fn_80161FB8(void);
    s32 fn_801620AC(void);
    u8 fn_8005BA10(void *);
    void fn_80162054(void);
    void *fn_8003FCCC(void *);
    void fn_8000C188(void *);
    extern u8 lbl_80277BC0[];
    extern u8 lbl_80330708[];
    char sp8[0x40];

    switch ((s32)lbl_80330708[0xA6]) {
    case 3:
    case 0:
        strcpy(sp8, (char *)lbl_80277BC0 + 0x103);
        break;
    case 1:
        strcpy(sp8, (char *)lbl_80277BC0 + 0x117);
        break;
    case 2:
        strcpy(sp8, (char *)lbl_80277BC0 + 0x12B);
        break;
    }
    if (fn_80161FB8() == 0 || fn_8005BA10((void *)fn_801620AC()) == 0 || fn_8005BA10(sp8) == 0) {
        return;
    }
    fn_80162054();
    *(void **)((u8 *)arg0 + 0x44) = fn_8003FCCC((void *)fn_801620AC());
    *(void **)((u8 *)arg0 + 0x48) = fn_8003FCCC(sp8);
    fn_8000C188(arg0);
}

void fn_8016A1BC(void *arg0) {
    extern f32 lbl_8036A9C8;
    extern char lbl_80277BC0[];
    extern s32 lbl_80367110;
    extern s32 lbl_80367AE0;
    extern u8 lbl_80330708[];
    extern u16 lbl_8028FDB0[];
    extern u16 lbl_80292230[];
    extern u16 lbl_80293C84[];
    extern u16 lbl_80293C58[];
    extern f32 lbl_8036A9CC;
    void *fn_8014D8FC(void *, void *);
    void fn_80109020(u32);
    void fn_80109180(void *, void *);
    void fn_80109A54(s32, f32);
    void *fn_800C42D8(s32);
    void fn_800C96F8(void *, void *, s32);
    void fn_801400F4(void *, void *, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(void *);
    void fn_8000BD98(void *);
    void fn_801455B8(s32);
    void fn_8014832C(s32, void *, s32, s32);
    s32 strlen(void *);
    void *p = arg0;
    void *temp_r31 = (void *)M2C_FIELD(fn_8014D8FC(&lbl_80330708, &lbl_80330708), s32 *, 0x44);
    void *temp_r3;
    s32 temp_r5;

    if (M2C_FIELD(p, s32 *, 0x40) != 0) {
        fn_80109020(M2C_FIELD(p, s32 *, 0x40));
    }
    if (temp_r31 != 0) {
        M2C_FIELD(p, s32 *, 0x40) = (s32)(u32)temp_r31;
        fn_80109180(temp_r31, p);
        fn_80109A54(2, lbl_8036A9C8);
    }
    temp_r3 = fn_800C42D8(0x5C);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, u32 *, 0x00) = (u32)lbl_8028FDB0;
        M2C_FIELD(temp_r3, s32 *, 0x04) = 0;
        M2C_FIELD(temp_r3, u32 *, 0x00) = (u32)lbl_80292230;
        M2C_FIELD(temp_r3, s16 *, 0x08) = -1;
        M2C_FIELD(temp_r3, s16 *, 0x0A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x0C) = 0x190;
        M2C_FIELD(temp_r3, s16 *, 0x0E) = 0x260;
        M2C_FIELD(temp_r3, s16 *, 0x10) = 0x1C0;
        M2C_FIELD(temp_r3, s16 *, 0x12) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x14) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x16) = 0x260;
        M2C_FIELD(temp_r3, s16 *, 0x18) = 0x30;
        M2C_FIELD(temp_r3, s16 *, 0x1A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_r3, u8 *, 0x1E) = 0xFF;
        M2C_FIELD(temp_r3, u8 *, 0x1F) = 0xFF;
        M2C_FIELD(temp_r3, u8 *, 0x20) = 0xFF;
        M2C_FIELD(temp_r3, u8 *, 0x21) = 0xFF;
        M2C_FIELD(temp_r3, s16 *, 0x22) = 0x64;
        M2C_FIELD(temp_r3, s16 *, 0x24) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x28) = lbl_8036A9CC;
        M2C_FIELD(temp_r3, f32 *, 0x2C) = lbl_8036A9CC;
        M2C_FIELD(temp_r3, f32 *, 0x30) = lbl_8036A9CC;
        M2C_FIELD(temp_r3, s32 *, 0x34) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x38) = 0;
        M2C_FIELD(temp_r3, u32 *, 0x00) = (u32)lbl_80293C84;
        M2C_FIELD(temp_r3, s32 *, 0x3C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x40) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x40) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x44) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x48) = 0;
        M2C_FIELD(temp_r3, u8 *, 0x4C) = 1;
        M2C_FIELD(temp_r3, s16 *, 0x4E) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x50) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x52) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x54) = 0;
        M2C_FIELD(temp_r3, u32 *, 0x00) = (u32)lbl_80293C58;
        M2C_FIELD(temp_r3, u8 *, 0x58) = 1;
        M2C_FIELD(temp_r3, s16 *, 0x4E) = 0x30;
        M2C_FIELD(temp_r3, s16 *, 0x52) = 0x30;
    }
    M2C_FIELD(temp_r3, s16 *, 0x08) = -0x1000;
    M2C_FIELD(temp_r3, s32 *, 0x48) = 1;
    fn_800C96F8((char *)temp_r3 + 0x3C, lbl_80277BC0 + 0x13F, strlen(lbl_80277BC0 + 0x13F));
    temp_r5 = M2C_FIELD(temp_r3, s32 *, 0x34) | 0x10;
    M2C_FIELD(temp_r3, s32 *, 0x34) = temp_r5;
    M2C_FIELD(temp_r3, u8 *, 0x58) = 1;
    fn_801400F4(p, temp_r3, temp_r5);
    if (fn_8013FF94(p, -0x1000, 0) != 0U) {
        fn_801658DC(lbl_80277BC0 + 0xF0);
    }
    lbl_80367110 &= 0xFFFFFFFE;
    fn_8000BD98(lbl_80277BC0 + 0x50);
    lbl_80367AE0 = 0;
    if (!(lbl_80367110 & 0x10)) {
        fn_801455B8(0);
        fn_8014832C(0, lbl_80277BC0 + 0x140, 0x64, 1);
    }
}

void fn_8016A400(void *arg0) {
void *fn_80169948();
s32 fn_80024398(void *, void *, s32);
M2C_UNK fn_8000C5B8();
void *fn_800C42D8(s32);
extern u8 lbl_802845E8[],lbl_80293D64[],lbl_80294144[],lbl_80294194[];
extern u16 lbl_802920E0[76],lbl_802940AC[76];
extern s8 lbl_803680F0,lbl_803680F8;
extern void *lbl_803680F4,*lbl_803680FC;
extern f32 lbl_8036A9C0;
extern const f32 lbl_8036A9D0,lbl_8036A9D4;
void *config,*parent,*child;
config=fn_80169948();
M2C_FIELD(config,f32 *,0x18)=lbl_8036A9C0;
M2C_FIELD(config,s16 *,0x1E)=0;
parent=(void *)fn_80024398(config,arg0,0);
fn_8000C5B8(parent);
M2C_FIELD(parent,u8 *,0x62)=1;
M2C_FIELD(parent,u8 *,0x61)=0;
M2C_FIELD(arg0,void **,0x4C)=parent;
if(lbl_803680F0==0){lbl_803680F4=lbl_80294194;lbl_803680F0=1;}
if(lbl_803680F8==0){lbl_803680FC=lbl_80294144;lbl_803680F8=1;}
config=fn_800C42D8(0x20);
if(config!=NULL){
M2C_FIELD(config,void **,4)=lbl_802845E8;
M2C_FIELD(config,void **,0)=lbl_80293D64;
M2C_FIELD(config,void **,4)=lbl_802920E0;
M2C_FIELD(config,s16 *,8)=0;
M2C_FIELD(config,s16 *,10)=0;
M2C_FIELD(config,s16 *,12)=128;
M2C_FIELD(config,s16 *,14)=0;
M2C_FIELD(config,s16 *,16)=2;
M2C_FIELD(config,s16 *,18)=12;
M2C_FIELD(config,s16 *,20)=16;
M2C_FIELD(config,s16 *,22)=0;
M2C_FIELD(config,f32 *,0x18)=lbl_8036A9D0;
M2C_FIELD(config,s16 *,0x1C)=0x20;
M2C_FIELD(config,s16 *,0x1E)=4;
M2C_FIELD(config,void **,4)=lbl_802940AC;
}
M2C_FIELD(config,s16 *,8)=0x9E;
M2C_FIELD(config,s16 *,10)=0x8C;
M2C_FIELD(config,s16 *,12)=0x8A;
M2C_FIELD(config,s16 *,20)=0;
M2C_FIELD(config,f32 *,24)=lbl_8036A9D4;
M2C_FIELD(config,s16 *,30)=4;
child=(void *)fn_80024398(config,parent,0);
M2C_FIELD(child,u8 *,0x61)=0;
M2C_FIELD(arg0,void **,0x50)=child;
}

void fn_8016A57C(void *arg0) {
    s32 fn_801090C0(void *);
    void *p;

    p = M2C_FIELD(arg0, void **, 0x40);
    if (p != NULL) {
        fn_8000A420(fn_801090C0(p));
    }
}

void fn_8016A5AC(void *arg0) {
    s32 fn_801090C0(void *);
    void *p;

    p = M2C_FIELD(arg0, void **, 0x40);
    if (p != NULL) {
        fn_8000A430(fn_801090C0(p));
    }
}

void fn_8016A5DC(void *arg0, void *arg1, f32 arg2) {
    M2C_UNK fn_80109020(void *);
    s32 fn_80109180(void *, void *);
    M2C_UNK fn_80109A54(s32, s32, f32);
    void *p;

    p = M2C_FIELD(arg0, void **, 0x40);
    if (p != NULL) {
        fn_80109020(p);
    }
    if (arg1 != NULL) {
        M2C_FIELD(arg0, void **, 0x40) = arg1;
        fn_80109A54(fn_80109180(arg1, arg0), 2, arg2);
    }
}

s32 fn_8016A650(s32 arg0, s16 arg1) {
    M2C_UNK fn_80140304(s32, s32);
    if (arg0 != 0) {
        fn_80140304(arg0, 0);
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void *fn_8016A6A4(void *arg0) {
    M2C_UNK fn_801403F0(void *);
    fn_801403F0(arg0);
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    return arg0;
}

void *fn_8016A6DC(void *arg0, s16 arg1) {
    extern u16 lbl_802940AC[76];
    extern u16 lbl_802920E0[76];
    
    if (arg0 != NULL) {
        *(u16**)((char*)arg0 + 4) = lbl_802940AC;
        if (arg0 != NULL) {
            *(u16**)((char*)arg0 + 4) = lbl_802920E0;
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void fn_8016A738(void) {
    void fn_8013E300(void);
    void *fn_8000C0C0(u8 *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, u8 *);

    extern u8 lbl_80293D8C[];
    extern u8 lbl_80277BC0[];

    fn_8013E300();
    {
        u32 r = fn_8013FF94(fn_8000C0C0(lbl_80293D8C), -0x1000, 0);
        if (r != 0) {
            fn_801658DC(r, lbl_80277BC0 + 0x14C);
        }
    }
}

void fn_8016A788(s32 arg0, s32 arg1) {
    void *fn_8000C0C0(void *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, void *);
    void fn_8013E2C8(s32, s32);
    extern u8 lbl_80293D8C[];
    extern u8 lbl_80277BC0[];
    u32 ret;

    ret = fn_8013FF94(fn_8000C0C0(lbl_80293D8C), -0x1000, 0);
    if (ret != 0) {
        fn_801658DC(ret, (u8 *)lbl_80277BC0 + 0xf0);
    }
    fn_8013E2C8(arg0, arg1);
}

void fn_8016A7F8(void) {
    extern u16 lbl_80277BC0[];
    fn_8000E0E4((u8 *)lbl_80277BC0 + 0x16b);
}

void *fn_8016A824(void) {
    extern u16 lbl_80277BC0[];
    return (u8 *)lbl_80277BC0 + 0x178;
}

s32 fn_8016A834(s32 unused, s32 arg1) {
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    extern u8 lbl_80293D8C[];
    extern u32 lbl_802EF4C8[];
    void *temp;

    ((u8 *)lbl_802EF4C8)[8] = 0x81;
    temp = fn_8000C0C0(lbl_80293D8C);
    *(s32 *)((u8 *)temp + 0x50) = arg1;
    fn_8000C070(temp, 5);
    return 4;
}

void fn_8016A888(void) {
    extern u16 lbl_80277BC0[];
    fn_8000E0E4((u8 *)lbl_80277BC0 + 0x196);
}

void *fn_8016A8B4(void) {
    extern u16 lbl_80277BC0[];
    return (u8 *)lbl_80277BC0 + 0x1a5;
}

s32 fn_8016A8C4(s32 unused, s32 arg1) {
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    extern u8 lbl_80293D8C[];
    extern u32 lbl_802EF4C8[];
    void *temp;

    ((u8 *)lbl_802EF4C8)[8] = 0x80;
    temp = fn_8000C0C0(lbl_80293D8C);
    *(s32 *)((u8 *)temp + 0x50) = arg1;
    fn_8000C070(temp, 5);
    return 4;
}

void *fn_8016A918(void *arg0, s16 arg1) {
    void fn_800C428C(void *);
    extern void *lbl_802941E4[];
    extern void *lbl_80291F60[];
    extern void *lbl_802920E0[];

    if (arg0 != NULL) {
        *(void **)((u8 *)arg0 + 4) = lbl_802941E4;
        if (arg0 != NULL) {
            *(void **)((u8 *)arg0 + 4) = lbl_80291F60;
            if (arg0 != NULL) {
                *(void **)((u8 *)arg0 + 4) = lbl_802920E0;
            }
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

s32 fn_8016A984(void) {
    u8 fn_80166D8C(void *);
    s32 fn_8000C0C0(void *);
    void fn_8000C070(s32, s32);
    extern u8 lbl_80330D68[];
    extern u8 lbl_80293D8C[];
    if (fn_80166D8C(lbl_80330D68) != 0) {
        return 0x40;
    }
    fn_8000C070(fn_8000C0C0(lbl_80293D8C), 0xC);
    return 8;
}

#pragma cplusplus on
extern "C" void fn_8016A9D4(void *unused, u8 *obj) {
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_80330D68[];
    void *fn_8000B908(u8);
    u8 fn_80166D8C(void *);

    class Handler {
    public:
        virtual void v0(void *, void *) = 0;
        virtual void v1(void *, void *) = 0;
        virtual void v2(void *, void *) = 0;
        virtual void v3(void *, void *) = 0;
        virtual void v4(void *, void *) = 0;
        virtual void v5(void *, void *) = 0;
        virtual void v6(void *, void *) = 0;
        virtual void v7(void *, void *) = 0;
        virtual void v8(void *, void *) = 0;
        virtual void v9(void *, void *) = 0;
        virtual void v10(void *, void *) = 0;
        virtual void v11(void *, void *) = 0;
        virtual void v12(void *, void *) = 0;
        virtual void v13(void *, void *) = 0;
        virtual void v14(void *, void *) = 0;
        virtual void v15(void *, void *) = 0;
    };
    class Base {
    public:
        int word;
    };
    class Handler2 : public Base {
    public:
        virtual void v0(void *, void *) = 0;
        virtual void v1(void *, void *) = 0;
        virtual void v2(void *, void *) = 0;
        virtual void v3(void *, void *) = 0;
        virtual void v4(void *, void *) = 0;
        virtual void v5(void *, void *) = 0;
        virtual void v6(void *, void *) = 0;
        virtual void v7(void *, void *) = 0;
        virtual void v8(void *, void *) = 0;
        virtual void v9(void *, void *) = 0;
    };

    u8 *ent;
    u32 pressed;
    u32 held;
    u32 previous;
    u8 flag;
    void *handler;

    ent = (u8 *)fn_8000B908(obj[0x40 + (s8)obj[0x62]]);
    flag = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) {
        flag = 1;
    }
    if (flag) {
        handler = *(void **)(ent + 0x34);
        ((Handler *)handler)->v13(obj, ent);
        return;
    }
    held = *(u32 *)((u8 *)lbl_80367240 + 4);
    previous = *(u32 *)((u8 *)lbl_80367240 + 8);
    pressed = held & (previous ^ held);
    if ((pressed & 0x100) && !fn_80166D8C(lbl_80330D68)) {
        handler = *(void **)(ent + 0x34);
        ((Handler *)handler)->v9(obj, ent);
        return;
    }
    if (pressed & 0x200) {
        handler = *(void **)(obj + 0x3C);
        ((Handler2 *)handler)->v6(obj, ent);
        return;
    }
    if (pressed & 0x400) {
        handler = *(void **)(ent + 0x34);
        ((Handler *)handler)->v10(obj, ent);
        return;
    }
    if (pressed & 0x800) {
        handler = *(void **)(obj + 0x3C);
        ((Handler2 *)handler)->v7(obj, ent);
        return;
    }
    if (pressed & 0x10) {
        handler = *(void **)(ent + 0x34);
        ((Handler *)handler)->v11(obj, ent);
        return;
    }
    if ((pressed & 0x1000) && !fn_80166D8C(lbl_80330D68)) {
        handler = *(void **)(obj + 0x3C);
        ((Handler2 *)handler)->v6(obj, ent);
        return;
    }
    handler = *(void **)(ent + 0x34);
    ((Handler *)handler)->v13(obj, ent);
}
#pragma cplusplus reset

void fn_8016ABB0(void) {
    extern u16 lbl_80277BC0[];
    fn_8000E0E4((u8 *)lbl_80277BC0 + 0x1ad);
}

void *fn_8016ABDC(void) {
    extern u16 lbl_80277BC0[];
    return (u8 *)lbl_80277BC0 + 0x1b7;
}

s32 fn_8016ABEC(s32 unused, s32 arg1) {
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    extern u8 lbl_80293D8C[];
    void *temp;

    temp = fn_8000C0C0(lbl_80293D8C);
    *(s32 *)((u8 *)temp + 0x50) = arg1;
    fn_8000C070(temp, 0xC);
    return 4;
}

void fn_8016AC30(void) {
    extern u16 lbl_80277BC0[];
    fn_8000E0E4((u8 *)lbl_80277BC0 + 0x1bf);
}

void *fn_8016AC5C(void) {
    extern u16 lbl_80277BC0[80];
    return &lbl_80277BC0[0x1C8 / sizeof(u16)];
}

u8 fn_8016AC6C(void) { u8 fn_801E3620(void*); extern u8 lbl_80331FB8[]; s32 result; u8 ready=fn_801E3620(lbl_80331FB8); result=2; if(ready!=0) result=0; return (u8)result; }

s32 fn_8016ACA8(void *arg0, void *panel, void *entry) {
void fn_8000C070(void *,s32);
void *fn_8000C0C0(void *);
void fn_80176888(void *,void *,f32,f32);
extern u8 lbl_80277BC0[];
extern u8 lbl_80293D8C[];
#pragma cplusplus on
struct Obj {u8 pad[4]; virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual void v16()=0;
virtual void v17()=0;
virtual void v18()=0;
virtual void v19()=0;
virtual void v20()=0;
virtual s16 v21()=0;
virtual s16 v22()=0; };
f32 y,x;
s16 base;
void *proc;
if(*(u8*)((u8*)entry+0x39)==2) {
base=(*(Obj**)((u8*)panel+0x3C))->v21();
x=(f32)(base+*(s16*)((u8*)entry+0x30));
base=(*(Obj**)((u8*)panel+0x3C))->v22();
y=(f32)(base+*(s16*)((u8*)entry+0x32));
fn_80176888(lbl_80277BC0+0x1D1,panel,x,y);
return 0;
}
proc=fn_8000C0C0(lbl_80293D8C);
*(void**)((u8*)proc+0x50)=panel;
fn_8000C070(proc,0xB);
return 4;
#pragma cplusplus reset
}

void fn_8016ADAC(void) {
    extern u16 lbl_80277BC0[];
    fn_8000E0E4((u8 *)lbl_80277BC0 + 0x1E2);
}

void *fn_8016ADD8(void) {
    extern u16 lbl_80277BC0[];
    return (u8 *)lbl_80277BC0 + 0x1ed;
}

s32 fn_8016ADE8(s32 arg0, s32 arg1, void *arg2) {
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    extern u8 lbl_80293D8C[];
    void *temp;

    if (*(u8 *)((u8 *)arg2 + 0x39) == 2) {
        return 0;
    }
    temp = fn_8000C0C0(lbl_80293D8C);
    *(s32 *)((u8 *)temp + 0x50) = arg1;
    fn_8000C070(temp, 0xD);
    return 4;
}

void fn_8016AE40(void) {
    extern u8 lbl_80277BC0[];
    extern u8 *fn_8000E0E4(void *);

    fn_8000E0E4(lbl_80277BC0 + 0x1F6);
}

void *fn_8016AE6C(void) {
    extern u16 lbl_80277BC0[];
    return &lbl_80277BC0[0x101];
}

s32 fn_8016AE7C(s32 unused, s32 parent, void *item) {
    /* Menu item action: if enabled, install item vtables once, alloc a config, and open a submenu. */
    M2C_UNK fn_80024398(void *, s32, s32);
    void *fn_800C42D8(u32);
    extern u8 lbl_802845E8[];
    extern u8 lbl_802920E0[];
    extern u8 lbl_80293D64[];
    extern u8 lbl_802940AC[];
    extern u8 lbl_80294144[];
    extern u8 lbl_80294194[];
    extern s8 lbl_803680F0;
    extern void *lbl_803680F4;
    extern s8 lbl_803680F8;
    extern void *lbl_803680FC;
    void *config;

    if (M2C_FIELD(item, u8 *, 0x39) == 2) {
        return 0;
    }
    if (lbl_803680F0 == 0) {
        lbl_803680F4 = lbl_80294194;
        lbl_803680F0 = 1;
    }
    if (lbl_803680F8 == 0) {
        lbl_803680FC = lbl_80294144;
        lbl_803680F8 = 1;
    }
    config = fn_800C42D8(0x20);
    if (config != NULL) {
        M2C_FIELD(config, void **, 4) = lbl_802845E8;
        M2C_FIELD(config, void **, 0) = lbl_80293D64;
        M2C_FIELD(config, void **, 4) = lbl_802920E0;
        M2C_FIELD(config, s16 *, 8) = 0;
        M2C_FIELD(config, s16 *, 0xA) = 0;
        M2C_FIELD(config, s16 *, 0xC) = 0x80;
        M2C_FIELD(config, s16 *, 0xE) = 0;
        M2C_FIELD(config, s16 *, 0x10) = 2;
        M2C_FIELD(config, s16 *, 0x12) = 0xC;
        M2C_FIELD(config, s16 *, 0x14) = 0x10;
        M2C_FIELD(config, s16 *, 0x16) = 0;
        M2C_FIELD(config, f32 *, 0x18) = 0.0f;
        M2C_FIELD(config, s16 *, 0x1C) = 0x20;
        M2C_FIELD(config, s16 *, 0x1E) = 4;
        M2C_FIELD(config, void **, 4) = lbl_802940AC;
    }
    M2C_FIELD(config, s16 *, 8) = 0x9E;
    M2C_FIELD(config, s16 *, 0xA) = 0xB5;
    M2C_FIELD(config, s16 *, 0xC) = 0x8A;
    M2C_FIELD(config, s16 *, 0x14) = 0;
    M2C_FIELD(config, f32 *, 0x18) = 880.0f;
    M2C_FIELD(config, s16 *, 0x1E) = 4;
    fn_80024398(config, parent, 0);
    return 4;
}

void fn_8016AFC4(void) {
    extern u16 lbl_80277BC0[];
    fn_8000E0E4((u8 *)lbl_80277BC0 + 0x20b);
}

void *fn_8016AFF0(void) {
    extern u16 lbl_80277BC0[];
    return (u8 *)lbl_80277BC0 + 0x21c;
}

u8 fn_8016B000(void *arg0) {
    extern u8 lbl_80330708[];
    u8 temp_r3;
    s32 ret;

    if (lbl_80330708[0x55] != 0) {
        return 3U;
    }
    temp_r3 = fn_801C13F0();
    *((u8 *)arg0 + 4) = temp_r3;
    ret = 2;
    if (temp_r3 != 0) {
        ret = 0;
    }
    return ret;
}

#pragma cplusplus on
/* Draw a centered menu-slot label and its selection frame. */
extern "C" void fn_8016B060(void *self, void *unused, void *slot) {
    void fn_80007124(s32);
    void fn_80007220(s32, f32);
    void fn_80007668(s32 *);
    void fn_80007858(f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800102BC(s32, f32);
    s32 fn_80010B78(s32, s32, f32);
    void fn_801533F8(s32, s32, u8, s32);
    s32 *fn_8018D900(s32);
    extern f32 lbl_8036A9CC;
    extern f32 lbl_8036A9D8;
    extern f32 lbl_8036A9DC;
    extern f32 lbl_8036A9E0;
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual s32 getLabel(void *) = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void draw() = 0;
    };
    s32 padX;
    s32 padY;
    void *item;
    s32 colorSel;
    s32 colorDim;
    f32 x;
    f32 y;
    void *labelObj;
    s32 label;
    void *labelObj2;
    s32 label2;

    item = slot;
    ((Obj *)self)->draw();
    fn_8000A258();
    fn_80009C0C(lbl_8036A9D8);
    fn_8000A248();
    labelObj = M2C_FIELD(item, void **, 0x34);
    label = ((Obj *)labelObj)->getLabel(item);
    padX = (0x9A - fn_80010B78(label, -1, lbl_8036A9CC)) >> 1;
    padY = (0x24 - fn_800102BC(-1, lbl_8036A9CC)) >> 1;
    x = (f32)M2C_FIELD(item, s16 *, 0x30);
    y = (f32)M2C_FIELD(item, s16 *, 0x32);
    fn_80007898(6);
    fn_80007858(x + (f32)padX, y + (f32)padY);
    if ((u8)M2C_FIELD(item, u8 *, 0x39) == 2) {
        colorSel = *fn_8018D900(0);
        fn_80007668(&colorSel);
    } else if ((u8)M2C_FIELD(self, u8 *, 0x4) != 0) {
        colorDim = *fn_8018D900(0x13);
        fn_80007668(&colorDim);
        fn_80007220(1, lbl_8036A9DC);
    } else {
        fn_80007220(1, lbl_8036A9DC);
    }
    labelObj2 = M2C_FIELD(item, void **, 0x34);
    label2 = ((Obj *)labelObj2)->getLabel(item);
    fn_80007124(label2);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036A9E0);
    fn_8000A248();
    fn_801533F8((s32)x, (s32)y, M2C_FIELD(item, u8 *, 0x38), 0x10);
}
#pragma cplusplus reset
s32 fn_8016B25C(void *arg0, void *arg1, void *arg2) {
    void fn_8000C070(void *, u8);
    void *fn_8000C0C0(void *);
    void fn_80176888(f32, f32, s32, s32);
    extern u8 lbl_80277BC0[];
    extern u8 lbl_80293D8C[];
    extern f64 lbl_8036A9B8;

    if (*(u8 *)((u8 *)arg2 + 0x39) == 2) {
        fn_80176888((f32)(*(s16 *)((u8 *)arg1 + 0x30) + *(s16 *)((u8 *)arg2 + 0x30)),
                    (f32)(*(s16 *)((u8 *)arg1 + 0x32) + *(s16 *)((u8 *)arg2 + 0x32)),
                    (s32)(lbl_80277BC0 + 0x225), (s32)arg1);
        return 0;
    }
    {
        void *temp = fn_8000C0C0(lbl_80293D8C);
        *(void **)((u8 *)temp + 0x50) = arg1;
        fn_8000C070(temp, 0xA);
    }
    return 4;
}

void fn_8016B30C(void) {
    extern u16 lbl_80277BC0[];
    fn_8000E0E4(&lbl_80277BC0[0x230 / sizeof(u16)]);
}

void *fn_8016B338(void) {
    extern u16 lbl_80277BC0[];
    return (u8 *)lbl_80277BC0 + 0x23a;
}

#pragma cplusplus on
extern "C" void fn_8016B348(void *self, void *unused, void *slot) {
    void fn_80007124(s32);
    void fn_80007220(s32, f32);
    void fn_80007668(s32 *);
    void fn_80007858(f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800102BC(s32, f32);
    s32 fn_80010B78(s32, s32, f32);
    void fn_801533F8(s32, s32, u8, s32);
    u32 fn_8017F9D4(void);
    s32 *fn_8018D900(s32);
    extern f32 lbl_8036A9CC;
    extern f32 lbl_8036A9D8;
    extern f32 lbl_8036A9DC;
    extern f32 lbl_8036A9E0;
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual s32 getLabel(void *) = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void draw() = 0;
    };
    // Draw a menu slot's centered label and frame; dim text when fn_8017F9D4.
    s32 padX;
    s32 padY;
    void *item;
    s32 colorSel;
    s32 colorDim;
    f32 x;
    f32 y;
    void *labelObj;
    s32 label;
    void *labelObj2;
    s32 label2;

    item = slot;
    ((Obj *)self)->draw();
    fn_8000A258();
    fn_80009C0C(lbl_8036A9D8);
    fn_8000A248();
    labelObj = M2C_FIELD(item, void **, 0x34);
    label = ((Obj *)labelObj)->getLabel(item);
    padX = (0x9A - fn_80010B78(label, -1, lbl_8036A9CC)) >> 1;
    padY = (0x24 - fn_800102BC(-1, lbl_8036A9CC)) >> 1;
    x = (f32)M2C_FIELD(item, s16 *, 0x30);
    y = (f32)M2C_FIELD(item, s16 *, 0x32);
    fn_80007898(6);
    fn_80007858(x + (f32)padX, y + (f32)padY);
    if ((u8)M2C_FIELD(item, u8 *, 0x39) == 2) {
        colorSel = *fn_8018D900(0);
        fn_80007668(&colorSel);
    } else if ((u8)fn_8017F9D4() != 0) {
        colorDim = *fn_8018D900(0x13);
        fn_80007668(&colorDim);
        fn_80007220(1, lbl_8036A9DC);
    } else {
        fn_80007220(1, lbl_8036A9DC);
    }
    labelObj2 = M2C_FIELD(item, void **, 0x34);
    label2 = ((Obj *)labelObj2)->getLabel(item);
    fn_80007124(label2);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036A9E0);
    fn_8000A248();
    fn_801533F8((s32)x, (s32)y, M2C_FIELD(item, u8 *, 0x38), 0x10);
}

#pragma cplusplus reset
s32 fn_8016B538(void *arg0, void *arg1, void *arg2) {
    void fn_8000C070(void *, u8);
    void *fn_8000C0C0(void *);
    void fn_80176888(f32, f32, s32, s32);
    extern u8 lbl_80277BC0[];
    extern u8 lbl_80293D8C[];
    extern f64 lbl_8036A9B8;

    if (*(u8 *)((u8 *)arg2 + 0x39) == 2) {
        fn_80176888((f32)(*(s16 *)((u8 *)arg1 + 0x30) + *(s16 *)((u8 *)arg2 + 0x30)),
                    (f32)(*(s16 *)((u8 *)arg1 + 0x32) + *(s16 *)((u8 *)arg2 + 0x32)),
                    (s32)(lbl_80277BC0 + 0x242), (s32)arg1);
        return 0;
    }
    {
        void *temp = fn_8000C0C0(lbl_80293D8C);
        *(void **)((u8 *)temp + 0x50) = arg1;
        fn_8000C070(temp, 9);
    }
    return 4;
}

#pragma cplusplus reset
void fn_8016B5E8(void) {
    M2C_UNK fn_8004327C();
    fn_80040844();
    fn_8004327C();
}

void fn_8016B60C(void) {
    void *fn_8000BCA4(void *);
    extern u16 lbl_80277EA0[40];
    void *temp_r3;

    temp_r3 = fn_8000BCA4((u8 *)lbl_80277EA0 + 0x59);
    if (temp_r3 != NULL) {
        *(u32 *)((u8 *)temp_r3 + 0x30) = *(u32 *)((u8 *)temp_r3 + 0x30) | 4;
    }
}

void fn_8016B64C(void) {
    void *fn_8000BCA4(void *);
    extern u16 lbl_80277EA0[40];
    void *temp_r3;

    temp_r3 = fn_8000BCA4((u8 *)lbl_80277EA0 + 0x59);
    if (temp_r3 != NULL) {
        *(u32 *)((u8 *)temp_r3 + 0x30) = *(u32 *)((u8 *)temp_r3 + 0x30) | 1;
    }
}

void fn_8016B68C(void) {
    void *fn_8000BCA4(void *);
    extern u16 lbl_80277EA0[40]; // 80 bytes / 2 bytes per u16 = 40

    void *temp_r3;

    temp_r3 = fn_8000BCA4((u8 *)lbl_80277EA0 + 0x59); // Direct offset calculation
    if (temp_r3 != NULL) {
        *(u8 *)((u8 *)temp_r3 + 0x35) = 0xA;
        *(u32 *)((u8 *)temp_r3 + 0x30) &= 0xFFFFFFEF;
    }
}

extern u8 lbl_80294514[16];
void fn_8016B6D4(s32 arg0) {
    void *fn_8000CAF0(void *, s32);
    extern u8 lbl_80294514[16];
    fn_8000CAF0(lbl_80294514, arg0);
}

void fn_8016B700(void) {
    void fn_8000CAA0(u8 *, s32);
    s32 fn_800C0658(void);
    extern u8 lbl_80294550[];
    fn_8000CAA0(lbl_80294550, fn_800C0658());
}

extern u8 lbl_80294460[16];
void fn_8016B730(s32 arg0) {
    void fn_8000CAA0(u8 *, s32);
    extern u8 lbl_80294460[16];

    fn_8000CAA0(lbl_80294460, arg0);
}

void fn_8016B75C(void) {
    s32 fn_800C0658(void);
    s32 fn_80040844(void);
    void fn_80043A00(s32, s32, s32, s32);
    s32 temp_r31;

    temp_r31 = fn_800C0658();
    fn_80043A00(fn_80040844(), 0x168, 0x10E, temp_r31);
}

extern void fn_8005376C(void);
extern void fn_8006EDA0(void *);
extern void fn_800C4588(void);
void fn_8016B79C(void *arg0) {
    void fn_800C4588(void *);
    void fn_8006EDA0(void *);
    void fn_8005376C(void);
    struct {
        u8 pad[0x38];
        void *unk38;
        void *unk3C;
    } *r30;
    void *temp_r31;
    void *var_r3;

    r30 = arg0;
    var_r3 = r30->unk3C;
    while (var_r3 != NULL) {
        temp_r31 = ((struct { u8 pad[0x38]; void *unk38; } *)var_r3)->unk38;
        fn_800C4588(var_r3);
        var_r3 = temp_r31;
    }
    if (r30->unk38 != NULL) {
        fn_8006EDA0(&r30->unk38);
    }
    fn_8005376C();
}

#pragma global_optimizer off
#pragma opt_strength_reduction off
void fn_8016B800(void *arg0) {
    void fn_8000C188(void *);
    void fn_8000C60C(void *);
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    extern u32 lbl_80367110;
    extern f32 lbl_8036AA34;
    extern f32 lbl_8036AA38;
    extern f32 lbl_8036AA3C;

    void *self;
    u8 delta;
    u8 cur;
    u8 neg;
    s16 t;
    f32 f;
    f32 ft;

    self = arg0;
    delta = *(u8 *)((u8 *)arg0 + 0x5B);
    if ((s8)delta > 0) {
        cur = *(u8 *)((u8 *)self + 0x5A);
        if ((s32)(cur + (s8)delta) >= 0xFF) {
            *(u8 *)((u8 *)self + 0x5A) = 0xFF;
            neg = *(u8 *)((u8 *)self + 0x5B);
            *(u8 *)((u8 *)self + 0x5B) = neg * -1;
        } else {
            *(u8 *)((u8 *)self + 0x5A) = cur + delta;
        }
    } else if ((s8)delta < 0) {
        cur = *(u8 *)((u8 *)self + 0x5A);
        if ((s32)(cur + (s8)delta) <= 0) {
            *(u8 *)((u8 *)self + 0x5A) = 0;
            neg = *(u8 *)((u8 *)self + 0x5B);
            *(u8 *)((u8 *)self + 0x5B) = neg * -1;
        } else {
            *(u8 *)((u8 *)self + 0x5A) = cur + delta;
        }
    }

    switch (*(s8 *)((u8 *)self + 0x35)) {
    case 0:
        if (lbl_80367110 & 1) {
            *(u8 *)((u8 *)self + 0x35) = 5;
            *(s16 *)((u8 *)self + 0x36) = 0;
        } else {
            t = *(s16 *)((u8 *)self + 0x36);
            *(s16 *)((u8 *)self + 0x36) = t + 1;
            ft = (f32)*(s16 *)((u8 *)self + 0x36);
            f = fn_800067BC(0, lbl_8036AA34, lbl_8036AA38, ft, lbl_8036AA3C);
            *(u8 *)((u8 *)self + 0x58) = (u8)f;
            if (*(s16 *)((u8 *)self + 0x36) >= 0x1E) {
                *(u8 *)((u8 *)self + 0x35) = 5;
                *(s16 *)((u8 *)self + 0x36) = 0;
            }
        }
        break;
    case 5:
        break;
    case 10:
        if (lbl_80367110 & 1) {
            fn_8000C188(self);
            fn_8000C60C(*(void **)((u8 *)self + 0x60));
        } else {
            t = *(s16 *)((u8 *)self + 0x36);
            *(s16 *)((u8 *)self + 0x36) = t + 1;
            ft = (f32)*(s16 *)((u8 *)self + 0x36);
            f = fn_800067BC(0, lbl_8036AA38, lbl_8036AA34, ft, lbl_8036AA3C);
            *(u8 *)((u8 *)self + 0x58) = (u8)f;
            if (*(s16 *)((u8 *)self + 0x36) >= 0x1E) {
                fn_8000C188(self);
                fn_8000C60C(*(void **)((u8 *)self + 0x60));
            }
        }
        break;
    }
}
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
void fn_8016B9EC(void *arg0) {
    s32 fn_80059208(void *, void *);
    u16 fn_8005C6A0(void *);
    void fn_8006EEFC(void *, void *);
    void fn_8000C188(void *);
    void fn_8016E0E4(void *);
    extern u8 lbl_80277EA0[];

    if (fn_8005C6A0(&lbl_80277EA0[0x78]) & 0x2000) {
        fn_8006EEFC((char *)arg0 + 0x38, (void *)((s32)lbl_80277EA0 + 0x78));
        *(s32 *)((char *)arg0 + 0x60) = fn_80059208(fn_8016E0E4, arg0);
        fn_8000C188(arg0);
    }
}

void fn_8016BA5C(void *arg0) {
    void fn_8016C3C8(void *);
    void fn_8005C8B4(void *);
    extern u8 lbl_80277EA0[];

    M2C_FIELD(arg0, s32 *, 0x30) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x35) = 0;
    M2C_FIELD(arg0, s16 *, 0x36) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s8 *, 0x58) = 0;
    M2C_FIELD(arg0, s8 *, 0x59) = 0;
    M2C_FIELD(arg0, s8 *, 0x5A) = 0;
    M2C_FIELD(arg0, s8 *, 0x5B) = 0xA;
    fn_8016C3C8(arg0);
    fn_8005C8B4(lbl_80277EA0 + 0x78);
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
}

/* One-shot E_Jyokyo teardown: clear map disp, refresh face, free nodes/cache, unlink process. */
void fn_8016BADC(void *arg0) {
    s32 fn_80040844(void);
    void fn_8004327C(void);
    void fn_8007B990(void *);
    void *fn_8003A114(void *);
    void *fn_8007BA4C(void *, s32);
    void fn_800C4588(void *);
    void fn_8000C60C(void *);
    void fn_8006EDA0(void *);
    void fn_801DE074(void);
    void fn_801457B4(void);
    void fn_8005376C(void);
    typedef struct {
        u8 pad[0x34];
        u8 done;
        u8 pad35[3];
        void *fileSlot;
        void *nodeList;
        void *unit;
        u8 pad44[0x10];
        void *face;
        u8 pad58[8];
        void *proc;
    } Jyokyo;
    Jyokyo *self;
    void *node;
    void *next;
    void *unit;
    void *tmp;

    self = (Jyokyo *)arg0;
    if (self->done == 0) {
        fn_80040844();
        fn_8004327C();
        unit = self->unit;
        if (unit != NULL) {
            *(u32 *)((char *)unit + 0x2C) = 0;
            tmp = self->face;
            if (tmp != NULL) {
                fn_8007B990(tmp);
                self->face = NULL;
            }
            tmp = *(void **)((char *)self->unit + 0x2C);
            if (tmp != NULL) {
                self->face = fn_8007BA4C(fn_8003A114(tmp), 0);
            }
        }
        for (node = self->nodeList; node != NULL; node = next) {
            next = *(void **)((char *)node + 0x38);
            fn_800C4588(node);
        }
        fn_8000C60C(self->proc);
        if (self->fileSlot != NULL) {
            fn_8006EDA0(&self->fileSlot);
        }
        fn_801DE074();
        fn_801457B4();
        fn_8005376C();
        self->done = 1;
    }
}

#pragma global_optimizer off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void fn_8016BBB8(void *self) {
    void fn_8000C070(void *, s32);
    void *fn_8003A114(void *);
    void fn_8007B990(void *);
    void *fn_8007BA4C(void *, s32);
    void fn_801475FC(void *, s32);
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    extern void *lbl_80367240;
    extern u16 lbl_80277EA0[];
    extern f32 lbl_8036AA34, lbl_8036AA38, lbl_8036AA48, lbl_8036AA4C, lbl_8036AA50;
    void *pad;
    s32 held;
    s32 trig;
    s32 stick;
    s32 mask;
    u8 delta;
    u8 cur;
    s32 z;
    void *n;
    void *prev;
    void *p;
    void *tex;
    s16 t;
    f32 f;
    s8 ty;

    pad = lbl_80367240;
    delta = *(u8 *)((u8 *)self + 0x5B);
    stick = *(s32 *)((u8 *)pad + 0xC);
    held = *(s32 *)((u8 *)pad + 4);
    trig = *(s32 *)((u8 *)pad + 8);
    mask = held & (trig ^ held);

    if ((s8)delta > 0) {
        cur = *(u8 *)((u8 *)self + 0x5A);
        if ((s32)(cur + (s8)delta) >= 0xFF) {
            *(u8 *)((u8 *)self + 0x5A) = 0xFF;
            cur = *(u8 *)((u8 *)self + 0x5B);
            cur = cur * -1;
            *(u8 *)((u8 *)self + 0x5B) = cur;
        } else {
            *(u8 *)((u8 *)self + 0x5A) = cur + delta;
        }
    } else if ((s8)delta < 0) {
        cur = *(u8 *)((u8 *)self + 0x5A);
        if ((s32)(cur + (s8)delta) <= 0) {
            *(u8 *)((u8 *)self + 0x5A) = 0;
            cur = *(u8 *)((u8 *)self + 0x5B);
            cur = cur * -1;
            *(u8 *)((u8 *)self + 0x5B) = cur;
        } else {
            *(u8 *)((u8 *)self + 0x5A) = cur + delta;
        }
    }

    switch (*(s8 *)((u8 *)self + 0x35)) {
    case 0:
        if (mask & 0x100) {
            *(u8 *)((u8 *)self + 0x35) = 1;
            *(s16 *)((u8 *)self + 0x36) = 6;
            *(void **)((u8 *)self + 0x40) = *(void **)((u8 *)self + 0x3C);
            goto case0_check;
        case0_body:
            ty = *(s8 *)n;
            if (ty >= 1 && ty <= 4) {
                z = 0;
                { f32 base = lbl_8036AA48;
                *(s32 *)((u8 *)self + 0x44) = z;
                *(s16 *)((u8 *)self + 0x48) = (s16)(*(f32 *)((u8 *)*(void **)((u8 *)self + 0x40) + 4) - base);
                *(s16 *)((u8 *)self + 0x4A) = (s16)*(f32 *)((u8 *)*(void **)((u8 *)self + 0x40) + 8);
                *(s16 *)((u8 *)self + 0x4E) = z;
                *(s16 *)((u8 *)self + 0x4C) = z;
                *(s16 *)((u8 *)self + 0x52) = z;
                *(s16 *)((u8 *)self + 0x50) = z; }
                goto case0_after;
            }
            *(void **)((u8 *)self + 0x40) = *(void **)((u8 *)n + 0x38);
        case0_check:
            n = *(void **)((u8 *)self + 0x40);
            if (n != 0) {
                goto case0_body;
            }
        case0_after:
            if (*(void **)((u8 *)self + 0x54) != 0) {
                fn_8007B990(*(void **)((u8 *)self + 0x54));
                *(void **)((u8 *)self + 0x54) = 0;
            }
            tex = *(void **)((u8 *)*(void **)((u8 *)self + 0x40) + 0x2C);
            if (tex != 0) {
                *(void **)((u8 *)self + 0x54) = fn_8007BA4C(fn_8003A114(tex), 0);
            }
            fn_801475FC((u8 *)lbl_80277EA0 + 0x8A, 0x64);
            *(u32 *)((u8 *)self + 0x30) &= ~0x10u;
        } else if (mask & 0x200) {
            fn_8000C070(self, 1);
            fn_801475FC((u8 *)lbl_80277EA0 + 0xA7, 0x64);
        }
        break;
    case 2:
        if (mask & 0x200) {
            *(u8 *)((u8 *)self + 0x35) = 3;
            *(s16 *)((u8 *)self + 0x36) = 6;
            fn_801475FC((u8 *)lbl_80277EA0 + 0xA7, 0x64);
            *(u32 *)((u8 *)self + 0x30) |= 0x10u;
        } else if (stick & 0x08000008) {
            prev = *(void **)((u8 *)self + 0x40);
        case2_a_outer:
            p = *(void **)((u8 *)*(void **)((u8 *)self + 0x40) + 0x34);
            if (p == 0) {
                while ((p = *(void **)((u8 *)*(void **)((u8 *)self + 0x40) + 0x38)) != 0) {
                    *(void **)((u8 *)self + 0x40) = p;
                }
            } else {
                *(void **)((u8 *)self + 0x40) = p;
            }
            n = *(void **)((u8 *)self + 0x40);
            ty = *(s8 *)n;
            if (ty < 1 || ty > 4) {
                goto case2_a_outer;
            }
            if (prev == n) {
                break;
            }
            *(s32 *)((u8 *)self + 0x44) = 6;
            *(s16 *)((u8 *)self + 0x4C) = *(s16 *)((u8 *)self + 0x48);
            *(s16 *)((u8 *)self + 0x4E) = *(s16 *)((u8 *)self + 0x4A);
            *(s16 *)((u8 *)self + 0x50) = (s16)(*(f32 *)((u8 *)*(void **)((u8 *)self + 0x40) + 4) - lbl_8036AA48);
            *(s16 *)((u8 *)self + 0x52) = (s16)*(f32 *)((u8 *)*(void **)((u8 *)self + 0x40) + 8);
            if (*(void **)((u8 *)self + 0x54) != 0) {
                fn_8007B990(*(void **)((u8 *)self + 0x54));
                *(void **)((u8 *)self + 0x54) = 0;
            }
            tex = *(void **)((u8 *)*(void **)((u8 *)self + 0x40) + 0x2C);
            if (tex != 0) {
                *(void **)((u8 *)self + 0x54) = fn_8007BA4C(fn_8003A114(tex), 0);
            }
            fn_801475FC((u8 *)lbl_80277EA0 + 0xB7, 0x64);
        } else if (stick & 0x04000004) {
            prev = *(void **)((u8 *)self + 0x40);
        case2_b_outer:
            p = *(void **)((u8 *)*(void **)((u8 *)self + 0x40) + 0x38);
            if (p == 0) {
                while ((p = *(void **)((u8 *)*(void **)((u8 *)self + 0x40) + 0x34)) != 0) {
                    *(void **)((u8 *)self + 0x40) = p;
                }
            } else {
                *(void **)((u8 *)self + 0x40) = p;
            }
            n = *(void **)((u8 *)self + 0x40);
            ty = *(s8 *)n;
            if (ty < 1 || ty > 4) {
                goto case2_b_outer;
            }
            if (prev == n) {
                break;
            }
            *(s32 *)((u8 *)self + 0x44) = 6;
            *(s16 *)((u8 *)self + 0x4C) = *(s16 *)((u8 *)self + 0x48);
            *(s16 *)((u8 *)self + 0x4E) = *(s16 *)((u8 *)self + 0x4A);
            *(s16 *)((u8 *)self + 0x50) = (s16)(*(f32 *)((u8 *)*(void **)((u8 *)self + 0x40) + 4) - lbl_8036AA48);
            *(s16 *)((u8 *)self + 0x52) = (s16)*(f32 *)((u8 *)*(void **)((u8 *)self + 0x40) + 8);
            if (*(void **)((u8 *)self + 0x54) != 0) {
                fn_8007B990(*(void **)((u8 *)self + 0x54));
                *(void **)((u8 *)self + 0x54) = 0;
            }
            tex = *(void **)((u8 *)*(void **)((u8 *)self + 0x40) + 0x2C);
            if (tex != 0) {
                *(void **)((u8 *)self + 0x54) = fn_8007BA4C(fn_8003A114(tex), 0);
            }
            fn_801475FC((u8 *)lbl_80277EA0 + 0xB7, 0x64);
        }
        break;
    case 1:
        t = *(s16 *)((u8 *)self + 0x36);
        *(s16 *)((u8 *)self + 0x36) = t - 1;
        f = fn_800067BC(0, lbl_8036AA34, lbl_8036AA38, (f32)(6 - *(s16 *)((u8 *)self + 0x36)), lbl_8036AA4C);
        *(u8 *)((u8 *)self + 0x59) = (u8)(s32)f;
        *(f32 *)((u8 *)self + 0x5C) = fn_800067BC(4, lbl_8036AA50, lbl_8036AA34, (f32)(6 - *(s16 *)((u8 *)self + 0x36)), lbl_8036AA4C);
        if (*(s16 *)((u8 *)self + 0x36) <= 0) {
            *(u8 *)((u8 *)self + 0x35) = 2;
        }
        break;
    case 3:
        t = *(s16 *)((u8 *)self + 0x36);
        *(s16 *)((u8 *)self + 0x36) = t - 1;
        f = fn_800067BC(0, lbl_8036AA38, lbl_8036AA34, (f32)(6 - *(s16 *)((u8 *)self + 0x36)), lbl_8036AA4C);
        *(u8 *)((u8 *)self + 0x59) = (u8)(s32)f;
        *(f32 *)((u8 *)self + 0x5C) = fn_800067BC(4, lbl_8036AA34, lbl_8036AA50, (f32)(6 - *(s16 *)((u8 *)self + 0x36)), lbl_8036AA4C);
        if (*(s16 *)((u8 *)self + 0x36) <= 0) {
            *(u8 *)((u8 *)self + 0x35) = 0;
        }
        break;
    }
}

void fn_8016C168(void *arg0) {
    s32 fn_80059208(void *, void *);
    u16 fn_8005C6A0(void *);
    void fn_8006EEFC(void *, void *);
    void fn_8000C188(void *);
    void fn_8016E1B4(void *);
    void fn_801475FC(void *, s32);
    extern u8 lbl_80277EA0[];

    if (fn_8005C6A0(&lbl_80277EA0[0x78]) & 0x2000) {
        fn_8006EEFC((char *)arg0 + 0x38, (void *)((s32)lbl_80277EA0 + 0x78));
        *(s32 *)((char *)arg0 + 0x60) = fn_80059208(fn_8016E1B4, arg0);
        fn_801475FC((void *)((s32)lbl_80277EA0 + 0xD2), 0x64);
        fn_8000C188(arg0);
    }
}

#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
void fn_8016C1EC(void *arg0) {
    s32 fn_80040844(void);
    void fn_80043838(s32, void *, f32, f32, f32, f32, f32, f32);
    void fn_80043A00(s32, s32, s32, void *);
    void fn_8005C8B4(void *);
    void fn_80145828(void);
    void fn_8014D8FC(void *);
    void fn_8016C3C8(void *);
    void fn_801DE0EC(s32 *, void *);
    u32 fn_8000BCA4(void *);
    extern u8 lbl_80330708[];
    extern u8 lbl_80277EA0[];
    extern s32 lbl_8036AA2C;
    extern s32 lbl_8036AA30;
    extern f32 lbl_8036AA54;
    extern f32 lbl_8036AA58;
    extern f32 lbl_8036AA5C;
    extern f32 lbl_8036AA60;
    extern f32 lbl_8036AA64;
    extern f32 lbl_8036AA68;
    extern f32 lbl_8036AA6C;
    extern f32 lbl_8036AA70;
    extern f32 lbl_8036AA74;
    extern f32 lbl_8036AA78;
    extern f32 lbl_8036AA7C;
    extern f32 lbl_8036AA80;
    extern f32 lbl_8036AA84;
    extern f32 lbl_8036AA88;
    extern f32 lbl_8036AA8C;
    extern f32 lbl_8036AA90;
    s32 sp[2];
    u8 temp;

    fn_8014D8FC(lbl_80330708);
    sp[0] = lbl_8036AA2C;
    sp[1] = lbl_8036AA30;
    temp = lbl_80330708[0x10];
    sp[0] = temp;
    if (temp == 0x12) {
        switch (lbl_80330708[0x54]) {
        case 1:
        case 2:
        case 4:
            fn_80043838(fn_80040844(), arg0, lbl_8036AA54, lbl_8036AA58, lbl_8036AA5C, lbl_8036AA60, lbl_8036AA64, lbl_8036AA68);
            break;
        case 5:
            fn_80043838(fn_80040844(), arg0, lbl_8036AA6C, lbl_8036AA70, lbl_8036AA74, lbl_8036AA78, lbl_8036AA64, lbl_8036AA68);
            break;
        case 6:
            fn_80043838(fn_80040844(), arg0, lbl_8036AA7C, lbl_8036AA80, lbl_8036AA84, lbl_8036AA88, lbl_8036AA64, lbl_8036AA68);
            break;
        case 7:
            fn_80043838(fn_80040844(), arg0, lbl_8036AA8C, lbl_8036AA90, lbl_8036AA60, lbl_8036AA78, lbl_8036AA64, lbl_8036AA68);
            break;
        }
    } else {
        fn_80043A00(fn_80040844(), 0x168, 0x10E, arg0);
    }
    *(s32 *)((u8 *)arg0 + 0x30) = 0x1F;
    *((u8 *)arg0 + 0x35) = 0;
    *(s16 *)((u8 *)arg0 + 0x36) = 0;
    *(s32 *)((u8 *)arg0 + 0x38) = 0;
    *(s32 *)((u8 *)arg0 + 0x3C) = 0;
    *(s32 *)((u8 *)arg0 + 0x40) = 0;
    *(s32 *)((u8 *)arg0 + 0x44) = 0;
    *(s32 *)((u8 *)arg0 + 0x54) = 0;
    *((u8 *)arg0 + 0x58) = 0xFF;
    *((u8 *)arg0 + 0x59) = 0;
    *((u8 *)arg0 + 0x5A) = 0;
    *((u8 *)arg0 + 0x5B) = 0xA;
    fn_8016C3C8(arg0);
    fn_8005C8B4(lbl_80277EA0 + 0x78);
    if (fn_8000BCA4(lbl_80277EA0 + 0xED) != 0) {
#pragma scheduling off
        sp[0] = 0x3E7;
        fn_801DE0EC(sp, arg0);
#pragma scheduling reset
        fn_80145828();
    }
    *((u8 *)arg0 + 0x34) = 0;
    *(s32 *)((u8 *)arg0 + 0x38) = 0;
}

void fn_8016C3C8(void *arg0) {
    void fn_80015320(s32, u8 *);
    u8 fn_8001F4CC(void *, u8, u8);
    void *fn_80037710(void *);
    void *fn_800377D8(void *);
    void fn_800C4588(void *);
    void *MemAlloc(s32, void *, s32);
    s32 strcmp(void *, void *);
    void strcpy(void *, void *);
    void *memset(void *, s32, s32);
    extern u8 lbl_80277EA0[];
    extern u8 lbl_802B14E4[];
    extern u8 lbl_802CA518[];
    extern f32 lbl_8036AA48;
    extern f32 lbl_8036AA94;
    extern f32 lbl_8036AA98;
    extern u32 lbl_8036C4F0;

    u8 counts[4];
    u8 flags[4];
    void *self;
    void *cur;
    void *next;
    void *unit;
    void *name;
    void *node;
    s32 i;
    f32 y;
    u8 kind;
    u8 t;

    self = arg0;
    *(void **)((u8 *)self + 0x3C) = MemAlloc(0x3C, lbl_80277EA0 + 0xF8, 0);
    memset(*(void **)((u8 *)self + 0x3C), 0, 0x3C);
    *(s8 *)*(void **)((u8 *)self + 0x3C) = -1;
    strcpy((u8 *)*(void **)((u8 *)self + 0x3C) + 0x14, lbl_80277EA0 + 0xF9);

    for (cur = *(void **)((u8 *)self + 0x3C); *(void **)((u8 *)cur + 0x38) != NULL; cur = *(void **)((u8 *)cur + 0x38)) {}
    node = MemAlloc(0x3C, lbl_80277EA0 + 0xF8, 0);
    memset(node, 0, 0x3C);
    *(u8 *)node = 0;
    if (lbl_80277EA0 + 0xFE) {
        strcpy((u8 *)node + 0x14, lbl_80277EA0 + 0xFE);
    }
    *(s32 *)((u8 *)node + 0x2C) = 0;
    *(s32 *)((u8 *)node + 0x10) = 7;
    *(s32 *)((u8 *)node + 0xC) = 1;
    *(void **)((u8 *)node + 0x34) = cur;
    *(void **)((u8 *)node + 0x38) = NULL;
    *(void **)((u8 *)cur + 0x38) = node;
    *(void **)((u8 *)node + 0x30) = NULL;

    for (cur = *(void **)((u8 *)self + 0x3C); *(void **)((u8 *)cur + 0x38) != NULL; cur = *(void **)((u8 *)cur + 0x38)) {}
    node = MemAlloc(0x3C, lbl_80277EA0 + 0xF8, 0);
    memset(node, 0, 0x3C);
    *(u8 *)node = 0;
    if (lbl_80277EA0 + 0x108) {
        strcpy((u8 *)node + 0x14, lbl_80277EA0 + 0x108);
    }
    *(s32 *)((u8 *)node + 0x2C) = 0;
    *(s32 *)((u8 *)node + 0x10) = 6;
    *(s32 *)((u8 *)node + 0xC) = 1;
    *(void **)((u8 *)node + 0x34) = cur;
    *(void **)((u8 *)node + 0x38) = NULL;
    *(void **)((u8 *)cur + 0x38) = node;
    *(void **)((u8 *)node + 0x30) = NULL;

    for (cur = *(void **)((u8 *)self + 0x3C); *(void **)((u8 *)cur + 0x38) != NULL; cur = *(void **)((u8 *)cur + 0x38)) {}
    node = MemAlloc(0x3C, lbl_80277EA0 + 0xF8, 0);
    memset(node, 0, 0x3C);
    *(u8 *)node = 0;
    if (lbl_80277EA0 + 0x113) {
        strcpy((u8 *)node + 0x14, lbl_80277EA0 + 0x113);
    }
    *(s32 *)((u8 *)node + 0x2C) = 0;
    *(s32 *)((u8 *)node + 0x10) = 3;
    *(s32 *)((u8 *)node + 0xC) = 1;
    *(void **)((u8 *)node + 0x34) = cur;
    *(void **)((u8 *)node + 0x38) = NULL;
    *(void **)((u8 *)cur + 0x38) = node;
    *(void **)((u8 *)node + 0x30) = NULL;

    for (cur = *(void **)((u8 *)self + 0x3C); *(void **)((u8 *)cur + 0x38) != NULL; cur = *(void **)((u8 *)cur + 0x38)) {}
    node = MemAlloc(0x3C, lbl_80277EA0 + 0xF8, 0);
    memset(node, 0, 0x3C);
    *(u8 *)node = 0;
    if (lbl_80277EA0 + 0x11C) {
        strcpy((u8 *)node + 0x14, lbl_80277EA0 + 0x11C);
    }
    *(s32 *)((u8 *)node + 0x2C) = 0;
    *(s32 *)((u8 *)node + 0x10) = 4;
    *(s32 *)((u8 *)node + 0xC) = 1;
    *(void **)((u8 *)node + 0x34) = cur;
    *(void **)((u8 *)node + 0x38) = NULL;
    *(void **)((u8 *)cur + 0x38) = node;
    *(void **)((u8 *)node + 0x30) = NULL;

    *(u32 *)counts = lbl_8036C4F0;
    fn_80015320(3, flags);

    i = 1;
    do {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + ((i - 1) * 0x280);
        } else {
            unit = NULL;
        }
        if (*(u32 *)((u8 *)unit + 0x188) != 0) {
            kind = *(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8);
            if (flags[kind] != 0) {
                name = fn_800377D8(unit);
                if ((*(u32 *)((u8 *)unit + 0x1A0) & 0xD8) == 0 &&
                    fn_8001F4CC(lbl_802CA518, *(u8 *)((u8 *)unit + 0x19E), *(u8 *)((u8 *)unit + 0x19F)) != 0) {
                    cur = *(void **)((u8 *)self + 0x3C);
                    while (cur != NULL) {
                        t = *(u8 *)cur;
                        if ((s8)t == -1 || (s8)t == 0) {
                            cur = *(void **)((u8 *)cur + 0x38);
                            continue;
                        }
                        if (strcmp((u8 *)cur + 0x14, name) == 0) {
                            kind = *(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8);
                            if ((kind == 0 && *(u8 *)cur == 1) ||
                                (kind == 3 && *(u8 *)cur == 2) ||
                                (kind == 1 && *(u8 *)cur == 3) ||
                                (kind == 2 && *(u8 *)cur == 4)) {
                                if (unit == fn_80037710(unit)) {
                                    *(void **)((u8 *)cur + 0x2C) = unit;
                                }
                                *(s32 *)((u8 *)cur + 0xC) = *(s32 *)((u8 *)cur + 0xC) + 1;
                                break;
                            }
                        }
                        cur = *(void **)((u8 *)cur + 0x38);
                    }
                    if (cur == NULL) {
                        kind = *(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8);
                        switch ((s32)kind) {
                        case 0:
                            cur = *(void **)((u8 *)self + 0x3C);
                            while (cur != NULL) {
                                if (strcmp((u8 *)cur + 0x14, lbl_80277EA0 + 0xFE) == 0) {
                                    break;
                                }
                                cur = *(void **)((u8 *)cur + 0x38);
                            }
                            next = *(void **)((u8 *)cur + 0x38);
                            node = MemAlloc(0x3C, lbl_80277EA0 + 0xF8, 0);
                            memset(node, 0, 0x3C);
                            *(u8 *)node = 1;
                            if (name != NULL) {
                                strcpy((u8 *)node + 0x14, name);
                            }
                            *(s32 *)((u8 *)node + 0x10) = 1;
                            *(s32 *)((u8 *)node + 0xC) = 1;
                            *(void **)((u8 *)node + 0x34) = cur;
                            *(void **)((u8 *)node + 0x38) = next;
                            *(void **)((u8 *)cur + 0x38) = node;
                            *(void **)((u8 *)node + 0x30) = NULL;
                            if (next != NULL) {
                                *(void **)((u8 *)next + 0x34) = node;
                            }
                            if (unit == fn_80037710(unit)) {
                                *(void **)((u8 *)node + 0x2C) = unit;
                            }
                            counts[0]++;
                            break;
                        case 3:
                            cur = *(void **)((u8 *)self + 0x3C);
                            while (cur != NULL) {
                                if (strcmp((u8 *)cur + 0x14, lbl_80277EA0 + 0x108) == 0) {
                                    break;
                                }
                                cur = *(void **)((u8 *)cur + 0x38);
                            }
                            next = *(void **)((u8 *)cur + 0x38);
                            node = MemAlloc(0x3C, lbl_80277EA0 + 0xF8, 0);
                            memset(node, 0, 0x3C);
                            *(u8 *)node = 2;
                            if (name != NULL) {
                                strcpy((u8 *)node + 0x14, name);
                            }
                            *(s32 *)((u8 *)node + 0x10) = 1;
                            *(s32 *)((u8 *)node + 0xC) = 1;
                            *(void **)((u8 *)node + 0x34) = cur;
                            *(void **)((u8 *)node + 0x38) = next;
                            *(void **)((u8 *)cur + 0x38) = node;
                            *(void **)((u8 *)node + 0x30) = NULL;
                            if (next != NULL) {
                                *(void **)((u8 *)next + 0x34) = node;
                            }
                            if (unit == fn_80037710(unit)) {
                                *(void **)((u8 *)node + 0x2C) = unit;
                            }
                            counts[1]++;
                            break;
                        case 1:
                            cur = *(void **)((u8 *)self + 0x3C);
                            while (cur != NULL) {
                                if (strcmp((u8 *)cur + 0x14, lbl_80277EA0 + 0x113) == 0) {
                                    break;
                                }
                                cur = *(void **)((u8 *)cur + 0x38);
                            }
                            next = *(void **)((u8 *)cur + 0x38);
                            node = MemAlloc(0x3C, lbl_80277EA0 + 0xF8, 0);
                            memset(node, 0, 0x3C);
                            *(u8 *)node = 3;
                            if (name != NULL) {
                                strcpy((u8 *)node + 0x14, name);
                            }
                            *(s32 *)((u8 *)node + 0x10) = 1;
                            *(s32 *)((u8 *)node + 0xC) = 1;
                            *(void **)((u8 *)node + 0x34) = cur;
                            *(void **)((u8 *)node + 0x38) = next;
                            *(void **)((u8 *)cur + 0x38) = node;
                            *(void **)((u8 *)node + 0x30) = NULL;
                            if (next != NULL) {
                                *(void **)((u8 *)next + 0x34) = node;
                            }
                            if (unit == fn_80037710(unit)) {
                                *(void **)((u8 *)node + 0x2C) = unit;
                            }
                            counts[2]++;
                            break;
                        case 2:
                            cur = *(void **)((u8 *)self + 0x3C);
                            while (cur != NULL) {
                                if (strcmp((u8 *)cur + 0x14, lbl_80277EA0 + 0x11C) == 0) {
                                    break;
                                }
                                cur = *(void **)((u8 *)cur + 0x38);
                            }
                            next = *(void **)((u8 *)cur + 0x38);
                            node = MemAlloc(0x3C, lbl_80277EA0 + 0xF8, 0);
                            memset(node, 0, 0x3C);
                            *(u8 *)node = 4;
                            if (name != NULL) {
                                strcpy((u8 *)node + 0x14, name);
                            }
                            *(s32 *)((u8 *)node + 0x10) = 1;
                            *(s32 *)((u8 *)node + 0xC) = 1;
                            *(void **)((u8 *)node + 0x34) = cur;
                            *(void **)((u8 *)node + 0x38) = next;
                            *(void **)((u8 *)cur + 0x38) = node;
                            *(void **)((u8 *)node + 0x30) = NULL;
                            if (next != NULL) {
                                *(void **)((u8 *)next + 0x34) = node;
                            }
                            if (unit == fn_80037710(unit)) {
                                *(void **)((u8 *)node + 0x2C) = unit;
                            }
                            counts[3]++;
                            break;
                        }
                    }
                }
            }
        }
        i++;
    } while (i <= 0x9F);

    if (counts[0] == 0) {
        cur = *(void **)((u8 *)self + 0x3C);
        while (cur != NULL) {
            next = *(void **)((u8 *)cur + 0x38);
            if (next != NULL && strcmp((u8 *)next + 0x14, lbl_80277EA0 + 0xFE) == 0) {
                *(void **)((u8 *)cur + 0x38) = *(void **)((u8 *)next + 0x38);
                if (*(void **)((u8 *)next + 0x38) != NULL) {
                    *(void **)((u8 *)*(void **)((u8 *)next + 0x38) + 0x34) = cur;
                }
                fn_800C4588(next);
                break;
            }
            cur = next;
        }
    }
    if (counts[1] == 0) {
        cur = *(void **)((u8 *)self + 0x3C);
        while (cur != NULL) {
            next = *(void **)((u8 *)cur + 0x38);
            if (next != NULL && strcmp((u8 *)next + 0x14, lbl_80277EA0 + 0x108) == 0) {
                *(void **)((u8 *)cur + 0x38) = *(void **)((u8 *)next + 0x38);
                if (*(void **)((u8 *)next + 0x38) != NULL) {
                    *(void **)((u8 *)*(void **)((u8 *)next + 0x38) + 0x34) = cur;
                }
                fn_800C4588(next);
                break;
            }
            cur = next;
        }
    }
    if (counts[2] == 0) {
        cur = *(void **)((u8 *)self + 0x3C);
        while (cur != NULL) {
            next = *(void **)((u8 *)cur + 0x38);
            if (next != NULL && strcmp((u8 *)next + 0x14, lbl_80277EA0 + 0x113) == 0) {
                *(void **)((u8 *)cur + 0x38) = *(void **)((u8 *)next + 0x38);
                if (*(void **)((u8 *)next + 0x38) != NULL) {
                    *(void **)((u8 *)*(void **)((u8 *)next + 0x38) + 0x34) = cur;
                }
                fn_800C4588(next);
                break;
            }
            cur = next;
        }
    }
    if (counts[3] == 0) {
        cur = *(void **)((u8 *)self + 0x3C);
        while (cur != NULL) {
            next = *(void **)((u8 *)cur + 0x38);
            if (next != NULL && strcmp((u8 *)next + 0x14, lbl_80277EA0 + 0x11C) == 0) {
                *(void **)((u8 *)cur + 0x38) = *(void **)((u8 *)next + 0x38);
                if (*(void **)((u8 *)next + 0x38) != NULL) {
                    *(void **)((u8 *)*(void **)((u8 *)next + 0x38) + 0x34) = cur;
                }
                fn_800C4588(next);
                break;
            }
            cur = next;
        }
    }

    y = lbl_8036AA94;
    cur = *(void **)((u8 *)*(void **)((u8 *)self + 0x3C) + 0x38);
    while (cur != NULL) {
        if ((s8)*(u8 *)cur != -1) {
            *(f32 *)((u8 *)cur + 4) = lbl_8036AA98;
            *(f32 *)((u8 *)cur + 8) = y;
        }
        y += lbl_8036AA48;
        cur = *(void **)((u8 *)cur + 0x38);
    }
}

void fn_8016CD1C(void *arg0, f32 farg0, f32 farg1) {
    void fn_800072B0(s32 *, s32 *, s32 *, s32 *);
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    s32 fn_8001D2C8(void *);
    void **fn_80037D54(void *);
    s8 fn_8003A1E0(void *);
    s8 fn_8003A398(void *);
    s8 fn_8003B2D0(void *);
    void **fn_8006EDD8(void *, s32);
    void fn_8007B4D8(s32, s32, s32, void *);
    void fn_8007D044(s32, s32, f32, f32, f32, f32);
    void *fn_800A8978(void *);
    void *fn_800A8A88(void *);
    u32 *fn_8018D900(s32);
    void sprintf(void *, void *, ...);
    extern s32 lbl_80277E60[];
    extern u8 lbl_80277EA0[];
    extern s32 lbl_8036A9EC, lbl_8036A9F0, lbl_8036A9F4, lbl_8036A9F8;
    extern s32 lbl_8036A9FC, lbl_8036AA00, lbl_8036AA04, lbl_8036AA08;
    extern s32 lbl_8036AA0C, lbl_8036AA10, lbl_8036AA14, lbl_8036AA18;
    extern s32 lbl_8036AA1C, lbl_8036AA20, lbl_8036AA24, lbl_8036AA28;
    extern f32 lbl_8036AA34, lbl_8036AA5C, lbl_8036AA78, lbl_8036AA98;
    extern f32 lbl_8036AA9C, lbl_8036AAA0, lbl_8036AAA4, lbl_8036AAA8;
    extern f32 lbl_8036AAAC, lbl_8036AAB0, lbl_8036AAB4, lbl_8036AAB8;
    extern f32 lbl_8036AABC, lbl_8036AAC0, lbl_8036AAC4, lbl_8036AAC8;
    extern f32 lbl_8036AACC, lbl_8036AAD0, lbl_8036AAD4, lbl_8036AAD8;
    extern f32 lbl_8036AADC, lbl_8036AAE0, lbl_8036AAE4, lbl_8036AAE8;
    extern f32 lbl_8036AAEC, lbl_8036AAF0;

    s32 colors[16];
    u8 buf[0x20];
    s32 c0, c1, c2, c3;
    u32 color;
    s32 *src;
    void *unit;
    void *name;
    s32 pal;
    u16 tw, th;
    u8 rank;
    u8 *cls;
    f32 f30, f31;
    f32 w;
    void **tex;
    void *o;
    void **rslot;
    void *node;
    void *self;
    f32 fx;
    f32 fy;

    self = arg0;
    fx = farg0;
    fy = farg1;
    src = lbl_80277E60;
    colors[0] = src[0];
    colors[1] = src[1];
    colors[2] = src[2];
    colors[3] = src[3];
    colors[4] = src[4];
    colors[5] = src[5];
    colors[6] = src[6];
    colors[7] = src[7];
    colors[8] = src[8];
    colors[9] = src[9];
    colors[10] = src[10];
    colors[11] = src[11];
    colors[12] = src[12];
    colors[13] = src[13];
    colors[14] = src[14];
    colors[15] = src[15];
    colors[0] = lbl_8036A9EC;
    colors[1] = lbl_8036A9F0;
    colors[2] = lbl_8036A9F4;
    colors[3] = lbl_8036A9F8;
    colors[4] = lbl_8036A9FC;
    colors[5] = lbl_8036AA00;
    colors[6] = lbl_8036AA04;
    colors[7] = lbl_8036AA08;
    colors[8] = lbl_8036AA0C;
    colors[9] = lbl_8036AA10;
    colors[10] = lbl_8036AA14;
    colors[11] = lbl_8036AA18;
    colors[12] = lbl_8036AA1C;
    colors[13] = lbl_8036AA20;
    colors[14] = lbl_8036AA24;
    colors[15] = lbl_8036AA28;

    node = *(void **)((u8 *)self + 0x40);
    if (node != NULL) {
        unit = *(void **)((u8 *)node + 0x2C);
        if (unit != NULL) {
            cls = *(u8 **)((u8 *)unit + 0x190);
            switch ((s32)cls[8]) {
            case 0:
                pal = 0;
                break;
            case 3:
                pal = 1;
                break;
            case 1:
                pal = 2;
                break;
            case 2:
                pal = 3;
                break;
            }
            fn_8000A258();
            fn_8000A174(0, 0x12);
            fn_8000A248();
            fn_80007898(3);
            fn_80007838(lbl_8036AA9C + fx, lbl_8036AA9C + fy, lbl_8036AA34, lbl_8036AA34);
            fn_80007818((fx + lbl_8036AAA0) - lbl_8036AAA4, (fy + lbl_8036AAA8) - lbl_8036AAA4, lbl_8036AA34, lbl_8036AA34);
            c3 = colors[pal * 4 + 3];
            c2 = colors[pal * 4 + 2];
            c1 = colors[pal * 4 + 1];
            c0 = colors[pal * 4 + 0];
            fn_800072B0(&c0, &c1, &c2, &c3);
            fn_800075D8();
            fn_80007884();
            fn_8007D044(0, 0, fx, fy, lbl_8036AAA0, lbl_8036AAA8);
            fn_8000A258();
            fn_80009C0C(lbl_8036AAAC);
            fn_8000A248();
            color = *fn_8018D900(1);
            tex = fn_8006EDD8(*(void **)((u8 *)self + 0x38), 3);
            tw = *(u16 *)((u8 *)*tex + 2);
            th = *(u16 *)*tex;
            fn_8000A258();
            fn_80009F90(*(void **)((u8 *)self + 0x38), 3, 0x11);
            fn_8000A248();
            fn_80007898(1);
            f30 = lbl_8036AAB0 + fy;
            fn_80007838(fx, f30, lbl_8036AA34, lbl_8036AA34);
            fn_80007818(((f32)(u32)tw * lbl_8036AAB4) + fx, ((f32)(u32)th * lbl_8036AAB4) + f30, (f32)(u32)tw, (f32)(u32)th);
            fn_800076AC(((u8 *)&color)[0], ((u8 *)&color)[1], ((u8 *)&color)[2], 0xFF);
            fn_800075D8();
            fn_80007884();
            fn_8000A258();
            fn_80009C0C(lbl_8036AAB8);
            fn_8000A248();
            unit = *(void **)((u8 *)*(void **)((u8 *)self + 0x40) + 0x2C);
            name = *(void **)((u8 *)unit + 0x188);
            fn_8000A258();
            fn_8000A174(0, 0x13);
            fn_8000A248();
            if (name != NULL) {
                w = (f32)fn_80010B78(fn_800A8A88(name), -1, lbl_8036AAB4);
                fn_8001003C((s16)((lbl_8036AABC + fx) - lbl_8036AAC0 * w), (s16)(lbl_8036AAC4 + fy), 1, 0, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)fn_800A8A88(name));
            }
            if (*(void **)((u8 *)unit + 0x18C) != NULL) {
                fn_8001003C((s16)(lbl_8036AAC8 + fx), (s16)(lbl_8036AACC + fy), 1, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)fn_800A8978(*(void **)((u8 *)unit + 0x18C)));
            }
            if (fn_80037D54(unit) != NULL) {
                rslot = fn_80037D54(unit);
                o = *rslot;
                if (o != NULL) {
                    rank = *((u8 *)o + 0x15);
                } else {
                    rank = 0;
                }
                sprintf(buf, lbl_80277EA0 + 0x125, rank + 0x60, fn_8001D2C8(rslot));
                fn_8001003C((s16)(lbl_8036AA5C + fx), (s16)(lbl_8036AA78 + fy), 1, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)buf);
            }
            f30 = lbl_8036AAC8 + fx;
            f31 = lbl_8036AAD0 + fy;
            fn_8001003C((s16)f30, (s16)f31, 6, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)fn_8000E0E4(lbl_80277EA0 + 0x12E));
            fn_8001003C((s16)(lbl_8036AA98 + fx), (s16)f31, 1, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)(lbl_80277EA0 + 0x134), (s8)*((u8 *)unit + 0x19A));
            fn_8001003C((s16)(lbl_8036AAD4 + fx), (s16)f31, 6, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)fn_8000E0E4(lbl_80277EA0 + 0x138));
            fn_8001003C((s16)(lbl_8036AAD8 + fx), (s16)f31, 1, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)(lbl_80277EA0 + 0x134), (s8)*((u8 *)unit + 0x1A8));
            f31 = lbl_8036AADC + fx;
            fn_8001003C((s16)f31, (s16)(lbl_8036AAD0 + fy), 4, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)(lbl_80277EA0 + 0x13E), (s8)fn_8003B2D0(unit));
            f30 = lbl_8036AAE0 + fy;
            fn_8001003C((s16)(lbl_8036AAC8 + fx), (s16)f30, 6, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)fn_8000E0E4(lbl_80277EA0 + 0x143));
            fn_8001003C((s16)(lbl_8036AAE4 + fx), (s16)f30, 1, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)(lbl_80277EA0 + 0x134), (s8)fn_8003A398(unit));
            fn_8001003C((s16)(lbl_8036AAE8 + fx), (s16)f30, 6, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)fn_8000E0E4(lbl_80277EA0 + 0x14A));
            fn_8001003C((s16)f31, (s16)f30, 1, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)(lbl_80277EA0 + 0x134), (s8)fn_8003A1E0(unit));
            fn_8000A258();
            fn_80009C0C(lbl_8036AA9C);
            fn_8000A248();
            if (*(void **)((u8 *)self + 0x54) != NULL) {
                fn_8007B4D8((s32)(lbl_8036AAEC + fx), (s32)(lbl_8036AADC + fy), 0xFF, *(void **)((u8 *)self + 0x54));
            }
            fn_8000A258();
            fn_80009C0C(lbl_8036AAAC);
            fn_8000A248();
        }
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036AAF0);
    fn_8000A248();
}

#pragma use_lmw_stmw off
void fn_8016D5A8(void *arg0, f32 farg0, f32 farg1) {
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void **fn_8006EDD8(void *, s32);
    char *fn_8014CA20(void *, s32);
    char *fn_8014CA68(void *, s32);
    u32 *fn_8018D900(s32);
    void strcpy(void *, void *);
    void *memcpy(void *, void *, s32);
    extern u8 lbl_80330708[];
    extern f32 lbl_8036AA34;
    extern f32 lbl_8036AA48;
    extern f32 lbl_8036AAB4;
    extern f32 lbl_8036AAB8;
    extern f32 lbl_8036AADC;
    extern f64 lbl_8036AAF8;
    extern f32 lbl_8036AB00;
    extern f32 lbl_8036AB04;
    extern f32 lbl_8036AB08;

    u8 sp2CC[0x40];
    u8 sp28C[0x40];
    u8 sp24C[0x40];
    u8 sp20C[0x40];
    u8 sp1CC[0x40];
    u8 sp18C[0x40];
    u8 sp14C[0x40];
    u8 sp10C[0x40];
    u8 spCC[0x40];
    u8 sp8C[0x40];
    u8 sp4C[0x40];
    u8 spC[0x40];
    void **tex;
    s32 split;
    s32 i;
    register void *self;
    u32 sp8;
    f32 f29;

    self = arg0;
    sp8 = *fn_8018D900(1);
    tex = fn_8006EDD8(*(void **)((u8 *)self + 0x38), 1);
    split = *(u16 *)((u8 *)*tex + 2);
    i = *(u16 *)*tex;
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0x38), 1, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(farg0, farg1, lbl_8036AA34, lbl_8036AA34);
    fn_80007818(((f32)(u32)split * lbl_8036AAB4) + farg0, ((f32)(u32)i * lbl_8036AAB4) + farg1, (f32)(u32)split, (f32)(u32)i);
    fn_800076AC(((u8 *)&sp8)[0], ((u8 *)&sp8)[1], ((u8 *)&sp8)[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036AAB8);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    {
        register u8 *p;
        s32 ch;
        char *src;
        src = fn_8014CA68(lbl_80330708, 0);
        i = 0;
        strcpy(sp24C, src);
        self = sp28C;
        strcpy(self, sp24C);
        p = sp24C;
        split = 0;
        goto blk1_test;
    blk1_body:
        if ((s8)ch == 0xA) {
            memcpy(self, sp24C, split);
            ((u8 *)self)[split] = 0;
            strcpy(sp2CC, p + 1);
            i = 1;
            goto blk1_done;
        }
        ++p;
        split += 1;
    blk1_test:
        ch = *p;
        if ((s8)ch != 0) {
            goto blk1_body;
        }
    blk1_done:
        fn_8001003C((s16)(farg0 + lbl_8036AADC), (s16)(f29 = lbl_8036AB00 + farg1), 2, 0, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)self);
        if (i == 1) {
            fn_8001003C((s16)(farg0 + lbl_8036AADC), (s16)(lbl_8036AA48 + f29), 2, 0, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)sp2CC);
        }
    }

    {
        u8 *p;
        s32 ch;
        u32 idx;
        s32 flag;
        char *src;
        src = fn_8014CA68(lbl_80330708, 1);
        flag = 0;
        strcpy(sp18C, src);
        self = sp1CC;
        strcpy(self, sp18C);
        p = sp18C;
        idx = 0;
        goto blk2_test;
    blk2_body:
        if ((s8)ch == 0xA) {
            memcpy(self, sp18C, idx);
            ((u8 *)self)[idx] = 0;
            strcpy(sp20C, p + 1);
            flag = 1;
            goto blk2_done;
        }
        p += 1;
        idx += 1;
    blk2_test:
        ch = *p;
        if ((s8)ch != 0) {
            goto blk2_body;
        }
    blk2_done:
        fn_8001003C((s16)(farg0 + lbl_8036AADC), (s16)(f29 = lbl_8036AB04 + f29), 2, 0, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)self);
        if (flag == 1) {
            fn_8001003C((s16)(farg0 + lbl_8036AADC), (s16)(lbl_8036AA48 + f29), 2, 0, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)sp20C);
        }
    }

    {
        u8 *p;
        s32 ch;
        s32 idx;
        s32 flag;
        char *src;
        src = fn_8014CA20(lbl_80330708, 0);
        flag = 0;
        strcpy(spCC, src);
        self = sp10C;
        strcpy(self, spCC);
        p = spCC;
        idx = 0;
        goto blk3_test;
    blk3_body:
        if ((s8)ch == 0xA) {
            memcpy(self, spCC, idx);
            ((u8 *)self)[idx] = 0;
            strcpy(sp14C, p + 1);
            flag = 1;
            goto blk3_done;
        }
        ++p;
        idx += 1;
    blk3_test:
        ch = *p;
        if ((s8)ch != 0) {
            goto blk3_body;
        }
    blk3_done:
        fn_8001003C((s16)(farg0 + lbl_8036AADC), (s16)(f29 = lbl_8036AB08 + farg1), 2, 0, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)self);
        if (flag == 1) {
            fn_8001003C((s16)(farg0 + lbl_8036AADC), (s16)(lbl_8036AA48 + f29), 2, 0, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)sp14C);
        }
    }

    {
        u8 *p;
        s32 ch;
        s32 idx;
        s32 flag;
        char *src;
        src = fn_8014CA20(lbl_80330708, 1);
        flag = 0;
        strcpy(spC, src);
        self = sp4C;
        strcpy(self, spC);
        p = spC;
        idx = 0;
        goto blk4_test;
    blk4_body:
        if ((s8)ch == 0xA) {
            memcpy(self, spC, idx);
            ((u8 *)self)[idx] = 0;
            strcpy(sp8C, p + 1);
            flag = 1;
            goto blk4_done;
        }
        p++;
        idx += 1;
    blk4_test:
        ch = *p;
        if ((s8)ch != 0) {
            goto blk4_body;
        }
    blk4_done:
        fn_8001003C((s16)(farg0 + lbl_8036AADC), (s16)(f29 = lbl_8036AB04 + f29), 2, 0, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)self);
        if (flag == 1) {
            fn_8001003C((s16)(farg0 + lbl_8036AADC), (s16)(lbl_8036AA48 + f29), 2, 0, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)sp8C);
        }
    }

    fn_8000A258();
    fn_80009C0C(lbl_8036AAB4);
    fn_8000A248();
}
#pragma use_lmw_stmw reset
#pragma push
#pragma always_inline on
static inline void Body_fn_8016DBA4(void *arg0, f32 farg0, f32 farg1)
{
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007870(f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8000C60C(void *);
    void *fn_8000E0E4(void *);
    void fn_80015320(s32, void *);
    s32 fn_800377D8(void *);
    void *fn_80040844(void);
    void fn_800431EC(void *, void *);
    void fn_80043D18(void *, s32, s32, f32 *);
    f32 fn_80043DD8(void);
    u8 fn_8004C0A0(void *);
    void fn_800536B0(void *, f32, f32, f32);
    void *fn_8005397C(void *, void *);
    void **fn_8006EDD8(void *, s32);
    s32 *fn_8018D900(u8);
    s32 strcmp(void *, s32);
    extern u8 lbl_80277EA0[];
    extern u32 lbl_8036A9E8;
    extern f32 lbl_8036AA34;
    extern f32 lbl_8036AA64;
    extern f32 lbl_8036AA68;
    extern f32 lbl_8036AAB4;
    extern f32 lbl_8036AAB8;
    extern f32 lbl_8036AAC0;
    extern f64 lbl_8036AAF8;
    extern f32 lbl_8036AB1C;
    extern const f32 lbl_8036AB20;

    s32 i;
    u32 mode;
    void *node;
    void *unit;
    void **tex;
    f32 scale;
    f32 f30;
    f32 f31;
    f32 f24;
    f32 f25;
    f32 f26;
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    u8 sp18[8];
    f32 sp20[3];
    f32 sp2C[2][4];

    fn_800431EC(fn_80040844(), sp2C);
    mode = 1;
    fn_8000A258();
    fn_8000A174(sp2C, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(lbl_8036AA34);
    fn_80007838(farg0, farg1, lbl_8036AA34, lbl_8036AA34);
    {
        f32 a = lbl_8036AA64;
        f32 b = lbl_8036AA68;
        fn_80007818(a + farg0, b + farg1, a, b);
    }
    fn_800076AC(0xFF, 0xFF, 0xFF, 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036AAB8);
    fn_8000A248();
    tex = fn_8006EDD8(*(void **)((u8 *)arg0 + 0x38), 4);
    fn_80040844();
    scale = fn_80043DD8();
    fn_80015320(3, sp18);
    i = 1;
    f31 = scale * lbl_8036AB1C;
    f30 = scale * lbl_8036AAB4;
    scale = scale * lbl_8036AAC0;
    do {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + (((u8)i - 1) * 0x280);
        } else {
            unit = NULL;
        }
        if (*(u32 *)((u8 *)unit + 0x188) != 0) {
            s32 kind = *(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8);
            if (sp18[kind] != 0) {
                s32 fl = *(s32 *)((u8 *)arg0 + 0x30);
                if ((((fl & 1) != 0 && (u32)kind == 0) || ((fl & 2) != 0 && (u32)kind == 3) ||
                     ((fl & 4) != 0 && (u32)kind == 1) || ((fl & 8) != 0 && (u32)kind == 2)) &&
                    (*(u32 *)((u8 *)unit + 0x1A0) & 0x010000DC) == 0 &&
                    fn_8004C0A0(unit) == 0) {
                    switch ((s32)kind) {
                    case 0: mode = 7; break;
                    case 3: mode = 6; break;
                    case 1: mode = 3; break;
                    case 2: mode = 4; break;
                    }
                    fn_80043D18(fn_80040844(), *(s8 *)((u8 *)unit + 0x19E), *(s8 *)((u8 *)unit + 0x19F), sp20);
                    node = *(void **)((u8 *)arg0 + 0x3C);
                    while (node != NULL) {
                        u8 *allegiance = *(u8 **)((u8 *)unit + 0x190);
                        u8 k;
                        if ((allegiance[8] == 0 && (s32)*(u8 *)node == 1) ||
                            ((k = allegiance[8]) == 3 && (s32)*(u8 *)node == 2) ||
                            (k == 1 && (s32)*(u8 *)node == 3) ||
                            (k == 2 && (s32)*(u8 *)node == 4)) {
                            kind = fn_800377D8(unit);
                            if (strcmp(fn_8000E0E4((u8 *)node + 0x14), kind) == 0) break;
                        }
                        node = *(void **)((u8 *)node + 0x38);
                    }
                    if (unit == *(void **)((u8 *)node + 0x2C)) {
                        sp14 = *fn_8018D900(mode);
                        if (*(u32 *)((u8 *)arg0 + 0x30) & 0x10) {
                            if (*(void **)((u8 *)node + 0x30) == NULL) {
                                void *obj = fn_8005397C(lbl_80277EA0 + 0x1CB, arg0);
                                void *gfx;
                                *(void **)((u8 *)node + 0x30) = obj;
                                fn_800536B0(obj, farg0 + sp20[0], farg1 + sp20[1], lbl_8036AB20);
                                *(f32 *)(*(u8 **)((u8 *)obj + 0x30) + 0x18) = f31;
                                {
                                u8 r = ((u8 *)&sp14)[0] >> 1;
                                spC = lbl_8036A9E8;
                                gfx = *(void **)((u8 *)obj + 0x30);
                                ((u8 *)&spC)[0] = r;
                                ((u8 *)&spC)[1] = (u8)(((u8 *)&sp14)[1] >> 1);
                                ((u8 *)&spC)[2] = (u8)(((u8 *)&sp14)[2] >> 1);
                                }
                                sp10 = spC;
                                ((u8 *)gfx)[0x38] = ((u8 *)&sp10)[0];
                                ((u8 *)gfx)[0x39] = ((u8 *)&sp10)[1];
                                ((u8 *)gfx)[0x3A] = ((u8 *)&sp10)[2];
                                ((u8 *)gfx)[0x3B] = ((u8 *)&sp10)[3];
                                gfx = *(void **)((u8 *)obj + 0x30);
                                *(u32 *)((u8 *)gfx + 8) |= 4;
                            }
                        } else if (*(void **)((u8 *)node + 0x30) != NULL) {
                            fn_8000C60C(*(void **)((u8 *)node + 0x30));
                            *(void **)((u8 *)node + 0x30) = NULL;
                        }
                    } else {
                        u16 w = *(u16 *)(*(u8 **)tex + 2);
                        u8 alpha = *(u8 *)((u8 *)arg0 + 0x5A);
                        void *tmp;
                        u16 th, tw;
                        f25 = (farg1 + sp20[1]) - scale;
                        f24 = f30 / (f32)w;
                        f26 = (farg0 + sp20[0]) - scale;
                        sp8 = *fn_8018D900(mode);
                        tmp = *fn_8006EDD8(*(void **)((u8 *)arg0 + 0x38), 4);
                        th = *(u16 *)((u8 *)tmp + 2);
                        tw = *(u16 *)((u8 *)tmp + 0);
                        fn_8000A258();
                        fn_80009F90(*(void **)((u8 *)arg0 + 0x38), 4, 0x11);
                        fn_8000A248();
                        fn_80007898(1);
                        fn_80007838(f26, f25, lbl_8036AA34, lbl_8036AA34);
                        fn_80007818((f32)th * f24 + f26, (f32)tw * f24 + f25, (f32)th, (f32)tw);
                        fn_800076AC(((u8 *)&sp8)[0], ((u8 *)&sp8)[1], ((u8 *)&sp8)[2], alpha);
                        fn_800075D8();
                        fn_80007884();
                    }
                }
            }
        }
        i += 1;
    } while (i <= 0x9F);
    fn_8000A258();
    fn_80009C0C(lbl_8036AAB4);
    fn_8000A248();
}
void fn_8016DBA4(void *arg0, f32 farg0, f32 farg1) { Body_fn_8016DBA4(arg0, farg0, farg1); }
#pragma always_inline reset
#pragma pop
#pragma use_lmw_stmw reset
#pragma global_optimizer on
/* Draw the fullscreen map overlay: dim backdrop, then map and unit markers. */
void fn_8016E0E4(void *self) {
    M2C_UNK fn_800076AC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_800077D8(f32, f32, f32, f32);
    M2C_UNK fn_80007884();
    M2C_UNK fn_80007898(M2C_UNK);
    M2C_UNK fn_80009B8C(u8);
    M2C_UNK fn_80009D74(f32, f32, f32, f32);
    M2C_UNK fn_8000A174(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8016DBA4(void *, f32, f32);
    extern f32 lbl_8036AA34;
    extern f32 lbl_8036AAB4;
    extern f32 lbl_8036AB24;
    extern f32 lbl_8036AB28;
    extern f32 lbl_8036AB2C;
    extern f32 lbl_8036AB30;
    extern f32 lbl_8036AB34;
    extern f32 lbl_8036AB38;
    fn_8000A258();
    fn_80009B8C(M2C_FIELD(self, u8 *, 0x58));
    fn_80009D74(lbl_8036AA34, lbl_8036AA34, lbl_8036AB2C, lbl_8036AAB4);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(lbl_8036AA34, lbl_8036AA34, lbl_8036AB24, lbl_8036AB28);
    fn_800076AC(0, 0, 0, 0x80);
    fn_80007884();
    fn_8000A258();
    fn_80009D74(lbl_8036AA34, lbl_8036AA34, lbl_8036AB30, lbl_8036AAB4);
    fn_8000A248();
    fn_8016DBA4(self, lbl_8036AB34, lbl_8036AB38);
    fn_8000A258();
    fn_80009B8C(0xFFU);
    fn_8000A248();
}

#pragma use_lmw_stmw off
#pragma global_optimizer off
void fn_8016E1B4(void *arg0) {
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B8C(u8);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    u32 fn_8000BCA4(void *);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void **fn_8006EDD8(void *, s32);
    void fn_8007CB3C(void *, s32);
    void fn_8007CD08(void *, s32, f32, f32, f32);
    void fn_8007D024(s32, s32, f32, f32, f32, f32);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    void fn_8008BF68(s32, s32, s32);
    void *fn_8014D8FC(void *);
    void fn_8016CD1C(void *, f32, f32);
    void fn_8016D5A8(void *, f32, f32);
    void fn_8016DBA4(void *, f32, f32);
    u32 *fn_8018D900(s32);
    void fn_801DDE88(s32, s32, s32);
    void strcat(void *, void *);
    void strcpy(void *, void *);
    extern u8 lbl_80277EA0[];
    extern u8 lbl_80330708[];
    extern f32 lbl_8036AA34;
    extern f64 lbl_8036AA40;
    extern f32 lbl_8036AA4C;
    extern f32 lbl_8036AA50;
    extern f32 lbl_8036AAA4;
    extern f32 lbl_8036AAB4;
    extern f32 lbl_8036AAB8;
    extern f32 lbl_8036AAE8;
    extern f32 lbl_8036AAF0;
    extern f64 lbl_8036AAF8;
    extern f32 lbl_8036AB0C;
    extern f32 lbl_8036AB10;
    extern f32 lbl_8036AB14;
    extern f32 lbl_8036AB18;
    extern f32 lbl_8036AB30;
    extern f32 lbl_8036AB3C;
    extern f32 lbl_8036AB40;
    extern f32 lbl_8036AB44;
    extern f32 lbl_8036AB48;
    extern f32 lbl_8036AB4C;
    extern f32 lbl_8036AB50;
    extern f32 lbl_8036AB54;
    extern f32 lbl_8036AB58;
    extern f32 lbl_8036AB5C;

    u8 spC[0x84];
    u32 sp8;
    void *self;
    void *info;
    void *node;
    void **tex;
    void *tmp;
    s32 i;
    s32 split;
    s32 t;
    s8 mode;
    s32 x;
    s32 y;
    f32 f1;
    f32 f2;
    f32 f3;

    self = arg0;
    fn_8000A258();
    fn_80009B8C(*(u8 *)((u8 *)self + 0x58));
    fn_80009D74(lbl_8036AA34, lbl_8036AA34, lbl_8036AB30, lbl_8036AAB4);
    fn_8000A248();
    fn_8000A258();
    fn_80009B8C((u8)(0xFF - *(u8 *)((u8 *)self + 0x59)));
    fn_8000A248();
    fn_8016DBA4(self, lbl_8036AB3C, lbl_8036AB40);
    fn_8000A258();
    fn_80009B8C(*(u8 *)((u8 *)self + 0x58));
    fn_8000A248();
    info = fn_8014D8FC(lbl_80330708);
    sp8 = *fn_8018D900(1);
    tex = fn_8006EDD8(*(void **)((u8 *)self + 0x38), 0);
    tmp = *tex;
    split = *(u16 *)((u8 *)tmp + 2);
    i = *(u16 *)tmp;
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0x38), 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036AA34, lbl_8036AB44, lbl_8036AA34, lbl_8036AA34);
    fn_80007818(((f32)(u32)split * lbl_8036AAB4) + lbl_8036AA34,
                ((f32)(u32)i * lbl_8036AAB4) + lbl_8036AB44,
                (f32)(u32)split, (f32)(u32)i);
    fn_800076AC(((u8 *)&sp8)[0], ((u8 *)&sp8)[1], ((u8 *)&sp8)[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036AAB8);
    fn_8000A248();
    if (fn_8000BCA4(lbl_80277EA0 + 0xED) != 0) {
        fn_801DDE88(0x38, 0x29, 0x3E7);
    } else {
        fn_801DDE88(0x38, 0x29, *(u8 *)((u8 *)info + 0x3C));
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036AAB4);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036AAB8);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_8001003C(0x19C, 0x1D, 6, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)fn_8000E0E4(lbl_80277EA0 + 0x1AC));
    fn_8001003C(0x19C, 0x35, 6, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)fn_8000E0E4(lbl_80277EA0 + 0x1B4));
    fn_8001003C(0x1E0, 0x1D, 1, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)(lbl_80277EA0 + 0x1BD), (s32)*(s16 *)(lbl_80330708 + 0x12));
    fn_8001003C(0x1E0, 0x35, 1, 1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)(lbl_80277EA0 + 0x1C1), *(s32 *)(lbl_80330708 + 0x18));
    fn_8000A258();
    fn_80009C0C(lbl_8036AAB4);
    fn_8000A248();
    node = *(void **)((u8 *)self + 0x3C);
    fn_8000A258();
    fn_80009C0C(lbl_8036AAB8);
    fn_8000A248();
    fn_8007D024(0xB3, 0, lbl_8036AB48, lbl_8036AAE8, lbl_8036AB0C, lbl_8036AB10);
    fn_8000A258();
    fn_80009C0C(lbl_8036AAB8);
    fn_8000A248();
    mode = *(s8 *)((u8 *)self + 0x35);
    if (*(void **)((u8 *)self + 0x40) != 0 && mode == 2) {
        fn_8008AB7C(*(s16 *)((u8 *)self + 0x48) + 0x6F,
                    *(s16 *)((u8 *)self + 0x4A) + 0xD,
                    0xBA, 0x18, 0x19, 0x4B, 1);
        fn_8000A258();
        fn_80009C0C(lbl_8036AAB8);
        fn_8000A248();
    } else {
        do {
            if ((s8)*(u8 *)node != -1) {
                fn_8000A258();
                fn_8000A174(0, 0x13);
                fn_8000A248();
                if ((s8)*(u8 *)node == 0) {
                    tmp = fn_8000E0E4((u8 *)node + 0x14);
                    f1 = *(f32 *)((u8 *)node + 4);
                    f2 = lbl_8036AAA4;
                    f3 = lbl_8036AB14;
                    fn_8007CD08(tmp, *(s32 *)((u8 *)node + 0x10),
                                f1 - f2, f2 + *(f32 *)((u8 *)node + 8), f3);
                } else {
                    tmp = fn_8000E0E4((u8 *)node + 0x14);
                    fn_8001003C((s16)*(f32 *)((u8 *)node + 4),
                                (s16)*(f32 *)((u8 *)node + 8),
                                (u8)*(s32 *)((u8 *)node + 0x10),
                                1, 0, lbl_8036AAB4, lbl_8036AA34, (const char *)tmp);
                }
                if ((s8)*(u8 *)node != 0) {
                    fn_8001003C((s16)(lbl_8036AB18 + *(f32 *)((u8 *)node + 4)),
                                (s16)*(f32 *)((u8 *)node + 8),
                                (u8)*(s32 *)((u8 *)node + 0x10),
                                0, 0, lbl_8036AAB4,
                                lbl_8036AA34,
                                (const char *)((u8 *)lbl_80277EA0 + 0x134), *(s32 *)((u8 *)node + 0xC));
                }
            }
            node = *(void **)((u8 *)node + 0x38);
        } while (node != 0);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036AAF0);
    fn_8000A248();
    mode = *(s8 *)((u8 *)self + 0x35);
    if (mode >= 2) {
        if (mode < 4) {
            strcpy(spC, (u8 *)lbl_80277EA0 + 0x198);
            strcat(spC, fn_8000E0E4((u8 *)lbl_80277EA0 + 0x19E));
            strcat(spC, (u8 *)lbl_80277EA0 + 0x187);
            strcat(spC, fn_8000E0E4((u8 *)lbl_80277EA0 + 0x1A5));
        }
    } else if (mode >= 0) {
        strcpy(spC, (u8 *)lbl_80277EA0 + 0x177);
        strcat(spC, fn_8000E0E4((u8 *)lbl_80277EA0 + 0x17D));
        strcat(spC, (u8 *)lbl_80277EA0 + 0x187);
        strcat(spC, fn_8000E0E4((u8 *)lbl_80277EA0 + 0x18F));
    }
    fn_8007CB3C(spC, 0);
    mode = *(u8 *)((u8 *)self + 0x35);
    if (mode == 2) {
        fn_8000A258();
        fn_80009C0C(lbl_8036AB4C);
        fn_8000A248();
        if (*(void **)((u8 *)self + 0x40) != 0) {
            t = *(s32 *)((u8 *)self + 0x44);
            if (t > 0) {
                *(s32 *)((u8 *)self + 0x44) = t - 1;
                t = 6 - *(s32 *)((u8 *)self + 0x44);
                *(s16 *)((u8 *)self + 0x48) = (s16)fn_800067BC(
                    4,
                    (f32)*(s16 *)((u8 *)self + 0x4C),
                    (f32)*(s16 *)((u8 *)self + 0x50),
                    (f32)t,
                    lbl_8036AA4C);
                *(s16 *)((u8 *)self + 0x4A) = (s16)fn_800067BC(
                    4,
                    (f32)*(s16 *)((u8 *)self + 0x4E),
                    (f32)*(s16 *)((u8 *)self + 0x52),
                    (f32)t,
                    lbl_8036AA4C);
            }
            x = *(s16 *)((u8 *)self + 0x48) + 0x14;
            y = *(s16 *)((u8 *)self + 0x4A) + 3;
            fn_8008BF68(x, y, 1);
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036AA50);
        fn_8000A248();
    }
    if ((s8)*(u8 *)((u8 *)self + 0x35) != 0) {
        fn_8000A258();
        fn_80009C0C(lbl_8036AB50);
        fn_8000A248();
        fn_8000A258();
        fn_80009B8C(*(u8 *)((u8 *)self + 0x59));
        fn_8000A248();
        fn_8016D5A8(self, lbl_8036AB3C + *(f32 *)((u8 *)self + 0x5C), lbl_8036AB54);
        fn_8016CD1C(self, lbl_8036AB3C + *(f32 *)((u8 *)self + 0x5C), lbl_8036AB58);
        fn_8000A258();
        fn_80009B8C(*(u8 *)((u8 *)self + 0x58));
        fn_8000A248();
        fn_8000A258();
        fn_80009C0C(lbl_8036AB5C);
        fn_8000A248();
    }
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}

void *fn_8016E92C(u32 arg0) {
    void *fn_8000CAA0(void *, u32);
    void *fn_8000CAF0(void *, u32);
    void fn_801403F0(void *);
    void fn_8000C070(void *, s32);
    extern u16 lbl_80294604[];
    void *var_r31;

    if (arg0 != 0U) {
        var_r31 = fn_8000CAA0(lbl_80294604, arg0);
    } else {
        var_r31 = fn_8000CAF0(lbl_80294604, arg0);
    }
    if ((u32)var_r31 != 0U) {
        fn_801403F0(var_r31);
        *(s32 *)((u8 *)var_r31 + 0x40) = 0;
        *(s32 *)((u8 *)var_r31 + 0x44) = 0;
        *(s32 *)((u8 *)var_r31 + 0x48) = 0;
        *(s32 *)((u8 *)var_r31 + 0x4C) = 0;
        *(s32 *)((u8 *)var_r31 + 0x50) = 0;
        *(s32 *)((u8 *)var_r31 + 0x54) = 0;
        *(s32 *)((u8 *)var_r31 + 0x58) = 0;
        *(s32 *)((u8 *)var_r31 + 0x5C) = 0;
        *(s32 *)((u8 *)var_r31 + 0x60) = 0;
        *(s8 *)((u8 *)var_r31 + 0x64) = -1;
    }
    *(s8 *)((u8 *)var_r31 + 0x64) = 6;
    fn_8000C070(var_r31, 0x1D);
    return var_r31;
}

#pragma global_optimizer on
void *fn_8016E9DC(u32 arg0) {
    void *fn_8000CAA0(void *, u32);
    void *fn_8000CAF0(void *, u32);
    void fn_801403F0(void *);
    extern u16 lbl_80294604[];
    void *var_r31;

    if (arg0 != 0U) {
        var_r31 = fn_8000CAA0(lbl_80294604, arg0);
    } else {
        var_r31 = fn_8000CAF0(lbl_80294604, arg0);
    }
    if (var_r31 != NULL) {
        fn_801403F0(var_r31);
        *(s32 *)((u8 *)var_r31 + 0x40) = 0;
        *(s32 *)((u8 *)var_r31 + 0x44) = 0;
        *(s32 *)((u8 *)var_r31 + 0x48) = 0;
        *(s32 *)((u8 *)var_r31 + 0x4C) = 0;
        *(s32 *)((u8 *)var_r31 + 0x50) = 0;
        *(s32 *)((u8 *)var_r31 + 0x54) = 0;
        *(s32 *)((u8 *)var_r31 + 0x58) = 0;
        *(s32 *)((u8 *)var_r31 + 0x5C) = 0;
        *(s32 *)((u8 *)var_r31 + 0x60) = 0;
        *(s8 *)((u8 *)var_r31 + 0x64) = -1;
    }
    return var_r31;
}

#pragma cplusplus on
/* Release a list panel's seven child refs and destroy the panel base. */
extern "C" void fn_8016EA78(void *panel) {
    extern void fn_80140304(void *, s32);

    struct RefObj {
        virtual void destroy(s32);
        s32 refCount;
    };

    struct Holder {
        u8 pad[0x40];
        RefObj *child0;
        RefObj *child1;
        RefObj *child2;
        RefObj *child3;
        RefObj *child4;
        RefObj *child5;
        RefObj *child6;
    };

    Holder *h;
    RefObj *p;

    h = (Holder *)panel;
    if (h != NULL) {
        p = h->child0;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child0 = (RefObj *)0;
        }
        p = h->child1;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child1 = (RefObj *)0;
        }
        p = h->child2;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child2 = (RefObj *)0;
        }
        p = h->child3;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child3 = (RefObj *)0;
        }
        p = h->child4;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child4 = (RefObj *)0;
        }
        p = h->child5;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child5 = (RefObj *)0;
        }
        p = h->child6;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child6 = (RefObj *)0;
        }
        fn_80140304(h, 0);
    }
}
#pragma cplusplus reset

void fn_8016EC70(void) {
    return;
}

void fn_8016EC74(void *arg0) {
    M2C_UNK fn_80184C7C(void *, s32, s32, s32);
    M2C_UNK fn_80138808(void *, void *);
    void *temp_r31;
    void *temp_r3;
    void *temp_r4;

    temp_r31 = M2C_FIELD(arg0, void **, 0x18);
    temp_r3 = M2C_FIELD(lbl_802EF4C8, void **, 0);
    if (temp_r3 != NULL) {
        fn_80184C7C(temp_r3, 0, 4, 0);
    }
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x44);
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, void **, 0x3C);
        if (temp_r4 != NULL) {
            fn_80138808(temp_r3, temp_r4);
        }
    }
}

void fn_8016ECDC(void) {
    M2C_UNK fn_8003BE50(void *);
    register void *temp_r31;
    void *temp_r30;
    u8 fn_80091D74(void *);

    temp_r30 = M2C_FIELD(&lbl_802EF4C8, void **, 0);
    temp_r31 = M2C_FIELD(&lbl_802EF4C8, void **, 4);
    if ((temp_r30 != NULL) && (M2C_FIELD((unsigned)temp_r30, s32 *, 0x1A0) & 0x800000) && (fn_80091D74(temp_r30) == 0)) {
        fn_8003BE50(temp_r30);
    }
    if ((temp_r31 != NULL) && (M2C_FIELD(temp_r31, s32 *, 0x1A0) & 0x800000) && (fn_80091D74(temp_r31) == 0)) {
        fn_8003BE50(temp_r31);
    }
}

void fn_8016ED6C(s32 arg0) {
    M2C_UNK fn_80183BE4(void *, s32);
    u8 fn_80091D74(void *);
    void *temp_r31;
    void *temp_r30;

    temp_r30 = M2C_FIELD(&lbl_802EF4C8, void **, 0);
    temp_r31 = M2C_FIELD(&lbl_802EF4C8, void **, 4);
    if ((temp_r30 != NULL) && (M2C_FIELD(temp_r30, s32 *, 0x1A0) & 0x800000) && (fn_80091D74(temp_r30) == 0)) {
        fn_80183BE4(temp_r30, arg0);
    }
    if ((temp_r31 != NULL) && (M2C_FIELD(temp_r31, s32 *, 0x1A0) & 0x800000) && (fn_80091D74(temp_r31) == 0)) {
        fn_80183BE4(temp_r31, arg0);
    }
}

void fn_8016EE14(void *arg0) {
    M2C_UNK fn_80184C7C(void *, s32, s32, s32);
    M2C_UNK fn_80138808(void *, void *);
    void *temp_r31;
    void *temp_r3;
    void *temp_r4;

    temp_r31 = M2C_FIELD(arg0, void **, 0x18);
    temp_r3 = M2C_FIELD(lbl_802EF4C8, void **, 0);
    if (temp_r3 != NULL) {
        fn_80184C7C(temp_r3, 0, 4, 0);
    }
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x44);
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, void **, 0x3C);
        if (temp_r4 != NULL) {
            fn_80138808(temp_r3, temp_r4);
        }
    }
}

void fn_8016EE7C(void) {
    void fn_8003BE50(void *);
    fn_8003BE50(*(void **)lbl_802EF4C8);
}

void fn_8016EEA8(void *arg0) {
    u8 fn_80105BC0(void *, s32);
    u8 fn_80091D74(void *);
    void fn_8003C15C(void *);
    void fn_8000C070(void *, s32);
    void fn_80183BE4(void *, void *);
    extern u32 lbl_802EF4C8[];
    void *obj;
    u8 flags;

    flags = 0;
    obj = (void *)lbl_802EF4C8[0];
    if (fn_80105BC0((u8 *)obj + 0x1BC, 9) != 0) {
        flags |= 1;
    }
    if (fn_80091D74(obj) != 0) {
        flags |= 2;
    }
    switch ((s32)flags) {
    case 3:
        fn_8003C15C(obj);
        fn_8000C070(arg0, 0x35);
        break;
    case 0:
    case 1:
    case 2:
    default:
        fn_80183BE4(obj, arg0);
        break;
    }
}

#pragma cplusplus on
extern "C" void fn_8016EF58(void *arg0) {
    void fn_8013AD70(void *, s32);
    void *fn_8013AC54(void *);
    void fn_80138808(void *, void *);
    void fn_8000C070(void *, u8);
    extern u8 lbl_80330708[];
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
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11(void *) = 0;
    };
    void *inner;

    inner = *(void **)((u8 *)arg0 + 0x40);
    fn_8013AD70(inner, *(s32 *)(lbl_80330708 + 0xB0));
    switch ((s32)*(u8 *)((u8 *)arg0 + 0x65)) {
    case 0xB:
        ((Obj *)*(void **)((u8 *)arg0 + 0x50))->v11(fn_8013AC54(inner));
        break;
    default:
        ((Obj *)*(void **)((u8 *)arg0 + 0x4C))->v11(fn_8013AC54(inner));
        fn_80138808(*(void **)((u8 *)arg0 + 0x44), fn_8013AC54(inner));
        break;
    }
    fn_8000C070(arg0, *(u8 *)((u8 *)arg0 + 0x65));
}
extern "C" void fn_8016F014(void *arg0) {
    void fn_8013AD70(void *, s32);
    void *fn_8013AC54(void *);
    void fn_80138808(void *, void *);
    extern u8 lbl_80330708[];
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
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11(void *) = 0;
    };
    void *inner;

    inner = *(void **)((u8 *)arg0 + 0x40);
    fn_8013AD70(inner, *(s32 *)(lbl_80330708 + 0xAC));
    switch ((s32)*(u8 *)((u8 *)arg0 + 0x65)) {
    case 0xB:
        ((Obj *)*(void **)((u8 *)arg0 + 0x50))->v11(fn_8013AC54(inner));
        break;
    default:
        ((Obj *)*(void **)((u8 *)arg0 + 0x4C))->v11(fn_8013AC54(inner));
        fn_80138808(*(void **)((u8 *)arg0 + 0x44), fn_8013AC54(inner));
        break;
    }
}
#pragma cplusplus reset

void fn_8016F0C4(void *arg0) {
    M2C_UNK fn_8000C070(void *, u8);
    fn_8000C070(arg0, *(u8 *)((char *)arg0 + 0x65));
}

void fn_8016F0E8(void *arg0) {
    void fn_8000C5E0(void *);
    void fn_80023FF4(void *);
    register void *temp_r3;
    void *temp_r31;
    s32 temp_r30_2;
    s32 temp_r30;

    fn_8000A3F8(M2C_FIELD(arg0, void **, 0x5C));
    fn_8000C5E0(M2C_FIELD(arg0, void **, 0x5C));
    temp_r3 = M2C_FIELD(arg0, void **, 0x5C);
    temp_r30 = M2C_FIELD(temp_r3, s8 *, 0x62);
    fn_80023FF4(temp_r3);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), s8 *, 0x62) = temp_r30;
    temp_r31 = M2C_FIELD(arg0, void **, 0x60);
    fn_8000A420(temp_r31);
    temp_r30_2 = M2C_FIELD(temp_r31, s8 *, 0x62);
    fn_80023FF4(temp_r31);
    M2C_FIELD(temp_r31, s8 *, 0x62) = temp_r30_2;
    fn_8013FEC0(arg0);
    fn_8013FF00(arg0, fn_8013FF94(arg0, 0x100, 0));
    fn_8000C188(arg0);
}

void fn_8016F194(void *arg0) {
    fn_8000A408(*(s32**)((u8*)arg0 + 0x5C));
    fn_8013FED0(arg0);
    fn_801AE3F8(arg0);
}

void fn_8016F1D4(void *arg0) {
    M2C_UNK fn_8013FF00(void *, s32);
    s32 fn_8013FF94(void *, M2C_UNK, M2C_UNK);
    fn_8000A430(M2C_FIELD(arg0, s32 *, 0x60));
    fn_8013FF00(arg0, fn_8013FF94(arg0, -0x1000, 0));
}

/* Pop a nested UI menu: rebuild the parent list, retreat a step, restore MU blend and portrait, then clear this process. */
void fn_8016F220(void *panel)
{
    void *obj;
    s32 savedFocus;
    
    fn_8000A3F8(M2C_FIELD(panel, void **, 0x5C));
    fn_8000C5E0(M2C_FIELD(panel, void **, 0x5C));
    obj = M2C_FIELD(panel, void **, 0x5C);
    savedFocus = M2C_FIELD(obj, s8 *, 0x62);
    fn_80023FF4(obj);
    M2C_FIELD(M2C_FIELD(panel, void **, 0x5C), s8 *, 0x62) = savedFocus;
    fn_8000A420(M2C_FIELD(panel, s32 *, 0x60));
    fn_8013FEC0(panel);
    fn_8013FF00(panel, fn_8013FF94(panel, 0x100, 0));

    obj = M2C_FIELD(lbl_802EF4C8, void **, 0);
    if (obj != NULL) {
        fn_80184C7C(obj, 0, 4, 0);
    }

    obj = M2C_FIELD(panel, void **, 0x44);
    if (obj != NULL) {
        void *unit = M2C_FIELD(obj, void **, 0x3C);
        if (unit != NULL) {
            fn_80138808(obj, unit);
        }
    }

    fn_8000C188(panel);
}

void fn_8016F2EC(void *arg0) {
    fn_8000A408(*(s32**)((u8*)arg0 + 0x5C));
    fn_8013FED0(arg0);
    fn_80193DD8(arg0);
}

void fn_8016F32C(void *arg0) {
    M2C_UNK fn_8013FF00(void *, s32);
    s32 fn_8013FF94(void *, M2C_UNK, M2C_UNK);
    fn_8000A430(M2C_FIELD(arg0, s32 *, 0x60));
    fn_8013FF00(arg0, fn_8013FF94(arg0, -0x1000, 0));
}

void fn_8016F378(void *arg0) {
    M2C_UNK fn_8000C5E0(void *);
    M2C_UNK fn_80023FF4(void *);
    s32 temp_r31;
    void *temp_r3;

    fn_8000A3F8(M2C_FIELD(arg0, void **, 0x5C));
    fn_8000C5E0(M2C_FIELD(arg0, void **, 0x5C));
    temp_r3 = M2C_FIELD(arg0, void **, 0x5C);
    temp_r31 = M2C_FIELD(temp_r3, s8 *, 0x62);
    fn_80023FF4(temp_r3);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), s8 *, 0x62) = temp_r31;
    fn_8000A420(M2C_FIELD(arg0, s32 *, 0x60));
    fn_8013FEC0(arg0);
    fn_8013FF00(arg0, fn_8013FF94(arg0, 0x100, 0));
    fn_8000C188(arg0);
}

void fn_8016F404(void *arg0) {
    void fn_8000A408(s32);
    void fn_8013FED0(void *);
    void sprintf(void *, void *, ...);
    s32 fn_8000D354(void *);
    void fn_80190C24(void *, s32);
    void *temp_r31;
    s32 temp_r0;

    fn_8000A408(*(s32 *)((u8 *)arg0 + 0x5C));
    fn_8013FED0(arg0);
    temp_r31 = (u8 *)lbl_80278080 + 0x14A;
    sprintf(temp_r31, (u8 *)lbl_80278080 + 0x15A, lbl_80330708[0x10]);
    temp_r0 = fn_8000D354(temp_r31);
    fn_80190C24(arg0, temp_r0);
}

void fn_8016F484(void *arg0) {
    M2C_UNK fn_8013FF00(void *, s32);
    s32 fn_8013FF94(void *, M2C_UNK, M2C_UNK);
    fn_8000A430(M2C_FIELD(arg0, s32 *, 0x60));
    fn_8013FF00(arg0, fn_8013FF94(arg0, -0x1000, 0));
}

void fn_8016F4D0(void *arg0) {
    M2C_UNK fn_8000C5E0(void *);
    M2C_UNK fn_80023FF4(void *);
    s32 temp_r31;
    void *temp_r3;

    fn_8000A3F8(M2C_FIELD(arg0, void **, 0x5C));
    fn_8000C5E0(M2C_FIELD(arg0, void **, 0x5C));
    temp_r3 = M2C_FIELD(arg0, void **, 0x5C);
    temp_r31 = M2C_FIELD(temp_r3, s8 *, 0x62);
    fn_80023FF4(temp_r3);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), s8 *, 0x62) = temp_r31;
    fn_8000A420(M2C_FIELD(arg0, s32 *, 0x60));
    fn_8013FEC0(arg0);
    fn_8013FF00(arg0, fn_8013FF94(arg0, 0x100, 0));
    fn_8000C188(arg0);
}

void fn_8016F55C(void *arg0) {
    void fn_8000A408(void *);
    void fn_8013FED0(void *);
    void sprintf(void *, void *, ...);
    s32 fn_8000D354(void *);
    void fn_80190D9C(void *, s32);
    extern u16 lbl_80278080[];
    extern u8 lbl_80330708[];
    s32 base;
    void *fmt;
    s32 tmp;

    fn_8000A408(*(void **)((u8 *)arg0 + 0x5C));
    fn_8013FED0(arg0);
    base = (s32)lbl_80278080;
    fmt = (void *)(base + 0x16C);
    sprintf(fmt, (void *)(base + 0x17C), lbl_80330708[0x10]);
    tmp = fn_8000D354(fmt);
    fn_80190D9C(arg0, tmp);
}

void fn_8016F5DC(void *arg0) {
    M2C_UNK fn_8013FF00(void *, s32);
    s32 fn_8013FF94(void *, M2C_UNK, M2C_UNK);
    fn_8000A430(M2C_FIELD(arg0, s32 *, 0x60));
    fn_8013FF00(arg0, fn_8013FF94(arg0, -0x1000, 0));
}

void fn_8016F628(void *arg0) {
    s16 fn_80164E78(void *, s32);
    void *temp_r31;
    s32 zero;

    zero = 0;
    temp_r31 = *(void **)((u8 *)arg0 + 0x4C);
    *(u8 *)((u8 *)temp_r31 + 0x48) = zero;
    *(s32 *)((u8 *)temp_r31 + 0x60) = 3;
    *(u8 *)((u8 *)temp_r31 + 0x4B) = zero;
    *(s32 *)((u8 *)temp_r31 + 0x70) = zero;
    *(s32 *)((u8 *)temp_r31 + 0x74) = zero;
    *(s16 *)((u8 *)temp_r31 + 0x4C) = fn_80164E78(temp_r31, 0);
    fn_8013FF00(arg0, temp_r31);
}

#pragma cplusplus on
extern "C" void fn_8016F694(void *arg0) {
    void fn_8000C070(void *, s32);
    s8 fn_80037E00(void *);
    void fn_800951D0(void *, s32);
    void fn_80138808(void *, void *);
    void fn_80164A48(void *);
    s16 fn_80164E78(void *, s16);
    s16 fn_80164FBC(void *, s16);
    void fn_80184C7C(void *, s32, s32, s32);
    void *temp_r29;
    s16 temp_r30;
    s16 var_r3;
    void *temp_r3;
    void *temp_r4;

    temp_r29 = M2C_FIELD(arg0, void **, 0x4C);
    temp_r30 = M2C_FIELD(temp_r29, s16 *, 0x4C);
    fn_80164A48(temp_r29);
    var_r3 = fn_80164FBC(temp_r29, temp_r30);
    if (var_r3 < 0) {
        var_r3 = fn_80164E78(temp_r29, temp_r30);
    }
    if (var_r3 >= 0) {
        M2C_FIELD(temp_r29, s16 *, 0x4C) = var_r3;
        fn_8000C070(arg0, 0x2B);
        return;
    }
    if ((s8) fn_80037E00(M2C_FIELD(lbl_802EF4C8, void **, 0)) < 0) {
        fn_800951D0(M2C_FIELD(lbl_802EF4C8, void **, 0), -1);
    }
    if (M2C_FIELD(lbl_802EF4C8, void **, 0) != NULL) {
        fn_80184C7C(M2C_FIELD(lbl_802EF4C8, void **, 0), 0, 4, 0);
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0x44);
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, void **, 0x3C);
        if (temp_r4 != NULL) {
            fn_80138808(temp_r3, temp_r4);
        }
    }
    fn_8000C070(arg0, 0x2C);
}
#pragma cplusplus reset
void fn_8016F790(void *proc) {
    /* Confirm discarding the inventory cursor item, or cancel back to the prior UI state. */
    void fn_8000C070(void *, s32);
    void fn_8000CAA0(void *, void *);
    void *fn_8001CB64(void *);
    void fn_8001D580(void *);
    s32 fn_80164BB0(void *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, s32);
    typedef struct { u8 hi : 1; u8 lo : 7; } Bit7;
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    extern u8 lbl_80294AE8[];
    void *cursor;
    void *item;
    void *flags;
    u32 widget;
    s16 slot;

    switch ((s32)((u8 *)lbl_802EF4C8)[8]) {
    case 0x81:
        cursor = M2C_FIELD(proc, void **, 0x4C);
        item = (void *)fn_80164BB0(cursor);
        if (item != NULL) {
            ((u8 *)lbl_802EF4C8)[8] = 5;
            lbl_802EF4C8[1] = lbl_802EF4C8[0];
            slot = M2C_FIELD(cursor, s16 *, 0x4C);
            ((u8 *)lbl_802EF4C8)[0xA] = (u8)slot;
            if ((((u8 *)item)[5] >> 7) & 1) {
                flags = fn_8001CB64(item);
                if ((*(long long *)flags & 0x100000000LL) != 0
                    && (*(s32 *)((u8 *)*(void **)lbl_802EF4C8 + 0x1A0) & 0x800000)) {
                    ((Bit7 *)((u8 *)item + 5))->hi = 0;
                    fn_8000CAA0(lbl_80294AE8, proc);
                }
            }
            fn_8001D580(item);
        }
        break;
    case 0x80:
        fn_8000C070(proc, 0x2B);
        break;
    }
    widget = fn_8013FF94(proc, -0x1000, 0);
    if (widget != 0) {
        fn_801658DC(widget, (s32)((u8 *)lbl_80278080 + 0x18E));
    }
}

#pragma cplusplus on
extern "C" void fn_8016F8CC(void *arg0) {
    /* Handle map-cursor pad input: A act/help, Y unit info, B cancel. */
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    void *fn_8000CAA0(void *, void *);
    u32 *fn_8001CB64(u32);
    void fn_8013FDA0(void *);
    void *fn_8013BE3C(void *);
    void fn_80024398(void *, void *, s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801658DC(void *, void *);
    s8 fn_80037E00(u32);
    void fn_800951D0(u32, s32);
    void fn_80184C7C(u32, s32, s32, s32);
    void fn_80138808(void *, void *);
    extern u32 lbl_802EF4C8[];
    void fn_801475FC(void *, s32);
    u32 fn_80164BB0(void *);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, u32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016746C(void *, void *, u32, f32, f32);
    extern u16 lbl_80278080[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;
    extern u8 lbl_80294580[];

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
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
        virtual void v9() = 0;
        virtual Vec2s v10() = 0;
    };

    void *cursorWidget;
    u32 unit;
    void *self;
    register int btn;
    register u8 gate;
    register int flags;
    u32 *bits;
    void *obj;
    u32 sp1C;
    u32 sp18;
    u32 sp14;

    self = arg0;
    cursorWidget = *(void **)((u8 *)arg0 + 0x4C);
    unit = fn_80164BB0(cursorWidget);
    fn_8013FDA0(arg0);
    if (unit != fn_80164BB0(cursorWidget)) {
        unit = fn_80164BB0(cursorWidget);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            if (unit != 0) {
                *(Vec2s *)&sp1C = ((Obj *)cursorWidget)->v10();
                fn_80166DD0(lbl_80330D68, unit, (f32)*(s16 *)&sp1C, (f32)*((s16 *)&sp1C + 1));
            } else {
                fn_801673D0(lbl_80330D68);
            }
        }
    }
    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && unit != 0 && fn_80166D8C(lbl_80330D68) == 0) {
            bits = fn_8001CB64(unit);
            if ((*(u64 *)bits & 0x20000000000ULL) != 0 || (*(u64 *)fn_8001CB64(unit) & 0x200ULL) != 0) {
                *(Vec2s *)&sp18 = ((Obj *)cursorWidget)->v10();
                obj = fn_8000CAA0(lbl_80294580, self);
                *(f32 *)((u8 *)obj + 0x30) = (f32)*(s16 *)&sp18;
                *(f32 *)((u8 *)obj + 0x34) = (f32)*((s16 *)&sp18 + 1);
                *(void **)((u8 *)obj + 0x54) = (u8 *)lbl_80278080 + 0x1A7;
            } else {
                obj = fn_8013BE3C((u8 *)lbl_80278080 + 0x1B4);
                *(u8 *)((u8 *)obj + 0x24) = 1;
                fn_80024398(obj, self, 0);
                obj = fn_8013FF94(self, -0x1000, 0);
                if (obj)
                    fn_801658DC(obj, (u8 *)lbl_80278080 + 0x1CA);
                fn_8000C188(self);
                fn_801475FC((u8 *)lbl_80278080 + 0x1DD, 0x64);
            }
        } else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0 && unit != 0) {
            *(Vec2s *)&sp14 = ((Obj *)cursorWidget)->v10();
            fn_8016746C(lbl_80330D68, self, unit, (f32)*(s16 *)&sp14, (f32)*((s16 *)&sp14 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            if (fn_80037E00(lbl_802EF4C8[0]) < 0)
                fn_800951D0(lbl_802EF4C8[0], -1);
            if (lbl_802EF4C8[0])
                fn_80184C7C(lbl_802EF4C8[0], 0, 4, 0);
            obj = *(void **)((u8 *)self + 0x44);
            if (obj && *(void **)((u8 *)obj + 0x3C))
                fn_80138808(obj, *(void **)((u8 *)obj + 0x3C));
            fn_8000C070(self, 0x2C);
            fn_801475FC((u8 *)lbl_80278080 + 0x1ed, 0x64);
        }
    }
}

extern "C" void fn_8016FD08(void *arg0) {
    s16 fn_80164E78(void *, s32, s32);
    void fn_8013FF00(void *, void *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, s32);
    void fn_8016FDA4(void);
    extern u32 lbl_802EF4C8[];
    extern u16 lbl_80278080[];
    void *obj;
    u32 ret;
    s32 val;

    obj = *(void **)((u8 *)arg0 + 0x4C);
    *(u8 *)((u8 *)obj + 0x48) = 1;
    val = lbl_802EF4C8[0];
    *(void **)((u8 *)obj + 0x70) = (void *)fn_8016FDA4;
    *(s32 *)((u8 *)obj + 0x74) = val;
    *(s16 *)((u8 *)obj + 0x4C) = fn_80164E78(obj, 0, val);
    fn_8013FF00(arg0, obj);
    ret = fn_8013FF94(arg0, -0x1000, 0);
    if (ret != 0) {
        fn_801658DC(ret, (s32)((u8 *)lbl_80278080 + 0x18E));
    }
}

extern "C" u8 fn_8016FDA4(u32 *arg0) {
    u64 *fn_8001CB64(void *);
    s32 var_r31;
    u64 *bits;
    s64 zero;

    if (arg0 == NULL || *arg0 == 0U) {
        return 0U;
    }
    var_r31 = 0;
    bits = fn_8001CB64(arg0);
    zero = 0;
    if ((*(s64 *)bits & 0x20000000000LL) == zero) {
        bits = fn_8001CB64(arg0);
        zero = 0;
        if ((*(s64 *)bits & 0x200LL) == zero) {
            var_r31 = 1;
        }
    }
    return (u8)var_r31;
}

#pragma cplusplus reset

void fn_8016FE5C(void) {
    return;
}

void fn_8016FE60(void *panel) {
    /* Refresh the sub-menu, bring the stored child to front, set caption, and refresh MU/portrait. */
    void fn_8000A420(void *);
    void fn_80023FF4(void *);
    void fn_8000C5E0(void *);
    void fn_8013FF00(void *, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(s32, s32);
    void fn_80184C7C(void *, s32, s32, s32);
    void fn_80138808(void *, void *);
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *obj;
    s32 saved;
    void *unit;
    void *portrait;
    u32 caption;

    obj = M2C_FIELD(panel, void **, 0x5C);
    fn_8000A420(obj);
    saved = M2C_FIELD(obj, s8 *, 0x62);
    fn_80023FF4(obj);
    M2C_FIELD(obj, s8 *, 0x62) = saved;
    fn_8000C5E0(M2C_FIELD(panel, void **, 0x5C));
    fn_8013FF00(panel, M2C_FIELD(panel, s32 *, 0x40));
    caption = fn_8013FF94(panel, -0x1000, 0);
    if (caption != 0) {
        fn_801658DC(caption, (s32)((u8 *)lbl_80278080 + 0x1FD));
    }
    unit = M2C_FIELD(lbl_802EF4C8, void **, 0);
    if (unit != NULL) {
        fn_80184C7C(unit, 0, 4, 0);
    }
    portrait = M2C_FIELD(panel, void **, 0x44);
    if (portrait != NULL) {
        unit = M2C_FIELD(portrait, void **, 0x3C);
        if (unit != NULL) {
            fn_80138808(portrait, unit);
        }
    }
}

#pragma use_lmw_stmw on
void fn_8016FF34(void *arg0) {
    void *fn_8000CAA0(void *, void *);
    void *fn_8001CB64(void *);
    void fn_8001D580(void *);
    u32 *fn_80037BD0(void *, s32);
    u8 fn_800C3C1C(void *, void *);
    s16 fn_800C3D48(void *);
    void fn_80164A48(void *);
    s16 fn_80164E78(void *, s32);
    extern u8 lbl_80294B10[];
    extern u32 lbl_802EF4C8[];
    extern u8 lbl_803200AC[];
    void *base;
    void *obj;
    s8 i;
    u32 *slot;
    void *temp;

    i = 0;
    obj = *(void **)((u8 *)arg0 + 0x4C);
    base = (void *)lbl_802EF4C8[0];
    while (i < 8) {
        slot = fn_80037BD0(base, i);
        if (*slot != 0) {
            temp = fn_8001CB64(slot);
            if ((*(u64 *)temp & 0x200ULL) == 0) {
                if ((s16)fn_800C3D48(lbl_803200AC) >= 0) {
                    if (fn_800C3C1C(lbl_803200AC, slot) != 0) {
                        fn_8001D580(slot);
                    }
                } else {
                    break;
                }
            }
        }
        i += 1;
    }
    fn_80164A48(obj);
    *(s16 *)((u8 *)obj + 0x4C) = fn_80164E78(obj, 0);
    lbl_802EF4C8[1] = 0;
    fn_8000CAA0(lbl_80294B10, arg0);
}
#pragma use_lmw_stmw reset
void fn_80170034(void *arg0) {
    M2C_UNK fn_8000A430(s32);
    fn_8000A430(M2C_FIELD(arg0, s32 *, 0x5C));
}

#pragma cplusplus on
extern "C" void fn_80170058(void *panel) {
    /* Re-enable the info panel, slide the unit list back on, slide the item list off and release it, then remove widget 0x109. */
    void fn_801400F4(void *, void *);
    void fn_8014027C(void *, void *, s16 *, s32);
    void fn_80140258(void *, void *, s16 *, s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_8014004C(void *, void *);
    void fn_80109020(void *);
    extern u16 lbl_80278080[];

    struct RefObj {
        virtual void destroy(s32);
        s32 refCount;
    };

    void *infoPanel;
    void *unitList;
    RefObj *itemList;
    void *widget;
    s16 listPos[2];
    s16 slidePos[2];
    s16 savedY;
    s32 refs;

    infoPanel = *(void **)((u8 *)panel + 0x4C);
    *((u8 *)infoPanel + 0x78) = 1;
    *((u8 *)infoPanel + 0x4A) = 0;
    unitList = *(void **)((u8 *)panel + 0x40);
    fn_801400F4(panel, unitList);
    listPos[0] = *(s16 *)((u8 *)unitList + 0xA);
    listPos[1] = 0x10;
    fn_8014027C(panel, unitList, listPos, 0);

    itemList = *(RefObj **)((u8 *)panel + 0x54);
    savedY = *(s16 *)((u8 *)itemList + 0xC);
    slidePos[0] = 0x260;
    slidePos[1] = savedY;
    fn_80140258(panel, itemList, slidePos, 1);

    itemList = *(RefObj **)((u8 *)panel + 0x54);
    if (itemList != NULL) {
        refs = itemList->refCount - 1;
        itemList->refCount = refs;
        if (refs == 0 && itemList != NULL) {
            itemList->destroy(1);
        }
        *(RefObj **)((u8 *)panel + 0x54) = (RefObj *)0;
    }
    widget = fn_8013FF94(panel, 0x109, 0);
    fn_8014004C(panel, widget);
    fn_80109020((u8 *)lbl_80278080 + 0x210);
}

extern "C" void fn_80170160(void *arg0) {
    s8 fn_80037E00(void *);
    void fn_800951D0(void *, s32);
    void fn_80184C7C(void *, s32, s32, s32);
    void fn_80138808(void *, void *);
    s16 fn_80164E78(void *, s32);
    extern u32 lbl_802EF4C8[];
    void *temp_r31;
    void *temp_r3;
    void *temp_r4;

    temp_r31 = arg0;
    if ((s8)fn_80037E00((void *)lbl_802EF4C8[0]) < 0) {
        fn_800951D0((void *)lbl_802EF4C8[0], -1);
    }
    temp_r3 = (void *)lbl_802EF4C8[0];
    if (temp_r3 != NULL) {
        fn_80184C7C(temp_r3, 0, 4, 0);
    }
    temp_r3 = *(void **)((u8 *)temp_r31 + 0x44);
    if (temp_r3 != NULL) {
        temp_r4 = *(void **)((u8 *)temp_r3 + 0x3C);
        if (temp_r4 != NULL) {
            fn_80138808(temp_r3, temp_r4);
        }
    }
    temp_r31 = *(void **)((u8 *)temp_r31 + 0x4C);
    *(u8 *)((u8 *)temp_r31 + 0x48) = 0;
    *(s32 *)((u8 *)temp_r31 + 0x60) = 3;
    *(u8 *)((u8 *)temp_r31 + 0x4B) = 0;
    *(s16 *)((u8 *)temp_r31 + 0x4C) = fn_80164E78(temp_r31, 0);
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8017021C(void *arg0) {
    s32 fn_80164BB0(void *);
    s32 fn_800C3D48(void *);
    u8 fn_800C3C1C(void *, s32);
    void *fn_8000CAA0(void *, void *);
    void fn_801475FC(void *, s32);
    void fn_801439F0(void *, void *, s32);
    void fn_80143570(void *);
    s16 fn_801435E0(void *, void *);
    void fn_80143E0C(void *, s16);
    void fn_8001D580(s32);
    void fn_80164A48(void *);
    s16 fn_80164FBC(void *, s16);
    s16 fn_80164E78(void *, s16);
    void fn_8000C070(void *, s32);
    extern u8 lbl_803200AC[];
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    extern u8 lbl_80294B10[];

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
    };
    struct CursorObj {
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
        virtual Vec2s v10() = 0;
    };
    struct ListObj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9(s32) = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual s32 v12(void *) = 0;
    };

    s32 item;
    s32 emptyIdx;
    void *self;
    void *list;
    void *cursor;
    void *popup;
    u32 pos;
    s16 next;

    self = arg0;
    cursor = *(void **)((u8 *)arg0 + 0x4C);
    list = *(void **)((u8 *)arg0 + 0x54);
    item = fn_80164BB0(cursor);
    emptyIdx = (s16)fn_800C3D48(lbl_803200AC);
    if (fn_800C3C1C(lbl_803200AC, item) == 0) {
        *(Vec2s *)&pos = ((CursorObj *)cursor)->v10();
        popup = fn_8000CAA0(lbl_80294580, self);
        *(f32 *)((u8 *)popup + 0x30) = (f32)*(s16 *)&pos;
        *(f32 *)((u8 *)popup + 0x34) = (f32)*((s16 *)&pos + 1);
        *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x224;
        return;
    }
    fn_801475FC((u8 *)lbl_80278080 + 0x1dd, 0x64);
    emptyIdx = (s32)(lbl_803200AC + (emptyIdx << 3));
    fn_801439F0(list, (void *)emptyIdx, 0);
    fn_80143570(list);
    ((ListObj *)list)->v9(((ListObj *)list)->v12((void *)emptyIdx));
    fn_80143E0C(list, fn_801435E0(list, (void *)emptyIdx));
    fn_8001D580(item);
    fn_80164A48(cursor);
    lbl_802EF4C8[1] = 0;
    fn_8000CAA0(lbl_80294B10, self);
    next = fn_80164FBC(cursor, *(s16 *)((u8 *)cursor + 0x4C));
    if (next < 0) {
        next = fn_80164E78(cursor, *(s16 *)((u8 *)cursor + 0x4C));
    }
    if (next >= 0) {
        *(s16 *)((u8 *)cursor + 0x4C) = next;
    } else {
        fn_8000C070(self, 0x27);
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
/* Tick map-cursor unit-info: follow the hovered unit and handle A/B/X popup input. */
extern "C" void fn_801703FC(void *proc) {
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    void *fn_8000CAA0(void *, void *);
    u32 *fn_8001CB64(u32);
    void fn_8013FDA0(void *);
    void fn_801475FC(void *, s32);
    u32 fn_80164BB0(void *);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, u32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016746C(void *, void *, u32, f32, f32);
    extern u16 lbl_80278080[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;
    extern u8 lbl_80294580[];

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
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
        virtual void v9() = 0;
        virtual Vec2s v10() = 0;
    };

    void *cursor;
    u32 unit;
    void *self;
    register int btn;
    register u8 gate;
    register int flags;
    u32 *bits;
    void *child;
    u32 sp1C;
    u32 sp18;
    u32 sp14;

    self = proc;
    cursor = *(void **)((u8 *)proc + 0x4C);
    unit = fn_80164BB0(cursor);
    fn_8013FDA0(proc);
    if (unit != fn_80164BB0(cursor)) {
        unit = fn_80164BB0(cursor);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            if (unit != 0) {
                *(Vec2s *)&sp1C = ((Obj *)cursor)->v10();
                fn_80166DD0(lbl_80330D68, unit, (f32)*(s16 *)&sp1C, (f32)*((s16 *)&sp1C + 1));
            } else {
                fn_801673D0(lbl_80330D68);
            }
        }
    }
    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && unit != 0 && fn_80166D8C(lbl_80330D68) == 0) {
            bits = fn_8001CB64(unit);
            if ((*(u64 *)bits & 0x200ULL) != 0) {
                *(Vec2s *)&sp18 = ((Obj *)cursor)->v10();
                child = fn_8000CAA0(lbl_80294580, self);
                *(f32 *)((u8 *)child + 0x30) = (f32)*(s16 *)&sp18;
                *(f32 *)((u8 *)child + 0x34) = (f32)*((s16 *)&sp18 + 1);
                *(void **)((u8 *)child + 0x54) = (u8 *)lbl_80278080 + 0x236;
            } else {
                fn_8000C188(self);
            }
        } else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0 && unit != 0) {
            *(Vec2s *)&sp14 = ((Obj *)cursor)->v10();
            fn_8016746C(lbl_80330D68, self, unit, (f32)*(s16 *)&sp14, (f32)*((s16 *)&sp14 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            fn_8000C070(self, 0x27);
            fn_801475FC((u8 *)lbl_80278080 + 0x1ed, 0x64);
        }
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

void fn_8017073C(void *arg0) {
    M2C_UNK fn_8013FF00(void *, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(s32, s32);
    extern u16 lbl_80278080[];
    u32 ret;

    fn_8013FF00(arg0, M2C_FIELD(arg0, s32 *, 0x4C));
    ret = fn_8013FF94(arg0, -0x1000, 0);
    if (ret != 0) {
        fn_801658DC(ret, (s32)((u8 *)lbl_80278080 + 0x248));
    }
}

void fn_80170794(void *arg0) {
    s16 fn_80164E78(void *, s32);
    void *temp_r31;

    temp_r31 = M2C_FIELD(arg0, void **, 0x4C);
    M2C_FIELD(temp_r31, s8 *, 0x48) = 1;
    M2C_FIELD(temp_r31, s16 *, 0x4C) = fn_80164E78(temp_r31, 0);
}

void fn_801707D4(void *arg0) {
    s8 fn_80037E00(void *);
    void fn_800951D0(void *, s32);
    void fn_80184C7C(void *, s32, s32, s32);
    void fn_80138808(void *, void *);
    s16 fn_80164E78(void *, s32);
    extern u32 lbl_802EF4C8[];
    void *self;
    void *temp;
    void *temp2;

    self = arg0;
    if ((s8)fn_80037E00((void *)lbl_802EF4C8[0]) < 0) {
        fn_800951D0((void *)lbl_802EF4C8[0], -1);
    }
    temp = (void *)lbl_802EF4C8[0];
    if (temp != NULL) {
        fn_80184C7C(temp, 0, 4, 0);
    }
    temp = *(void **)((u8 *)self + 0x44);
    if (temp != NULL) {
        temp2 = *(void **)((u8 *)temp + 0x3C);
        if (temp2 != NULL) {
            fn_80138808(temp, temp2);
        }
    }
    temp = *(void **)((u8 *)self + 0x54);
    *(u8 *)((u8 *)temp + 0x4C) = 0;
    self = *(void **)((u8 *)self + 0x4C);
    *(s32 *)((u8 *)self + 0x60) = 3;
    *(u8 *)((u8 *)self + 0x4B) = 0;
    *(s16 *)((u8 *)self + 0x4C) = fn_80164E78(self, 0);
}

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80170894(void *arg0) {
    /* Copy the selected list item into a free unit inventory slot, or show a full-inventory popup. */
    s32 *fn_80143A84(void *);
    u32 *fn_8001CB64(s32);
    s32 fn_80164D24(void *);
    s32 fn_80164CAC(void *);
    void *fn_8000CAA0(void *, void *);
    void fn_801475FC(void *, s32);
    s32 fn_80164A24(void *, s16);
    void fn_8001C4FC(s32, s32);
    void fn_80164A48(void *);
    void fn_801436AC(void *, s32);
    void fn_80143C9C(void *);
    void fn_8001D580(s32);
    s16 fn_80164FBC(void *, s16);
    s16 fn_80164E78(void *, s16);
    void fn_8000C070(void *, s32);
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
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
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual Vec2s v13() = 0;
    };

    void *self;
    void *list;
    void *inv;
    s32 item;
    s32 slot;
    u32 *flags;
    void *popup;
    u32 posLow;
    u32 posHigh;
    s16 next;

    self = arg0;
    list = *(void **)((u8 *)arg0 + 0x54);
    inv = *(void **)((u8 *)arg0 + 0x4c);
    item = *fn_80143A84(list);
    flags = fn_8001CB64(item);
    if ((*(u64 *)flags & 5ULL) != 0) {
        slot = fn_80164D24(inv);
        if (!(*(u32 *)((u8 *)inv + 0x60) & 1) || ((s16)slot < 0)) {
            *(Vec2s *)&posLow = ((Obj *)list)->v13();
            popup = fn_8000CAA0(lbl_80294580, self);
            *(f32 *)((u8 *)popup + 0x30) = (f32)*(s16 *)&posLow;
            *(f32 *)((u8 *)popup + 0x34) = (f32)*((s16 *)&posLow + 1);
            *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x260;
            return;
        }
    } else {
        slot = fn_80164CAC(inv);
        if (!(*(u32 *)((u8 *)inv + 0x60) & 2) || ((s16)slot < 0)) {
            *(Vec2s *)&posHigh = ((Obj *)list)->v13();
            popup = fn_8000CAA0(lbl_80294580, self);
            *(f32 *)((u8 *)popup + 0x30) = (f32)*(s16 *)&posHigh;
            *(f32 *)((u8 *)popup + 0x34) = (f32)*((s16 *)&posHigh + 1);
            *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x260;
            return;
        }
    }
    fn_801475FC((u8 *)lbl_80278080 + 0x1dd, 0x64);
    fn_8001C4FC(fn_80164A24(inv, (s16)slot), item);
    fn_80164A48(inv);
    fn_801436AC(list, item);
    fn_80143C9C(list);
    fn_8001D580(item);
    next = fn_80164FBC(inv, *(s16 *)((u8 *)inv + 0x4c));
    if (next < 0) {
        next = fn_80164E78(inv, *(s16 *)((u8 *)inv + 0x4c));
    }
    if (next >= 0) {
        *(s16 *)((u8 *)inv + 0x4c) = next;
    } else {
        fn_8000C070(self, 0x24);
    }
}

#pragma use_lmw_stmw on
#pragma cplusplus on
/* Handle unit-list pad input: help text, unit-info popup, confirm/cancel, and back. */
extern "C" void fn_80170AD0(void *panel) {
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    void fn_8013FDA0(void *);
    u32 fn_8013FF94(void *, s32, s32);
    s32 *fn_80143A84(void *);
    void fn_801475FC(void *, s32);
    void fn_801658DC(u32, void *);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, s32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016746C(void *, void *, s32, f32, f32);
    extern u16 lbl_80278080[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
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
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual Vec2s v13() = 0;
    };

    void *listWidget;
    s32 *selected;
    void *self;
    register int pressed;
    register u8 blocked;
    register int inputFlags;
    u32 helpWidget;
    u32 posA;
    u32 posB;

    self = panel;
    listWidget = *(void **)((u8 *)panel + 0x54);
    selected = fn_80143A84(listWidget);
    if (selected != NULL) {
        helpWidget = fn_8013FF94(panel, -0x1000, 0);
        if (helpWidget != 0) {
            fn_801658DC(helpWidget, (u8 *)lbl_80278080 + 0x272);
        }
    } else {
        helpWidget = fn_8013FF94(panel, -0x1000, 0);
        if (helpWidget != 0) {
            fn_801658DC(helpWidget, (u8 *)lbl_80278080 + 0x28a);
        }
    }
    fn_8013FDA0(panel);
    if (selected != fn_80143A84(listWidget)) {
        selected = fn_80143A84(listWidget);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            if (selected != NULL) {
                *(Vec2s *)&posA = ((Obj *)listWidget)->v13();
                fn_80166DD0(lbl_80330D68, *selected, (f32)*(s16 *)&posA, (f32)*((s16 *)&posA + 1));
            } else {
                fn_801673D0(lbl_80330D68);
            }
        }
    }
    inputFlags = lbl_80367110;
    blocked = 0;
    if ((inputFlags & 0x10) && !(inputFlags & 0x20)) {
        blocked = 1;
    }
    if (!blocked) {
        pressed = *(s32 *)((u8 *)lbl_80367240 + 4);
        pressed = pressed & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ pressed);
        if ((pressed & 0x100) && selected != NULL && fn_80166D8C(lbl_80330D68) == 0) {
            fn_8000C188(self);
        } else if ((pressed & 0x800) && fn_80166D8C(lbl_80330D68) == 0 && selected != NULL) {
            *(Vec2s *)&posB = ((Obj *)listWidget)->v13();
            fn_8016746C(lbl_80330D68, self, *selected, (f32)*(s16 *)&posB, (f32)*((s16 *)&posB + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((pressed & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((pressed & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            fn_8000C070(self, 0x24);
            fn_801475FC((u8 *)lbl_80278080 + 0x1ed, 0x64);
        }
    }
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_80170DB0(void *arg0) {
    void fn_8013FF00(void *, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(s32, s32);
    extern u16 lbl_80278080[];
    u32 ret;

    fn_8013FF00(arg0, *(s32 *)((u8 *)arg0 + 0x54));
    ret = fn_8013FF94(arg0, -0x1000, 0);
    if (ret != 0) {
        fn_801658DC(ret, (s32)((u8 *)lbl_80278080 + 0x272));
    }
}

void fn_80170E08(void *arg0) {
    u8 *p = *(u8 **)((u8 *)arg0 + 0x54);
    p[0x4c] = 1;
}

void fn_80170E18(void *arg0) {
    void fn_8000A420(void *);
    void fn_8000C5E0(void *);
    void fn_80023FF4(void *);
    void fn_801658DC(s32, s32);
    u32 fn_8013FF94(void *, s32, s32);
    extern u16 lbl_80278080[];
    void *obj;
    s32 saved;
    void *obj2;
    u32 ret;

    obj = *(void **)((u8 *)arg0 + 0x5C);
    saved = *(s8 *)((u8 *)obj + 0x62);
    fn_80023FF4(obj);
    *(s8 *)((u8 *)obj + 0x62) = saved;
    obj2 = *(void **)((u8 *)arg0 + 0x5C);
    if (!(*(u8 *)((u8 *)obj2 + 0x2C) & 2)) {
        fn_8000C5E0(obj2);
    }
    fn_8000A420(obj2);
    ret = fn_8013FF94(arg0, -0x1000, 0);
    if (ret != 0) {
        fn_801658DC(ret, (s32)((u8 *)lbl_80278080 + 0x2A3));
    }
}

#pragma global_optimizer off
void fn_80170EB0(void *arg0) {
void *fn_800C42D8(u32);
void *fn_80024398(void *,void *,s32);
void *fn_8013FF94(void *,s32,s32);
void fn_801658DC(void *,void *);
extern u8 lbl_8028459C[],lbl_80292090[],lbl_80295320[],lbl_802952D0[],lbl_80295280[],lbl_802845E8[],lbl_802945A0[],lbl_802920E0[],lbl_802951E4[];
extern s8 lbl_80368138,lbl_80368144;
extern void * volatile lbl_8036813C;
extern void *lbl_80368148;
extern f32 lbl_8036AB68;
void *p;
if (!lbl_80368138) {
    lbl_8036813C = lbl_8028459C;
    lbl_8036813C = lbl_80292090;
    lbl_8036813C = lbl_80295320;
    lbl_8036813C = lbl_802952D0;
    lbl_80368138 = 1;
}
if (!lbl_80368144) {
    lbl_80368148 = lbl_80295280;
    lbl_80368144 = 1;
}
p = fn_800C42D8(0x20);
if (p) {
    M2C_FIELD(p, void **, 4) = lbl_802845E8;
    M2C_FIELD(p, void **, 0) = lbl_802945A0;
    M2C_FIELD(p, void **, 4) = lbl_802920E0;
    M2C_FIELD(p, s16 *, 8) = 0x20;
    M2C_FIELD(p, s16 *, 10) = 0x38;
    M2C_FIELD(p, s16 *, 12) = 0x108;
    M2C_FIELD(p, s16 *, 14) = 0x1c;
    M2C_FIELD(p, s16 *, 16) = 0;
    M2C_FIELD(p, s16 *, 18) = 0;
    M2C_FIELD(p, s16 *, 20) = 0;
    M2C_FIELD(p, s16 *, 22) = 0;
    M2C_FIELD(p, f32 *, 24) = 10.0f;
    M2C_FIELD(p, s16 *, 28) = 0x20;
    M2C_FIELD(p, s16 *, 30) = 4;
    M2C_FIELD(p, void **, 4) = lbl_802951E4;
}
M2C_FIELD(p, s16 *, 30) = 0;
M2C_FIELD(arg0, void **, 0x5c) = fn_80024398(p, arg0, 0);
p = fn_8013FF94(arg0, -0x1000, 0);
if (p) {
    fn_801658DC(p, (u8 *)lbl_80278080 + 0x2a3);
}
}
#pragma global_optimizer reset

void fn_80171004(void *arg0)
{
    void *fn_8013FF94(void *, s32, s32);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_8014027C(void *, void *, s16 *, s32);
    void fn_801400F4(void *, void *);
    void *fn_800C42D8(s32);
    void *fn_80179800(void *, s16, s16, s32, s32, s16);
    void *fn_80171218(void *, s32, s32, s32, s32);
    void fn_801439F0(void *, void *, void *);
    void fn_80143570(void *);
    u8 fn_80175924(s32 **, s32);
    void fn_80109180(void *, void *);

    extern u32 lbl_803200AC[];
    extern u32 lbl_802EF4C8[];
    extern u16 lbl_80278080[];

    u8 *self;
    u8 *child;
    u8 *list;
    u8 *obj;
    u8 *slot;
    void *p;
    s32 i;
    s16 pos[2];
    s16 slide[2];
    s16 height;

    self = (u8 *)arg0;

    list = *(u8 **)(self + 0x4C);
    list[0x78] = 0;
    list[0x4A] = 1;

    child = fn_8013FF94(self, 0x100, 0);

    if (child != NULL) {
        height = (s16)(
            *(s16 *)(child + 0x10) -
            *(s16 *)(child + 0xC)
        );

        pos[0] = *(s16 *)(child + 0xA);
        pos[1] = -height;

        fn_80140258(self, child, pos, 0);
    }

    p = fn_800C42D8(0x12C);

    if (p != NULL) {
        p = fn_80179800(
            p,
            0x260,
            0x84,
            0x108,
            0x110,
            0x1F4
        );
    }

    *(void **)(self + 0x54) = p;

    list = *(u8 **)(self + 0x54);

    if (list != NULL) {
        *(s32 *)(list + 4) =
            *(s32 *)(list + 4) + 1;
    }

    list = *(u8 **)(self + 0x54);

    *(s16 *)(list + 8) = 0x105;
    *(s16 *)(list + 0x24) = 8;
    *(s16 *)(list + 0x8A) = 2;
    list[0x4C] = 0;

    i = 0;
    slot = (u8 *)lbl_803200AC;

    do {
        list = *(u8 **)(self + 0x54);

        if (*(u32 *)slot != 0) {
            fn_801439F0(list, slot, NULL);
        }

        i++;
        slot += 8;
    } while (i < 0xC8);

    fn_80143570(*(void **)(self + 0x54));

    list = *(u8 **)(self + 0x54);

    *(u32 *)(list + 0x11C) = 0;
    *(void **)(list + 0x120) = (void *)fn_80175924;
    *(u32 *)(list + 0x124) = lbl_802EF4C8[0];

    ((void (*)(void *))(*(void ***)list)[13])(list);

    fn_801400F4(self, *(void **)(self + 0x54));

    list = *(u8 **)(self + 0x54);

    slide[0] = 0x138;
    slide[1] = *(s16 *)(list + 0xC);

    fn_8014027C(
        self,
        list,
        slide,
        0
    );

    obj = fn_800C42D8(0x40);

    if (obj != NULL) {
        fn_80171218(
            obj,
            0x198,
            0x38,
            0xB8,
            0xBE
        );
    }

    *(s16 *)(obj + 8) = 0x109;
    *(s16 *)(obj + 0x24) = 8;

    fn_801400F4(self, obj);

    fn_80109180(
        (u8 *)lbl_80278080 + 0x210,
        self
    );
}

void *fn_80171218(void *p, s32 x, s32 y, s32 w, s32 style) {
  extern u16 lbl_8028FDB0[];
  extern u16 lbl_80292230[];
  extern u16 lbl_802951B8[];
  extern u16 lbl_8029518C[];
  void *new_var;
  s16 width;
  s16 height;
  s16 *new_var2;
  s8 *new_var3;
  *((void **) (((s8 *) p) + 0)) = lbl_8028FDB0;
  new_var2 = (s16 *) (((s8 *) p) + 12);
  *((s32 *) (((s8 *) p) + 4)) = 0;
  *((void **) (((s8 *) p) + 0)) = lbl_80292230;
  *((s16 *) (((s8 *) p) + 8)) = -1;
  *((s16 *) (((s8 *) p) + 10)) = x;
  *new_var2 = y;
  *((s16 *) (((s8 *) p) + 14)) = ((s16) x) + ((s16) w);
  *((s16 *) (((s8 *) p) + 16)) = ((s16) y) + 44;
  *((s16 *) (((s8 *) p) + 18)) = 0;
  *((s16 *) (((s8 *) p) + 20)) = 0;
  *((s16 *) (((s8 *) p) + 22)) = w;
  *((s16 *) (((s8 *) p) + 24)) = 44;
  *((s16 *) (((s8 *) p) + 26)) = 0;
  *((s16 *) (((s8 *) p) + 28)) = 0;
  *((u8 *) (((s8 *) p) + 30)) = 255;
  *((u8 *) (((s8 *) p) + 31)) = 255;
  *((u8 *) (((s8 *) p) + 32)) = 255;
  *((u8 *) (((s8 *) p) + 33)) = 255;
  *((s16 *) (((s8 *) p) + 34)) = style;
  *((s16 *) (((s8 *) p) + 36)) = 0;
  *((f32 *) (((s8 *) p) + 40)) = 1.0f;
  *((f32 *) (((s8 *) p) + 44)) = 1.0f;
  *((f32 *) (((s8 *) p) + 48)) = 1.0f;
  *((u32 *) (((s8 *) p) + 52)) = 0;
  *((u32 *) (((s8 *) p) + 56)) = 0;
  *((void **) (((s8 *) p) + 0)) = lbl_802951B8;
  *((s16 *) (((s8 *) p) + 0x3c)) = 0;
  *((s16 *) (((s8 *) p) + 0x3e)) = 0;
  height = (*((s16 *) (((s8 *) p) + 0x10))) - (*((s16 *) (((s8 *) p) + 0xc)));
  width = (*((s16 *) (((s8 *) p) + 0xe))) - (*((s16 *) (((s8 *) p) + 0xa)));
  *((s16 *) (((s8 *) p) + 0x12)) = 2;
  new_var3 = ((s8 *) p) + 0x14;
  *((s16 *) new_var3) = 8;
  *((s16 *) (((s8 *) p) + 0x18)) = height - 8;
  *((s16 *) (((s8 *) p) + 0x16)) = width - 2;
  *((void **) (((s8 *) p) + 0)) = lbl_8029518C;
  *((s16 *) (((s8 *) p) + 0x3c)) = 0;
  *((s16 *) (((s8 *) p) + 0x3e)) = 0;
  new_var = p;
  height = (*((s16 *) (((s8 *) new_var) + 0x10))) - (*((s16 *) (((s8 *) new_var) + 0xc)));
  width = (*((s16 *) (((s8 *) new_var) + 0xe))) - (*((s16 *) (((s8 *) new_var) + 0xa)));
  *((s16 *) (((s8 *) p) + 0x12)) = 0;
  *((s16 *) (((s8 *) p) + 0x14)) = 0;
  *((s16 *) (((s8 *) new_var) + 0x16)) = width;
  *((s16 *) (((s8 *) new_var) + 0x18)) = height;
  *((u32 *) (((s8 *) new_var) + 0x34)) |= 0x10;
    return p;
}

#pragma cplusplus on
extern "C" void fn_80171374(void *arg0) {
#pragma opt_common_subs off
    void *fn_800C42D8(s32);
    void *fn_80179F8C(void *, s16, s16, s16, s16, s32);
    void *fn_80179DEC(void *, s16, s16, s32);
    u8 fn_801EAA88(void);
    void fn_8013B064(void *, void *);
    void fn_8013AD70(void *, s32);
    void fn_801400F4(void *, void *);
    void *fn_8013AC54(void *);
    void fn_80138808(void *, void *);
    void fn_8013FF00(void *, void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801378E8(void *, s32);
    void fn_801658DC(void *, void *);
    u8 *fn_8018D900(s32);
    extern void fn_801723A0();
    extern u8 lbl_802CA264[], lbl_8028FDB0[], lbl_80292230[], lbl_80292178[], lbl_80291A3C[], lbl_802919DC[], lbl_80293C84[], lbl_80293C2C[];
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    extern f32 lbl_8036AB6C, lbl_8036AB70, lbl_8036AB78;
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
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11(void *) = 0;
        virtual void v12(s32) = 0;
    };
    void *entry;
    void *p;
    void *hold;
    void *q;
    u8 col[4];
    u8 *color;
    u8 first;
    s32 ctx;

    ctx = lbl_802EF4C8[0];
    p = fn_800C42D8(0xD8);
    if (p) p = fn_80179F8C(p, 0x38, -0x7C, 0x1F0, 0x7C, 0x226);
    M2C_FIELD(arg0, void **, 0x40) = p;
    q = M2C_FIELD(arg0, void **, 0x40);
    if (q) M2C_FIELD(q, s32 *, 4)++;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s16 *, 0x24) = 8;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s16 *, 8) = 0x100;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s16 *, 0x5A) = 0x1C;
    ((Obj *)M2C_FIELD(arg0, void **, 0x40))->v12(3);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s16 *, 0x58) = 3;
    if (!fn_801EAA88()) {
        hold = M2C_FIELD(arg0, void **, 0x40);
        entry = M2C_FIELD(lbl_802CA264, void **, 0);
        while (entry) {
            fn_8013B064(hold, entry);
            entry = M2C_FIELD(entry, void **, 0x184);
        }
    }
    {
        void *entry2;
        void *hold2;
        hold2 = M2C_FIELD(arg0, void **, 0x40);
        entry2 = M2C_FIELD(lbl_802CA264, void **, 0x3C);
        while (entry2) {
            fn_8013B064(hold2, entry2);
            entry2 = M2C_FIELD(entry2, void **, 0x184);
        }
    }
    fn_8013AD70(M2C_FIELD(arg0, void **, 0x40), ctx);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), f32 *, 0x30) = lbl_8036AB78;

    p = fn_800C42D8(0x7C);
    if (p) p = fn_80179DEC(p, 0x20, 0x84, 0x1F4);
    M2C_FIELD(arg0, void **, 0x4C) = p;
    q = M2C_FIELD(arg0, void **, 0x4C);
    if (q) M2C_FIELD(q, s32 *, 4)++;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), s16 *, 0x24) = 8;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), s16 *, 8) = 0x103;
    ((Obj *)M2C_FIELD(arg0, void **, 0x4C))->v11(fn_8013AC54(M2C_FIELD(arg0, void **, 0x40)));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u8 *, 0x48) = 1;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u8 *, 0x78) = 1;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u8 *, 0x4A) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), s32 *, 0x60) = 2;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u8 *, 0x4B) = 1;
    q = M2C_FIELD(arg0, void **, 0x4C);
    M2C_FIELD(q, void **, 0x70) = (void *)&fn_801723A0;
    M2C_FIELD(q, s32 *, 0x74) = ctx;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), s16 *, 0x4C) = *(u8 *)((u8 *)lbl_802EF4C8 + 0x15);
    fn_801400F4(arg0, M2C_FIELD(arg0, void **, 0x4C));

    p = fn_800C42D8(0x50);
    if (p) {
        init_761F8_base(p, 0x130, 0x94, 0x118, 0x40, 0x1FE);
        M2C_FIELD(p, void **, 0) = lbl_80292178;
        M2C_FIELD(p, u8 *, 60) = 0xFF;
        M2C_FIELD(p, u8 *, 61) = 0xFF;
        M2C_FIELD(p, u8 *, 62) = 0xFF;
        M2C_FIELD(p, u8 *, 63) = 0xFF;
        M2C_FIELD(p, s32 *, 0x40) = 0;
        M2C_FIELD(p, s16 *, 0x44) = 0;
        M2C_FIELD(p, s16 *, 0x46) = 0;
        ((Obj *)p)->v8();
    }
    M2C_FIELD(arg0, void **, 0x48) = p;
    q = M2C_FIELD(arg0, void **, 0x48);
    if (q) M2C_FIELD(q, s32 *, 4)++;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), s16 *, 0x24) = 8;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), s16 *, 8) = 0x102;
    q = M2C_FIELD(arg0, void **, 0x48);
    M2C_FIELD(q, u32 *, 0x34) |= 0x10;
    color = fn_8018D900(2);
    first = color[0];
    col[0] = first;
    col[1] = color[1];
    col[2] = color[2];
    col[3] = color[3];
    q = M2C_FIELD(arg0, void **, 0x48);
    if ((u8 *)q + 0x3C != col) {
        M2C_FIELD(q, u8 *, 0x3C) = first;
        M2C_FIELD(q, u8 *, 0x3D) = col[1];
        M2C_FIELD(q, u8 *, 0x3E) = col[2];
        M2C_FIELD(q, u8 *, 0x3F) = col[3];
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), f32 *, 0x2C) = lbl_8036AB70;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), void **, 0x40) = (u8 *)lbl_80278080 + 0x2BB;

    p = fn_800C42D8(0x54);
    if (p) {
        init_761F8_base(p, 0x260, 0x12C, 0x108, 0x55, 0x1F4);
        M2C_FIELD(p, void **, 0) = lbl_80291A3C;
        M2C_FIELD(p, s32 *, 0x3C) = 0;
        M2C_FIELD(p, s32 *, 0x40) = 0x1003C;
        M2C_FIELD(p, s32 *, 0x4C) = 0;
        M2C_FIELD(p, s32 *, 0x50) = 0;
        ((Obj *)p)->v8();
    }
    M2C_FIELD(arg0, void **, 0x44) = p;
    q = M2C_FIELD(arg0, void **, 0x44);
    if (q) M2C_FIELD(q, s32 *, 4)++;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), s16 *, 8) = 0x101;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), s16 *, 0x24) = 8;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), s32 *, 0x4C) = 1;
    q = M2C_FIELD(arg0, void **, 0x44);
    M2C_FIELD(q, u32 *, 0x34) |= 0x10;
    fn_80138808(M2C_FIELD(arg0, void **, 0x44), fn_8013AC54(M2C_FIELD(arg0, void **, 0x40)));

    p = fn_800C42D8(0x4C);
    if (p) {
        init_761F8_base(p, 0x138, 0x6C, 0x108, 0xD0, 0x1F4);
        M2C_FIELD(p, void **, 0) = lbl_802919DC;
        M2C_FIELD(p, s32 *, 0x44) = 0;
        M2C_FIELD(p, u8 *, 0x48) = 1;
        ((Obj *)p)->v8();
    }
    M2C_FIELD(p, s16 *, 8) = 0x107;
    M2C_FIELD(p, u32 *, 0x34) |= 0x10;
    fn_801378E8(p, ctx);
    M2C_FIELD(p, u8 *, 0x48) = 0;
    M2C_FIELD(p, s16 *, 0x24) = 4;
    fn_801400F4(arg0, p);

    p = fn_800C42D8(0x58);
    if (p) {
        init_761F8_base(p, 0, 0x28, 0x260, 0x3A, 0x226);
        M2C_FIELD(p, void **, 0) = lbl_80293C84;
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
        M2C_FIELD(p, void **, 0) = lbl_80293C2C;
    }
    M2C_FIELD(p, s16 *, 8) = 0x106;
    M2C_FIELD(p, u32 *, 0x34) |= 0x10;
    M2C_FIELD(p, s16 *, 0x4E) = 0x140;
    M2C_FIELD(p, u8 *, 0x4C) = 2;
    M2C_FIELD(p, s32 *, 0x48) = 0;
    M2C_FIELD(p, s16 *, 0x24) = 4;
    fn_801400F4(arg0, p);
    fn_801658DC(p, (u8 *)lbl_80278080 + 0x2D2);
    fn_8013FF00(arg0, M2C_FIELD(arg0, void **, 0x4C));
    {
        void *r = fn_8013FF94(arg0, -0x1000, 0);
        if (r) fn_801658DC(r, (u8 *)lbl_80278080 + 0x2E7);
    }
}
#pragma cplusplus reset
#pragma opt_common_subs on

/* Slide the unit list back on, reset the inventory panel, slide detail widget 0x107 off, dismiss 0x106, and raise the inventory. */
void fn_80171B18(void *panel) {
    void fn_801400F4(void *, void *);
    void fn_8014027C(void *, void *, s16 *, s32);
    s16 fn_80164E78(void *, s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_80140210(void *, void *, s32);
    void fn_8013FF00(void *, void *);

    void *unitList;
    void *inv;
    void *child;
    s16 listPos[2];
    s16 slidePos[2];
    s16 savedY;

    unitList = *(void **)((u8 *)panel + 0x40);
    fn_801400F4(panel, unitList);
    listPos[0] = *(s16 *)((u8 *)unitList + 0xA);
    listPos[1] = 0x10;
    fn_8014027C(panel, unitList, listPos, 0);

    inv = *(void **)((u8 *)panel + 0x4C);
    *((u8 *)inv + 0x48) = 0;
    *(s32 *)((u8 *)inv + 0x60) = 3;
    *((u8 *)inv + 0x4B) = 0;
    *((u8 *)inv + 0x4B) = 0;
    *(s32 *)((u8 *)inv + 0x70) = 0;
    *(s32 *)((u8 *)inv + 0x74) = 0;
    *(s16 *)((u8 *)inv + 0x4C) = fn_80164E78(inv, 0);

    child = fn_8013FF94(panel, 0x107, 0);
    savedY = *(s16 *)((u8 *)child + 0xC);
    slidePos[0] = 0x260;
    slidePos[1] = savedY;
    fn_80140258(panel, child, slidePos, 0);

    child = fn_8013FF94(panel, 0x106, 0);
    fn_80140210(panel, child, 0);

    fn_8013FF00(panel, inv);
}

#pragma cplusplus on
extern "C" void fn_80171C0C(void *proc) {
    /* Apply queued UI action, fully heal the unit, refresh inventory and optional portrait. */
    struct Obj {
        virtual void v1() = 0;
        virtual void v0() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11(void *) = 0;
    };
    void fn_80027038(void *);
    s32 fn_8003B2D0(void *);
    void fn_800381EC(void *, s32);
    void fn_80138808(void *, void *);
    void fn_80050C90(void *);
    s16 fn_80164FBC(void *, s16);
    s16 fn_80164E78(void *, s16);
    void fn_8000C070(void *, s32);
    extern u32 lbl_802EF4C8[];
    extern u8 lbl_80330EAC[];

    void *portrait;
    void *self;
    register s16 savedSlot;
    void *unit;
    s8 maxHp;
    void *inv;
    s16 slot;

    self = proc;
    inv = *(void **)((u8 *)self + 0x4C);
    savedSlot = *(s16 *)((u8 *)inv + 0x4C);
    fn_80027038(lbl_802EF4C8);
    unit = (void *)lbl_802EF4C8[0];
    ((Obj *)inv)->v11(unit);
    maxHp = (s8)fn_8003B2D0(unit);
    fn_800381EC(unit, maxHp);
    portrait = *(void **)((u8 *)self + 0x44);
    if (*(u32 *)(lbl_80330EAC + 0xcac) & 0x10) {
        fn_80138808(portrait, unit);
        fn_80050C90(unit);
    }
    slot = fn_80164FBC(inv, savedSlot);
    if (0 > slot) {
        slot = fn_80164E78(inv, savedSlot);
    }
    if (0 <= slot) {
        *(s16 *)((u8 *)inv + 0x4C) = slot;
        fn_8000C070(self, 0x1A);
        return;
    }
    fn_8000C070(self, 0x1C);
}
#pragma cplusplus reset

void fn_80171D04(void *proc) {
    /* Confirm using the inventory cursor item (dispatch action mode 4), or cancel back to the prior UI state. */
    void fn_8000C070(void *, s32);
    void fn_800271C8(void *, void *);
    u32 fn_80164BB0(void *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(s32, s32);
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *cursor;
    s16 slot;
    u32 widget;

    switch ((s32)((u8 *)lbl_802EF4C8)[8]) {
    case 0x81:
        cursor = M2C_FIELD(proc, void **, 0x4C);
        if (fn_80164BB0(cursor) != 0) {
            ((u8 *)lbl_802EF4C8)[8] = 4;
            lbl_802EF4C8[1] = lbl_802EF4C8[0];
            slot = M2C_FIELD(cursor, s16 *, 0x4C);
            ((u8 *)lbl_802EF4C8)[0xA] = (u8)slot;
            ((u8 *)lbl_802EF4C8)[0x15] = (u8)slot;
            fn_800271C8(lbl_802EF4C8, proc);
        }
        break;
    case 0x80:
        fn_8000C070(proc, 0x1A);
        break;
    }
    widget = fn_8013FF94(proc, -0x1000, 0);
    if (widget != 0) {
        fn_801658DC(widget, (s32)((u8 *)lbl_80278080 + 0x2E7));
    }
}

void fn_80171DD0(void *arg0) {
void *fn_8013FF94(void *,s32,s32);
void fn_801658DC(void *,void *);
void *fn_8013BC10(s32,s32);
void fn_80024398(void *,void *,s32);
#pragma cplusplus on
struct Item { virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual void v16()=0;
virtual void v17()=0;
virtual void set2(s32)=0;
virtual void v19()=0;
virtual void set3(s32)=0; };
struct Base { u32 unknown; };
struct Menu: Base { virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual Item *get(s32)=0; };
Menu *menu;
s32 i;
Item *item;
void *child;
fn_801658DC(fn_8013FF94(arg0,0x106,0),(u8 *)lbl_80278080+0x2D2);
menu=(Menu *)fn_8013BC10(0,0);
M2C_FIELD(menu,s16 *,8)=0x198;
M2C_FIELD(menu,s16 *,0xA)=0x38;
M2C_FIELD(menu,u8 *,0x24)=1;
for(i=0;menu->get(i)!=0;i++) {
item=menu->get(i);
item->set2(2);
item->set3(3);
}
fn_80024398(menu,arg0,0);
child=fn_8013FF94(arg0,-0x1000,0);
if(child) fn_801658DC(child,(u8 *)lbl_80278080+0x1CA);
#pragma cplusplus reset
}

#pragma cplusplus on
extern "C" void fn_80171F00(void *arg0) {
    /* Handle map-cursor unit-select pad input: A tip/reject, Y unit info, B cancel. */
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    void *fn_8000CAA0(void *, void *);
    u32 *fn_8001CB64(u32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, void *);
    u8 fn_80091F70(u32, u32);
    extern u32 lbl_802EF4C8[];
    void fn_8013FDA0(void *);
    void fn_801475FC(void *, s32);
    u32 fn_80164BB0(void *);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, u32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016746C(void *, void *, u32, f32, f32);
    extern u16 lbl_80278080[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;
    extern u8 lbl_80294580[];

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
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
        virtual void v9() = 0;
        virtual Vec2s v10() = 0;
    };

    void *cursorWidget;
    u32 textWidget;
    u32 unit;
    void *self;
    register int btn;
    register u8 gate;
    register int flags;
    u32 *bits;
    void *obj;
    u32 sp1C;
    u32 sp18;
    u32 sp14;

    self = arg0;
    cursorWidget = *(void **)((u8 *)arg0 + 0x4C);
    textWidget = fn_8013FF94(arg0, 0x106, 0);
    unit = fn_80164BB0(cursorWidget);
    fn_8013FDA0(arg0);
    if (unit != fn_80164BB0(cursorWidget)) {
        unit = fn_80164BB0(cursorWidget);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            if (unit != 0) {
                *(Vec2s *)&sp1C = ((Obj *)cursorWidget)->v10();
                fn_80166DD0(lbl_80330D68, unit, (f32)*(s16 *)&sp1C, (f32)*((s16 *)&sp1C + 1));
            } else {
                fn_801673D0(lbl_80330D68);
            }
        }
    }
    fn_801658DC(textWidget, (u8 *)lbl_80278080 + 0x2ff);
    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && unit != 0 && fn_80166D8C(lbl_80330D68) == 0) {
            if (fn_80091F70(lbl_802EF4C8[0], *(u32 *)unit) == 0) {
                *(Vec2s *)&sp18 = ((Obj *)cursorWidget)->v10();
                obj = fn_8000CAA0(lbl_80294580, self);
                *(f32 *)((u8 *)obj + 0x30) = (f32)*(s16 *)&sp18;
                *(f32 *)((u8 *)obj + 0x34) = (f32)*((s16 *)&sp18 + 1);
                *(void **)((u8 *)obj + 0x54) = (u8 *)lbl_80278080 + 0x316;
            } else {
                fn_801475FC((u8 *)lbl_80278080 + 0x1dd, 0x64);
                fn_8000C188(self);
            }
        } else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0 && unit != 0) {
            *(Vec2s *)&sp14 = ((Obj *)cursorWidget)->v10();
            fn_8016746C(lbl_80330D68, self, unit, (f32)*(s16 *)&sp14, (f32)*((s16 *)&sp14 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            fn_8000C070(self, 0x1c);
            fn_801475FC((u8 *)lbl_80278080 + 0x1ed, 0x64);
        }
    }
}

extern "C" void fn_80172268(void *arg0) {
#pragma cplusplus off
void *fn_8013FF94(void *,s32,s32);
s16 fn_80164E78(void *,s32,void *);
void fn_8014027C(void *,void *,s16 *,s32);
f32 fn_8013893C(void *);
void fn_80140234(void *,void *,s32);
void fn_801658DC(void *,void *);
void fn_8013FF00(void *,void *);
u8 fn_801723A0(u32 *,s32);
extern f32 lbl_8036AB6C;
s16 pos[2];
void *self;
void *inv;
void *widget;
void *caption;
void *list;
void *unit;
s16 y;
self=arg0;
inv=M2C_FIELD(self,void **,0x4C);
M2C_FIELD(inv,u8 *,0x48)=1;
M2C_FIELD(inv,s32 *,0x60)=2;
M2C_FIELD(inv,u8 *,0x4B)=1;
unit=(void *)lbl_802EF4C8[0];
M2C_FIELD(inv,void **,0x70)=(void *)fn_801723A0;
M2C_FIELD(inv,void **,0x74)=unit;
M2C_FIELD(inv,s16 *,0x4C)=fn_80164E78(inv,0,unit);
list=fn_8013FF94(self,0x107,0);
if(M2C_FIELD(list,s16 *,0xA)>0x138) {
y=M2C_FIELD(list,s16 *,0xC);
pos[0]=0x138;
pos[1]=y;
fn_8014027C(self,list,pos,0);
}
widget=fn_8013FF94(self,0x106,0);
if(fn_8013893C(widget)<lbl_8036AB6C) fn_80140234(self,widget,0);
fn_801658DC(widget,(u8 *)lbl_80278080+0x2FF);
fn_8013FF00(self,inv);
caption=fn_8013FF94(self,-0x1000,0);
if(caption) fn_801658DC(caption,(u8 *)lbl_80278080+0x2E7);
#pragma cplusplus on
}

#pragma cplusplus off

u8 fn_801723A0(u32 *arg0, s32 arg1) {
    u32 temp_r0;

    if ((arg0 == NULL) || (temp_r0 = *arg0, ((temp_r0 == 0U) != 0))) {
        return 0U;
    }
    return fn_800939FC(arg1, temp_r0);
}

#pragma cplusplus on
extern "C" void fn_801723E8(void *arg0) {
    void *fn_800C42D8(s32);
    void fn_801378E8(void *, u32);
    void fn_801400F4(void *, void *);
    void fn_80140258(void *, void *, s16 *, s32);
    extern u16 lbl_8028FDB0[];
    extern u16 lbl_80292230[];
    extern u16 lbl_802919DC[];
    extern u16 lbl_80293C84[];
    extern u16 lbl_80293C2C[];
    extern f32 lbl_8036AB6C;
    extern f32 lbl_8036AB70;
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
    };
    void *self;
    void *temp_r31;
    void *temp_r4;
    s16 sp8[2];
    s16 temp_r7;
    s16 temp_r8;
    f32 f0;
    void *vt;

    self = arg0;
    temp_r4 = *(void **)((u8 *)arg0 + 0x40);
    temp_r8 = *(s16 *)((u8 *)temp_r4 + 0xC);
    temp_r7 = *(s16 *)((u8 *)temp_r4 + 0x10) - temp_r8;
    sp8[0] = *(s16 *)((u8 *)temp_r4 + 0xA);
    sp8[1] = -temp_r7;
    fn_80140258(arg0, temp_r4, sp8, 0);
    temp_r31 = fn_800C42D8(0x4C);
    if (temp_r31 != NULL) {
        vt = lbl_802919DC;
        *(void **)temp_r31 = lbl_8028FDB0;
        *(s32 *)((u8 *)temp_r31 + 4) = 0;
        *(void **)temp_r31 = lbl_80292230;
        *(s16 *)((u8 *)temp_r31 + 8) = -1;
        *(s16 *)((u8 *)temp_r31 + 0xA) = 0x260;
        *(s16 *)((u8 *)temp_r31 + 0xC) = 0x6C;
        *(s16 *)((u8 *)temp_r31 + 0xE) = 0x368;
        *(s16 *)((u8 *)temp_r31 + 0x10) = 0x13C;
        *(s16 *)((u8 *)temp_r31 + 0x12) = 0;
        *(s16 *)((u8 *)temp_r31 + 0x14) = 0;
        *(s16 *)((u8 *)temp_r31 + 0x16) = 0x108;
        *(s16 *)((u8 *)temp_r31 + 0x18) = 0xD0;
        *(s16 *)((u8 *)temp_r31 + 0x1A) = 0;
        *(s16 *)((u8 *)temp_r31 + 0x1C) = 0;
        *(u8 *)((u8 *)temp_r31 + 0x1E) = 0xFF;
        *(u8 *)((u8 *)temp_r31 + 0x1F) = 0xFF;
        *(u8 *)((u8 *)temp_r31 + 0x20) = 0xFF;
        *(u8 *)((u8 *)temp_r31 + 0x21) = 0xFF;
        *(s16 *)((u8 *)temp_r31 + 0x22) = 0x1F4;
        *(s16 *)((u8 *)temp_r31 + 0x24) = 0;
        f0 = lbl_8036AB6C;
        *(f32 *)((u8 *)temp_r31 + 0x28) = f0;
        *(f32 *)((u8 *)temp_r31 + 0x2C) = f0;
        *(f32 *)((u8 *)temp_r31 + 0x30) = f0;
        *(s32 *)((u8 *)temp_r31 + 0x34) = 0;
        *(s32 *)((u8 *)temp_r31 + 0x38) = 0;
        *(void **)temp_r31 = vt;
        *(s32 *)((u8 *)temp_r31 + 0x44) = 0;
        *(u8 *)((u8 *)temp_r31 + 0x48) = 1;
        ((Obj *)temp_r31)->v8();
    }
    *(s16 *)((u8 *)temp_r31 + 8) = 0x107;
    *(s32 *)((u8 *)temp_r31 + 0x34) |= 0x10;
    fn_801378E8(temp_r31, lbl_802EF4C8[0]);
    *(u8 *)((u8 *)temp_r31 + 0x48) = 0;
    *(s16 *)((u8 *)temp_r31 + 0x24) = 4;
    fn_801400F4(self, temp_r31);
    temp_r4 = fn_800C42D8(0x58);
    if (temp_r4 != NULL) {
        vt = lbl_80293C2C;
        *(void **)temp_r4 = lbl_8028FDB0;
        *(s32 *)((u8 *)temp_r4 + 4) = 0;
        *(void **)temp_r4 = lbl_80292230;
        *(s16 *)((u8 *)temp_r4 + 8) = -1;
        *(s16 *)((u8 *)temp_r4 + 0xA) = 0;
        *(s16 *)((u8 *)temp_r4 + 0xC) = 0x28;
        *(s16 *)((u8 *)temp_r4 + 0xE) = 0x260;
        *(s16 *)((u8 *)temp_r4 + 0x10) = 0x62;
        *(s16 *)((u8 *)temp_r4 + 0x12) = 0;
        *(s16 *)((u8 *)temp_r4 + 0x14) = 0;
        *(s16 *)((u8 *)temp_r4 + 0x16) = 0x260;
        *(s16 *)((u8 *)temp_r4 + 0x18) = 0x3A;
        *(s16 *)((u8 *)temp_r4 + 0x1A) = 0;
        *(s16 *)((u8 *)temp_r4 + 0x1C) = 0;
        *(u8 *)((u8 *)temp_r4 + 0x1E) = 0xFF;
        *(u8 *)((u8 *)temp_r4 + 0x1F) = 0xFF;
        *(u8 *)((u8 *)temp_r4 + 0x20) = 0xFF;
        *(u8 *)((u8 *)temp_r4 + 0x21) = 0xFF;
        *(s16 *)((u8 *)temp_r4 + 0x22) = 0x226;
        *(s16 *)((u8 *)temp_r4 + 0x24) = 0;
        f0 = lbl_8036AB6C;
        *(f32 *)((u8 *)temp_r4 + 0x28) = f0;
        *(f32 *)((u8 *)temp_r4 + 0x2C) = f0;
        *(f32 *)((u8 *)temp_r4 + 0x30) = f0;
        *(s32 *)((u8 *)temp_r4 + 0x34) = 0;
        *(s32 *)((u8 *)temp_r4 + 0x38) = 0;
        *(void **)temp_r4 = lbl_80293C84;
        *(s32 *)((u8 *)temp_r4 + 0x3C) = 0;
        *(s32 *)((u8 *)temp_r4 + 0x40) = 0;
        *(s32 *)((u8 *)temp_r4 + 0x44) = 0;
        *(s32 *)((u8 *)temp_r4 + 0x40) = 0;
        *(s32 *)((u8 *)temp_r4 + 0x48) = 0;
        *(u8 *)((u8 *)temp_r4 + 0x4C) = 1;
        *(s16 *)((u8 *)temp_r4 + 0x4E) = 0;
        *(s16 *)((u8 *)temp_r4 + 0x50) = 0;
        *(s16 *)((u8 *)temp_r4 + 0x52) = 0;
        *(s16 *)((u8 *)temp_r4 + 0x54) = 0;
        *(void **)temp_r4 = vt;
    }
    *(s16 *)((u8 *)temp_r4 + 8) = 0x106;
    f0 = lbl_8036AB70;
    *(s32 *)((u8 *)temp_r4 + 0x34) |= 0x10;
    *(s16 *)((u8 *)temp_r4 + 0x4E) = 0x140;
    *(u8 *)((u8 *)temp_r4 + 0x4C) = 2;
    *(s32 *)((u8 *)temp_r4 + 0x48) = 0;
    *(s16 *)((u8 *)temp_r4 + 0x24) = 4;
    *(f32 *)((u8 *)temp_r4 + 0x2C) = f0;
    fn_801400F4(self, temp_r4);
}
#pragma cplusplus reset

void fn_80172694(void *panel) {
    /* Refresh the sub-menu, reset the inventory panel, bring the unit list to front, and refresh unit/portrait/caption. */
    void fn_8000A420(void *);
    void fn_80023FF4(void *);
    void fn_8000C5E0(void *);
    void fn_8013FF00(void *, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(s32, s32);
    void fn_80184C7C(void *, s32, s32, s32);
    void fn_80138808(void *, void *);
    s16 fn_80164E78(void *, s32);
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    s32 saved;
    void *obj;
    void *unit;
    void *portrait;
    u32 caption;
    s32 zero;

    obj = M2C_FIELD(panel, void **, 0x5C);
    fn_8000A420(obj);
    saved = M2C_FIELD(obj, s8 *, 0x62);
    fn_80023FF4(obj);
    M2C_FIELD(obj, s8 *, 0x62) = saved;
    fn_8000C5E0(M2C_FIELD(panel, void **, 0x5C));
    obj = M2C_FIELD(panel, void **, 0x4C);
    zero = 0;
    saved = M2C_FIELD(panel, s32 *, 0x40);
    M2C_FIELD(obj, s8 *, 0x48) = zero;
    M2C_FIELD(obj, s32 *, 0x60) = 3;
    M2C_FIELD(obj, s8 *, 0x4B) = zero;
    M2C_FIELD(obj, s32 *, 0x70) = zero;
    M2C_FIELD(obj, s32 *, 0x74) = zero;
    M2C_FIELD(obj, s16 *, 0x4C) = fn_80164E78(obj, 0);
    fn_8013FF00(panel, saved);
    unit = M2C_FIELD(lbl_802EF4C8, void **, 0);
    if (unit != NULL) {
        fn_80184C7C(unit, 0, 4, 0);
    }
    portrait = M2C_FIELD(panel, void **, 0x44);
    if (portrait != NULL) {
        unit = M2C_FIELD(portrait, void **, 0x3C);
        if (unit != NULL) {
            fn_80138808(portrait, unit);
        }
    }
    caption = fn_8013FF94(panel, -0x1000, 0);
    if (caption != 0) {
        fn_801658DC(caption, (s32)((u8 *)lbl_80278080 + 0x1FD));
    }
}

void fn_8017279C(void *arg0) {

    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    void *fn_8000CAA0(void *, void *);
    u32 *fn_8001CB64(u32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, void *);
    u8 fn_80091F70(u32, u32);
    extern u32 lbl_802EF4C8[];
    void fn_8013FDA0(void *);
    void fn_801475FC(void *, s32);
    u32 fn_80164BB0(void *);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, u32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016746C(void *, void *, u32, f32, f32);
    extern u16 lbl_80278080[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;
    extern u8 lbl_80294580[];

    u32 *fn_80037BD0(u32, s16);
    u32 fn_80037D54(u32);
    u32 fn_80037C20(u32);
    extern u8 lbl_80294AE8[];
    #pragma cplusplus on
    #pragma use_lmw_stmw on
    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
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
        virtual void v9() = 0;
        virtual Vec2s v10() = 0;
        virtual void v11(u32) = 0;
        virtual u8 v12(u32) = 0;
    };

    struct SlotFlags { u8 pad[5]; u8 active:1; u8 rest:7; };
    void *cursorWidget;
    u32 unit;
    u8 available;
    void *self;
    register int btn;
    s16 index;
    u32 owner;
    register u8 gate;
    register int flags;
    u32 *bits;
    void *obj;
    u32 sp1C;
    u32 sp14;

    self = arg0;
    cursorWidget = *(void **)((u8 *)arg0 + 0x4C);
    unit = fn_80164BB0(cursorWidget);
    fn_8013FDA0(arg0);
    if (unit != fn_80164BB0(cursorWidget)) {
        unit = fn_80164BB0(cursorWidget);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            if (unit != 0) {
                *(Vec2s *)&sp1C = ((Obj *)cursorWidget)->v10();
                fn_80166DD0(lbl_80330D68, unit, (f32)*(s16 *)&sp1C, (f32)*((s16 *)&sp1C + 1));
            } else {
                fn_801673D0(lbl_80330D68);
            }
        }
    }
    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && unit != 0 && fn_80166D8C(lbl_80330D68) == 0) {
            owner=lbl_802EF4C8[0];
            if (((Obj *)cursorWidget)->v12(unit) == 0) {
                fn_801475FC((u8 *)lbl_80278080+0x322,100);
                return;
            }
            fn_801475FC((u8 *)lbl_80278080+0x330,100);
            obj=fn_80037BD0(lbl_802EF4C8[0],M2C_FIELD(cursorWidget,s16 *,0x4C));
            ((SlotFlags *)obj)->active = 0;
            index=M2C_FIELD(cursorWidget,s16 *,0x4C);
            ((Obj *)cursorWidget)->v11(owner);
            M2C_FIELD(cursorWidget,s16 *,0x4C)=index;
            switch(M2C_FIELD(cursorWidget,s32 *,0x60)) {
            case 1: available=fn_80037D54(owner)!=0; break;
            case 2: available=fn_80037C20(owner)!=0; break;
            case 3: available=0;
                if(fn_80037D54(owner)!=0 || fn_80037C20(owner)!=0) available=1;
                break;
            }
            bits=fn_8001CB64(unit);
            if ((*(u64 *)bits & 0x100000000ULL)!=0) fn_8000CAA0(lbl_80294AE8,self);
            if(available) return;
            goto cancel;
        } else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0 && unit != 0) {
            *(Vec2s *)&sp14 = ((Obj *)cursorWidget)->v10();
            fn_8016746C(lbl_80330D68, self, unit, (f32)*(s16 *)&sp14, (f32)*((s16 *)&sp14 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
cancel:
            fn_8000C070(self, 0x18);
            fn_801475FC((u8 *)lbl_80278080 + 0x1ed, 0x64);
        }
    }
#pragma use_lmw_stmw reset
#pragma cplusplus reset
}

void fn_80172B74(void *arg0) {
    u8 fn_80105BC0(void *, s32);
    s16 fn_80164E78(void *, s32);
    void fn_8013FF00(void *, void *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, void *);
    s32 fn_80172C68(void *);
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *obj;
    void *p;
    void *a;
    u32 ret;
    s32 val;

    obj = *(void **)((u8 *)arg0 + 0x4C);
    *(u8 *)((u8 *)obj + 0x48) = 1;
    p = *(void **)lbl_802EF4C8;
    if (fn_80105BC0((u8 *)*(void **)((u8 *)p + 0x18C) + 0x1C, 8) != 0) {
        *(s32 *)((u8 *)obj + 0x60) = 2;
        *(u8 *)((u8 *)obj + 0x4B) = 1;
    }
    val = lbl_802EF4C8[0];
    a = obj;
    *(void **)((u8 *)obj + 0x70) = (void *)fn_80172C68;
    *(s32 *)((u8 *)obj + 0x74) = val;
    *(s16 *)((u8 *)obj + 0x4C) = fn_80164E78(a, 0);
    fn_8013FF00(arg0, obj);
    ret = fn_8013FF94(arg0, -0x1000, 0);
    if (ret != 0) {
        fn_801658DC(ret, (u8 *)lbl_80278080 + 0x343);
    }
}

void fn_80172C44(void *arg0) {
    M2C_UNK fn_8000A430(s32);
    fn_8000A430(M2C_FIELD(arg0, s32 *, 0x5C));
}

s32 fn_80172C68(void *arg0) {
    if (arg0 == NULL || *(u32 *)arg0 == 0) {
        return 0;
    }
    return ((struct { u8 hi:1; u8 lo:7; } *)((u8 *)arg0 + 5))->hi != 0;
}

void fn_80172C9C(void *panel) {
    /* Same as fn_80172694: refresh sub-menu, reset inventory, refocus unit list/portrait/caption. */
    void fn_8000A420(void *);
    void fn_80023FF4(void *);
    void fn_8000C5E0(void *);
    void fn_8013FF00(void *, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(s32, s32);
    void fn_80184C7C(void *, s32, s32, s32);
    void fn_80138808(void *, void *);
    s16 fn_80164E78(void *, s32);
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    s32 saved;
    void *obj;
    void *unit;
    void *portrait;
    u32 caption;
    s32 zero;

    obj = M2C_FIELD(panel, void **, 0x5C);
    fn_8000A420(obj);
    saved = M2C_FIELD(obj, s8 *, 0x62);
    fn_80023FF4(obj);
    M2C_FIELD(obj, s8 *, 0x62) = saved;
    fn_8000C5E0(M2C_FIELD(panel, void **, 0x5C));
    obj = M2C_FIELD(panel, void **, 0x4C);
    zero = 0;
    saved = M2C_FIELD(panel, s32 *, 0x40);
    M2C_FIELD(obj, s8 *, 0x48) = zero;
    M2C_FIELD(obj, s32 *, 0x60) = 3;
    M2C_FIELD(obj, s8 *, 0x4B) = zero;
    M2C_FIELD(obj, s32 *, 0x70) = zero;
    M2C_FIELD(obj, s32 *, 0x74) = zero;
    M2C_FIELD(obj, s16 *, 0x4C) = fn_80164E78(obj, 0);
    fn_8013FF00(panel, saved);
    unit = M2C_FIELD(lbl_802EF4C8, void **, 0);
    if (unit != NULL) {
        fn_80184C7C(unit, 0, 4, 0);
    }
    portrait = M2C_FIELD(panel, void **, 0x44);
    if (portrait != NULL) {
        unit = M2C_FIELD(portrait, void **, 0x3C);
        if (unit != NULL) {
            fn_80138808(portrait, unit);
        }
    }
    caption = fn_8013FF94(panel, -0x1000, 0);
    if (caption != 0) {
        fn_801658DC(caption, (s32)((u8 *)lbl_80278080 + 0x1FD));
    }
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80172DA4(void *arg0) {
    void fn_8000C070(void *, s32);
    void *fn_8000CAA0(void *, void *);
    u32 *fn_8001CB64(u32);
    void fn_80094CDC(void *, s16);
    void fn_8013FDA0(void *);
    void fn_801475FC(void *, s32);
    u32 fn_80164BB0(void *);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, u32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016746C(void *, void *, u32, f32, f32);
    extern u16 lbl_80278080[];
    extern u8 lbl_80294AE8[];
    extern u32 lbl_802EF4C8[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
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
        virtual void v9() = 0;
        virtual Vec2s v10() = 0;
        virtual void v11(void *) = 0;
        virtual u8 v12(u32, void *) = 0;
    };

    void *item;
    void *obj4c;
    u32 var_r29;
    void *self;
    register int btn;
    register u8 gate;
    register int flags;
    u32 *bits;
    u32 sp14;
    u32 sp10;
    u8 v12res;

    self = arg0;
    obj4c = *(void **)((u8 *)arg0 + 0x4C);
    var_r29 = fn_80164BB0(obj4c);
    fn_8013FDA0(arg0);
    if (var_r29 != fn_80164BB0(obj4c)) {
        var_r29 = fn_80164BB0(obj4c);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            if (var_r29 != 0) {
                *(Vec2s *)&sp14 = ((Obj *)obj4c)->v10();
                fn_80166DD0(lbl_80330D68, var_r29, (f32)*(s16 *)&sp14, (f32)*((s16 *)&sp14 + 1));
            } else {
                fn_801673D0(lbl_80330D68);
            }
        }
    }
    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && var_r29 != 0 && fn_80166D8C(lbl_80330D68) == 0) {
            item = *(void **)lbl_802EF4C8;
            v12res = ((Obj *)obj4c)->v12(var_r29, lbl_802EF4C8);
            if (v12res == 0) {
                fn_801475FC((u8 *)lbl_80278080 + 0x322, 0x64);
            } else {
                fn_801475FC((u8 *)lbl_80278080 + 0x35e, 0x64);
                fn_80094CDC(item, *(s16 *)((u8 *)obj4c + 0x4C));
                bits = fn_8001CB64(var_r29);
                if ((*(u64 *)bits & 0x5ULL) != 0) {
                    ((Obj *)obj4c)->v11(item);
                } else {
                    btn = *(s16 *)((u8 *)obj4c + 0x4C);
                    ((Obj *)obj4c)->v11(item);
                    *(s16 *)((u8 *)obj4c + 0x4C) = (s16)btn;
                }
                bits = fn_8001CB64(var_r29);
                if ((*(u64 *)bits & 0x100000000ULL) != 0
                    || (*(s32 *)((u8 *)item + 0x1A0) & 0x800000) != 0) {
                    fn_8000CAA0(lbl_80294AE8, self);
                }
            }
        } else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0 && var_r29 != 0) {
            *(Vec2s *)&sp10 = ((Obj *)obj4c)->v10();
            fn_8016746C(lbl_80330D68, self, var_r29, (f32)*(s16 *)&sp10, (f32)*((s16 *)&sp10 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            fn_8000C070(self, 0x15);
            fn_801475FC((u8 *)lbl_80278080 + 0x1ed, 0x64);
        }
    }
}

extern "C" void fn_8017312C(void *arg0) {
    u8 fn_80105BC0(void *, s32);
    s16 fn_80164E78(void *, s32);
    void fn_8013FF00(void *, void *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, void *);
    void fn_80173220(void);
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *obj;
    void *p;
    void *a;
    u32 ret;
    s32 val;

    obj = *(void **)((u8 *)arg0 + 0x4C);
    *(u8 *)((u8 *)obj + 0x48) = 1;
    p = *(void **)lbl_802EF4C8;
    if (fn_80105BC0((u8 *)*(void **)((u8 *)p + 0x18C) + 0x1C, 8) != 0) {
        *(s32 *)((u8 *)obj + 0x60) = 2;
        *(u8 *)((u8 *)obj + 0x4B) = 1;
    }
    val = lbl_802EF4C8[0];
    a = obj;
    *(void **)((u8 *)obj + 0x70) = (void *)fn_80173220;
    *(s32 *)((u8 *)obj + 0x74) = val;
    *(s16 *)((u8 *)obj + 0x4C) = fn_80164E78(a, 0);
    fn_8013FF00(arg0, obj);
    ret = fn_8013FF94(arg0, -0x1000, 0);
    if (ret != 0) {
        fn_801658DC(ret, (u8 *)lbl_80278080 + 0x370);
    }
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_801731FC(void *arg0) {
    M2C_UNK fn_8000A430(s32);
    fn_8000A430(M2C_FIELD(arg0, s32 *, 0x5C));
}

u8 fn_80173220(u32 *arg0, void *arg1) {
    u64 *fn_8001CB64(void *);
    u8 fn_80091EF0(void *, void *);
    u32 *p;
    u8 var_r4;

    p = arg0;
    if (p != NULL) {
        if (*p == 0) {
            return 0;
        }
    } else {
        p = (u32 *)fn_8001CB64(p);
    }
    if ((*(u64 *)p & 4ULL) != 0) {
        var_r4 = 0;
    } else {
        var_r4 = (u8)fn_80091EF0(arg1, (void *)*arg0);
    }
    return var_r4;
}

#pragma cplusplus on
extern "C" void fn_801732B0(void *panel) {
    void fn_801400F4(void *, void *);
    void fn_8013AF08(void *, s16);
    void fn_8014004C(void *, void *);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_8014027C(void *, void *, s16 *, s32);

    struct RefObj {
        virtual void destroy(s32);
        s32 refCount;
    };

    void *self;
    void *list;
    RefObj *child;
    s16 slidePos[2];
    s16 slidePos2[2];
    s16 slidePos3[2];
    s16 savedY;
    s32 refs;

    self = panel;
    list = *(void **)((u8 *)self + 0x40);
    fn_801400F4(self, list);
    savedY = *(s16 *)((u8 *)list + 0xA);
    slidePos[0] = savedY;
    slidePos[1] = 0x10;
    fn_8014027C(self, list, slidePos, 0);
    fn_8013AF08(list, *(s16 *)((u8 *)list + 0x50));
    *(u8 *)((u8 *)list + 0x4D) = 0;
    *(s32 *)((u8 *)list + 0x7C) = 0;
    *(s32 *)((u8 *)list + 0x80) = 0;

    child = *(RefObj **)((u8 *)self + 0x54);
    savedY = *(s16 *)((u8 *)child + 0xC);
    slidePos2[0] = 0x260;
    slidePos2[1] = savedY;
    fn_80140258(self, child, slidePos2, 1);

    child = *(RefObj **)((u8 *)self + 0x54);
    if (child != NULL) {
        refs = child->refCount - 1;
        child->refCount = refs;
        if (refs == 0 && child != NULL) {
            child->destroy(1);
        }
        *(void **)((u8 *)self + 0x54) = NULL;
    }

    child = *(RefObj **)((u8 *)self + 0x58);
    savedY = *(s16 *)((u8 *)child + 0xC);
    slidePos3[0] = 0x260;
    slidePos3[1] = savedY;
    fn_80140258(self, child, slidePos3, 0);

    child = *(RefObj **)((u8 *)self + 0x58);
    if (child != NULL) {
        refs = child->refCount - 1;
        child->refCount = refs;
        if (refs == 0 && child != NULL) {
            child->destroy(1);
        }
        *(void **)((u8 *)self + 0x58) = NULL;
    }

    fn_8014004C(self, *(void **)((u8 *)self + 0x50));
    child = *(RefObj **)((u8 *)self + 0x50);
    if (child != NULL) {
        refs = child->refCount - 1;
        child->refCount = refs;
        if (refs == 0 && child != NULL) {
            child->destroy(1);
        }
        *(void **)((u8 *)self + 0x50) = NULL;
    }
}
#pragma cplusplus reset

void fn_80173440(void *arg0) {
    M2C_UNK fn_80184C7C(void *, s32, s32, s32);
    M2C_UNK fn_80138808(void *, void *);
    void fn_8000C070(void *, s32);
    void *temp_r31;
    void *temp_r3;
    void *temp_r4;

    temp_r31 = arg0;
    temp_r3 = M2C_FIELD(lbl_802EF4C8, void **, 0);
    if (temp_r3 != NULL) {
        fn_80184C7C(temp_r3, 0, 4, 0);
    }
    temp_r3 = M2C_FIELD(lbl_802EF4C8, void **, 4);
    if (temp_r3 != NULL) {
        fn_80184C7C(temp_r3, 0, 4, 0);
    }
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x44);
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, void **, 0x3C);
        if (temp_r4 != NULL) {
            fn_80138808(temp_r3, temp_r4);
        }
    }
    fn_8000C070(temp_r31, 0xF);
}

#pragma cplusplus on
extern "C" void fn_801734D8(void *arg0) {
    u32 *fn_80037BD0(s32, s32);
    void fn_80143570(void *);
    void fn_801436AC(void *, void *);
    void fn_80143784(void *, u32);
    void fn_80143C9C(void *);
    void fn_8013FEC0(void *);
    void fn_8000C188(void *);
    void *fn_8000CAA0(void *, void *);
    extern u8 lbl_80294B10[];
    extern u32 lbl_802EF4C8[];
    UnitPanelView *right;
    void *list;
    s8 i;
    UnitPanelView *left;
    u32 *item;
    void *self = arg0;
    left = *(UnitPanelView **)((u8 *)self + 0x4C);
    right = *(UnitPanelView **)((u8 *)self + 0x50);
    left->setUnit(lbl_802EF4C8[0]);
    right->setUnit(lbl_802EF4C8[1]);
    list = *(void **)((u8 *)self + 0x54);
    fn_80143784(list, lbl_802EF4C8[0]);
    fn_80143784(list, lbl_802EF4C8[1]);
    fn_80143570(list);
    for (i = 0; i < 8; i++) {
        item = fn_80037BD0(lbl_802EF4C8[0], i);
        if (*item != 0) fn_801436AC(list, item);
    }
    fn_80143C9C(list);
    fn_8013FEC0(self);
    fn_8000CAA0(lbl_80294B10, self);
    fn_8000C188(self);
}
#pragma cplusplus reset
void fn_801735F0(void *arg0) {
    u32 *fn_80037BD0(s32, s32);
    void fn_800AAE78(s32, s32, s32, s8);
    void fn_8013FED0(void *);
    s32 *fn_80143A84(void *);
    void *self;
    s32 handle;
    u32 match;
    s8 i;
    u32 *p;

    self = arg0;
    handle = (s32)lbl_802EF4C8[1];
    match = *fn_80143A84(*(void **)((u8 *)arg0 + 0x54));
    for (i = 0; i < 8; i++) {
        p = fn_80037BD0(handle, i);
        if (*p != 0 && (u32)p == match) {
            break;
        }
    }
    fn_800AAE78((s32)self, 0xCC, 1, i);
    fn_8013FED0(self);
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8017369C(void *arg0) {
void fn_8000C070(void *, s32);
void *fn_8000CAA0(void *, void *);
u32 *fn_8001CB64(u32);
void fn_8001C4FC(u32 *, s32);
void fn_8001C5F8(void *, s32);
void *fn_8001C690(void *, void *);
void fn_8001D580(s32);
s32 fn_800C3D48(void *);
void fn_800C3C1C(void *, void *);
void fn_8013FDA0(void *);
void fn_8013FF00(void *, void *);
void fn_80143570(void *);
s16 fn_801435E0(void *, void *);
void fn_801436AC(void *, s32);
void fn_801439F0(void *, void *, s32);
s32 *fn_80143A84(void *);
void fn_80143C9C(void *);
void fn_80143E0C(void *, s16);
void fn_801475FC(void *, s32);
u32 fn_80164BB0(void *);
u8 fn_80166D8C(void *);
void fn_80166DD0(void *, u32, f32, f32);
void fn_801673D0(void *);
void fn_8016746C(void *, void *, u32, f32, f32);
extern u16 lbl_80278080[];
extern u8 lbl_80330D68[];
extern u32 lbl_80367110;
extern void *lbl_80367240;
extern s32 lbl_80368DC4;
extern u8 lbl_80294580[];
extern u8 lbl_803200AC[];
extern u32 lbl_802EF4C8[];
extern u8 lbl_80294B10[];
class Vec2s {
public:
s16 x; s16 y;
Vec2s() {}
Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
};
struct Obj {
virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
virtual void v9() = 0; virtual Vec2s v10() = 0;
};
struct Obj2 {
virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
virtual void v11(s32) = 0; virtual void v12() = 0; virtual void v13() = 0;
virtual s32 v14(void *) = 0;
};
u32 sp28[2];
u32 sp10;
u32 sp18;
u32 sp1C;
u32 sp14;
u32 sp19;
void *self;
void *obj54;
void *obj4c;
register u32 btn;
u32 var_r27;
register u8 gate;
register int flags;
u32 *bits;
void *obj;
u8 ok;
self = arg0;
obj4c = *(void **)((u8 *)arg0 + 0x4C);
obj54 = *(void **)((u8 *)arg0 + 0x54);
var_r27 = fn_80164BB0(obj4c);
fn_8013FDA0(arg0);
if (var_r27 != fn_80164BB0(obj4c)) {
var_r27 = fn_80164BB0(obj4c);
if (fn_80166D8C(lbl_80330D68) != 0) {
if (var_r27 != 0 && *(u32 *)var_r27 != 0) {
*(Vec2s *)&sp10 = ((Obj *)obj4c)->v10();
fn_80166DD0(lbl_80330D68, var_r27, (f32)*(s16 *)&sp10, (f32)*((s16 *)&sp10 + 1));
} else {
fn_801673D0(lbl_80330D68);
}
}
}
flags = lbl_80367110;
gate = 0;
if ((flags & 0x10) && !(flags & 0x20)) gate = 1;
if (!gate) {
u32 cur = *(s32 *)((u8 *)lbl_80367240 + 4);
btn = cur & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ cur);
if ((btn & 0x100) && var_r27 != 0 && fn_80166D8C(lbl_80330D68) == 0) {
bits = fn_8001CB64(var_r27);
if ((*(u64 *)bits & 0x200ULL) != 0) {
*(Vec2s *)&sp18 = ((Obj *)obj4c)->v10();
obj = fn_8000CAA0(lbl_80294580, self);
*(f32 *)((u8 *)obj + 0x30) = (f32)*(s16 *)&sp18;
*(f32 *)((u8 *)obj + 0x34) = (f32)*((s16 *)&sp18 + 1);
*(void **)((u8 *)obj + 0x54) = (u8 *)lbl_80278080 + 0x236;
} else {
void *r26a;
void *r28;
s32 *r27b;
r26a = *(void **)((u8 *)self + 0x4C);
r28 = *(void **)((u8 *)self + 0x54);
r27b = fn_80143A84(r28);
u32 *r26b = (u32 *)fn_80164BB0(r26a);
if (r26b != 0 && r27b != 0) {
register u32 r25;
r25 = (u32)(-(s32)*r26b | *r26b) >> 31;
fn_8001C690(sp28, r26b);
fn_8001C4FC(r26b, *r27b);
fn_801436AC(r28, *r27b);
fn_80143C9C(r28);
fn_8001D580(*r27b);
if (r25) {
s32 idx = fn_800C3D48(lbl_803200AC);
fn_800C3C1C(lbl_803200AC, sp28);
void *slot = lbl_803200AC + (idx << 3);
fn_801439F0(r28, slot, 0);
fn_80143570(r28);
((Obj2 *)r28)->v11(((Obj2 *)r28)->v14(slot));
fn_80143E0C(r28, (s16)fn_801435E0(r28, slot));
}
lbl_802EF4C8[1] = 0;
fn_8000CAA0(lbl_80294B10, self);
fn_8001C5F8(sp28, -1);
ok = 1;
} else {
ok = 0;
}
if (ok == 0) {
fn_801475FC((u8 *)lbl_80278080 + 0x322, 0x64);
} else {
*(u8 *)((u8 *)obj54 + 0x4D) = 0;
sp1C = *(u32 *)((u8 *)obj4c + 0x50);
{
s16 t6 = *(s16 *)&sp1C;
s16 t = t6 + (*(s16 *)((u8 *)obj4c + 0xA) - *(s16 *)((u8 *)obj54 + 0xA));
*(s16 *)((u8 *)obj54 + 0x7C) = t;
*(s16 *)&sp1C = t;
*(s16 *)((u8 *)obj54 + 0x7E) = *((s16 *)&sp1C + 1);
fn_8013FF00(self, obj54);
}
*(s32 *)((u8 *)obj4c + 0x5C) = 0;
*(s32 *)((u8 *)obj4c + 0x60) = 3;
*(u8 *)((u8 *)obj4c + 0x4B) = 0;
*(u8 *)((u8 *)obj4c + 0x48) = 0;
*(u8 *)((u8 *)obj54 + 0x4C) = 1;
fn_8000C070(self, 0xF);
fn_801475FC((u8 *)lbl_80278080 + 0x1DD, 0x64);
}
}
} else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0 && var_r27 != 0 && *(u32 *)var_r27 != 0) {
*(Vec2s *)&sp14 = ((Obj *)obj4c)->v10();
fn_8016746C(lbl_80330D68, self, var_r27, (f32)*(s16 *)&sp14, (f32)*((s16 *)&sp14 + 1));
*(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
} else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
fn_801673D0(lbl_80330D68);
} else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
*(u8 *)((u8 *)obj54 + 0x4D) = 0;
fn_80143E0C(obj54, *(s16 *)((u8 *)obj54 + 0x7A));
sp19 = *(u32 *)((u8 *)obj4c + 0x50);
{
s16 t6 = *(s16 *)&sp19;
s16 t = t6 + (*(s16 *)((u8 *)obj4c + 0xA) - *(s16 *)((u8 *)obj54 + 0xA));
*(s16 *)((u8 *)obj54 + 0x7C) = t;
*(s16 *)&sp19 = t;
*(s16 *)((u8 *)obj54 + 0x7E) = *((s16 *)&sp19 + 1);
fn_8013FF00(self, obj54);
}
*(s32 *)((u8 *)obj4c + 0x5C) = 0;
*(s32 *)((u8 *)obj4c + 0x60) = 3;
*(u8 *)((u8 *)obj4c + 0x4B) = 0;
*(u8 *)((u8 *)obj4c + 0x48) = 0;
*(u8 *)((u8 *)obj54 + 0x4C) = 1;
fn_8000C070(self, 0xF);
fn_801475FC((u8 *)lbl_80278080 + 0x1ED, 0x64);
}
}
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

/* Bring the unit inventory forward for taking the selected list item, limiting slots by item flags. */
void fn_80173C24(void *panel) {
    void fn_8013FF00(void *, void *);
    s32 *fn_80143A84(void *);
    u64 *fn_8001CB64(s32);
    s16 fn_80164D9C(void *);
    s16 fn_80164E78(void *, s32);

    void *list;
    void *inv;
    s16 slot;
    u32 pos;
    s16 x;

    inv = *(void **)((u8 *)panel + 0x4C);
    list = *(void **)((u8 *)panel + 0x54);
    fn_8013FF00(panel, inv);
    *(s32 *)((u8 *)inv + 0x5C) = 1;
    if ((*(u64 *)fn_8001CB64(*fn_80143A84(list)) & 5ULL) != 0) {
        *(s32 *)((u8 *)inv + 0x60) = 1;
        *(u8 *)((u8 *)inv + 0x4B) = 1;
    } else {
        *(s32 *)((u8 *)inv + 0x60) = 2;
        *(u8 *)((u8 *)inv + 0x4B) = 1;
    }
    slot = fn_80164D9C(inv);
    if (slot >= 0) {
        *(s16 *)((u8 *)inv + 0x4C) = slot;
    } else {
        *(s16 *)((u8 *)inv + 0x4C) = fn_80164E78(inv, 0);
    }
    pos = *(u32 *)((u8 *)list + 0x7C);
    {
        s16 t6 = *(s16 *)&pos;
        x = t6 + (*(s16 *)((u8 *)list + 0xA) - *(s16 *)((u8 *)inv + 0xA));
        *(s16 *)((u8 *)inv + 0x50) = x;
        *(s16 *)&pos = x;
        *(s16 *)((u8 *)inv + 0x52) = *((s16 *)&pos + 1);
    }
    *(u8 *)((u8 *)inv + 0x48) = 1;
}

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80173D1C(void *arg0) {
    /* Handle list-cursor input: A select, Y info, X back, B cancel. */
    void fn_8000C070(void *, s32);
    s8 fn_80037E00(u32);
    void fn_800951D0(u32, s32);
    void fn_80138808(void *, void *);
    void fn_8013FDA0(void *);
    u32 fn_8013FF94(void *, s32, s32);
    s32 *fn_80143A84(void *);
    s16 fn_80143C58(void *);
    void fn_801475FC(void *, s32);
    void fn_801658DC(u32, void *);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, s32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016746C(void *, void *, s32, f32, f32);
    void fn_80184C7C(u32, s32, s32, s32);
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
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
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual Vec2s v13() = 0;
    };

    void *listWidget;
    void *detailWidget;
    s32 *entry;
    void *self;
    register int btn;
    register u8 gate;
    register int flags;
    u32 ret;
    void *obj;
    u32 sp14;
    u32 sp10;

    self = arg0;
    listWidget = *(void **)((u8 *)arg0 + 0x54);
    detailWidget = *(void **)((u8 *)arg0 + 0x58);
    entry = fn_80143A84(listWidget);
    if (entry != NULL) {
        ret = fn_8013FF94(arg0, -0x1000, 0);
        if (ret != 0) {
            fn_801658DC(ret, (u8 *)lbl_80278080 + 0x38a);
        }
    } else {
        ret = fn_8013FF94(arg0, -0x1000, 0);
        if (ret != 0) {
            fn_801658DC(ret, (u8 *)lbl_80278080 + 0x3a4);
        }
    }
    fn_8013FDA0(arg0);
    if (entry != fn_80143A84(listWidget)) {
        entry = fn_80143A84(listWidget);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            if (entry != NULL) {
                *(Vec2s *)&sp14 = ((Obj *)listWidget)->v13();
                fn_80166DD0(lbl_80330D68, *entry, (f32)*(s16 *)&sp14, (f32)*((s16 *)&sp14 + 1));
            } else {
                fn_801673D0(lbl_80330D68);
            }
        }
    }
    *(s32 **)((u8 *)detailWidget + 0x40) = entry;
    if (entry != NULL) {
        *(u32 *)((u8 *)detailWidget + 0x44) = *(u32 *)((u8 *)entry + 4);
    } else {
        *(u32 *)((u8 *)detailWidget + 0x44) = 0;
    }
    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && entry != NULL && fn_80166D8C(lbl_80330D68) == 0) {
            if (*(u32 *)((u8 *)entry + 4) == 0) {
                *((u8 *)listWidget + 0x4d) = 1;
                *(s16 *)((u8 *)listWidget + 0x7a) = fn_80143C58(listWidget);
                *((u8 *)listWidget + 0x4c) = 0;
                fn_8000C070(arg0, 0x10);
            } else {
                if (fn_80037E00(lbl_802EF4C8[0]) < 0) {
                    fn_800951D0(lbl_802EF4C8[0], -1);
                }
                if (lbl_802EF4C8[0]) {
                    fn_80184C7C(lbl_802EF4C8[0], 0, 4, 0);
                }
                obj = *(void **)((u8 *)self + 0x44);
                if (obj && *(void **)((u8 *)obj + 0x3C)) {
                    fn_80138808(obj, *(void **)((u8 *)obj + 0x3C));
                }
                lbl_802EF4C8[1] = *(u32 *)((u8 *)entry + 4);
                fn_8000C070(arg0, 0x11);
            }
            fn_801475FC((u8 *)lbl_80278080 + 0x1dd, 0x64);
        } else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0 && entry != NULL) {
            *(Vec2s *)&sp10 = ((Obj *)listWidget)->v13();
            fn_8016746C(lbl_80330D68, self, *entry, (f32)*(s16 *)&sp10, (f32)*((s16 *)&sp10 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0x400) && fn_80166D8C(lbl_80330D68) == 0) {
            if (fn_80037E00(lbl_802EF4C8[0]) < 0) {
                fn_800951D0(lbl_802EF4C8[0], -1);
            }
            if (lbl_802EF4C8[0]) {
                fn_80184C7C(lbl_802EF4C8[0], 0, 4, 0);
            }
            obj = *(void **)((u8 *)self + 0x44);
            if (obj && *(void **)((u8 *)obj + 0x3C)) {
                fn_80138808(obj, *(void **)((u8 *)obj + 0x3C));
            }
            fn_8000C070(arg0, 0xa);
            fn_801475FC((u8 *)lbl_80278080 + 0x3bf, 0x64);
        } else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            if (fn_80037E00(lbl_802EF4C8[0]) < 0) {
                fn_800951D0(lbl_802EF4C8[0], -1);
            }
            if (lbl_802EF4C8[0]) {
                fn_80184C7C(lbl_802EF4C8[0], 0, 4, 0);
            }
            obj = *(void **)((u8 *)self + 0x44);
            if (obj && *(void **)((u8 *)obj + 0x3C)) {
                fn_80138808(obj, *(void **)((u8 *)obj + 0x3C));
            }
            fn_8000C070(arg0, 0x12);
            fn_801475FC((u8 *)lbl_80278080 + 0x1ed, 0x64);
        }
    }
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_80174204(void) {
    return;
}

void fn_80174208(void *arg0) {
    void *fn_8013FF94(void *, s32, s32);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_8014027C(void *, void *, s16 *, s32);
    void fn_801400F4(void *, void *);
    void fn_8013FF00(void *, void *);
    void fn_801658DC(void *, void *);
    extern u16 lbl_80278080[];
    void *child;
    void *obj;
    void *w105;
    void *w108;
    s16 sp14[2];
    s16 sp10[2];
    s16 spC[2];
    s16 sp8[2];
    s16 t;
    s16 savedY;

    child = fn_8013FF94(arg0, 0x100, 0);
    if (child != NULL) {
        t = *(s16 *)((u8 *)child + 0x10) - *(s16 *)((u8 *)child + 0xC);
        sp14[0] = *(s16 *)((u8 *)child + 0xA);
        sp14[1] = -t;
        fn_80140258(arg0, child, sp14, 0);
    }
    obj = *(void **)((u8 *)arg0 + 0x4C);
    *((u8 *)obj + 0x78) = 1;
    *((u8 *)obj + 0x4A) = 0;
    child = fn_8013FF94(arg0, 0x104, 0);
    if (child != NULL) {
        savedY = *(s16 *)((u8 *)child + 0xC);
        sp10[0] = 0x260;
        sp10[1] = savedY;
        fn_80140258(arg0, child, sp10, 0);
    }
    w105 = fn_8013FF94(arg0, 0x105, 0);
    if (w105 == NULL) {
        w105 = *(void **)((u8 *)arg0 + 0x54);
        fn_801400F4(arg0, w105);
    }
    if (*(s16 *)((u8 *)w105 + 0xA) != 0x138) {
        savedY = *(s16 *)((u8 *)w105 + 0xC);
        spC[0] = 0x138;
        spC[1] = savedY;
        fn_8014027C(arg0, w105, spC, 1);
    }
    w108 = fn_8013FF94(arg0, 0x108, 0);
    if (w108 == NULL) {
        w108 = *(void **)((u8 *)arg0 + 0x58);
        fn_801400F4(arg0, w108);
    }
    if (*(s16 *)((u8 *)w108 + 0xA) != 0x138) {
        savedY = *(s16 *)((u8 *)w108 + 0xC);
        sp8[0] = 0x138;
        sp8[1] = savedY;
        fn_8014027C(arg0, w108, sp8, 0);
    }
    fn_8013FF00(arg0, w105);
    child = fn_8013FF94(arg0, -0x1000, 0);
    if (child != NULL) {
        fn_801658DC(child, (u8 *)lbl_80278080 + 0x38A);
    }
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_801743B4(void *arg0) {
    void *fn_800C42D8(s32);
    void *fn_80179DEC(void *, s16, s16, s32);
    void *fn_80179800(void *, s16, s16, s16, s16, s32);
    void *fn_80174998(void *, s16, s16, s32);
    void *fn_8013AC54(void *);
    void fn_8013AF08(void *, s16);
    void fn_801400F4(void *, void *);
    u8 fn_801EAA88(void);
    void **fn_80037BBC(void *, s32);
    void fn_801439F0(void *, void *, void *);
    u8 fn_80105BC0(void *, u8);
    u32 *fn_8001CB64(u32);
    u8 fn_8014D8DC(void *);
    void fn_80143570(void *);
    void *fn_80143A84(void *);
    s32 fn_801758C4(u32, u32);
    u8 fn_80175924(s32 **, s32);
    extern u32 lbl_802EF4C8[];
    extern u8 lbl_802CA264[];
    extern u8 lbl_80330708[];
    extern u32 lbl_803200AC[];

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
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11(void *) = 0;
    };
    struct ObjB {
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

    u32 count;
    void *slot;
    void **entry;
    void *dst1;
    void *unit1;
    long i;
    void *unit2;
    void *dst2;
    void *p;
    void *q;
    void *tmp;
    void *inner;
    void *self;
    s16 next;
    s16 idx;
    void *dst3;
    u8 add;
    void *walk;
    u32 *bits;
    u32 player;

    self = arg0;
    inner = *(void **)((u8 *)self + 0x40);
    idx = *(s16 *)((u8 *)inner + 0x4E);
    *(void **)((u8 *)inner + 0x7C) = (void *)fn_801758C4;
    *(s16 *)((u8 *)inner + 0x50) = idx;
    *(u32 *)((u8 *)inner + 0x80) = lbl_802EF4C8[0];
    count = *(u32 *)((u8 *)inner + 0x70);
    idx = *(s16 *)((u8 *)inner + 0x4E);
    if ((u32)idx < count - 1) {
        next = (s16)(idx + 1);
        if ((u32)next < count) {
            fn_8013AF08(inner, next);
        }
    } else {
        next = (s16)(idx - 1);
        if (next >= 0) {
            fn_8013AF08(inner, next);
        }
    }

    p = fn_800C42D8(0x7C);
    if (p != NULL) {
        p = fn_80179DEC(p, 0x260, 0x84, 0x1F4);
    }
    *(void **)((u8 *)self + 0x50) = p;
    q = *(void **)((u8 *)self + 0x50);
    if (q != NULL) {
        *(s32 *)((u8 *)q + 4) = *(s32 *)((u8 *)q + 4) + 1;
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x50) + 0x24) = 8;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x50) + 8) = 0x104;
    ((Obj *)*(void **)((u8 *)self + 0x50))->v11(fn_8013AC54(inner));
    *(u8 *)((u8 *)*(void **)((u8 *)self + 0x50) + 0x48) = 0;

    p = fn_800C42D8(0x12C);
    if (p != NULL) {
        p = fn_80179800(p, 0x260, 0x84, 0x108, 0x110, 0x1F4);
    }
    *(void **)((u8 *)self + 0x54) = p;
    q = *(void **)((u8 *)self + 0x54);
    if (q != NULL) {
        *(s32 *)((u8 *)q + 4) = *(s32 *)((u8 *)q + 4) + 1;
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x54) + 8) = 0x105;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x54) + 0x24) = 8;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x54) + 0x8A) = 2;

    if (fn_801EAA88() == 0) {
        dst1 = *(void **)((u8 *)self + 0x54);
        unit1 = *(void **)lbl_802CA264;
        goto loop1_cond;
    loop1_body:
        for (i = 0; i < 4; i++) {
            entry = fn_80037BBC(unit1, i);
            if (*(u32 *)entry == 0) {
                break;
            }
            player = lbl_802EF4C8[0];
            if (unit1 == NULL) {
                add = 1;
            } else if (unit1 == (void *)player) {
                add = 0;
            } else if ((fn_80105BC0((u8 *)*(void **)((u8 *)unit1 + 0x18C) + 0x1C, 8) != 0) && (bits = fn_8001CB64((u32)entry), add = 0, ((*(u64 *)bits & 0x200ULL) != 0))) {
            } else {
                add = 1;
            }
            if (add != 0) {
                fn_801439F0(dst1, entry, unit1);
            }
        }
        i = 0;
        walk = unit1;
        while (i < 4) {
            slot = (u8 *)walk + 0x1EC;
            if (*(u32 *)((u8 *)walk + 0x1EC) == 0) {
                break;
            }
            player = lbl_802EF4C8[0];
            if (unit1 == NULL) {
                add = 1;
            } else if (unit1 == (void *)player) {
                add = 0;
            } else if ((fn_80105BC0((u8 *)*(void **)((u8 *)unit1 + 0x18C) + 0x1C, 8) != 0) && (bits = fn_8001CB64((u32)slot), add = 0, ((*(u64 *)bits & 0x200ULL) != 0))) {
            } else {
                add = 1;
            }
            if (add != 0) {
                fn_801439F0(dst1, slot, unit1);
            }
            i += 1;
            walk = (u8 *)walk + 8;
        }
        unit1 = *(void **)((u8 *)unit1 + 0x184);
    loop1_cond:
        if (unit1 != NULL) {
            goto loop1_body;
        }
    }

    dst2 = *(void **)((u8 *)self + 0x54);
    unit2 = *(void **)(lbl_802CA264 + 0x3C);
    goto loop2_cond;
loop2_body:
    for (i = 0; i < 4; i++) {
        entry = fn_80037BBC(unit2, i);
        if (*(u32 *)entry == 0) {
            break;
        }
        player = lbl_802EF4C8[0];
        if (unit2 == NULL) {
            add = 1;
        } else if (unit2 == (void *)player) {
            add = 0;
        } else if ((fn_80105BC0((u8 *)*(void **)((u8 *)unit2 + 0x18C) + 0x1C, 8) != 0) && (bits = fn_8001CB64((u32)entry), add = 0, ((*(u64 *)bits & 0x200ULL) != 0))) {
        } else {
            add = 1;
        }
        if (add != 0) {
            fn_801439F0(dst2, entry, unit2);
        }
    }
    i = 0;
    walk = unit2;
    while (i < 4) {
        slot = (u8 *)walk + 0x1EC;
        if (*(u32 *)((u8 *)walk + 0x1EC) == 0) {
            break;
        }
        player = lbl_802EF4C8[0];
        if (unit2 == NULL) {
            add = 1;
        } else if (unit2 == (void *)player) {
            add = 0;
        } else if ((fn_80105BC0((u8 *)*(void **)((u8 *)unit2 + 0x18C) + 0x1C, 8) != 0) && (bits = fn_8001CB64((u32)slot), add = 0, ((*(u64 *)bits & 0x200ULL) != 0))) {
        } else {
            add = 1;
        }
        if (add != 0) {
            fn_801439F0(dst2, slot, unit2);
        }
        i += 1;
        walk = (u8 *)walk + 8;
    }
    unit2 = *(void **)((u8 *)unit2 + 0x184);
loop2_cond:
    if (unit2 != NULL) {
        goto loop2_body;
    }

    if (fn_8014D8DC(lbl_80330708) != 0) {
        dst3 = *(void **)((u8 *)self + 0x54);
        walk = lbl_803200AC;
        i = 0;
        while (i < 0xC8) {
            if (*(u32 *)walk != 0) {
                fn_801439F0(dst3, walk, NULL);
            }
            i += 1;
            walk = (u8 *)walk + 8;
        }
    }

    fn_80143570(*(void **)((u8 *)self + 0x54));
    q = *(void **)((u8 *)self + 0x54);
    *(s32 *)((u8 *)q + 0x11C) = 2;
    {
        void *cb = (void *)fn_80175924;
        u32 ef0 = lbl_802EF4C8[0];
        *(void **)((u8 *)*(void **)((u8 *)self + 0x54) + 0x120) = cb;
        *(u32 *)((u8 *)*(void **)((u8 *)self + 0x54) + 0x124) = ef0;
    }
    ((ObjB *)*(void **)((u8 *)self + 0x54))->v11();
    fn_801400F4(self, *(void **)((u8 *)self + 0x54));

    p = fn_800C42D8(0x48);
    if (p != NULL) {
        p = fn_80174998(p, 0x260, 0x4C, 0x1F4);
    }
    *(void **)((u8 *)self + 0x58) = p;
    q = *(void **)((u8 *)self + 0x58);
    if (q != NULL) {
        *(s32 *)((u8 *)q + 4) = *(s32 *)((u8 *)q + 4) + 1;
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x58) + 8) = 0x108;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x58) + 0x24) = 8;
    tmp = fn_80143A84(*(void **)((u8 *)self + 0x54));
    q = *(void **)((u8 *)self + 0x58);
    *(void **)((u8 *)q + 0x40) = tmp;
    if (tmp != NULL) {
        *(s32 *)((u8 *)q + 0x44) = *(s32 *)((u8 *)tmp + 4);
    } else {
        *(s32 *)((u8 *)q + 0x44) = 0;
    }
    fn_801400F4(self, *(void **)((u8 *)self + 0x54));
}

#pragma push
#pragma global_optimizer on
#pragma optimization_level 2
extern "C" void *fn_80174998(void *p, s32 x, s32 y, s32 style) {
extern u16 lbl_802951B8[],lbl_80295160[];
s16 width,height;
struct Rect { static void set(void *p,s16 x,s16 y,s16 w,s16 h) {
M2C_FIELD(p,s16 *,0x12)=x; M2C_FIELD(p,s16 *,0x14)=y; M2C_FIELD(p,s16 *,0x16)=w; M2C_FIELD(p,s16 *,0x18)=h; } };
extern u16 lbl_8028FDB0[],lbl_80292230[];
M2C_FIELD(p,void **,0)=lbl_8028FDB0;
M2C_FIELD(p,s32 *,4)=0;
M2C_FIELD(p,void **,0)=lbl_80292230;
M2C_FIELD(p,s16 *,8)=-1;
M2C_FIELD(p,s16 *,10)=x;
M2C_FIELD(p,s16 *,12)=y;
M2C_FIELD(p,s16 *,14)=(s16)x+0x108;
M2C_FIELD(p,s16 *,16)=(s16)y+32;
M2C_FIELD(p,s16 *,18)=0; M2C_FIELD(p,s16 *,20)=0;
M2C_FIELD(p,s16 *,22)=0x108; M2C_FIELD(p,s16 *,24)=32;
M2C_FIELD(p,s16 *,26)=0; M2C_FIELD(p,s16 *,28)=0;
M2C_FIELD(p,u8 *,30)=255; M2C_FIELD(p,u8 *,31)=255; M2C_FIELD(p,u8 *,32)=255; M2C_FIELD(p,u8 *,33)=255;
M2C_FIELD(p,s16 *,34)=style; M2C_FIELD(p,s16 *,36)=0;
M2C_FIELD(p,f32 *,40)=1.0f; M2C_FIELD(p,f32 *,44)=1.0f; M2C_FIELD(p,f32 *,48)=1.0f;
M2C_FIELD(p,u32 *,52)=0; M2C_FIELD(p,u32 *,56)=0;
M2C_FIELD(p,void **,0)=lbl_802951B8;
M2C_FIELD(p,s16 *,0x3c)=0; M2C_FIELD(p,s16 *,0x3e)=0;
Rect::set(p,2,8,(s16)(M2C_FIELD(p,s16 *,0xe)-M2C_FIELD(p,s16 *,0xa))-2,(s16)(M2C_FIELD(p,s16 *,0x10)-M2C_FIELD(p,s16 *,0xc))-8);
M2C_FIELD(p,void **,0)=lbl_80295160;
M2C_FIELD(p,u32 *,0x40)=0;
Rect::set(p,0x54,4,(s16)(M2C_FIELD(p,s16 *,0xe)-M2C_FIELD(p,s16 *,0xa))-6,(s16)(M2C_FIELD(p,s16 *,0x10)-M2C_FIELD(p,s16 *,0xc))-6);
M2C_FIELD(p,s16 *,0x3c)=0; M2C_FIELD(p,s16 *,0x3e)=0;
M2C_FIELD(p,u32 *,0x34)|=0x10;
    return p;
}
#pragma pop

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80174B10(void *panel) {
    /* Restore unit-list cursor, slide unit-item panel off-screen, then release trade item/help widgets. */
    void fn_8013AF08(void *, s16);
    void fn_8014004C(void *, void *);
    void fn_80140258(void *, void *, s16 *, s32);

    struct RefObj {
        virtual void destroy(s32);
        s32 refCount;
    };

    struct ListWidget {
        u8 pad[0x4D];
        u8 active;
        u8 pad4e[2];
        s16 savedCursor;
        u8 pad52[0x2A];
        s32 selectCb;
        s32 selectCbArg;
    };

    struct TradePanel {
        u8 pad[0x40];
        ListWidget *list;
        u8 pad44[0xC];
        RefObj *unitItemPanel;
        RefObj *itemList;
        RefObj *itemHelp;
    };

    TradePanel *self;
    ListWidget *list;
    RefObj *child;
    RefObj *unitItemPanel;
    s16 slidePos[2];
    s16 savedY;
    s32 refs;

    self = (TradePanel *)panel;
    list = self->list;
    fn_8013AF08(list, list->savedCursor);
    list->active = 0;
    list->selectCb = 0;
    list->selectCbArg = 0;
    unitItemPanel = self->unitItemPanel;
    savedY = *(s16 *)((u8 *)unitItemPanel + 0xC);
    slidePos[0] = 0x260;
    slidePos[1] = savedY;
    fn_80140258(self, unitItemPanel, slidePos, 1);

    child = self->unitItemPanel;
    if (child != NULL) {
        refs = child->refCount - 1;
        child->refCount = refs;
        if (refs == 0 && child != NULL) {
            child->destroy(1);
        }
        self->unitItemPanel = (RefObj *)0;
    }
    fn_8014004C(self, self->itemList);
    child = self->itemList;
    if (child != NULL) {
        refs = child->refCount - 1;
        child->refCount = refs;
        if (refs == 0 && child != NULL) {
            child->destroy(1);
        }
        self->itemList = (RefObj *)0;
    }
    fn_8014004C(self, self->itemHelp);
    child = self->itemHelp;
    if (child != NULL) {
        refs = child->refCount - 1;
        child->refCount = refs;
        if (refs == 0 && child != NULL) {
            child->destroy(1);
        }
        self->itemHelp = (RefObj *)0;
    }
}

extern "C" void fn_80174C5C(void *arg0) {
    M2C_UNK fn_80184C7C(void *, s32, s32, s32);
    M2C_UNK fn_80138808(void *, void *);
    void fn_8000C070(void *, s32);
    void *temp_r31;
    void *temp_r3;
    void *temp_r4;

    temp_r31 = arg0;
    temp_r3 = M2C_FIELD(lbl_802EF4C8, void **, 0);
    if (temp_r3 != NULL) {
        fn_80184C7C(temp_r3, 0, 4, 0);
    }
    temp_r3 = M2C_FIELD(lbl_802EF4C8, void **, 4);
    if (temp_r3 != NULL) {
        fn_80184C7C(temp_r3, 0, 4, 0);
    }
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x44);
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, void **, 0x3C);
        if (temp_r4 != NULL) {
            fn_80138808(temp_r3, temp_r4);
        }
    }
    fn_8000C070(temp_r31, 0xB);
}

extern "C" void fn_80174CF4(void *arg0) {
    u32 *fn_80037BD0(s32, s32);
    void fn_80143570(void *);
    void fn_801436AC(void *, void *);
    void fn_80143784(void *, u32);
    void fn_80143C9C(void *);
    void fn_8013FEC0(void *);
    void fn_8000C188(void *);
    void *fn_8000CAA0(void *, void *);
    extern u8 lbl_80294B10[];
    UnitPanelView *right;
    void *list;
    s8 i;
    UnitPanelView *left;
    u32 *item;
    void *self = arg0;
    left = *(UnitPanelView **)((u8 *)self + 0x4C);
    right = *(UnitPanelView **)((u8 *)self + 0x50);
    left->setUnit(lbl_802EF4C8[0]);
    right->setUnit(lbl_802EF4C8[1]);
    list = *(void **)((u8 *)self + 0x54);
    fn_80143784(list, lbl_802EF4C8[0]);
    fn_80143784(list, lbl_802EF4C8[1]);
    fn_80143570(list);
    for (i = 0; i < 8; i++) {
        item = fn_80037BD0(lbl_802EF4C8[0], i);
        if (*item != 0) fn_801436AC(list, item);
    }
    fn_80143C9C(list);
    fn_8013FEC0(self);
    fn_8000CAA0(lbl_80294B10, self);
    fn_8000C188(self);
}

#pragma cplusplus reset

void fn_80174E0C(s32 arg0) {
    void fn_800AAE78(s32, s32, s32, s32);
    void fn_8013FED0(s32);

    fn_800AAE78(arg0, 0xCC, -1, -1);
    fn_8013FED0(arg0);
}

#pragma use_lmw_stmw on
#pragma cplusplus on
/* Handle A/B/X/Y while choosing a trade partner from the unit list. */
extern "C" void fn_80174E4C(void *arg0) {
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *, void *);
    void *fn_8000CAA0(void *, void *);
    u8 fn_80093088(u32);
    u32 fn_8013AC54(void *);
    void fn_8013FDA0(void *);
    void fn_801475FC(void *, s32);
    void fn_801695BC(u32, void *, s32);
    extern u16 lbl_80278080[];
    extern u8 lbl_80294580[];
    extern u32 lbl_802EF4C8[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
    };
    struct VObj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual Vec2s v9() = 0;
        virtual void v10() = 0;
        virtual void v11(u32) = 0;
    };

    void *list;
    u32 selected;
    void *self;
    void *preview;
    register u8 gated;
    register int flags;
    register int btn;
    void *popup;
    u32 posA;
    u32 posB;

    self = arg0;
    list = *(void **)((u8 *)arg0 + 0x40);
    preview = *(void **)((u8 *)arg0 + 0x50);
    selected = fn_8013AC54(list);
    fn_8013FDA0(arg0);
    if (selected != fn_8013AC54(list)) {
        selected = fn_8013AC54(list);
        ((VObj *)preview)->v11(selected);
    }
    flags = lbl_80367110;
    gated = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gated = 1;
    }
    if (!gated) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && selected) {
            if (lbl_802EF4C8[0] == selected) {
                *(Vec2s *)&posA = ((VObj *)list)->v9();
                popup = fn_8000CAA0(lbl_80294580, self);
                *(f32 *)((u8 *)popup + 0x30) = (f32)*(s16 *)&posA;
                *(f32 *)((u8 *)popup + 0x34) = (f32)*((s16 *)&posA + 1);
                *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x3db;
            } else if (fn_80093088(lbl_802EF4C8[0]) && fn_80093088(selected)) {
                *(Vec2s *)&posB = ((VObj *)list)->v9();
                popup = fn_8000CAA0(lbl_80294580, self);
                *(f32 *)((u8 *)popup + 0x30) = (f32)*(s16 *)&posB;
                *(f32 *)((u8 *)popup + 0x34) = (f32)*((s16 *)&posB + 1);
                *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x3e9;
            } else {
                lbl_802EF4C8[1] = selected;
                fn_8000C188(self, lbl_802EF4C8);
                fn_801475FC((u8 *)lbl_80278080 + 0x1dd, 0x64);
            }
        } else if ((btn & 0x800) && selected) {
            fn_801695BC(selected, self, 0x1000000);
            *(u8 *)((u8 *)self + 0x65) = 0xb;
            fn_8000C070(self, 0x31);
        } else if ((btn & 0x400) && selected) {
            fn_8000C070(self, 0xe);
            fn_801475FC((u8 *)lbl_80278080 + 0x3bf, 0x64);
        } else if (btn & 0x200) {
            fn_8000C070(self, 0xc);
            fn_801475FC((u8 *)lbl_80278080 + 0x1ed, 0x64);
        }
    }
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80175124(void *arg0) {
    void *fn_8013FF94(void *, s32, s32);
    void fn_801400F4(void *, void *);
    void fn_8014027C(void *, void *, s16 *, s32);
    void fn_80140258(void *, void *, s16 *, s32);
    void *fn_8013AC54(void *);
    void fn_8013FF00(void *, void *);
    void fn_801658DC(void *, void *);
    extern f32 lbl_8036AB6C;
    extern u16 lbl_80278080[];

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
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11(void *) = 0;
    };

    s16 size0[2];
    s16 size1[2];
    s16 size2[2];
    s16 size3[2];
    void *child104;
    void *panel;
    void *child0;
    void *child;
    void *inv;
    s16 savedY;

    panel = arg0;
    if ((child0 = fn_8013FF94(arg0, 0x100, 0)) == 0) {
        child0 = *(void **)((u8 *)panel + 0x40);
        fn_801400F4(panel, child0);
    }
    if (*(s16 *)((u8 *)child0 + 0xC) != 0x10) {
        size0[0] = *(s16 *)((u8 *)child0 + 0xA);
        size0[1] = 0x10;
        fn_8014027C(panel, child0, size0, 0);
    }
    *(f32 *)((u8 *)child0 + 0x30) = lbl_8036AB6C;
    *(u8 *)((u8 *)child0 + 0x4D) = 1;
    inv = *(void **)((u8 *)panel + 0x4C);
    *(u8 *)((u8 *)inv + 0x78) = 0;
    *(u8 *)((u8 *)inv + 0x4A) = 1;
    if ((child = fn_8013FF94(panel, 0x105, 0)) != 0) {
        savedY = *(s16 *)((u8 *)child + 0xC);
        size1[0] = 0x260;
        size1[1] = savedY;
        fn_80140258(panel, child, size1, 0);
    }
    if ((child = fn_8013FF94(panel, 0x108, 0)) != 0) {
        savedY = *(s16 *)((u8 *)child + 0xC);
        size2[0] = 0x260;
        size2[1] = savedY;
        fn_80140258(panel, child, size2, 0);
    }
    if ((child104 = fn_8013FF94(panel, 0x104, 0)) == 0) {
        child104 = *(void **)((u8 *)panel + 0x50);
        fn_801400F4(panel, child104);
    }
    if (*(s16 *)((u8 *)child104 + 0xA) != 0x138) {
        savedY = *(s16 *)((u8 *)child104 + 0xC);
        size3[0] = 0x138;
        size3[1] = savedY;
        fn_8014027C(panel, child104, size3, 1);
    }
    ((Obj *)child104)->v11(fn_8013AC54(child0));
    fn_8013FF00(panel, child0);
    child = fn_8013FF94(panel, -0x1000, 0);
    if (child != 0) {
        fn_801658DC(child, (u8 *)lbl_80278080 + 0x3F7);
    }
}
extern "C" void fn_801752EC(void *arg0) {
    void *fn_800C42D8(s32);
    void *fn_80179DEC(void *, s16, s16, s32);
    void *fn_80179800(void *, s16, s16, s16, s16, s32);
    void *fn_80174998(void *, s16, s16, s32);
    void *fn_8013AC54(void *);
    void fn_8013AF08(void *, s16);
    void fn_801400F4(void *, void *);
    u8 fn_801EAA88(void);
    void **fn_80037BBC(void *, s32);
    void fn_801439F0(void *, void *, void *);
    u8 fn_80105BC0(void *, u8);
    u32 *fn_8001CB64(u32);
    u8 fn_8014D8DC(void *);
    void fn_80143570(void *);
    void *fn_80143A84(void *);
    s32 fn_801758C4(u32, u32);
    u8 fn_80175924(s32 **, s32);
    extern u32 lbl_802EF4C8[];
    extern u8 lbl_802CA264[];
    extern u8 lbl_80330708[];
    extern u32 lbl_803200AC[];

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
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11(void *) = 0;
    };
    struct ObjB {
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

    u32 count;
    void *slot;
    void **entry;
    void *dst1;
    void *unit1;
    long i;
    void *dst2;
    void *unit2;
    void *p;
    void *q;
    void *tmp;
    void *inner;
    void *self;
    s16 next;
    s16 idx;
    void *dst3;
    s32 add;
    void *walk;
    u32 *bits;
    u32 player;
    u64 zero;

    zero = 0;
    self = arg0;
    inner = *(void **)((u8 *)self + 0x40);
    idx = *(s16 *)((u8 *)inner + 0x4E);
    *(s16 *)((u8 *)inner + 0x50) = idx;
    { void *cb = (void *)fn_801758C4; u32 owner = lbl_802EF4C8[0];
    *(void **)((u8 *)inner + 0x7C) = cb;
    *(u32 *)((u8 *)inner + 0x80) = owner; }
    count = *(u32 *)((u8 *)inner + 0x70);
    idx = *(s16 *)((u8 *)inner + 0x4E);
    if ((u32)idx < count - 1) {
        next = (s16)(idx + 1);
        if ((u32)next < count) {
            fn_8013AF08(inner, next);
        }
    } else {
        next = (s16)(idx - 1);
        if (next >= 0) {
            fn_8013AF08(inner, next);
        }
    }

    p = fn_800C42D8(0x7C);
    if (p != NULL) {
        p = fn_80179DEC(p, 0x260, 0x84, 0x1F4);
    }
    *(void **)((u8 *)self + 0x50) = p;
    q = *(void **)((u8 *)self + 0x50);
    if (q != NULL) {
        *(s32 *)((u8 *)q + 4) = *(s32 *)((u8 *)q + 4) + 1;
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x50) + 0x24) = 8;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x50) + 8) = 0x104;
    ((Obj *)*(void **)((u8 *)self + 0x50))->v11(fn_8013AC54(inner));
    *(u8 *)((u8 *)*(void **)((u8 *)self + 0x50) + 0x48) = 0;
    fn_801400F4(self, *(void **)((u8 *)self + 0x50));

    p = fn_800C42D8(0x12C);
    if (p != NULL) {
        p = fn_80179800(p, 0x260, 0x84, 0x108, 0x110, 0x1F4);
    }
    *(void **)((u8 *)self + 0x54) = p;
    q = *(void **)((u8 *)self + 0x54);
    if (q != NULL) {
        *(s32 *)((u8 *)q + 4) = *(s32 *)((u8 *)q + 4) + 1;
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x54) + 8) = 0x105;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x54) + 0x24) = 8;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x54) + 0x8A) = 2;

    if (fn_801EAA88() == 0) {
        dst1 = *(void **)((u8 *)self + 0x54);
        unit1 = *(void **)lbl_802CA264;
        goto loop1_cond;
    loop1_body:
        for (i = 0; i < 4; i++) {
            entry = fn_80037BBC(unit1, i);
            if (*(u32 *)entry == 0) {
                break;
            }
            player = lbl_802EF4C8[0];
            if (unit1 == NULL) {
                add = 1;
            } else if (unit1 == (void *)player) {
                add = 0;
            } else if (fn_80105BC0((u8 *)*(void **)((u8 *)unit1 + 0x18C) + 0x1C, 8) != 0) {
                bits = fn_8001CB64((u32)entry);
                add = (s32)zero;
                if ((*(u64 *)bits & 0x200ULL) == zero) {
                    add = 1;
                }
            } else {
                add = 1;
            }
            if ((u8)add != 0) {
                fn_801439F0(dst1, entry, unit1);
            }
        }
        i = 0;
        walk = unit1;
        while (i < 4) {
            slot = (u8 *)walk + 0x1EC;
            if (*(u32 *)((u8 *)walk + 0x1EC) == 0) {
                break;
            }
            player = lbl_802EF4C8[0];
            if (unit1 == NULL) {
                add = 1;
            } else if (unit1 == (void *)player) {
                add = 0;
            } else if (fn_80105BC0((u8 *)*(void **)((u8 *)unit1 + 0x18C) + 0x1C, 8) != 0) {
                bits = fn_8001CB64((u32)slot);
                add = (s32)zero;
                if ((*(u64 *)bits & 0x200ULL) == zero) {
                    add = 1;
                }
            } else {
                add = 1;
            }
            if ((u8)add != 0) {
                fn_801439F0(dst1, slot, unit1);
            }
            i += 1;
            walk = (u8 *)walk + 8;
        }
        unit1 = *(void **)((u8 *)unit1 + 0x184);
    loop1_cond:
        if (unit1 != NULL) {
            goto loop1_body;
        }
    }

    dst2 = *(void **)((u8 *)self + 0x54);
    unit2 = *(void **)(lbl_802CA264 + 0x3C);
    goto loop2_cond;
loop2_body:
    for (i = 0; i < 4; i++) {
        entry = fn_80037BBC(unit2, i);
        if (*(u32 *)entry == 0) {
            break;
        }
        player = lbl_802EF4C8[0];
        if (unit2 == NULL) {
            add = 1;
        } else if (unit2 == (void *)player) {
            add = 0;
        } else if (fn_80105BC0((u8 *)*(void **)((u8 *)unit2 + 0x18C) + 0x1C, 8) != 0) {
            bits = fn_8001CB64((u32)entry);
            add = (s32)zero;
            if ((*(u64 *)bits & 0x200ULL) == zero) {
                add = 1;
            }
        } else {
            add = 1;
        }
        if ((u8)add != 0) {
            fn_801439F0(dst2, entry, unit2);
        }
    }
    i = 0;
    walk = unit2;
    while (i < 4) {
        slot = (u8 *)walk + 0x1EC;
        if (*(u32 *)((u8 *)walk + 0x1EC) == 0) {
            break;
        }
        player = lbl_802EF4C8[0];
        if (unit2 == NULL) {
            add = 1;
        } else if (unit2 == (void *)player) {
            add = 0;
        } else if (fn_80105BC0((u8 *)*(void **)((u8 *)unit2 + 0x18C) + 0x1C, 8) != 0) {
            bits = fn_8001CB64((u32)slot);
            add = (s32)zero;
            if ((*(u64 *)bits & 0x200ULL) == zero) {
                add = 1;
            }
        } else {
            add = 1;
        }
        if ((u8)add != 0) {
            fn_801439F0(dst2, slot, unit2);
        }
        i += 1;
        walk = (u8 *)walk + 8;
    }
    unit2 = *(void **)((u8 *)unit2 + 0x184);
loop2_cond:
    if (unit2 != NULL) {
        goto loop2_body;
    }

    if (fn_8014D8DC(lbl_80330708) != 0) {
        dst3 = *(void **)((u8 *)self + 0x54);
        walk = lbl_803200AC;
        i = 0;
        while (i < 0xC8) {
            if (*(u32 *)walk != 0) {
                fn_801439F0(dst3, walk, NULL);
            }
            i += 1;
            walk = (u8 *)walk + 8;
        }
    }

    fn_80143570(*(void **)((u8 *)self + 0x54));
    q = *(void **)((u8 *)self + 0x54);
    *(s32 *)((u8 *)q + 0x11C) = 2;
    {
        void *cb = (void *)fn_80175924;
        u32 ef0 = lbl_802EF4C8[0];
        *(void **)((u8 *)*(void **)((u8 *)self + 0x54) + 0x120) = cb;
        *(u32 *)((u8 *)*(void **)((u8 *)self + 0x54) + 0x124) = ef0;
    }
    ((ObjB *)*(void **)((u8 *)self + 0x54))->v11();

    p = fn_800C42D8(0x48);
    if (p != NULL) {
        p = fn_80174998(p, 0x260, 0x4C, 0x1F4);
    }
    *(void **)((u8 *)self + 0x58) = p;
    q = *(void **)((u8 *)self + 0x58);
    if (q != NULL) {
        *(s32 *)((u8 *)q + 4) = *(s32 *)((u8 *)q + 4) + 1;
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x58) + 8) = 0x108;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x58) + 0x24) = 8;
    tmp = fn_80143A84(*(void **)((u8 *)self + 0x54));
    q = *(void **)((u8 *)self + 0x58);
    *(void **)((u8 *)q + 0x40) = tmp;
    if (tmp != NULL) {
        *(s32 *)((u8 *)q + 0x44) = *(s32 *)((u8 *)tmp + 4);
    } else {
        *(s32 *)((u8 *)q + 0x44) = 0;
    }
}
#pragma cplusplus reset

s32 fn_801758C4(u32 arg0, u32 arg1) {
    u8 fn_80093088(u32);

    if (arg0 == arg1) {
        return 0;
    }
    if (fn_80093088(arg0) != 0 && fn_80093088(arg1) != 0) {
        return 0;
    }
    return 1;
}

u8 fn_80175924(s32 **arg0, s32 arg1) {
    s32 *temp_r5;

    temp_r5 = *arg0;
    return fn_80093DA8(arg1, *temp_r5, temp_r5);
}

void fn_80175954(void *arg0) {
void *fn_80024398(void *, void *, s32);
u8 fn_8011AC10(void); u32 fn_8013FF94(void *, s32, s32);
void fn_801658DC(u32, void *); void *fn_80175A2C(void); void *fn_80175CA0(void); u8 fn_801EAA88(void);
extern u16 lbl_80278080[]; extern const f32 lbl_8036AB78; extern const f32 lbl_8036AB7C;
struct Params { u8 pad[8]; s16 x,y,z; u8 padE[6]; s16 a; u8 pad16[2]; f32 scale; u8 pad1c[2]; s16 mode; };
void *self; struct Params *obj; u32 ret;
f32 value=lbl_8036AB78;
self=arg0;
*(f32*)((u8*)*(void**)((u8*)self+0x40)+0x30)=value;
*(u8*)((u8*)*(void**)((u8*)self+0x4c)+0x78)=1;
*(u8*)((u8*)*(void**)((u8*)self+0x4c)+0x4a)=0;
if(fn_8011AC10()!=0 || fn_801EAA88()!=0) obj=(struct Params*)fn_80175CA0(); else obj=(struct Params*)fn_80175A2C();
obj->x=0x144;
obj->y=0xa4;
value=lbl_8036AB7C;
obj->z=0xc8;
obj->a=0;
obj->scale=value;
obj->mode=4;
*(void**)((u8*)self+0x5c)=fn_80024398(obj,self,0);
ret=fn_8013FF94(self,-0x1000,0);
if(ret) fn_801658DC(ret,(u8*)lbl_80278080+0x1fd);
}

void *fn_80175A2C(void) {
    void *fn_800C42D8(u32);
    extern u8 lbl_802845E8[];
    extern u8 lbl_8028459C[], lbl_80291FF8[], lbl_80292090[], lbl_802920E0[];
    extern u8 lbl_802945DC[], lbl_80294B38[], lbl_80294BD0[], lbl_80294C68[];
    extern u8 lbl_80294E90[], lbl_80294EE0[], lbl_80294F30[], lbl_80294F80[];
    extern u8 lbl_80294FD0[], lbl_80295020[], lbl_80295070[], lbl_802950C0[], lbl_80295110[];
    extern s8 lbl_803681A0, lbl_803681A8, lbl_803681B0, lbl_803681B8;
    extern s8 lbl_803681C4, lbl_803681CC, lbl_803681D4, lbl_803681DC, lbl_803681E4;
    extern void *lbl_803681A4, *lbl_803681AC, *lbl_803681B4;
    extern void * volatile lbl_803681BC;
    extern void *lbl_803681C8, *lbl_803681D0, *lbl_803681D8, *lbl_803681E0, *lbl_803681E8;
    extern f32 lbl_8036AB70;
    void *p;

    if (!lbl_803681A0) {
        lbl_803681A4 = lbl_802950C0;
        lbl_803681A0 = 1;
    }
    if (!lbl_803681A8) {
        lbl_803681AC = lbl_80295070;
        lbl_803681A8 = 1;
    }
    if (!lbl_803681B0) {
        lbl_803681B4 = lbl_80295020;
        lbl_803681B0 = 1;
    }
    if (!lbl_803681B8) {
        lbl_803681BC = lbl_8028459C;
        lbl_803681BC = lbl_80292090;
        lbl_803681BC = lbl_80295110;
        lbl_803681BC = lbl_80294FD0;
        lbl_803681B8 = 1;
    }
    if (!lbl_803681C4) {
        lbl_803681C8 = lbl_80294F80;
        lbl_803681C4 = 1;
    }
    if (!lbl_803681CC) {
        lbl_803681D0 = lbl_80294F30;
        lbl_803681CC = 1;
    }
    if (!lbl_803681D4) {
        lbl_803681D8 = lbl_80294EE0;
        lbl_803681D4 = 1;
    }
    if (!lbl_803681DC) {
        lbl_803681E0 = lbl_80294E90;
        lbl_803681DC = 1;
    }
    if (!lbl_803681E4) {
        lbl_803681E8 = lbl_80294C68;
        lbl_803681E4 = 1;
    }
    p = fn_800C42D8(0x24);
    if (p) {
        M2C_FIELD(p, void **, 4) = lbl_802845E8;
        M2C_FIELD(p, void **, 0) = lbl_802945DC;
        M2C_FIELD(p, void **, 4) = lbl_802920E0;
        M2C_FIELD(p, s16 *, 8) = 0;
        M2C_FIELD(p, s16 *, 0xC) = 0x80;
        M2C_FIELD(p, s16 *, 0xA) = 0;
        M2C_FIELD(p, s16 *, 0xE) = 0;
        M2C_FIELD(p, s16 *, 0x10) = 2;
        M2C_FIELD(p, s16 *, 0x12) = 0xC;
        M2C_FIELD(p, s16 *, 0x14) = 0x10;
        M2C_FIELD(p, s16 *, 0x16) = 0;
        M2C_FIELD(p, f32 *, 0x18) = lbl_8036AB70;
        M2C_FIELD(p, s16 *, 0x1C) = 0x20;
        M2C_FIELD(p, s16 *, 0x1E) = 4;
        M2C_FIELD(p, void **, 4) = lbl_80291FF8;
        M2C_FIELD(p, s16 *, 0x20) = 2;
        M2C_FIELD(p, void **, 4) = lbl_80294BD0;
        M2C_FIELD(p, void **, 4) = lbl_80294B38;
    }
    return p;
}

void *fn_80175C34(void *arg0, s16 arg1) {
    void fn_800C428C(void *);
    extern void *lbl_80294BD0[];
    extern void *lbl_80291FF8[];
    extern void *lbl_802920E0[];

    if (arg0 != NULL) {
        *(void **)((u8 *)arg0 + 4) = lbl_80294BD0;
        if (arg0 != NULL) {
            *(void **)((u8 *)arg0 + 4) = lbl_80291FF8;
            if (arg0 != NULL) {
                *(void **)((u8 *)arg0 + 4) = lbl_802920E0;
            }
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void *fn_80175CA0(void) {
    void *fn_800C42D8(u32);
    extern u8 lbl_802845E8[], lbl_802920E0[], lbl_802945C0[], lbl_80291FF8[], lbl_80294BD0[];
    extern u8 lbl_802950C0[], lbl_80295070[], lbl_80295020[], lbl_80294F80[], lbl_80294F30[];
    extern u8 lbl_8028459C[], lbl_80292090[], lbl_80295110[], lbl_80294FD0[];
    extern s8 lbl_8036816C, lbl_80368174, lbl_8036817C, lbl_80368184, lbl_80368190, lbl_80368198;
    extern void *lbl_80368170, *lbl_80368178, *lbl_80368180, *lbl_80368194, *lbl_8036819C;
    extern void * volatile lbl_80368188;
    extern const f32 lbl_8036AB70;
    void *p;

    if (!lbl_8036816C) {
        lbl_80368170 = lbl_802950C0;
        lbl_8036816C = 1;
    }
    if (!lbl_80368174) {
        lbl_80368178 = lbl_80295070;
        lbl_80368174 = 1;
    }
    if (!lbl_8036817C) {
        lbl_80368180 = lbl_80295020;
        lbl_8036817C = 1;
    }
    if (!lbl_80368184) {
        lbl_80368188 = lbl_8028459C;
        lbl_80368188 = lbl_80292090;
        lbl_80368188 = lbl_80295110;
        lbl_80368188 = lbl_80294FD0;
        lbl_80368184 = 1;
    }
    if (!lbl_80368190) {
        lbl_80368194 = lbl_80294F80;
        lbl_80368190 = 1;
    }
    if (!lbl_80368198) {
        lbl_8036819C = lbl_80294F30;
        lbl_80368198 = 1;
    }
    p = fn_800C42D8(0x24);
    if (p) {
        M2C_FIELD(p, void **, 4) = lbl_802845E8;
        M2C_FIELD(p, void **, 0) = lbl_802945C0;
        M2C_FIELD(p, void **, 4) = lbl_802920E0;
        M2C_FIELD(p, s16 *, 8) = 0;
        M2C_FIELD(p, s16 *, 0xA) = 0;
        M2C_FIELD(p, s16 *, 0xC) = 0x80;
        M2C_FIELD(p, s16 *, 0xE) = 0;
        M2C_FIELD(p, s16 *, 0x10) = 2;
        M2C_FIELD(p, s16 *, 0x12) = 0xC;
        M2C_FIELD(p, s16 *, 0x14) = 0x10;
        M2C_FIELD(p, s16 *, 0x16) = 0;
        M2C_FIELD(p, f32 *, 0x18) = lbl_8036AB70;
        M2C_FIELD(p, s16 *, 0x1C) = 0x20;
        M2C_FIELD(p, s16 *, 0x1E) = 4;
        M2C_FIELD(p, void **, 4) = lbl_80291FF8;
        M2C_FIELD(p, s16 *, 0x20) = 2;
        M2C_FIELD(p, void **, 4) = lbl_80294BD0;
    }
    return p;
}

#pragma cplusplus on
extern "C" void fn_80175E3C(void *panel) {
    void fn_8000C070(void *, s32);
    void fn_8002833C(void *, u32);
    void fn_80138808(void *, u32);
    u32 fn_8013AC54(void *);
    void fn_8013FDA0(void *);
    void fn_80140210(void *, void *, s32);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_801475FC(void *, s32);
    void fn_801694AC(u32, void *);
    void fn_801695BC(u32, void *, s32);
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;

    struct VObj {
        virtual void v0();
        virtual void v1();
        virtual void v3();
        virtual void v2();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11(u32);
    };

    // Unit list cursor: refresh portrait on change; A bind, Y/X helpers, B cancel.
    s16 slidePos[2];
    s32 btn;
    register u8 gate;
    register int flags;
    s16 savedY;
    unsigned int unit;
    void *infoPanel;
    void *portrait;

    unit = fn_8013AC54(*(void **)((u8 *)panel + 0x40));
    fn_8013FDA0(panel);
    if (unit != fn_8013AC54(*(void **)((u8 *)panel + 0x40))) {
        unit = fn_8013AC54(*(void **)((u8 *)panel + 0x40));
        infoPanel = *(void **)((u8 *)panel + 0x4C);
        ((VObj *)infoPanel)->v11(unit);
        fn_80138808(*(void **)((u8 *)panel + 0x44), unit);
    }
    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        register btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && (unit)) {
            fn_8002833C(lbl_802EF4C8, unit);
            infoPanel = *(void **)((u8 *)panel + 0x4C);
            *(u8 *)((u8 *)infoPanel + (int)0x78) = 1;
            *(u8 *)((u8 *)*(void **)((u8 *)panel + (u32)0x4C) + 0x4A) = 0;
            portrait = *(void **)((u8 *)panel + 0x44);
            savedY = *(s16 *)((u8 *)portrait + 0xC);
            slidePos[0] = 0x260;
            slidePos[1] = savedY;
            fn_80140258(panel, portrait, slidePos, 1);
            fn_80140210(panel, *(void **)((u8 *)panel + 0x48), 0);
            fn_8000C070(panel, 6);
            fn_801475FC((u8 *)lbl_80278080 + 0x1DD, 0x64);
        } else if ((btn & 0x800) && (unit)) {
            fn_801695BC(unit, panel, 0x1000000);
            *(u8 *)((u8 *)panel + 0x65) = 5;
            fn_8000C070(panel, 0x31);
        } else if ((btn & 0x400) && (unit)) {
            fn_801694AC(unit, panel);
            *(u8 *)((u8 *)panel + 0x65) = 5;
            fn_8000C070(panel, 0x32);
        } else if (btn & 0x200) {
            fn_8000C070(panel, 0x35);
            fn_801475FC((u8 *)lbl_80278080 + 0x1ED, 0x64);
        }
    }
}

#pragma dont_inline on
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_80176024(void *arg0) {
    f32 fn_8013893C(void *);
    void fn_8013FF00(void *, void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801400F4(void *, void *);
    void fn_80140234(void *, void *, s32);
    void fn_8014027C(void *, void *, s16 *, s32);
    void fn_801658DC(void *, void *);
    extern u16 lbl_80278080[];

    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
    };

    s16 size0[2];
    s16 size1[2];
    void *panel;
    void *child0;
    void *child;
    s16 savedH;

    panel = arg0;
    if ((child0 = fn_8013FF94(arg0, 0x100, 0)) == 0) {
        child0 = *(void **)((u8 *)panel + 0x40);
        fn_801400F4(panel, child0);
    }
    if (*(s16 *)((u8 *)child0 + 0xC) != 0x10) {
        size0[0] = *(s16 *)((u8 *)child0 + 0xA);
        size0[1] = 0x10;
        fn_8014027C(panel, child0, size0, 0);
    }
    *(u8 *)((u8 *)child0 + 0x4D) = 0;
    *(s32 *)((u8 *)child0 + 0x7C) = 0;
    *(s32 *)((u8 *)child0 + 0x80) = 0;
    *(f32 *)((u8 *)child0 + 0x30) = 1.0f;
    if ((child = fn_8013FF94(panel, 0x101, 0)) == 0) {
        child = *(void **)((u8 *)panel + 0x44);
        fn_801400F4(panel, child);
    }
    *(s32 *)((u8 *)child + 0x40) = 0x1003C;
    ((Obj *)child)->v8();
    if (*(s16 *)((u8 *)child + 0xA) != 0x138) {
        savedH = *(s16 *)((u8 *)child + 0xC);
        size1[0] = 0x138;
        size1[1] = savedH;
        fn_8014027C(panel, child, size1, 0);
    }
    if ((child = fn_8013FF94(panel, 0x102, 0)) == 0) {
        child = *(void **)((u8 *)panel + 0x48);
        fn_801400F4(panel, child);
    }
    if (fn_8013893C(child) < 1.0f) {
        fn_80140234(panel, child, 0);
    }
    if ((child = fn_8013FF94(panel, 0x103, 0)) == 0) {
        child = *(void **)((u8 *)panel + 0x4C);
        fn_801400F4(panel, child);
    }
    *(u8 *)((u8 *)child + 0x78) = 0;
    *(u8 *)((u8 *)child + 0x4A) = 1;
    fn_8013FF00(panel, child0);
    child = fn_8013FF94(panel, -0x1000, 0);
    if (child != 0) {
        fn_801658DC(child, (u8 *)lbl_80278080 + 0x411);
    }
}
#pragma cplusplus reset
#pragma global_optimizer reset
#pragma dont_inline reset

#pragma cplusplus on
extern "C" void fn_801761F8(void *arg0) {
#pragma opt_common_subs off
 void *fn_800C42D8(s32);
 void *fn_80179F8C(void *,s16,s16,s16,s16,s32);
 void *fn_80179DEC(void *,s16,s16,s32);
 u8 fn_801EAA88(void);
 void fn_8013B064(void *,void *);
 void fn_801400F4(void *,void *);
 void *fn_8013AC54(void *);
 void fn_80138808(void *,void *);
 void fn_8013FF00(void *,void *);
 u8 *fn_8018D900(s32);
 extern u8 lbl_802CA264[],lbl_8028FDB0[],lbl_80292230[],lbl_80292178[],lbl_80291A3C[];
 extern u16 lbl_80278080[];
 extern f32 lbl_8036AB6C;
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
virtual void v9() = 0;
virtual void v10() = 0;
virtual void v11(void *) = 0;
virtual void v12(s32) = 0;
 };
 void *entry;
 void *p;
 void *hold;
 void *q;
 u8 col[4];
 u8 *color;
 u8 first;
 f32 zero;
 p=fn_800C42D8(0xD8);
 if(p)p=fn_80179F8C(p,0x38,0x10,0x1F0,0x7C,0x226);
 M2C_FIELD(arg0,void * *,0x40)=p;
 q=M2C_FIELD(arg0,void * *,0x40);
 if(q)M2C_FIELD(q,s32 *,4)++;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x40),s16 *,0x24)=8;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x40),s16 *,8)=0x100;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x40),s16 *,0x5A)=0x1C;
 ((Obj *)M2C_FIELD(arg0,void * *,0x40))->v12(3);
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x40),s16 *,0x58)=3;
 if(!fn_801EAA88()) {
 hold=M2C_FIELD(arg0,void * *,0x40);
 entry=M2C_FIELD(lbl_802CA264,void * *,0);
 while(entry){fn_8013B064(hold,entry);entry=M2C_FIELD(entry,void * *,0x184);}
 }
 {void *entry2;void *hold2;
hold2=M2C_FIELD(arg0,void * *,0x40);
 entry2=M2C_FIELD(lbl_802CA264,void * *,0x3C);
 while(entry2){fn_8013B064(hold2,entry2);entry2=M2C_FIELD(entry2,void * *,0x184);}
 }
fn_801400F4(arg0,M2C_FIELD(arg0,void * *,0x40));
 p=fn_800C42D8(0x7C);
 if(p)p=fn_80179DEC(p,0x20,0x84,0x1F4);
 M2C_FIELD(arg0,void * *,0x4C)=p;
 q=M2C_FIELD(arg0,void * *,0x4C);
 if(q)M2C_FIELD(q,s32 *,4)++;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x4C),s16 *,0x24)=8;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x4C),s16 *,8)=0x103;
 ((Obj *)M2C_FIELD(arg0,void * *,0x4C))->v11(fn_8013AC54(M2C_FIELD(arg0,void * *,0x40)));
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x4C),u8 *,0x48)=0;
 fn_801400F4(arg0,M2C_FIELD(arg0,void * *,0x4C));
 p=fn_800C42D8(0x50);
 if(p) {
 init_761F8_base(p,0x130,0x94,0x118,0x40,0x1FE);
 M2C_FIELD(p,void * *,0)=lbl_80292178;M2C_FIELD(p,u8 *,60)=0xFF;
M2C_FIELD(p,u8 *,61)=0xFF;
M2C_FIELD(p,u8 *,62)=0xFF;
M2C_FIELD(p,u8 *,63)=0xFF;M2C_FIELD(p,s32 *,0x40)=0;M2C_FIELD(p,s16 *,0x44)=0;M2C_FIELD(p,s16 *,0x46)=0;((Obj *)p)->v8();
 }
 M2C_FIELD(arg0,void * *,0x48)=p;
 q=M2C_FIELD(arg0,void * *,0x48);
 if(q)M2C_FIELD(q,s32 *,4)++;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x48),s16 *,0x24)=8;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x48),s16 *,8)=0x102;
 q=M2C_FIELD(arg0,void * *,0x48);
 M2C_FIELD(q,u32 *,0x34)|=0x10;
 color=fn_8018D900(2);
 first=color[0]; col[0]=first;col[1]=color[1];col[2]=color[2];col[3]=color[3];
 q=M2C_FIELD(arg0,void * *,0x48);
 if((u8 *)q+0x3C!=col){M2C_FIELD(q,u8 *,0x3C)=first;M2C_FIELD(q,u8 *,0x3D)=col[1];M2C_FIELD(q,u8 *,0x3E)=col[2];M2C_FIELD(q,u8 *,0x3F)=col[3];}
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x48),void * *,0x40)=(u8 *)lbl_80278080+0x2BB;
 fn_801400F4(arg0,M2C_FIELD(arg0,void * *,0x48));
 p=fn_800C42D8(0x54);
 if(p) {
 init_761F8_base(p,0x138,0x12C,0x108,0x55,0x1F4);
 M2C_FIELD(p,void * *,0)=lbl_80291A3C;M2C_FIELD(p,s32 *,0x3C)=0;M2C_FIELD(p,s32 *,0x40)=0x1003C;M2C_FIELD(p,s32 *,0x4C)=0;M2C_FIELD(p,s32 *,0x50)=0;((Obj *)p)->v8();
 }
 M2C_FIELD(arg0,void * *,0x44)=p;
 q=M2C_FIELD(arg0,void * *,0x44);
 if(q)M2C_FIELD(q,s32 *,4)++;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x44),s16 *,8)=0x101;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x44),s16 *,0x24)=8;
 M2C_FIELD(M2C_FIELD(arg0,void * *,0x44),s32 *,0x4C)=1;
 q=M2C_FIELD(arg0,void * *,0x44);
 M2C_FIELD(q,u32 *,0x34)|=0x10;
 fn_80138808(M2C_FIELD(arg0,void * *,0x44),fn_8013AC54(M2C_FIELD(arg0,void * *,0x40)));
 fn_801400F4(arg0,M2C_FIELD(arg0,void * *,0x44));
 fn_8013FF00(arg0,M2C_FIELD(arg0,void * *,0x40));
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma opt_common_subs on
#pragma global_optimizer on
void fn_801766C0(void *arg0) {
    void *fn_800C42D8(s32);
    void fn_800C96F8(void *, void *, s32);
    s32 strlen(char *);
    void fn_801400F4(void *, void *);
    void *fn_8013FF94(void *, s32, s32);
    u8 fn_8011AC10(void);
    u8 fn_801EAA88(void);
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80292230[];
    extern u8 lbl_80293C84[];
    extern u8 lbl_80293C58[];
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];

    void *caption;
    void *found;

    caption = fn_800C42D8(0x5C);
    if (caption != NULL) {
        M2C_FIELD(caption, void **, 0) = lbl_8028FDB0;
        M2C_FIELD(caption, u32 *, 4) = 0;
        M2C_FIELD(caption, void **, 0) = lbl_80292230;
        M2C_FIELD(caption, s16 *, 8) = -1;
        M2C_FIELD(caption, s16 *, 0xA) = 0;
        M2C_FIELD(caption, s16 *, 0xC) = 0x190;
        M2C_FIELD(caption, s16 *, 0xE) = 0x260;
        M2C_FIELD(caption, s16 *, 0x10) = 0x1C0;
        M2C_FIELD(caption, s16 *, 0x12) = 0;
        M2C_FIELD(caption, s16 *, 0x14) = 0;
        M2C_FIELD(caption, s16 *, 0x16) = 0x260;
        M2C_FIELD(caption, s16 *, 0x18) = 0x30;
        M2C_FIELD(caption, s16 *, 0x1A) = 0;
        M2C_FIELD(caption, s16 *, 0x1C) = 0;
        M2C_FIELD(caption, u8 *, 0x1E) = 0xFF;
        M2C_FIELD(caption, u8 *, 0x1F) = 0xFF;
        M2C_FIELD(caption, u8 *, 0x20) = 0xFF;
        M2C_FIELD(caption, u8 *, 0x21) = 0xFF;
        M2C_FIELD(caption, s16 *, 0x22) = 0x64;
        M2C_FIELD(caption, s16 *, 0x24) = 0;
        M2C_FIELD(caption, f32 *, 0x28) = 1.0f;
        M2C_FIELD(caption, f32 *, 0x2C) = 1.0f;
        M2C_FIELD(caption, f32 *, 0x30) = 1.0f;
        M2C_FIELD(caption, u32 *, 0x34) = 0;
        M2C_FIELD(caption, u32 *, 0x38) = 0;
        M2C_FIELD(caption, void **, 0) = lbl_80293C84;
        M2C_FIELD(caption, u32 *, 0x3C) = 0;
        M2C_FIELD(caption, u32 *, 0x40) = 0;
        M2C_FIELD(caption, u32 *, 0x44) = 0;
        M2C_FIELD(caption, u32 *, 0x40) = 0;
        M2C_FIELD(caption, u32 *, 0x48) = 0;
        M2C_FIELD(caption, u8 *, 0x4C) = 1;
        M2C_FIELD(caption, s16 *, 0x4E) = 0;
        M2C_FIELD(caption, s16 *, 0x50) = 0;
        M2C_FIELD(caption, s16 *, 0x52) = 0;
        M2C_FIELD(caption, s16 *, 0x54) = 0;
        M2C_FIELD(caption, void **, 0) = lbl_80293C58;
        M2C_FIELD(caption, u32 *, 0x58) = 1;
        M2C_FIELD(caption, s16 *, 0x4E) = 0x30;
        M2C_FIELD(caption, s16 *, 0x52) = 0x30;
    }
    M2C_FIELD(caption, s16 *, 8) = -0x1000;
    M2C_FIELD(caption, u32 *, 0x48) = 1;
    fn_800C96F8((u8 *)caption + 0x3C, (char *)((u32)lbl_80278080 + 0x424), strlen((char *)((u8 *)lbl_80278080 + 0x424)));
    M2C_FIELD(caption, u32 *, 0x34) |= 0x10;
    M2C_FIELD(caption, u32 *, 0x58) = 1;
    fn_801400F4(arg0, caption);
    lbl_802EF4C8[1] = 0;
    if (fn_8011AC10() != 0 || fn_801EAA88() != 0) {
        found = fn_8013FF94(arg0, -0x1000, 0);
        if (found != NULL) {
            M2C_FIELD(found, u32 *, 0x58) = 0;
        }
    }
}

void fn_80176888(s32 arg0, s32 arg1, f32 farg0, f32 farg1) {
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_80294580[];
    void *temp_r3 = fn_8000CAA0(lbl_80294580, arg1);
    *(f32 *)((u8 *)temp_r3 + 0x30) = farg0;
    *(f32 *)((u8 *)temp_r3 + 0x34) = farg1;
    *(s32 *)((u8 *)temp_r3 + 0x54) = arg0;
}

void fn_801768E4(s32 arg0) {
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_80330D68[];
    
    s32 temp_r5;
    u8 var_r3;

    var_r3 = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) {
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        temp_r5 = *(s32 *)((u8 *)lbl_80367240 + 4);
        if (temp_r5 & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ temp_r5) & 0x0F001F7F) {
            fn_801673D0(lbl_80330D68);
            fn_8000C188(arg0);
        }
    }
}

void fn_80176968(void *arg0) {
    extern u8 lbl_80330D68[];
    extern u32 lbl_80368DC4;
    void fn_8016758C(void *, void *, f32, f32, s32);
    u8 *p;
    int t;

    fn_8016758C(lbl_80330D68, arg0,
                *(f32 *)((u8 *)arg0 + 0x30), *(f32 *)((u8 *)arg0 + 0x34),
                *(s32 *)((u8 *)arg0 + 0x54));
    p = lbl_80330D68;
    t = *(u32 *)p;
    *(u32 *)p = t | lbl_80368DC4;
    *(s16 *)(p + 0xD8) = 1;
}

void *fn_801769C0(void *arg0, s16 arg1) {
    M2C_UNK fn_800C428C(void *);
    extern u8 lbl_80294B38[];
    extern u8 lbl_80294BD0[];
    extern u8 lbl_80291FF8[];
    extern u8 lbl_802920E0[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 4) = lbl_80294B38;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 4) = lbl_80294BD0;
            if (arg0 != NULL) {
                M2C_FIELD(arg0, void **, 4) = lbl_80291FF8;
                if (arg0 != NULL) {
                    M2C_FIELD(arg0, void **, 4) = lbl_802920E0;
                }
            }
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

#pragma cplusplus on
extern "C" void fn_8015AD7C(s32, s32, s32, s16, s32, s32);
extern "C" void fn_80161AA8(s32, s32, s16, s32, s32, void *);
extern "C" s32 fn_80009B80(u8);
/* Draw a list panel's window chrome and a faint horizontal separator above the footer. */
extern "C" void fn_80176A3C(void *arg0, s32 arg1) {
    struct Obj {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual s16 v17() = 0;
        virtual s32 v18() = 0;
        virtual s16 v19() = 0;
        virtual s16 v20() = 0;
        virtual void v21() = 0;
        virtual void v22() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual void v25() = 0;
        virtual void v26() = 0;
        virtual void v27() = 0;
        virtual void v28() = 0;
        virtual void v29() = 0;
        virtual void v30() = 0;
        virtual void v31() = 0;
        virtual void v32() = 0;
        virtual s16 v33(s32) = 0;
    };
    struct Color {
        u8 r, g, b, a;
    };
    s16 y;
    s16 h;
    struct Color col;

    ((Obj *)arg0)->v30();
    y = ((Obj *)arg0)->v19();
    if (y == 0) {
        y = ((Obj *)arg0)->v20() * ((Obj *)arg0)->v33(arg1) + ((Obj *)arg0)->v17() * 2;
    }
    fn_8015AD7C(0, 0, ((Obj *)arg0)->v18(), y, 0xE6, 0x10);
    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
    y = y - ((Obj *)arg0)->v20() - 8;
    h = ((Obj *)arg0)->v18() - 0x10;
    col.r = 0xFF;
    col.g = 0xFF;
    col.b = 0xFF;
    col.a = 0x33;
    fn_80161AA8(8, y, h + 8, y, 0x10, &col);
}

#pragma cplusplus on
extern "C" void fn_80176BB4(s32 arg0, void *arg1) {
    void fn_80009B80(u8);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000B908(u8);
    void fn_8008AB7C(s32, s32, s16, s32, s32, s32, s32);
    void fn_8008BF68(s16, s16, s32);
    extern f32 lbl_8036AB80;
    extern f32 lbl_8036AB74;
    extern f32 lbl_8036AB84;
    struct Obj {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void v18() = 0;
        virtual void v19() = 0;
        virtual s32 v20() = 0;
        virtual void v21() = 0;
        virtual void v22() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual void v25() = 0;
        virtual void v26() = 0;
        virtual void v27() = 0;
        virtual void v28() = 0;
        virtual void v29() = 0;
        virtual void v30() = 0;
        virtual s32 v31() = 0;
        virtual void v32() = 0;
        virtual void v33() = 0;
        virtual void v34() = 0;
        virtual s32 v35() = 0;
    };
    s32 temp_r31;
    s32 temp_r30;
    s16 temp_r29;
    s16 var_r28;
    s32 var_r25;
    bool flag;
    void *tmp;
    u8 *p;

    ((Obj *)arg0)->v30();
    p = (u8 *)arg1;
    p += (s8)p[0x62];
    tmp = fn_8000B908(p[0x40]);
    temp_r29 = *(s16 *)((u8 *)tmp + 0x30);
    p = (u8 *)arg1;
    p += (s8)*((u8 *)arg1 + 0x62);
    tmp = fn_8000B908(p[0x40]);
    var_r28 = *(s16 *)((u8 *)tmp + 0x32);
    temp_r30 = ((Obj *)arg0)->v35();
    temp_r31 = ((Obj *)arg0)->v20();
    if ((s8)*((u8 *)arg1 + 0x62) == ((s8)*((u8 *)arg1 + 0x60) - 1)) {
        var_r28 = (s16)(var_r28 + 6);
    }
    if (*(s16 *)((u8 *)arg1 + 0x3A) < 0) {
        *(s16 *)((u8 *)arg1 + 0x38) = temp_r29;
        *(s16 *)((u8 *)arg1 + 0x3A) = var_r28;
    } else {
        s32 x;
        s32 t;
        s32 r;
        x = *(s16 *)((u8 *)arg1 + 0x38);
        t = temp_r29 + 1;
        r = (s16)var_r28;
        x = x + t;
        *(s16 *)((u8 *)arg1 + 0x38) = x / 2;
        t = r + 1;
        x = *(s16 *)((u8 *)arg1 + 0x3A);
        *(s16 *)((u8 *)arg1 + 0x3A) = (x + t) / 2;
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036AB80);
    flag = false;
    if (*((u8 *)arg1 + 0x2D) == 0 && *((u8 *)arg1 + 0x2E) == 0) {
        flag = true;
    }
    fn_80009B80(flag ? 0x80 : 0x40);
    fn_8000A248();
    {
        s32 flag2 = 0;
        if (*((u8 *)arg1 + 0x2D) == 0 && *((u8 *)arg1 + 0x2E) == 0) {
            flag2 = 1;
        }
        fn_8008BF68(*(s16 *)((u8 *)arg1 + 0x38), *(s16 *)((u8 *)arg1 + 0x3A), flag2);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036AB74);
    fn_8000A248();
    var_r25 = 0;
    if (*((u8 *)arg1 + 0x2D) == 0 && *((u8 *)arg1 + 0x2E) == 0) {
        var_r25 = 1;
    }
    {
        Obj *self = (Obj *)arg0;
        s32 width = (s16)temp_r30;
        arg0 = width;
        fn_8008AB7C((width >> 1) + (temp_r29 - (s16)self->v31()), (s16)var_r28 + ((s16)temp_r31 >> 1), (s16)width, 0x17, 0x19, 0x4C, var_r25);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036AB84);
    fn_8000A248();
    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
}
#pragma cplusplus reset

extern "C" void fn_80176DDC(s32 arg0, void *arg1) {
    void fn_8013E300(void);
    void *fn_8000C0C0(void *);
    u8 temp_r0;

    fn_8013E300();
    temp_r0 = *(u8 *)((u8 *)fn_8000C0C0(lbl_80294604) + 0x64);
    if ((s8)temp_r0 < 0) {
        return;
    }
    *(s8 *)((u8 *)arg1 + 0x62) = (s8)temp_r0;
}

#pragma cplusplus reset

void fn_80176E24(s32 arg0, void *arg1) {
    extern u16 lbl_80294604[];
    void *fn_8000C0C0(u16 *, void *);
    void fn_8013E2C8(s32, void *);
    void *res;

    res = fn_8000C0C0(lbl_80294604, arg1);
    *(u8 *)((u8 *)res + 0x64) = *(u8 *)((u8 *)arg1 + 0x62);
    fn_8013E2C8(arg0, arg1);
}

void fn_80176E78(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x431);
}

void *fn_80176EA4(void) {
    extern u16 lbl_80278080[];
    return (u8 *)lbl_80278080 + 0x43a;
}

s32 fn_80176EB4(s32 unused, s32 parent) {
void *fn_800C42D8(u32);
void fn_80024398(void *,s32,s32);
extern u8 lbl_802845E8[],lbl_802920E0[],lbl_802945AC[],lbl_80294CB8[];
extern u8 lbl_80294E40[],lbl_80294DF0[],lbl_80294DA0[],lbl_80294D50[];
extern s8 lbl_8036814C,lbl_80368154,lbl_8036815C,lbl_80368164;
extern void *lbl_80368150,*lbl_80368158,*lbl_80368160,*lbl_80368168;
extern f32 lbl_8036AB88;
void *p;
if(!lbl_8036814C){lbl_80368150=lbl_80294E40;lbl_8036814C=1;}
if(!lbl_80368154){lbl_80368158=lbl_80294DF0;lbl_80368154=1;}
if(!lbl_8036815C){lbl_80368160=lbl_80294DA0;lbl_8036815C=1;}
if(!lbl_80368164){lbl_80368168=lbl_80294D50;lbl_80368164=1;}
p=fn_800C42D8(32);
if(p){
M2C_FIELD(p,void **,4)=lbl_802845E8;
M2C_FIELD(p,void **,0)=lbl_802945AC;
M2C_FIELD(p,void **,4)=lbl_802920E0;
M2C_FIELD(p,s16 *,8)=0; M2C_FIELD(p,s16 *,10)=0;
M2C_FIELD(p,s16 *,12)=128; M2C_FIELD(p,s16 *,14)=0;
M2C_FIELD(p,s16 *,16)=2; M2C_FIELD(p,s16 *,18)=12;
M2C_FIELD(p,s16 *,20)=16; M2C_FIELD(p,s16 *,22)=0;
M2C_FIELD(p,f32 *,24)=0.0f;
M2C_FIELD(p,s16 *,28)=32; M2C_FIELD(p,s16 *,30)=4;
M2C_FIELD(p,void **,4)=lbl_80294CB8;
}
M2C_FIELD(p,s16 *,8)=0x19a; M2C_FIELD(p,s16 *,10)=0xdc;
M2C_FIELD(p,s16 *,12)=0x90; M2C_FIELD(p,s16 *,20)=0;
M2C_FIELD(p,f32 *,24)=190.0f;
M2C_FIELD(p,s16 *,30)=4;
fn_80024398(p,parent,0);return 4;
}

#pragma cplusplus on
extern "C" void fn_80177028(void *self, void *host, void *slot) {
    void fn_80007124(s32);
    void fn_80007220(s32, f32);
    void fn_80007668(s32 *);
    void fn_80007858(f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B80(u8);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800102BC(s32, f32);
    s16 fn_80010B78(s32, s32, f32);
    s32 *fn_8018D900(s32);
    extern f32 lbl_8036AB6C;
    extern f32 lbl_8036AB8C;

    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual s32 getLabel(void *) = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void draw() = 0;
    };
    struct Host {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void v18() = 0;
        virtual void v19() = 0;
        virtual s16 getInnerH() = 0;
        virtual void v21() = 0;
        virtual void v22() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual void v25() = 0;
        virtual void v26() = 0;
        virtual void v27() = 0;
        virtual void v28() = 0;
        virtual void v29() = 0;
        virtual void v30() = 0;
        virtual void v31() = 0;
        virtual void v32() = 0;
        virtual void v33() = 0;
        virtual void v34() = 0;
        virtual s16 getInnerW() = 0;
    };

    s32 colorSel;
    s32 colorDim;
    s32 hostH;
    s16 yOff;
    s32 label;
    s16 hostW;
    f32 drawX;
    f32 drawY;
    s32 xPad;
    s16 slotX;
    s16 slotY;

    ((Obj *)self)->draw();

    hostH = ((Host *)*(void **)((u8 *)host + 0x3c))->getInnerH();
    yOff = (s16)((hostH - fn_800102BC(-1, lbl_8036AB6C)) >> 1);

    label = ((Obj *)*(void **)((u8 *)slot + 0x34))->getLabel(slot);

    hostW = ((Host *)*(void **)((u8 *)host + 0x3c))->getInnerW();

    xPad = hostW - fn_80010B78(label, -1, lbl_8036AB6C);
    slotY = *(s16 *)((u8 *)slot + 0x32);
    slotX = *(s16 *)((u8 *)slot + 0x30);
    drawY = (f32)(slotY + 6);
    drawX = (f32)(slotX + (xPad >> 1));

    fn_80007898(6);
    fn_80007858(drawX, drawY + (f32)yOff);

    if (*(u8 *)((u8 *)slot + 0x39) == 2) {
        colorSel = *fn_8018D900(0);
        fn_80007668(&colorSel);
    } else {
        colorDim = *fn_8018D900(6);
        fn_80007668(&colorDim);
        fn_80007220(1, lbl_8036AB8C);
    }
    fn_80007124(label);
    fn_80007884();
    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
}
#pragma cplusplus reset
void fn_801771FC(void) {
    void fn_8013E300(void);
    void *fn_8000C0C0(u16 *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, u8 *);

    extern u16 lbl_80294604[];
    extern u16 lbl_80278080[];

    fn_8013E300();
    {
        u32 r = fn_8013FF94(fn_8000C0C0(lbl_80294604), -0x1000, 0);
        if (r != 0) {
            fn_801658DC(r, (u8 *)lbl_80278080 + 0x457);
        }
    }
}

void fn_8017724C(void *arg0) {
    void fn_8013E2C8(void *);
    void *fn_8000C0C0(u16 *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, u8 *);

    extern u16 lbl_80294604[];
    extern u16 lbl_80278080[];

    fn_8013E2C8(arg0);
    {
        u32 r = fn_8013FF94(fn_8000C0C0(lbl_80294604), -0x1000, 0);
        if (r != 0) {
            fn_801658DC(r, (u8 *)lbl_80278080 + 0x1FD);
        }
    }
}

void fn_8017729C(void) {
    fn_8000E0E4(&lbl_80278080[0x235]);
}

extern u16 lbl_80278080[257];
void *fn_801772C8(void) {
    return &lbl_80278080[0x23A];
}

u8 fn_801772D8(void) {
    extern u8 lbl_80330708[];
    s32 result = 0;

    if (lbl_80330708[0x51] != 0) {
        result = 2;
    }
    return (u8)result;
}

s32 fn_801772FC(s32 unused, void *parent, void *entry) {
void *fn_8000CAA0(void *,void *);
void *fn_8000C0C0(void *);
void fn_8000C070(void *,s32);
void fn_8000C5B8(s32);
extern u8 lbl_80294580[];
extern u16 lbl_80278080[];
extern u16 lbl_80294604[];
extern u32 lbl_802EF4C8[];
void *popup;
void *panel;
f32 x,y;
if(*(u8*)((u8*)entry+0x39)==2) {
x=(f32)(*(s16*)((u8*)parent+0x30)+*(s16*)((u8*)entry+0x30));
y=(f32)(*(s16*)((u8*)parent+0x32)+*(s16*)((u8*)entry+0x32));
popup=fn_8000CAA0(lbl_80294580,parent);
*(f32*)((u8*)popup+0x30)=x;
*(f32*)((u8*)popup+0x34)=y;
*(void**)((u8*)popup+0x54)=(u8*)lbl_80278080+0x47E;
return 0;
}
panel=fn_8000C0C0(lbl_80294604);
*(void**)((u8*)panel+0x60)=parent;
*((u8*)lbl_802EF4C8+8)=0x8B;
fn_8000C070(panel,0x30);
fn_8000C5B8(*(s32*)((u8*)panel+0x5C));
return 4;
}

void fn_80177404(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x491);
}

void *fn_80177430(void) {
    extern u16 lbl_80278080[];
    return (u8 *)lbl_80278080 + 0x49b;
}

s32 fn_80177440(s32 arg0, s32 arg1) {
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    void fn_8000C5B8(s32);
    extern u16 lbl_80294604[];
    extern u32 lbl_802EF4C8[];
    void *temp;

    temp = fn_8000C0C0(lbl_80294604);
    *(s32 *)((u8 *)temp + 0x60) = arg1;
    *((u8 *)lbl_802EF4C8 + 8) = 0x8A;
    fn_8000C070(temp, 0x2F);
    fn_8000C5B8(*(s32 *)((u8 *)temp + 0x5C));
    return 4;
}

void fn_801774A8(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x4a5);
}

void *fn_801774D4(void) {
    extern u16 lbl_80278080[];
    return (u8 *)lbl_80278080 + 0x4af;
}

s32 fn_801774E4(s32 arg0, s32 arg1) {
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    void fn_8000C5B8(s32);
    extern u16 lbl_80294604[];
    extern u32 lbl_802EF4C8[];
    void *temp;

    temp = fn_8000C0C0(lbl_80294604);
    *(s32 *)((u8 *)temp + 0x60) = arg1;
    *((u8 *)lbl_802EF4C8 + 8) = 0x89;
    fn_8000C070(temp, 0x2E);
    fn_8000C5B8(*(s32 *)((u8 *)temp + 0x5C));
    return 4;
}

void fn_8017754C(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x4b9);
}

void *fn_80177578(void) {
    extern u16 lbl_80278080[];
    return (u8 *)lbl_80278080 + 0x4c3;
}

s32 fn_80177588(s32 arg0, s32 arg1) {
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    void fn_8000C5B8(s32);
    extern u16 lbl_80294604[];
    extern u32 lbl_802EF4C8[];
    void *temp;

    temp = fn_8000C0C0(lbl_80294604);
    *(s32 *)((u8 *)temp + 0x60) = arg1;
    *((u8 *)lbl_802EF4C8 + 8) = 0x88;
    fn_8000C070(temp, 0x2D);
    fn_8000C5B8(*(s32 *)((u8 *)temp + 0x5C));
    return 4;
}

void fn_801775F0(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x4cd);
}

void *fn_8017761C(void) {
    return (u8 *)lbl_80278080 + 0x4d7;
}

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
s32 fn_8017762C(void) {
    extern u32 lbl_802EF4C8[];
    enum { A = 0, B = 2 }; return (u8)(!Chk_8017762C((u8 *)lbl_802EF4C8[0], 0x20000000000ULL, 0x200) ? A : B);
}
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
s32 fn_80177784(s32 unused, void *parent, void *entry) {
    void *fn_8000CAA0(void *, void *);
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *popup;
    f32 x;
    f32 y;

    if (*(u8 *)((u8 *)entry + 0x39) == 2) {
        x = (f32)(*(s16 *)((u8 *)parent + 0x30) + *(s16 *)((u8 *)entry + 0x30));
        y = (f32)(*(s16 *)((u8 *)parent + 0x32) + *(s16 *)((u8 *)entry + 0x32));
        popup = fn_8000CAA0(lbl_80294580, parent);
        *(f32 *)((u8 *)popup + 0x30) = x;
        *(f32 *)((u8 *)popup + 0x34) = y;
        *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x4E0;
        return 0;
    }
    *((u8 *)lbl_802EF4C8 + 8) = 0x87;
    return 6;
}

#pragma use_lmw_stmw on
#pragma cplusplus on
/* Draw a centered UI slot label, with optional leading icon. */
extern "C" void fn_80177854(void *self, void *host, void *slot) {
    void fn_80007124(s32);
    void fn_80007220(s32, f32);
    void fn_80007668(s32 *);
    void fn_80007858(f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B80(u8);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800102BC(s32, f32);
    s16 fn_80010B78(s32, s32, f32);
    void fn_8005AC24(void *, s32, s32, s32);
    s32 *fn_8018D900(s32);
    extern u8 lbl_802F0308[];
    extern f32 lbl_8036AB6C;
    extern f32 lbl_8036AB8C;

    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual s32 getLabel(void *) = 0;
        virtual s32 getIconId() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void draw() = 0;
    };
    struct Host {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void v18() = 0;
        virtual void v19() = 0;
        virtual s16 getInnerH() = 0;
        virtual void v21() = 0;
        virtual void v22() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual void v25() = 0;
        virtual void v26() = 0;
        virtual void v27() = 0;
        virtual void v28() = 0;
        virtual void v29() = 0;
        virtual void v30() = 0;
        virtual void v31() = 0;
        virtual void v32() = 0;
        virtual void v33() = 0;
        virtual void v34() = 0;
        virtual s16 getInnerW() = 0;
    };

    s32 packedColor;
    s32 hostH;
    s16 yOff;
    s16 iconYOff;
    s32 label;
    s16 hostW;
    f32 drawX;
    f32 drawY;
    s16 iconPad;
    s32 xPad;

    ((Obj *)self)->draw();

    {
        s32 v = ((Obj *)*(void **)((u8 *)slot + 0x34))->getIconId();
        void *p3c = *(void **)((u8 *)host + 0x3c);
        iconPad = v != 0 ? 0x18 : 0;
        hostH = ((Host *)p3c)->getInnerH();
    }

    yOff = (s16)((hostH - fn_800102BC(-1, lbl_8036AB6C)) >> 1);

    iconYOff = (s16)((((Host *)*(void **)((u8 *)host + 0x3c))->getInnerH() - 0x18) >> 1);

    label = ((Obj *)*(void **)((u8 *)slot + 0x34))->getLabel(slot);

    hostW = ((Host *)*(void **)((u8 *)host + 0x3c))->getInnerW();

    xPad = hostW - fn_80010B78(label, -1, lbl_8036AB6C);
    drawX = (f32)(*(s16 *)((u8 *)slot + 0x30) + (xPad >> 1));
    drawY = (f32)*(s16 *)((u8 *)slot + 0x32);

    fn_80007898(6);
    fn_80007858(drawX + (f32)iconPad, drawY + (f32)yOff);

    if (*(u8 *)((u8 *)slot + 0x39) == 2) {
        packedColor = *fn_8018D900(0);
        fn_80007668(&packedColor);
    } else {
        fn_80007220(1, lbl_8036AB8C);
    }

    fn_80007124(label);
    fn_80007884();

    if (((Obj *)*(void **)((u8 *)slot + 0x34))->getIconId() != 0) {
        fn_8005AC24(lbl_802F0308, (s32)drawX, (s32)(drawY + (f32)iconYOff), ((Obj *)*(void **)((u8 *)slot + 0x34))->getIconId());
    }

    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
}
#pragma cplusplus reset
void fn_80177AD4(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x4ed);
}

void *fn_80177B00(void) {
    extern u16 lbl_80278080[];
    return (u8 *)lbl_80278080 + 0x4f6;
}

u8 fn_80177B10(void) {
    u8 fn_80091F70(void *, void *);
    extern u32 lbl_802EF4C8[];
    u8 *p;
    void *base;
    u8 found;
    s32 i;
    void *slot;
    s32 ret;

    found = 0;
    i = 0;
    base = (void *)lbl_802EF4C8[0];
    p = (u8 *)base;
    while (i < 4) {
        slot = *(void **)(p + 0x1EC);
        if (slot == 0) {
            break;
        }
        if (fn_80091F70(base, slot) != 0) {
            found = 1;
            break;
        }
        i += 1;
        p += 8;
    }
    ret = 2;
    if (found != 0) {
        ret = 0;
    }
    return ret;
}

/* If the menu entry is locked, show a popup; otherwise set UI command 0x86. */
s32 fn_80177BA8(s32 unused, void *parent, void *entry) {
    void *fn_8000CAA0(void *, void *);
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *popup;
    f32 x;
    f32 y;

    if (*(u8 *)((u8 *)entry + 0x39) == 2) {
        x = (f32)(*(s16 *)((u8 *)parent + 0x30) + *(s16 *)((u8 *)entry + 0x30));
        y = (f32)(*(s16 *)((u8 *)parent + 0x32) + *(s16 *)((u8 *)entry + 0x32));
        popup = fn_8000CAA0(lbl_80294580, parent);
        *(f32 *)((u8 *)popup + 0x30) = x;
        *(f32 *)((u8 *)popup + 0x34) = y;
        *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x4FE;
        return 0;
    }
    *((u8 *)lbl_802EF4C8 + 8) = 0x86;
    return 6;
}

void fn_80177C78(void) {
    extern u16 lbl_80278080[];
    u8 *fn_8000E0E4(u8 *);

    fn_8000E0E4((u8 *)lbl_80278080 + 0x50A);
}

void *fn_80177CA4(void) {
    extern u16 lbl_80278080[];
    return (u8 *)lbl_80278080 + 0x516;
}

u8 fn_80177CB4(void) {
    u32 fn_80037C20(s32);
    u32 fn_80037D54(s32);
    u8 fn_80105BC0(s32, s32);
    u32 var_r31;
    s32 temp_r30;
    s32 var_r3;
    u32 temp;

    temp_r30 = *(s32 *)lbl_802EF4C8;
    if (fn_80105BC0(temp_r30 + 0x1BC, 8) != 0) {
        temp = fn_80037C20(temp_r30);
        var_r31 = (u32)(-(s32)temp | temp) >> 31;
    } else {
        var_r31 = 0;
        if (fn_80037D54(temp_r30) != 0 || fn_80037C20(temp_r30) != 0) {
            var_r31 = 1;
        }
    }
    var_r3 = 2;
    if ((u8)var_r31 != 0) {
        var_r3 = 0;
    }
    return var_r3;
}

/* If the menu entry is locked, show a popup; otherwise set UI command 0x85 and advance the list panel. */
s32 fn_80177D50(s32 unused, void *parent, void *entry) {
    void *fn_8000CAA0(void *, void *);
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    void fn_8000C5B8(s32);
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];
    extern u16 lbl_80294604[];
    extern u32 lbl_802EF4C8[];
    void *popup;
    void *panel;
    f32 x;
    f32 y;

    if (*(u8 *)((u8 *)entry + 0x39) == 2) {
        x = (f32)(*(s16 *)((u8 *)parent + 0x30) + *(s16 *)((u8 *)entry + 0x30));
        y = (f32)(*(s16 *)((u8 *)parent + 0x32) + *(s16 *)((u8 *)entry + 0x32));
        popup = fn_8000CAA0(lbl_80294580, parent);
        *(f32 *)((u8 *)popup + 0x30) = x;
        *(f32 *)((u8 *)popup + 0x34) = y;
        *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x51E;
        return 0;
    }
    panel = fn_8000C0C0(lbl_80294604);
    *((u8 *)lbl_802EF4C8 + 8) = 0x85;
    fn_8000C070(panel, 0x16);
    fn_8000C5B8(*(s32 *)((u8 *)panel + 0x5C));
    return 4;
}

void fn_80177E48(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x52d);
}

void *fn_80177E74(void) {
    extern u16 lbl_80278080[];
    return (u8 *)lbl_80278080 + 0x538;
}

s32 fn_80177E84(void) {
    u32 *fn_80037BD0(u32, s32);
    u64 *fn_8001CB64(u32 *);
    u8 fn_80091EF0(u32, u32);
    extern u32 lbl_802EF4C8[];
    u32 unit;
    u8 found;
    s32 i;
    u32 *slot;
    u64 *flags;
    s32 result;

    /* Return 0 if the UI unit has any usable inventory item, else 2 (menu grayed). */
    found = 0;
    i = 0;
    unit = lbl_802EF4C8[0];
    do {
        slot = fn_80037BD0(unit, i);
        if (*slot != 0) {
            flags = fn_8001CB64(slot);
            if ((*(u64 *)flags & 4ULL) == 0) {
                flags = fn_8001CB64(slot);
                if ((*(u64 *)flags & 0x200ULL) == 0) {
                    if (fn_80091EF0(unit, *slot) != 0) {
                        found = 1;
                        break;
                    }
                }
            }
        }
        i += 1;
    } while (i < 8);
    result = 2;
    if (found != 0) {
        result = 0;
    }
    return (u8)result;
}

/* If the menu entry is locked, show a popup; otherwise open the list panel. */
s32 fn_80177F84(s32 unused, void *parent, void *entry) {
    void *fn_8000CAA0(void *, void *);
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    void fn_8000C5B8(s32);
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];
    extern u16 lbl_80294604[];
    extern u32 lbl_802EF4C8[];
    void *popup;
    void *panel;
    f32 x;
    f32 y;

    if (*(u8 *)((u8 *)entry + 0x39) == 2) {
        x = (f32)(*(s16 *)((u8 *)parent + 0x30) + *(s16 *)((u8 *)entry + 0x30));
        y = (f32)(*(s16 *)((u8 *)parent + 0x32) + *(s16 *)((u8 *)entry + 0x32));
        popup = fn_8000CAA0(lbl_80294580, parent);
        *(f32 *)((u8 *)popup + 0x30) = x;
        *(f32 *)((u8 *)popup + 0x34) = y;
        *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x53F;
        return 0;
    }
    panel = fn_8000C0C0(lbl_80294604);
    *((u8 *)lbl_802EF4C8 + 8) = 0x84;
    fn_8000C070(panel, 0x13);
    fn_8000C5B8(*(s32 *)((u8 *)panel + 0x5C));
    return 4;
}

void fn_8017807C(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x54d);
}

void *fn_801780A8(void) {
    return (char *)&lbl_80278080 + 0x55B;
}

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
s32 fn_801780B8(u8 *o) {
    u8 fn_8014D8DC(void *);
    s32 fn_800C3E54(void *);
    extern u8 lbl_803200AC[];
    extern u8 lbl_80330708[];
    extern u32 lbl_802EF4C8[];
    if (!fn_8014D8DC(lbl_80330708)) { o[4] = 0; return 2; }
    if (Chk_801780B8((u8 *)lbl_802EF4C8[0], 0x200)) { o[4] = 1; return 2; }
    if (200 - fn_800C3E54(lbl_803200AC) <= 0) { o[4] = 2; return 2; }
    return 0;
}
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
s32 fn_801781DC(void *menu, void *parent, void *item) {
    void fn_8000C070(void *, u8);
    void *fn_8000C0C0(void *);
    void fn_8000C5B8(void *);
    void *fn_8000CAA0(void *, void *);
    extern u8 lbl_80294580[];
    void *popup;
    f32 x;
    f32 y;

    if (M2C_FIELD(item, u8 *, 0x39) == 2) {
        x = M2C_FIELD(parent, s16 *, 0x30) + M2C_FIELD(item, s16 *, 0x30);
        y = M2C_FIELD(parent, s16 *, 0x32) + M2C_FIELD(item, s16 *, 0x32);
        switch (M2C_FIELD(menu, s8 *, 4)) {
        case 0:
            popup = fn_8000CAA0(lbl_80294580, parent);
            M2C_FIELD(popup, f32 *, 0x30) = x;
            M2C_FIELD(popup, f32 *, 0x34) = y;
            M2C_FIELD(popup, void **, 0x54) = (u8 *)lbl_80278080 + 0x569;
            break;
        case 1:
            popup = fn_8000CAA0(lbl_80294580, parent);
            M2C_FIELD(popup, f32 *, 0x30) = x;
            M2C_FIELD(popup, f32 *, 0x34) = y;
            M2C_FIELD(popup, void **, 0x54) = (u8 *)lbl_80278080 + 0x57B;
            break;
        case 2:
            popup = fn_8000CAA0(lbl_80294580, parent);
            M2C_FIELD(popup, f32 *, 0x30) = x;
            M2C_FIELD(popup, f32 *, 0x34) = y;
            M2C_FIELD(popup, void **, 0x54) = (u8 *)lbl_80278080 + 0x224;
            break;
        }
        return 0;
    }
    popup = fn_8000C0C0(lbl_80294604);
    ((u8 *)lbl_802EF4C8)[8] = 0x83;
    fn_8000C070(popup, 0x28);
    fn_8000C5B8(M2C_FIELD(popup, void **, 0x5C));
    return 4;
}

void fn_80178350(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x58d);
}

void *fn_8017837C(void) {
    return (char *)&lbl_80278080 + 0x596;
}

#pragma opt_strength_reduction off
s32 fn_8017838C(void) {
    u8 fn_8014D8DC(void *);
    extern u8 lbl_80330708[];
    u8 temp_r4;

    temp_r4 = fn_8014D8DC(lbl_80330708);
    return temp_r4 ? 0 : 2;
}

/* If the menu entry is locked, show a popup; otherwise set UI command 0x82. */
s32 fn_801783CC(s32 unused, void *parent, void *entry) {
    void *fn_8000CAA0(void *, void *);
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *popup;
    f32 x;
    f32 y;

    if (*(u8 *)((u8 *)entry + 0x39) == 2) {
        x = (f32)(*(s16 *)((u8 *)parent + 0x30) + *(s16 *)((u8 *)entry + 0x30));
        y = (f32)(*(s16 *)((u8 *)parent + 0x32) + *(s16 *)((u8 *)entry + 0x32));
        popup = fn_8000CAA0(lbl_80294580, parent);
        *(f32 *)((u8 *)popup + 0x30) = x;
        *(f32 *)((u8 *)popup + 0x34) = y;
        *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x569;
        return 0;
    }
    *((u8 *)lbl_802EF4C8 + 8) = 0x82;
    return 6;
}

#pragma opt_strength_reduction reset
void fn_8017849C(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4((u8 *)lbl_80278080 + 0x59e);
}

void *fn_801784C8(void) {
    return (char *)&lbl_80278080 + 0x5A7;
}

#pragma opt_peephole off
s32 fn_801784D8(void) {
 u8 fn_801EAA88(void); s32 fn_80015680(void *); u8 fn_8014D8DC(void *);
 extern u8 lbl_802CA264[]; extern u8 lbl_80330708[];
 s32 count=0;
 if(fn_801EAA88()==0) count=fn_80015680(lbl_802CA264);
 count+=fn_80015680(lbl_802CA264+0x3C);
 if(count<=1 && fn_8014D8DC(lbl_80330708)==0) return 2;
 return 0;
}
#pragma opt_peephole reset
/* If entry type is 2, show a lock-message popup at parent+entry pos; else set UI command 0x81. */
s32 fn_80178558(s32 unused, void *parent, void *entry) {
    void *fn_8000CAA0(void *, void *);
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *popup;
    f32 x;
    f32 y;

    if (*(u8 *)((u8 *)entry + 0x39) == 2) {
        x = (f32)(*(s16 *)((u8 *)parent + 0x30) + *(s16 *)((u8 *)entry + 0x30));
        y = (f32)(*(s16 *)((u8 *)parent + 0x32) + *(s16 *)((u8 *)entry + 0x32));
        popup = fn_8000CAA0(lbl_80294580, parent);
        *(f32 *)((u8 *)popup + 0x30) = x;
        *(f32 *)((u8 *)popup + 0x34) = y;
        *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x5B2;
        return 0;
    }
    *((u8 *)lbl_802EF4C8 + 8) = 0x81;
    return 6;
}
void fn_80178628(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4(&lbl_80278080[0x5C0 / sizeof(u16)]);
}

void *fn_80178654(void) {
    return (char *)&lbl_80278080 + 0x5CB;
}

s32 fn_80178664(void) {
    return 0;
}

/* If the menu entry is locked, show a popup; otherwise set UI command 0x80. */
s32 fn_8017866C(s32 unused, void *parent, void *entry) {
    void *fn_8000CAA0(void *, void *);
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *popup;
    f32 x;
    f32 y;

    if (*(u8 *)((u8 *)entry + 0x39) == 2) {
        x = (f32)(*(s16 *)((u8 *)parent + 0x30) + *(s16 *)((u8 *)entry + 0x30));
        y = (f32)(*(s16 *)((u8 *)parent + 0x32) + *(s16 *)((u8 *)entry + 0x32));
        popup = fn_8000CAA0(lbl_80294580, parent);
        *(f32 *)((u8 *)popup + 0x30) = x;
        *(f32 *)((u8 *)popup + 0x34) = y;
        *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x5D6;
        return 0;
    }
    *((u8 *)lbl_802EF4C8 + 8) = 0x80;
    return 6;
}

#pragma cplusplus on
extern "C" void fn_8017873C(void *arg0) {
    void fn_80152414(s32, s32, s32);
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
    };
    ((Obj *)arg0)->v2();
    fn_80152414(0, 0, 0x10);
}

#pragma cplusplus on
extern "C" void fn_80178778(void *widget, s32 flags) {
    struct Obj {
        virtual void m08() = 0;
        virtual void m0C() = 0;
        virtual void m10() = 0;
        virtual void m14(s32) = 0;
        virtual void m18() = 0;
        virtual void m1C() = 0;
        virtual void m20() = 0;
        virtual void m24() = 0;
        virtual void m28() = 0;
    };
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, u16);
    void fn_8000A248(void);
    void *fn_8000E0E4(void *);
    void *fn_800A8A88(s32);
    s32 fn_80010B78(void *, s32, s16, f32);
    s32 fn_800102BC(s32, f32);
    void fn_8001019C(s16, s16, s32, ...);
    extern u16 lbl_80278080[];
    extern f32 lbl_8036AB80;
    extern f32 lbl_8036AB6C;
    void *str;
    void *unit;
    s16 width;
    s16 x;
    s16 y;

    // Draw the unit's display name (or a placeholder) centered in the widget.
    ((Obj *)widget)->m28();
    ((Obj *)widget)->m14(flags);
    fn_8000A258();
    fn_80009C0C(lbl_8036AB80);
    fn_8000A174(0, (u16)(*(s32 *)((u8 *)widget + 0x34) | 3));
    fn_8000A248();
    if (*(u32 *)((u8 *)widget + 0x40) == 0) {
        str = (u8 *)lbl_80278080 + 0x5F9;
    } else {
        unit = *(void **)((u8 *)widget + 0x44);
        str = (unit != NULL) ? fn_800A8A88(*(s32 *)((u8 *)unit + 0x188)) : fn_8000E0E4((u8 *)lbl_80278080 + 0x58D);
    }
    width = *(s16 *)((u8 *)widget + 0x16) - *(s16 *)((u8 *)widget + 0x12);
    x = (s16)((width - fn_80010B78(str, -1, *(s16 *)((u8 *)widget + 0x12), lbl_8036AB6C)) >> 1);
    y = (s16)((0x16 - fn_800102BC(-1, lbl_8036AB6C)) >> 1);
    fn_8001019C(x, y, 1, str);
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801788A0(void *arg0) {
    struct Obj {
        virtual void v0() {}
        virtual void v1() {}
        virtual void v2() {}
        virtual void v3() {}
    };
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, u16);
    void fn_8000A248(void);
    void *fn_8000E0E4(void *);
    void fn_8001019C(s16, s16, s32, void *, ...);
    s32 fn_800C3E54(void *);
    extern u16 lbl_80278080[];
    extern f32 lbl_8036AB80;
    extern u8 lbl_803200AC[];

    s16 x;
    s32 y;
    s32 result;

    ((Obj *)arg0)->v3();
    fn_8000A258();
    fn_80009C0C(lbl_8036AB80);
    fn_8000A174(0, (u16)(*(s32 *)((u8 *)arg0 + 0x34) | 3));
    fn_8000A248();
    x = *(s16 *)((u8 *)arg0 + 0x3C);
    y = *(s16 *)((u8 *)arg0 + 0x3E);
    fn_8001019C((s16)x, (s16)y, 0xF, fn_8000E0E4((u8 *)lbl_80278080 + 0x618));
    result = fn_800C3E54(lbl_803200AC);
    fn_8001019C((s16)((s16)x + 0x40), (s16)y, 1, (u8 *)lbl_80278080 + 0x62D, result, 0xC8);
    fn_8001019C((s16)((s16)x + 0xA0), (s16)y, 0xF, fn_8000E0E4((u8 *)lbl_80278080 + 0x63E));
}
extern "C" void fn_8017899C(void *arg0) {
    void fn_8015BA88(s32, s32, s16, s16, s32, s32);
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
    };
    ((Obj *)arg0)->v2();
    fn_8015BA88(0, 0,
        (s16)(*(s16 *)((u8 *)arg0 + 0xE) - *(s16 *)((u8 *)arg0 + 0xA)),
        (s16)(*(s16 *)((u8 *)arg0 + 0x10) - *(s16 *)((u8 *)arg0 + 0xC)),
        0xB3, 0x10);
}
#pragma cplusplus reset

void *fn_80178A08(void *arg0, s16 arg1) {
    extern u16 lbl_802951E4[76];
    extern u16 lbl_802920E0[76];
    
    if (arg0 != NULL) {
        *(u16**)((char*)arg0 + 4) = lbl_802951E4;
        if (arg0 != NULL) {
            *(u16**)((char*)arg0 + 4) = lbl_802920E0;
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

s32 fn_80178A64(void) {
    return 0;
}

s32 fn_80178A6C(void) {
    return 0;
}

s32 fn_80178A74(void) {
    return 0x1C;
}

#pragma cplusplus on
extern "C" s16 fn_80178A7C(void *arg0) {
    struct Obj {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual s16 v16() = 0;
        virtual void v17() = 0;
        virtual s32 v18() = 0;
    };
    s16 t = ((Obj *)arg0)->v18() - ((Obj *)arg0)->v16() * 2;
    return t / 3;
}

extern "C" void fn_80178AFC(void *unused, u8 *arg1) {
    u8 *fn_8000B908(u8);
    extern u32 lbl_802EF4C8[];
    u8 *p;
    u8 cur;

    ((u8 *)lbl_802EF4C8)[8] = 0;
    while ((s8)(cur = arg1[0x62]) < (s8)arg1[0x60]) {
        p = fn_8000B908(arg1[(s8)cur + 0x40]);
        if (p[0x39] != 2) {
            break;
        }
        arg1[0x62] = arg1[0x62] + 1;
    }
    if ((s8)arg1[0x62] >= (s8)arg1[0x60]) {
        arg1[0x62] = 0;
    }
}

#pragma cplusplus on
/* Space each child gfx ent evenly across parent width (v18); y = 0. */
extern "C" void fn_80178B98(void *unused, void *group) {
    struct Obj {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual s32 v16() = 0;
        virtual void v17() = 0;
        virtual s16 v18() = 0;
    };
    void *fn_8000B908(u8);
    s32 i;
    void *ent;
    s16 step;
    s16 width;
    u8 *g = (u8 *)group;

    for (i = 0; i < (s8)g[0x60]; i++) {
        ent = fn_8000B908(g[0x40 + i]);
        width = (*(Obj **)(g + 0x3C))->v18();
        step = (s16)(width / ((s8)g[0x60] + 1));
        *(s16 *)((u32)ent + 0x30) = (i + 1) * step + (*(Obj **)(g + 0x3C))->v16();
        *(s16 *)((u32)ent + 0x32) = 0;
    }
}
#pragma cplusplus reset
extern "C" M2C_UNK fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_80009B8C(u8);
extern "C" M2C_UNK fn_80009B80(u8);
extern "C" void fn_80178C5C(void *obj, void *node) {
    /* Begin a Prim2D pass at the widget's x/y/z; dim alpha unless the node is focused. */
    struct Obj {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void v18() = 0;
        virtual void v19() = 0;
        virtual void v20() = 0;
        virtual s16 getX() = 0;
        virtual s16 getY() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual f32 getZ() = 0;
    };
    extern f32 lbl_8036AB6C;
    bool focused;

    fn_8000A258();
    fn_80009D74(((Obj *)obj)->getX(), ((Obj *)obj)->getY(), ((Obj *)obj)->getZ(), lbl_8036AB6C);
    fn_80009B8C(0xFF);
    focused = false;
    if (M2C_FIELD(node, u8 *, 0x2D) == 0 && M2C_FIELD(node, u8 *, 0x2E) == 0) {
        focused = true;
    }
    fn_80009B80(focused ? 0x80 : 0x40);
    fn_8000A248();
}

#pragma cplusplus on
extern "C" void fn_80178D88(void *arg0) {
    struct Obj {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void v18() = 0;
        virtual void v19() = 0;
        virtual void v20() = 0;
        virtual void v21() = 0;
        virtual void v22() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual void v25() = 0;
        virtual void v26() = 0;
        virtual void v27() = 0;
        virtual void v28() = 0;
        virtual void v29() = 0;
        virtual void v30() = 0;
    };
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_80009B80(u8);
    void fn_8000A248(void);
    extern f32 lbl_8036AB80;

    ((Obj *)arg0)->v30();
    fn_8000A258();
    fn_80009C0C(lbl_8036AB80);
    fn_80009B80(0x80);
    fn_8000A248();
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80178DCC(void *arg0, void *arg1) {
    void fn_80009B80(u8);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000B908(u8);
    s32 fn_80010770(void *, s32, f32);
    s32 fn_80010B78(void *, s32, f32);
    void fn_8008AB7C(s32, s32, s16, s32, s32, s32, s32);
    void fn_8008BF68(s16, s16, s32);
    extern f32 lbl_8036AB6C;
    extern f32 lbl_8036AB74;
    extern f32 lbl_8036AB80;
    extern f32 lbl_8036AB84;
    struct StrObj {
        virtual void *v0() = 0;
        virtual void *v1() = 0;
    };
    struct Obj {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void v18() = 0;
        virtual void v19() = 0;
        virtual s32 v20() = 0;
        virtual void v21() = 0;
        virtual void v22() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual void v25() = 0;
        virtual void v26() = 0;
        virtual void v27() = 0;
        virtual void v28() = 0;
        virtual void v29() = 0;
        virtual void v30() = 0;
        virtual void v31() = 0;
        virtual void v32() = 0;
        virtual void v33() = 0;
        virtual void v34() = 0;
        virtual s32 v35() = 0;
    };
    s16 y;
    s16 textW;
    s32 a1;
    s32 a0;
    void *obj;
    s16 x;
    s32 t;
    bool flag;
    s32 flag2;
    u8 *p;
    void *str;

    a0 = (s32)arg0;
    a1 = (s32)arg1;
    p = (u8 *)a1;
    p += (s8)p[0x62];
    obj = fn_8000B908(p[0x40]);
    x = *(s16 *)((u8 *)obj + 0x30);
    y = *(s16 *)((u8 *)obj + 0x32);
    str = ((StrObj *)*(void **)((u8 *)obj + 0x34))->v1();
    textW = (s16)fn_80010B78(str, -1, lbl_8036AB6C);
    x = (s16)(x - (textW / 2));
    str = ((StrObj *)*(void **)((u8 *)obj + 0x34))->v1();
    t = 0x1C - fn_80010770(str, -1, lbl_8036AB6C);
    y = (s16)(y + (t / 2));
    if (*(s16 *)((u8 *)a1 + 0x38) < 0 || *(s16 *)((u8 *)a1 + 0x3A) < 0) {
        *(s16 *)((u8 *)a1 + 0x38) = x;
        *(s16 *)((u8 *)a1 + 0x3A) = y;
    } else {
        t = *(s16 *)((u8 *)a1 + 0x38) + x;
        *(s16 *)((u8 *)a1 + 0x38) = (s16)(t / 2);
        t = *(s16 *)((u8 *)a1 + 0x3A) + y;
        *(s16 *)((u8 *)a1 + 0x3A) = (s16)(t / 2);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036AB80);
    flag = false;
    if (*((u8 *)a1 + 0x2D) == 0 && *((u8 *)a1 + 0x2E) == 0) {
        flag = true;
    }
    fn_80009B80(flag ? 0x80 : 0x40);
    fn_8000A248();
    flag2 = 0;
    if (*((u8 *)a1 + 0x2D) == 0 && *((u8 *)a1 + 0x2E) == 0) {
        flag2 = 1;
    }
    fn_8008BF68(*(s16 *)((u8 *)a1 + 0x38), *(s16 *)((u8 *)a1 + 0x3A), flag2);
    {
        s32 w = ((Obj *)a0)->v35();
        s32 h = ((Obj *)a0)->v20();
        fn_8000A258();
        fn_80009C0C(lbl_8036AB74);
        fn_8000A248();
        flag2 = 0;
        if (*((u8 *)a1 + 0x2D) == 0 && *((u8 *)a1 + 0x2E) == 0) {
            flag2 = 1;
        }
        fn_8008AB7C(*(s16 *)((u8 *)a1 + 0x38) + (textW >> 1),
                    *(s16 *)((u8 *)a1 + 0x3A) + ((s16)h >> 1),
                    (s16)w, 0x18, 0x19, 0x4C, flag2);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036AB84);
    fn_8000A248();
    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset
/* Move a horizontal UI row cursor with left/right, refresh unit-info text, and focus/unfocus slots. */
extern "C" void fn_80178FFC(void *unused, void *menu) {
    void *fn_8000B908(u8);
    s32 fn_80166D8C(void *);
    void fn_80167190(void *, void *, f32, f32);
    void fn_801475FC(void *, s32);
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_80330D68[];
    extern u16 lbl_80278080[];
    struct Inner {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void *v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14(void *, void *) = 0;
        virtual void v15(void *, void *) = 0;
    };
    s32 blocked;
    s32 flags;
    s32 pressed;
    s32 buttons;
    void *pad;
    f32 infoX;
    f32 infoY;
    void *slot;
    void *infoObj;
    u8 *p;

    flags = lbl_80367110;
    blocked = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        blocked = 1;
    }
    if ((u8)blocked == 0) {
        u8 prevCursor;
        s32 prevButtons;
        pad = lbl_80367240;
        prevCursor = *(u8 *)((u8 *)menu + 0x62);
        buttons = *(s32 *)((u8 *)pad + 4);
        prevButtons = *(s32 *)((u8 *)pad + 8);
        *(u8 *)((u8 *)menu + 0x63) = prevCursor;
        pressed = buttons & (prevButtons ^ buttons);
        if ((s8)*(u8 *)((u8 *)menu + 0x62) != 0) {
            if ((pressed & 0x01000001) != 0) {
                *(u8 *)((u8 *)menu + 0x62) = *(u8 *)((u8 *)menu + 0x62) - 1;
            }
        }
        if ((s8)*(u8 *)((u8 *)menu + 0x62) != ((s8)*(u8 *)((u8 *)menu + 0x60) - 1)) {
            if ((pressed & 0x02000002) != 0) {
                *(u8 *)((u8 *)menu + 0x62) = *(u8 *)((u8 *)menu + 0x62) + 1;
            }
        }
        if ((s8)*(u8 *)((u8 *)menu + 0x62) != (s8)*(u8 *)((u8 *)menu + 0x63)) {
            if ((u8)fn_80166D8C(lbl_80330D68) != 0) {
                p = (u8 *)menu;
                p += (s8)*(u8 *)((u8 *)menu + 0x62);
                slot = fn_8000B908(p[0x40]);
                infoX = (f32)(*(s16 *)((u8 *)menu + 0x30) + *(s16 *)((u8 *)slot + 0x30));
                p = (u8 *)menu;
                p += (s8)*(u8 *)((u8 *)menu + 0x62);
                slot = fn_8000B908(p[0x40]);
                infoY = (f32)(*(s16 *)((u8 *)menu + 0x32) + *(s16 *)((u8 *)slot + 0x32));
                p = (u8 *)menu;
                p += (s8)*(u8 *)((u8 *)menu + 0x62);
                slot = fn_8000B908(p[0x40]);
                infoObj = (*(Inner **)((u8 *)slot + 0x34))->v2();
                if (infoObj != NULL) {
                    fn_80167190(lbl_80330D68, infoObj, infoX, infoY);
                }
            }
        }
        if (*(s8 *)((u8 *)menu + 0x62) != *(s8 *)((u8 *)menu + 0x63)) {
            p = (u8 *)menu;
            p += *(s8 *)((u8 *)menu + 0x63);
            slot = fn_8000B908(p[0x40]);
            (*(Inner **)((u8 *)slot + 0x34))->v15(menu, slot);
            p = (u8 *)menu;
            p += *(s8 *)((u8 *)menu + 0x62);
            slot = fn_8000B908(p[0x40]);
            (*(Inner **)((u8 *)slot + 0x34))->v14(menu, slot);
            fn_801475FC((u8 *)lbl_80278080 + 0x64e, 0x64);
        }
    }
}
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

void fn_80179248(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4(&lbl_80278080[0x66A / sizeof(u16)]);
}

void *fn_80179274(void) {
    return (char *)&lbl_80278080 + 0x674;
}

#pragma global_optimizer off
u8 fn_80179284(void)
{
  s32 fn_800C3E54(void *);
  extern u8 lbl_803200AC[];
  s32 result;
  s32 ret;
  s32 tmp;
  int new_var;
  result = fn_800C3E54(lbl_803200AC);
  ret = 2;
  new_var = -result;
  tmp = new_var;
  tmp = tmp | result;
  tmp = (s32) (((u32) tmp) >> 31);
  if (tmp != 0)
  {
    ret = 0;
  }
  return (u8) ret;
}
#pragma global_optimizer on
s32 fn_801792C8(s32 unused, void *parent, void *entry) {
    /* If the menu entry is locked, show a popup; otherwise set UI cmd 0x80 and advance. */
    void *fn_8000CAA0(void *, void *);
    void fn_8000C5B8(void *);
    void fn_8000A430(void *);
    extern u8 lbl_80294580[];
    extern u16 lbl_80278080[];
    extern u32 lbl_802EF4C8[];
    void *popup;
    f32 x;
    f32 y;

    if (*(u8 *)((u8 *)entry + 0x39) == 2) {
        x = (f32)(*(s16 *)((u8 *)parent + 0x30) + *(s16 *)((u8 *)entry + 0x30));
        y = (f32)(*(s16 *)((u8 *)parent + 0x32) + *(s16 *)((u8 *)entry + 0x32));
        popup = fn_8000CAA0(lbl_80294580, parent);
        *(f32 *)((u8 *)popup + 0x30) = x;
        *(f32 *)((u8 *)popup + 0x34) = y;
        *(void **)((u8 *)popup + 0x54) = (u8 *)lbl_80278080 + 0x67e;
        return 0;
    }
    *((u8 *)lbl_802EF4C8 + 8) = 0x80;
    fn_8000C5B8(parent);
    fn_8000A430(parent);
    return 4;
}

void fn_801793B4(void) {
    M2C_UNK fn_80009B80(M2C_UNK);
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_80009B80(0x80);
    fn_8000A248();
}

#pragma cplusplus on
extern "C" void fn_801793EC(void *self, void *unused, void *slot) {
    void fn_80007124(void *);
    void fn_80007668(s32 *);
    void fn_80007858(f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    s32 fn_80010770(void *, s32, f32);
    s32 fn_80010B78(void *, s32, f32);
    s32 *fn_8018D900(s32);
    extern f32 lbl_8036AB6C;
    struct Obj {
        virtual void v0() = 0;
        virtual void *getStr() = 0;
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void draw() = 0;
    };
    s32 spC;
    s32 sp8;
    f32 x;
    f32 y;
    s32 w;
    s32 h;
    void *str;

    ((Obj *)self)->draw();
    x = (f32)*(s16 *)((u8 *)slot + 0x30);
    y = (f32)*(s16 *)((u8 *)slot + 0x32);
    str = ((Obj *)self)->getStr();
    w = fn_80010B78(str, -1, lbl_8036AB6C);
    x = x - (f32)(w / 2);
    str = ((Obj *)self)->getStr();
    h = 0x1C - fn_80010770(str, -1, lbl_8036AB6C);
    y = y + (f32)(h / 2);
    fn_80007898(6);
    if (*(u8 *)((u8 *)slot + 0x39) == 2) {
        spC = *fn_8018D900(0);
        fn_80007668(&spC);
    } else {
        sp8 = *fn_8018D900(2);
        fn_80007668(&sp8);
    }
    fn_80007858(x, y);
    fn_80007124(((Obj *)self)->getStr());
    fn_80007884();
}
#pragma cplusplus reset
void fn_80179594(void) {
    extern u16 lbl_80278080[];
    fn_8000E0E4(&lbl_80278080[0x690 / sizeof(u16)]);
}

void *fn_801795C0(void) {
    return (char *)&lbl_80278080 + 0x69A;
}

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
s32 fn_801795D0(u8 *o) {
    s32 fn_800C3D48(void *);
    extern u8 lbl_803200AC[];
    extern u32 lbl_802EF4C8[];
    if (Chk_801795D0((u8 *)lbl_802EF4C8[0], 0x200)) { o[4] = 0; return 2; }
    if (fn_800C3D48(lbl_803200AC) < 0) { o[4] = 1; return 2; }
    return 0;
}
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

s32 fn_801796CC(void *menu, void *parent, void *item) {
void fn_8000C5B8(void *);
void fn_8000A430(void *);
void *fn_8000CAA0(void *,void *);
extern u8 lbl_80294580[];
void *popup;
f32 x;
f32 y;
if(M2C_FIELD(item,u8 *,0x39)==2) {
x=M2C_FIELD(parent,s16 *,0x30)+M2C_FIELD(item,s16 *,0x30);
y=M2C_FIELD(parent,s16 *,0x32)+M2C_FIELD(item,s16 *,0x32);
switch(M2C_FIELD(menu,s8 *,4)) {
case 0:
popup=fn_8000CAA0(lbl_80294580,parent);
M2C_FIELD(popup,f32 *,0x30)=x;
M2C_FIELD(popup,f32 *,0x34)=y;
M2C_FIELD(popup,void **,0x54)=(u8 *)lbl_80278080+0x57B;
break;
case 1:
popup=fn_8000CAA0(lbl_80294580,parent);
M2C_FIELD(popup,f32 *,0x30)=x;
M2C_FIELD(popup,f32 *,0x34)=y;
M2C_FIELD(popup,void **,0x54)=(u8 *)lbl_80278080+0x224;
break;
}
return 0;
}
((u8 *)lbl_802EF4C8)[8]=0x81;
fn_8000C5B8(parent);
fn_8000A430(parent);
return 4;
}

void *fn_80179800(void *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s16 arg5) {
    void *fn_800C42D8(s32);
    void *fn_8017992C(void *, s32, s32, s32);
    void fn_8013F1A0(void *, void *);
    void *fn_80179BC8(void *, s16, s16, s32, s32, s16);
    extern void *lbl_80292434[];
    s32 y;
    s32 x;
    s32 half;
    void *panel;
    void *child;

    fn_80179BC8(arg0, arg1, arg2, arg3, arg4, arg5);
    *(void **)arg0 = lbl_80292434;
    child = fn_800C42D8(0xd8);
    if (child != NULL) {
        child = fn_8017992C(
            child,
            (arg3 - 0x108) >> 1,
            0,
            *(s16 *)((u8 *)arg0 + 0x22) - 5);
    }
    *(void **)((u8 *)arg0 + 0x128) = child;
    half = (arg3 - 0x108) >> 1;
    panel = *(void **)((u8 *)arg0 + 0x128);
    x = half + -*(s16 *)((u8 *)arg0 + 0x12);
    {
        s16 p14 = *(s16 *)((u8 *)arg0 + 0x14);
        s32 w = *(s16 *)((u8 *)panel + 0xe) - *(s16 *)((u8 *)panel + 0xa);
        s32 h = *(s16 *)((u8 *)panel + 0x10) - *(s16 *)((u8 *)panel + 0xc);
        *(s16 *)((u8 *)panel + 0xe) = (s16)((s16)x + (s16)w);
        half = p14 + (s16)h;
        *(s16 *)((u8 *)panel + 0xa) = x;
        y = -half;
    }
    *(s16 *)((u8 *)panel + 0x10) =
        (s16)((s16)y + (s16)(*(s16 *)((u8 *)panel + 0x10) - *(s16 *)((u8 *)panel + 0xc)));
    *(s16 *)((u8 *)panel + 0xc) = y;
    fn_8013F1A0(arg0, *(void **)((u8 *)arg0 + 0x128));
    *(s16 *)((u8 *)arg0 + 0x88) = 0x14;
    *(s16 *)((u8 *)arg0 + 0x8a) = 0;
    *(s16 *)((u8 *)arg0 + 0x80) =
        (arg4 - (*(s16 *)((u8 *)arg0 + 0x8a) + 0xc)) / 32;
    return arg0;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void *fn_8017992C(void *arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80292230[];
    extern u8 lbl_802924DC[];
    extern u8 lbl_80285C18[];
    extern u8 lbl_80285CCC[];
    extern u8 lbl_80292504[];
    extern u8 lbl_80295478[];
    extern f32 lbl_8036AB6C;
    extern f32 lbl_8036AB70;
    struct Sub {
        virtual void v0() {}
        virtual void v1() {}
        virtual void v2() {}
        virtual void v3() {}
        virtual void v4() {}
        virtual void v5() {}
        virtual s16 v6() { return 0; }
        u8 data[0x24];
    };
    struct Mid {
        u8 pad[0x44];
        virtual void v0() {}
        virtual void v1() {}
        virtual void v2() {}
        virtual void v3() {}
        virtual void v4() {}
        virtual void v5() {}
        virtual void v6() {}
        virtual void v7() {}
        virtual void v8() {}
        virtual void v9() {}
        virtual void v10() {}
        virtual void v11() {}
        virtual void v12() {}
        virtual void v13() {}
        virtual void v14() {}
        virtual s16 v15() { return 0; }
    };
    struct Parent {
        u8 pad[0x40];
        Mid mid;
        Sub sub1;
        Sub sub2;
    };
    Parent *self;
    Parent *r29;
    void *r8;
    void *mid2;
    void *mid3;
    void *vtdc;
    void *vt30;
    s32 z;
    s16 n1;
    s16 c108;
    f32 one;
    s32 e1;
    s16 t30;
    s16 t29;
    s32 tmp;

    z = 0;
    n1 = -1;
    c108 = 0x108;
    one = lbl_8036AB6C;
    self = (Parent *)arg0;
    vtdc = lbl_802924DC;
    vt30 = lbl_80292230;
    e1 = arg1;
    r8 = self;
    r29 = (Parent *)r8;
    *(void **)self = lbl_8028FDB0;
    mid2 = lbl_80285CCC;
    mid3 = lbl_80292504;
    *(s32 *)((u8 *)r29 + 4) = z;
    *(void **)r29 = vt30;
    *(s16 *)((u8 *)r29 + 8) = n1;
    *(s16 *)((u8 *)r29 + 0xA) = arg1;
    *(s16 *)((u8 *)r29 + 0xC) = arg2;
    *(s16 *)((u8 *)r29 + 0xE) = (s16)(e1 + 0x108);
    *(s16 *)((u8 *)r29 + 0x10) = arg2;
    *(s16 *)((u8 *)r29 + 0x12) = z;
    *(s16 *)((u8 *)r29 + 0x14) = z;
    *(s16 *)((u8 *)r29 + 0x16) = c108;
    *(s16 *)((u8 *)r29 + 0x18) = z;
    *(s16 *)((u8 *)r29 + 0x1A) = z;
    *(s16 *)((u8 *)r29 + 0x1C) = z;
    *(u8 *)((u8 *)r29 + 0x1E) = 0xFF;
    *(u8 *)((u8 *)r29 + 0x1F) = 0xFF;
    *(u8 *)((u8 *)r29 + 0x20) = 0xFF;
    *(u8 *)((u8 *)r29 + 0x21) = 0xFF;
    *(s16 *)((u8 *)r29 + 0x22) = arg3;
    *(s16 *)((u8 *)r29 + 0x24) = z;
    *(f32 *)((u8 *)r29 + 0x28) = one;
    *(f32 *)((u8 *)r29 + 0x2C) = one;
    *(f32 *)((u8 *)r29 + 0x30) = one;
    *(s32 *)((u8 *)r29 + 0x34) = z;
    *(s32 *)((u8 *)r29 + 0x38) = z;
    *(void **)self = vtdc;
    *(s32 *)((u8 *)self + 0x3C) = z;
    r8 = lbl_80285C18;
    *(void **)((u8 *)self + 0x84) = r8;
    *(void **)((u8 *)self + 0x84) = mid2;
    *(void **)((u8 *)self + 0x84) = mid3;
    *(s32 *)((u8 *)self + 0x40) = z;
    self->mid.v1();
    {
        f32 f1;
        f32 f0;
        void *vt = lbl_80295478;
        *(void **)((u8 *)self + 0x88) = vt;
        f1 = lbl_8036AB6C;
        *(s32 *)((u8 *)self + 0x8C) = 0;
        f0 = lbl_8036AB70;
        *(s32 *)((u8 *)self + 0x90) = 0;
        *(u8 *)((u8 *)self + 0x94) = 1;
        *(u8 *)((u8 *)self + 0x95) = 1;
        *(s16 *)((u8 *)self + 0x9C) = 0;
        *(s16 *)((u8 *)self + 0x9E) = 0;
        *(f32 *)((u8 *)self + 0xA0) = f1;
        *(f32 *)((u8 *)self + 0xA4) = f1;
        *(u8 *)((u8 *)self + 0xA8) = 0xFF;
        *(u8 *)((u8 *)self + 0xA9) = 0xFF;
        *(u8 *)((u8 *)self + 0xAA) = 0xFF;
        *(u8 *)((u8 *)self + 0xAB) = 0xFF;
        *(f32 *)((u8 *)self + 0xAC) = f0;
        self->sub1.v1();
    }
    {
        f32 f1;
        f32 f0;
        void *vt = lbl_80295478;
        *(void **)((u8 *)self + 0xB0) = vt;
        f1 = lbl_8036AB6C;
        *(s32 *)((u8 *)self + 0xB4) = 0;
        f0 = lbl_8036AB70;
        *(s32 *)((u8 *)self + 0xB8) = 1;
        *(u8 *)((u8 *)self + 0xBC) = 1;
        *(u8 *)((u8 *)self + 0xBD) = 1;
        *(s16 *)((u8 *)self + 0xC4) = 0;
        *(s16 *)((u8 *)self + 0xC6) = 0;
        *(f32 *)((u8 *)self + 0xC8) = f1;
        *(f32 *)((u8 *)self + 0xCC) = f1;
        *(u8 *)((u8 *)self + 0xD0) = 0xFF;
        *(u8 *)((u8 *)self + 0xD1) = 0xFF;
        *(u8 *)((u8 *)self + 0xD2) = 0xFF;
        *(u8 *)((u8 *)self + 0xD3) = 0xFF;
        *(f32 *)((u8 *)self + 0xD4) = f0;
        self->sub2.v1();
    }
    tmp = self->mid.v15();
    {
        s32 t = tmp;
        *(s16 *)((u8 *)self + 0x10) = (s16)(*(s16 *)((u8 *)self + 0xC) + t);
    }
    t29 = (s16)((s16)(*(s16 *)((u8 *)self + 0x10) - *(s16 *)((u8 *)self + 0xC)) >> 1);
    tmp = self->sub1.v6();
    *(s16 *)((u8 *)self + 0x96) = (s16)(-(tmp >> 1));
    *(s16 *)((u8 *)self + 0x98) = t29;
    *(s16 *)((u8 *)self + 0x9A) = 0;
    t30 = (s16)(*(s16 *)((u8 *)self + 0xE) - *(s16 *)((u8 *)self + 0xA));
    tmp = self->sub1.v6();
    *(s16 *)((u8 *)self + 0xBE) = (s16)(t30 + (tmp >> 1));
    *(s16 *)((u8 *)self + 0xC0) = t29;
    *(s16 *)((u8 *)self + 0xC2) = 0;
    return self;
}

extern "C" void *fn_80179BC8(void *p,s32 x,s32 y,s32 w,s32 h,s32 style) {
void fn_80142060(void *);
void fn_80143B24(void *);
void __construct_array(void *,void *,void *,s32,s32);
s32 fn_80179D40(s32);
void *fn_80144610(void *,s16);
extern u8 lbl_80292208[],lbl_80292488[];
struct Obj { virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0; virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0; virtual void v8()=0; };
extern u16 lbl_8028FDB0[],lbl_80292230[];
M2C_FIELD(p,void **,0)=lbl_8028FDB0;
M2C_FIELD(p,s32 *,4)=0;
M2C_FIELD(p,void **,0)=lbl_80292230;
M2C_FIELD(p,s16 *,8)=-1;
M2C_FIELD(p,s16 *,10)=x;
M2C_FIELD(p,s16 *,12)=y;
M2C_FIELD(p,s16 *,14)=(s16)x+(s16)w;
M2C_FIELD(p,s16 *,16)=(s16)y+(s16)h;
M2C_FIELD(p,s16 *,18)=0; M2C_FIELD(p,s16 *,20)=0;
M2C_FIELD(p,s16 *,22)=w; M2C_FIELD(p,s16 *,24)=h;
M2C_FIELD(p,s16 *,26)=0; M2C_FIELD(p,s16 *,28)=0;
M2C_FIELD(p,u8 *,30)=255; M2C_FIELD(p,u8 *,31)=255; M2C_FIELD(p,u8 *,32)=255; M2C_FIELD(p,u8 *,33)=255;
M2C_FIELD(p,s16 *,34)=style; M2C_FIELD(p,s16 *,36)=0;
M2C_FIELD(p,f32 *,40)=1.0f; M2C_FIELD(p,f32 *,44)=1.0f; M2C_FIELD(p,f32 *,48)=1.0f;
M2C_FIELD(p,u32 *,52)=0; M2C_FIELD(p,u32 *,56)=0;
void *self2 = p;
M2C_FIELD(p,void **,0)=lbl_80292208;
fn_80142060((u8 *)self2+0x3c);
M2C_FIELD(p,void **,0)=lbl_80292488;
M2C_FIELD(p,u32 *,0x48)=0;
M2C_FIELD(p,u8 *,0x4c)=1;
M2C_FIELD(p,u8 *,0x4d)=0;
M2C_FIELD(p,s16 *,0x7c)=-1; M2C_FIELD(p,s16 *,0x7e)=-1;
M2C_FIELD(p,s16 *,0x80)=0; M2C_FIELD(p,f32 *,0x84)=0.0f;
M2C_FIELD(p,s16 *,0x88)=0; M2C_FIELD(p,s16 *,0x8a)=0;
M2C_FIELD(p,s16 *,0x8c)=0; M2C_FIELD(p,s16 *,0x8e)=0;
__construct_array((u8 *)p+0x90,(void *)fn_80179D40,(void *)fn_80144610,12,11);
M2C_FIELD(p,u32 *,0x11c)=0; M2C_FIELD(p,u32 *,0x120)=0;
fn_80143B24(p); ((Obj *)p)->v8(); return p;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset

s32 fn_80179D40(s32 arg0) {
#if TARGET_PC
    fn_8014510C(arg0);  /* arg0 still in r3 in the original */
#else
    fn_8014510C();
#endif
    return arg0;
}

void *fn_80179D70(void *arg0, s16 arg1) {
    M2C_UNK fn_800C428C(void *);
    extern u16 lbl_8028FDB0[];
    extern u16 lbl_80292230[];
    extern u8 lbl_8029518C[];
    extern u8 lbl_802951B8[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 0) = lbl_8029518C;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 0) = lbl_802951B8;
            if (arg0 != NULL) {
                M2C_FIELD(arg0, void **, 0) = lbl_80292230;
                if (arg0 != NULL) {
                    M2C_FIELD(arg0, void **, 0) = lbl_8028FDB0;
                }
            }
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

#pragma cplusplus on
#pragma global_optimizer off
extern "C" void *fn_80179DEC(void *arg0, s16 arg1, s16 arg2, s16 arg3) {
    void fn_80142060(void *);
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80292230[];
    extern u8 lbl_80292208[];
    extern u8 lbl_80293BB8[];
    extern u8 lbl_80293B30[];
    extern f32 lbl_8036AB6C;
    struct Obj {
        virtual void m08() = 0;
        virtual void m0C() = 0;
        virtual void m10() = 0;
        virtual void m14() = 0;
        virtual void m18() = 0;
        virtual void m1C() = 0;
        virtual void m20() = 0;
        virtual void m24() = 0;
        virtual void m28() = 0;
    };
    s32 z;
    void *self;
    void *tmp;
    void *self2;
    s32 e1;
    s32 e2;
    f32 one;

    z = 0;
    one = lbl_8036AB6C;
    self = arg0;
    tmp = self;
    self2 = self;
    *(void **)self = lbl_8028FDB0;
    e1 = arg1;
    *(s32 *)((u8 *)self + 4) = z;
    *(void **)self = lbl_80292230;
    e2 = arg2;
    *(s16 *)((u8 *)self + 8) = -1;
    *(s16 *)((u8 *)self + 0xA) = arg1;
    *(s16 *)((u8 *)self + 0xC) = arg2;
    *(s16 *)((u8 *)self + 0xE) = (s16)(e1 + 0x108);
    *(s16 *)((u8 *)self + 0x10) = (s16)(e2 + 0x110);
    *(s16 *)((u8 *)self + 0x12) = z;
    *(s16 *)((u8 *)self + 0x14) = z;
    *(s16 *)((u8 *)self + 0x16) = 0x108;
    *(s16 *)((u8 *)self + 0x18) = 0x110;
    *(s16 *)((u8 *)self + 0x1A) = z;
    *(s16 *)((u8 *)self + 0x1C) = z;
    *(u8 *)((u8 *)self + 0x1E) = 0xFF;
    *(u8 *)((u8 *)self + 0x1F) = 0xFF;
    *(u8 *)((u8 *)self + 0x20) = 0xFF;
    *(u8 *)((u8 *)self + 0x21) = 0xFF;
    *(s16 *)((u8 *)self + 0x22) = arg3;
    *(s16 *)((u8 *)self + 0x24) = z;
    *(f32 *)((u8 *)self + 0x28) = one;
    *(f32 *)((u8 *)self + 0x2C) = one;
    *(f32 *)((u8 *)self + 0x30) = one;
    *(s32 *)((u8 *)self + 0x34) = z;
    *(s32 *)((u8 *)self + 0x38) = z;
    *(void **)self = lbl_80292208;
    fn_80142060((u8 *)tmp + 0x3C);

    *(void **)self2 = lbl_80293BB8;
    *(u8 *)((u8 *)self2 + 0x48) = 1;
    *(u8 *)((u8 *)self2 + 0x49) = 0;
    *(u8 *)((u8 *)self2 + 0x4A) = 1;
    *(u8 *)((u8 *)self2 + 0x4B) = 0;
    *(s16 *)((u8 *)self2 + 0x50) = -1;
    *(s16 *)((u8 *)self2 + 0x52) = -1;
    *(s16 *)((u8 *)self2 + 0x54) = 0x20;
    *(s32 *)((u8 *)self2 + 0x58) = 0;
    *(s32 *)((u8 *)self2 + 0x5C) = 0;
    *(s32 *)((u8 *)self2 + 0x60) = 3;
    *(s16 *)((u8 *)self2 + 0x64) = 0x14;
    *(s16 *)((u8 *)self2 + 0x66) = 0;
    *(s32 *)((u8 *)self2 + 0x70) = 0;
    ((Obj *)self2)->m28();

    *(void **)self = lbl_80293B30;
    *(u8 *)((u8 *)self + 0x78) = 0;
    *(s16 *)((u8 *)self + 0x64) = 0x14;
    *(s16 *)((u8 *)self + 0x66) = 0xA;
    *(s16 *)((u8 *)self + 0x54) = 0x1C;
    ((Obj *)self)->m28();
    return self;
}
#pragma global_optimizer reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *fn_80179F8C(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5) {
    void *fn_8017A000(void *, s16 *, s16 *, s32);
    extern u8 lbl_80291B1C[];
    struct Obj {
        virtual void m08() = 0;
        virtual void m0C() = 0;
        virtual void m10() = 0;
        virtual void m14() = 0;
        virtual void m18() = 0;
        virtual void m1C() = 0;
        virtual void m20() = 0;
        virtual void m24() = 0;
        virtual void m28() = 0;
    };
    typedef struct { s16 x; s16 y; } Pair;
    Pair ab;
    Pair cd;

    cd.x = arg3;
    ab.x = arg1;
    ab.y = arg2;
    cd.y = arg4;
    fn_8017A000(arg0, &ab.x, &cd.x, arg5);
    *(void **)arg0 = lbl_80291B1C;
    *(s16 *)((u8 *)arg0 + 0xD4) = 1;
    ((Obj *)arg0)->m28();
    return arg0;
}
extern "C" void *fn_8017A000(void *arg0, s16 *arg1, s16 *arg2, s16 arg3) {
    void fn_80142060(void *);
    void fn_8013BBF8(void *);
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80292230[];
    extern u8 lbl_80292208[];
    extern u8 lbl_80291B70[];
    extern u8 lbl_80295478[];
    extern f32 lbl_8036AB6C;
    extern f32 lbl_8036AB70;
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
    };
    struct Sub {
        virtual void v0() = 0;
        virtual void v1() = 0;
    };
    void *self;
    s16 y0;
    s16 x1;
    s16 x0;
    s16 y1;
    s32 zero;
    f32 one;
    void *tmp;

    zero = 0;
    self = arg0;
    y0 = arg1[1];
    x1 = arg2[0];
    x0 = arg1[0];
    *(void **)self = lbl_8028FDB0;
    *(s32 *)((u8 *)self + 4) = zero;
    *(void **)self = lbl_80292230;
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
    *(void **)self = lbl_80291B70;
    *(s32 *)((u8 *)self + 0x48) = 0;
    *(u8 *)((u8 *)self + 0x4C) = 1;
    *(u8 *)((u8 *)self + 0x4D) = 0;
    *(s16 *)((u8 *)self + 0x4E) = 0;
    *(s16 *)((u8 *)self + 0x52) = -1;
    *(s16 *)((u8 *)self + 0x54) = -1;
    *(s16 *)((u8 *)self + 0x56) = 0;
    *(s16 *)((u8 *)self + 0x58) = 1;
    *(s16 *)((u8 *)self + 0x5A) = 0x20;
    *(f32 *)((u8 *)self + 0x5C) = lbl_8036AB70;
    *(s16 *)((u8 *)self + 0x60) = 0;
    *(s16 *)((u8 *)self + 0x62) = 0x10;
    *(s16 *)((u8 *)self + 0x64) = 0;
    fn_8013BBF8((u8 *)self + 0x70);
    *(s32 *)((u8 *)self + 0x7C) = 0;
    *(void **)((u8 *)self + 0x84) = lbl_80295478;
    {
        f32 f1 = lbl_8036AB6C;
        f32 f0 = lbl_8036AB70;
        *(s32 *)((u8 *)self + 0x88) = 0;
        *(s32 *)((u8 *)self + 0x8C) = 2;
        *(u8 *)((u8 *)self + 0x90) = 1;
        *(u8 *)((u8 *)self + 0x91) = 1;
        *(s16 *)((u8 *)self + 0x98) = 0;
        *(s16 *)((u8 *)self + 0x9A) = 0;
        *(f32 *)((u8 *)self + 0x9C) = f1;
        *(f32 *)((u8 *)self + 0xA0) = f1;
        *(u8 *)((u8 *)self + 0xA4) = 0xFF;
        *(u8 *)((u8 *)self + 0xA5) = 0xFF;
        *(u8 *)((u8 *)self + 0xA6) = 0xFF;
        *(u8 *)((u8 *)self + 0xA7) = 0xFF;
        *(f32 *)((u8 *)self + 0xA8) = f0;
        ((Sub *)((u8 *)self + 0x84))->v1();
    }
    *(void **)((u8 *)self + 0xAC) = lbl_80295478;
    {
        f32 f1 = lbl_8036AB6C;
        f32 f0 = lbl_8036AB70;
        *(s32 *)((u8 *)self + 0xB0) = 0;
        *(s32 *)((u8 *)self + 0xB4) = 3;
        *(u8 *)((u8 *)self + 0xB8) = 1;
        *(u8 *)((u8 *)self + 0xB9) = 1;
        *(s16 *)((u8 *)self + 0xC0) = 0;
        *(s16 *)((u8 *)self + 0xC2) = 0;
        *(f32 *)((u8 *)self + 0xC4) = f1;
        *(f32 *)((u8 *)self + 0xC8) = f1;
        *(u8 *)((u8 *)self + 0xCC) = 0xFF;
        *(u8 *)((u8 *)self + 0xCD) = 0xFF;
        *(u8 *)((u8 *)self + 0xCE) = 0xFF;
        *(u8 *)((u8 *)self + 0xCF) = 0xFF;
        *(f32 *)((u8 *)self + 0xD0) = f0;
        ((Sub *)((u8 *)self + 0xAC))->v1();
    }
    ((Obj *)self)->v8();
    return self;
}
#pragma cplusplus reset

void *fn_8017A238(void *arg0, s16 arg1) {
    extern u16 lbl_80294CB8[76];
    extern u16 lbl_802920E0[76];
    
    if (arg0 != NULL) {
        *(u16**)((char*)arg0 + 4) = lbl_80294CB8;
        if (arg0 != NULL) {
            *(u16**)((char*)arg0 + 4) = lbl_802920E0;
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void *fn_8017A294(void *arg0, s16 arg1) {
    M2C_UNK fn_800C428C(void *);
    extern u16 lbl_8028FDB0[];
    extern u16 lbl_80292230[];
    extern u8 lbl_80295160[];
    extern u8 lbl_802951B8[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 0) = lbl_80295160;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 0) = lbl_802951B8;
            if (arg0 != NULL) {
                M2C_FIELD(arg0, void **, 0) = lbl_80292230;
                if (arg0 != NULL) {
                    M2C_FIELD(arg0, void **, 0) = lbl_8028FDB0;
                }
            }
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

#pragma cplusplus on
extern "C" void fn_8017A310(void *arg0, void *arg1) {
    void *fn_801FFD74(void *, void *);
    void fn_801FFD5C(void *, s32, void *, void *);
    void fn_801FFD6C(void *);
    extern u8 lbl_80278778[];
    struct Obj {
        u8 pad[0x10];
        virtual void *v0() = 0;
        virtual void *v1() = 0;
    };
    void *temp;

    temp = fn_801FFD74(arg1, lbl_80278778);
    fn_801FFD5C(*(void **)arg0, 1, ((Obj *)arg0)->v1(), temp);
    fn_801FFD6C(temp);
}
#pragma cplusplus reset

void fn_8017A38C(u8 **arg0, u8 *arg1) {
    u8 *p;
    u8 b;

    p = arg0[1];
    b = arg1[0];
    arg0[1] = p + 1;
    *p = b;

    p = arg0[1];
    b = arg1[1];
    arg0[1] = p + 1;
    *p = b;

    p = arg0[1];
    b = arg1[2];
    arg0[1] = p + 1;
    *p = b;

    p = arg0[1];
    b = arg1[3];
    arg0[1] = p + 1;
    *p = b;
}

void fn_8017A3E0(void *arg0, s32 arg1, u8 arg2) {
    M2C_UNK memset(s32, s32, s32);
    struct S { u8 pad[4]; s32 ptr; } *s = (struct S *)arg0;
    s32 dst = s->ptr;
    memset(dst, arg2, arg1);
    s->ptr = s->ptr + arg1;
}

void fn_8017A430(void *arg0, s32 arg1, s32 arg2) {
    M2C_UNK memcpy(s32, s32, s32);
    struct S { u8 pad[4]; s32 ptr; } *s = (struct S *)arg0;
    s32 dst = s->ptr;
    memcpy(dst, arg2, arg1);
    s->ptr = s->ptr + arg1;
}

void fn_8017A480(void *arg0, s32 arg1, s32 arg2) {
    strcpy(M2C_FIELD(arg0, s32 *, 4), arg2);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + arg1);
}

void fn_8017A4CC(u8 **arg0, unsigned long long arg1) {
u8 **pp = &arg0[1];
*(*pp)++ = arg1 >> 56;
*(*pp)++ = arg1 >> 48;
*(*pp)++ = arg1 >> 40;
*(*pp)++ = arg1 >> 32;
*(*pp)++ = arg1 >> 24;
*(*pp)++ = arg1 >> 16;
*(*pp)++ = arg1 >> 8;
*(*pp)++ = arg1;
}

void fn_8017A574(u8 **arg0, u32 arg1) {
    u8 **pp = &arg0[1];
    *(*pp)++ = (u8)(arg1 >> 24);
    *(*pp)++ = (u8)(arg1 >> 16);
    *(*pp)++ = (u8)(arg1 >> 8);
    *(*pp)++ = (u8)arg1;
}

void fn_8017A5C4(u8 **arg0, u16 arg1) {
    u8 **pp = &arg0[1];
    *(*pp)++ = (u8)(arg1 >> 8);
    *(*pp)++ = (u8)arg1;
}

void fn_8017A5EC(void *arg0, s8 arg1) {
    s8 **pp = (s8 **)((u8 *)arg0 + 4);
    *(*pp)++ = arg1;
}

s32 fn_8017A600(void *stream, void *path) {
    /* Open path for reading, alloc a buffer, read the whole file into the stream. */
    void *fn_801FFD74(void *, void *);
    s32 fn_801FFD54(void *, s32, s32);
    void *MemAlloc(s32, void *, s32);
    void fn_801FFD64(void *, s32, s32, void *);
    void fn_801FFD6C(void *);
    extern u8 lbl_80278778[];
    void *out;
    void *fp;
    s32 size;

    out = stream;
    fp = fn_801FFD74(path, lbl_80278778 + 4);
    if (fp == NULL) {
        return 0;
    }
    size = fn_801FFD54(fp, 0, 2);
    fn_801FFD54(fp, 0, 0);
    *(void **)out = MemAlloc(size, lbl_80278778 + 3, 0);
    *((u8 *)out + 0xC) = 1;
    fn_801FFD64(*(void **)out, 1, size, fp);
    fn_801FFD6C(fp);
    return size;
}

s32 fn_8017A6C4(void *arg0, void *arg1) {
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;

    temp_r5 = M2C_FIELD(arg0, u8 **, 4);
    M2C_FIELD(arg0, u8 **, 4) = (u8 *) (temp_r5 + 1);
    if ((s8) *temp_r5 == (s8) M2C_FIELD(arg1, u8 *, 0)) {
        temp_r5_2 = M2C_FIELD(arg0, u8 **, 4);
        M2C_FIELD(arg0, u8 **, 4) = (u8 *) (temp_r5_2 + 1);
        if ((s8) *temp_r5_2 == (s8) M2C_FIELD(arg1, u8 *, 1)) {
            temp_r5_3 = M2C_FIELD(arg0, u8 **, 4);
            M2C_FIELD(arg0, u8 **, 4) = (u8 *) (temp_r5_3 + 1);
            if ((s8) *temp_r5_3 == (s8) M2C_FIELD(arg1, u8 *, 2)) {
                temp_r5_4 = M2C_FIELD(arg0, u8 **, 4);
                M2C_FIELD(arg0, u8 **, 4) = (u8 *) (temp_r5_4 + 1);
                if ((s8) *temp_r5_4 == (s8) M2C_FIELD(arg1, u8 *, 3)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void *fn_8017A764(void *arg0, void *arg1) {
    void *fn_8000D2BC(void *);
    extern u8 lbl_802842A4[];
    extern u8 lbl_802842B8[];
    void *self;
    void *temp;
    s32 zero;

    self = arg0;
    *(void **)((u8 *)self + 0x10) = lbl_802842A4;
    zero = 0;
    *(s32 *)((u8 *)self + 4) = zero;
    *(s32 *)((u8 *)self + 0) = zero;
    *(s32 *)((u8 *)self + 8) = zero;
    *(u8 *)((u8 *)self + 0xc) = zero;
    *(void **)((u8 *)self + 0x10) = lbl_802842B8;
    temp = fn_8000D2BC(arg1);
    *(void **)((u8 *)self + 4) = temp;
    zero = 0;
    *(void **)((u8 *)self + 0) = temp;
    *(u8 *)((u8 *)self + 0xc) = zero;
    return self;
}

static inline void Stream_InitBase(void *self) {
    extern u8 lbl_802842A4[];
    *(void **)((u8 *)self + 0x10) = lbl_802842A4;
    *(s32 *)((u8 *)self + 4) = 0;
    *(s32 *)self = 0;
    *(s32 *)((u8 *)self + 8) = 0;
    *(u8 *)((u8 *)self + 0xC) = 0;
}
#pragma cplusplus on
#pragma push
#pragma global_optimizer on
#pragma optimization_level 2
extern "C" void *fn_8017A7D4(void *arg0, s32 arg1) {
    extern u8 lbl_802842A4[];
    extern u8 lbl_802842B8[];
    void *base;
    s32 zero;
    void *self;

    base = lbl_802842A4;
    self = arg0;
    zero = 0;
    *(void **)((u8 *)self + 0x10) = base;
    *(s32 *)((u8 *)self + 4) = zero;
    *(s32 *)((u8 *)self + 0) = zero;
    *(s32 *)((u8 *)self + 8) = zero;
    *(u8 *)((u8 *)self + 0xc) = zero;
    *(void **)((u8 *)self + 0x10) = lbl_802842B8;
    *(s32 *)((u8 *)self + 4) = arg1;
    *(s32 *)((u8 *)self + 0) = arg1;
    *(u8 *)((u8 *)self + 0xc) = zero;
    return arg0;
}
#pragma pop
#pragma cplusplus reset
void fn_8017A810(void *arg0, s32 arg1, s32 arg2) {
    M2C_UNK memcpy(s32, s32, s32);
    struct S { u8 pad[4]; s32 ptr; } *s = (struct S *)arg0;
    s32 src = s->ptr;
    memcpy(arg2, src, arg1);
    s->ptr = s->ptr + arg1;
}

u64 fn_8017A860(s8 **arg0) {
    u64 v = (u64)(u8)*arg0[1]++ << 56;
    v += (u64)(u8)*arg0[1]++ << 48;
    v += (u64)(u8)*arg0[1]++ << 40;
    v += (u64)(u8)*arg0[1]++ << 32;
    v += (u64)(u8)*arg0[1]++ << 24;
    v += (u64)(u8)*arg0[1]++ << 16;
    v += (u64)(u8)*arg0[1]++ << 8;
    v += (u64)(u8)*arg0[1]++;
    return v;
}

u32 fn_8017A950(u8 **arg0) {
    u32 v;
    v  = (u32)*arg0[1]++ << 24;
    v += ((*arg0[1]++ << 16) & 0x00FF0000);
    v += ((*arg0[1]++ << 8) & 0x0000FF00);
    v += *arg0[1]++;
    return v;
}

s32 fn_8017A9B0(void *arg0) {
    u8 **pp = (u8 **)((u8 *)arg0 + 4);
    u8 hi = *(*pp)++;
    u8 lo = *(*pp)++;

    return (hi << 8) + lo;
}

u8 fn_8017A9DC(void *arg0) {
    u8 **pp = (u8 **)((u8 *)arg0 + 4);
    return *(*pp)++;
}

void fn_8017A9F0(s32 arg0, s32 arg1, void *arg2) {
    void *fn_8000CAA0(void *, void *);
    void fn_8000C070(void *, u8);
    extern u8 lbl_80295370[];
    void *proc;

    proc = fn_8000CAA0(lbl_80295370, arg2);
    M2C_FIELD(proc, s32 *, 0x30) = arg0;
    M2C_FIELD(proc, s32 *, 0x38) = arg1;
    fn_8000C070(proc, 3);
}

void fn_8017AA48(s32 arg0, s32 arg1, void *arg2) {
    void *fn_8000CAA0(void *, void *);
    void fn_8000C070(void *, u8);
    extern u8 lbl_80295370[];
    void *proc;

    proc = fn_8000CAA0(lbl_80295370, arg2);
    M2C_FIELD(proc, s32 *, 0x30) = arg0;
    M2C_FIELD(proc, s32 *, 0x38) = arg1;
    fn_8000C070(proc, 0);
}

#pragma cplusplus on
extern "C" void fn_8017AAA0(void *arg0) {
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
    };
    ((Obj *)arg0)->v6();
}

#pragma use_lmw_stmw on
#pragma push
#pragma always_inline on
#pragma cplusplus off
static inline void Body_fn_8017AACC(void *arg0)
{
    void *fn_80105C5C(void *, u8);
    u8 fn_80105BC0(void *, u8);
    void fn_801475FC(void *, s32);
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_80278780[];
    s32 baseAddr;
    u8 has;
    u8 gate;
    s32 prev;
    s32 held;
    s32 idx;
    s16 saved;
    s32 edge;
    s32 buttons;
    void *item;
    u32 count;
    u8 skip;

    gate = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) {
        gate = 1;
    }
    if (gate == 0) {
        count = 0;
        saved = *(s16 *)((u8 *)arg0 + 0x3E);
        {
            u8 *pad = (u8 *)lbl_80367240;
            held = *(s32 *)(pad + 4);
            prev = *(s32 *)(pad + 8);
            buttons = *(s32 *)(pad + 0xC);
        }
        edge = held & (prev ^ held);
        baseAddr = *(s32 *)((u8 *)arg0 + 0x4C);
        for (idx = (s32)count; idx < 0x62; idx++) {
            item = fn_80105C5C((void *)(baseAddr + 0x1BC), (u8)idx);
            if (item != NULL) {
                if (*(u8 *)((u8 *)item + 0x19) != 0) {
                    if (*(u8 *)((u8 *)item + 0x19) != 0) {
                        has = fn_80105BC0((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 0x4C) + 0x18C) + 0x1C,
                                          *(u8 *)((u8 *)item + 0x18));
                    } else {
                        has = 0;
                    }
                    if (has == 0) {
                        if (*(u8 *)((u8 *)item + 0x19) != 0) {
                            skip = 0;
                            if (*(u8 *)((u8 *)item + 0x19) != 0 && *(u8 *)((u8 *)item + 0x1A) == 0) {
                                skip = 1;
                            }
                        } else {
                            skip = 0;
                        }
                        if (skip == 0) {
                            count += 1;
                        }
                    }
                }
            }
        }

        if (count == 0) {
            *(s16 *)((u8 *)arg0 + 0x3E) = -1;
        } else {
            if (buttons & 0x08000008) {
                *(s16 *)((u8 *)arg0 + 0x3E) = (s16)(*(s16 *)((u8 *)arg0 + 0x3E) - 1);
                if (*(s16 *)((u8 *)arg0 + 0x3E) < 0) {
                    if (buttons == edge) {
                        *(s16 *)((u8 *)arg0 + 0x3E) = (s16)(count - 1);
                    } else {
                        *(s16 *)((u8 *)arg0 + 0x3E) = 0;
                    }
                }
            } else if (buttons & 0x04000004) {
                *(s16 *)((u8 *)arg0 + 0x3E) = (s16)(*(s16 *)((u8 *)arg0 + 0x3E) + 1);
                if ((u32)*(s16 *)((u8 *)arg0 + 0x3E) >= count) {
                    if (buttons == edge) {
                        *(s16 *)((u8 *)arg0 + 0x3E) = 0;
                    } else {
                        *(s16 *)((u8 *)arg0 + 0x3E) = (s16)(count - 1);
                    }
                }
            }
            if (saved != *(s16 *)((u8 *)arg0 + 0x3E)) {
                fn_801475FC(lbl_80278780 + 0x6B, 0x64);
            }
        }
    }
}
#pragma cplusplus reset
extern "C" void fn_8017AACC(void *arg0) { Body_fn_8017AACC(arg0); }
#pragma always_inline reset
#pragma pop

#pragma use_lmw_stmw on
#pragma cplusplus on
#if TARGET_PC
extern "C" void fe9_mouse_rows(const void *owner, int first, int n, int x0, int y0, int w, int rowH, int cur, int active);
#endif
extern "C" void fn_8017AC8C(void *arg0, void *arg1) {
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800102BC(s32, f32);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, u8);
    void fn_8008BF68(s16, s32, u8);
    u8 fn_80105BC0(void *, u8);
    void *fn_80105C5C(void *, u8);
    extern f32 lbl_8036AB90;
    extern f32 lbl_8036AB94;
    extern f32 lbl_8036AB98;
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
    };
    s16 temp_r25;
    s32 var_r26;
    void *temp_r27;
    void *temp_r28;
    void *self;
    void *other;
    s32 var_r31;
    s16 temp_r4;
    u8 var_r3;
    u8 var_r3_2;
    u8 flag;
    u8 check;
    u32 var_r0;
    s32 avg_a;
    s32 avg_b;

    self = arg0;
    other = arg1;
    ((Obj *)arg0)->v3();
    temp_r25 = *(s16 *)((u8 *)self + 0x3E);
    if (temp_r25 >= 0) {
        var_r26 = 0;
        for (var_r31 = 0; var_r31 < 0x62; var_r31++) {
            temp_r28 = fn_80105C5C((u8 *)*(void **)((u8 *)self + 0x4C) + 0x1BC, (u8)var_r31);
            if (temp_r28 != NULL) {
                if (*(u8 *)((u8 *)temp_r28 + 0x19) != 0) {
                    if (*(u8 *)((u8 *)temp_r28 + 0x19) != 0) {
                        var_r3 = fn_80105BC0((u8 *)*(void **)((u8 *)*(void **)((u8 *)self + 0x4C) + 0x18C) + 0x1C,
                                             *(u8 *)((u8 *)temp_r28 + 0x18));
                    } else {
                        var_r3 = 0;
                    }
                    if (var_r3 == 0) {
                        if (*(u8 *)((u8 *)temp_r28 + 0x19) != 0) {
                            var_r3_2 = 0;
                            if (*(u8 *)((u8 *)temp_r28 + 0x19) != 0 && *(u8 *)((u8 *)temp_r28 + 0x1A) == 0) {
                                var_r3_2 = 1;
                            }
                        } else {
                            var_r3_2 = 0;
                        }
                        if (var_r3_2 != 0) {
                            var_r26 += 1;
                        }
                    }
                }
            }
        }
        temp_r4 = *(s16 *)((u8 *)self + 0x40);
        var_r31 = (s16)(((temp_r25 + var_r26) << 5) + 0x46);
        if (temp_r4 < 0 || *(s16 *)((u8 *)self + 0x42) < 0) {
            *(s16 *)((u8 *)self + 0x40) = 0x8B;
            *(s16 *)((u8 *)self + 0x42) = (s16)var_r31;
        } else {
            avg_a = temp_r4 + 0x8C;
            avg_b = var_r31 + 1;
            *(s16 *)((u8 *)self + 0x40) = (s16)(avg_a >> 1);
            *(s16 *)((u8 *)self + 0x42) = (s16)((*(s16 *)((u8 *)self + 0x42) + avg_b) >> 1);
        }
        if (*(u8 *)((u8 *)self + 0x3C) != 0) {
            temp_r25 = 0;
            for (var_r26 = 0; var_r26 < 0x62; var_r26++) {
                temp_r28 = fn_80105C5C((u8 *)*(void **)((u8 *)self + 0x4C) + 0x1BC, (u8)var_r26);
                if (temp_r28 != NULL) {
                    if (*(u8 *)((u8 *)temp_r28 + 0x19) != 0) {
                        if (*(u8 *)((u8 *)temp_r28 + 0x19) != 0) {
                            var_r3 = fn_80105BC0((u8 *)*(void **)((u8 *)*(void **)((u8 *)self + 0x4C) + 0x18C) + 0x1C,
                                                 *(u8 *)((u8 *)temp_r28 + 0x18));
                        } else {
                            var_r3 = 0;
                        }
                        if (var_r3 == 0) {
                            if (*(u8 *)((u8 *)temp_r28 + 0x19) != 0) {
                                var_r3_2 = 0;
                                if (*(u8 *)((u8 *)temp_r28 + 0x19) != 0 && *(u8 *)((u8 *)temp_r28 + 0x1A) == 0) {
                                    var_r3_2 = 1;
                                }
                            } else {
                                var_r3_2 = 0;
                            }
                            if (var_r3_2 == 0) {
                                temp_r25 += 1;
                            }
                        }
                    }
                }
            }
            if (temp_r25 != 0) {
                flag = 0;
                check = flag;
                if (*(u8 *)((u8 *)other + 0x2D) == 0 && *(u8 *)((u8 *)other + 0x2E) == 0) {
                    check = 1;
                }
                if (check != 0) {
                    if (*(u32 *)((u8 *)other + 0x34) != 0) {
                        var_r0 = *(u32 *)((u8 *)*(void **)((u8 *)other + 0x38) + 8);
                    } else {
                        var_r0 = 0;
                    }
                    if ((void *)FE9_PTR(var_r0) == self) {
                        flag = 1;
                    }
                }
                fn_8000A258();
                fn_80009C0C(lbl_8036AB90);
                fn_8000A248();
#if TARGET_PC
                fe9_mouse_rows(self, 0, temp_r25, 0x8B, (s16)var_r31 - (*(s16 *)((u8 *)self + 0x3E) << 5), 0x9C, 0x20,
                               *(s16 *)((u8 *)self + 0x3E), flag);   /* mouse.cpp */
#endif
                fn_8008BF68(*(s16 *)((u8 *)self + 0x40),
                            *(s16 *)((u8 *)self + 0x42) + (s16)((0x20 - fn_800102BC(-1, lbl_8036AB94)) >> 1),
                            flag);
                fn_8000A258();
                fn_80009C0C(lbl_8036AB98);
                fn_8000A248();
                fn_8008AB7C(0xD9, (s16)var_r31 + 0x10, 0x9C, 0x18, 0x19, 0x4C, flag);
            }
        }
    }
}

#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8017AF30(void *arg0, void *arg1) {
    void fn_80009B98(void);
    void fn_80009BC0(void (*)(void *), s16 *);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8008B464(void *, s32, s32);
    void fn_8008BA80(void *, s32, s32, s32);
    u8 fn_80105BC0(void *, u8);
    void *fn_80105C5C(void *, u8);
    void fn_8013F748(void *, s16 *, s16 *);
    void fn_8013F920(void *);
    extern f32 lbl_8036AB9C;
    extern f32 lbl_8036ABA0;
    extern f32 lbl_8036ABA4;
    struct Obj {
        virtual void v08() = 0;
        virtual void v0C() = 0;
        virtual void v10() = 0;
        virtual void v14(void *) = 0;
        virtual void v18() = 0;
        virtual void v1C() = 0;
        virtual void v20() = 0;
        virtual void v24() = 0;
        virtual void v28() = 0;
        virtual void v2C() = 0;
        virtual s32 v30(void *) = 0;
        virtual void v34(s32, s32, s32, void *, s32, s32) = 0;
        virtual void v38(s32, s16, s32, void *, s32, s32) = 0;
        virtual void v3C(s32, s16, s32, void *, s32, s32) = 0;
        virtual void v40() = 0;
        u8 pad4[6];
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        s16 unk12;
        s16 unk14;
        s16 unk16;
        s16 unk18;
        u8 pad1A[0x44 - 0x1A];
        s16 unk44;
        s16 unk46;
        s16 unk48;
        s16 unk4A;
        void *unk4C;
        u8 pad50[4];
        u8 unk54;
        u8 pad55[3];
        s32 unk58;
        void *unk5C;
        f32 unk60;
    };
    s16 y_off;
    s16 w, h;
    s16 *rect;
    s16 j;
    void *panel;
    s32 y2;
    s32 flag;
    u8 check;
    u32 var_r0;
    void *item;
    s32 i;
    s32 y;
    s32 x_add;
    u8 var_r3;
    u8 var_r3_2;
    Obj *self;
    void *other;

    self = (Obj *)arg0;
    other = arg1;
    self->v40();
    y_off = (s16)(((s16)(self->unkE - self->unkA) - 0x108) >> 1);
    switch (self->unk54) {
    case 1:
        fn_8008B464(self->unk4C, y_off, -0x62);
        break;
    case 2:
        fn_8008BA80(self->unk4C, y_off, -0x26, 0);
        break;
    }
    self->v14(other);

    h = (s16)(self->unk18 - self->unk14);
    rect = &self->unk44;
    w = (s16)(self->unk16 - self->unk12);
    self->unk44 = 0;
    self->unk46 = 0;
    self->unk48 = w;
    self->unk4A = h;
    fn_8013F748(self, rect, rect);
    rect = &self->unk48;
    fn_8013F748(self, rect, rect);

    fn_8000A258();
    fn_80009C0C(lbl_8036AB9C);
    fn_80009BC0(fn_8013F920, &self->unk44);
    fn_8000A248();

    flag = 0;
    panel = self->unk4C;
    check = flag;
    if (*(u8 *)((u8 *)other + 0x2D) == 0 && *(u8 *)((u8 *)other + 0x2E) == 0) {
        check = 1;
    }
    if (check != 0) {
        if (*(u32 *)((u8 *)other + 0x34) != 0) {
            var_r0 = *(u32 *)((u8 *)*(void **)((u8 *)other + 0x38) + 8);
        } else {
            var_r0 = 0;
        }
        if ((void *)FE9_PTR(var_r0) == self) {
            flag = 1;
        }
    }

    i = 0;
    y = 0x48;
    for (; i < 0x62; i++) {
        item = fn_80105C5C((u8 *)*(void **)((u8 *)panel + 0x18C) + 0x1C, (u8)i);
        if (item) {
            if (*(u8 *)((u8 *)item + 0x19) != 0) {
                self->v34(y, 8, 0xFF, item, flag, self->v30(item));
                y += 0x6D;
            }
        }
    }

    j = 0x46;
    y2 = 0;
    for (; y2 < 0x62; y2++) {
        item = fn_80105C5C((u8 *)panel + 0x1BC, (u8)y2);
        if (item) {
            if (*(u8 *)((u8 *)item + 0x19) != 0) {
                if (*(u8 *)((u8 *)item + 0x19) != 0) {
                    var_r3 = fn_80105BC0((u8 *)*(void **)((u8 *)self->unk4C + 0x18C) + 0x1C,
                                         *(u8 *)((u8 *)item + 0x18));
                } else {
                    var_r3 = 0;
                }
                if (var_r3 == 0) {
                    if (*(u8 *)((u8 *)item + 0x19) != 0) {
                        var_r3_2 = 0;
                        if (*(u8 *)((u8 *)item + 0x19) != 0 && *(u8 *)((u8 *)item + 0x1A) == 0) {
                            var_r3_2 = 1;
                        }
                    } else {
                        var_r3_2 = 0;
                    }
                    if (var_r3_2 != 0) {
                        self->v38(0x8B, j, 0xFF, item, flag, self->v30(item));
                        j += 0x20;
                    }
                }
            }
        }
    }

    item = (void *)0xFF;
    x_add = 0;
    switch (self->unk58) {
    case 1:
        x_add = (s32)(lbl_8036ABA0 * self->unk60);
        break;
    case 2:
        x_add = 0x20;
        item = (void *)(s32)(lbl_8036ABA4 * self->unk60);
        break;
    }
    y2 = j + (u8)x_add;

    i = 0;
    for (; i < 0x62; i++) {
        y = (s32)fn_80105C5C((u8 *)panel + 0x1BC, (u8)i);
        if (y) {
            if (*(u8 *)((u8 *)y + 0x19) != 0) {
                if (*(u8 *)((u8 *)y + 0x19) != 0) {
                    var_r3 = fn_80105BC0((u8 *)*(void **)((u8 *)self->unk4C + 0x18C) + 0x1C,
                                         *(u8 *)((u8 *)y + 0x18));
                } else {
                    var_r3 = 0;
                }
                if (var_r3 == 0) {
                    if (*(u8 *)((u8 *)y + 0x19) != 0) {
                        var_r3_2 = 0;
                        if (*(u8 *)((u8 *)y + 0x19) != 0 && *(u8 *)((u8 *)y + 0x1A) == 0) {
                            var_r3_2 = 1;
                        }
                    } else {
                        var_r3_2 = 0;
                    }
                    if (var_r3_2 == 0) {
                        switch (self->unk58) {
                        case 1:
                            if (*(u8 *)((u8 *)self->unk5C + 0x18) < *(u8 *)((u8 *)y + 0x18)) {
                                self->v3C(0x8B, (s16)y2, 0xFF, (void *)y, flag, self->v30((void *)y));
                            } else {
                                self->v3C(0x8B, j, 0xFF, (void *)y, flag, self->v30((void *)y));
                            }
                            break;
                        case 2:
                            if (*(u8 *)((u8 *)self->unk5C + 0x18) == *(u8 *)((u8 *)y + 0x18)) {
                                self->v3C(0x8B, j, (s32)item, (void *)y, flag, self->v30((void *)y));
                            } else {
                                self->v3C(0x8B, j, 0xFF, (void *)y, flag, self->v30((void *)y));
                            }
                            break;
                        default:
                            self->v3C(0x8B, j, 0xFF, (void *)y, flag, self->v30((void *)y));
                            break;
                        }
                        y2 += 0x20;
                        j += 0x20;
                    }
                }
            }
        }
    }

    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
}
#pragma global_optimizer on
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_80105A5C(void *);
#pragma cplusplus on
extern "C" void fn_801547E4(s16, s16, s16, s16, f32, s32, s32, s32);
extern "C" void fn_8017B4A8(void *arg0, s32 arg1) {
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2(s32) = 0;
    };
    extern u8 lbl_80278780[];
    extern f32 lbl_8036ABA8;
    u8 *unit;
    s32 num;
    f32 target;
    f32 cur;
    s16 w,h;

    unit = M2C_FIELD(arg0, u8 **, 0x4C);
    num = fn_80105A5C(unit + 0x1BC);
    target = num - fn_80105A5C(M2C_FIELD(unit, u8 **, 0x18C) + 0x1C);
    cur = M2C_FIELD(arg0, f32 *, 0x50);
    if (target < cur) {
        M2C_FIELD(arg0, f32 *, 0x50) = cur - lbl_8036ABA8;
        if (M2C_FIELD(arg0, f32 *, 0x50) < target) {
            M2C_FIELD(arg0, f32 *, 0x50) = target;
        }
        fn_801475FC(lbl_80278780 + 0x87, 0x64);
    } else if (target > cur) {
        M2C_FIELD(arg0, f32 *, 0x50) = cur + lbl_8036ABA8;
        if (M2C_FIELD(arg0, f32 *, 0x50) > target) {
            M2C_FIELD(arg0, f32 *, 0x50) = target;
        }
        fn_801475FC(lbl_80278780 + 0x9E, 0x64);
    }
    ((Obj *)arg0)->v2(arg1);
    h = M2C_FIELD(arg0, s16 *, 0x10) - M2C_FIELD(arg0, s16 *, 0xC);
    w = M2C_FIELD(arg0, s16 *, 0xE) - M2C_FIELD(arg0, s16 *, 0xA);
    fn_801547E4(0, 0, w, h, M2C_FIELD(arg0, f32 *, 0x50),
                M2C_FIELD(M2C_FIELD(unit, u8 **, 0x18C), u8 *, 0x40), 0xCC, 0x10);
}
#pragma cplusplus reset

#pragma use_lmw_stmw on
void fn_8017B5F4(void *arg0, s16 arg1, s16 arg2, u8 arg3, void *arg4, s32 arg5, u8 arg6) {
    void fn_80006B18(s32, s32, s32, s32, u8);
    void fn_80007220(s32, f32);
    void fn_80007668(void *);
    void fn_8001019C(s16, s16, s32, void *, ...);
    s32 fn_800102BC(s32, f32);
    void fn_8005AC24(void *, s32, s32, u8);
    s32 fn_8010586C(void *);
    u32 *fn_8018D900(s32);
    extern u8 lbl_80278780[];
    extern u8 lbl_802F0350[];
    extern f32 lbl_8036AB94;
    extern f32 lbl_8036ABB8;
    s32 flag = arg6 ? 1 : 0;
    u32 sp8;
    s16 off;

    fn_8000A258();
    fn_8000A174(0, (u16)(*(s32 *)((u8 *)arg0 + 0x34) | 3));
    fn_80009B8C(arg3);
    fn_8000A248();
    off = (s16)((0x20 - fn_800102BC(-1, lbl_8036AB94)) >> 1);
    fn_8001019C((s16)(arg1 + 0x20), (s16)(arg2 + off), flag, lbl_80278780 + 0xB3, fn_8010586C(arg4));
    fn_80007898(6);
    sp8 = *fn_8018D900(flag);
    fn_80007668(&sp8);
    fn_80007220(1, lbl_8036ABB8);
    fn_80006B18(arg1 + 0x8C, arg2 + off, 0, 0, *((u8 *)arg4 + 0x1A));
    fn_80007884();
    fn_8005AC24(lbl_802F0350, arg1, arg2, *((u8 *)arg4 + 0x19));
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}
#pragma use_lmw_stmw reset
void fn_8017B728(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5, u8 arg6) {
    void fn_8000A258(void);
    void fn_8000A174(s32, u16);
    void fn_80009B8C(s32);
    void fn_8000A248(void);
    s32 fn_800102BC(s32, f32);
    void fn_8001019C(s16, s16, s32, void *, ...);
    void fn_8005AC24(void *, s16, s16, u8);
    s32 fn_8010586C(void *);
    extern u8 lbl_80278780[];
    extern u8 lbl_802F0350[];
    extern f32 lbl_8036AB94;
    void *self = arg0;
    s32 a1 = arg1;
    s32 a2 = arg2;
    s32 color = arg3;
    u8 flag = 0;
    void *unit = arg4;
    s16 y, x;
    s32 ret;
    s16 off;

    if (arg6 != 0) {
        flag = 0x12;
    }
    fn_8000A258();
    fn_8000A174(0, (u16)(*(s32 *)((u8 *)self + 0x34) | 3));
    fn_80009B8C(color);
    fn_8000A248();
    off = (s16)((0x20 - fn_800102BC(-1, lbl_8036AB94)) >> 1);
    ret = fn_8010586C(unit);
    x = (s16)a1;
    y = (s16)a2;
    fn_8001019C((s16)(x + 0x20), (s16)(y + off), flag, lbl_80278780 + 0xB3, ret);
    fn_8005AC24(lbl_802F0350, x, y, *((u8 *)unit + 0x19));
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}

void fn_8017B810(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5, u8 arg6) {
    void fn_8000A258(void);
    void fn_8000A174(s32, u16);
    void fn_80009B8C(s32);
    void fn_8000A248(void);
    s32 fn_800102BC(s32, f32);
    void fn_8001019C(s16, s16, s32, void *, ...);
    void fn_8005AC24(void *, s16, s16, u8);
    s32 fn_8010586C(void *);
    extern u8 lbl_80278780[];
    extern u8 lbl_802F0350[];
    extern f32 lbl_8036AB94;
    void *self;
    s32 a1;
    s32 a2;
    s32 color;
    void *unit;
    u8 flag;
    s16 y, x;
    s32 ret;
    s16 off;

    self = arg0;
    a1 = arg1;
    a2 = arg2;
    color = arg3;
    unit = arg4;
    flag = 0;
    if (arg6 != 0) {
        flag = 0x11;
    }
    fn_8000A258();
    fn_8000A174(0, (u16)(*(s32 *)((u8 *)self + 0x34) | 3));
    fn_80009B8C(color);
    fn_8000A248();
    off = (s16)((0x20 - fn_800102BC(-1, lbl_8036AB94)) >> 1);
    ret = fn_8010586C(unit);
    x = (s16)a1;
    y = (s16)a2;
    fn_8001019C((s16)(x + 0x20), (s16)(y + off), flag, lbl_80278780 + 0xB3, ret);
    fn_8005AC24(lbl_802F0350, x, y, *((u8 *)unit + 0x19));
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}
s32 fn_8017B8F8(s32 unused, s32 arg1) {
    return arg1 != 0;
}

#pragma use_lmw_stmw on
void *fn_8017B908(void *arg0) {
    u8 fn_80105BC0(void *, u8);
    void *fn_80105C5C(void *, u8);
    void *self;
    void *p;
    s32 base;
    s32 i;
    u32 count;
    u8 r;
    u8 r2;
    s32 match;

    count = 0;
    self = arg0;
    i = (s32)count;
    base = (s32)*(void **)((u8 *)arg0 + 0x4C);
    do {
        p = fn_80105C5C((void *)(base + 0x1BC), (u8)i);
        if (p != NULL) {
            if (*(u8 *)((u8 *)p + 0x19) != 0) {
                if (*(u8 *)((u8 *)p + 0x19) != 0) {
                    r = fn_80105BC0(
                        (u8 *)*(void **)((u8 *)*(void **)((u8 *)self + 0x4C) + 0x18C) + 0x1C,
                        *(u8 *)((u8 *)p + 0x18));
                } else {
                    r = 0;
                }
                if (r == 0) {
                    if (*(u8 *)((u8 *)p + 0x19) != 0) {
                        r2 = 0;
                        if (*(u8 *)((u8 *)p + 0x19) != 0 && *(u8 *)((u8 *)p + 0x1A) == 0) {
                            r2 = 1;
                        }
                    } else {
                        r2 = 0;
                    }
                    if (r2 == 0) {
                        count += 1;
                    }
                }
            }
        }
        i += 1;
    } while (i < 0x62);
    if (count == 0 || (s16)*(s16 *)((u8 *)self + 0x3E) < 0) {
        return NULL;
    }
    match = 0;
    i = 0;
    count = (u32)*(void **)((u8 *)self + 0x4C);
    do {
        p = fn_80105C5C((void *)(count + 0x1BC), (u8)i);
        if (p != NULL) {
            if (*(u8 *)((u8 *)p + 0x19) != 0) {
                if (*(u8 *)((u8 *)p + 0x19) != 0) {
                    r = fn_80105BC0(
                        (u8 *)*(void **)((u8 *)*(void **)((u8 *)self + 0x4C) + 0x18C) + 0x1C,
                        *(u8 *)((u8 *)p + 0x18));
                } else {
                    r = 0;
                }
                if (r == 0) {
                    if (*(u8 *)((u8 *)p + 0x19) != 0) {
                        r2 = 0;
                        if (*(u8 *)((u8 *)p + 0x19) != 0 && *(u8 *)((u8 *)p + 0x1A) == 0) {
                            r2 = 1;
                        }
                    } else {
                        r2 = 0;
                    }
                    if (r2 == 0) {
                        if ((s16)match++ == *(s16 *)((u8 *)self + 0x3E)) {
                            return p;
                        }
                    }
                }
            }
        }
        i += 1;
    } while (i < 0x62);
    return NULL;
}
void fn_8017BA98(s32 *arg0, void *arg1) {
    void *fn_80105C5C(void *, u8);
    u8 fn_80105BC0(void *, u8);
    s32 *fn_8013F748(void *, s32 *, s16 *);
    s32 spC;
    struct { s16 x; s16 y; } sp8;
    s16 y;
    s32 i;
    s32 base;
    s32 count;
    void *p;
    u8 r;
    u8 r2;

    count = 0;
    y = *(s16 *)((u8 *)arg1 + 0x3E);
    base = (s32)*(void **)((u8 *)arg1 + 0x4C);
    i = count;
    do {
        p = fn_80105C5C((void *)(base + 0x1BC), (u8)i);
        if (p != NULL) {
            if (*(u8 *)((u8 *)p + 0x19) != 0) {
                if (*(u8 *)((u8 *)p + 0x19) != 0) {
                    r = fn_80105BC0(
                        (u8 *)*(void **)((u8 *)*(void **)((u8 *)arg1 + 0x4C) + 0x18C) + 0x1C,
                        *(u8 *)((u8 *)p + 0x18));
                } else {
                    r = 0;
                }
                if (r == 0) {
                    if (*(u8 *)((u8 *)p + 0x19) != 0) {
                        r2 = 0;
                        if (*(u8 *)((u8 *)p + 0x19) != 0 && *(u8 *)((u8 *)p + 0x1A) == 0) {
                            r2 = 1;
                        }
                    } else {
                        r2 = 0;
                    }
                    if (r2 != 0) {
                        count += 1;
                    }
                }
            }
        }
        i += 1;
    } while (i < 0x62);
    sp8.x = 0x8B;
    sp8.y = (s16)(((s16)(y + count) << 5) + 0x46);
    *arg0 = *fn_8013F748(arg1, &spC, &sp8.x);
}

void fn_8017BB94(void *arg0) {
    u8 fn_80105BC0(void *, u8);
    void *fn_80105C5C(void *, u8);
    void *self;
    void *p;
    s32 i;
    s32 base;
    s16 count;
    u8 r;
    u8 r2;
    s32 lim;
    s32 cur;
    s32 total;

    count = 0;
    self = arg0;
    i = count;
    base = (s32)*(void **)((u8 *)arg0 + 0x4C);
    do {
        p = fn_80105C5C((void *)(base + 0x1BC), (u8)i);
        if (p != NULL) {
            if (*(u8 *)((u8 *)p + 0x19) != 0) {
                if (*(u8 *)((u8 *)p + 0x19) != 0) {
                    r = fn_80105BC0(
                        (u8 *)*(void **)((u8 *)*(void **)((u8 *)self + 0x4C) + 0x18C) + 0x1C,
                        *(u8 *)((u8 *)p + 0x18));
                } else {
                    r = 0;
                }
                if (r == 0) {
                    if (*(u8 *)((u8 *)p + 0x19) != 0) {
                        r2 = 0;
                        if (*(u8 *)((u8 *)p + 0x19) != 0 && *(u8 *)((u8 *)p + 0x1A) == 0) {
                            r2 = 1;
                        }
                    } else {
                        r2 = 0;
                    }
                    if (r2 == 0) {
                        count += 1;
                    }
                }
            }
        }
        i += 1;
    } while (i < 0x62);
    total = (s16)count;
    if (total == 0) {
        *(s16 *)((u8 *)self + 0x3E) = -1;
    } else {
        cur = *(s16 *)((u8 *)self + 0x3E);
        lim = total - 1;
        if (cur < total) {
            lim = cur;
        }
        *(s16 *)((u8 *)self + 0x3E) = lim;
        if (*(s16 *)((u8 *)self + 0x3E) < 0) {
            *(s16 *)((u8 *)self + 0x3E) = 0;
        }
    }
}

#pragma use_lmw_stmw reset

#pragma scheduling off
#pragma push
#pragma opt_propagation off
s32 fn_8017BC94(void *arg0) {
    u8 fn_80105BC0(void *, u8);
    void *fn_80105C5C(void *, u8);
    void *self;
    s32 base;
    s32 count;
    s32 i;
    void *p;
    void *base2;
    void *addr;
    u8 slot;
    u8 r;
    u8 r2;

    self = arg0;
    base = *(s32 *)((u8 *)arg0 + 0x4C);
    count = 0;
    i = 0;
    do {
        p = fn_80105C5C((void *)(base + 0x1BC), (u8)i);
        if (p != NULL) {
            if (*(u8 *)((u8 *)p + 0x19) != 0) {
                if (*(u8 *)((u8 *)p + 0x19) != 0) {
                    base2 = *(void **)((u8 *)self + 0x4C);
                    slot = *(u8 *)((u8 *)p + 0x18);
                    addr = (u8 *)*(void **)((u8 *)base2 + 0x18C) + 0x1C;
                    r = fn_80105BC0(addr, slot);
                } else {
                    r = 0;
                }
                if (!r) {
                    if (*(u8 *)((u8 *)p + 0x19) != 0) {
                        r2 = 0;
                        if (*(u8 *)((u8 *)p + 0x19) != 0 && *(u8 *)((u8 *)p + 0x1A) == 0) {
                            r2 = 1;
                        }
                    } else {
                        r2 = 0;
                    }
                    if (!r2) {
                        count += 1;
                    }
                }
            }
        }
        i += 1;
    } while (i < 0x62);
    return count;
}
#pragma pop
#pragma scheduling on
#pragma cplusplus off
s32 fn_8017BD58(const void *arg0_c) { void *arg0 = (void *)arg0_c;
u8 fn_80105BC0(void *, u8);
void *fn_80105C5C(void *, u8);
u8 *base = *(u8 **)((u8 *)arg0 + 0x4C);
s32 count = 0;
s32 i;
void *self = arg0;
for (i=0;i<0x62;i++) {
u8 *skill = fn_80105C5C(base + 0x1BC, (u8)i);
if (skill && skill[0x19]) {
u8 has;
if (skill[0x19]) has = fn_80105BC0((u8 *)*(void **)((u8 *)*(void **)((u8 *)self+0x4C)+0x18C)+0x1C, skill[0x18]);
else has=0;
if (!has) count++;
}
}
return count;
}

void fn_8017BE00(void *arg0) {
    M2C_UNK fn_80105D4C(s32, u8, s32);
    s32 temp_r5;

    temp_r5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x4C);
    fn_80105D4C(temp_r5 + 0x1BC, M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), u8 *, 0x18), temp_r5);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 0x3C) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x58) = 0;
}

#pragma global_optimizer off
void fn_8017BE54(void *arg0) {
u8 fn_80105BC0(void *, u8); void *fn_80105C5C(void *, u8);
extern f32 lbl_8036ABBC;
void *unit; void *parent; void *item; void *self;
s32 i; u8 check; u8 found; f32 f;
f = lbl_8036ABBC;
self = arg0;
i = 0;
*(s32 *)((u8 *)self + 0x34) = i;
*(void **)((u8 *)*(void **)((u8 *)self + 0x30) + 0x5c) = *(void **)((u8 *)self + 0x38);
*(f32 *)((u8 *)*(void **)((u8 *)self + 0x30) + 0x60) = f;
unit = *(void **)((u8 *)*(void **)((u8 *)self + 0x30) + 0x4c);
for (; i < 0x62; i++) {
item = fn_80105C5C((u8 *)unit + 0x1bc, (u8)i);
if (item && *(u8 *)((u8 *)item + 0x19)) {
parent = *(void **)((u8 *)self + 0x30);
if (*(u8 *)((u8 *)item + 0x19) == 0)
check = 0;
else {
if (*(u8 *)((u8 *)item + 0x19) != 0)
check = fn_80105BC0((u8 *)*(void **)((u8 *)*(void **)((u8 *)parent + 0x4c) + 0x18c) + 0x1c, *(u8 *)((u8 *)item + 0x18));
else
check = 0;
if (check)
check = 0;
else
check = fn_80105BC0((u8 *)*(void **)((u8 *)parent + 0x4c) + 0x1bc, *(u8 *)((u8 *)item + 0x18));
}
if (check && *(u8 *)((u8 *)*(void **)((u8 *)self + 0x38) + 0x18) < *(u8 *)((u8 *)item + 0x18)) {
found = 1;
goto done;
}
}
}
found = 0;
done:
if (found) {
void *p = *(void **)((u8 *)self + 0x30);
*(s32 *)((u8 *)p + 0x58) = 1;
} else {
void *p = *(void **)((u8 *)self + 0x30);
*(s32 *)((u8 *)p + 0x58) = 2;
}
}
#pragma global_optimizer on

void fn_8017BF6C(void *arg0) {
    f32 fn_800067BC(s32, s32, f32, f32, f32, f32);
    void fn_80105D4C(s32, u8, s32);
    void fn_8000C188(void *);
    extern f32 lbl_8036AB94;
    extern f32 lbl_8036ABA0;
    extern f32 lbl_8036ABBC;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r5;
    f32 temp_f0;

    temp_r0 = *(s32 *)((u8 *)arg0 + 0x34) + 1;
    *(s32 *)((u8 *)arg0 + 0x34) = temp_r0;
    if (temp_r0 >= 0x20) {
        *(s32 *)((u8 *)arg0 + 0x34) = 0;
        temp_f0 = lbl_8036ABBC;
        *(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x58) = 2;
        *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x60) = temp_f0;
        temp_r5 = *(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x4C);
        fn_80105D4C(temp_r5 + 0x1BC, *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x38) + 0x18), temp_r5);
        fn_8000C188(arg0);
        return;
    }
    temp_r4 = *(s32 *)((u8 *)arg0 + 0x34);
    *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x60) =
        fn_800067BC(5, temp_r4, lbl_8036ABBC, lbl_8036AB94, (f32)temp_r4, lbl_8036ABA0);
}

void fn_8017C028(void *arg0) {
    s32 temp_r5;

    temp_r5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x4C);
    fn_80105D4C(temp_r5 + 0x1BC, M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), u8 *, 0x18), temp_r5);
}

void fn_8017C05C(void *arg0) {
    f32 fn_800067BC(s32, s32, f32, f32, f32, f32);
    void fn_8000C188(void *);
    s32 temp_r0;
    s32 temp_r4;
    void *temp_obj;

    temp_r0 = *(s32 *)((u8 *)arg0 + 0x34) + 1;
    *(s32 *)((u8 *)arg0 + 0x34) = temp_r0;
    if (temp_r0 >= 0x20) {
        *(s32 *)((u8 *)arg0 + 0x34) = 0;
        temp_obj = *(void **)((u8 *)arg0 + 0x30);
        *(s32 *)((u8 *)temp_obj + 0x58) = 0;
        fn_8000C188(arg0);
        return;
    }
    temp_r4 = *(s32 *)((u8 *)arg0 + 0x34);
    *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x60) =
        fn_800067BC(5, temp_r4, lbl_8036ABBC, lbl_8036AB94, (f32)temp_r4, lbl_8036ABA0);
}

void fn_8017C0EC(void *arg0) {
    M2C_UNK fn_80105CEC(s32, u8, s32);
    s32 temp_r5;

    temp_r5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x4C);
    fn_80105CEC(temp_r5 + 0x1BC, M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), u8 *, 0x18), temp_r5);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 0x3C) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x58) = 0;
}

void fn_8017C140(void *arg0) {
    extern f32 lbl_8036AB94;
    void *p;
    s32 v;
    f32 f;

    *(s32 *)((u8 *)arg0 + 0x34) = 0;
    f = lbl_8036AB94;
    p = *(void **)((u8 *)arg0 + 0x30);
    *(s32 *)((u8 *)p + 0x58) = 2;
    v = *(s32 *)((u8 *)arg0 + 0x38);
    p = *(void **)((u8 *)arg0 + 0x30);
    *(s32 *)((u8 *)p + 0x5C) = v;
    p = *(void **)((u8 *)arg0 + 0x30);
    *(f32 *)((u8 *)p + 0x60) = f;
}

void fn_8017C170(void *arg0) {
    f32 fn_800067BC(s32, s32, f32, f32, f32, f32);
    void fn_80105CEC(s32, u8, s32);
    void fn_8000C188(void *);
    extern f32 lbl_8036AB94;
    extern f32 lbl_8036ABA0;
    extern f32 lbl_8036ABBC;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r5;
    f32 temp_f0;

    temp_r0 = *(s32 *)((u8 *)arg0 + 0x34) + 1;
    *(s32 *)((u8 *)arg0 + 0x34) = temp_r0;
    if (temp_r0 >= 0x20) {
        *(s32 *)((u8 *)arg0 + 0x34) = 0;
        temp_f0 = lbl_8036AB94;
        *(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x58) = 1;
        *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x60) = temp_f0;
        temp_r5 = *(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x4C);
        fn_80105CEC(temp_r5 + 0x1BC, *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x38) + 0x18), temp_r5);
        fn_8000C188(arg0);
        return;
    }
    temp_r4 = *(s32 *)((u8 *)arg0 + 0x34);
    *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x60) =
        fn_800067BC(5, temp_r4, lbl_8036AB94, lbl_8036ABBC, (f32)temp_r4, lbl_8036ABA0);
}

#pragma global_optimizer off
s32 fn_8017C22C(void *arg0) {
u8 fn_80105BC0(void *, u8); void *fn_80105C5C(void *, u8);
void *self; s32 i; void *unit; void *parent; void *item; u8 check;
self = arg0;
unit = *(void **)((u8 *)*(void **)((u8 *)self + 0x30) + 0x4c);
for (i = 0; i < 0x62; i++) {
item = fn_80105C5C((u8 *)unit + 0x1bc, (u8)i);
if (item && *(u8 *)((u8 *)item + 0x19)) {
parent = *(void **)((u8 *)self + 0x30);
if (*(u8 *)((u8 *)item + 0x19) == 0)
check = 0;
else {
if (*(u8 *)((u8 *)item + 0x19) != 0)
check = fn_80105BC0((u8 *)*(void **)((u8 *)*(void **)((u8 *)parent + 0x4c) + 0x18c) + 0x1c, *(u8 *)((u8 *)item + 0x18));
else
check = 0;
if (check)
check = 0;
else
check = fn_80105BC0((u8 *)*(void **)((u8 *)parent + 0x4c) + 0x1bc, *(u8 *)((u8 *)item + 0x18));
}
if (check && *(u8 *)((u8 *)*(void **)((u8 *)self + 0x38) + 0x18) < *(u8 *)((u8 *)item + 0x18))
return 1;
}
}
return 0;
}
#pragma global_optimizer on
void fn_8017C304(void *arg0) {
    s32 temp_r5;

    temp_r5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x4C);
    fn_80105CEC(temp_r5 + 0x1BC, M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), u8 *, 0x18), temp_r5);
}

void fn_8017C338(void *arg0) {
    f32 fn_800067BC(s32, s32, f32, f32, f32, f32);
    void fn_8000C188(void *);
    s32 temp_r0;
    s32 temp_r4;
    void *temp_obj;

    temp_r0 = *(s32 *)((u8 *)arg0 + 0x34) + 1;
    *(s32 *)((u8 *)arg0 + 0x34) = temp_r0;
    if (temp_r0 >= 0x20) {
        *(s32 *)((u8 *)arg0 + 0x34) = 0;
        temp_obj = *(void **)((u8 *)arg0 + 0x30);
        *(s32 *)((u8 *)temp_obj + 0x58) = 0;
        fn_8000C188(arg0);
        return;
    }
    temp_r4 = *(s32 *)((u8 *)arg0 + 0x34);
    *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x60) =
        fn_800067BC(5, temp_r4, lbl_8036AB94, lbl_8036ABBC, (f32)temp_r4, lbl_8036ABA0);
}

s32 fn_8017C3C8(u8 *arg0) {
    s32 fn_80105A5C(void *);
    s32 num;

    num = fn_80105A5C(arg0 + 0x1BC);
    return num - fn_80105A5C(M2C_FIELD(arg0, u8 **, 0x18C) + 0x1C);
}

void *fn_8017C40C(void *arg0, s16 arg1) {
    void fn_800C428C(void *);
    extern void *lbl_80295404[];
    extern void *lbl_80292230[];
    extern void *lbl_8028FDB0[];

    if (arg0 != NULL) {
        *(void **)arg0 = lbl_80295404;
        if (arg0 != NULL) {
            *(void **)arg0 = lbl_80292230;
            if (arg0 != NULL) {
                *(void **)arg0 = lbl_8028FDB0;
            }
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void fn_8017C478(void *arg0) {
    s16 height, width;
    s32 bottom, right;
    s16 *p = (s16 *)arg0;
    height = p[0x10 / 2] - p[0xC / 2];
    width = p[0xE / 2] - p[0xA / 2];
    bottom = height - 5;
    right = width - 3;
    p[0x12 / 2] = 3;
    p[0x14 / 2] = 5;
    p[0x16 / 2] = right;
    p[0x18 / 2] = bottom;
}

void fn_8017C4BC(void *arg0) {
    f32 fn_80037818(s32, u8);
    u8 fn_800386B0(s32);
    u8 fn_8003D13C(s32);
    u8 fn_80105BC0(s32, s32);
    void fn_801475FC(void *, s32);
    extern u8 lbl_80278838[];
    extern u8 lbl_80330708[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern f32 lbl_8036ABD8;

    u8 skip;
    u32 buttons;
    u32 can;
    s32 diff;
    s16 field;
    s16 cost;
    s16 next;
    s32 unit;
    s32 limit;

    skip = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) {
        skip = 1;
    }
    if (skip != 0) {
        return;
    }

    {
        void *p = lbl_80367240;
        unit = *(s32 *)((u8 *)arg0 + 0x40);
        buttons = *(u32 *)((u8 *)p + 0x10);
        diff = (u8)fn_8003D13C(unit);
        field = *(s16 *)((u8 *)arg0 + 0x3E);
        diff = diff - field;
    }
    can = (u32)(-diff & ~diff) >> 31;
    if (can != 0) {
        next = field + 1;
        unit = *(s32 *)((u8 *)arg0 + 0x40);
        limit = *(s32 *)(lbl_80330708 + 0x1C);
        if (next == 0) {
            cost = 0;
        } else {
            cost = (s16)(lbl_8036ABD8 + fn_80037818(unit, (u8)next));
            if (fn_80105BC0(unit + 0x1BC, 0x4B) != 0) {
                cost = (s16)((cost * 10) / 7);
            }
            if (fn_80105BC0(unit + 0x1BC, 0xB) != 0) {
                cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
            }
            if (cost < 1) {
                cost = 1;
            }
        }
        can = cost <= limit;
    }
    if ((u8)can != 0 && (buttons & 0x08000008)) {
        field = *(s16 *)((u8 *)arg0 + 0x3E);
        *(s16 *)((u8 *)arg0 + 0x3E) = field + 1;
        next = *(s16 *)((u8 *)arg0 + 0x3E);
        limit = *(s32 *)(lbl_80330708 + 0x1C);
        unit = *(s32 *)((u8 *)arg0 + 0x40);
        if (next == 0) {
            cost = 0;
        } else {
            cost = (s16)(lbl_8036ABD8 + fn_80037818(unit, (u8)next));
            if (fn_80105BC0(unit + 0x1BC, 0x4B) != 0) {
                cost = (s16)((cost * 10) / 7);
            }
            if (fn_80105BC0(unit + 0x1BC, 0xB) != 0) {
                cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
            }
            if (cost < 1) {
                cost = 1;
            }
        }
        *(s16 *)((u8 *)arg0 + 0x3C) = (s16)(limit - cost);
        fn_801475FC(lbl_80278838 + 0x1D, 0x64);
        *(s16 *)((u8 *)arg0 + 0x5A) = 1;
        *((u8 *)arg0 + 0x51) = 1;
        return;
    }

    field = *(s16 *)((u8 *)arg0 + 0x3E);
    if (field > 0 && (buttons & 0x04000004)) {
        *(s16 *)((u8 *)arg0 + 0x3E) = field - 1;
        next = *(s16 *)((u8 *)arg0 + 0x3E);
        limit = *(s32 *)(lbl_80330708 + 0x1C);
        unit = *(s32 *)((u8 *)arg0 + 0x40);
        if (next == 0) {
            cost = 0;
        } else {
            cost = (s16)(lbl_8036ABD8 + fn_80037818(unit, (u8)next));
            if (fn_80105BC0(unit + 0x1BC, 0x4B) != 0) {
                cost = (s16)((cost * 10) / 7);
            }
            if (fn_80105BC0(unit + 0x1BC, 0xB) != 0) {
                cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
            }
            if (cost < 1) {
                cost = 1;
            }
        }
        *(s16 *)((u8 *)arg0 + 0x3C) = (s16)(limit - cost);
        fn_801475FC(lbl_80278838 + 0x1D, 0x64);
        *(s16 *)((u8 *)arg0 + 0x82) = 1;
        *((u8 *)arg0 + 0x79) = 1;
        return;
    }

    diff = (u8)fn_8003D13C(*(s32 *)((u8 *)arg0 + 0x40)) - field;
    can = (u32)(-diff & ~diff) >> 31;
    if (can != 0) {
        unit = *(s32 *)((u8 *)arg0 + 0x40);
        next = (s16)(*(s16 *)((u8 *)arg0 + 0x3E) + 1);
        limit = *(s32 *)(lbl_80330708 + 0x1C);
        if (next == 0) {
            cost = 0;
        } else {
            cost = (s16)(lbl_8036ABD8 + fn_80037818(unit, (u8)next));
            if (fn_80105BC0(unit + 0x1BC, 0x4B) != 0) {
                cost = (s16)((cost * 10) / 7);
            }
            if (fn_80105BC0(unit + 0x1BC, 0xB) != 0) {
                cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
            }
            if (cost < 1) {
                cost = 1;
            }
        }
        can = cost <= limit;
    }
    if ((u8)can != 0 && (buttons & 0x02000002)) {
        goto check_inc;
        do {
            *(s16 *)((u8 *)arg0 + 0x3E) = (s16)(*(s16 *)((u8 *)arg0 + 0x3E) + 1);
            next = *(s16 *)((u8 *)arg0 + 0x3E);
            limit = *(s32 *)(lbl_80330708 + 0x1C);
            unit = *(s32 *)((u8 *)arg0 + 0x40);
            if (next == 0) {
                cost = 0;
            } else {
                cost = (s16)(lbl_8036ABD8 + fn_80037818(unit, (u8)next));
                if (fn_80105BC0(unit + 0x1BC, 0x4B) != 0) {
                    cost = (s16)((cost * 10) / 7);
                }
                if (fn_80105BC0(unit + 0x1BC, 0xB) != 0) {
                    cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
                }
                if (cost < 1) {
                    cost = 1;
                }
            }
            *(s16 *)((u8 *)arg0 + 0x3C) = (s16)(limit - cost);
        check_inc:
            if ((s32)((u8)fn_800386B0(*(s32 *)((u8 *)arg0 + 0x40)) + *(s16 *)((u8 *)arg0 + 0x3E)) == 0x64) {
                break;
            }
            field = *(s16 *)((u8 *)arg0 + 0x3E);
            diff = (u8)fn_8003D13C(*(s32 *)((u8 *)arg0 + 0x40)) - field;
            can = (u32)(-diff & ~diff) >> 31;
            if (can != 0) {
                next = field + 1;
                unit = *(s32 *)((u8 *)arg0 + 0x40);
                limit = *(s32 *)(lbl_80330708 + 0x1C);
                if (next == 0) {
                    cost = 0;
                } else {
                    cost = (s16)(lbl_8036ABD8 + fn_80037818(unit, (u8)next));
                    if (fn_80105BC0(unit + 0x1BC, 0x4B) != 0) {
                        cost = (s16)((cost * 10) / 7);
                    }
                    if (fn_80105BC0(unit + 0x1BC, 0xB) != 0) {
                        cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
                    }
                    if (cost < 1) {
                        cost = 1;
                    }
                }
                can = cost <= limit;
            }
        } while ((u8)can != 0);
        fn_801475FC(lbl_80278838 + 0x1D, 0x64);
        *(s16 *)((u8 *)arg0 + 0x5A) = 1;
        *((u8 *)arg0 + 0x51) = 1;
        return;
    }

    if (*(s16 *)((u8 *)arg0 + 0x3E) > 0 && (buttons & 0x01000001)) {
        goto check_dec;
        do {
            *(s16 *)((u8 *)arg0 + 0x3E) = (s16)(*(s16 *)((u8 *)arg0 + 0x3E) - 1);
            next = *(s16 *)((u8 *)arg0 + 0x3E);
            limit = *(s32 *)(lbl_80330708 + 0x1C);
            unit = *(s32 *)((u8 *)arg0 + 0x40);
            if (next == 0) {
                cost = 0;
            } else {
                cost = (s16)(lbl_8036ABD8 + fn_80037818(unit, (u8)next));
                if (fn_80105BC0(unit + 0x1BC, 0x4B) != 0) {
                    cost = (s16)((cost * 10) / 7);
                }
                if (fn_80105BC0(unit + 0x1BC, 0xB) != 0) {
                    cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
                }
                if (cost < 1) {
                    cost = 1;
                }
            }
            *(s16 *)((u8 *)arg0 + 0x3C) = (s16)(limit - cost);
        check_dec:
            if ((s32)((u8)fn_800386B0(*(s32 *)((u8 *)arg0 + 0x40)) + *(s16 *)((u8 *)arg0 + 0x3E)) == 0x64) {
                break;
            }
        } while (*(s16 *)((u8 *)arg0 + 0x3E) > 0);
        fn_801475FC(lbl_80278838 + 0x1D, 0x64);
        *(s16 *)((u8 *)arg0 + 0x82) = 1;
        *((u8 *)arg0 + 0x79) = 1;
    }
}

#pragma dont_inline on
#pragma global_optimizer off
#pragma optimization_level 3
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma push
#pragma dont_inline off
#pragma bool off
extern "C" f32 fn_80037818(s32, u8);
extern "C" u8 fn_8003D13C(s32);
extern "C" u8 fn_80105BC0(s32, s32);

/* Inlined body: inside an inline, `check = active` right after `active = 0` stays a register copy (li r30,0; mr r3,r30). */
static inline void Body_8017CC50(void *arg0, void *arg1) {
    extern f32 lbl_8036ABD8;
    extern u8 lbl_80330708[];

    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9(void *);
    };

    s16 cost;
    s32 unit;
    void *panel;
    s32 active;
    s32 funds;
    s32 check;
    s32 can;
    s32 show;
    void *p;
    s16 qty;
    s16 next;
    s32 diff;

    active = 0;
    panel = arg0;
    check = active;
    if (*(u8 *)((u8 *)arg1 + 0x2D) == 0 && *(u8 *)((u8 *)arg1 + 0x2E) == 0) {
        check = 1;
    }
    if ((u8)check != 0) {
        if (*(u32 *)((u8 *)arg1 + 0x34) != 0) {
            p = *(void **)((u8 *)(*(void **)((u8 *)arg1 + 0x38)) + 8);
        } else {
            p = 0;
        }
        if (p == panel) {
            active = 1;
        }
    }
    can = active;
    if ((u8)active != 0) {
        diff = (u8)fn_8003D13C(*(s32 *)((u8 *)panel + 0x40));
        qty = *(s16 *)((u8 *)panel + 0x3E);
        diff = diff - qty;
        can = (u32)(-diff & ~diff) >> 31;
        if ((u8)can != 0) {
            next = qty + 1;
            unit = *(s32 *)((u8 *)panel + 0x40);
            funds = *(s32 *)(lbl_80330708 + 0x1C);
            if ((s16)next == 0) {
                cost = 0;
            } else {
                cost = (s16)(lbl_8036ABD8 + fn_80037818(unit, (u8)next));
                if (fn_80105BC0(unit + 0x1BC, 0x4B) != 0) {
                    cost = (s16)((cost * 10) / 7);
                }
                if (fn_80105BC0(unit + 0x1BC, 0xB) != 0) {
                    cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
                }
                if (cost < 1) {
                    cost = 1;
                }
            }
            can = cost <= funds;
        }
    }
    *(u8 *)((u8 *)panel + 0x50) = can;
    show = 0;
    if ((u8)active != 0) {
        s32 q = *(s16 *)((u8 *)panel + 0x3E);
        if ((s16)q > 0) {
            show = 1;
        }
    }
    *(u8 *)((u8 *)panel + 0x78) = show;
    ((Obj *)((u8 *)panel + 0x44))->v9(*(void **)((u8 *)panel + 0x34));
    ((Obj *)((u8 *)panel + 0x6C))->v9(*(void **)((u8 *)panel + 0x34));
}

extern "C" void fn_8017CC50(void *arg0, void *arg1) {
    Body_8017CC50(arg0, arg1);
}
#pragma bool reset
#pragma dont_inline reset
#pragma pop
#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma dont_inline reset

void fn_8017CE1C(void *self, void *arg1) {
    u32 OSGetTick(void);
    void fn_80006B18(s16, s16, s32, s32, s16);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, u16);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void fn_8001019C(s16, s16, s32, void *, ...);
    s32 fn_800102BC(s32, f32);
    s32 fn_80010B78(void *, s32, f32);
    u8 fn_8003863C(void *);
    u8 fn_800386B0(void *);
    void fn_80154C04(s32, s32, s16, s16, s32, s32);
    void fn_80154F1C(s16, s16, s32, s16, s32);
    void fn_8015512C(s16, s32, s32, s32);
    f64 cos(f64);
    extern u8 lbl_80278838[];
    extern f32 lbl_8036ABC0;
    extern f64 lbl_8036ABD0;
    extern f32 lbl_8036ABDC;
    extern f32 lbl_8036ABE0;
    extern f32 lbl_8036ABE4;
    extern f32 lbl_8036ABE8;
    extern f32 lbl_8036ABEC;
    extern f32 lbl_8036ABF0;
    extern f32 lbl_8036ABF4;
    extern f64 lbl_8036ABF8;
    u8 flag;
    void *unit;
    s16 t29;
    void *a1;
    void *str;
    void *p;
    s16 x;
    s16 halfW;
    s16 t26;
    s16 t30;
    s32 t31;
    u8 dig;
    u8 v;
    f32 ftmp;
    f32 f2;
    u32 tick;
    u32 bus;
    u32 tpm;
    u32 ms;

    a1 = arg1;
    (*(void (**)(void *))(*(u32 *)self + 0x10))(self);
    fn_80154C04(0, 0,
        (s16)(*(s16 *)((u8 *)self + 0xE) - *(s16 *)((u8 *)self + 0xA)),
        (s16)(*(s16 *)((u8 *)self + 0x10) - *(s16 *)((u8 *)self + 0xC)),
        0xFF, 0x10);
    fn_8000A258();
    fn_80009C0C(lbl_8036ABDC);
    fn_8000A174(0, (u16)(*(u32 *)((u8 *)self + 0x34) | 3));
    fn_8000A248();
    str = fn_8000E0E4((u8 *)lbl_80278838 + 0x36);
    fn_8001019C(0x2A, (s16)(((0x20 - fn_800102BC(-1, lbl_8036ABE0)) >> 1) + 0x10), 0x10, str);
    x = (s16)((s16)(*(s16 *)((u8 *)self + 0xE) - *(s16 *)((u8 *)self + 0xA)) - 0x34);
    t29 = (s16)(((0x20 - fn_800102BC(-1, lbl_8036ABE0)) >> 1) + 0x10);
    fn_80007898(6);
    fn_80006B18(x, t29, 0, 0, *(s16 *)((u8 *)self + 0x3C));
    fn_80007884();
    fn_8001019C(x, t29, 0x10, (u8 *)lbl_80278838 + 0x49);
    (*(void (**)(void *, void *))(*(u32 *)self + 0x14))(self, a1);
    fn_8000A258();
    fn_80009C0C(lbl_8036ABDC);
    fn_8000A174(0, (u16)(*(u32 *)((u8 *)self + 0x34) | 3));
    fn_8000A248();
    t30 = (s16)((s16)(*(s16 *)((u8 *)self + 0x16) - *(s16 *)((u8 *)self + 0x12)) >> 2);
    t26 = (s16)(*(s16 *)((u8 *)self + 0x18) - *(s16 *)((u8 *)self + 0x14));
    ftmp = (f32)(fn_800102BC(-1, lbl_8036ABE0) >> 1);
    t29 = (s16)(lbl_8036ABC0 * (f32)t26 - ftmp);
    t26 = (s16)(lbl_8036ABC0 * (f32)(s16)(*(s16 *)((u8 *)self + 0x18) - *(s16 *)((u8 *)self + 0x14)) - lbl_8036ABE4);
    fn_8001019C((s16)(t30 - 0x20), t29, 0x10, (u8 *)lbl_80278838 + 0x4B);
    fn_80154F1C((s16)(t30 + 0x20), (s16)(t26 + 2), 2, *(s16 *)((u8 *)self + 0x3E), 0x10);
    flag = 0;
    dig = 0;
    if (*(u8 *)((u8 *)a1 + 0x2D) == 0 && *(u8 *)((u8 *)a1 + 0x2E) == 0) {
        dig = 1;
    }
    if (dig != 0) {
        if (*(u32 *)((u8 *)a1 + 0x34) != 0) {
            p = *(void **)((u8 *)(*(void **)((u8 *)a1 + 0x38)) + 8);
        } else {
            p = 0;
        }
        if (p == self) {
            flag = 1;
        }
    }
    unit = *(void **)((u8 *)self + 0x40);
    halfW = (s16)((s16)(*(s16 *)((u8 *)self + 0x16) - *(s16 *)((u8 *)self + 0x12)) >> 1);
    fn_8000A258();
    fn_8000A174(0, (u16)(*(u32 *)((u8 *)self + 0x34) | 3));
    fn_8000A248();
    str = fn_8000E0E4((u8 *)lbl_80278838 + 0x4D);
    t26 = (s16)fn_80010B78(str, -1, lbl_8036ABE0);
    fn_8001003C(halfW, t29, 0x10, 1, 0, lbl_8036ABE0, lbl_8036ABE8, (const char *)str);
    halfW = (s16)(t26 + halfW + 4);
    if (fn_800386B0(unit) != 0xFF && (s32)(fn_800386B0(unit) + *(s16 *)((u8 *)self + 0x3E)) >= 0x64) {
        v = *(u8 *)((u8 *)unit + 0x19A);
        dig = 1;
        if ((s8)v < 0x14) {
            dig = (u8)((s8)v + 1);
        }
        fn_8001003C(halfW, t29, 6, 1, 0, lbl_8036ABE0, lbl_8036ABE8, (const char *)((u8 *)lbl_80278838 + 0x54), dig);
        tick = OSGetTick();
        bus = *(u32 *)0x800000F8 >> 2;
        tpm = bus / 1000;
        ms = tick / tpm;
        ftmp = (f32)(ms % 1000) / lbl_8036ABEC;
        if (flag != 0) {
            f2 = (f32)__fabs((f64)(lbl_8036ABF4 * (f32)cos((f64)(lbl_8036ABF0 * ftmp))));
        } else {
            f2 = lbl_8036ABE8;
        }
        fn_8015512C((s16)(halfW + 0x18), (s32)((f32)t29 - f2), 1, 0x10);
    } else {
        fn_8001003C(halfW, t29, 1, 1, 0, lbl_8036ABE0, lbl_8036ABE8, (const char *)((u8 *)lbl_80278838 + 0x54), (s8)*(u8 *)((u8 *)unit + 0x19A));
    }
    halfW = (s16)(halfW + 0x30);
    fn_8000A258();
    fn_8000A174(0, (u16)(*(u32 *)((u8 *)self + 0x34) | 3));
    fn_8000A248();
    str = fn_8000E0E4((u8 *)lbl_80278838 + 0x58);
    t31 = fn_80010B78(str, -1, lbl_8036ABE0);
    fn_8001003C(halfW, t29, 0x10, 1, 0, lbl_8036ABE0, lbl_8036ABE8, (const char *)str);
    t26 = *(s16 *)((u8 *)self + 0x3E);
    halfW = (s16)(t31 + halfW + 4);
    if (t26 != 0) {
        v = (u8)(fn_800386B0(unit) + t26);
        if (v >= 0x64) {
            if (fn_8003863C(unit) == 0x27) {
                v = 0xFF;
            } else {
                v = (u8)(v - 0x64);
            }
        }
        if (v != 0xFF) {
            fn_8001003C(halfW, t29, 6, 1, 0, lbl_8036ABE0, lbl_8036ABE8, (const char *)((u8 *)lbl_80278838 + 0x54), v);
        } else {
            fn_8001003C(halfW, t29, 6, 1, 0, lbl_8036ABE0, lbl_8036ABE8, (const char *)((u8 *)lbl_80278838 + 0x5F));
        }
    } else if (fn_800386B0(unit) != 0xFF) {
        fn_8001003C(halfW, t29, 1, 1, 0, lbl_8036ABE0, lbl_8036ABE8, (const char *)((u8 *)lbl_80278838 + 0x54), fn_800386B0(unit));
    } else {
        fn_8001003C(halfW, t29, 1, 1, 0, lbl_8036ABE0, lbl_8036ABE8, (const char *)((u8 *)lbl_80278838 + 0x5F));
    }
}

#pragma cplusplus on
extern "C" void fn_8017D4B8(s32 *arg0, void *arg1) {
    s32 *fn_8013F748(void *, s32 *, s16 *);
    s16 sp8;
    s16 spA;
    s32 spC;
    s16 r8;
    s16 r7;
    s16 r6;
    s16 r0;

    r8 = *(s16 *)((u8 *)arg1 + 0xC);
    r7 = *(s16 *)((u8 *)arg1 + 0x10);
    r6 = *(s16 *)((u8 *)arg1 + 0xA);
    r0 = *(s16 *)((u8 *)arg1 + 0xE);
    spA = (s16)((s16)(r7 - r8) >> 1);
    sp8 = (s16)((s16)(r0 - r6) >> 2);
    *arg0 = *fn_8013F748(arg1, &spC, &sp8);
}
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
s16 fn_8017D52C(S_8017D52C o, s16 arg1) {
    f32 fn_80037818(s32, u8);
    u8 fn_80105BC0(s32, s32);
    s32 temp_r31;
    s16 var_r30;

    temp_r31 = o.x40;
    if (arg1 == 0) {
        var_r30 = 0;
    } else {
        var_r30 = (s16) (0.5f + fn_80037818(temp_r31, (u8) arg1));
        if (fn_80105BC0(temp_r31 + 0x1BC, 0x4B) != 0) {
            var_r30 = (s16) ((var_r30 * 0xA) / 7);
        }
        if (fn_80105BC0(temp_r31 + 0x1BC, 0xB) != 0) {
            var_r30 = (s16) (var_r30 / 2);
        }
        if (var_r30 < 1) {
            var_r30 = 1;
        }
    }
    return var_r30;
}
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
s16 fn_8017D604(s32 unit, s16 qty) {
    f32 fn_80037818(s32, u8);
    u8 fn_80105BC0(s32, s32);
    extern f32 lbl_8036ABD8;
    s16 cost;
    s32 unitTmp;

    unitTmp = unit;
    if (qty == 0) {
        return 0;
    }
    cost = (s16)(lbl_8036ABD8 + fn_80037818(unitTmp, (u8)qty));
    if (fn_80105BC0(unitTmp + 0x1BC, 0x4B) != 0) {
        cost = (s16)((cost * 10) / 7);
    }
    if (fn_80105BC0(unitTmp + 0x1BC, 0xB) != 0) {
        cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
    }
    if (cost < 1) {
        cost = 1;
    }
    return cost;
}

u32 fn_8017D6D8(void *panel) {
    f32 fn_80037818(s32, u8);
    u8 fn_8003D13C(s32);
    u8 fn_80105BC0(s32, s32);
    extern f32 lbl_8036ABD8;
    extern u8 lbl_80330708[];
    s32 funds;
    s32 unit;
    s16 cost;
    s32 diff;
    u32 can;
    s16 qty;
    s16 next;

    // True if capacity remains and funds cover the gold cost of qty+1.
    diff = (u8)fn_8003D13C(*(s32 *)((u8 *)panel + 0x40));
    qty = *(s16 *)((u8 *)panel + 0x3E);
    diff = diff - qty;
    can = (u32)(-diff & ~diff) >> 31;
    if (can != 0) {
        next = qty + 1;
        unit = *(s32 *)((u8 *)panel + 0x40);
        funds = *(s32 *)(lbl_80330708 + 0x1C);
        if (next == 0) {
            cost = 0;
        } else {
            cost = (s16)(lbl_8036ABD8 + fn_80037818(unit, (u8)next));
            if (fn_80105BC0(unit + 0x1BC, 0x4B) != 0) {
                cost = (s16)((cost * 10) / 7);
            }
            if (fn_80105BC0(unit + 0x1BC, 0xB) != 0) {
                cost = (s16)((s32)(((u32)cost >> 31) + cost) >> 1);
            }
            if (cost < 1) {
                cost = 1;
            }
        }
        can = cost <= funds;
    }
    return can;
}

#pragma cplusplus on
extern "C" void *fn_8017D800(void *self, s16 doFree) {
    /* C++ destructor for gold-cost UI panel (lbl_80295448): destroy embeds, chain base vtors, optional free. */
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
    };
    struct Owner {
        void *vtbl;
        u8 pad4[0x40];
        void *sub44;
        u8 pad48[0x24];
        void *sub6c;
    };
    void fn_800C428C(void *);
    extern u8 lbl_80295448[];
    extern u8 lbl_80295478[];
    extern u8 lbl_80292230[];
    extern u8 lbl_8028FDB0[];
    Owner *owner;

    owner = (Owner *)self;
    if (self != NULL) {
        owner->vtbl = lbl_80295448;
        if (&owner->sub6c != NULL) {
            owner->sub6c = lbl_80295478;
            ((Obj *)&owner->sub6c)->v2();
        }
        if (&owner->sub44 != NULL) {
            owner->sub44 = lbl_80295478;
            ((Obj *)&owner->sub44)->v2();
        }
        if (self != NULL) {
            owner->vtbl = lbl_80292230;
            if (self != NULL) {
                owner->vtbl = lbl_8028FDB0;
            }
        }
        if (doFree > 0) {
            fn_800C428C(self);
        }
    }
    return self;
}

extern "C" void fn_8017D8CC(void *arg0) {
extern const f32 lbl_8036ABC0, lbl_8036ABC4, lbl_8036ABC8;
s16 h = M2C_FIELD(arg0,s16 *,0x10)-M2C_FIELD(arg0,s16 *,0xC);
s16 w = M2C_FIELD(arg0,s16 *,0xE)-M2C_FIELD(arg0,s16 *,0xA);
M2C_FIELD(arg0,s16 *,0x12)=3;
M2C_FIELD(arg0,s16 *,0x14)=5;
M2C_FIELD(arg0,s16 *,0x16)=w-3;
M2C_FIELD(arg0,s16 *,0x18)=h-5;
h=M2C_FIELD(arg0,s16 *,0x10)-M2C_FIELD(arg0,s16 *,0xC);
w=M2C_FIELD(arg0,s16 *,0xE)-M2C_FIELD(arg0,s16 *,0xA);
M2C_FIELD(arg0,s16 *,0x52)=w>>2;
M2C_FIELD(arg0,s16 *,0x54)=(s16)(lbl_8036ABC0*h-lbl_8036ABC4);
M2C_FIELD(arg0,s16 *,0x56)=0;
h=M2C_FIELD(arg0,s16 *,0x10)-M2C_FIELD(arg0,s16 *,0xC);
w=M2C_FIELD(arg0,s16 *,0xE)-M2C_FIELD(arg0,s16 *,0xA);
M2C_FIELD(arg0,s16 *,0x7A)=w>>2;
M2C_FIELD(arg0,s16 *,0x7C)=(s16)(lbl_8036ABC0*h+lbl_8036ABC8);
M2C_FIELD(arg0,s16 *,0x7E)=0;
}

#pragma cplusplus reset

#pragma cplusplus on
/* Draw a UI sprite quad with frame UVs, color, and optional UV rotation. */
extern "C" void fn_8017D9D8(void *arg0, s32 flags, s32 frame, f32 x, f32 y, f32 primParam) {
    void fn_80007538(void);
    void fn_80007588(void);
    void fn_800075D8(void);
    void fn_80007668(s32 *);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007870(f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(s32, s32, u16);
    void fn_8000A248(void);
    void fn_8000A258(void);
    extern f32 lbl_8036AC08;
    struct Obj {
        virtual void m08() = 0;
        virtual void m0C() = 0;
        virtual void m10() = 0;
        virtual s32 getTexId() = 0;
        virtual s16 getUvW() = 0;
        virtual s16 getUvH() = 0;
        virtual s16 getW() = 0;
        virtual s16 getH() = 0;
    };
    Obj *obj;
    s32 packedColor;
    f32 dstW;
    f32 dstH;
    f32 uvW;
    f32 uvH;
    s32 flip;

    obj = (Obj *)arg0;
    fn_8000A258();
    fn_80009F90(*(s32 *)((u8 *)arg0 + 4), obj->getTexId(), (u16)(flags | 1));
    fn_80009C0C(*(f32 *)((u8 *)arg0 + 0x24));
    fn_8000A248();
    dstW = (f32)obj->getW();
    dstH = (f32)obj->getH();
    uvW = (f32)obj->getUvW();
    uvH = (f32)obj->getUvH();
    fn_80007898(2);
    fn_80007870(primParam);
    fn_800077D8(x, y, dstW, dstH);
    fn_800077B0((f32)frame * uvW, lbl_8036AC08, uvW, uvH);
    fn_800075D8();
    packedColor = *(s32 *)((u8 *)arg0 + 0x20);
    fn_80007668(&packedColor);
    flip = *(s32 *)((u8 *)arg0 + 8);
    switch (flip) {
    case 3:
        fn_80007588();
        break;
    case 1:
        fn_80007538();
        fn_80007538();
        break;
    case 2:
        fn_80007538();
        break;
    case 0:
        break;
    }
    fn_80007884();
    dstW = -*(f32 *)((u8 *)arg0 + 0x24);
    fn_8000A258();
    fn_80009C0C(dstW);
    fn_8000A248();
}

extern "C" void fn_8017DC60(UiAnimatedSprite *arg0, s32 arg1) {

f32 x,y,z;
s32 frame;
s16 movement;
s32 offset;
arg0->frame++;
if(arg0->movement!=0) {arg0->frame+=2;arg0->movement++;}
if((arg0->frame>>2)>=12) arg0->frame=0;
if((arg0->movement>>2)>6) arg0->movement=0;
frame=arg0->frame>>2;
x=arg0->x;y=arg0->y;z=arg0->z;
x-=(f32)(arg0->getW()>>1);
y-=(f32)(arg0->getH()>>1);
movement=arg0->movement;
if(movement>0 && arg0->moving) {
offset=6-(movement>>2);
switch(arg0->direction) {
case 0:x-=offset;break;
case 1:x+=offset;break;
case 2:y-=offset;break;
case 3:y+=offset;break;
}
}
if(arg0->visible) arg0->draw(arg1,frame,x,y,z);
}

#pragma cplusplus reset

void fn_8017DEE8(void *arg0) {
    void *x = *(void **)((u8 *)arg0 + 4);
    if (x != NULL) {
        fn_8006D8E8(x);
    }
}

void fn_8017DF14(void *arg0) {
    s32 fn_8006D948(u8 *);
    extern u8 lbl_802788A0[];
    *(s32 *)((u8 *)arg0 + 4) = fn_8006D948(lbl_802788A0);
}

s32 fn_8017DF4C(void) {
    return 0;
}

void fn_8017DF54(u32 arg0, void *arg1, void *arg2) {
void *fn_8000C0C0(void *);
void *fn_8005397C(void *, void *);
void fn_800536B0(void *, f32, f32, f32);
extern u8 lbl_80295550[];
extern f32 lbl_8036AC18,lbl_8036AC1C,lbl_8036AC20,lbl_8036AC24,lbl_8036AC28;
struct Proc { u8 pad[0x38]; void *ptrs[2]; u32 ids[2]; }; struct Proc *proc; void *p; void *effect; s32 i; f32 x,y;
proc=(struct Proc *)fn_8000C0C0(lbl_80295550);
if(proc) {
for(i=0;i<2;i++) {
if(proc->ids[i]==arg0 && proc->ptrs[i]) {p=proc->ptrs[i]; goto found;}
}
p=0;
found:
if(p) {
M2C_FIELD(p,u8 *,0x45)=30; M2C_FIELD(p,u8 *,0x44)=0;
x=36.0f+M2C_FIELD(p,f32 *,0x30); y=32.0f+M2C_FIELD(p,f32 *,0x34);
effect=fn_8005397C(arg1,arg2); fn_800536B0(effect,x,y,lbl_8036AC20);
M2C_FIELD(M2C_FIELD(effect,void **,0x30),f32 *,0x18)=0.05f;
M2C_FIELD(M2C_FIELD(effect,void **,0x30),f32 *,0x20)=-90.0f;
}
}
}

s32 fn_8017E08C(void) {
    return fn_8000C0C0(&lbl_80295580) != 0;
}

#pragma opt_strength_reduction off
/* Start a process that lerps target's float at +4 by amount (duration from amount). */
void fn_8017E0C0(void *target, s32 amount, void *parent) {
    void fn_8017E1B8(void *, u32);
    void fn_8000A388(void *, void *, void *);
    void fn_8000C070(void *, s32);
    void *fn_8000CAF0(void *, void *);
    s32 duration;
    s32 duration2;
    void *proc;

    if (target != NULL) {
        fn_8000A388(lbl_80295580, fn_8017E1B8, target);
        proc = fn_8000CAF0(lbl_80295580, parent);
        M2C_FIELD(proc, void **, 0x30) = target;
        M2C_FIELD(proc, f32 *, 0x40) = M2C_FIELD(M2C_FIELD(proc, void **, 0x30), f32 *, 4);
        M2C_FIELD(proc, f32 *, 0x44) = (f32) amount + M2C_FIELD(M2C_FIELD(proc, void **, 0x30), f32 *, 4);
        M2C_FIELD(proc, s32 *, 0x34) = 0;
        M2C_FIELD(proc, s32 *, 0x38) = amount;
        duration = M2C_FIELD(proc, s32 *, 0x38);
        if (duration > 0) {
            M2C_FIELD(proc, s32 *, 0x38) = duration * 4;
        }
        if (M2C_FIELD(proc, s32 *, 0x38) == 0) {
            fn_8000C070(proc, 0x63);
        }
        duration2 = M2C_FIELD(proc, s32 *, 0x38);
        if (duration2 < 0) {
            M2C_FIELD(proc, s32 *, 0x38) = (s32) ((u32) duration2 * 0xFFFFFFFFU);
        }
    }
}
#pragma opt_strength_reduction reset
void fn_8017E1B8(void *arg0, u32 arg1) {
    void fn_8000C60C(void *);
    if (*(u32 *)((u8 *)arg0 + 0x30) == arg1) {
        fn_8000C60C(arg0);
    }
}

/* Advance FloatAnim: tick, lerp target's float at +4, play rise SE on odd frames, clear when duration elapses. */
void fn_8017E1E4(void *proc) {
    f32 fn_80059F64(f32, f32, f32, f32);
    void fn_801475FC(void *, s32);
    void fn_8000C188(void *);
    extern u8 lbl_802788B8[];
    void *self;
    s32 tick;

    self = proc;
    *(s32 *)((u8 *)self + 0x34) = *(s32 *)((u8 *)self + 0x34) + 1;
    *(f32 *)((u8 *)*(void **)((u8 *)self + 0x30) + 4) = fn_80059F64(
        *(f32 *)((u8 *)self + 0x40),
        *(f32 *)((u8 *)self + 0x44),
        (f32)*(s32 *)((u8 *)self + 0x38),
        (f32)*(s32 *)((u8 *)self + 0x34));
    if (*(f32 *)((u8 *)self + 0x44) > *(f32 *)((u8 *)self + 0x40)) {
        tick = *(s32 *)((u8 *)self + 0x34);
        if (tick & 1) {
            fn_801475FC(lbl_802788B8 + 0x10E, 0x64);
        }
    }
    if (*(s32 *)((u8 *)self + 0x34) >= *(s32 *)((u8 *)self + 0x38)) {
        fn_8000C188(self);
    }
}

void fn_8017E2AC(void *arg0) {
    f32 temp = *(f32*)((u8*)arg0 + 0x44);
    *(f32*)((u8*)*(void**)((u8*)arg0 + 0x30) + 0x4) = temp;
}

#pragma global_optimizer off
void fn_8017E2BC(void)
{
    void *fn_8000C0C0(void *);
    extern u8 lbl_80295550[];
    s32 vF;
    s32 v2;
    s32 v0;
    void *p;
    void *proc;

    proc = fn_8000C0C0(lbl_80295550);
    if (proc) {
        p = *(void **)((u8 *)proc + 0x38);
        v0 = 0;
        v2 = 2;
        vF = 0xF;
        if (p) {
            *((u8 *)p + 0x43) = v2;
            *((u8 *)p + 0x42) = vF;
            *((u8 *)p + 0x41) = v0;
        }
        p = *(void **)((u8 *)proc + 0x3C);
        if (p) {
            *((u8 *)p + 0x43) = v2;
            *((u8 *)p + 0x42) = vF;
            *((u8 *)p + 0x41) = v0;
        }
    }
}
#pragma global_optimizer on
s32 fn_8017E328(void) {
    extern u16 lbl_80295550[];
    s32 v = fn_8000C0C0(lbl_80295550);
    return v != 0;
}

void fn_8017E35C(void) {
    u32 fn_8000C0C0(void *);
    void fn_8000C070(u32, s32);
    extern u8 lbl_80295550[];
    u32 temp;

    temp = fn_8000C0C0(lbl_80295550);
    if (temp != 0) {
        fn_8000C070(temp, 0);
    }
}

void fn_8017E394(void *arg0, void *arg1, void *arg2, void *arg3) {
    void *fn_8000CAF0(void *, void *);
    void fn_8017E5B0(void *, void *, void *, void *);
    extern u8 lbl_80295550[];

    fn_8017E5B0(fn_8000CAF0(lbl_80295550, arg2), arg0, arg1, arg3);
}

void fn_8017E3F8(void *arg0) {
    f32 fn_80059F64(u8, f32, f32, f32, f32);
    void fn_8000C188(void *);
    extern f64 lbl_8036AC50;
    extern f32 lbl_8036AC2C;
    extern f32 lbl_8036AC30;
    extern f32 lbl_8036AC4C;
    s8 temp_r0;
    u8 temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    M2C_FIELD(arg0, u8 *, 0x31) = (u8)(M2C_FIELD(arg0, u8 *, 0x31) + 1);
    if ((u8)M2C_FIELD(arg0, u8 *, 0x31) == 0x10) {
        M2C_FIELD(arg0, u8 *, 0x31) = 0x10U;
        fn_8000C188(arg0);
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x31);
    temp_r0 = (s8)fn_80059F64(temp_r3, lbl_8036AC2C, lbl_8036AC30, lbl_8036AC4C, (f32)temp_r3);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x38);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, s8 *, 0x40) = temp_r0;
    }
    temp_r3_3 = M2C_FIELD(arg0, void **, 0x3C);
    if (temp_r3_3 != NULL) {
        M2C_FIELD(temp_r3_3, s8 *, 0x40) = temp_r0;
    }
}

void fn_8017E49C(void *arg0) {
    f32 fn_80059F64(u8, f32, f32, f32, f32);
    void fn_8000C188(void *);
    extern f32 lbl_8036AC2C;
    extern f32 lbl_8036AC30;
    extern f32 lbl_8036AC58;
    s8 temp_r0;
    u8 temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    M2C_FIELD(arg0, u8 *, 0x31) = (u8) (M2C_FIELD(arg0, u8 *, 0x31) + 1);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x31) == 8) {
        M2C_FIELD(arg0, u8 *, 0x31) = 8U;
        fn_8000C188(arg0);
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x31);
    temp_r0 = (s8) fn_80059F64(temp_r3, lbl_8036AC30, lbl_8036AC2C, lbl_8036AC58, (f32) temp_r3);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x38);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, s8 *, 0x40) = temp_r0;
    }
    temp_r3_3 = M2C_FIELD(arg0, void **, 0x3C);
    if (temp_r3_3 != NULL) {
        M2C_FIELD(temp_r3_3, s8 *, 0x40) = temp_r0;
    }
}

void fn_8017E540(u8 *arg0) {
    void fn_8000C60C(void *);
    void fn_8006D8E8(void *);
    s32 i;
    u8 *p;
    void *tmp;

    i = 0;
    p = arg0;
    do {
        tmp = *(void **)(p + 0x38);
        if (tmp != NULL) {
            fn_8000C60C(tmp);
        }
        i += 1;
        p += 4;
    } while (i < 2);

    fn_8006D8E8(*(void **)(arg0 + 0x34));
    *(void **)(arg0 + 0x34) = NULL;
}

#pragma use_lmw_stmw on
void fn_8017E5B0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *fn_8000CAF0(void *, void *);
    s32 fn_8006D948(void *);
    void fn_8009822C(void *, s32);
    extern u8 lbl_802788B8[];
    extern u8 lbl_80295538[];
    extern f32 lbl_8036AC30;
    extern f64 lbl_8036AC38;

    typedef struct {
        f32 x, y, z;
    } Vec3;
    s32 slot[2];
    Vec3 tmp;
    Vec3 tmp2;
    Vec3 tmp3;
    Vec3 sp28;
    Vec3 sp1C;
    Vec3 sp10;
    s32 a1;
    s32 a2;
    s32 count;
    s32 max_y;
    s32 a3;
    s32 min_y;
    s32 y;
    s32 i;
    void *walk;
    s32 *xs;

    a3 = arg3;
    a1 = arg1;
    a2 = arg2;
    *(s8 *)((u8 *)arg0 + 0x30) = (s8)a3;
    *(u8 *)((u8 *)arg0 + 0x31) = 0;
    *(s32 *)((u8 *)arg0 + 0x34) = fn_8006D948((u8 *)lbl_802788B8 + 0x122);
    y = 0;
    *(s32 *)((u8 *)arg0 + 0x38) = 0;
    min_y = 0x3e8;
    max_y = -0x3e8;
    count = 0;
    *(s32 *)((u8 *)arg0 + 0x40) = 0;
    *(s32 *)((u8 *)arg0 + 0x3c) = 0;
    *(s32 *)((u8 *)arg0 + 0x44) = 0;
    *(s32 *)((u8 *)arg0 + 0x40) = a1;
    *(s32 *)((u8 *)arg0 + 0x44) = a2;
    switch (a3) {
    case 0:
        i = 0;
        walk = arg0;
        do {
            if (*(u32 *)((u8 *)walk + 0x40) != 0) {
                fn_8009822C(&sp28, *(s32 *)((u8 *)walk + 0x40));
                tmp = sp28;
                if ((f32)min_y > tmp.y) {
                    min_y = (s32)tmp.y;
                }
                if ((f32)max_y < tmp.y) {
                    max_y = (s32)tmp.y;
                }
                count += 1;
            }
            i += 1;
            walk = (u8 *)walk + 4;
        } while (i < 2);
        if (max_y < 0xa0 || max_y > 0x118) {
            if (min_y < 0xa0) {
                y = 0xa0;
            } else {
                y = min_y - 0x8c;
            }
        } else {
            y = max_y + 0x3c;
        }
        break;
    case 2:
        y = 0xa0;
        break;
    case 3:
        y = 0x140;
        break;
    case 1:
        y = 0x28;
        break;
    }
    slot[0] = 0xa8;
    xs = slot;
    slot[1] = 0xa8;
    if (count == 2) {
        fn_8009822C(&sp1C, *(s32 *)((u8 *)arg0 + 0x40));
        tmp2 = sp1C;
        fn_8009822C(&sp10, *(s32 *)((u8 *)arg0 + 0x44));
        tmp3 = sp10;
        if (tmp2.x > tmp3.x) {
            slot[0] = 0x133;
            slot[1] = 0x20;
        } else {
            slot[0] = 0x20;
            slot[1] = 0x133;
        }
    }
    walk = arg0;
    i = 0;
    do {
        if (*(u32 *)((u8 *)walk + 0x40) != 0) {
            void *obj;
            f32 scale;
            s32 xv;
            s32 zero;
            obj = fn_8000CAF0(lbl_80295538, arg0);
            scale = lbl_8036AC30;
            xv = *xs;
            zero = 0;
            *(f32 *)((u8 *)obj + 0x34) = scale;
            *(f32 *)((u8 *)obj + 0x30) = scale;
            *(s32 *)((u8 *)obj + 0x38) = zero;
            *(s32 *)((u8 *)obj + 0x3c) = zero;
            *(u8 *)((u8 *)obj + 0x40) = zero;
            *(u8 *)((u8 *)obj + 0x41) = zero;
            *(u8 *)((u8 *)obj + 0x42) = zero;
            *(u8 *)((u8 *)obj + 0x43) = zero;
            *(u8 *)((u8 *)obj + 0x44) = zero;
            *(u8 *)((u8 *)obj + 0x45) = zero;
            *(void **)((u8 *)walk + 0x38) = obj;
            *(s32 *)((u8 *)*(void **)((u8 *)walk + 0x38) + 0x3c) = *(s32 *)((u8 *)arg0 + 0x34);
            *(s32 *)((u8 *)*(void **)((u8 *)walk + 0x38) + 0x38) = *(s32 *)((u8 *)walk + 0x40);
            obj = *(void **)((u8 *)walk + 0x38);
            *(f32 *)((u8 *)obj + 0x30) = (f32)xv;
            *(f32 *)((u8 *)obj + 0x34) = (f32)y;
        }
        i += 1;
        xs += 1;
        walk = (u8 *)walk + 4;
    } while (i < 2);
}
void fn_8017E8A0(void *arg0) {
    void fn_8017E8C0(void *);
    fn_8017E8C0(arg0);
}

void fn_8017E8C0(void *arg0) {
    M2C_UNK fn_800075D8();
    M2C_UNK fn_8000770C(f32, f32, f32, f32, f32, f32);
    M2C_UNK fn_80009B28();
    M2C_UNK fn_80009F90(u32, s32, M2C_UNK);
    M2C_UNK fn_8001019C(s16, M2C_UNK, M2C_UNK, u32);
    s32 fn_80010B78(u32, M2C_UNK, f32);
    M2C_UNK fn_8005926C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    f32 fn_80059EB8(u8, u8, f32, f32);
    f32 fn_80059F64(u8, f32, f32, f32);
    u32 fn_80098170(void *);
    s32 fn_800981D0(void **);
    M2C_UNK fn_8017EE3C(u32, u8, M2C_UNK, s32, s32, M2C_UNK, f32, f32);
    M2C_UNK cos(f32);
    M2C_UNK sin();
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
    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r29;
    s32 temp_r31;
    u32 temp_r23;
    u32 temp_r26_2;
    u32 temp_r28;
    u32 temp_r30;
    u32 temp_r31_2;
    u32 temp_r3_2;
    u8 temp_r26_3;
    u8 temp_r28_2;
    u8 temp_r30_2;
    u8 temp_r3;
    u8 temp_r4_2;
    void *temp_r4;

    if (((void *) M2C_FIELD(arg0, void **, 0x38) != NULL) && ((u32) M2C_FIELD(arg0, u32 *, 0x3C) != 0U) && ((u8) M2C_FIELD(arg0, u8 *, 0x40) != 0)) {
        temp_r29 = fn_800981D0(M2C_FIELD(arg0, void **, 0x38));
        temp_r28 = fn_80098170(M2C_FIELD(arg0, void **, 0x38));
        temp_r4 = M2C_FIELD(arg0, void **, 0x38);
        temp_r27 = (s32) M2C_FIELD(temp_r4, f32 *, 4);
        temp_r26 = (s32) M2C_FIELD(temp_r4, f32 *, 8);
        temp_r25 = (s32) (M2C_FIELD(arg0, f32 *, 0x30) + lbl_8036AC30);
        temp_r24 = (s32) (M2C_FIELD(arg0, f32 *, 0x34) + lbl_8036AC30);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x42) != 0) {
            M2C_FIELD(arg0, u8 *, 0x41) = (u8) (M2C_FIELD(arg0, u8 *, 0x41) + 1);
            temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x42);
            temp_f31 = fn_80059F64(temp_r4_2, (lbl_8036AC34 * (f32) temp_r4_2) / lbl_8036AC40, (f32) temp_r4_2, (f32) M2C_FIELD(arg0, u8 *, 0x41));
            sin();
            cos(temp_f31);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x41) >= (u8) M2C_FIELD(arg0, u8 *, 0x42)) {
                M2C_FIELD(arg0, u8 *, 0x42) = 0U;
            }
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x45) != 0) {
            M2C_FIELD(arg0, u8 *, 0x44) = (u8) (M2C_FIELD(arg0, u8 *, 0x44) + 1);
            temp_f1 = fn_80059EB8(M2C_FIELD(arg0, u8 *, 0x45), M2C_FIELD(arg0, u8 *, 0x44), lbl_8036AC30, lbl_8036AC2C);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x44) >= (u8) M2C_FIELD(arg0, u8 *, 0x45)) {
                M2C_FIELD(arg0, u8 *, 0x45) = 0U;
            } else {
                temp_r3 = M2C_FIELD(arg0, u8 *, 0x40);
                temp_f3 = (f32) temp_r3;
                temp_r30 = M2C_FIELD(arg0, u32 *, 0x3C);
                temp_f31_2 = lbl_8036AC5C - lbl_8036AC48;
                temp_r31 = (s32) ((temp_f3 * temp_f1) / lbl_8036AC2C);
                fn_8000A258(temp_r3, lbl_8036AC2C, temp_f3);
                fn_80009D74((f32) temp_r25, (f32) temp_r24, temp_f31_2, lbl_8036AC48);
                fn_80009F90(temp_r30, temp_r29, 0x21);
                fn_80009B8C((u8) temp_r31);
                fn_8000A248();
                fn_80007898(1);
                fn_8000770C(lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC60, lbl_8036AC64);
                fn_800075D8();
                fn_80007884();
                fn_80009B28();
            }
        }
        temp_r30_2 = M2C_FIELD(arg0, u8 *, 0x40);
        temp_r31_2 = M2C_FIELD(arg0, u32 *, 0x3C);
        if (temp_r28 != 0U) {
            fn_8000A258();
            fn_80009D74((f32) (temp_r25 + 0x2E), (f32) (temp_r24 - 0xC), lbl_8036AC68, lbl_8036AC48);
            fn_8000A174(0, 0x13);
            fn_80009B8C(temp_r30_2);
            fn_8000A248();
            temp_r3_2 = 0xB0 - fn_80010B78(temp_r28, -1, lbl_8036AC48);
            fn_8001019C((s16) ((s32) ((temp_r3_2 >> 0x1FU) + temp_r3_2) >> 1), 0, 1, temp_r28);
            fn_8000A258();
            fn_80009D74((f32) (temp_r25 + 0x2E), (f32) (temp_r24 - 0xC), lbl_8036AC6C, lbl_8036AC48);
            fn_80009F90(temp_r31_2, 4, 0x11);
            fn_80009B8C(temp_r30_2);
            fn_8000A248();
            fn_80007898(2);
            fn_8000770C(lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC70, lbl_8036AC74);
            fn_800075D8();
            fn_80007884();
            fn_80009B28();
        }
        fn_8017EE3C(M2C_FIELD(arg0, u32 *, 0x3C), M2C_FIELD(arg0, u8 *, 0x40), 0xFF, temp_r27, temp_r26, 0, (f32) (temp_r25 + 0x32), (f32) (temp_r24 + 0x1E));
        fn_8017EE3C(M2C_FIELD(arg0, u32 *, 0x3C), M2C_FIELD(arg0, u8 *, 0x40), 0x60, temp_r26, temp_r26, 0, (f32) (temp_r25 + 0x32), (f32) (temp_r24 + 0x1E));
        temp_r28_2 = M2C_FIELD(arg0, u8 *, 0x40);
        temp_r26_2 = M2C_FIELD(arg0, u32 *, 0x3C);
        fn_8000A258();
        fn_80009D74((f32) (temp_r25 + 0x1F), (f32) (temp_r24 + 0x17), lbl_8036AC78, lbl_8036AC48);
        fn_80009F90(temp_r26_2, 7, 0x11);
        fn_80009B8C(temp_r28_2);
        fn_8000A248();
        fn_8005926C(0, 0, 0, 0, 0x14, 0x1C, 0xF, temp_r27);
        fn_80009B28();
        temp_r26_3 = M2C_FIELD(arg0, u8 *, 0x40);
        temp_r23 = M2C_FIELD(arg0, u32 *, 0x3C);
        fn_8000A258();
        fn_80009D74((f32) temp_r25, (f32) temp_r24, lbl_8036AC5C, lbl_8036AC48);
        fn_80009F90(temp_r23, temp_r29, 0x11);
        fn_80009B8C(temp_r26_3);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC60, lbl_8036AC64);
        fn_800075D8();
        fn_80007884();
        fn_80009B28();
    }
}

#pragma push
#pragma global_optimizer off
void fn_8017EE3C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1)
{
    void fn_800076AC(u8, u8, u8, u8);
    void fn_80009B8C(u8);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, u16);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_80007884(void);
    void fn_80009B28(void);
    extern f32 lbl_8036AC44;
    extern f32 lbl_8036AC48;
    extern f32 lbl_8036AC30;
    extern f32 lbl_8036AC4C;
    s32 var_r30_2;
    s32 var_r30;
    s32 var_r29;
    f32 var_f31;

    if (arg3 != 0) {
        var_f31 = lbl_8036AC44;
        var_r30 = 0x10;
        if ((u8) arg5 != 0) {
            var_r30 = 0x20;
            var_f31 -= lbl_8036AC48;
        }
        if (arg4 > 0x28) {
            fn_8000A258();
            fn_80009D74(farg0, farg1, var_f31, lbl_8036AC48);
            fn_80009F90(arg0, 6, (u16) (var_r30 | 1));
            fn_80009B8C((u8) arg1);
            fn_8000A248();
            var_r29 = -6;
            for (; arg3 > 0; arg3 -= 0x28, var_r29 += 0xE) {
                var_r30_2 = 0x28;
                if (arg3 <= 0x28) {
                    var_r30_2 = arg3;
                }
                fn_80007898(1);
                fn_8000770C(lbl_8036AC30, (f32) var_r29, lbl_8036AC30, lbl_8036AC30, (f32) (var_r30_2 * 5 + 1), lbl_8036AC4C);
                fn_800076AC((u8) arg2, (u8) arg2, (u8) arg2, 0xFF);
                fn_800075D8();
                fn_80007884();
            }
        } else {
            fn_8000A258();
            fn_80009D74(farg0, farg1, var_f31, lbl_8036AC48);
            fn_80009F90(arg0, 5, (u16) (var_r30 | 1));
            fn_80009B8C((u8) arg1);
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C(lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, (f32) (arg3 * 5 + 1), lbl_8036AC4C);
            fn_800076AC((u8) arg2, (u8) arg2, (u8) arg2, 0xFF);
            fn_800075D8();
            fn_80007884();
        }
        fn_80009B28();
    }
}
#pragma global_optimizer reset
#pragma pop

void fn_8017F040(s32 arg0, s32 arg1, s32 arg2) {
    void *fn_8000CAF0(u8 *, s32);
    extern u8 lbl_80295508[];
    void *temp_r3;

    if ((arg0 != 0) && (arg1 != 0)) {
        temp_r3 = fn_8000CAF0(lbl_80295508, arg2);
        *(s32 *)((u8 *)temp_r3 + 0x30) = arg0;
        *(s32 *)((u8 *)temp_r3 + 0x3C) = arg1;
    }
}

void fn_8017F098(void *arg0) {
    f32 fn_80059F64(s32, f32, f32, f32, f32);
    void fn_8000C188(void *);
    s32 old;

    old = *(s32 *)((u8 *)arg0 + 0x38);
    *(s32 *)((u8 *)arg0 + 0x38) = old + 1;
    *(s32 *)((u8 *)arg0 + 0x44) = (s32)fn_80059F64(old, 255.0f, 0.0f, 8.0f, (f32)*(s32 *)((u8 *)arg0 + 0x38));
    if (*(s32 *)((u8 *)arg0 + 0x38) == 8) {
        fn_8000C188(arg0);
    }
}

void fn_8017F120(void *arg0) {
    f32 fn_80059EB8(s32,s32,f32,f32);
    f32 fn_80059F64(f32,f32,f32,f32);
    void fn_8000C188(void *);
    extern f32 lbl_8036AC58,lbl_8036AC2C,lbl_8036AC30,lbl_8036AC4C;
    s32 temp;
    *(s32 *)((u8 *)arg0+0x38)+=1;
    temp=*(s32 *)((u8 *)arg0+0x38);
    if(temp<8) {
        *(f32 *)((u8 *)arg0+0x40)=-fn_80059EB8(8,temp,lbl_8036AC30,lbl_8036AC4C);
        *(s32 *)((u8 *)arg0+0x44)=(s32)fn_80059F64(lbl_8036AC30,lbl_8036AC2C,lbl_8036AC58,(f32)*(s32 *)((u8 *)arg0+0x38));
    }
    if(*(s32 *)((u8 *)arg0+0x38)>30) {
        *(s32 *)((u8 *)arg0+0x38)=0;
        fn_8000C188(arg0);
    }
}

void fn_8017F1D4(void *arg0) {
    M2C_UNK fn_8006D8E8(s32);
    fn_8006D8E8(M2C_FIELD(arg0, s32 *, 0x34));
}

void fn_8017F1F8(void *arg0) {
 s32 fn_8006D948(void *);
 void *fn_80059208(void *,void *);
 void fn_8017F258(void);
 extern u8 lbl_802788B8[];
 *(s32*)((u8*)arg0+0x38)=0;
 *(f32*)((u8*)arg0+0x40)=0.0f;
 *(s32*)((u8*)arg0+0x44)=0;
 *(s32*)((u8*)arg0+0x34)=fn_8006D948(lbl_802788B8+0x122);
 fn_80059208(fn_8017F258,arg0);
}

void fn_8017F258(void *arg0)
{
  void fn_8009822C(void *, s32);
  void fn_8000A258(void);
  void fn_80009D74(f32, f32, f32, f32);
  void fn_80009F90(s32, s32, u16);
  void fn_80009B8C(u8);
  int new_var;
  void fn_8000A248(void);
  void fn_80007898(s32);
  void fn_8000770C(f32, f32, f32, f32, f32, f32);
  void fn_800075D8(void);
  void fn_80007668(s32 *);
  void fn_80007884(void);
  void fn_80009B28(void);
  extern u32 lbl_8036AC10;
  extern u32 lbl_8036AC14;
  extern f32 lbl_8036AC1C;
  extern f32 lbl_8036AC30;
  extern f64 lbl_8036AC38;
  extern f32 lbl_8036AC48;
  extern f32 lbl_8036AC4C;
  extern f32 lbl_8036AC7C;
  extern f32 lbl_8036AC80;
  s32 pos[3];
  s32 tempPos[3];
  u8 *proc;
  s32 number;
  s32 value;
  s32 digitCount;
  s32 digit;
  s32 quotient;
  s32 xOffset;
  s32 packedColor;
  s32 alternateColor;
  proc = (u8 *) arg0;
  fn_8009822C(&tempPos, *((s32 *) (proc + 0x30)));
  number = *((s32 *) (proc + 0x3C));
  pos[0] = tempPos[0];
  pos[1] = tempPos[1];
  pos[2] = tempPos[2];
  packedColor = lbl_8036AC10;
  if (number <= 0)
  {
    number *= -1;
  }
  else
  {
    alternateColor = lbl_8036AC14;
    ((u8 *) (&packedColor))[0] = ((u8 *) (&alternateColor))[0];
    ((u8 *) (&packedColor))[1] = ((u8 *) (&alternateColor))[1];
    ((u8 *) (&packedColor))[2] = ((u8 *) (&alternateColor))[2];
    ((u8 *) (&packedColor))[3] = ((u8 *) (&alternateColor))[3];
  }
  new_var = number == 0;
  fn_8000A258();
  fn_80009D74(*((f32 *) (&pos[0])), (*((f32 *) (&pos[1]))) + (*((f32 *) (proc + 0x40))), lbl_8036AC7C, lbl_8036AC48);
  fn_80009F90(*((s32 *) (proc + 0x34)), 8, 0x11);
  fn_80009B8C((u8) (*((u32 *) (proc + 0x44))));
  fn_8000A248();
  if (new_var)
  {
    s32 colorCopy;
    fn_80007898(1);
    fn_8000770C(lbl_8036AC80, lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC4C, lbl_8036AC1C);
    fn_800075D8();
    colorCopy = packedColor;
    fn_80007668(&colorCopy);
    fn_80007884();
  }
  else
  {
    s32 colorCopy;
    digitCount = 0;
    value = number;
    while (value != 0)
    {
      value /= 10;
      digitCount++;
    }

    digitCount = ((digitCount - 2) * 12) / 2;
    xOffset = digitCount;
    while (number != 0)
    {
      fn_80007898(1);
      quotient = number / 10;
      digit = number - (quotient * 10);
      fn_8000770C((f32) xOffset, lbl_8036AC30, (f32) (digit << 4), lbl_8036AC30, lbl_8036AC4C, lbl_8036AC1C);
      fn_800075D8();
      colorCopy = packedColor;
      fn_80007668(&colorCopy);
      fn_80007884();
      xOffset -= 12;
      number /= 10;
    }

  }
  fn_80009B28();
}

void fn_8017F474(s32 arg0, void *parent) {
    void *fn_8000CAF0(void *, void *);
    extern u8 lbl_802954DC[];
    if (arg0 != 0) {
        *(s32 *)((u8 *)fn_8000CAF0(lbl_802954DC, parent) + 0x30) = arg0;
    }
}

void fn_8017F4B0(void *arg0) {
    f32 fn_80059F64(s32, f32, f32, f32, f32);
    void fn_8000C188(void *);
    s32 old;

    old = *(s32 *)((u8 *)arg0 + 0x3C);
    *(s32 *)((u8 *)arg0 + 0x3C) = old + 1;
    *(s32 *)((u8 *)arg0 + 0x40) = (s32)fn_80059F64(old, 255.0f, 0.0f, 5.0f, (f32)*(s32 *)((u8 *)arg0 + 0x3C));
    if (*(s32 *)((u8 *)arg0 + 0x3C) >= 5) {
        *(s32 *)((u8 *)arg0 + 0x3C) = 0;
        fn_8000C188(arg0);
    }
}

void fn_8017F540(void *arg0) {
    f32 fn_8005A028(s32, s32, f32, f32, f32, f32);
    void fn_8000C188(void *);
    s32 old;

    old = *(s32 *)((u8 *)arg0 + 0x3C);
    *(s32 *)((u8 *)arg0 + 0x3C) = old + 1;
    *(f32 *)((u8 *)arg0 + 0x38) = fn_8005A028(2, old, -32.0f, 0.0f, 10.0f, (f32)*(s32 *)((u8 *)arg0 + 0x3C));
    if (*(s32 *)((u8 *)arg0 + 0x3C) >= 10) {
        *(s32 *)((u8 *)arg0 + 0x3C) = 0;
        fn_8000C188(arg0);
    }
}

void fn_8017F5C8(void *arg0) {
    M2C_UNK fn_8006D8E8(s32);
    fn_8006D8E8(M2C_FIELD(arg0, s32 *, 0x34));
}

void fn_8017F5EC(void *arg0) {
    s32 fn_8006D948(void *);
    void *fn_80059208(void *, void *);
    void fn_8017F650(void);
    extern u8 lbl_802788B8[];
    extern const f32 lbl_8036AC88;
    *(s32 *)((u8 *)arg0 + 0x3C) = 0;
    *(s32 *)((u8 *)arg0 + 0x40) = 0xFF;
    *(s32 *)((u8 *)arg0 + 0x34) = fn_8006D948((u8 *)lbl_802788B8 + 0x122);
    *(f32 *)((u8 *)arg0 + 0x38) = lbl_8036AC88;
    fn_80059208(fn_8017F650, arg0);
}

void fn_8017F650(void *arg0) {
    void fn_800075D8(void);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B28(void);
    void fn_80009B8C(u8);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8009822C(void *, s32);
    extern f32 lbl_8036AC30;
    extern f32 lbl_8036AC48;
    extern f32 lbl_8036AC74;
    extern f32 lbl_8036AC7C;
    extern f32 lbl_8036AC8C;
    extern f32 lbl_8036AC90;
    struct { f32 x, y, z; } sp14, sp8;

    fn_8009822C(&sp8, *(s32 *)((u8 *)arg0 + 0x30));
    sp14 = sp8;
    fn_8000A258();
    fn_80009D74(sp14.x + *(f32 *)((u8 *)arg0 + 0x38), sp14.y, lbl_8036AC7C, lbl_8036AC48);
    fn_80009F90(*(s32 *)((u8 *)arg0 + 0x34), 0xA, 0x11);
    fn_80009B8C((u8)*(u32 *)((u8 *)arg0 + 0x40));
    fn_8000A248();
    fn_80007898(1);
    fn_8000770C(lbl_8036AC8C, lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC90, lbl_8036AC74);
    fn_800075D8();
    fn_80007884();
    fn_80009B28();
}

void fn_8017F70C(s32 arg0, s32 arg1) {
    extern u8 lbl_802954B0[];
    void *fn_8000CAF0(u8 *, s32);
    s32 *obj;
    obj = (s32 *)fn_8000CAF0(lbl_802954B0, arg1);
    obj[0x30 / 4] = arg0;
}

void fn_8017F744(void *arg0) {
    f32 fn_80059F64(s32, f32, f32, f32, f32);
    void fn_8000C188(void *);
    s32 old;

    old = *(s32 *)((u8 *)arg0 + 0x3C);
    *(s32 *)((u8 *)arg0 + 0x3C) = old + 1;
    *(s32 *)((u8 *)arg0 + 0x40) = (s32)fn_80059F64(old, 255.0f, 0.0f, 5.0f, (f32)*(s32 *)((u8 *)arg0 + 0x3C));
    if (*(s32 *)((u8 *)arg0 + 0x3C) >= 5) {
        *(s32 *)((u8 *)arg0 + 0x3C) = 0;
        fn_8000C188(arg0);
    }
}

void fn_8017F7D4(void *arg0) {
    f32 fn_8005A028(s32, s32, f32, f32, f32, f32);
    void fn_8000C188(void *);
    s32 old;
    f32 temp;

    old = *(s32 *)((u8 *)arg0 + 0x3C);
    *(s32 *)((u8 *)arg0 + 0x3C) = old + 1;
    temp = fn_8005A028(2, old, 0.0f, 8.0f, 10.0f, (f32)*(s32 *)((u8 *)arg0 + 0x3C)) - 4.0f;
    *(f32 *)((u8 *)arg0 + 0x38) = (temp * temp) - 16.0f;
    if (*(s32 *)((u8 *)arg0 + 0x3C) >= 10) {
        *(s32 *)((u8 *)arg0 + 0x3C) = 0;
        fn_8000C188(arg0);
    }
}

void fn_8017F86C(void *arg0) {
    M2C_UNK fn_8006D8E8(s32);
    fn_8006D8E8(M2C_FIELD(arg0, s32 *, 0x34));
}

void fn_8017F890(void *arg0)
{
    s32 fn_8006D948(void *);
    void *fn_80059208(void *, void *);
    void fn_8017F8EC(void);
    extern u8 lbl_802788B8[];

    *(s32 *)((char *)arg0 + 0x3C) = 0;
    *(s32 *)((char *)arg0 + 0x40) = 0xFF;
    *(s32 *)((char *)arg0 + 0x34) = fn_8006D948(lbl_802788B8 + 0x122);
    fn_80059208(fn_8017F8EC, arg0);
}

void fn_8017F8EC(void *arg0) {
    void fn_800075D8(void);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B28(void);
    void fn_80009B8C(u8);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8009822C(void *, s32);
    extern f32 lbl_8036AC30;
    extern f32 lbl_8036AC48;
    extern f32 lbl_8036AC74;
    extern f32 lbl_8036AC7C;
    extern f32 lbl_8036AC98;
    extern f32 lbl_8036AC9C;
    struct { f32 x, y, z; } sp14, sp8;

    fn_8009822C(&sp8, *(s32 *)((u8 *)arg0 + 0x30));
    sp14 = sp8;
    fn_8000A258();
    fn_80009D74(sp14.x, sp14.y + *(f32 *)((u8 *)arg0 + 0x38), lbl_8036AC7C, lbl_8036AC48);
    fn_80009F90(*(s32 *)((u8 *)arg0 + 0x34), 9, 0x11);
    fn_80009B8C((u8)*(u32 *)((u8 *)arg0 + 0x40));
    fn_8000A248();
    fn_80007898(1);
    fn_8000770C(lbl_8036AC98, lbl_8036AC30, lbl_8036AC30, lbl_8036AC30, lbl_8036AC9C, lbl_8036AC74);
    fn_800075D8();
    fn_80007884();
    fn_80009B28();
}

void fn_8017F9A8(void) {
    void fn_8005C8B4(u8 *);
    extern u16 lbl_802788B8[];
    fn_8005C8B4((u8 *)lbl_802788B8 + 0x122);
}

u32 fn_8017F9D4(void) {
    u8 fn_80036B20(void *, s32);
    void *fn_80036FD0(void *, s32);
    u8 fn_8003701C(void *);
    extern u8 lbl_802CA264[];
    u32 result;
    u8 found;
    void *partner;
    s32 count2;
    s32 i2;
    void *next2;
    void *next;
    s32 count;
    s32 i;
    void *unit;

    found = 0;
    unit = *(void **)lbl_802CA264;
    goto loop1_test;
loop1:
    next = *(void **)((u8 *)unit + 0x184);
    count = fn_8003701C(unit);
    i = 0;
    goto for1_test;
for1:
    partner = fn_80036FD0(unit, i);
    if (partner != NULL) {
        switch (*(u8 *)(*(u8 **)((u8 *)partner + 0x190) + 8)) {
        case 0:
        case 5:
            if (fn_80036B20(unit, i)) {
                found = 1;
                goto after_for1;
            }
            break;
        }
    }
    i += 1;
for1_test:
    if (i < count) {
        goto for1;
    }
    found = 0;
after_for1:
    if (found) {
        found = 1;
        goto after_list1;
    }
    unit = next;
loop1_test:
    if (unit != NULL) {
        goto loop1;
    }
    found = 0;
after_list1:
    result = (u32)(-(s32)found | found) >> 31;
    if (result == 0) {
        found = 0;
        unit = *(void **)(lbl_802CA264 + 0x3C);
        goto loop2_test;
    loop2:
        next2 = *(void **)((u8 *)unit + 0x184);
        count2 = fn_8003701C(unit);
        i2 = 0;
        goto for2_test;
    for2:
        partner = fn_80036FD0(unit, i2);
        if (partner != NULL) {
            switch (*(u8 *)(*(u8 **)((u8 *)partner + 0x190) + 8)) {
            case 0:
            case 5:
                if (fn_80036B20(unit, i2)) {
                    found = 1;
                    goto after_for2;
                }
                break;
            }
        }
        i2 += 1;
    for2_test:
        if (i2 < count2) {
            goto for2;
        }
        found = 0;
    after_for2:
        if (found) {
            found = 1;
            goto after_list2;
        }
        unit = next2;
    loop2_test:
        if (unit != NULL) {
            goto loop2;
        }
        found = 0;
    after_list2:
        result = (u32)(-(s32)found | found) >> 31;
    }
    return result;
}

void *fn_8017FB80(u32 arg0) {
    void *fn_8000CAA0(void *, u32);
    void *fn_8000CAF0(void *, u32);
    void fn_801403F0(void *);
    extern u8 lbl_802955A8[];
    extern u8 lbl_80295764[];
    void *var_r31;

    if (arg0 != 0U) {
        var_r31 = fn_8000CAA0(lbl_802955A8, arg0);
    } else {
        var_r31 = fn_8000CAF0(lbl_802955A8, arg0);
    }
    if (var_r31 != NULL) {
        fn_801403F0(var_r31);
        *(u8 **)((u8 *)var_r31 + 0x40) = lbl_80295764;
        *(s32 *)((u8 *)var_r31 + 0x44) = 0;
    }
    return var_r31;
}

void fn_8017FC00(void *arg0) {
    void *fn_8013FF94(void *, s32, s32);
    void fn_8013AD70(void *, s32);
    fn_8013AD70(fn_8013FF94(arg0, 0x81, 0), *(s32 *)((u8 *)&lbl_80330708 + 0xB0));
}

void fn_8017FC38(void *arg0) {
    void *fn_8013FF94(void *, s32, s32);
    void fn_8013AD70(void *, s32);
    fn_8013AD70(fn_8013FF94(arg0, 0x81, 0), *(s32 *)((u8 *)&lbl_80330708 + 0xAC));
}

void fn_8017FC70(void *arg0) {
void *fn_8013FF94(void *,s32,s32);
void *fn_8013AC54(void *);
void *fn_80016B7C(void *);
s32 fn_80036DE0(void *,void *);
void fn_80036984(void *,s8);
void fn_8013FEE0(void);
void fn_8016A57C(void *);
void fn_8014876C(void *,s32,s32);
void fn_8000C188(void *);
void fn_8008A290(s32,s32);
extern u8 lbl_8032FF08[];
void *first, *second, *unit, *other, *node;
s32 a,b;
s16 index;
first=fn_8013FF94(arg0,0x81,0);
second=fn_8013FF94(arg0,0x82,0);
unit=fn_8013AC54(first);
index=(s16)M2C_FIELD(second,s16 *,0x4E);
node=M2C_FIELD(second,void **,0x64);
if(index>=0) { while(index>0) { node=M2C_FIELD(node,void **,4); index--; } }
else { while(index<0) { node=M2C_FIELD(node,void **,0); index++; } }
other=fn_80016B7C(M2C_FIELD(node,void **,8));
a=fn_80036DE0(unit,other);
b=fn_80036DE0(other,unit);
fn_80036984(unit,(s8)a);
fn_80036984(other,(s8)b);
fn_8013FEE0();
fn_8016A57C(M2C_FIELD(arg0,void **,0x18));
fn_8014876C(lbl_8032FF08,100,250);
fn_8000C188(arg0);
fn_8008A290(1,0);
}

void fn_8017FD84(void *arg0) {
    void fn_8013FEF0(void);
    void fn_8016A5AC(void *);
    void *fn_8013FF94(void *, s32, s32);
    void *fn_8013AC54(void *);
    void *fn_80016B7C(void *);
    void fn_8014876C(void *, s32, s32);
    s8 fn_80036DE0(void *, void *);
    s32 fn_80036EAC(void *, s8);
    void fn_800BE3CC(void *, void *, s32, void *);
    extern u8 lbl_8032FF08[];

    void *obj81;
    void *unit;
    void *other;
    register void *obj82;
    void *node;
    s32 index;
    void *self;

    self = arg0;
    fn_8013FEF0();
    fn_8016A5AC(*(void **)((u8 *)self + 0x18));
    obj81 = fn_8013FF94(self, 0x81, 0);
    obj82 = fn_8013FF94(self, 0x82, 0);
    unit = fn_8013AC54(obj81);
    index = *(s16 *)((u8 *)obj82 + 0x4E);
    node = *(void **)((u8 *)obj82 + 0x64);
    if ((s16)index >= 0) {
        while ((s16)index > 0) {
            node = *(void **)((u8 *)node + 4);
            index--;
        }
    } else {
        while ((s16)index < 0) {
            node = *(void **)node;
            index++;
        }
    }
    other = fn_80016B7C(*(void **)((u8 *)node + 8));
    fn_8014876C(lbl_8032FF08, 0x46, 0xFA);
    obj82 = *(void **)((u8 *)other + 0x188);
    obj81 = *(void **)((u8 *)unit + 0x188);
    fn_800BE3CC(obj81, obj82, fn_80036EAC(unit, (s8)fn_80036DE0(unit, other)), self);
}

void fn_8017FE84(void *arg0) {
    void *fn_8013FF94(void *, s32, s32);
    void fn_8000C070(void *, s32);

    fn_8013FF94(arg0, 0x81, 0);
    fn_8013FF94(arg0, 0x82, 0);
    switch ((s32)((u8 *)lbl_802EF4C8)[8]) {
    case 0x80:
        fn_8000C070(arg0, 5);
        break;
    case 0x81:
        break;
    }
}

void fn_8017FEF8(void *arg0) {
    void *fn_8013FF94(void *, s32, s32);
    void *fn_800A8A88(void *);
    void fn_8000D864(s32, void *);
    void fn_801658DC(void *, void *);
    void *fn_8013BC10(s32, s32);
    void fn_80024398(void *, void *, s32);
    extern u8 lbl_802789F0[];
#pragma cplusplus on
    struct Item {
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void set2(s32) = 0;
        virtual void v19() = 0;
        virtual void set3(s32) = 0;
    };
    struct Base { u32 unknown; };
    struct Menu : Base {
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual Item *get(s32) = 0;
    };
    Item *item;
    s32 i;
    void *obj80;
    Menu *menu;
    void *node;
    s16 index;
    void *obj82;

    fn_8013FF94(arg0, 0x81, 0);
    obj82 = fn_8013FF94(arg0, 0x82, 0);
    obj80 = fn_8013FF94(arg0, 0x80, 0);
    index = (s16)M2C_FIELD(obj82, s16 *, 0x4E);
    node = M2C_FIELD(obj82, void **, 0x64);
    if (index >= 0) {
        while (index > 0) {
            node = M2C_FIELD(node, void **, 4);
            index--;
        }
    } else {
        while (index < 0) {
            node = M2C_FIELD(node, void **, 0);
            index++;
        }
    }
    fn_8000D864(0, fn_800A8A88(M2C_FIELD(node, void **, 8)));
    fn_801658DC(obj80, lbl_802789F0 + 0x2B);
    *(s32 *)((u8 *)obj80 + 0x48) = 0;
    menu = (Menu *)fn_8013BC10(0, 0);
    M2C_FIELD(menu, s16 *, 8) = 0x198;
    M2C_FIELD(menu, s16 *, 0xA) = 0x38;
    M2C_FIELD(menu, u8 *, 0x24) = 1;
    for (i = 0; menu->get(i) != 0; i++) {
        item = menu->get(i);
        item->set2(2);
        item->set3(3);
    }
    fn_80024398(menu, arg0, 0);
#pragma cplusplus reset
}

#pragma use_lmw_stmw off
#pragma peephole off
#pragma cplusplus on
extern "C" void fn_80180084(void *arg0)
{
    void fn_8000C070(void *, s32);
    void *fn_80016B7C(u32);
    s8 fn_80036DE0(s32, void *);
    u8 fn_80036F5C(s32, s8);
    void fn_8013FDA0(void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801475FC(void *, s32);
    u8 fn_80166D8C(void *);
    void fn_80167190(void *, void *, f32, f32);
    void fn_801673D0(void *);
    void fn_8016758C(void *, void *, void *, f32, f32);
    void fn_80176888(void *, void *, f32, f32);
    extern char lbl_802789F0[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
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
        virtual Vec2s v9() = 0;
        virtual u8 v10(void *) = 0;
    };

    register int btn;
    void *nodeVal;
    void *unit;
    void *self;
    register u8 gate;
    register int flags;
    u32 sp10;
    u32 spC;
    u32 sp8;
    f32 fy;
    f32 fx;

    self = arg0;
    unit = fn_8013FF94(self, 0x82, 0);
    {
        s32 index = *(s16 *)((u8 *)unit + 0x4E);
        u8 *node = *(u8 **)((u8 *)unit + 0x64);
        if ((s16)index >= 0) {
            while ((s16)index > 0) {
                node = *(u8 **)(node + 4);
                index--;
            }
        } else {
            while ((s16)index < 0) {
                node = *(u8 **)node;
                index++;
            }
        }
        nodeVal = *(void **)(node + 8);
    }
    fn_8013FDA0(self);

    {
        s32 idx = *(s16 *)((u8 *)unit + 0x4E);
        u8 *base = *(u8 **)((u8 *)unit + 0x64);
        u8 *walk = base;
        s32 t = idx;
        if ((s16)idx >= 0) {
            while ((s16)t > 0) {
                walk = *(u8 **)(walk + 4);
                t--;
            }
        } else {
            while ((s16)t < 0) {
                walk = *(u8 **)walk;
                t++;
            }
        }
        if (nodeVal != *(void **)(walk + 8)) {
            if ((s16)idx >= 0) {
                while ((s16)idx > 0) {
                    base = *(u8 **)(base + 4);
                    idx--;
                }
            } else {
                while ((s16)idx < 0) {
                    base = *(u8 **)base;
                    idx++;
                }
            }
            nodeVal = *(void **)(base + 8);
            if (fn_80166D8C(lbl_80330D68) != 0) {
                *(Vec2s *)&sp10 = ((Obj *)unit)->v9();
                fn_80167190(lbl_80330D68, lbl_802789F0 + 0x3E, (f32)*(s16 *)&sp10, (f32)*((s16 *)&sp10 + 1));
            }
        }
    }

    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && nodeVal != 0 && fn_80166D8C(lbl_80330D68) == 0) {
            btn = *(s32 *)((u8 *)unit + 0x48);
            nodeVal = fn_80016B7C((u32)nodeVal);
            *(Vec2s *)&spC = ((Obj *)unit)->v9();
            fx = (f32)*(s16 *)&spC;
            fy = (f32)*((s16 *)&spC + 1);
            if (nodeVal == 0 || (*(u8 *)(*(u8 **)((u8 *)nodeVal + 0x190) + 8) != 0 && *(u8 *)(*(u8 **)((u8 *)nodeVal + 0x190) + 8) != 5)) {
                fn_80176888(lbl_802789F0 + 0x4E, self, fx, fy);
            } else if (fn_80036F5C(btn, (s8)fn_80036DE0(btn, nodeVal)) == 3) {
                fn_80176888(lbl_802789F0 + 0x60, self, fx, fy);
            } else if (((Obj *)unit)->v10(nodeVal) == 0) {
                fn_80176888(lbl_802789F0 + 0x73, self, fx, fy);
            } else {
                fn_8000C070(self, 7);
                fn_801475FC(lbl_802789F0 + 0x84, 0x64);
            }
        } else if ((btn & 0x800) && nodeVal != 0 && fn_80166D8C(lbl_80330D68) == 0) {
            *(Vec2s *)&sp8 = ((Obj *)unit)->v9();
            fn_8016758C(lbl_80330D68, self, lbl_802789F0 + 0x3E, (f32)*(s16 *)&sp8, (f32)*((s16 *)&sp8 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            void *sub = fn_8013FF94(self, 0x81, 0);
            s16 a = *(s16 *)((u8 *)sub + 0xA);
            u32 p50;
            *(u32 *)&p50 = *(u32 *)((u8 *)unit + 0x50);
            a = (s16)(*(s16 *)&p50 + (*(s16 *)((u8 *)unit + 0xA) - a));
            *(s16 *)((u8 *)sub + 0x52) = a;
            *(s16 *)((u8 *)sub + 0x54) = *((s16 *)&p50 + 1);
            *(s16 *)&p50 = a;
            fn_8000C070(self, 3);
            fn_801475FC(lbl_802789F0 + 0x94, 0x64);
        }
    }
}

#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma opt_dead_code on
#pragma opt_dead_assignments on
extern "C" void fn_8018054C(void *arg0) {
    void *fn_8013FF94(void *, s32, s32);
    void fn_801658DC(void *, void *);
    void fn_8013FF00(void *, void *);
    void *fn_8000E0E4(void *);
    extern u8 lbl_802789F0[];

    void *a = fn_8013FF94(arg0, 0x81, 0);
    void *b = fn_8013FF94(arg0, 0x82, 0);
    s32 one = 1;
    *(u8 *)((u8 *)a + 0x4C) = one;
    *(u8 *)((u8 *)b + 0x4C) = one;
    a = fn_8013FF94(arg0, 0x80, 0);
    fn_801658DC(a, lbl_802789F0 + 0xA4);
    *(s32 *)((u8 *)a + 0x48) = one;
    fn_8013FF00(arg0, b);
    a = fn_8000E0E4(lbl_802789F0 + 0xBA);
    void *tmp = fn_8013FF94(arg0, -0x1000, 0);
    if (tmp != NULL) {
        fn_801658DC(tmp, a);
    }
}
#pragma opt_dead_assignments reset
#pragma opt_dead_code reset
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
#pragma peephole reset
#pragma use_lmw_stmw reset

void fn_80180620(void) {

}

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80180624(void *arg0) {
    void fn_8000C070(void *, s32);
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
                *(PairBig *)sp30 = ((Obj *)obj81)->v9();
                *(u32 *)sp38 = *(u32 *)sp30;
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
extern "C" void fn_80180928(void *arg0) {
    void *fn_8013FF94(void *, s32, s32);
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
    obj82 = fn_8013FF94(arg0, 0x80, 0);
    fn_801658DC(obj82, lbl_802789F0 + 0xDD);
    *(s32 *)((u8 *)obj82 + 0x48) = 1;
    fn_8013FF00(arg0, obj81);
    unit = fn_8000E0E4(lbl_802789F0 + 0xF3);
    obj82 = fn_8013FF94(arg0, -0x1000, 0);
    if (obj82 != 0) {
        fn_801658DC(obj82, unit);
    }
}
#pragma global_optimizer on

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80180AC8(void *arg0) {
    void *fn_800C42D8(u32);
    void *fn_80181D88(void *, s32, s32, s32, s32);
    void fn_8013B064(void *, void *);
    void fn_801400F4(void *, void *);
    void fn_80142060(void *);
    void *fn_8013AC54(void *);
    void fn_80136F2C(void *, void *, void *, void *);
    void *fn_80037004(void *, u8);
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
        if ((node->*tmp)()) {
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
        if ((node->*tmp)()) {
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

s32 fn_80180E2C(s32 arg0) {
    u8 fn_80036B20(s32, s32);
    void *fn_80036FD0(s32, s32);
    u8 fn_8003701C(void *);
    u8 count;
    s32 i;
    void *obj;
    count = fn_8003701C((void *)arg0);
    for (i = 0; i < count; i++) {
        obj = fn_80036FD0(arg0, i);
        if (obj != NULL) {
            switch (M2C_FIELD(M2C_FIELD(obj, void **, 0x190), u8 *, 8)) {
            case 0:
            case 5:
                if (fn_80036B20(arg0, i)) {
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}

#pragma cplusplus on
extern "C" void fn_80180ED4(void *arg0) {
    struct Obj {
        u8 pad[0x40];
        virtual void v0(s32) = 0;
    };
    if (M2C_FIELD(arg0, u32 *, 0x44) != 0) {
        fn_8003F670(M2C_FIELD(arg0, u32 *, 0x44));
    }
    ((Obj *)arg0)->v0(-1);
}

extern "C" void *fn_80180F24(void *arg0, s16 arg1) {
    void fn_80140304(void *, s16);
    void fn_800C428C(void *);
    extern u8 lbl_80295764[];
    if (arg0 != NULL) {
        *(void **)((char *)arg0 + 0x40) = lbl_80295764;
        fn_80140304(arg0, 0);
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

#pragma cplusplus reset
/* Create the unit-info title (id 0x80) and caption (id -0x1000) widgets and attach them to parent. */
void fn_80180F84(void *parent) {
    void *fn_800C42D8(u32);
    void fn_801658DC(void *, void *);
    void fn_801400F4(void *, void *);
    void *fn_8000E0E4(void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_800C96F8(void *, char *, s32);
    s32 strlen(char *);
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80292230[];
    extern u8 lbl_80293C84[];
    extern u8 lbl_80293C2C[];
    extern u8 lbl_80293C00[];
    extern u8 lbl_80293C58[];
    extern u8 lbl_802789F0[];
    void *title;
    void *caption;
    void *found;

    title = fn_800C42D8(0x60);
    if (title != NULL) {
        M2C_FIELD(title, void **, 0) = lbl_8028FDB0;
        M2C_FIELD(title, u32 *, 4) = 0;
        M2C_FIELD(title, void **, 0) = lbl_80292230;
        M2C_FIELD(title, s16 *, 8) = -1;
        M2C_FIELD(title, s16 *, 0xA) = 0;
        M2C_FIELD(title, s16 *, 0xC) = 0x28;
        M2C_FIELD(title, s16 *, 0xE) = 0x260;
        M2C_FIELD(title, s16 *, 0x10) = 0x62;
        M2C_FIELD(title, s16 *, 0x12) = 0;
        M2C_FIELD(title, s16 *, 0x14) = 0;
        M2C_FIELD(title, s16 *, 0x16) = 0x260;
        M2C_FIELD(title, s16 *, 0x18) = 0x3A;
        M2C_FIELD(title, s16 *, 0x1A) = 0;
        M2C_FIELD(title, s16 *, 0x1C) = 0;
        M2C_FIELD(title, u8 *, 0x1E) = 0xFF;
        M2C_FIELD(title, u8 *, 0x1F) = 0xFF;
        M2C_FIELD(title, u8 *, 0x20) = 0xFF;
        M2C_FIELD(title, u8 *, 0x21) = 0xFF;
        M2C_FIELD(title, s16 *, 0x22) = 0x1FE;
        M2C_FIELD(title, s16 *, 0x24) = 0;
        M2C_FIELD(title, f32 *, 0x28) = 1.0f;
        M2C_FIELD(title, f32 *, 0x2C) = 1.0f;
        M2C_FIELD(title, f32 *, 0x30) = 1.0f;
        M2C_FIELD(title, u32 *, 0x34) = 0;
        M2C_FIELD(title, u32 *, 0x38) = 0;
        M2C_FIELD(title, void **, 0) = lbl_80293C84;
        M2C_FIELD(title, u32 *, 0x3C) = 0;
        M2C_FIELD(title, u32 *, 0x40) = 0;
        M2C_FIELD(title, u32 *, 0x44) = 0;
        M2C_FIELD(title, u32 *, 0x40) = 0;
        M2C_FIELD(title, u32 *, 0x48) = 0;
        M2C_FIELD(title, u8 *, 0x4C) = 1;
        M2C_FIELD(title, s16 *, 0x4E) = 0;
        M2C_FIELD(title, s16 *, 0x50) = 0;
        M2C_FIELD(title, s16 *, 0x52) = 0;
        M2C_FIELD(title, s16 *, 0x54) = 0;
        M2C_FIELD(title, void **, 0) = lbl_80293C2C;
        M2C_FIELD(title, void **, 0) = lbl_80293C00;
        M2C_FIELD(title, u32 *, 0x58) = 0;
        M2C_FIELD(title, s16 *, 0x5C) = 3;
        M2C_FIELD(title, s16 *, 0x5E) = 0x10;
    }
    M2C_FIELD(title, s16 *, 8) = 0x80;
    M2C_FIELD(title, u32 *, 0x34) |= 0x10;
    M2C_FIELD(title, u32 *, 0x58) = 1;
    M2C_FIELD(title, s16 *, 0x4E) = 0x60;
    M2C_FIELD(title, s16 *, 0x52) = 0x60;
    M2C_FIELD(title, u8 *, 0x4C) = 2;
    M2C_FIELD(title, u32 *, 0x48) = 1;
    fn_801658DC(title, lbl_802789F0 + 0x104);
    fn_801400F4(parent, title);

    caption = fn_800C42D8(0x5C);
    if (caption != NULL) {
        M2C_FIELD(caption, void **, 0) = lbl_8028FDB0;
        M2C_FIELD(caption, u32 *, 4) = 0;
        M2C_FIELD(caption, void **, 0) = lbl_80292230;
        M2C_FIELD(caption, s16 *, 8) = -1;
        M2C_FIELD(caption, s16 *, 0xA) = 0;
        M2C_FIELD(caption, s16 *, 0xC) = 0x190;
        M2C_FIELD(caption, s16 *, 0xE) = 0x260;
        M2C_FIELD(caption, s16 *, 0x10) = 0x1C0;
        M2C_FIELD(caption, s16 *, 0x12) = 0;
        M2C_FIELD(caption, s16 *, 0x14) = 0;
        M2C_FIELD(caption, s16 *, 0x16) = 0x260;
        M2C_FIELD(caption, s16 *, 0x18) = 0x30;
        M2C_FIELD(caption, s16 *, 0x1A) = 0;
        M2C_FIELD(caption, s16 *, 0x1C) = 0;
        M2C_FIELD(caption, u8 *, 0x1E) = 0xFF;
        M2C_FIELD(caption, u8 *, 0x1F) = 0xFF;
        M2C_FIELD(caption, u8 *, 0x20) = 0xFF;
        M2C_FIELD(caption, u8 *, 0x21) = 0xFF;
        M2C_FIELD(caption, s16 *, 0x22) = 0x64;
        M2C_FIELD(caption, s16 *, 0x24) = 0;
        M2C_FIELD(caption, f32 *, 0x28) = 1.0f;
        M2C_FIELD(caption, f32 *, 0x2C) = 1.0f;
        M2C_FIELD(caption, f32 *, 0x30) = 1.0f;
        M2C_FIELD(caption, u32 *, 0x34) = 0;
        M2C_FIELD(caption, u32 *, 0x38) = 0;
        M2C_FIELD(caption, void **, 0) = lbl_80293C84;
        M2C_FIELD(caption, u32 *, 0x3C) = 0;
        M2C_FIELD(caption, u32 *, 0x40) = 0;
        M2C_FIELD(caption, u32 *, 0x44) = 0;
        M2C_FIELD(caption, u32 *, 0x40) = 0;
        M2C_FIELD(caption, u32 *, 0x48) = 0;
        M2C_FIELD(caption, u8 *, 0x4C) = 1;
        M2C_FIELD(caption, s16 *, 0x4E) = 0;
        M2C_FIELD(caption, s16 *, 0x50) = 0;
        M2C_FIELD(caption, s16 *, 0x52) = 0;
        M2C_FIELD(caption, s16 *, 0x54) = 0;
        M2C_FIELD(caption, void **, 0) = lbl_80293C58;
        M2C_FIELD(caption, u32 *, 0x58) = 1;
        M2C_FIELD(caption, s16 *, 0x4E) = 0x30;
        M2C_FIELD(caption, s16 *, 0x52) = 0x30;
    }
    M2C_FIELD(caption, s16 *, 8) = -0x1000;
    M2C_FIELD(caption, u32 *, 0x48) = 1;
    fn_800C96F8((u8 *)caption + 0x3C, (char *)((u32)lbl_802789F0 + 0x115), strlen((char *)((u8 *)lbl_802789F0 + 0x115)));
    M2C_FIELD(caption, u32 *, 0x34) |= 0x10;
    M2C_FIELD(caption, u32 *, 0x58) = 1;
    fn_801400F4(parent, caption);

    title = fn_8000E0E4(lbl_802789F0 + 0xF3);
    found = fn_8013FF94(parent, -0x1000, 0);
    if (found != NULL) {
        fn_801658DC(found, title);
    }
}

void fn_801812A0(void) {
    void fn_8005C8B4(void *);
    extern u8 lbl_802789F0[];
    fn_8005C8B4(lbl_802789F0 + 0x116);
}

#pragma opt_common_subs off
void fn_801812CC(void *arg0) {
    u8 fn_8005BA10(void *);
    s32 fn_8003FCCC(void *);
    void fn_8000C188(void *);
    extern u8 lbl_802789F0[];

    if (fn_8005BA10(lbl_802789F0 + 0x116)) {
        M2C_FIELD(arg0, s32 *, 0x44) = fn_8003FCCC(lbl_802789F0 + 0x116);
        fn_8000C188(arg0);
    }
}

#pragma cplusplus on
extern "C" void fn_80181328(void *arg0) {
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
    };
    ((Obj *)arg0)->v6();
}

extern "C" void fn_80181354(void *arg0) {
    void fn_801475FC(void *, s32);
    extern u8 lbl_802789F0[];
    extern s32 lbl_80367110;
    extern void *lbl_80367240;
    long buttons;
    s32 edge;
    s32 held;
    u8 skip;
    s32 tmp;
    s32 flags;
    unsigned count;
    s32 cur;
    s16 old;
    register s16 now;

    skip = 0;
    flags = lbl_80367110;
    count = *(s32 *)((u8 *)arg0 + 0x5C);
    old = *(s16 *)((u8 *)arg0 + 0x4E);
    cur = (s16)count;
    if ((flags & 0x10) && !(flags & 0x20)) {
        skip = 1;
    }
    if (!skip) {
        now = *(s16 *)((u8 *)arg0 + 0x4E);
        buttons = *(s32 *)((u8 *)lbl_80367240 + 0xC);
        held = *(s32 *)((u8 *)lbl_80367240 + 4);
        edge = held & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ held);
        if (buttons & 0x08000008) {
            if (old == 0) {
                if ((int)buttons == edge) {
                    tmp = cur;
                    tmp += now;
                    tmp -= 1;
                    *(s16 *)((u8 *)arg0 + 0x4E) = (s16)tmp;
                }
            } else {
                *(s16 *)((u8 *)arg0 + 0x4E) = (s16)(now - 1);
            }
        } else if (buttons & 0x04000004) {
            tmp = cur - 1;
            if (tmp == old) {
                if (buttons == edge) {
                    *(s16 *)((u8 *)arg0 + (unsigned)0x4E) = (s16)(now - tmp);
                }
            } else {
                *(s16 *)((u8 *)arg0 + 0x4E) = (s16)(now + 1);
            }
        }
        if (now != *(s16 *)((u8 *)arg0 + 0x4E)) {
            fn_801475FC(lbl_802789F0 + 0x122, 0x64);
        }
    }
}

#pragma use_lmw_stmw on
extern "C" void fn_80181454(void *arg0, void *arg1) {
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_80009B98(void);
    void fn_80009B80(s32);
    s32 fn_800102BC(s32, f32);
    void fn_8008BF68(s16, s32, u8);
    void fn_8008AB7C(s32, s32, s16, s32, s32, s32, u8);
    extern f32 lbl_8036ACAC;
    extern f32 lbl_8036ACA8;
    extern f32 lbl_8036ACB0;
    void *self = arg0;
    s16 temp_r31;
    s16 temp_r30;
    s16 temp_r29;
    u8 flag;
    s16 temp_r27;
    s16 temp_r26;
    u8 check;
    void *ptr;
    s16 t4e;
    s16 t52;
    s16 t58;
    s16 t12;
    s16 t16;
    s32 prod;
    s16 height;
    void *other;

    ((void (*)(void *))(*(void ***)self)[5])(self);
    other = arg1;

    t4e = *(s16 *)((u8 *)self + 0x4E);
    temp_r31 = *(s16 *)((u8 *)self + 0x54);
    t52 = *(s16 *)((u8 *)self + 0x52);
    prod = temp_r31 * t4e;
    t58 = *(s16 *)((u8 *)self + 0x58);
    t12 = *(s16 *)((u8 *)self + 0x12);
    t16 = *(s16 *)((u8 *)self + 0x16);
    temp_r30 = *(s16 *)((u8 *)self + 0x56);
    temp_r29 = (s16)(t16 - t12);
    temp_r27 = (s16)(prod + t58);

    if (t52 < 0) {
        *(s16 *)((u8 *)self + 0x50) = temp_r30;
        *(s16 *)((u8 *)self + 0x52) = temp_r27;
    } else {
        *(s16 *)((u8 *)self + 0x50) =
            (s16)((*(s16 *)((u8 *)self + 0x50) + (s16)temp_r30 + 1) >> 1);
        *(s16 *)((u8 *)self + 0x52) =
            (s16)((*(s16 *)((u8 *)self + 0x52) + temp_r27 + 1) >> 1);
    }

    if (*(u8 *)((u8 *)self + 0x4C) != 0 && *(u32 *)((u8 *)self + 0x5C) != 0) {
        flag = 0;
        check = flag;
        if (*(u8 *)((u8 *)other + 0x2D) == 0 && *(u8 *)((u8 *)other + 0x2E) == 0) {
            check = 1;
        }
        if (check != 0) {
            if (*(u32 *)((u8 *)other + 0x34) != 0) {
                ptr = (void *)FE9_PTR(*(u32 *)((u8 *)*(void **)((u8 *)other + 0x38) + 8));
            } else {
                ptr = 0;
            }
            if (ptr == self) {
                flag = 1;
            }
        }

        fn_8000A258();
        fn_80009C0C(lbl_8036ACAC);
        fn_8000A248();

        temp_r26 = *(s16 *)((u8 *)self + 0x54);
        height = (s16)fn_800102BC(-1, lbl_8036ACA8);
        fn_8008BF68(*(s16 *)((u8 *)self + 0x50),
                           (s16)((s32)(*(s16 *)((u8 *)self + 0x52) + ((temp_r26 - height) >> 1))),
                           flag);

        fn_8000A258();
        fn_80009C0C(lbl_8036ACB0);
        fn_8000A248();

        fn_8008AB7C((temp_r29 >> 1) + ((s16)temp_r30 - *(s16 *)((u8 *)self + 0x56)),
                    temp_r27 + (temp_r31 >> 1),
                    temp_r29,
                    0x18, 0x19, 0x33, flag);
    }

    fn_8000A258();
    fn_80009B98();
    fn_80009B80(0x80);
    fn_8000A248();
}
extern "C" void fn_80181608(void *arg0, s32 arg1) {
#pragma cplusplus on
#pragma scheduling off
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3(s32) = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual s32 v10(void *) = 0;
        virtual void v11(s16, s16, s32, void *, s32) = 0;
        virtual void v12() = 0;
        u8 pad4[0xE];
        s16 unk12;
        s16 unk14;
        s16 unk16;
        s16 unk18;
        u8 pad1A[0x54 - 0x1A];
        s16 unk54;
        s16 unk56;
        s16 unk58;
        u8 pad5A[2];
        u32 unk5C;
        u8 pad60[4];
        void *unk64;
        s16 unk68;
        s16 unk6A;
        s16 unk6C;
        s16 unk6E;
    };
    struct Node {
        Node *prev;
        Node *next;
        void *person;
    };
    void fn_8013F748(void *, s16 *, s16 *);
    void fn_8000A258(void);
    void fn_80009BC0(void (*)(void *), s16 *);
    void fn_8000A248(void);
    void fn_80009B98(void);
    void fn_8013F920(void *);
    void fn_80009B80(s32);
    void *fn_80016B7C(void *);

    Node *node;
    s32 y;
    s16 i;
    Obj *self;
    s16 step;
    s16 rows;
    s16 x0;
    s16 y0;
    s32 arg;
    void *unit;
    s32 flag;
    s16 *rect;
    s16 w;
    s16 h;

    self = (Obj *)arg0;
    arg = arg1;
    self->v12();
    self->v3(arg);

    rect = &self->unk68;
    h = (s16)(self->unk18 - self->unk14);
    w = (s16)(self->unk16 - self->unk12);
    self->unk68 = 0;
    self->unk6A = 0;
    self->unk6C = w;
    self->unk6E = h;
    fn_8013F748(self, rect, rect);
    rect = &self->unk6C;
    fn_8013F748(self, rect, rect);

    fn_8000A258();
    fn_80009BC0(fn_8013F920, &self->unk68);
    fn_8000A248();

    i = 0;
    y = 0;
    step = self->unk54;
    node = (Node *)self->unk64;
    rows = (s16)(((s16)(self->unk18 - self->unk14) - (self->unk58 * 2)) / (s32)step);

    while ((s16)i < (s16)rows) {
        x0 = self->unk56;
        y0 = (s16)(y + self->unk58);
        if ((u32)(s16)i >= self->unk5C) {
            break;
        }
        unit = fn_80016B7C(node->person);
        if (unit != 0) {
            flag = self->v10(unit);
        } else {
            flag = 0;
        }
        self->v11(x0, y0, -1, unit, flag);
        node = node->next;
        y += step;
        i += 1;
    }

    fn_8000A258();
    fn_80009B98();
    fn_80009B80(0x80);
    fn_8000A248();
#pragma scheduling reset
#pragma cplusplus reset
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_80036A24(s32, s16);
extern "C" void fn_80157700(s32, s16, u8, s32);
extern "C" void fn_80157930(s32, s32, s16, s16, s32, s32);
extern "C" void fn_8018179C(void *arg0) {
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
    };
    s16 y;

    ((Obj *)arg0)->v2();
    fn_80157930(0, 0, (s16)(M2C_FIELD(arg0, s16 *, 0xE) - M2C_FIELD(arg0, s16 *, 0xA)), (s16)(M2C_FIELD(arg0, s16 *, 0x10) - M2C_FIELD(arg0, s16 *, 0xC)), 0xE6, 0x10);
    y = (s16)(M2C_FIELD(arg0, s16 *, 0x10) - M2C_FIELD(arg0, s16 *, 0xC)) + 2;
    fn_80157700(0, y, 5 - fn_80036A24(M2C_FIELD(arg0, s32 *, 0x48), (s16)(M2C_FIELD(arg0, s16 *, 0x10) - M2C_FIELD(arg0, s16 *, 0xC))), 0x10);
}

#pragma use_lmw_stmw on
extern "C" void fn_80181840(void *arg0, s16 arg1, s16 arg2, s32 unused, void *unit, u8 flag) {
    void fn_8000A174(s32, u16);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8001019C(s16, s16, s32, void *, ...);
    s32 fn_800102BC(s32, f32);
    s32 fn_80010B78(void *, s32, f32);
    s8 fn_80036DE0(void *, void *);
    s32 fn_80036F5C(void *, s32);
    s32 fn_8003B938(u8);
    void fn_8005AC24(void *, s16, s16, s32);
    void *fn_800A8A88(void *);
    extern u8 lbl_802789F0[];
    extern u8 lbl_802F0308[];
    extern f32 lbl_8036ACA8;
    s16 temp_arg1 = arg1;
    s16 temp_arg2 = arg2;
    s16 x;
    s16 w3;
    s16 w2;
    s16 w1;
    s16 halfH;
    s32 rowH;
    s32 idx;
    s32 mode;
    s32 width;
    s16 w0;
    void *map;

    {
        s16 a12 = *(s16 *)((u8 *)arg0 + 0x12);
        s16 a16 = *(s16 *)((u8 *)arg0 + 0x16);
        s16 a56 = *(s16 *)((u8 *)arg0 + 0x56);
        width = a16 - a12;
        map = *(void **)((u8 *)arg0 + 0x48);
        rowH = *(s16 *)((u8 *)arg0 + 0x54);
        width = (s16)((s16)width - (a56 << 1));
    }
    mode = flag != 0;
    fn_8000A258();
    fn_8000A174(0, (u16)(*(u32 *)((u8 *)arg0 + 0x34) | 0x13));
    fn_8000A248();
    halfH = (s16)((rowH - fn_800102BC(-1, lbl_8036ACA8)) >> 1);
    if (unit != 0) {
        u8 kind = *(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8);
        if (kind == 0) {
            goto tier_ok;
        }
        if (kind == 5) {
            goto tier_ok;
        }
        if (kind == 6) {
            goto tier_ok;
        }
        if (kind != 7) {
            goto tier_skip;
        }
    tier_ok:
        w0 = (s16)fn_80010B78(lbl_802789F0 + 0x13E, -1, lbl_8036ACA8);
        w1 = (s16)fn_80010B78(lbl_802789F0 + 0x141, -1, lbl_8036ACA8);
        w2 = (s16)fn_80010B78(lbl_802789F0 + 0x144, -1, lbl_8036ACA8);
        w3 = (s16)fn_80010B78(lbl_802789F0 + 0x147, -1, lbl_8036ACA8);
        {
            s32 tmp = fn_80036DE0(map, unit);
            x = (s16)((0x14 - w0) >> 1);
            w0 = (s16)(temp_arg1 + (width - 0x14));
            idx = tmp;
            x = (s16)(x + w0);
        }
        if ((u8)fn_80036F5C(map, idx) == 3) {
            mode = 0x13;
            fn_8001019C(x, (s16)(temp_arg2 + halfH), 0x13, lbl_802789F0 + 0x14A, lbl_802789F0 + 0x13E);
        } else {
            w1 = (s16)(((0x14 - w1) >> 1) + w0);
            if ((u8)fn_80036F5C(map, idx) == 2) {
                fn_8001019C(w1, (s16)(temp_arg2 + halfH), mode, lbl_802789F0 + 0x14A, lbl_802789F0 + 0x141);
            } else {
                w2 = (s16)(((0x14 - w2) >> 1) + w0);
                if ((u8)fn_80036F5C(map, idx) == 1) {
                    fn_8001019C(w2, (s16)(temp_arg2 + halfH), mode, lbl_802789F0 + 0x14A, lbl_802789F0 + 0x144);
                } else {
                    w3 = (s16)(((0x14 - w3) >> 1) + w0);
                    fn_8001019C(w3, (s16)(temp_arg2 + halfH), mode, lbl_802789F0 + 0x14A, lbl_802789F0 + 0x147);
                }
            }
        }
    tier_skip:
        ;
    }
    if (unit == 0) {
        goto draw_dash;
    }
    {
        u8 kind = *(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8);
        if (kind == 0) {
            goto draw_unit;
        }
        if (kind == 5) {
            goto draw_unit;
        }
        if (kind == 6) {
            goto draw_unit;
        }
        if (kind == 7) {
            goto draw_unit;
        }
    }
draw_dash:
    fn_8001019C((s16)(temp_arg1 + 0x18), (s16)(temp_arg2 + halfH), 0, lbl_802789F0 + 0x14F);
    return;
draw_unit:
    {
        s32 slot = fn_8003B938(*(u8 *)(*(u8 **)((u8 *)unit + 0x188) + 0x54));
        void *name = fn_800A8A88(*(void **)((u8 *)unit + 0x188));
        x = (s16)(temp_arg2 + halfH);
        fn_8001019C((s16)(temp_arg1 + 0x18), x, mode, lbl_802789F0 + 0x14A, name);
        fn_8005AC24(lbl_802F0308, temp_arg1, x, slot);
    }
}
#pragma use_lmw_stmw reset

#pragma cplusplus reset

u8 fn_80181B9C(void *arg0, void *arg1) {
    s8 fn_80036DE0(s32, void *);
    u8 fn_80036B20(s32, s32);
    u8 ret;
    u8 res;
    s32 obj;
    s8 idx;

    if (arg1 == NULL) {
        return 0;
    }
    ret = 0;
    switch (M2C_FIELD(M2C_FIELD(arg1, void **, 0x190), u8 *, 8)) {
    case 0:
    case 5:
        obj = M2C_FIELD(arg0, s32 *, 0x48);
        if (M2C_FIELD(M2C_FIELD(arg1, void **, 0x188), u32 *, 0x50) == 0) {
            res = 0;
        } else {
            idx = fn_80036DE0(obj, arg1);
            if (idx < 0) {
                res = 0;
            } else {
                res = fn_80036B20(obj, idx);
            }
        }
        ret = res;
        break;
    }
    return ret;
}

#pragma scheduling on
#pragma peephole on
