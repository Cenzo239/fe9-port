// Cut from fepor-decomp unit auto__text_801A7D78.c (tools/cut_fepor.py).
/* Functions from 0x801A7D78 to 0x801AE2D4, found by decomp-toolkit. */
#include "common.h"

extern u16 lbl_80367218;
u32 fn_801A7D78(u32 battle, s16 doFree);


void *fn_801A7F5C(void *arg0);


int fn_801A7FA4(void *arg0);


u16 *fn_801A7FF4(void *arg0);


void fn_801A8010(void *arg0);
#pragma use_lmw_stmw on
void fn_801A80D8(void *unit, s32 *hit, s32 *avoid, s32 *crit);

void fn_801A80D8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);

#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_801A8268(void *arg0);
#pragma pop
void fn_801A859C(void *arg0);


void fn_801A85F4(s32 arg0);


/* Clear map-event status bits on a unit if any are set; return whether any were. */
s32 fn_801A8688(s32 unit);


/* For a non-item/non-kind-9 weapon slot: add wpn exp, OR rank-up into +0x2C6, debug-print the new exp. */
void fn_801A895C(void *unit, void *slotArg);


extern u8 lbl_802EFDB8[104];
extern u16 lbl_80330EAC[1634];
u8 fn_8000CD88(s16);
u8 fn_8000CE68(s16);
/* Decide this strike's outcome: 0x50 hit, 0x51 crit, 0x52 miss (forced flags, triangle crit, then 2RN hit / 1RN crit). */
s32 fn_801A8A28(void *unit);


void fn_801A8AF4(void *arg0);


void fn_801A8B48(void *arg0, void *arg1);


/* Sum affinity bonuses from same-unk190 support partners within 3 tiles into info, then halve. */
void fn_801A8CB8(void *unit, void *info);
#pragma push
#pragma cplusplus on
extern "C" void fn_801A8DA4(void *unit);
#pragma pop
void fn_801A8F14(void *arg0, void *arg1);


void fn_801A8F80(void *arg0, void *arg1);


void fn_801A949C(void *arg0);
#pragma use_lmw_stmw off
void fn_801A94B0(void *arg0);
#pragma opt_common_subs off
void fn_801A9600(void *arg0, void *arg1);

void fn_801A96FC(void *arg0, u8 arg1);


void fn_801A981C(void *unit, s32 range, s8 slot);
#pragma opt_common_subs reset
void fn_801A99E8(void *arg0, void *arg1);
#pragma opt_common_subs off
void fn_801A9AF8(void *arg0);
#pragma opt_common_subs reset
void fn_801A9C0C(void *arg0);


void fn_801A9CB8(void *arg0, s32 arg1);


/* Copy a battle unit: base fn_80037E88, then battle items and combat fields. */
void *fn_801A9CF4(void *dst, void *src);


void fn_801A9EB8(void *bu);


s32 fn_801A9FC8(void);


s32 fn_801A9FD0(void);
#pragma optimization_level 1
s32 fn_801A9FD8(s32 arg0);
#pragma optimization_level reset
s32 fn_801A9FF0(void);


s32 fn_801A9FF8(void);


void fn_801AA000(s32 unused, void *arg1);


s32 fn_801AA034(void);


void fn_801AA03C(s32 unused, s32 arg1);
#pragma optimization_level 2
u8 fn_801AA064(void *arg0, void *arg1, void *arg2);
#pragma optimization_level reset
extern u8 lbl_802973C8[16];
void fn_801AA120(s32 arg0);


void fn_801AA14C(void *arg0);


void fn_801AA178(void *arg0);


void fn_801AA1B0(void *arg0);


void fn_801AA228(void *arg0);
#pragma peephole off
void fn_801AAD74(void *arg0);
#pragma peephole reset

#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801AADA4(void *arg0);


void fn_801AAE14(void *arg0);


void fn_801AB004(void *arg0);


void fn_801AB358(u8 *opt);


