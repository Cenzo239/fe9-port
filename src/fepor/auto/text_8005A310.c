// Segment 0x8005a310-0x8005ac24 of fepor unit text_8005A2A8 (tools/carve.py).
/* Functions from 0x8005A2A8 to 0x8005ADE4, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TIME OSGetTime
#endif

s32 fn_8005A2A8(void);


s32 fn_8005A2B0(void);


s32 fn_8005A2B8(void);


s32 fn_8005A2C0(void);


s32 fn_8005A2C8(void);


s32 fn_8005A2D0(void);


s32 fn_8005A2D8(void);


s32 fn_8005A2E0(void);


s32 fn_8005A2E8(void);


s32 fn_8005A2F0(void);


s32 fn_8005A2F8(void);


s32 fn_8005A300(void);


s32 fn_8005A308(void);


s32 fn_8005A310(void *arg0, u8 arg1, u8 arg2) {
    switch (arg1) {
    case 0:
    case 8:
        return 0x10;
    case 1:
        return 0x11;
    case 2:
        return 0x12;
    case 3:
        return 0x13;
    case 4:
        return 0x15;
    case 5:
        return 0x17;
    case 6:
        return 0x16;
    case 7:
        return arg2 ? 0x18 : 0x14;
    }
    return 0;
}

void fn_8005A388(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 x, f32 y, f32 z) {
void fn_8000A258(void);
void fn_8000A174(void*,s32);
void fn_8000A248(void);
void fn_80007898(s32);
void fn_8000770C(f32,f32,f32,f32,f32,f32);
void fn_80007884(void);
extern f32 lbl_80369184,lbl_80369188;
void fn_80009D74(f32,f32,f32,f32);
void fn_800076AC(s32,s32,s32,s32);
#pragma cplusplus on
struct Obj {
u8 pad[0x44];
virtual void v0()=0;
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
virtual s32 v12()=0;
virtual void v13()=0;
virtual s32 v14()=0;
virtual s32 v15()=0;
};
s32 w, cols;
s32 offset;
f32 height,u,v;
if(arg3) {
fn_8000A258();
fn_80009D74(x,y,z,lbl_80369184);
fn_8000A174((u8*)arg0+4,arg2);
fn_8000A248();
w=((Obj*)arg0)->v14();
cols=((Obj*)arg0)->v12();
offset=(arg3-1)%cols;
u=(f32)(offset*w);
w=((Obj*)arg0)->v15();
cols=((Obj*)arg0)->v12();
offset=(arg3-1)/cols;
v=(f32)(offset*w);
fn_80007898(1);
height=(f32)((Obj*)arg0)->v15();
w=((Obj*)arg0)->v14();
fn_8000770C(lbl_80369188,lbl_80369188,u,v,(f32)w,height);
fn_800076AC(255,255,255,arg1);
fn_80007884();
}
#pragma cplusplus reset
}

void fn_8005A584(void *arg0,s32 arg1,s32 arg2,f32 x,f32 y) {
void fn_80007698(s32);
void fn_8000A258(void);
void fn_8000A174(void *,s32);
void fn_8000A03C(void *,void *,s32,s32);
void fn_8000A248(void);
void fn_80007898(s32);
void fn_8000770C(f32,f32,f32,f32,f32,f32);
void fn_80007884(void);
#pragma cplusplus on
struct Obj {
u8 pad[0x44];
virtual void v0()=0;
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
virtual s32 v12()=0;
virtual void v13()=0;
virtual s32 v14()=0;
virtual s32 v15()=0;
};
s32 w,cols;
s32 offset;
f32 height,u,v;
if(arg2) {
fn_8000A258();
if(((u8 *)arg0)[0x40]) fn_8000A03C((u8 *)arg0+4,(u8 *)arg0+0x24,0,0x11);
else fn_8000A174((u8 *)arg0+4,0x11);
fn_8000A248();
w=((Obj *)arg0)->v14();
cols=((Obj *)arg0)->v12();
offset=(arg2-1)%cols;
u=(f32)(offset*w);
w=((Obj *)arg0)->v15();
cols=((Obj *)arg0)->v12();
offset=(arg2-1)/cols;
v=(f32)(offset*w);
fn_80007898(1);
height=(f32)((Obj *)arg0)->v15();
w=((Obj *)arg0)->v14();
fn_8000770C(x,y,u,v,(f32)w,height);
fn_80007698(arg1);
fn_80007884();
}
#pragma cplusplus reset
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void DCFlushRange(void *, u32);
extern "C" void fn_8000770C(f32, f32, f32, f32, f32, f32);
extern "C" void fn_80007884(void);
extern "C" void fn_80007898(s32);
extern "C" void fn_8000A03C(void *, void *, s32, s32);
extern "C" void fn_8000A174(void *, s32);
extern "C" void fn_8000A248(void);
extern "C" void fn_8000A258(void);
extern "C" s32 GXGetTlutObjData(void *);
extern "C" u32 GXGetTlutObjNumEntries(void *);
extern "C" void *memcpy(void *, const void *, u32);
static inline u16 NumEntries(void *t) { return GXGetTlutObjNumEntries(t); }
static inline s32 NumEntries32(void *t) { return GXGetTlutObjNumEntries(t); }
extern "C" void fn_8005A79C(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    struct Obj {
        u8 pad[0x44];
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
        virtual s32 v12() = 0;
        virtual void v13() = 0;
        virtual s32 v14() = 0;
        virtual s32 v15() = 0;
    };
    s32 nbytes;
    u8 *color;
    s32 a3;
    s32 a2;
    s32 a1;
    u16 count;
    u32 off;
    s32 src;
    u8 *srcPtr;
    u16 pix;
    u16 r, g, b;
    f32 fx, fy, fw;

    a3 = arg3;
    a1 = arg1;
    a2 = arg2;
    color = arg4;
    if (a3 != 0) {
        fn_8000A258();
        if (((u8 *)arg0)[0x40] != 0) {
            if (color[0] == 0 && color[1] == 0 && color[2] == 0) {
                fn_8000A03C((u8 *)arg0 + 4, (u8 *)arg0 + 0x24, 0, 0x11);
            } else {
                src = GXGetTlutObjData((u8 *)arg0 + 0x24);
                count = GXGetTlutObjNumEntries((u8 *)arg0 + 0x24);
#if TARGET_PC
                /* the host GXGetTlutObjData returns the virtual address (the SDK: physical) */
                srcPtr = (u8 *)fe9_p32((u32)src);
