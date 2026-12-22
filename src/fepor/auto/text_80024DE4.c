// Segment 0x80024de4-0x80025338 of fepor unit text_80024D74 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_800233D0.c (tools/cut_fepor.py).
/* Functions from 0x8001EEEC to 0x80028864, found by decomp-toolkit. */
#include "common.h"
static inline void UiCtx_Put0(void **p, void *v) { *p = v; }
#pragma cplusplus on
struct MenuSelection24768 { u8 pad[0x40]; u8 index; };
struct MenuController24768 { u32 pad;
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
virtual void v11(void *) = 0;
virtual void v12(void *) = 0;
virtual void v13(void *) = 0;
virtual u32 v14(void *) = 0;
virtual void v15() = 0;
virtual void v16() = 0;
virtual void v17() = 0;
virtual void v18() = 0;
virtual void v19() = 0;
virtual void v20() = 0;
virtual void v21() = 0;
virtual void v22() = 0;
virtual void v23() = 0;
virtual void v24() = 0;
virtual void v25() = 0;
virtual void v26() = 0;
virtual void * v27() = 0;
virtual void * v28() = 0;
};
struct MenuItem24768 {
virtual void v0() = 0;
virtual void v1() = 0;
virtual void * v2() = 0;
virtual void v3() = 0;
virtual void v4() = 0;
virtual void v5() = 0;
virtual void v6() = 0;
virtual void v7() = 0;
virtual void v8() = 0;
virtual void v9() = 0;
virtual void v10() = 0;
virtual void v11() = 0;
virtual void v12() = 0;
virtual void v13() = 0;
virtual void v14() = 0;
virtual void v15(void *,void *) = 0;
virtual void * v16(void *) = 0;
};
#pragma cplusplus off

typedef struct {
    s32 field_0x0;
    s32 field_0x4;
    s32 field_0x8;
    s32 field_0xC;
    s32 field_0x10;
    s32 field_0x14;
    s32 field_0x18;
    s32 field_0x1C;
    s32 field_0x20;
    s32 field_0x24;
    s32 field_0x28;
    s32 field_0x2C;
    s32 field_0x30;
    s32 field_0x34;
    s32 field_0x38;
} Actor;

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma fp_contract off
#pragma global_optimizer off

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer reset

u8 *fn_8001FC7C(void *arg0, u8 *arg1, s8 arg2, s8 arg3);

extern u8 lbl_80366DB8[8];
s32 fn_8000CEE4(s32);

#pragma optimization_level 2
#pragma scheduling on

#pragma scheduling reset
#pragma optimization_level reset

extern u16 jumptable_80284514[12];

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
#pragma fp_contract on

typedef struct {
    s32 width;
    s32 height;
    u8 pad8[5];
    u8 unitMap[0x6100];
    u8 pad1;
    s16 costMap[0x4040];
    s8 fogMap[64];
} Map_802CA518;
extern Map_802CA518 lbl_802CA518;

f32 fn_800233D0(void *arg0, s8 arg1, s8 arg2, u8 arg3);
#pragma fp_contract on
f32 fn_80023430(void *arg0, f32 x, f32 y);
#pragma fp_contract reset
extern f32 lbl_80368D8C;
#pragma global_optimizer off
#pragma use_lmw_stmw on
/* Clear directional edge flags on tiles whose neighbor height samples are nearly coplanar. */
void fn_800237A0(void *map);
#pragma push
#pragma opt_common_subs off
void fn_80023A4C(void *arg0);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
#pragma opt_propagation off
void fn_80023B80(void *arg0);
#pragma pop
#pragma global_optimizer on
void fn_80023D14(void *arg0);
#pragma use_lmw_stmw reset
#pragma global_optimizer on
void fn_80023DC0(void);


void fn_80023DE8(void);


void fn_80023E18(void *);


s16 fn_80023E38(void);


s16 fn_80023E84(void);


