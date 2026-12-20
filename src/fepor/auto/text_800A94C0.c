// Segment 0x800a94c0-0x800a9638 of fepor unit text_800A9488 (tools/carve.py).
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
#if TARGET_PC
extern "C" void fn_800A94C0(void *arg0, void *fe9_r4) {
#else
extern "C" void fn_800A94C0(void *arg0) {
#endif
    void fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80009C0C(f32);
    void fn_80007858(f32, f32);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007124(void *);
    s32 fn_80010B78(void *, s32, f32);
    struct Obj {
        u8 pad[4];
        virtual void *v0() = 0;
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
        virtual void v25() = 0;
        virtual void v26() = 0;
        virtual void v27() = 0;
        virtual void v28() = 0;
        virtual void v29() = 0;
    };
    extern s32 lbl_803674F0;
    extern f32 lbl_80369BA8;
    extern f32 lbl_80369C14;
    extern f32 lbl_80369BB0;
    extern f32 lbl_80369C18;
    struct {
        u8 buf[0x20];
        u16 w;
        u16 h;
    } sp;
    f32 x;
    Obj *self = (Obj *)arg0;

#if TARGET_PC /* r4 (the caller's second argument) passes through to this virtual (asm: r4 untouched before the bctrl; the callee reads it); a call without it leaves x1 garbage on the host (monkey campaign 9) */
    fe9_vcall<void>((void *)self, 0x4, 0x7C, fe9_r4);
#else
    self->v29();
#endif
    fn_8006ECCC(lbl_803674F0, sp.buf, 0x15);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8(lbl_80369BA8, lbl_80369BA8, (f32)sp.w, (f32)sp.h);
    fn_80007884();

    fn_8000A258();
    fn_80009C0C(lbl_80369C14);
    fn_8000A174(0, 0x13);
    fn_8000A248();
    x = (f32)(0xB3 - (fn_80010B78(self->v0(), -1, lbl_80369BB0) / 2));
    fn_80007898(6);
    fn_80007858(x, lbl_80369C18);
    fn_800076AC(0, 0, 0, 0xFF);
    fn_80007124(self->v0());
    fn_80007884();
}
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
extern "C" void fn_800A9B38(void *unused, void *parent, void *item);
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