#else
                srcPtr = (u8 *)((u32)src + 0x80000000);
#endif
                nbytes = count << 1;
                memcpy(*(void **)((u8 *)arg0 + 0x3C), srcPtr, nbytes);
                { s32 i; for (i = 0; i < count; i++) {
                    u16 *pal = *(u16 **)((u8 *)arg0 + 0x3C);
#if TARGET_PC
                    pix = (u16)(pal[i] << 8 | pal[i] >> 8);   /* the palette is GX data: big-endian */
#else
                    pix = pal[i];
#endif
                    if (pix & 0x8000) {
                        r = (pix & 0x7C00) >> 10;
                        g = (pix & 0x3E0) >> 5;
                        b = pix & 0x1F;
                        r = (u16)(r + (color[0] >> 3));
                        if (r > 0x1F) {
                            r = 0x1F;
                        }
                        g = (u16)(g + (color[1] >> 3));
                        if (g > 0x1F) {
                            g = 0x1F;
                        }
                        b = (u16)(b + (color[2] >> 3));
                        if (b > 0x1F) {
                            b = 0x1F;
                        }
#if TARGET_PC
                        { u16 v = (u16)(0x8000 | (r << 10) | (g << 5) | b); pal[i] = (u16)(v << 8 | v >> 8); }
#else
                        pal[i] = (u16)(0x8000 | (r << 10) | (g << 5) | b);
#endif
                    }
                } }
                DCFlushRange(*(void **)((u8 *)arg0 + 0x3C), nbytes);
                fn_8000A03C((u8 *)arg0 + 4, (u8 *)arg0 + 0x30, 0, 0x11);
            }
        } else {
            fn_8000A174((u8 *)arg0 + 4, 0x11);
        }
        fn_8000A248();
        fx = (f32)(((a3 - 1) % (((Obj *)arg0)->v12())) * (((Obj *)arg0)->v14()));
        fy = (f32)(((a3 - 1) / (((Obj *)arg0)->v12())) * (((Obj *)arg0)->v15()));
        fn_80007898(1);
        fn_8000770C((f32)a1, (f32)a2, fx, fy, (f32)(((Obj *)arg0)->v14()), (f32)((Obj *)arg0)->v15());
        fn_80007884();
    }
}