void fn_80023ED0(void);
#pragma cplusplus on
extern "C" f32 fn_80023EE0(void *arg0);
#pragma cplusplus on
#pragma push
#pragma optimization_level 3
void fn_80023FF4(u8 *self);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
#pragma cplusplus off
void *fn_800241C8(void *arg0);
#pragma cplusplus on
extern "C" M2C_UNK fn_80007124();
extern "C" M2C_UNK fn_8000727C(f32);
extern "C" M2C_UNK fn_80007290(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80007858(f32, f32);
extern "C" M2C_UNK fn_80007884();
extern "C" M2C_UNK fn_80007898(M2C_UNK);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_8000A174(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8000A248();
extern "C" M2C_UNK fn_8000A258();
extern "C" void fn_80024214(void *unused, void *parent, void *item);
#pragma cplusplus on
extern "C" void fn_80024364(void *arg0);
#pragma cplusplus off
s32 fn_80024390(void);
#pragma cplusplus on
extern "C" void *fn_8000CA64(u8 *, void * = 0);
#pragma cplusplus off
u8 *fn_8000CAF0(void *, void *);
u8 fn_8000B920(void *);
void *fn_8000B908(u8);
void fn_801475FC(void *, s32);

#pragma cplusplus on
struct UiMenuDefinition {
    u8 pad[4];
    virtual void v0() = 0;
    virtual u8 v1() = 0;
    virtual void v2() = 0;
    virtual void v3(void *) = 0;
    virtual void v4() = 0;
    virtual void v5(void *) = 0;
    virtual void v6() = 0;
    virtual void v7(void *, u8) = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void *v15(s32) = 0;
    virtual s32 v16() = 0;
    virtual s32 v17() = 0;
    virtual s32 v18() = 0;
    virtual s32 v19() = 0;
    virtual s32 v20() = 0;
    virtual s32 v21() = 0;
    virtual s32 v22() = 0;
    virtual s32 v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual u32 v26() = 0;
};
struct UiMenuEntry {
    virtual void i0() = 0;
    virtual void i1() = 0;
    virtual void i2() = 0;
    virtual void i3() = 0;
    virtual void i4() = 0;
    virtual void i5() = 0;
    virtual void i6() = 0;
    virtual s32 i7(void *, u8) = 0;
};

static inline void Ui_BuildMenuItems(UiMenuDefinition *menu, u8 *object, s32 accumulator)
{
    extern u8 lbl_80284588[];
    void *item;
    s32 status;
    u8 *holder;
    s32 value;
    s32 cursor;

    cursor = 0;
    object[0x60] = accumulator;
    *(s8 *)(object + 0x62) = -1;

    while (1) {
        item = menu->v15(cursor);

        if (item == NULL) {
            break;
        }

        status = ((UiMenuEntry *)item)->i7(item, (u8)cursor);

        if ((u8)status != 3) {
            if ((u8)status == 1) {
                if ((s8)object[0x62] < 0) {
                    object[0x62] = object[0x60];
                }
                status = 0;
            }

            holder = (u8 *)fn_8000CAF0(lbl_80284588, object);

            *(void **)(holder + 0x34) = item;
            holder[0x3A] = (u8)cursor;
            holder[0x3B] = object[0x60];
            holder[0x39] = (u8)status;

            *(s16 *)(holder + 0x30) = menu->v16();

            value = menu->v17();
            *(s16 *)(holder + 0x32) = accumulator + value;

            *(u32 *)(holder + 0x3C) = 0;

            value = menu->v20();
            accumulator += value;

            value = fn_8000B920(holder);

            {
                s8 slot = (s8)object[0x60];
                object[0x60]++;
                object[0x40 + slot] = (u8)value;
            }
        }
        cursor++;
    }

    if ((s8)object[0x62] < 0) {
        object[0x62] = 0;
    }
    *(void **)(object + 0x3C) = menu;

    *(s16 *)(object + 0x30) = menu->v21();
    *(s16 *)(object + 0x32) = menu->v22();
    *(s16 *)(object + 0x34) = menu->v18();

    value = menu->v19();
    if ((s16)value != 0) {
        *(s16 *)(object + 0x36) = menu->v19();
    } else {
        s32 dimension = menu->v20() * (s8)object[0x60];
        s32 height = menu->v17();
        *(s16 *)(object + 0x36) = height + dimension;
    }
}

extern "C" void *fn_80024398(void *arg0, void *arg1, u32 arg2);

extern "C" void fn_800246E0(void *arg0);
#pragma cplusplus reset

void fn_80024728(void *arg0);
#pragma cplusplus on
extern "C" void fn_80024734(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
extern "C" void fn_80024768(void *arg0);
#pragma pop
#pragma cplusplus on
extern "C" s32 fn_80024B6C(void *unused, u8 *obj);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

#pragma cplusplus reset
void fn_80024D18(s32 unused, void *arg1);


extern u32 lbl_80367240;
#pragma cplusplus on
#pragma opt_strength_reduction off
extern "C" void fn_80024D74(s32 unused, void *arg1);
#pragma opt_strength_reduction reset
#if TARGET_PC /* mouse.cpp: hover / click on the entries (docs/port/P7_APP.md "Mouse") */
extern "C" int fe9_mouse_menu_local(int x, int y, float *lx, float *ly);
extern "C" void fe9_mouse_menu_entry(int i, int x, int y, int rowH, int w, int hit);
extern "C" void fe9_mouse_menu_miss(void);
#endif
extern "C" void fn_80024DE4(s32 unused, void *arg1) {
    void *fn_8000B908(u8);
    void fn_801475FC(void *, s32);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, void *, f32, f32);
    void fn_80167190(void *, void *, f32, f32);
    extern u8 lbl_80268D90[];
    extern u8 lbl_80330D68[];
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void *v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14(void *, void *) = 0;
        virtual void v15(void *, void *) = 0;
        virtual void *v16(void *) = 0;
    };
    struct Node {
        u8 pad30[0x30];
        s16 x;
        s16 y;
        Obj *obj;
    };
    u32 trig;
    u32 *pad;
    u32 held;
    u32 pressed;
    u8 sel;
    Node *node;
    Node *node2;
    void *ret;
    f32 f31;
    f32 f30;
    u8 *p;

    pad = *(u32 **)&lbl_80367240;
    trig = pad[3];
    sel = *(u8 *)((u8 *)arg1 + 0x62);
    held = pad[1];
    pressed = held & (pad[2] ^ held);
    *(u8 *)((u8 *)arg1 + 0x63) = sel;
    if (trig & 0x08000008) {
        if (*(s8 *)((u8 *)arg1 + 0x62) == 0) {
            if (pressed != trig) {
                goto end;
            }
            *(u8 *)((u8 *)arg1 + 0x62) = *(u8 *)((u8 *)arg1 + 0x60);
        }
        (*(u8 *)((u8 *)arg1 + 0x62))--;
    }
    if (trig & 0x04000004) {
        if (*(s8 *)((u8 *)arg1 + 0x62) == *(s8 *)((u8 *)arg1 + 0x60) - 1) {
            if (pressed != trig) {
                goto end;
            }
            *(s8 *)((u8 *)arg1 + 0x62) = -1;
        }
        (*(u8 *)((u8 *)arg1 + 0x62))++;
    }
#if TARGET_PC
    /* the entry under the mouse: entry i spans the highlight fn_80025068 draws on it: its
       node's y and the definition's row height (v20), the menu's width (+0x34) */
    if (!(trig & 0x0C00000C)) {
        struct Ctl {   /* the menu's definition (+0x3C), as fn_80025068 calls it */
            u8 pad[4];
            virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
            virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
            virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
            virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
            virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
            virtual s16 v20() = 0;   /* the highlight's (row) height */
        };
        f32 lx, ly;
        int r = fe9_mouse_menu_local(*(s16 *)((u8 *)arg1 + 0x30) + fe9_wide_menu_shift(arg1), *(s16 *)((u8 *)arg1 + 0x32), &lx, &ly);
        if (r) {
            int n = *(s8 *)((u8 *)arg1 + 0x60), hit = -1, i;
            int rowH = (*(Ctl **)((u8 *)arg1 + 0x3C))->v20();
            int w = *(s16 *)((u8 *)arg1 + 0x34);
            if (w <= 0) w = 160;
            for (i = 0; i < n && i < 32; i++) {
                Node *a = (Node *)fn_8000B908(((u8 *)arg1)[0x40 + i]);
                int y0 = a->y, y1 = y0 + (rowH > 0 ? rowH : 16);
                if (ly >= y0 && ly < y1 && lx >= a->x - 24 && lx < w + 8) hit = i;
                if (r == 2) fe9_mouse_menu_entry(i, a->x, y0, rowH, w, hit == i);
            }
            if (hit >= 0) *(s8 *)((u8 *)arg1 + 0x62) = (s8)hit;
            else if (r == 2) fe9_mouse_menu_miss();
        }
    }
#endif
    if (*(s8 *)((u8 *)arg1 + 0x62) != *(s8 *)((u8 *)arg1 + 0x63)) {
        p = (u8 *)arg1;
        p += *(s8 *)((u8 *)arg1 + 0x63);
        node = (Node *)fn_8000B908(p[0x40]);
        node->obj->v15(arg1, node);
        p = (u8 *)arg1;
        p += *(s8 *)((u8 *)arg1 + 0x62);
        node = (Node *)fn_8000B908(p[0x40]);
        node->obj->v14(arg1, node);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            p = (u8 *)arg1;
            p += *(s8 *)((u8 *)arg1 + 0x62);
            node = (Node *)fn_8000B908(p[0x40]);
            f31 = (f32)(*(s16 *)((u8 *)arg1 + 0x30) + node->x);
            p = (u8 *)arg1;
            p += *(s8 *)((u8 *)arg1 + 0x62);
            node = (Node *)fn_8000B908(p[0x40]);
            f30 = (f32)(*(s16 *)((u8 *)arg1 + 0x32) + node->y);
            p = (u8 *)arg1;
            p += *(s8 *)((u8 *)arg1 + 0x62);
            node = (Node *)fn_8000B908(p[0x40]);
            ret = node->obj->v2();
            if (ret != NULL) {
                fn_80167190(lbl_80330D68, ret, f31, f30);
            } else {
                p = (u8 *)arg1;
                p += *(s8 *)((u8 *)arg1 + 0x62);
                node2 = (Node *)fn_8000B908(p[0x40]);
                fn_80166DD0(lbl_80330D68, node2->obj->v16(node2), f31, f30);
            }
        }
        fn_801475FC(lbl_80268D90 + 0x71, 0x64);
    }
end:
    ;
}