void fn_801AB544(void *arg0) {
    /* Draw the options-list scrollbar thumb as three textured quads. */
    void fn_8000A258(void);
    void fn_8000A248(void);
    u16 **fn_8006EDD8(void *, s32);
    void *fn_8018D900(s32);
    void fn_80009F90(void *, s32, s32);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_800075D8(void);
    void fn_80007884(void);
    extern f64 lbl_8036AFE0;
    extern f64 lbl_8036AFC0;
    extern f32 lbl_8036AFC8;
    extern f32 lbl_8036AF9C;
    extern f32 lbl_8036AFA0;
    extern f32 lbl_8036AFCC;
    extern f32 lbl_8036AFD4;
    extern f32 lbl_8036AFD0;
    extern f32 lbl_8036AFD8;
    typedef struct {
        u8 pad[0x31];
        u8 count;
        u8 pad32[0x36 - 0x32];
        u8 scrollIndex;
        u8 pad37;
        f32 scrollPos;
        u8 pad3C[0x50 - 0x3C];
        void *texBank;
    } Obj;
    s32 y;
    Obj *self;
    f32 h;
    f32 w;
    u16 *tex;
    u32 col1;
    u32 col0;
    u32 col2;

    self = (Obj *)arg0;
    y = (s32)(lbl_8036AFC8 * (((f32)self->scrollIndex - self->scrollPos) / (f32)(self->count - 8)));
    tex = *fn_8006EDD8(self->texBank, 5);
    h = (f32)tex[0] * lbl_8036AF9C;
    w = (f32)tex[1] * lbl_8036AF9C;
    col0 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->texBank, 5, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036AFCC, (f32)(y + 0x88), lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036AFCC + w, (f32)(y + 0x88) + h, lbl_8036AFA0 + w, lbl_8036AFA0 + h);
    fn_800076AC(((u8 *)&col0)[0], ((u8 *)&col0)[1], ((u8 *)&col0)[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    col1 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->texBank, 6, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036AFCC, (f32)(y + 0x8C), lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036AFD0, (f32)(y + 0x8C) + lbl_8036AFD4, lbl_8036AFD8, lbl_8036AFD4);
    fn_800076AC(((u8 *)&col1)[0], ((u8 *)&col1)[1], ((u8 *)&col1)[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    tex = *fn_8006EDD8(self->texBank, 7);
    h = (f32)tex[0] * lbl_8036AF9C;
    w = (f32)tex[1] * lbl_8036AF9C;
    col2 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->texBank, 7, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036AFCC, (f32)(y + 0xCA), lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036AFCC + w, (f32)(y + 0xCA) + h, lbl_8036AFA0 + w, lbl_8036AFA0 + h);
    fn_800076AC(((u8 *)&col2)[0], ((u8 *)&col2)[1], ((u8 *)&col2)[2], 0xFF);
    fn_800075D8();
    fn_80007884();
}

void fn_801AB8A8(void *self, s32 option, f32 x, f32 y, f32 unused) {
void fn_8000A258(void); void fn_8000A174(s32,s32); void fn_8000A248(void);
void *fn_8000E0E4(void *); void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
extern u8 lbl_802972C0[],lbl_8027B838[];
extern f32 lbl_8036AFE8,lbl_8036AFEC,lbl_8036AF9C,lbl_8036AFA0,lbl_8036AFF0,lbl_8036AFF4,lbl_8036AFF8,lbl_8036AFFC,lbl_8036B000;
void fn_80009C0C(f32); u16 **fn_8006EDD8(void *,s32); void *fn_8018D900(s32);
void fn_80009F90(void *,s32,s32); void fn_80007898(s32);
void fn_80007838(f32,f32,f32,f32); void fn_80007818(f32,f32,f32,f32);
void fn_800076AC(u8,u8,u8,s32); void fn_800075D8(void); void fn_80007884(void);
extern f32 lbl_8036AF98,lbl_8036AFD8,lbl_8036B004,lbl_8036B008,lbl_8036B00C,lbl_8036B010,lbl_8036B014,lbl_8036B018,lbl_8036B01C,lbl_8036B020,lbl_8036B024;
u32 col1,col3,col5,col0,col2,col4;
u16 *tex;
f32 yy,h,w;
f32 left=lbl_8036AFE8+x;
s32 color;
void *text;
fn_8000A258(); fn_8000A174(0,0x13); fn_8000A248();
fn_8001003C((s16)(lbl_8036AFEC+x),(s16)y,1,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(*(void **)(lbl_802972C0+option*12+4)));
switch(option) {
case 0:
color=1; if(M2C_FIELD(self,u8 *,0x5e)==0x0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if(M2C_FIELD(self,u8 *,0x5e)==0x1) color=20;
fn_8001003C((s16)(left+lbl_8036AFF0),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
color=1; if(M2C_FIELD(self,u8 *,0x5e)==0x2) color=20;
fn_8001003C((s16)(left+lbl_8036AFF4),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x379));
break;
case 1:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&16384)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x384));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&16384)==0) color=20;
fn_8001003C((s16)(left+lbl_8036AFF4),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x392));
break;
case 2:
color=1; if(M2C_FIELD(self,u8 *,0x5f)==0x0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x39f));
color=1; if(M2C_FIELD(self,u8 *,0x5f)==0x1) color=20;
fn_8001003C((s16)(left+lbl_8036AFF4),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3ab));
break;
case 3:
color=1; if(M2C_FIELD(self,u8 *,0x60)==0x0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3b5));
color=1; if(M2C_FIELD(self,u8 *,0x60)==0x1) color=20;
fn_8001003C((s16)(left+lbl_8036AFF8),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x39f));
color=1; if(M2C_FIELD(self,u8 *,0x60)==0x2) color=20;
fn_8001003C((s16)(left+lbl_8036AFFC),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3ab));
color=1; if(M2C_FIELD(self,u8 *,0x60)==0x3) color=20;
fn_8001003C((s16)(left+lbl_8036B000),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3bf));
break;
case 4:
tex=*fn_8006EDD8(M2C_FIELD(self,void **,0x50),2);
h=(f32)tex[0]*lbl_8036AF9C; w=(f32)tex[1]*lbl_8036AF9C;
col0=*(u32 *)fn_8018D900(1);
fn_8000A258(); fn_80009F90(M2C_FIELD(self,void **,0x50),2,0x11);
fn_8000A248(); fn_80007898(1);
yy=lbl_8036B004+y;
fn_80007838(left,yy,lbl_8036AFA0,lbl_8036AFA0);
fn_80007818(left+w,yy+h,lbl_8036AFA0+w,lbl_8036AFA0+h);
fn_800076AC(((u8 *)&col0)[0],((u8 *)&col0)[1],((u8 *)&col0)[2],255);
fn_800075D8(); fn_80007884();
fn_8000A258(); fn_80009C0C(lbl_8036AF98); fn_8000A248();
{ f32 yy_1,xx_1,w_1; w_1=(f32)((M2C_FIELD(self,u8 *,97)*208)/100);
col1=*(u32 *)fn_8018D900(1);
fn_8000A258(); fn_80009F90(M2C_FIELD(self,void **,0x50),3,0x11);
fn_8000A248(); fn_80007898(1);
xx_1=lbl_8036B008+left; yy_1=lbl_8036B00C+y;
fn_80007838(xx_1,yy_1,lbl_8036AFA0,lbl_8036AFA0);
fn_80007818(xx_1+w_1,yy_1+lbl_8036AFD8,lbl_8036AFA0+w_1,lbl_8036AFD8); }
fn_800076AC(((u8 *)&col1)[0],((u8 *)&col1)[1],((u8 *)&col1)[2],255);
fn_800075D8(); fn_80007884();
fn_8000A258(); fn_80009C0C(lbl_8036AF9C); fn_8000A248();
break;
case 5:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&1)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&1)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B010),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 6:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&2)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&2)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B010),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 7:
color=1; if(M2C_FIELD(self,u8 *,0x62)==0x0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3cd));
color=1; if(M2C_FIELD(self,u8 *,0x62)==0x1) color=20;
fn_8001003C((s16)(left+lbl_8036B014),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3d9));
color=1; if(M2C_FIELD(self,u8 *,0x62)==0x2) color=20;
fn_8001003C((s16)(left+lbl_8036B018),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 8:
color=1; if(M2C_FIELD(self,u8 *,0x63)==0x0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3e5));
color=1; if(M2C_FIELD(self,u8 *,0x63)==0x1) color=20;
fn_8001003C((s16)(left+lbl_8036B014),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3f1));
color=1; if(M2C_FIELD(self,u8 *,0x63)==0x2) color=20;
fn_8001003C((s16)(left+lbl_8036B018),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 9:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&32)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&32)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B010),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 10:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&64)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3fe));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&64)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B01C),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x40c));
break;
case 11:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&128)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x3fe));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&128)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B01C),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x40c));
break;
case 12:
fn_8001003C((s16)(left),(s16)y,1,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x419));
break;
case 13:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&256)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&256)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B010),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 14:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&512)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&512)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B010),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 15:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&1024)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&1024)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B010),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 16:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&8192)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&8192)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B010),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 17:
color=1; if(M2C_FIELD(self,u8 *,0x66)==0x0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x427));
color=1; if(M2C_FIELD(self,u8 *,0x66)==0x1) color=20;
fn_8001003C((s16)(left+lbl_8036B020),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x431));
color=1; if(M2C_FIELD(self,u8 *,0x66)==0x2) color=20;
fn_8001003C((s16)(left+lbl_8036B024),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x43d));
break;
case 18:
tex=*fn_8006EDD8(M2C_FIELD(self,void **,0x50),2);
h=(f32)tex[0]*lbl_8036AF9C; w=(f32)tex[1]*lbl_8036AF9C;
col2=*(u32 *)fn_8018D900(1);
fn_8000A258(); fn_80009F90(M2C_FIELD(self,void **,0x50),2,0x11);
fn_8000A248(); fn_80007898(1);
yy=lbl_8036B004+y;
fn_80007838(left,yy,lbl_8036AFA0,lbl_8036AFA0);
fn_80007818(left+w,yy+h,lbl_8036AFA0+w,lbl_8036AFA0+h);
fn_800076AC(((u8 *)&col2)[0],((u8 *)&col2)[1],((u8 *)&col2)[2],255);
fn_800075D8(); fn_80007884();
fn_8000A258(); fn_80009C0C(lbl_8036AF98); fn_8000A248();
{ f32 yy_2,xx_2,w_2; w_2=(f32)((M2C_FIELD(self,u8 *,103)*208)/100);
col3=*(u32 *)fn_8018D900(1);
fn_8000A258(); fn_80009F90(M2C_FIELD(self,void **,0x50),3,0x11);
fn_8000A248(); fn_80007898(1);
xx_2=lbl_8036B008+left; yy_2=lbl_8036B00C+y;
fn_80007838(xx_2,yy_2,lbl_8036AFA0,lbl_8036AFA0);
fn_80007818(xx_2+w_2,yy_2+lbl_8036AFD8,lbl_8036AFA0+w_2,lbl_8036AFD8); }
fn_800076AC(((u8 *)&col3)[0],((u8 *)&col3)[1],((u8 *)&col3)[2],255);
fn_800075D8(); fn_80007884();
fn_8000A258(); fn_80009C0C(lbl_8036AF9C); fn_8000A248();
break;
case 19:
tex=*fn_8006EDD8(M2C_FIELD(self,void **,0x50),2);
h=(f32)tex[0]*lbl_8036AF9C; w=(f32)tex[1]*lbl_8036AF9C;
col4=*(u32 *)fn_8018D900(1);
fn_8000A258(); fn_80009F90(M2C_FIELD(self,void **,0x50),2,0x11);
fn_8000A248(); fn_80007898(1);
yy=lbl_8036B004+y;
fn_80007838(left,yy,lbl_8036AFA0,lbl_8036AFA0);
fn_80007818(left+w,yy+h,lbl_8036AFA0+w,lbl_8036AFA0+h);
fn_800076AC(((u8 *)&col4)[0],((u8 *)&col4)[1],((u8 *)&col4)[2],255);
fn_800075D8(); fn_80007884();
fn_8000A258(); fn_80009C0C(lbl_8036AF98); fn_8000A248();
{ f32 yy_3,xx_3,w_3; w_3=(f32)((M2C_FIELD(self,u8 *,104)*208)/100);
col5=*(u32 *)fn_8018D900(1);
fn_8000A258(); fn_80009F90(M2C_FIELD(self,void **,0x50),3,0x11);
fn_8000A248(); fn_80007898(1);
xx_3=lbl_8036B008+left; yy_3=lbl_8036B00C+y;
fn_80007838(xx_3,yy_3,lbl_8036AFA0,lbl_8036AFA0);
fn_80007818(xx_3+w_3,yy_3+lbl_8036AFD8,lbl_8036AFA0+w_3,lbl_8036AFD8); }
fn_800076AC(((u8 *)&col5)[0],((u8 *)&col5)[1],((u8 *)&col5)[2],255);
fn_800075D8(); fn_80007884();
fn_8000A258(); fn_80009C0C(lbl_8036AF9C); fn_8000A248();
break;
case 20:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&2048)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&2048)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B010),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
case 21:
color=1; if((M2C_FIELD(self,u16 *,0x5c)&4096)!=0) color=20;
fn_8001003C((s16)(left),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x368));
color=1; if((M2C_FIELD(self,u16 *,0x5c)&4096)==0) color=20;
fn_8001003C((s16)(left+lbl_8036B010),(s16)y,color,0,0,lbl_8036AF9C,lbl_8036AFA0,fn_8000E0E4(lbl_8027B838+0x370));
break;
}
}

