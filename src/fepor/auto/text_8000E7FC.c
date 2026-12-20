// Segment 0x8000e7fc-0x80010770 of fepor unit text_8000D910 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_8000D598.c (tools/cut_fepor.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
struct TextWidthFontInterface {
    virtual s32 v0() = 0;
    virtual s32 v1() = 0;
    virtual s32 v2() = 0;
    virtual s32 v3() = 0;
    virtual s32 v4() = 0;
    virtual s32 v5() = 0;
    virtual s32 v6() = 0;
    virtual s32 v7() = 0;
    virtual s32 v8() = 0;
    virtual s32 v9() = 0;
    virtual s32 v10() = 0;
    virtual s32 v11() = 0;
    virtual s32 v12() = 0;
    virtual s32 v13() = 0;
};
#pragma cplusplus reset

typedef struct { u8 r, g, b, a; } TextColor;
#pragma cplusplus on
struct TextIconInterface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(s32, u8 *, f32, f32, f32);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual s32 v13();
};
#pragma cplusplus reset

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
} Struct_8000B090;

extern s32 lbl_802AEE20[5]; // array of 5 pointers
static inline s32 Text_FindFontIndex(u32 *p, u32 result) {
    s32 i;
    for(i=0;i<5;i++,p++) {
        if(*p==result) return i;
    }
    return -1;
}
extern f64 lbl_80368C28;    // global float constant
extern u16 jumptable_80283AE8[];

extern f64 lbl_80368C28;

extern u16 lbl_80367140;

extern void *(*lbl_80366DA0)(s32);
extern f32 lbl_80368B94, lbl_80368BB8, lbl_80368B98;
extern u32 lbl_802ADAFC[9];

extern void *fn_8000A738(void *, s32);
extern void fn_8000B5F0(void *);
extern void fn_8000B70C(void *);

typedef struct HashKey {
    u32 h1;
    u32 h2;
} HashKey;

extern struct UnkStruct_802AEE80 gUnk_802AEE80;

extern s32 gUnknown_0x80369C84;
extern s32 gUnknown_0x80369C88;

s32 fn_8000D598(s8 *arg0);
#pragma push
#pragma use_lmw_stmw on
#pragma peephole on
void fn_8000D5C8(void);
#pragma pop
void fn_8000D864(s32 arg0, char *arg1);