#pragma push
#pragma optimization_level 4
#pragma cplusplus on
extern "C" void fn_80025068(void *arg0, void *arg1) {
    struct Model {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void v18() = 0;
        virtual void v19() = 0;
        virtual s16 v20() = 0;
        virtual void v21() = 0;
        virtual void v22() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual f32 v25() = 0;
    };
    void *fn_8000B908(u8);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800072B0(s32 *, s32 *, s32 *, s32 *);
    void fn_80007884(void);
    extern f32 lbl_80368DA8;
    extern f32 lbl_80368DAC;
    extern s32 lbl_80368DA0;
    extern s32 lbl_80368DA4;
    extern u32 lbl_8036C410;
    extern u32 lbl_8036C414;

    u8 *self;
    u8 *entity;
    s16 value;
    s32 selected;
    s32 width;
    s16 height;
    f32 z;
    f32 px;
    f32 py;
    f32 ph;
    s32 color0;
    s32 color1;
    s32 color2;
    s32 color3;

    (void)arg0;
    self = (u8 *)arg1;

    selected = (s8)self[0x62];
    entity = (u8 *)fn_8000B908(self[0x40 + selected]);

    value = *(s16 *)(self + 0x3A);
    width = *(s16 *)(entity + 0x32);

    if (value < 0) {
        *(s16 *)(self + 0x3A) = (s16)width;
    } else {
        *(s16 *)(self + 0x3A) = (s16)((value + width) / 2);
    }

    fn_8000A258();

    z = M2C_FIELD(self, Model **, 0x3C)->v25();
    fn_80009D74((f32)M2C_FIELD(self, s16 *, 0x30), (f32)M2C_FIELD(self, s16 *, 0x32), z - lbl_80368DA8, lbl_80368DA8);

    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(3);

    fn_800077D8(lbl_80368DAC, (f32)M2C_FIELD(self, s16 *, 0x3A), (f32)M2C_FIELD(self, s16 *, 0x34), (f32)M2C_FIELD(self, Model **, 0x3C)->v20());

    fn_800075D8();

    color3 = lbl_80368DA4;
    color2 = lbl_80368DA0;
    color1 = lbl_8036C414;
    color0 = lbl_8036C410;

    fn_800072B0(&color0, &color1, &color2, &color3);
    fn_80007884();
}
#pragma pop
#pragma cplusplus off

