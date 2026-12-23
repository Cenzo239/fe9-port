// Cut from fepor-decomp unit auto__text_8012C3D0.c (tools/cut_fepor.py).
/* Functions from 0x8012C3D0 to 0x8013275C, found by decomp-toolkit. */
#include "common.h"


#include "global.h"
extern f64 lbl_8036A4F0;
extern f64 lbl_8036A4F8;
#include "unit.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_STEP fn_80060060
#endif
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
#pragma cplusplus on
void fn_8012CA6C(void *arg0);
#pragma cplusplus reset
void fn_8012CC0C(void *arg0);
#pragma cplusplus on
extern "C" void fn_8012CCA4(void *arg0);
#pragma cplusplus reset
void fn_8012CE34(void *proc);
#pragma cplusplus on
extern "C" void fn_8012CF7C(void *arg0);
#pragma global_optimizer off
#pragma global_optimizer reset
#pragma cplusplus reset

s32 fn_8012D554(void);


void fn_8012D55C(void *proc);
#pragma push
#pragma optimization_level 4
void fn_8012D6A4(void *arg0);
#pragma pop
s32 fn_8012DC74(void *arg0);


s32 fn_8012DD94(void *arg0);


void fn_8012DED8(void *arg0);


void fn_8012DF40(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma optimization_level 3
void fn_8012DFA8(void *arg0);
#pragma pop
#pragma use_lmw_stmw on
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
#pragma opt_lifetimes off
extern "C" void fn_8012F360(void *arg0);
#pragma opt_lifetimes reset
#pragma cplusplus reset

void fn_8012F5A8(s32 unused0, s32 unused1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5);
#pragma use_lmw_stmw on
void fn_8012F5CC(void *arg0) {
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_800076CC(void);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B8C(s32);
    void fn_80009B98(void);
    void fn_80009BC0(void (*)(void), s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    f32 fn_80059EB8(f32, s32, f32, s32);
    void *fn_800A8A88(s32);
    void fn_801308F0(void);
    extern f64 lbl_8036A4F0;
    extern f32 lbl_8036A4EC;
    extern f32 lbl_8036A500;
    extern f32 lbl_8036A50C;
    extern f32 lbl_8036A510;
    extern f32 lbl_8036A518;
    extern f32 lbl_8036A524;
    extern f32 lbl_8036A528;
    extern f32 lbl_8036A52C;
    extern f32 lbl_8036A530;
    extern f32 lbl_8036A534;
    extern f32 lbl_8036A538;
    extern f32 lbl_8036A53C;
    extern f32 lbl_8036A540;
    extern f32 lbl_8036A544;
    extern f32 lbl_8036A548;
    extern f32 lbl_8036A54C;
    extern f32 lbl_8036A550;
    extern u8 lbl_80275AC0[];

    s32 unk6A;
    s32 lo;
    s32 hi;
    u8 inRange;
    u8 mode;
    void *item;
    f32 f30;
    void *str;
    u8 *self;
    s32 y1;
    s32 y2;
    s32 y3;
    void *list;
    s32 i;
    s32 icon;

    self = (u8 *)arg0;
    list = *(void **)(self + 0x3C);
    i = 0;
    y1 = 0x60;
    y2 = 0x6C;
    y3 = 0x77;
    while (i < self[0x61]) {
        unk6A = *(s16 *)(self + 0x6A);
        f30 = (f32)(y1 - unk6A);
        item = *(void **)list;
        lo = unk6A / 32;
        hi = lo + 8;
        if ((unk6A % 32) != 0) {
            hi += 1;
        }
        if ((i >= lo) && (i <= hi)) {
            inRange = 1;
        } else {
            inRange = 0;
        }
        if (inRange != 0) {
            mode = self[0x6C];
            icon = 1;
            if (mode == 1) {
                s32 flags = *(s32 *)((u8 *)item + 0x1A0);
                if (flags & 0x200000) {
                    icon = 3;
                } else if (flags & 0x10) {
                    icon = 0;
                } else if (flags & 0x10000) {
                    icon = 0x13;
                }
            } else if (mode == 2) {
                s32 flags = *(s32 *)((u8 *)item + 0x1A0);
                if (flags & 0x200000) {
                    icon = 3;
                } else if (!(flags & 0x400000)) {
                    icon = 0;
                }
            }
            str = fn_800A8A88(*(s32 *)((u8 *)item + 0x188));
            if (str != NULL) {
                fn_8000A258();
                fn_80009D74(lbl_8036A524, f30, lbl_8036A500, lbl_8036A50C);
                fn_8000A174(0, 0x13);
                fn_80009B8C(0xFF);
                fn_80009BC0(fn_801308F0, 0);
                fn_8000A248();
                fn_8001003C(0, 0, icon, 1, 0, lbl_8036A50C, lbl_8036A510, str);
            }
            unk6A = *(s16 *)(self + 0x6A);
            f30 = (f32)(y2 - unk6A);
            fn_8000A258();
            fn_80009D74(lbl_8036A528, f30, lbl_8036A52C, lbl_8036A50C);
            fn_80009F90(*(void **)(self + 0x40), 2, 0x11);
            fn_80009BC0(fn_801308F0, 0);
            fn_80009B8C(0xFF);
            fn_8000A248();
            fn_80007898(1);
            fn_8000770C(lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A530, lbl_8036A4EC);
            fn_800075D8();
            fn_80007884();
            unk6A = *(s16 *)(self + 0x6A);
            f30 = (f32)(y3 - unk6A);
            fn_8000A258();
            fn_80009D74(lbl_8036A534, f30, lbl_8036A52C, lbl_8036A50C);
            fn_8000A174(0, 0x12);
            fn_80009BC0(fn_801308F0, 0);
            fn_80009B8C(0x60);
            fn_8000A248();
            fn_80007898(1);
            fn_800077D8(lbl_8036A510, lbl_8036A510, lbl_8036A538, lbl_8036A50C);
            fn_800075D8();
            fn_800076AC(0xFF, 0xFF, 0xFF, 0xFF);
            fn_80007884();
        }
        y1 += 0x20;
        y2 += 0x20;
        y3 += 0x20;
        i += 1;
        list = (u8 *)list + 0x24;
    }
    fn_8000A258();
    fn_80009D74(lbl_8036A53C, lbl_8036A540, lbl_8036A500, lbl_8036A50C);
    fn_8000A174(0, 0x13);
    fn_80009B98();
    fn_80009B8C(0xFF);
    fn_8000A248();
    fn_8001003C(0, 0, 1, 0, 1, lbl_8036A50C, lbl_8036A510, (const char *)(&lbl_80275AC0[0x1C3]), self[0x63] + 1);
    fn_8001003C(0x10, 0, 6, 0, 1, lbl_8036A50C, lbl_8036A510, (const char *)(&lbl_80275AC0[0x1C6]));
    fn_8001003C(0x20, 0, 6, 0, 1, lbl_8036A50C, lbl_8036A510, (char *)lbl_80275AC0 + 0x1C3, self[0x6D]);
    {
        f32 f30_post = fn_80059EB8(lbl_8036A510, 0x40, lbl_8036A544, self[0x6E]) - lbl_8036A548;
        fn_8000A258();
        fn_80009D74(lbl_8036A54C, lbl_8036A550 + (lbl_8036A518 + f30_post), lbl_8036A500, lbl_8036A50C);
        fn_80009F90(*(void **)(self + 0x40), 0x12, 0x11);
        fn_80009B8C(0xFF);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A4EC, lbl_8036A518);
        if ((s8)self[0x67] < 0) {
            fn_800076CC();
        }
        fn_800075D8();
        fn_80007884();
    }
}
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8012FA3C(void *arg0) {
    /* Draw the unit-count banner for player (mode 1) or enemy (mode 2) lists. */
    void fn_800075D8(void);
    void fn_800076EC(void);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B8C(s32);
    void fn_80009B98(void);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8000D8BC(s32, s32);
    void *fn_8000E0E4(void *);
    void fn_8001019C(s32, s32, s32, void *, ...);
    extern f32 lbl_8036A4EC;
    extern f32 lbl_8036A50C;
    extern f32 lbl_8036A510;
    extern f32 lbl_8036A554;
    extern f32 lbl_8036A558;
    extern f32 lbl_8036A55C;
    extern f32 lbl_8036A560;
    extern f32 lbl_8036A564;
    extern f32 lbl_8036A568;
    extern u8 lbl_80275AC0[];
    extern u8 lbl_802CA264[];
    extern s32 lbl_802EF4E0[];

    struct Node {
        u8 pad0[0x184];
        struct Node *next;
        u8 pad1[0x1A0 - 0x188];
        s32 flags;
    };

    struct Drawer {
        u8 pad[0x4C];
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void Draw(void *, f32, f32) = 0;
    };

    u8 *self = (u8 *)arg0;
    s16 limit;
    s16 count;
    Node *node;
    Drawer *drawer;

    switch (self[0x6C]) {
    case 1:
        fn_8000A258();
        fn_80009B98();
        fn_80009B8C(0xFF);
        fn_8000A248();
        fn_8000A258();
        fn_80009D74(lbl_8036A510, lbl_8036A4EC, lbl_8036A554, lbl_8036A50C);
        fn_80009F90(*(void **)(self + 0x40), 0x14, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A558, lbl_8036A55C);
        fn_800075D8();
        fn_80007884();
        fn_80007898(1);
        fn_8000770C(lbl_8036A558, lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A558, lbl_8036A55C);
        fn_800076EC();
        fn_80007884();
        count = 0;
        node = *(Node **)lbl_802CA264;
        while (node != NULL) {
            s32 flags = node->flags;
            node = node->next;
            if (!(flags & 0x10))
                count++;
        }
        limit = (s16)lbl_802EF4E0[0];
        fn_8000A258();
        fn_80009C0C(lbl_8036A560);
        fn_8000A174(0, 0x13);
        fn_8000A248();
        if (count == limit) {
            fn_8001019C(0x40, 0x10, 2, fn_8000E0E4(lbl_80275AC0 + 0x1C8));
            fn_8001019C(0x140, 0x10, 1, lbl_80275AC0 + 0x1DA, count, limit);
        } else {
            fn_8000D8BC(0, limit - count);
            fn_8001019C(0x40, 0x10, 2, fn_8000E0E4(lbl_80275AC0 + 0x1E7));
            fn_8001019C(0x140, 0x10, 1, lbl_80275AC0 + 0x1F7, count, limit);
        }
        break;
    case 2:
        fn_8000A258();
        fn_80009B98();
        fn_80009B8C(0xFF);
        fn_8000A248();
        fn_8000A258();
        fn_80009D74(lbl_8036A510, lbl_8036A4EC, lbl_8036A554, lbl_8036A50C);
        fn_80009F90(*(void **)(self + 0x40), 0x14, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C(lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A558, lbl_8036A55C);
        fn_800075D8();
        fn_80007884();
        fn_80007898(1);
        fn_8000770C(lbl_8036A558, lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A558, lbl_8036A55C);
        fn_800076EC();
        fn_80007884();
        limit = 0;
        node = *(Node **)(lbl_802CA264 + 0x3C);
        while (node != NULL) {
            s32 flags = node->flags;
            node = node->next;
            if (flags & 0x400000)
                limit++;
        }
        count = (s16)lbl_802EF4E0[0];
        fn_8000A258();
        fn_80009C0C(lbl_8036A560);
        fn_8000A174(0, 0x13);
        fn_8000A248();
        if (limit == count) {
            fn_8001019C(0x40, 0x10, 2, fn_8000E0E4(lbl_80275AC0 + 0x208));
            fn_8001019C(0x128, 0x10, 1, lbl_80275AC0 + 0x1DA, limit, count);
        } else {
            fn_8000D8BC(0, count - limit);
            fn_8001019C(0x40, 0x10, 2, fn_8000E0E4(lbl_80275AC0 + 0x21E));
            fn_8001019C(0x128, 0x10, 1, lbl_80275AC0 + 0x1F7, limit, count);
        }
        break;
    default:
        drawer = *(Drawer **)(*(u8 **)(self + 0x38) + (self[0x63] << 2));
        drawer->Draw(*(void **)(self + 0x40), lbl_8036A564, lbl_8036A568);
        break;
    }
}
#pragma cplusplus reset

/* Draw the unit-list panel frame and scrolled body at (x, y). */
void fn_8012FE1C(void *panel, void *tex, f32 x, f32 y) {
    void fn_800075D8(void);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B8C(s32);
    void fn_80009B98(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    extern f32 lbl_8036A550;
    extern f32 lbl_8036A554;
    extern f32 lbl_8036A56C;
    extern f32 lbl_8036A570;
    extern f32 lbl_8036A574;
    extern f32 lbl_8036A578;
    extern f32 lbl_8036A500;
    extern f32 lbl_8036A50C;
    extern f32 lbl_8036A510;

    fn_8000A258();
    fn_80009B98();
    fn_80009B8C(0xFF);
    fn_8000A248();
    fn_8000A258();
    fn_80009D74(x, y, lbl_8036A554, lbl_8036A50C);
    fn_80009F90(tex, 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_8000770C(lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A510, lbl_8036A56C, lbl_8036A570);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009D74(lbl_8036A550 + x, lbl_8036A550 + y, lbl_8036A500, lbl_8036A50C);
    fn_80009F90(tex, 0x11, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_8000770C(lbl_8036A510, lbl_8036A510, lbl_8036A510, (f32)(*(u8 *)((u8 *)panel + 0x22) << 5), lbl_8036A574, lbl_8036A578);
    fn_800075D8();
    fn_80007884();
}

#pragma use_lmw_stmw on
void fn_8012FF60(void *arg0) {
    /* Draw scrolled unit-list 3D models, dimming entries by filter mode. */
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    void PSMTXConcat(void *, void *, void *);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_80009B8C(s32);
    void fn_80009BC0(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007340(void *, s32);
    void fn_80007884(void);
    void fn_8004BD1C(void *, f32 *, f32);
    void fn_8005F7E0(void *, s32, s32, s32);
    void PSMTXTrans(void *, f32, f32, f32);
    void fn_8005F7B0(void *, s32);
    void fn_8005F780(void *, s32);
    void fn_80060060(void *);
    void fn_800609DC(void *);
    void fn_8004DDB8(s32);
    void fn_80009B98(void);
    void fn_80130860(void);
    void fn_801302C0(void);
    void fn_801308F0(void);
    void fn_80069F04(void);
    void fn_80130890(void);
    extern f32 lbl_8036A57C;
    extern f32 lbl_8036A580;
    extern f32 lbl_8036A584;
    extern f32 lbl_8036A510;
    extern f32 lbl_8036A588;
    extern f32 lbl_8036A50C;
    extern f32 lbl_8036A4E8;
    extern f64 lbl_8036A4F0;
    extern f32 lbl_8036A518;
    extern f32 lbl_8036A58C;
    u8 spD4[0x30];
    u8 spA4[0x30];
    u8 sp74[0x30];
    u8 sp44[0x30];
    u8 sp14[0x30];
    f32 sp8[3];
    s32 y;
    void *list;
    s32 i;
    void *unit;
    void *model;
    void *self;
    s32 firstVis;
    s32 lastVis;
    s32 scrollY;
    u8 inRange;
    u8 filterMode;
    f32 baseX;
    f32 posX;
    f32 posY;

    self = arg0;
    PSMTXRotRad(spA4, 0x58, lbl_8036A57C);
    PSMTXRotRad(sp74, 0x59, lbl_8036A580);
    PSMTXRotRad(sp44, 0x58, lbl_8036A580);
    PSMTXScale(sp14, lbl_8036A584, lbl_8036A584, lbl_8036A584);
    PSMTXConcat(spA4, sp14, sp14);
    PSMTXConcat(sp74, sp14, sp14);
    PSMTXConcat(sp44, sp14, sp14);
    list = *(void **)((u8 *)self + 0x3C);
    fn_8000A258();
    fn_80009D74(lbl_8036A510, lbl_8036A510, lbl_8036A588, lbl_8036A50C);
    fn_8000A174(0, 0x410);
    fn_80009B8C(0xFF);
    fn_80009BC0(fn_80130860, 0);
    fn_8000A248();
    fn_80007898(0xB);
    fn_80007340(fn_801302C0, 0);
    fn_80007884();
    baseX = lbl_8036A4E8;
    i = 0;
    y = 0x60;
    while (i < *(u8 *)((u8 *)self + 0x61)) {
        unit = *(void **)list;
        model = *((void **)list + 1);
        fn_8004BD1C(unit, sp8, lbl_8036A584);
        scrollY = *(s16 *)((u8 *)self + 0x6A);
        posX = baseX + sp8[0];
        posY = sp8[1] + (f32)(y - scrollY);
        firstVis = scrollY / 32;
        lastVis = firstVis + 8;
        if ((scrollY % 32) != 0) {
            lastVis += 1;
        }
        if ((i >= firstVis) && (i <= lastVis)) {
            inRange = 1;
        } else {
            inRange = 0;
        }
        if (inRange != 0) {
            filterMode = *(u8 *)((u8 *)self + 0x6C);
            if ((filterMode == 1) && (*(u32 *)((u8 *)unit + 0x1A0) & 0x10)) {
                fn_8005F7E0(model, 0x40, 0x40, 0x40);
            } else if ((filterMode == 2) && !(*(u32 *)((u8 *)unit + 0x1A0) & 0x400000)) {
                fn_8005F7E0(model, 0x40, 0x40, 0x40);
            } else {
                fn_8005F7E0(model, 0x80, 0x80, 0x80);
            }
            PSMTXTrans(spD4, posX, lbl_8036A518 + posY, lbl_8036A58C);
            PSMTXConcat(spD4, sp14, (u8 *)model + 0x10);
            fn_8005F7B0(model, 0xFF);
            fn_8005F780(model, 0xFF);
            CALM_STEP(model);
            fn_800609DC(model);
            fn_8000A258();
            fn_80009D74(lbl_8036A510, lbl_8036A510, lbl_8036A58C, lbl_8036A50C);
            fn_8000A174(0, 0x410);
            fn_80009B8C(0xFF);
            scrollY = *(s16 *)((u8 *)self + 0x6A);
            if ((scrollY % 32) != 0) {
                fn_80009BC0(fn_801308F0, 0);
            }
            fn_8000A248();
            fn_80007898(0xB);
            fn_80007340(fn_80069F04, (s32)model);
            fn_80007884();
        }
        y += 0x20;
        i += 1;
        list = (u8 *)list + 0x24;
    }
    fn_8000A258();
    fn_80009BC0(fn_80130890, 0);
    fn_8000A248();
    fn_8004DDB8(0x64);
    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
}
#pragma use_lmw_stmw reset

void fn_801302C0(void);
#pragma cplusplus reset
#pragma push
#pragma optimization_level 4
void fn_801302F4(void *arg0);
#pragma cplusplus on
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_801305F8(void *arg0);
#pragma pop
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
#pragma push
#pragma opt_pointer off
void fn_80130D34(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);
#pragma pop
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
