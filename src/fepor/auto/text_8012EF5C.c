// Segment 0x8012ef5c-0x8012f26c of fepor unit text_8012C3D0 (tools/carve.py).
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


void fn_8012EF5C(void *arg0, void *arg1, s32 arg2) {
#pragma cplusplus on
    extern f32 lbl_8036A504;
    extern f32 lbl_8036A508;
    struct Drawer {
        u8 pad[0x4C];
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void header(void *, f32, f32) = 0;
        virtual void row(void *, s32, s32, f32, f32) = 0;
    };
    f32 x;
    f32 y;
    s32 rowY;
    s32 offset;
    s32 i;
    u8 *entry;
    s32 column;
    u8 *self = (u8 *)arg1;
    x = (f32)(arg2 * 0x120 - *(s16 *)(self + 0x68));
    ((Drawer *)arg0)->header(*(void **)(self + 0x40), lbl_8036A504 + x, lbl_8036A508);
    entry = *(u8 **)(self + 0x3C);
    i = 0;
    rowY = 0x60;
    offset = 0;
    while (i < self[0x61]) {
        s32 scroll = *(s16 *)(self + 0x6A);
        s32 lo = scroll / 32;
        s32 hi = lo + 8;
        u8 visible;
        y = (f32)(rowY - scroll);
        if (scroll % 32 != 0) hi++;
        if (i >= lo && i <= hi) visible = 1;
        else visible = 0;
        if (visible) {
            for (column = 1; column < ((u8 *)arg0)[0x20]; column++) {
                u8 mode = self[0x6C];
                s32 color = 1;
                if (mode == 1) {
                    u32 flags = *(u32 *)(*(u8 **)entry + 0x1A0);
                    if (flags & 0x200000) color = 3;
                    else if (flags & 0x10) color = 0;
                    else if (flags & 0x10000) color = 0x13;
                } else if (mode == 2) {
                    u32 flags = *(u32 *)(*(u8 **)entry + 0x1A0);
                    if (flags & 0x200000) color = 3;
                    else if (!(flags & 0x400000)) color = 0;
                }
                ((Drawer *)arg0)->row(*(u8 **)(self + 0x3C) + offset, color, column, x, y);
            }
        }
        rowY += 0x20;
        offset += 0x24;
        i++;
        entry += 0x24;
    }
#pragma cplusplus reset
}

void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
#pragma cplusplus on
extern "C" void fn_8000A258(void);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" void fn_8000A174(s32, s32);
extern "C" void fn_80009B8C(s32);
extern "C" void fn_80009BC0(void (*)(void), s32);
extern "C" void fn_8000A248(void);
extern "C" void fn_80130920(void);
#pragma cplusplus reset
/* Floats first: same register ABI as (arg0, arg1, arg2, arg3, x, y); this order fixes the prologue copy schedule. */
#if TARGET_PC   /* Drawer::row (vtable slot 0x1C): the dispatcher's order (void *, s32, s32, f32, f32);
                   Win64 counts int and float parameters in one sequence (docs/port/WIN64_ABI.md) */
void fn_8012F154(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y) {
#else
void fn_8012F154(f32 x, f32 y, void *arg0, void *arg1, s32 arg2, s32 arg3) {
#endif
#pragma cplusplus on

    extern f32 lbl_8036A500;
    extern f32 lbl_8036A50C;
    extern f32 lbl_8036A510;

    struct Obj {
        u8 pad[0x4C];
        virtual void *v0(void *, s32);
    };

    Obj *self = (Obj *)arg0;
    void *drawable;
    u8 *row;
    f32 fx;

    drawable = self->v0(arg1, arg3);
    row = (u8 *)self + arg3 * 2;
    fx = x + (f32)*(s16 *)(row + 0x24);

    if (drawable != 0) {
        fn_8000A258();
        fn_80009D74(fx, y, lbl_8036A500, lbl_8036A50C);
        fn_8000A174(0, 0x13);
        fn_80009B8C(0xFF);
        fn_80009BC0(fn_80130920, 0);
        fn_8000A248();
        fn_8001003C(0, 0, arg2, 1, 0, lbl_8036A50C, lbl_8036A510, (const char *)drawable);
    }
#pragma cplusplus reset
}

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


void fn_80130D34(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);


char *fn_80130E4C(char *buf, void **pUnit, u32 kind);


extern u16 jumptable_802911EC[];
s32 fn_80131020(void *menu, void *entry, u32 col);


void *fn_801310F4(s32 arg0, u32 arg1);


void fn_801311A4(s32 unused,s32 index,s32 *left,s32 *top,s32 *right,s32 *bottom);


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
