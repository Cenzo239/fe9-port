// Segment 0x80130d34-0x80131308 of fepor unit text_8012C3D0 (tools/carve.py).
/* Functions from 0x8012C3D0 to 0x8013275C, found by decomp-toolkit. */
#include "common.h"


#include "global.h"
extern f64 lbl_8036A4F0;
extern f64 lbl_8036A4F8;
#include "unit.h"
#pragma cplusplus on
struct UnitListDrawablePanel {
    u8 pad[0x24];
    s16 offsets[20];
    virtual void *getDrawable(void *, s32);
};
#pragma cplusplus reset

f32 lbl_8036A500 = 300.0f;
f32 lbl_8036A50C = 1.0f;
f32 lbl_8036A510 = 0.0f;
f32 lbl_8036A514 = 288.0f;
f32 lbl_8036A518 = 24.0f;

s32 fn_8012C3D0(void);


s32 fn_8012C3D8(void);


s32 fn_8012C3E0(void);
#pragma cplusplus on
extern "C" void fn_8012C3E8(void *arg0);
#pragma cplusplus reset
char *fn_8012C414(void);


void *fn_8012C460(void);


s32 fn_8012C470(void);


char *fn_8012C4F0(void);


void *fn_8012C53C(void);


s32 fn_8012C54C(void);


char *fn_8012C5CC(void);


void *fn_8012C618(void);


s32 fn_8012C628(void);


char *fn_8012C6A8(void);


void *fn_8012C6F0(void);


s32 fn_8012C700(void);


void fn_8012C788(s32 arg0, s32 arg1);


void fn_8012C7C8(s32 arg0, s32 arg1);


/* Refresh the select-menu help banner text from mode and whether a row is selected. */
void fn_8012C808(void *proc);


void fn_8012C964(s32 arg0);


void fn_8012C9A0(s32 arg0);


s32 fn_8012C9E8(s32 unused, void *arg1);


void fn_8012C9FC(s32 arg0, s32 arg1);


extern u8 lbl_80290E88[16];
void fn_8012CA40(s32 arg0);


void fn_8012CA6C(void *arg0);


void fn_8012CC0C(void *arg0);


void fn_8012CCA4(void *arg0);


void fn_8012CE34(void *proc);
#pragma cplusplus on
extern "C" void fn_8012CF7C(void *arg0);
#pragma global_optimizer off
#pragma global_optimizer reset
#pragma cplusplus reset

s32 fn_8012D554(void);


void fn_8012D55C(void *proc);


void fn_8012D6A4(void *arg0);


s32 fn_8012DC74(void *arg0);


s32 fn_8012DD94(void *arg0);


void fn_8012DED8(void *arg0);


void fn_8012DF40(void *arg0);
#pragma use_lmw_stmw on
void fn_8012DFA8(void *arg0);
#pragma global_optimizer off
void fn_8012EF04(void *arg0);