struct Color { u32 bits; };
extern s32 lbl_80369180;
static inline Color PulseColor_8005AABC(s32 level) { Color color; color=*(Color *)&lbl_80369180;
((u8 *)&color)[0]=level;
((u8 *)&color)[1]=level;
((u8 *)&color)[2]=level; return color; }
extern "C" void fn_8005AABC(void *arg0,s32 arg1,s32 arg2,s32 arg3,u8 arg4) {
extern s32 lbl_80369180;
extern f32 lbl_80369188,lbl_80369198,lbl_8036919C;
long long OSGetTime(void);
f32 fn_800067BC(s32,f32,f32,f32,f32);
struct Obj {
u8 pad[0x44];
virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3(s32,s32,s32)=0;
virtual void v4()=0;
#if TARGET_PC /* MWCC passes the Color as the address of a copy; fn_8005A79C reads it through a pointer */
virtual void v5(s32,s32,s32,const Color *)=0;
#else
virtual void v5(s32,s32,s32,Color)=0;
#endif
};
u32 time;
s32 level;
if(!arg4) {
((Obj *)arg0)->v3(arg1,arg2,arg3);
return;
}
time=(u32)(CALM_TIME()/((*(u32 *)0x800000F8>>2)/1000))%600;
if(time<300) level=(s32)fn_800067BC(0,lbl_80369188,lbl_80369198,(f32)time,lbl_8036919C);
else level=(s32)fn_800067BC(0,lbl_80369198,lbl_80369188,(f32)(time-300),lbl_8036919C);
#if TARGET_PC
{ Color c = PulseColor_8005AABC(level); ((Obj *)arg0)->v5(arg1,arg2,arg3,&c); }
#else
((Obj *)arg0)->v5(arg1,arg2,arg3,PulseColor_8005AABC(level));
#endif
}

#pragma cplusplus reset
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8005AC24(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus reset
void fn_8005AC5C(u32 *arg0);


extern s32 D_800F1340;
extern s32 D_800F1344;
extern s32 D_800F1348;
extern s32 D_800F134C;
extern s32 D_800F1350;
extern s32 D_800F1354;
extern s32 D_800F1358;
extern s32 D_800F135C;
extern s32 D_803B9610;
#pragma cplusplus on
extern "C" void fn_8006EEFC(void *, s32);
extern "C" void *fn_8006EDD8(void *, s32);
extern "C" void fn_8006EBC4(void *, void *, void *, s32, s32);
extern "C" void *MemAlloc(s32, char *, s32);
extern "C" void GXInitTlutObj(u32 *, u32, u32, u16);
extern "C" void fn_8006ECCC(void *, void *, s32);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8005AC88(void *arg0);
#pragma global_optimizer reset
extern "C" void fn_8005C8B4(s32);
extern "C" void fn_8005ADB4(void *arg0);
#pragma cplusplus reset
#include "global.h"

extern s32 lbl_80369180;
extern f32 lbl_80369188;
extern f32 lbl_80369198;
extern f32 lbl_8036919C;
extern f32 lbl_803691A0;
#include "global.h"

extern f32 lbl_80369184;
extern f64 lbl_80369190;
extern f32 lbl_80369188;
extern void* lbl_80367140;
