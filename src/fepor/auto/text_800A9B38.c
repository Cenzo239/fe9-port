// Segment 0x800a9b38-0x800a9c5c of fepor unit text_800A9488 (tools/carve.py).
/* Functions from 0x800A9488 to 0x800AD1F4, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
extern "C" void fn_8001C76C(void *);
extern "C" void fn_8001C5F8(void *, s32);
struct ItemABA {
    u32 unk0, unk4;
    ItemABA() { fn_8001C76C(this); }
    ~ItemABA() { fn_8001C5F8(this, -1); }
};
#pragma cplusplus reset

#pragma use_lmw_stmw on

typedef struct {
    u8 flag : 1;
    u8 unk : 7;
} Entry9Bits;

static inline void *fn_800AA794_helper(void) {
    extern u8 lbl_802B14E4[101760];
    extern u8 lbl_802CA518[151280];
    extern u8 lbl_80330708[1400];
    s8 sx = *(float *)&lbl_80330708[0x524];
    s8 sy = *(float *)&lbl_80330708[0x528];
    u8 id = lbl_802CA518[sx + (sy << 6) + 0xD];
    if (id != 0) {
        return &lbl_802B14E4[(id - 1) * 0x280];
    }
    return NULL;
}

void *fn_800A9488(void);


s32 fn_800A9498(void);


s32 fn_800A94A0(void);


s32 fn_800A94A8(void);


s32 fn_800A94B0(void);


s32 fn_800A94B8(void);
#pragma cplusplus on
extern "C" void fn_800A94C0(void *arg0);
#pragma cplusplus reset

void *fn_800A9638(void);


s32 fn_800A9648(void);


void *fn_800A9670(void);


s32 fn_800A9680(void);


void *fn_800A96A8(void);


s32 fn_800A96B8(void);


s32 fn_800A96C0(void);


s32 fn_800A96C8(void);


s32 fn_800A96D0(void);


s32 fn_800A96D8(void);


s32 fn_800A9710(void);
#pragma cplusplus on
extern "C" M2C_UNK fn_800072B0(s32 *, s32 *, s32 *, s32 *, s32, s32, s32);
extern "C" M2C_UNK fn_800075D8();
extern "C" M2C_UNK fn_800077D8(f32, f32, f32, f32);
extern "C" M2C_UNK fn_80007884();
extern "C" M2C_UNK fn_80007898(M2C_UNK);
extern "C" M2C_UNK fn_80009B8C(M2C_UNK);
extern "C" M2C_UNK fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_8000A174(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8000A248();
extern "C" M2C_UNK fn_8000A258();
extern "C" void fn_8001019C(s32, s32, s32, void *, ...);
extern "C" void fn_800A9728(M2C_UNK arg0, void *arg1);


extern "C" void fn_800A9950(void *unused, void *node);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void *fn_800A9AFC(void);


s32 fn_800A9B0C(void);
#pragma cplusplus on
extern "C" void fn_800A9B38(void *unused, void *parent, void *item) {
    /* Draw options-menu item text in black via Prim2D under the parent transform. */
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    void fn_800076AC(s32, s32, s32, s32);
#if TARGET_PC
    void fn_80007124(u8 *);
#else
    void fn_80007124(void);
#endif
    void fn_8000727C(f32);
    void fn_80007884(void);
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
    struct Drawer {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
#if TARGET_PC
        virtual void *v4(void *) = 0;
#else
        virtual void v4(void *) = 0;
#endif
    };
    extern f32 lbl_80369BB0;
    extern f32 lbl_80369C20;
    extern f32 lbl_80369C24;

    (void)unused;
    fn_8000A258();
    fn_80009D74((f32) M2C_FIELD(parent, s16 *, 0x30), (f32) M2C_FIELD(parent, s16 *, 0x32),
        M2C_FIELD(parent, Model **, 0x3C)->v25() - lbl_80369C20, lbl_80369BB0);
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_80007898(5);
    fn_80007858((f32) M2C_FIELD(item, s16 *, 0x30), (f32) M2C_FIELD(item, s16 *, 0x32));
    fn_800076AC(0, 0, 0, 0xFF);
#if TARGET_PC
    /* round 17 (zarg): r3 at the bl is the result of the drawer's v4 (slot 0x18), the
       item's text, which fn_80007124 copies into the draw list */
    fn_80007124((u8 *)M2C_FIELD(item, Drawer **, 0x34)->v4(item));
#else
    M2C_FIELD(item, Drawer **, 0x34)->v4(item);
    fn_80007124();
#endif
    fn_8000727C(lbl_80369C24);
    fn_80007884();
}
#pragma cplusplus reset

void *fn_800A9C5C(void);


s32 fn_800A9C6C(s32 unused, void *arg1);


void *fn_800A9C9C(void);


s32 fn_800A9CAC(void);


void *fn_800A9CE0(void);


s32 fn_800A9CF0(void);


void *fn_800A9D24(void);


s32 fn_800A9D34(void);


void *fn_800A9D90(void);


s32 fn_800A9DA0(void);


void *fn_800A9DC8(void);


s32 fn_800A9DD8(void);


void *fn_800A9E00(void);


s32 fn_800A9E10(void *arg0);


void fn_800A9EA0(void *arg0, void *parent, void *item);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_800AA078(void *arg0);


void fn_800AA134(void);


void fn_800AA15C(void);


u32 *fn_8000C0C0(u32 arg0);
s32 fn_800AA188(void);


void fn_800AA1CC(void);


void fn_800AA208(void);


void fn_800AA244(void);


s32 fn_800AA268(void *arg0);


void fn_800AA27C(void *arg0);



s32 fn_800AA288(s32 arg0);

s32 fn_800AA304(s8 arg0, s8 arg1);


void fn_800AA3C0(void);


/* Build and show the selected unit's move-range overlay (refresh or first setup). */
void fn_800AA4F8(void *unit);


void *fn_800AA5F0(void *unit);


s32 fn_800AA76C(s32 arg0, s32 arg1, s32 arg2);


void *fn_800AA794(void);


void fn_800AA80C(void *arg0);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_800AA89C(void *arg0);
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

void fn_800AAB3C(void *arg0);


void fn_800AAC64(void *arg0);
#pragma opt_strength_reduction off
void fn_800AACDC(void *unit);
#pragma opt_strength_reduction reset
void fn_800AAE78(void *arg0, s8 arg1, s8 arg2, s8 arg3);
#pragma use_lmw_stmw on
void fn_800AB2A4(void *arg0);


void fn_800AB5DC(void *arg0);


void fn_800AB73C(void *);


void fn_800AB75C(void *arg0);
#pragma cplusplus on
#pragma opt_strength_reduction off
extern "C" void *fn_8001C4FC(void *, void *);
extern "C" void fn_8001D580(void *);
#pragma cplusplus off
void fn_800ABA3C(void);

void fn_800ABE74(void *arg0);


void fn_800AC0C0(void *arg0);
#pragma global_optimizer off
void fn_800AC400(u8 *arg0);
#pragma global_optimizer on
void fn_800AC5DC(void *arg0);
#pragma opt_common_subs off
void fn_800AC810(void *arg0);

void fn_800ACBD8(void *arg0);
#pragma optimization_level reset
void fn_800ACCF8(void *);
#pragma use_lmw_stmw on
void fn_800ACD18(void *arg0);
#include "common.h"

#pragma use_lmw_stmw on

extern u8 lbl_80312ACC[];