#pragma cplusplus on
extern "C" void fn_800251EC(s32 unused, void *node) {
    /* Draw a menu node as a dimmed Prim2D quad; soft corner alphas, extra dim if flags 0x2D/0x2E set. */
    void fn_800072B0(s32 *, s32 *, s32 *, s32 *);
    void fn_800075D8(void);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B8C(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    struct Model {
        u8 pad[4];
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
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void v18() = 0;
        virtual void v19() = 0;
        virtual void v20() = 0;
        virtual void v21() = 0;
        virtual void v22() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual f32 v25() = 0;
    };
    extern s32 lbl_80368D90;
    extern s32 lbl_80368D94;
    extern s32 lbl_80368D98;
    extern s32 lbl_80368D9C;
    extern f32 lbl_80368DA8;
    s32 colorTL;
    s32 colorTR;
    s32 colorBL;
    s32 colorBR;
    u8 fullyLit;
    f32 z;

    (void)unused;
    fn_8000A258();
    z = M2C_FIELD(node, Model **, 0x3C)->v25();
    fn_80009D74((f32) M2C_FIELD(node, s16 *, 0x30), (f32) M2C_FIELD(node, s16 *, 0x32), z, lbl_80368DA8);
    fn_8000A174(0, 0x12);
    fullyLit = 0;
    if ((u8) M2C_FIELD(node, u8 *, 0x2D) == 0 && (u8) M2C_FIELD(node, u8 *, 0x2E) == 0) {
        fullyLit = 1;
    }
    if (fullyLit == 0) {
        fn_80009B8C(0x50);
    }
    fn_8000A248();
    fn_80007898(3);
    fn_800077D8(0.0f, 0.0f, (f32) M2C_FIELD(node, s16 *, 0x34), (f32) M2C_FIELD(node, s16 *, 0x36));
    fn_800075D8();
    colorBR = lbl_80368D9C;
    colorBL = lbl_80368D98;
    colorTR = lbl_80368D94;
    colorTL = lbl_80368D90;
    fn_800072B0(&colorTL, &colorTR, &colorBL, &colorBR);
    fn_80007884();
}

extern "C" void fn_80025338(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset
s32 fn_80025440(void);


s32 fn_80025478(void);
#pragma cplusplus on
extern "C" void fn_800254B0(void *arg0);
#pragma cplusplus reset
void *fn_800254DC(void);
#pragma cplusplus on
extern "C" void fn_800254EC(void *arg0);
#pragma cplusplus reset
void *fn_80025518(void);


void *fn_80025528(void);


s32 fn_80025538(void);


s32 fn_80025540(void);


s32 fn_80025548(void);


s32 fn_80025550(void);


s32 fn_80025558(void);


s32 fn_80025560(void);


s32 fn_80025568(void);


s32 fn_80025570(void);


s32 fn_80025578(void);


s32 fn_80025580(void);


s32 fn_80025588(void);


s32 fn_80025590(void);


s32 fn_80025598(void);


s32 fn_800255A0(void);


s32 fn_800255A8(s32 **arg0, s32 arg1);


void fn_800255B8(void);


f32 fn_800255BC(void);


s32 fn_800255C4(void);


s32 fn_800255CC(void);


void fn_800255D4(void);


s32 fn_800255D8(void);


s32 fn_800255E0(void);


void fn_800255E8(void);


s32 fn_800255EC(void);


void *fn_800255F4(void);


s32 fn_80025604(void);


s32 fn_8002560C(void);


void *fn_80025614(void);


void fn_80025624(void *arg0, s8 arg1);


void fn_80025680(void *arg0, s32 arg1);


void fn_80025690(void *arg0, s32 arg1);


void fn_800256A0(void *arg0, s32 arg1);


void fn_800256CC(void *pad);


extern u8 lbl_802EF438[144];
void *fn_8002595C(s32 arg0);
#pragma use_lmw_stmw on
void fn_80025970(void);

void fn_80025BA0(void);


/* Read a two-unit record from stream: deployment ids become lbl_802B14E4 pointers, then trailing bytes. */
void fn_80025C5C(void *dst, s32 stream);


/* Serialize a unit pair: unit ids then the trailing byte fields. */
void fn_80025DCC(void *pair, s32 stream);


s32 fn_80025F0C(s8 arg0, s8 arg1, s32 arg2);


void fn_80025FA4(void *arg0);


void fn_80025FC8(void);


void fn_80025FF0(void *arg0);


void fn_80026054(s32 arg0);


s32 fn_8002609C(s32 arg0);


void fn_80026130(void);


void fn_80026194(s32 arg0);


void fn_80026204(void);


void fn_8002626C(void);
#pragma use_lmw_stmw on
void fn_8002629C(s32 *ctx, s32 parent);
#pragma use_lmw_stmw reset
extern u8 lbl_802847EC[16];
void fn_80026374(s32 arg0);


void fn_800263A0(void *arg0);


void fn_800264BC(s32 *arg0, s32 arg1);


extern u8 lbl_802847C8[16];
void fn_80026544(s32 arg0);


void fn_80026570(void *arg0);


void fn_8002662C(void);


void fn_8002666C(void *arg0);
#pragma global_optimizer off
void fn_80026678(void *arg0);
#pragma global_optimizer on
void fn_800266E4(s32 arg0);
#pragma opt_common_subs off
void fn_80026724(void *arg0);
#pragma opt_common_subs reset
void fn_80026770(void *arg0,u8 *arg1);


void fn_800267A0(s32 arg0);


void fn_800267F8(s32 arg0);


void fn_80026850(s32 arg0);


s32 fn_800268A8(s32 arg0);


void fn_80026994(void);


s32 fn_800269C0(s32 arg0);


void fn_80026A54(void);


s32 fn_80026A80(s32 arg0);


/* If a living player combatant has weapon-help flagged, open its weapon-kind help; else 0. */
s32 fn_80026AF4(s32 parent);


s32 fn_80026BD0(s32 arg0);


/* If the opponent is a player unit, offer the active combatant's droppable item. */
s32 fn_80026D24(s32 parent);


void fn_80026E2C(s32 arg0);


void fn_80026E88(s32 arg0);


void fn_80026F08(void);


void fn_80026F5C(void *arg0);


void fn_80026FA0(void *arg0);


void fn_80027038(u8 *arg0);
#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma use_lmw_stmw on
s32 fn_800271C8(void *arg0, void *proc);
#pragma use_lmw_stmw reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
void fn_80027F98(void *arg0, u8 arg1);


void fn_8002807C(void *arg0);


void fn_800280C8(void *arg0, s32 arg1, s32 arg2);


void fn_80028160(void *arg0);


void fn_800281D8(void *arg0);


s32 fn_800281F4(void *arg0);


void fn_8002833C(void *arg0, void *arg1);
#pragma peephole off
void fn_800283C8(void *arg0, void *arg1);
#pragma peephole reset
void fn_8002846C(void *arg0);


/* Classify whether a unit can act on the current phase; returns reason code 0-6. */
s32 fn_800284B4(void *unit);
#pragma global_optimizer off
u32 *fn_800285C0(void *arg0);
#pragma scheduling off
void fn_800285EC(void *);
#pragma scheduling reset
void fn_8002863C(void);


extern u8 lbl_80284668[];
s32 fn_80028640(void);


void fn_80028674(void);


void fn_80028694(void);


void fn_800286C8(void *arg0);
#pragma global_optimizer off
void fn_80028724(void);
#pragma global_optimizer reset
void fn_80028794(void);


void fn_800287E4(void);


void fn_80028824(s32 arg0);


s32 fn_80028854(void);

extern u8 lbl_802EF438[];
#include "common.h"
#include "unit.h"

s32 func_80025338(struct Unit* unit);
#include "global.h"
#include "ef.h"

extern u8 lbl_80330EAC[0x1000];
extern u8 lbl_80268E40[];
extern u16 lbl_80368DA0;
extern u16 lbl_80368DA4;
extern u16 lbl_80368DAC;
extern u16 lbl_80368DA8;
extern u32 lbl_8036C410;
extern u32 lbl_8036C414;