void *fn_8000D8BC(s32 arg0, char *arg1);
#pragma opt_common_subs off
u8 *fn_8000D910(u8 *arg0, u8 arg1);
#pragma optimization_level reset
#pragma push
#pragma global_optimizer off
u8 *fn_8000E0E4(u8 *arg0);
#pragma pop
#pragma global_optimizer on
#if TARGET_PC
void fn_8000E7FC(f32 f0, f32 ypos, f32 zpos, f32 f3, f32 f4, s16 w, s16 h, s32 alpha, s32 c0_, s32 c1_, s32 str_);
#else
void fn_8000E7FC(f32 f0, f32 ypos, f32 zpos, f32 f3, f32 f4, s16 w, s16 h, s32 alpha, TextColor c0, TextColor c1, u8 *str);
#endif
#pragma push
#pragma use_lmw_stmw on
void fn_8000E394(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma pop

static inline s32 Text_SetFont(s32 id) {
    s32 fn_8010494C(s32);
    u32 result;
    if (id == -1) id = 0;
    result = (u32)fn_8010494C(lbl_802AEE20[id]);
    return Text_FindFontIndex((u32 *)lbl_802AEE20, result);
}
static inline s32 Text_ReadHex(u8 **ps, u8 count) {
    u8 *digits;
    s16 shift, digi;
    s32 val;
    s32 c;
    u8 n;
    digits = (u8 *)__alloca(8);
    n = 0;
    while (n < count) {
        c = (s8)*(*ps)++;
        if (c >= '0' && c <= '9') digits[n] = (u8)(c - '0');
        else if (c >= 'a' && c <= 'f') digits[n] = (u8)(c - 0x57);
        else if (c >= 'A' && c <= 'F') digits[n] = (u8)(c - 0x37);
        n += 1;
    }
    val = 0; digi = count - 1; shift = 0;
    while (digi >= 0) { val += digits[digi] << shift; digi -= 1; shift += 4; }
    return val;
}
#pragma push
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8000E50C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma push
#pragma use_lmw_stmw on
void fn_8000E684(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma pop
u8 *fn_801047D0(void);
void *fn_801047DC(u8 *);
u8 *fn_801049E0(u8 *, s32 *, s32 *, s32 *, s32 *, s32 *, u8, u8, f32);
void PSMTXScale(void *, f32, f32, f32);
void GXLoadTexMtxImm(void *, s32, s32);
void GXInitTexObj(void *, s32, u16, u16, u16, u32, u32, u32);
void GXLoadTexObj(void *, u32);
void GXBegin(u32, u32, u32);
u8 *fn_8018D900(s32);
extern struct TextIconInterface *lbl_80367168;
extern f32 lbl_80368BDC;
extern u32 lbl_80368BD8;
extern f32 lbl_802838E8[];
extern TextColor lbl_80367174;
u8 *fn_80104BF4(u8 *,s32 *,s32 *,s32 *,s32 *);
s32 GXGetTexObjMinFilt(void *);
void GXInitTexObjFilter(void *,s32,s32);
extern f32 lbl_80368BEC,lbl_80368BF0,lbl_80368BF8;
s32 fn_80104E40(void);
extern s8 lbl_80367178;
extern f64 lbl_80368C00,lbl_80368C08,lbl_80368C10,lbl_80368C18;
f64 cos(f64);
f64 sin(f64);
#pragma cplusplus on
#if TARGET_PC
/* MWCC passes the TextColor structs by reference; the callers (fn_8000E394, fn_8000E50C,
   fn_8000E684) pass them and the string as s32 game addresses: convert once (also saves a fault
   rebase per glyph, the second-hottest rebase site in menus) */
extern "C" void fn_8000E7FC(f32 f0, f32 ypos, f32 zpos, f32 f3, f32 f4, s16 w, s16 h, s32 alpha, s32 c0_, s32 c1_, s32 str_)
#else
extern "C" void fn_8000E7FC(f32 f0, f32 ypos, f32 zpos, f32 f3, f32 f4, s16 w, s16 h, s32 alpha, TextColor c0, TextColor c1, u8 *str)
#endif
{
#if TARGET_PC
    TextColor c0 = *(TextColor *)fe9_i2p((u32)c0_);
    TextColor c1 = *(TextColor *)fe9_i2p((u32)c1_);
    u8 *str = (u8 *)fe9_i2p((u32)str_);
#endif
    u8 *font;
    f32 originX;
    u8 textureDirty;
    u8 color[4];
    u8 modulated[4];
    TextColor upper;
    f32 gh;
    s32 alpha_scaled;
    u8 saved1;
    TextColor lower;
    s32 sp18;
    s32 code;
    s32 glyphHeight;
    TextIconInterface *iface;
    s32 sp14;
    f32 top;
    f32 scale;
    u8 opacity;
    f32 fpad1;
    f32 xpos;
    f32 fadv;
    u32 lastTexture;
    u8 saved0;
    f32 fw;
    void *glyph;
    f32 sx;
    f32 gw;
    s32 sp10;
    bool flg_w;
    u8 cc;
    bool flg_h;
    f32 uw;
    s32 ch;
    s32 spC;
    f32 scale2;
    f32 matrix[3][4];
    f32 t1;
    f32 shearTop;
    f32 t0;
    f32 left;
    f32 originY;
    f32 fh;
    f32 vh;
    f32 shearBottom;
    u8 saved2;
    s32 ctr;
    f32 shear;
    f32 sy;
    u32 sp1C[8];
    f32 *mtxbase;
    u8 saveAlpha;

    font = fn_801047D0();
    fpad1 = f4;
    scale = lbl_80368BDC;
    scale2 = scale;
    flg_w = (w != 0);
    flg_h = (h != 0);
    *(u32 *)color = lbl_80368BD8;
    lastTexture=0;
    if (flg_w == 0) {
        w = 0x200;
    }
    if (flg_h == 0) {
        h = 0x100;
    }
    iface = lbl_80367168;
    if (iface != 0) {
        iface->v3();
        iface->v4();
    }
    PSMTXScale(matrix, lbl_80368BDC / (f32)*(u16 *)(font + 0x1e),
        lbl_80368BDC / (f32)*(u16 *)(font + 0x20), lbl_80368BDC);
    GXLoadTexMtxImm(matrix, 0x1e, 1);
    opacity=(u8)alpha;
    alpha_scaled = (opacity * 0xff) >> 7;
    mtxbase = lbl_802838E8;
    xpos = f0;
    ctr = -1;
    while ((s8)(cc = *str) != 0) {
        ctr = -1;
        if ((s8)cc == '#') {
            ch = (s8)str[1];
            str += 2;
            code = ch - '#';
            {
                switch (code) {
                case 32: { s32 val;

                    saved0 = color[0];
                    saved1 = color[1];
                    saved2 = color[2];
                    saveAlpha = color[3];
                                        val = Text_ReadHex(&str, 2);
                    {
                        u8 *cp = fn_8018D900((u8)val);
                        color[0] = cp[0]; color[1] = cp[1];
                        color[2] = cp[2]; color[3] = cp[3];
                    }
                    continue;
}
case 47: { s32 val;

                                        val = Text_ReadHex(&str, 2);
color[0]=(u8)val;continue;
}
case 36: { s32 val;

                                        val = Text_ReadHex(&str, 2);
color[1]=(u8)val;continue;
}
case 31: { s32 val;

                                        val = Text_ReadHex(&str, 2);
color[2]=(u8)val;continue;
}
case 30: { s32 val;

                                        val = Text_ReadHex(&str, 2);
color[3]=(u8)val;continue;
}
case 64:color[0]=saved0;color[1]=saved1;color[2]=saved2;color[3]=saveAlpha;continue;
case 48: { s32 val;

                                        val = Text_ReadHex(&str, 2);
scale=(f32)(u32)val*(0.015625f);scale2=scale;continue;
}
case 80:scale=lbl_80368BDC;scale2=scale;continue;
case 53: { s32 val;

                                        val = Text_ReadHex(&str, 2);
scale2=(f32)(u32)val*(0.015625f);continue;
}
case 85:scale2=lbl_80368BDC;continue;
case 54: { s32 val;

                                        val = Text_ReadHex(&str, 2);
scale=(f32)(u32)val*(0.015625f);continue;
}
case 86:scale=lbl_80368BDC;continue;
case 38: { s32 val;

                                        val = Text_ReadHex(&str, 2);
fpad1=(f32)(u32)val*(0.0625f);continue;
}
case 70:fpad1=(0.0f);continue;
case 34:flg_w=1;continue;
case 66:flg_w=0;continue;
case 44:flg_h=1;continue;
case 76:flg_h=0;continue;
case 33:{u8 *cp=fn_8018D900(1);
scale=lbl_80368BDC;scale2=scale;flg_w=0;flg_h=0;
color[0]=cp[0];color[1]=cp[1];color[2]=cp[2];color[3]=cp[3];
fpad1=(0.0f);continue;}
case 0: str--; break;
case 45: { s32 val;

                                        val = Text_ReadHex(&str, 3);
ctr=val;break;
}
case 35: { s32 val;

                                        val = Text_ReadHex(&str, 2);
Text_SetFont(val);
font=fn_801047D0();
PSMTXScale(matrix,lbl_80368BDC/(f32)*(u16 *)(font+0x1e),lbl_80368BDC/(f32)*(u16 *)(font+0x20),lbl_80368BDC);
GXLoadTexMtxImm(matrix,0x1e,1);
continue;
}
default:break;
}
}
}
        modulated[0]=(u8)((color[0]*opacity)>>7);
        modulated[1]=(u8)((color[1]*opacity)>>7);
        modulated[2]=(u8)((color[2]*opacity)>>7);
        lbl_80367174.r=(u8)(s32)((f32)(modulated[0]*c0.r)*(0.003921569f));
        lbl_80367174.g=(u8)(s32)((f32)(modulated[1]*c0.g)*(0.003921569f));
        lbl_80367174.b=(u8)(s32)((f32)(modulated[2]*c0.b)*(0.003921569f));
        lbl_80367174.a=(u8)(s32)((f32)(color[3]*c0.a)*(0.003921569f));
        upper=lbl_80367174;
        modulated[3]=color[3];
        lbl_80367174.r=(u8)(s32)((f32)(modulated[0]*c1.r)*(0.003921569f));
        lbl_80367174.g=(u8)(s32)((f32)(modulated[1]*c1.g)*(0.003921569f));
        lbl_80367174.b=(u8)(s32)((f32)(modulated[2]*c1.b)*(0.003921569f));
        lbl_80367174.a=(u8)(s32)((f32)(modulated[3]*c1.a)*(0.003921569f));
        lower=lbl_80367174;
        sx=scale*f3;
        sy=scale2*f3;
        if(ctr>=0) {
            f32 iconY;
            iface->v1();
            {
                f32 lineH = sy * (f32)fn_80104E40();
                iconY = ypos + (0.5f) * (lineH - (24.0f));
            }
            modulated[0]=modulated[1]=modulated[2]=(u8)alpha_scaled;
            modulated[3]=(u8)((upper.a+lower.a+1)>>1);
            iface->v5(ctr,modulated,xpos,iconY,zpos);
            iface->v2();
            fadv=(f32)iface->v13();
        } else {
        glyph=fn_801047DC(str);
        textureDirty=0;
        gw=(f32)*((u8 *)glyph+8); glyphHeight=*((u8 *)glyph+9); gh=(f32)glyphHeight;
        originX=(f32)*(s8 *)((u8 *)glyph+10);
        originY=(f32)*(s8 *)((u8 *)glyph+11);
        left=xpos+originX*sx;
        top=ypos+(f32)*(u16 *)(font+8)*sy-originY*sy;
        shear=fpad1*sx;
        shearTop=shear*((f32)*(s8 *)((u8 *)glyph+11)/(f32)*(u16 *)(font+8));
        shearBottom=shear*((f32)(*(s8 *)((u8 *)glyph+11)-glyphHeight)/(f32)*(u16 *)(font+8));
        fw=(f32)gw*sx; fh=(f32)gh*sy;
        str=fn_80104BF4(str,&sp18,&sp14,&sp10,&spC);
        t0=(f32)sp14; t1=(f32)sp10;
        uw=t0+(f32)gw; vh=t1+(f32)gh;
        fadv=(f32)spC*sx;
        if(lastTexture!=(u32)sp18) {
            GXInitTexObj(sp1C,sp18,*(u16 *)(font+0x1e),*(u16 *)(font+0x20),*(u16 *)(font+0x18),0,0,0);
            lastTexture=(u32)sp18;
            textureDirty=1;
        }
        if(lbl_80368BDC==sx && lbl_80368BDC==sy) {
            if(GXGetTexObjMinFilt(sp1C)!=0) {
                GXInitTexObjFilter(sp1C,0,0);
                textureDirty=1;
            }
        } else if(GXGetTexObjMinFilt(sp1C)!=1) {
            GXInitTexObjFilter(sp1C,1,1);
            textureDirty=1;
        }
        if(textureDirty)GXLoadTexObj(sp1C,0);
        if(flg_w) {
            f32 shadow=(f32)w*lbl_80368BF8;
            f32 shadowX=shadow*sx;
            f32 shadowY=shadow*sy;
            GXBegin(0x80,0,4);
        *(volatile f32 *)0xCC008000=shadowX+left+shearTop;
        *(volatile f32 *)0xCC008000=top+shadowY;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=(u8)(s32)((0.5f)*(f32)upper.a);
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=shadowX+left+shearTop+fw;
        *(volatile f32 *)0xCC008000=top+shadowY;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=(u8)(s32)((0.5f)*(f32)upper.a);
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=shadowX+left+shearBottom+fw;
        *(volatile f32 *)0xCC008000=top+shadowY+fh;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=(u8)(s32)((0.5f)*(f32)lower.a);
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=vh;
        *(volatile f32 *)0xCC008000=shadowX+left+shearBottom;
        *(volatile f32 *)0xCC008000=top+shadowY+fh;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=(u8)(s32)((0.5f)*(f32)lower.a);
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=vh;
        GXBegin(0x80,0,4);
        *(volatile f32 *)0xCC008000=left+shearTop;
        *(volatile f32 *)0xCC008000=top;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=upper.r;
        *(volatile u8 *)0xCC008000=upper.g;
        *(volatile u8 *)0xCC008000=upper.b;
        *(volatile u8 *)0xCC008000=upper.a;
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=left+shearTop+fw;
        *(volatile f32 *)0xCC008000=top;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=upper.r;
        *(volatile u8 *)0xCC008000=upper.g;
        *(volatile u8 *)0xCC008000=upper.b;
        *(volatile u8 *)0xCC008000=upper.a;
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=left+shearBottom+fw;
        *(volatile f32 *)0xCC008000=top+fh;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=lower.r;
        *(volatile u8 *)0xCC008000=lower.g;
        *(volatile u8 *)0xCC008000=lower.b;
        *(volatile u8 *)0xCC008000=lower.a;
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=vh;
        *(volatile f32 *)0xCC008000=left+shearBottom;
        *(volatile f32 *)0xCC008000=top+fh;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=lower.r;
        *(volatile u8 *)0xCC008000=lower.g;
        *(volatile u8 *)0xCC008000=lower.b;
        *(volatile u8 *)0xCC008000=lower.a;
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=vh;
        } else if(flg_h) {
          s32 n;
          f32 *offsets;
          f32 radius,ox,oy;
          f32 xTL,xBL,yB,xTR,xBR;
          if(!lbl_80367178) {
mtxbase[12]=(f32)cos((0.7853981852531433));
mtxbase[13]=(f32)sin((0.7853981852531433));
mtxbase[15]=(f32)cos((2.356194496154785));
mtxbase[16]=(f32)sin((2.356194496154785));
mtxbase[18]=(f32)cos((3.9269909858703613));
mtxbase[19]=(f32)sin((3.9269909858703613));
mtxbase[21]=(f32)cos((5.4977874755859375));
mtxbase[22]=(f32)sin((5.4977874755859375));
lbl_80367178=1;
}
radius=(f32)h*(0.00390625f);
GXBegin(0x80,0,0x20);
xTL=left+shearTop;xBL=left+shearBottom;yB=top+fh;xTR=xTL+fw;xBR=xBL+fw;
for(n=0,offsets=(f32 *)lbl_802838E8;n<8;n++,offsets+=3) {
ox=radius*offsets[0];oy=radius*offsets[1];
        *(volatile f32 *)0xCC008000=xTL+ox;
        *(volatile f32 *)0xCC008000=top+oy;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=upper.a;
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=xTR+ox;
        *(volatile f32 *)0xCC008000=top+oy;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=upper.a;
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=xBR+ox;
        *(volatile f32 *)0xCC008000=yB+oy;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=lower.a;
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=vh;
        *(volatile f32 *)0xCC008000=xBL+ox;
        *(volatile f32 *)0xCC008000=yB+oy;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=0;
        *(volatile u8 *)0xCC008000=lower.a;
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=vh;
}
        GXBegin(0x80,0,4);
        *(volatile f32 *)0xCC008000=xTL;
        *(volatile f32 *)0xCC008000=top;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=upper.r;
        *(volatile u8 *)0xCC008000=upper.g;
        *(volatile u8 *)0xCC008000=upper.b;
        *(volatile u8 *)0xCC008000=upper.a;
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=xTR;
        *(volatile f32 *)0xCC008000=top;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=upper.r;
        *(volatile u8 *)0xCC008000=upper.g;
        *(volatile u8 *)0xCC008000=upper.b;
        *(volatile u8 *)0xCC008000=upper.a;
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=xBR;
        *(volatile f32 *)0xCC008000=yB;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=lower.r;
        *(volatile u8 *)0xCC008000=lower.g;
        *(volatile u8 *)0xCC008000=lower.b;
        *(volatile u8 *)0xCC008000=lower.a;
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=vh;
        *(volatile f32 *)0xCC008000=xBL;
        *(volatile f32 *)0xCC008000=yB;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=lower.r;
        *(volatile u8 *)0xCC008000=lower.g;
        *(volatile u8 *)0xCC008000=lower.b;
        *(volatile u8 *)0xCC008000=lower.a;
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=vh;
} else {
        GXBegin(0x80,0,4);
        *(volatile f32 *)0xCC008000=left+shearTop;
        *(volatile f32 *)0xCC008000=top;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=upper.r;
        *(volatile u8 *)0xCC008000=upper.g;
        *(volatile u8 *)0xCC008000=upper.b;
        *(volatile u8 *)0xCC008000=upper.a;
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=left+shearTop+fw;
        *(volatile f32 *)0xCC008000=top;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=upper.r;
        *(volatile u8 *)0xCC008000=upper.g;
        *(volatile u8 *)0xCC008000=upper.b;
        *(volatile u8 *)0xCC008000=upper.a;
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=t1;
        *(volatile f32 *)0xCC008000=left+shearBottom+fw;
        *(volatile f32 *)0xCC008000=top+fh;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=lower.r;
        *(volatile u8 *)0xCC008000=lower.g;
        *(volatile u8 *)0xCC008000=lower.b;
        *(volatile u8 *)0xCC008000=lower.a;
        *(volatile f32 *)0xCC008000=uw;
        *(volatile f32 *)0xCC008000=vh;
        *(volatile f32 *)0xCC008000=left+shearBottom;
        *(volatile f32 *)0xCC008000=top+fh;
        *(volatile f32 *)0xCC008000=zpos;
        *(volatile u8 *)0xCC008000=lower.r;
        *(volatile u8 *)0xCC008000=lower.g;
        *(volatile u8 *)0xCC008000=lower.b;
        *(volatile u8 *)0xCC008000=lower.a;
        *(volatile f32 *)0xCC008000=t0;
        *(volatile f32 *)0xCC008000=vh;
}
        }
        xpos+=fadv;
    }
}
#pragma cplusplus reset
#pragma global_optimizer reset
void fn_8001003C(s16 x, s16 y, u8 color, u8 mode, u8 flags, f32 scale, f32 angle, const char *fmt, ...) {
#pragma push
#pragma use_lmw_stmw on
 void fn_80007858(f32, f32);
 u32 *fn_8018D900(u8);
 void fn_8000727C(f32);
 void fn_80007268(f32);
 void fn_80007220(u8,f32);
 void fn_800071D8(u8,f32);
 extern f32 lbl_80368C30, lbl_80368BDC;
 char text[256];
 struct { unsigned char gpr, fpr; unsigned char reserved[2]; void *input_arg_area; void *reg_save_area; } args[1];
 u32 packed;
#if TARGET_PC
 {
  /* host: a real va_list (MWCC's va_info block is PowerPC-specific) */
  int vsnprintf(char *, unsigned long, const char *, __builtin_va_list);
  __builtin_va_list ap;
  (void)args;
  __builtin_va_start(ap, fmt);
  vsnprintf(text, sizeof text, fmt, ap);
  __builtin_va_end(ap);
 }
#else
 __builtin_va_info(args);
 vsprintf(text, fmt, args);
#endif
 fn_80007898(6);
 fn_80007858((f32)x, (f32)y);
 packed = *fn_8018D900(color);
 fn_80007668(&packed);
 fn_8000727C(scale);
 fn_80007268(angle);
 fn_80007220(mode,(2.0f));
 fn_800071D8(flags,lbl_80368BDC);
 fn_80007124(text);
 fn_80007884();
#pragma pop
}

void fn_8001019C(s32 x, s32 y, s32 color, const char *fmt, ...) {
 void fn_80007858(f32, f32);
 u32 *fn_8018D900(s32);
 char text[256];
 struct { unsigned char gpr, fpr; unsigned char reserved[2]; void *input_arg_area; void *reg_save_area; } args[1];
 u32 packed;
#if TARGET_PC
 {
  /* host: a real va_list (MWCC's va_info block is PowerPC-specific) */
  int vsnprintf(char *, unsigned long, const char *, __builtin_va_list);
  __builtin_va_list ap;
  (void)args;
  __builtin_va_start(ap, fmt);
  vsnprintf(text, sizeof text, fmt, ap);
  __builtin_va_end(ap);
 }
#else
 __builtin_va_info(args);
 vsprintf(text, fmt, args);
#endif
 fn_80007898(6);
 fn_80007858((f32)(s16)x, (f32)(s16)y);
 packed = *fn_8018D900(color);
 fn_80007668(&packed);
 fn_80007124(text);
 fn_80007884();
}

s32 fn_800102BC(s32 arg0, f32 arg1) {
    s32 fn_8010494C(s32);
    s32 fn_80104E40(void);
    s32 index, value;
    u32 *table;
    u32 result;
    if (arg0 == -1) arg0 = 0;
    result = (u32)fn_8010494C(lbl_802AEE20[arg0]);
    table = (u32 *)lbl_802AEE20;
    index = Text_FindFontIndex(table, result);
    value = (s32)(arg1 * (f32)fn_80104E40());
    if (index == -1) index = 0;
    result = (u32)fn_8010494C(lbl_802AEE20[index]);
    Text_FindFontIndex(table, result);
    return value;
}

s32 fn_80010428(s32 arg0,s32 arg1,f32 arg2) {
    s32 fn_8010494C(s32);
    s32 fn_80104FC4(s32);
    s32 index, value;
    u32 *table;
    u32 result;
    if(arg1==-1) arg1=0;
    result=(u32)fn_8010494C(lbl_802AEE20[arg1]);
    table=(u32 *)lbl_802AEE20;
    index=Text_FindFontIndex(table,result);
    value=(s32)(arg2*(f32)fn_80104FC4(arg0));
    if(index==-1) index=0;
    result=(u32)fn_8010494C(lbl_802AEE20[index]);
    Text_FindFontIndex(table,result);
    return value;
}

#pragma global_optimizer off
s32 fn_8001059C(s32 arg0,s32 arg1,f32 arg2) {
    s32 fn_8010494C(s32);
    s32 fn_80104E68(s32);
    s32 index, value;
    u32 *table;
    u32 result;
    if(arg1==-1) arg1=0;
    result=(u32)fn_8010494C(lbl_802AEE20[arg1]);
    table=(u32 *)lbl_802AEE20;
    index=Text_FindFontIndex(table,result);
    value=(s32)(arg2*(f32)fn_80104E68(arg0));
    if(index==-1) index=0;
    result=(u32)fn_8010494C(lbl_802AEE20[index]);
    Text_FindFontIndex(table,result);
    return value;
}
#pragma global_optimizer reset
s32 fn_80010710(const char *arg0)
{
  s32 value;
  if (arg0[0] != '#')
  {
    return 0;
  }
  value = (s8) arg0[1];
  switch (value)
  {
    case 'A':

    case 'B':

    case 'C':

    case 'F':

    case 'G':

    case 'I':

    case 'R':

    case 'S':

    case 'X':

    case 'Y':
      return 4;

    case 'P':
      return 5;

    case '#':

    case 'D':

    case 'c':

    case 'e':

    case 'i':

    case 'o':

    case 's':

    case 'x':

    case 'y':
      return 2;

    default:
      return -1;

  }

}

extern f32 lbl_80368BDC;
extern f64 lbl_80368C20;
