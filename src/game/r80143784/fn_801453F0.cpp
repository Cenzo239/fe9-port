#include "m2c_prelude.h"
extern const f32 lbl_8036A778;
extern const f32 lbl_8036A77C;

struct FadeObj { u8 pad[0x30]; f32 x30, x34, x38; };
struct ProcCmd { u32 op; const char *name; u32 op2; void (*fn)(FadeObj *); u32 end; };
extern "C" void fn_8000BF00(ProcCmd *);
extern "C" FadeObj *fn_8000CAF0(ProcCmd *, s32);
extern "C" const char lbl_80276BE5[];
extern "C" void fn_80145DDC(FadeObj *);
extern "C" ProcCmd lbl_80292558 = { 0x2003, lbl_80276BE5, 0x201A, fn_80145DDC, 0 };
extern "C" const char lbl_80276BF2[];
extern "C" void fn_80145D1C(FadeObj *);
extern "C" ProcCmd lbl_8029256C = { 0x2003, lbl_80276BF2, 0x201A, fn_80145D1C, 0 };
extern "C" const char lbl_80276BFF[];
extern "C" void fn_80145C5C(FadeObj *);
extern "C" ProcCmd lbl_80292580 = { 0x2003, lbl_80276BFF, 0x201A, fn_80145C5C, 0 };
extern "C" const char lbl_80276C0C[];
extern "C" void fn_80145B9C(FadeObj *);
extern "C" ProcCmd lbl_80292594 = { 0x2003, lbl_80276C0C, 0x201A, fn_80145B9C, 0 };
extern "C" const char lbl_80276C1A[];
extern "C" void fn_80145ADC(FadeObj *);
extern "C" ProcCmd lbl_802925A8 = { 0x2003, lbl_80276C1A, 0x201A, fn_80145ADC, 0 };
extern "C" const char lbl_80276C28[];
extern "C" void fn_80145A1C(FadeObj *);
extern "C" ProcCmd lbl_802925BC = { 0x2003, lbl_80276C28, 0x201A, fn_80145A1C, 0 };
extern "C" const char lbl_80276C37[];
extern "C" void fn_8014595C(FadeObj *);
extern "C" ProcCmd lbl_802925D0 = { 0x2003, lbl_80276C37, 0x201A, fn_8014595C, 0 };
extern "C" const char lbl_80276C44[];
extern "C" void fn_8014589C(FadeObj *);
extern "C" ProcCmd lbl_802925E4 = { 0x2003, lbl_80276C44, 0x201A, fn_8014589C, 0 };
extern "C" u8 lbl_80367AEE;
extern "C" u8 lbl_80367AEC;
static inline void KillFades(void) { fn_8000BF00(&lbl_80292580); fn_8000BF00(&lbl_80292594); fn_8000BF00(&lbl_802925A8); fn_8000BF00(&lbl_802925BC); fn_8000BF00(&lbl_802925D0); fn_8000BF00(&lbl_802925E4); }
extern "C" void fn_801453F0(void) {
    FadeObj *o;
    KillFades();
    o = fn_8000CAF0(&lbl_802925E4, 3);
    o->x30 = lbl_8036A778;
    o->x34 = lbl_8036A77C;
    o->x38 = lbl_80367AEE;
}

extern "C" void fn_80145488(void) {
    FadeObj *o;
    KillFades();
    o = fn_8000CAF0(&lbl_802925D0, 3);
    o->x30 = lbl_8036A778;
    o->x34 = lbl_8036A77C;
    o->x38 = lbl_80367AEE;
}

extern "C" void fn_80145520(void) {
    FadeObj *o;
    KillFades();
    o = fn_8000CAF0(&lbl_802925BC, 3);
    o->x30 = lbl_8036A778;
    o->x34 = lbl_8036A77C;
    o->x38 = lbl_80367AEE;
}

extern "C" void fn_801455B8(s32 n) {
    FadeObj *o;
    KillFades();
    if (n == 0) { lbl_80367AEE = 0; return; }
    o = fn_8000CAF0(&lbl_802925A8, 3);
    o->x30 = lbl_8036A778;
    o->x34 = n;
    o->x38 = lbl_80367AEE;
}

extern "C" void fn_80145684(void) {
    FadeObj *o;
    KillFades();
    o = fn_8000CAF0(&lbl_80292594, 3);
    o->x30 = lbl_8036A778;
    o->x34 = lbl_8036A77C;
    o->x38 = lbl_80367AEE;
}

extern "C" void fn_8014571C(void) {
    FadeObj *o;
    KillFades();
    o = fn_8000CAF0(&lbl_80292580, 3);
    o->x30 = lbl_8036A778;
    o->x34 = lbl_8036A77C;
    o->x38 = lbl_80367AEE;
}

extern "C" void fn_801457B4(void) {
    FadeObj *o;
    fn_8000BF00(&lbl_80292558);
    fn_8000BF00(&lbl_8029256C);
    o = fn_8000CAF0(&lbl_8029256C, 3);
    o->x30 = lbl_8036A778;
    o->x34 = lbl_8036A77C;
    o->x38 = lbl_80367AEC;
}

extern "C" void fn_80145828(void) {
    FadeObj *o;
    fn_8000BF00(&lbl_80292558);
    fn_8000BF00(&lbl_8029256C);
    o = fn_8000CAF0(&lbl_80292558, 3);
    o->x30 = lbl_8036A778;
    o->x34 = lbl_8036A77C;
    o->x38 = lbl_80367AEC;
}
