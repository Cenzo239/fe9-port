#include "m2c_prelude.h"

extern "C" {
void fn_80007124(void *);
void fn_80007668(void *);
void fn_80007858(f32, f32);
void fn_80007884(void);
void fn_80007898(s32);
void fn_80009B98(void);
void fn_80009BC0(void *, void *);
void fn_80009C0C(f32);
void fn_8000A174(s32, u16);
void fn_8000A248(void);
void fn_8000A258(void);
void *fn_8000E0E4(u32);
s32 fn_800102BC(s32, f32);
s32 fn_80010B78(void *, s32, f32);
void fn_8013F748(void *, void *, void *);
extern u8 fn_8013F920[0xf0];
extern u8 lbl_802769F8[0x88];
}

struct Obj_8013E9BC {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    u8 pad4[0xE];
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    u8 pad1A[0x1A];
    s32 f34;
    u8 pad38[4];
    s32 f3C;
    u32 f40;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    s16 f4C;
    s16 f4E;
    s32 get46() { return f46; }
};

extern "C" void fn_8013E9BC(Obj_8013E9BC *arg0) {
    arg0->v14();
    s16 x0 = arg0->f44;
    s16 y0 = arg0->get46();
    s16 y = (y0 + (0x40 - fn_800102BC(-1, 1.0f))) >> 1;
    void *text = arg0->f40 != 0 ? fn_8000E0E4(arg0->f40) : (void *)lbl_802769F8;
    if (text != NULL) {
        s16 textW = fn_80010B78(text, -1, 1.0f);
        s16 w = arg0->f16 - arg0->f12;
        x0 += (w - textW) >> 1;
        s16 h = arg0->f18 - arg0->f14;
        arg0->f48 = 0;
        arg0->f4A = 0;
        arg0->f4C = w;
        arg0->f4E = h;
        fn_8013F748(arg0, &arg0->f48, &arg0->f48);
        fn_8013F748(arg0, &arg0->f4C, &arg0->f4C);
        fn_8000A258();
        fn_80009BC0(fn_8013F920, &arg0->f48);
        fn_80009C0C(-1.0f);
        fn_8000A174(0, arg0->f34 | 3);
        fn_8000A248();
        fn_80007898(6);
        fn_80007858((f32)x0, (f32)y);
        s32 col = arg0->f3C;
        fn_80007668(&col);
        fn_80007124(text);
        fn_80007884();
        fn_8000A258();
        fn_80009B98();
        fn_8000A248();
    }
}
