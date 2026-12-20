#include "m2c_prelude.h"

#pragma cplusplus on

/* fn_801CEC68: builds a menu screen's widgets: a background panel (vtable lbl_80298498), the widget at 0x40
 * (fn_801CF62C), a list widget at 0x44 (vtable lbl_80298678, refreshed through vtable slot 0x28) and the
 * widget at 0x48 (fn_801CD0D0). Each is ref-counted, added to the screen (fn_801400F4) and drawn in order. */

typedef struct Widget {
    void **vt;
    s32 refs;
    s16 x8, xa, xc, xe, x10, x12, x14, x16, x18, x1a, x1c;
    u8 r, g, b, a;
    s16 x22, x24;
    f32 x28, x2c, x30;
    u32 x34;
    s32 x38;
} Widget;
typedef struct ListWidget {
    Widget base;
    u8 pad3C[0x34];
    s16 x70, x72, x74;
    s32 x78;
} ListWidget;
typedef struct Screen {
    u8 pad0[0x40];
    Widget *x40;
    ListWidget *x44;
    Widget *x48;
    s32 x4c;
    s32 x50;
} Screen;
typedef struct ScreenState {
    u8 pad0[8];
    u8 x8;
} ScreenState;

extern "C" {
void *fn_800C42D8(u32 size);
void fn_8013FF00(Screen *, Widget *);
void fn_801400F4(Screen *, Widget *);
void fn_80140234(Screen *, Widget *, s32);
Widget *fn_801CD0D0(void *, s16, s16, s16, s32);
void fn_801CDE2C(ListWidget *, s32);
Widget *fn_801CF62C(void *, s16, s16, s16);
extern void *lbl_8028FDB0[];
extern void *lbl_80292230[];
extern void *lbl_80298498[];
extern void *lbl_80298678[];
extern ScreenState lbl_802EF4C8;
extern const f32 lbl_8036B508;
}

/* virtual-call view of a widget (vtable slot 0x28) */
struct WidgetV {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Refresh();
};
#define REFRESH(w) ((WidgetV *)(w))->Refresh()

extern "C" void fn_801CEC68(Screen *o) {
    Widget *bg;
    ListWidget *list;

    lbl_802EF4C8.x8 = 0xF;
    bg = (Widget *)fn_800C42D8(0x3C);
    if (bg != NULL) {
        bg->vt = lbl_8028FDB0;
        bg->refs = 0;
        bg->vt = lbl_80292230;
        bg->x8 = -1;
        bg->xa = 0x18;
        bg->xc = 0x80;
        bg->xe = 0x248;
        bg->x10 = 0x198;
        bg->x12 = 0;
        bg->x14 = 0;
        bg->x16 = 0x230;
        bg->x18 = 0x118;
        bg->x1a = 0;
        bg->x1c = 0;
        bg->r = 0xFF;
        bg->g = 0xFF;
        bg->b = 0xFF;
        bg->a = 0xFF;
        bg->x22 = 0x32;
        bg->x24 = 0;
        bg->x28 = lbl_8036B508;
        bg->x2c = lbl_8036B508;
        bg->x30 = lbl_8036B508;
        bg->x34 = 0;
        bg->x38 = 0;
        bg->vt = lbl_80298498;
    }
    bg->x8 = 3;
    bg->x34 |= 0x10;
    bg->x24 = 4;
    fn_801400F4(o, bg);

    {
        void *p = fn_800C42D8(0x44);
        if (p != NULL) {
            p = fn_801CF62C(p, 0x1D4, 0xAC, 0x28);
        }
        o->x40 = (Widget *)p;
    }
    if (o->x40 != NULL) {
        o->x40->refs++;
    }
    o->x40->x8 = 0;
    o->x40->x34 |= 0x10;
    o->x40->x24 = 4;
    fn_801400F4(o, o->x40);

    list = (ListWidget *)fn_800C42D8(0x7C);
    if (list != NULL) {
        list->base.vt = lbl_8028FDB0;
        list->base.refs = 0;
        list->base.vt = lbl_80292230;
        list->base.x8 = -1;
        list->base.xa = 0x95;
        list->base.xc = 0x6C;
        list->base.xe = 0x95;
        list->base.x10 = 0x9C;
        list->base.x12 = 0;
        list->base.x14 = 0;
        list->base.x16 = 0;
        list->base.x18 = 0x30;
        list->base.x1a = 0;
        list->base.x1c = 0;
        list->base.r = 0xFF;
        list->base.g = 0xFF;
        list->base.b = 0xFF;
        list->base.a = 0xFF;
        list->base.x22 = 0x28;
        list->base.x24 = 0;
        list->base.x28 = lbl_8036B508;
        list->base.x2c = lbl_8036B508;
        list->base.x30 = lbl_8036B508;
        list->base.x34 = 0;
        list->base.x38 = 0;
        list->base.vt = lbl_80298678;
        list->x70 = 0;
        list->x72 = -1;
        list->x74 = -1;
        list->x78 = 0;
        REFRESH(list);
    }
    o->x44 = list;
    if (o->x44 != NULL) {
        o->x44->base.refs++;
    }
    o->x44->base.x8 = 1;
    o->x44->base.x24 = 4;
    o->x44->base.x34 |= 0x10;
    {
        ListWidget *l = o->x44;
        l->x78 = o->x4c;
        REFRESH(l);
    }
    fn_801CDE2C(o->x44, o->x50);
    fn_801400F4(o, &o->x44->base);

    {
        void *p = fn_800C42D8(0xAC);
        if (p != NULL) {
            p = fn_801CD0D0(p, 0x24, 0x90, 0x28, 0);
        }
        o->x48 = (Widget *)p;
    }
    if (o->x48 != NULL) {
        o->x48->refs++;
    }
    o->x48->x8 = 2;
    o->x48->x34 |= 0x10;
    o->x48->x24 = 4;
    fn_801400F4(o, o->x48);

    fn_8013FF00(o, o->x40);
    fn_80140234(o, bg, 0);
    fn_80140234(o, o->x40, 0);
    fn_80140234(o, &o->x44->base, 0);
    fn_80140234(o, o->x48, 1);
}
