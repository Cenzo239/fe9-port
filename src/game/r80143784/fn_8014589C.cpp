#include "m2c_prelude.h"
extern const f32 lbl_8036A778;
extern const f32 lbl_8036A790;
extern const f32 lbl_8036A794;
extern const f32 lbl_8036A798;
extern const f32 lbl_8036A79C;

struct FadeObj { u8 pad[0x30]; f32 x30, x34, x38; };
extern "C" f32 fn_800067BC(s32, f32, f32, f32, f32);
extern "C" void fn_8000C188(void *);
extern "C" u32 lbl_80367110;
extern "C" u8 lbl_80367AEE;
extern "C" void fn_8014589C(FadeObj *o) {
    s32 a = (s32)o->x38;
    if (lbl_80367110 & 3) {
        lbl_80367AEE = 100;
        fn_8000C188(o);
        return;
    }
    o->x30 += lbl_8036A790;
    lbl_80367AEE = (s32)fn_800067BC(0, (u8)a, lbl_8036A794, o->x30, o->x34);
    if (o->x30 >= o->x34) fn_8000C188(o);
}

extern "C" void fn_8014595C(FadeObj *o) {
    s32 a = (s32)o->x38;
    if (lbl_80367110 & 3) {
        lbl_80367AEE = 120;
        fn_8000C188(o);
        return;
    }
    o->x30 += lbl_8036A790;
    lbl_80367AEE = (s32)fn_800067BC(0, (u8)a, lbl_8036A798, o->x30, o->x34);
    if (o->x30 >= o->x34) fn_8000C188(o);
}

extern "C" void fn_80145A1C(FadeObj *o) {
    s32 a = (s32)o->x38;
    if (lbl_80367110 & 3) {
        lbl_80367AEE = 100;
        fn_8000C188(o);
        return;
    }
    o->x30 += lbl_8036A790;
    lbl_80367AEE = (s32)fn_800067BC(0, (u8)a, lbl_8036A794, o->x30, o->x34);
    if (o->x30 >= o->x34) fn_8000C188(o);
}

extern "C" void fn_80145ADC(FadeObj *o) {
    s32 a = (s32)o->x38;
    if (lbl_80367110 & 3) {
        lbl_80367AEE = 0;
        fn_8000C188(o);
        return;
    }
    o->x30 += lbl_8036A790;
    lbl_80367AEE = (s32)fn_800067BC(0, (u8)a, lbl_8036A778, o->x30, o->x34);
    if (o->x30 >= o->x34) fn_8000C188(o);
}

extern "C" void fn_80145B9C(FadeObj *o) {
    s32 a = (s32)o->x38;
    if (lbl_80367110 & 3) {
        lbl_80367AEE = 100;
        fn_8000C188(o);
        return;
    }
    o->x30 += lbl_8036A790;
    lbl_80367AEE = (s32)fn_800067BC(0, (u8)a, lbl_8036A794, o->x30, o->x34);
    if (o->x30 >= o->x34) fn_8000C188(o);
}

extern "C" void fn_80145C5C(FadeObj *o) {
    s32 a = (s32)o->x38;
    if (lbl_80367110 & 3) {
        lbl_80367AEE = 70;
        fn_8000C188(o);
        return;
    }
    o->x30 += lbl_8036A790;
    lbl_80367AEE = (s32)fn_800067BC(0, (u8)a, lbl_8036A79C, o->x30, o->x34);
    if (o->x30 >= o->x34) fn_8000C188(o);
}

extern "C" u8 lbl_80367AEC;
extern "C" void fn_80145D1C(FadeObj *o) {
    s32 a = (s32)o->x38;
    if (lbl_80367110 & 3) {
        lbl_80367AEC = 100;
        fn_8000C188(o);
        return;
    }
    o->x30 += lbl_8036A790;
    lbl_80367AEC = (s32)fn_800067BC(0, (u8)a, lbl_8036A794, o->x30, o->x34);
    if (o->x30 >= o->x34) fn_8000C188(o);
}

extern "C" void fn_80145DDC(FadeObj *o) {
    s32 a = (s32)o->x38;
    if (lbl_80367110 & 3) {
        lbl_80367AEC = 70;
        fn_8000C188(o);
        return;
    }
    o->x30 += lbl_8036A790;
    lbl_80367AEC = (s32)fn_800067BC(0, (u8)a, lbl_8036A79C, o->x30, o->x34);
    if (o->x30 >= o->x34) fn_8000C188(o);
}
