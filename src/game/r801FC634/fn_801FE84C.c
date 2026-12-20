#include "m2c_prelude.h"
#include "game/protos.h"

#pragma use_lmw_stmw on
/* m2c, fixed by hand: fn_800077D8 takes 4 floats, texture stack structs; matched in round 33 (left-to-right `a + (b - c) + 4`). */

typedef struct {
    u8 obj[0x20]; /* GXTexObj */
    u16 w;
    u16 h;
} TexInfo; /* 0x24 */

u16 GXGetTexObjHeight(void *obj);
u16 GXGetTexObjWidth(void *obj);
void fn_80007668(void *color);
void fn_8006ECCC(s32, void *obj, s32);
extern s32 lbl_80368438;
extern f32 lbl_8036BB58;
extern f32 lbl_8036BB78;

void fn_801FE84C(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 *arg4) {
    TexInfo t0, t1, t2, t3, t4, t5, t6, t7;
    s32 color;
    s32 y2;

    fn_8006ECCC(lbl_80368438, &t0.obj, 3);
    t0.w = GXGetTexObjWidth(&t0.obj);
    t0.h = GXGetTexObjHeight(&t0.obj);
    fn_8006ECCC(lbl_80368438, &t1.obj, 4);
    t1.w = GXGetTexObjWidth(&t1.obj);
    t1.h = GXGetTexObjHeight(&t1.obj);
    fn_8006ECCC(lbl_80368438, &t2.obj, 5);
    t2.w = GXGetTexObjWidth(&t2.obj);
    t2.h = GXGetTexObjHeight(&t2.obj);
    fn_8006ECCC(lbl_80368438, &t3.obj, 6);
    t3.w = GXGetTexObjWidth(&t3.obj);
    t3.h = GXGetTexObjHeight(&t3.obj);
    fn_8006ECCC(lbl_80368438, &t4.obj, 7);
    t4.w = GXGetTexObjWidth(&t4.obj);
    t4.h = GXGetTexObjHeight(&t4.obj);
    fn_8006ECCC(lbl_80368438, &t5.obj, 8);
    t5.w = GXGetTexObjWidth(&t5.obj);
    t5.h = GXGetTexObjHeight(&t5.obj);
    fn_8006ECCC(lbl_80368438, &t6.obj, 9);
    t6.w = GXGetTexObjWidth(&t6.obj);
    t6.h = GXGetTexObjHeight(&t6.obj);
    fn_8006ECCC(lbl_80368438, &t7.obj, 0xA);
    t7.w = GXGetTexObjWidth(&t7.obj);
    t7.h = GXGetTexObjHeight(&t7.obj);

    fn_8000A258();
    fn_8000A174(&t0.obj, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(arg0, arg1, t0.w, t0.h);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(&t1.obj, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(arg0, arg1 + (arg3 - t1.h), t1.w, t1.h);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(&t2.obj, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(arg0, arg1 + t0.h, t2.w, arg3 - (t0.h + t1.h));
    fn_80007884();

    fn_8000A258();
    fn_8000A174(&t3.obj, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(arg0 + (arg2 - t3.w) + 4, arg1 + t6.h, t3.w, arg3 - (t6.h + t7.h));
    fn_80007884();

    fn_8000A258();
    fn_8000A174(&t4.obj, 0x10);
    fn_8000A248();
    fn_80007898(1);
    y2 = arg1 + 2;
    fn_800077D8(arg0 + t0.w, y2, arg2 - (t0.w + t6.w), t4.h);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(&t5.obj, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(arg0 + t1.w, arg1 + (arg3 - t5.h) - 1, arg2 - (t1.w + t7.w), t5.h);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(&t6.obj, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(arg0 + (arg2 - t6.w), arg1, t6.w, t6.h);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(&t7.obj, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(arg0 + (arg2 - t6.w), arg1 + (arg3 - t7.h), t7.w, t7.h);
    fn_80007884();

    fn_8000A258();
    fn_80009C0C(lbl_8036BB58);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(NULL, 0x12);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(arg0, y2, arg2, arg3 - 4);
    color = *arg4;
    fn_80007668(&color);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036BB78);
    fn_8000A248();
}
#pragma use_lmw_stmw reset