#pragma push
#pragma opt_lifetimes off
void fn_801ACF4C(void *arg0) {
    extern u8 lbl_80368220;
    extern u16 lbl_80368224[4];
    extern f32 lbl_8036AFA0;
    extern f32 lbl_8036B028;
    extern u8 lbl_802972C0[];
    extern f32 lbl_8036B030;
    extern f32 lbl_8036B01C;
    extern f32 lbl_8036B02C;
    extern void fn_801ADD58;
    void fn_8000A258(void);
    void fn_80009BC0(void *, void *);
    void fn_8000A248(void);
    void fn_80009B98(void);
    void fn_801AB8A8(void *self, s32 option, f32 x, f32 y);

    s32 temp_r4;
    s32 var_r30;
    f32 var_f1;
    f32 var_f2;
    u16 a;
    u16 b;
    u16 c;
    u16 d;

    if ((s8)lbl_80368220 == 0) {
        lbl_80368220 = 1;
    }
    a = 0x30;
    b = 0x80;
    c = 0x208;
    d = 0xFE;
    var_f1 = lbl_8036AFA0;
    lbl_80368224[0] = a;
    lbl_80368224[1] = b;
    lbl_80368224[2] = c;
    lbl_80368224[3] = d;
    var_f2 = *(f32 *)((char *)arg0 + 0x38);
    if (var_f2 > var_f1) {
        *(f32 *)((char *)arg0 + 0x38) = var_f2 - lbl_8036B028;
        if (*(f32 *)((char *)arg0 + 0x38) < var_f1) {
            *(f32 *)((char *)arg0 + 0x38) = var_f1;
        }
    }
    var_f2 = *(f32 *)((char *)arg0 + 0x38);
    var_f1 = lbl_8036AFA0;
    if (var_f2 < var_f1) {
        *(f32 *)((char *)arg0 + 0x38) = var_f2 + lbl_8036B028;
        if (*(f32 *)((char *)arg0 + 0x38) > var_f1) {
            *(f32 *)((char *)arg0 + 0x38) = var_f1;
        }
    }
    fn_8000A258();
    fn_80009BC0(&fn_801ADD58, lbl_80368224);
    fn_8000A248();
    var_r30 = 0;
    do {
        temp_r4 = var_r30 - 1;
        temp_r4 = *(u8 *)((char *)arg0 + 0x36) + temp_r4;
        if ((temp_r4 >= 0) && (temp_r4 < *(u8 *)((char *)arg0 + 0x31)) && (*(u8 *)(lbl_802972C0 + (temp_r4 * 0xC)) == 1)) {
            fn_801AB8A8(arg0, temp_r4, lbl_8036B02C, (lbl_8036B030 * (f32)var_r30 + lbl_8036B01C) + lbl_8036B030 * *(f32 *)((char *)arg0 + 0x38));
        }
        var_r30 += 1;
    } while (var_r30 < 0xA);
    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
}
#pragma pop
void fn_801AD0B0(void *arg0) {
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    u16 **fn_8006EDD8(void *, s32);
    void *fn_8018D900(s32);
    void fn_80009F90(void *, s32, s32);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_800075D8(void);
    void fn_80007884(void);
    void fn_801ACF4C(void *);
    void fn_801AB544(void *);
    extern f32 lbl_8036AF98, lbl_8036AF9C, lbl_8036AFA0, lbl_8036B004;
    extern f32 lbl_8036B030, lbl_8036B034, lbl_8036B038, lbl_8036B03C;
    extern f32 lbl_8036B040, lbl_8036B044, lbl_8036B048, lbl_8036B04C;
    extern f32 lbl_8036B050, lbl_8036B054, lbl_8036B058, lbl_8036B05C;
    extern f32 lbl_8036B060, lbl_8036B064, lbl_8036B068, lbl_8036B06C;
    extern f32 lbl_8036B070, lbl_8036B074, lbl_8036B078, lbl_8036B07C, lbl_8036B080;

    typedef struct { u8 pad[0x50]; void *unk50; } Obj;
    u32 col2;
    u32 col5;
    u32 col7;
    u32 col8;
    u32 col0;
    u32 col1;
    u32 col3;
    u32 col4;
    u32 col6;
    Obj *self;
    u16 *tex;
    f32 width8;
    f32 height8;
    f32 heightA;
    f32 widthA;
    f32 heightD;
    f32 widthD;
    f32 heightF;
    f32 widthF;
    f32 width;
    f32 height;
    f32 f30;
    f32 f31;

    self = (Obj *)arg0;
    fn_8000A258();
    fn_80009C0C(lbl_8036AF98);
    fn_8000A248();
    tex = *fn_8006EDD8(self->unk50, 4);
    f30 = (f32)tex[0] * lbl_8036AF9C;
    f31 = (f32)tex[1] * lbl_8036AF9C;
    col0 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->unk50, 4, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B030, lbl_8036B034, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B030 + f31, lbl_8036B034 + f30, lbl_8036AFA0 + f31, lbl_8036AFA0 + f30);
    fn_800076AC(((u8 *)&col0)[0], ((u8 *)&col0)[1], ((u8 *)&col0)[2], 0xDF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C(lbl_8036AF98);
    fn_8000A248();
    tex = *fn_8006EDD8(self->unk50, 8);
    width8 = (f32)tex[0] * lbl_8036AF9C;
    height8 = (f32)tex[1] * lbl_8036AF9C;
    col1 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->unk50, 8, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B030, lbl_8036B038, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B030 + height8, lbl_8036B038 + width8, lbl_8036AFA0 + height8, lbl_8036AFA0 + width8);
    fn_800076AC(((u8 *)&col1)[0], ((u8 *)&col1)[1], ((u8 *)&col1)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    col2 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->unk50, 9, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B03C, lbl_8036B034, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B040, lbl_8036B044, lbl_8036B048, lbl_8036B004);
    fn_800076AC(((u8 *)&col2)[0], ((u8 *)&col2)[1], ((u8 *)&col2)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = *fn_8006EDD8(self->unk50, 0xA);
    widthA = (f32)tex[0] * lbl_8036AF9C;
    heightA = (f32)tex[1] * lbl_8036AF9C;
    col3 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->unk50, 0xA, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B040, lbl_8036B034, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B040 + heightA, lbl_8036B034 + widthA, lbl_8036AFA0 + heightA, lbl_8036AFA0 + widthA);
    fn_800076AC(((u8 *)&col3)[0], ((u8 *)&col3)[1], ((u8 *)&col3)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = *fn_8006EDD8(self->unk50, 0xD);
    widthD = (f32)tex[0] * lbl_8036AF9C;
    heightD = (f32)tex[1] * lbl_8036AF9C;
    col4 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->unk50, 0xD, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B04C, lbl_8036B050, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B04C + heightD, lbl_8036B050 + widthD, lbl_8036AFA0 + heightD, lbl_8036AFA0 + widthD);
    fn_800076AC(((u8 *)&col4)[0], ((u8 *)&col4)[1], ((u8 *)&col4)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    col5 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->unk50, 0xE, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B054, lbl_8036B058, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B05C, lbl_8036B060, lbl_8036B064, lbl_8036B004);
    fn_800076AC(((u8 *)&col5)[0], ((u8 *)&col5)[1], ((u8 *)&col5)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = *fn_8006EDD8(self->unk50, 0xF);
    widthF = (f32)tex[0] * lbl_8036AF9C;
    heightF = (f32)tex[1] * lbl_8036AF9C;
    col6 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->unk50, 0xF, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B05C, lbl_8036B050, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B05C + heightF, lbl_8036B050 + widthF, lbl_8036AFA0 + heightF, lbl_8036AFA0 + widthF);
    fn_800076AC(((u8 *)&col6)[0], ((u8 *)&col6)[1], ((u8 *)&col6)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    col7 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->unk50, 0xB, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B030, lbl_8036B068, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B06C, lbl_8036B070, lbl_8036B004, lbl_8036B074);
    fn_800076AC(((u8 *)&col7)[0], ((u8 *)&col7)[1], ((u8 *)&col7)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    col8 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->unk50, 0xC, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B078, lbl_8036B068, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B07C, lbl_8036B070, lbl_8036B004, lbl_8036B074);
    fn_800076AC(((u8 *)&col8)[0], ((u8 *)&col8)[1], ((u8 *)&col8)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_801ACF4C(self);
    fn_801AB544(self);
    fn_8000A258();
    fn_80009C0C(lbl_8036B080);
    fn_8000A248();
}