void fn_8012EF5C(void *arg0, void *arg1, s32 arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_8012F154(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);
#pragma cplusplus on
#pragma cplusplus reset
#pragma global_optimizer on
s32 fn_8012F26C(void);


/* Draw a translucent fill for the unit-list body at (x, y), height = rowCount*24. */
void fn_8012F274(void *panel, void *tex, f32 x, f32 y);
#pragma cplusplus on
extern "C" void fn_8012F360(void *arg0);
#pragma cplusplus reset

void fn_8012F5A8(s32 unused0, s32 unused1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5);
#pragma use_lmw_stmw on
void fn_8012F5CC(void *arg0);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8012FA3C(void *arg0);
#pragma cplusplus reset

/* Draw the unit-list panel frame and scrolled body at (x, y). */
void fn_8012FE1C(void *panel, void *tex, f32 x, f32 y);
#pragma use_lmw_stmw on
void fn_8012FF60(void *arg0);
#pragma use_lmw_stmw reset

void fn_801302C0(void);
#pragma cplusplus reset
#pragma use_lmw_stmw on
void fn_801302F4(void *arg0);
#pragma cplusplus on
extern "C" void fn_801305F8(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

s32 fn_80130858(void);


void fn_80130860(void);


void fn_80130890(void);


void fn_801308C0(void);


void fn_801308F0(void);


void fn_80130920(void);


void fn_80130950(void *unused, void *arg1, f32 farg0, f32 farg1);


s32 fn_80130A40(void *arg0, void *arg1, s32 arg2);


void *fn_80130AE4(void *unused, s32 arg1);


void fn_80130B10(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void *fn_80130B68(void *buf, void *entry, s32 kind);


s32 fn_80130C54(s32 unused, void *arg1, s32 arg2);


void *fn_80130CB0(void *unused, s32 arg1);


void fn_80130CDC(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


#pragma cplusplus on
struct Drawer_80130D34 {
    u8 pad[0x24];
    s16 offset[20];
    virtual void *Get(void *, s32);
};
extern "C" {
void fn_8000A258(void);
void fn_80009D74(f32, f32, f32, f32);
void fn_8000A174(s32, s32);
void fn_80009B8C(s32);
void fn_80009BC0(void (*)(void), s32);
void fn_8000A248(void);
void fn_80130920(void);
void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
extern f32 lbl_8036A500;
extern f32 lbl_8036A50C;
extern f32 lbl_8036A510;
}
/* Draw the text of entry arg3 at (x + its offset, y). */
/* Float params before arg3: same registers as the (.., s32, s32, f32, f32) prototypes elsewhere,
   but the original prologue copies x/y first. */
#if TARGET_PC   /* Drawer::row: the dispatcher's order for Win64 (see fn_8012F154) */
extern "C" void fn_80130D34(Drawer_80130D34 *self, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y) {
#else
extern "C" void fn_80130D34(Drawer_80130D34 *self, void *arg1, s32 arg2, f32 x, f32 y, s32 arg3) {
#endif
    f32 drawY = y;
    f32 drawX = x;
    char *text = (char *)self->Get(arg1, arg3);
    drawX += self->offset[arg3];
    if (text != 0) {
        fn_8000A258();
        fn_80009D74(drawX, drawY, lbl_8036A500, lbl_8036A50C);
        fn_8000A174(0, 0x13);
        fn_80009B8C(0xFF);
        fn_80009BC0(fn_80130920, 0);
        fn_8000A248();
        fn_8001003C(0, 0, arg2, 1, 0, lbl_8036A50C, lbl_8036A510, text);
    }
}
#pragma cplusplus reset

char *fn_80130E4C(char *buf, void **pUnit, u32 kind) {
    s32 fn_80092ADC(void *, s32);
    s32 fn_8001CDE4(s32);
    int sprintf(char *, const char *, ...);
    extern u8 lbl_80275AC0[];
    void *unit;

    unit = *pUnit;
    switch (kind) {
    case 0:
        return NULL;
    case 1:
        sprintf(buf, (char *)lbl_80275AC0 + 0x264, fn_8001CDE4(fn_80092ADC(unit, 0)));
        break;
    case 2:
        sprintf(buf, (char *)lbl_80275AC0 + 0x264, fn_8001CDE4(fn_80092ADC(unit, 1)));
        break;
    case 3:
        sprintf(buf, (char *)lbl_80275AC0 + 0x264, fn_8001CDE4(fn_80092ADC(unit, 2)));
        break;
    case 4:
        sprintf(buf, (char *)lbl_80275AC0 + 0x264, fn_8001CDE4(fn_80092ADC(unit, 3)));
        break;
    case 5:
        sprintf(buf, (char *)lbl_80275AC0 + 0x264, fn_8001CDE4(fn_80092ADC(unit, 4)));
        break;
    case 6:
        sprintf(buf, (char *)lbl_80275AC0 + 0x264, fn_8001CDE4(fn_80092ADC(unit, 5)));
        break;
    case 7:
        sprintf(buf, (char *)lbl_80275AC0 + 0x264, fn_8001CDE4(fn_80092ADC(unit, 6)));
        break;
    case 8:
        sprintf(buf, (char *)lbl_80275AC0 + 0x264, fn_8001CDE4(fn_80092ADC(unit, 7)));
        break;
    }
    return buf;
}

extern u16 jumptable_802911EC[];
s32 fn_80131020(void *menu, void *entry, u32 col) {
    /* Select-menu column value: negated person sort key, or fn_80092ADC for weapon types 0â7. */
    u8 fn_80092ADC(void *, s32);
    void *unit;

    unit = *(void **)entry;
    switch (col) {
    case 0:
        return -(s32)*(u16 *)((u8 *)*(void **)((u8 *)unit + 0x188) + 0x5A);
    case 1:
        return (u8)fn_80092ADC(unit, 0);
    case 2:
        return (u8)fn_80092ADC(unit, 1);
    case 3:
        return (u8)fn_80092ADC(unit, 2);
    case 4:
        return (u8)fn_80092ADC(unit, 3);
    case 5:
        return (u8)fn_80092ADC(unit, 4);
    case 6:
        return (u8)fn_80092ADC(unit, 5);
    case 7:
        return (u8)fn_80092ADC(unit, 6);
    case 8:
        return (u8)fn_80092ADC(unit, 7);
    default:
        return 0;
    }
}

void *fn_801310F4(s32 arg0, u32 arg1) {
    extern u8 lbl_80275AC0[];
    switch (arg1) {
    case 1:
        return &lbl_80275AC0[0x27B];
    case 2:
        return &lbl_80275AC0[0x28D];
    case 3:
        return &lbl_80275AC0[0x29F];
    case 4:
        return &lbl_80275AC0[0x2B1];
    case 5:
        return &lbl_80275AC0[0x2C3];
    case 6:
        return &lbl_80275AC0[0x2D5];
    case 7:
        return &lbl_80275AC0[0x2E7];
    case 8:
        return &lbl_80275AC0[0x2F9];
    case 0:
    default:
        return &lbl_80275AC0[0x247];
    }
}

void fn_801311A4(s32 unused,s32 index,s32 *left,s32 *top,s32 *right,s32 *bottom) { switch(index) {case 0: *left=0; *top=1; *right=0x30; *bottom=20; return;
case 1: *left=0; *top=500; *right=0x30; *bottom=520; return;
case 2: *left=0; *top=520; *right=0x30; *bottom=540; return;
case 3: *left=0; *top=540; *right=0x30; *bottom=560; return;
case 4: *left=0; *top=560; *right=0x30; *bottom=580; return;
case 5: *left=0; *top=580; *right=0x30; *bottom=600; return;
case 6: *left=0; *top=600; *right=0x30; *bottom=620; return;
case 7: *left=0; *top=620; *right=0x30; *bottom=640; return;
case 8: *left=0; *top=640; *right=0x30; *bottom=660; return;
}}

void *fn_80131308(void *arg0, void **arg1, s32 arg2);


extern s32 fn_8010424C(void*);
s32 fn_80131464(s32 unused, void **arg1, s32 arg2);


void *fn_801314DC(void *unused, s32 arg1);


void fn_80131524(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void *fn_801315B0(void *arg0,void *arg1,s32 index);


s32 fn_80131714(void *arg0, u8 *arg1, u32 arg2);


void *fn_801317B0(s32 arg0, s32 arg1);


/* Return the atlas UV rect for select-menu icon index. */
void fn_80131854(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_8013196C(void *arg0,void *arg1,s32 arg2);


s32 fn_80131AA8(s32 arg0, void *arg1, s32 arg2);


void *fn_80131B24(s32 arg0, s32 arg1);


/* Write the atlas left/top/right/bottom for select-menu combat icon index 0-4. */
void fn_80131B9C(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


char *fn_80131C78(char *buf, void **pUnit, u32 kind);


s32 fn_80131F70(void *arg0, void *arg1, u32 arg2);


void *fn_80132018(s32 arg0, u32 arg1);


void fn_801320B8(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_801321F4(void *arg0,void **arg1,s32 arg2);


s32 fn_8013236C(s32 unused, void **arg1, s32 arg2);


void *fn_80132414(s32 arg0, s32 arg1);


/* Write the atlas left/top/right/bottom for select-menu stat icon index 0-5. */
void fn_801324A0(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_801325A8(s32 unused, void **arg1, s32 arg2);
#pragma peephole off
s32 fn_80132624(s32 unused, void **arg1, s32 arg2);
#pragma peephole reset
void *fn_80132688(void *unused, s32 arg1);


void fn_801326D0(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


extern f32 lbl_8036A500;
extern f32 lbl_8036A50C;
extern f32 lbl_8036A510;
extern f64 lbl_8036A4F0;
extern f64 lbl_8036A4F8;
extern u8 lbl_80275AC0[];
extern u32 jumptable_8029137C[];
extern u8 lbl_80275AC0[];