void fn_801AD704(void *arg0) {
    /* Draw options header decoration and the selected entry title. */
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    u16 **fn_8006EDD8(void *, s32);
    void *fn_8018D900(s32);
    void fn_80009F90(void *, s32, s32);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_800075D8(void);
    void fn_80007884(void);
    void fn_8000A174(s32, s32);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    extern f32 lbl_8036B084;
    extern f64 lbl_8036AFE0;
    extern f32 lbl_8036AF9C;
    extern f32 lbl_8036AFA0;
    extern f32 lbl_8036B088;
    extern f32 lbl_8036AFEC;
    extern f32 lbl_8036B080;
    extern f32 lbl_8036AF98;
    extern f32 lbl_8036B08C;
    extern f32 lbl_8036B090;
    typedef struct {
        u8 pad[0x3C];
        u8 selected;
        u8 pad3D[0x50 - 0x3D];
        void *texBank;
    } Obj;
    typedef struct {
        u8 pad[8];
        void *ptr;
    } Row;
    extern Row lbl_802972C0[];
    Obj *self;
    f32 h;
    f32 w;
    u16 *tex;
    u32 col0;
    u32 col1;
    u32 col2;
    f32 t;
    void *str;

    self = (Obj *)arg0;
    fn_8000A258();
    fn_80009C0C(lbl_8036B084);
    fn_8000A248();
    tex = *fn_8006EDD8(self->texBank, 0);
    h = (f32)tex[0] * lbl_8036AF9C;
    w = (f32)tex[1] * lbl_8036AF9C;
    col0 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->texBank, 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B088, lbl_8036AFEC, lbl_8036AFA0, lbl_8036AFA0);
    fn_80007818(lbl_8036B088 + w, lbl_8036AFEC + h, lbl_8036AFA0 + w, lbl_8036AFA0 + h);
    fn_800076AC(((u8 *)&col0)[0], ((u8 *)&col0)[1], ((u8 *)&col0)[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036B080);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036AF98);
    fn_8000A248();
    tex = *fn_8006EDD8(self->texBank, 1);
    h = (f32)tex[0] * lbl_8036AF9C;
    w = (f32)tex[1] * lbl_8036AF9C;
    col1 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->texBank, 1, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036AFA0, lbl_8036B08C, lbl_8036AFA0, lbl_8036AFA0);
    t = lbl_8036AFA0 + w;
    fn_80007818(t, lbl_8036B08C + h, t, lbl_8036AFA0 + h);
    fn_800076AC(((u8 *)&col1)[0], ((u8 *)&col1)[1], ((u8 *)&col1)[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    tex = *fn_8006EDD8(self->texBank, 1);
    h = (f32)tex[0] * lbl_8036AF9C;
    w = (f32)tex[1] * lbl_8036AF9C;
    col2 = *(u32 *)fn_8018D900(1);
    fn_8000A258();
    fn_80009F90(self->texBank, 1, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B090, lbl_8036B08C, lbl_8036AFA0 + w, lbl_8036AFA0);
    fn_80007818(lbl_8036B090 + w, lbl_8036B08C + h, lbl_8036AFA0, lbl_8036AFA0 + h);
    fn_800076AC(((u8 *)&col2)[0], ((u8 *)&col2)[1], ((u8 *)&col2)[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036AF98);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    str = fn_8000E0E4(lbl_802972C0[self->selected].ptr);
    fn_8001003C(0x64, 0x3D, 2, 0, 0, lbl_8036AF9C, lbl_8036AFA0, str);
    fn_8000A258();
    fn_80009C0C(lbl_8036B080);
    fn_8000A248();
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801ADA50(void *arg0) {
    void fn_8000A258(void);
    void fn_80009B8C(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A248(void);
    void fn_801AD704(void *);
    void fn_801AD0B0(void *);
    void *fn_8000E0E4(void *);
    void strcpy(void *, void *);
    void strcat(void *, void *);
    void fn_8007CB3C(void *, s32);
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_80009C0C(f32);
    void fn_8008BF68(s32, s32, s32);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    void fn_80057E64(void *, s32);
    void fn_80057AE0(void *);
    extern const f32 lbl_8036B094;
    extern const f32 lbl_8036B098;
    extern const f32 lbl_8036AFA0;
    extern const f32 lbl_8036AFFC;
    extern const f32 lbl_8036AF9C;
    extern u8 lbl_8027B838[];
    extern f64 lbl_8036AFC0;
    extern const f32 lbl_8036AFA8;
    extern const f32 lbl_8036AFAC;
    extern const f32 lbl_8036AFB0;
    extern const f32 lbl_8036AFB4;
    extern const f32 lbl_8036AFB8;
    typedef struct {
        u8 pad30[0x30];
        u8 unk30;
        u8 unk31;
        u8 pad32[0x36 - 0x32];
        u8 unk36;
        u8 pad37[0x3D - 0x37];
        u8 unk3D;
        u8 pad3E[0x40 - 0x3E];
        f32 unk40;
        s16 unk44;
        s16 unk46;
        s16 unk48;
        s16 unk4A;
        s16 unk4C;
        s16 unk4E;
        u8 pad50[0x54 - 0x50];
        void *unk54;
        void *unk58;
    } Obj;
    Obj *self;
    s32 t;
    char sp8[0x80];
    f32 f1;
    f32 a;
    f32 b;
    f32 lim;
    s16 x0, x1;

    self = (Obj *)arg0;
    if (!(self->unk30 & 1)) {
        self->unk40 += lbl_8036B094;
        if (self->unk40 >= lbl_8036B098) self->unk40 -= lbl_8036B098;
        fn_8000A258();
        fn_80009B8C(0xFF);
        fn_80009D74(lbl_8036AFA0, lbl_8036AFA0, lbl_8036AFFC, lbl_8036AF9C);
        fn_8000A248();
        fn_801AD704(self);
        fn_801AD0B0(self);
        strcpy(sp8, fn_8000E0E4(lbl_8027B838 + 0x336));
        strcat(sp8, lbl_8027B838 + 0x346);
        strcat(sp8, fn_8000E0E4(lbl_8027B838 + 0x349));
        strcat(sp8, lbl_8027B838 + 0x346);
        strcat(sp8, fn_8000E0E4(lbl_8027B838 + 0x35C));
        fn_8007CB3C(sp8, 0);
        if (self->unk3D != 0) {
            self->unk3D -= 1;
            x0 = self->unk48;
            x1 = self->unk4C;
            t = 4 - self->unk3D;
            self->unk44 = (s16)fn_800067BC(4, (f32)x0, (f32)x1, (f32)t, lbl_8036AFA8);
            x0 = self->unk4A;
            x1 = self->unk4E;
            self->unk46 = (s16)fn_800067BC(4, (f32)x0, (f32)x1, (f32)t, lbl_8036AFA8);
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036AFAC);
        fn_8000A248();
        fn_8008BF68(self->unk44 + 0x1C, self->unk46 + 3, 1);
        fn_8000A258();
        fn_80009C0C(lbl_8036AFB0);
        fn_8000A248();
        fn_8000A258();
        fn_80009C0C(lbl_8036AFB4);
        fn_8000A248();
        fn_8008AB7C(self->unk44 + 0x91, self->unk46 + 0xD, 0xE6, 0x18, 0x19, 0x4B, 1);
        fn_8000A258();
        fn_80009C0C(lbl_8036AFB8);
        fn_8000A248();
        if (self->unk36 == 0) {
            fn_80057E64(self->unk54, 0);
        } else {
            fn_80057E64(self->unk54, 1);
        }
        if (self->unk36 == (self->unk31 - 8)) {
            fn_80057E64(self->unk58, 0);
        } else {
            fn_80057E64(self->unk58, 1);
        }
        fn_80057AE0(self->unk54);
        fn_80057AE0(self->unk58);
        fn_8000A258();
        fn_80009B8C(0xFF);
        fn_8000A248();
    }
}
#pragma pop
void fn_801ADD58(s32 unused, s16 *p);
#pragma cplusplus on
extern "C" void fn_801ADD8C(void *arg0);


/* Move options focus among the main 8-slot row and the two bottom panes; play UI SE on change. */
extern "C" void fn_801ADDB8(void *opt);
#pragma push
#pragma optimization_level 4
#pragma optimization_level 3
void fn_801ADFCC(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
#pragma peephole reset
extern "C" void fn_801AE154(void *arg0);
#pragma cplusplus reset
void fn_801AE1B0(void *arg0, void *arg1);


s32 fn_801AE24C(void *arg0);


void *fn_801AE264(void *arg0, s16 arg1);


void fn_801AE2D0(void);
#include "common.h"
extern u16 lbl_80367218;
