// Segment 0x8007a524-0x8007accc of fepor unit text_80074370 (tools/carve.py).
/* Functions from 0x80074370 to 0x8007C534, found by decomp-toolkit. */
#include "common.h"
#include "structs.h"
#pragma cplusplus on
struct PopupDrawObj {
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
virtual s16 v18() = 0;
};
#pragma cplusplus reset

static inline s32 get_B4D8_mode(u16 flags) {
 s32 mode=3;
 if(flags&2)mode=6;
 return mode;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
} Entry_80079300;
extern u8 D_802EF4C8[24];
extern u8 lbl_8036723A;
s32 fn_80024398();
void fn_8007A524(void *arg0, s32 arg1, s32 arg2);

void fn_80074370(void *arg0);


extern u8 lbl_80330D68[];
s32 fn_8007437C(void);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_800743B4(void *arg0, void *arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset
u32 fn_800745E8(void *arg0, void *arg1, u8 arg2);


s32 fn_80074758(s32 arg0, s32 arg1, void *arg2);
#pragma cplusplus on
extern "C" void fn_800747AC(void *arg0, s32 arg1, void *arg2);
#pragma cplusplus reset

s32 fn_8007485C(void);


s32 fn_80074864(void);


void *fn_8007486C(void *unused, void *arg1);


void fn_800748E8(void);


void fn_800749D4(void);


s32 fn_80074A28(void);


s32 fn_80074A30(void);


s32 fn_80074A38(void);
#pragma cplusplus on
extern "C" void fn_80074AA8(void *arg0);
#pragma cplusplus reset
s32 fn_80074ADC(void);
#pragma cplusplus on
extern "C" void fn_80074AE4(void *arg0, s32 arg1, void *arg2);
#pragma optimization_level 3
extern "C" s32 fn_80074B78(s32 arg0, s32 arg1, void *arg2);
#pragma optimization_level reset
extern "C" s32 fn_80074BA4(void *arg0);
#pragma cplusplus reset

void fn_80074C30(void *arg0);
#pragma cplusplus on
extern "C" void fn_80074C44(void *win, void *state);
#pragma cplusplus reset

void *fn_80074DDC(void);


extern s32 *fn_80037BD0(s32, u8);
extern u8 fn_8001C0C8(void *);
s32 fn_80074DEC(s32 arg0, s32 arg1, s32 arg2);
#pragma cplusplus on
extern "C" void fn_80074E4C(void *arg0, s32 arg1, void *arg2);


extern "C" s32 fn_80074EB0(s32 arg0, s32 arg1, void *arg2);
#pragma cplusplus reset
void fn_80074EDC(s32 arg0, void *arg1);


void fn_80074F0C(void *arg0);
#pragma cplusplus on
extern "C" void fn_80074F20(void *arg0, void *arg1);
#pragma cplusplus reset
void fn_800750D8(s32 arg0, void *arg1);


s32 fn_80075108(s32 arg0, s32 arg1, s32 arg2);
#pragma use_lmw_stmw on

s32 fn_80075178(void *arg0, void *arg1, void *arg2);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80075290(void *arg0, s32 arg1, void *arg2);
#pragma cplusplus reset

void fn_800752F4(void);


void fn_80075320(void);


s32 fn_8007534C(void);


void fn_80075364(void);


void fn_80075390(void);


s32 fn_800753BC(void);


void fn_800753D4(void);


void fn_80075400(void);


s32 fn_8007542C(void);


void fn_80075444(void);


void fn_80075470(void);


s32 fn_8007549C(void);


void fn_800754B4(void);


s32 fn_800754E0(void);


s32 fn_800754E8(void);


void fn_800754F0(void);


s32 fn_8007551C(void);


s32 fn_80075524(void);


void fn_8007553C(void);


s32 fn_80075568(void);


s32 fn_80075570(void);


void fn_80075578(void);


s32 fn_800755A4(void);


void fn_800755C8(void);


s32 fn_800755F4(void);


s32 fn_800755FC(void);


void fn_80075630(void);


s32 fn_8007565C(void);


s32 fn_80075664(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" s32 fn_80075784(void *arg0, void *arg1, s32 arg2);


extern "C" s32 fn_80075814(s32 arg0, s32 arg1, void *arg2);
#pragma cplusplus off
void fn_80075878(void);


void fn_800758A4(void);


s32 fn_800758D0(void);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80166AE8(s32, s32, s32, void *);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" s32 fn_80075930(void *arg0, void *arg1, void *arg2);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma cplusplus off

s32 fn_800759E8(void);
#pragma cplusplus on
extern "C" s32 fn_80075A9C(s32 arg0, void *arg1, void *arg2);
#pragma cplusplus reset
void fn_80075B54(void);


void fn_80075B80(void);


void fn_80075BAC(void);


void fn_80075BD8(void);


s32 fn_80075C04(void);


s32 fn_80075C78(void *arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80075DAC(void);


void fn_80075DD8(void);


s32 fn_80075E04(void);


s32 fn_80075EB4(void *arg0, void *arg1, void *arg2);


void fn_80075FB8(void);


void fn_80075FE4(void);


s32 fn_80076010(void);


s32 fn_800760B8(s32 arg0, s32 arg1, void *arg2);


s32 fn_800760E4(s32 arg0, s32 arg1, s32 arg2);
#pragma cplusplus on
#pragma optimization_level 3
extern "C" s32 fn_80076148(s32 arg0, s32 arg1, void *arg2);
#pragma optimization_level reset
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_80009B8C(s32);
extern "C" void fn_80009C0C(f32);
extern "C" void fn_8000A248(void);
extern "C" void fn_8000A258(void);
extern "C" s32 fn_800102BC(s32, f32);
extern "C" f32 fn_80023EE0(void *);
extern "C" void fn_80070F54(void *, void *, f32, f32);
extern "C" void fn_80071410(void *, void *, f32, f32);
extern "C" void fn_8007149C(void *, void *, f32, f32, s32, s32);
extern "C" void fn_80071740(void *, f32, f32, s32);
extern "C" void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
/* Draw the battle info window: title, body, optional text box, and battle HUD bits. */
extern "C" void fn_80076174(void *win, void *state);
#pragma cplusplus off
#pragma global_optimizer off
s32 fn_8007633C(void);
#pragma global_optimizer reset
#pragma cplusplus off
s32 fn_80076380(s32 arg0, s32 arg1, void *arg2);
#pragma global_optimizer off
void fn_80076398(void);
#pragma global_optimizer reset
s32 fn_800763DC(void *, s32, u8 *);


s32 fn_80076494(void);
#pragma global_optimizer off
s32 fn_800764B8(s32 a0, s32 a1, u8 arg2);
#pragma global_optimizer reset
s32 fn_80076574(s32 arg0, s32 arg1, void *arg2);


/* Show the move-limit overlay for the selected held item's attack range; no-op if menu flag +0x39 is set. */
s32 fn_800765BC(s32 unused0, s32 unused1, void *menu);


s32 fn_800766B0(void);


s32 fn_800766D4(void);


void fn_80076740(void);


void fn_8007676C(void);


s32 fn_80076798(void);


s32 fn_800767FC(void);


void fn_80076814(void);


void fn_80076840(void);


s32 fn_8007686C(void);


s32 fn_80076910(s32 arg0, s32 arg1, void *arg2);


s32 fn_8007693C(void);


s32 fn_80076970(void);


void fn_80076994(void);


void fn_800769C0(void);


s32 fn_800769EC(void);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" s32 fn_80076A88(s32 arg0, void *arg1, void *arg2);
#pragma use_lmw_stmw reset
#pragma cplusplus off
void fn_80076B3C(void);


void fn_80076B68(void);


s32 fn_80076B94(void);


s32 fn_80076C38(void);


void fn_80076C50(void);


void fn_80076C7C(void);


s32 fn_80076CA8(void);


s32 fn_80076D4C(void);


void fn_80076D64(void);


void fn_80076D90(void);


s32 fn_80076DBC(void);


s32 fn_80076E38(void);


s32 fn_80076E9C(void);


s32 fn_80076EB4(void);


void fn_80076F28(void);


void fn_80076F54(void);


s32 fn_80076F80(void);


void fn_80077008(void);


s32 fn_8007703C(s32 unused, s32 arg1);


void fn_80077074(void);


void fn_800770A0(void);


s32 fn_800770CC(void);


void fn_80077150(void);


s32 fn_80077184(s32 unused, s32 arg1);


void fn_800771BC(void);


void fn_800771E8(void);


s32 fn_80077214(void);


s32 fn_800772AC(s32 arg0, s32 arg1);


void fn_800772EC(void);


void fn_80077318(void);


s32 fn_80077344(void);


s32 fn_800773C8(void);


void fn_800773E0(void);


void fn_8007740C(void);


s32 fn_80077438(void);


s32 fn_8007749C(s32 arg0, s32 arg1);


void fn_800774DC(void);


void fn_80077508(void);


void fn_80077534(void);


s32 fn_80077560(void);


void fn_80077568(s8 *arg0);


s32 fn_80077574(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset


void fn_80077694(s8 *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" s32 fn_800776A0(void *arg0, void *arg1, void *arg2);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

s32 fn_800777D4(void);


void fn_800777DC(void);


void fn_80077808(void);


void fn_80077834(void);


void fn_80077860(void);


void fn_8007788C(void);


s32 fn_800778B8(void);


s32 fn_8007791C(void);


s32 fn_80077934(void);


void fn_8007793C(void);


void fn_80077968(void);


s32 fn_80077994(void);


s32 fn_80077A18(void);


s32 fn_80077A30(void);


void fn_80077A38(void);


void fn_80077A64(void);


s32 fn_80077A90(void);


s32 fn_80077B24(void);


void *fn_80077B3C(void);


s32 fn_80077B4C(void);


void fn_80077B54(void);


void fn_80077B80(void);


s32 fn_80077BAC(void);


s32 fn_80077C64(void);


void *fn_80077C7C(void);


s32 fn_80077C8C(void);


void fn_80077C94(void);


void fn_80077CC0(void);


s32 fn_80077CEC(void);


s32 fn_80077D70(void);


void *fn_80077D88(void);


s32 fn_80077D98(void);


void fn_80077DA0(void);


void fn_80077E00(void);


s32 fn_80077E60(void);


s32 fn_80077ED0(void);


void *fn_80077EE8(void);


s32 fn_80077EF8(void);


void fn_80077F00(void);


void fn_80077F2C(void);


s32 fn_80077F58(void);


s32 fn_80077FE0(void);


void *fn_80077FF8(void);


void fn_80078008(void);


void fn_80078034(void);


s32 fn_80078060(void);


s32 fn_800780E8(void);


void fn_80078100(void);


void fn_8007812C(void);


s32 fn_80078158(void);
#pragma global_optimizer off
s32 fn_80078224(void *arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma cplusplus reset
#pragma global_optimizer reset
/* Show move-limit overlay for the type-7 map-obj event at the UI cursor. */
s32 fn_80078334(void);


s32 fn_80078420(void);


void fn_80078444(void);


void fn_80078470(void);


s32 fn_8007849C(void);


s32 fn_800784B4(void);


s32 fn_800785E4(void);


s32 fn_80078618(void);


void fn_8007863C(void);


void fn_80078668(void);


s32 fn_80078694(void);


/* Return 0 if the UI unit has a weapon with in-range tile targets, else 3 (menu grayed). */
s32 fn_800786AC(void);


void fn_800787A0(void);


void fn_800787CC(void);


s32 fn_800787F8(void);


s32 fn_80078810(void);


void fn_80078904(void);


void fn_80078930(void);


s32 fn_8007895C(void);


s32 fn_800789B4(void);


void fn_800789CC(void);


void fn_800789F8(void);


s32 fn_80078A24(void);
#pragma cplusplus on
extern "C" s32 fn_80078AB8(s32 arg0, void *arg1, void *arg2);
#pragma cplusplus reset
void fn_80078B6C(void);


void fn_80078B98(void);


s32 fn_80078BC4(void);


s32 fn_80078C28(s32 arg0, s32 arg1);


void fn_80078C68(void);


void fn_80078C94(void);


s32 fn_80078CC0(void);


s32 fn_80078D48(s32 arg0, s32 arg1);


void fn_80078D88(void);


void fn_80078DB4(void);


s32 fn_80078DE0(void);


void fn_80078DF8(void);


s32 fn_80078E24(void *arg0);


s32 fn_80078E70(void *arg0);


s32 fn_80078E84(void *arg0);


s32 fn_80078E98(void *arg0);


s32 fn_80078EAC(void *arg0);


s32 fn_80078EFC(void *arg0);


s32 fn_80078F44(void *arg0);


s32 fn_80078F88(void *arg0);


s32 fn_80078FF0(void *arg0);


s32 fn_80079004(void *arg0);


s32 fn_80079018(void *arg0);


s32 fn_8007906C(void *arg0);


s32 fn_800790CC(void);


void fn_800790D4(s32 arg0, s32 arg1);


void fn_80079138(void *arg0);


void fn_80079198(s32 arg0, s32 arg1);


void fn_800791F0(s32 arg0, s32 arg1);


void fn_80079248(void*p);


void fn_80079300(void *arg0, s8 arg1);


void *fn_80079380(s8 arg0);


void fn_800793EC(void *arg0,s32 arg1);


void fn_8007947C(void *proc);


void fn_80079634(u8 *obj);
#pragma global_optimizer off
void fn_8007982C(s32 arg0);
#pragma global_optimizer reset
s32 fn_80079974(void *unused,void *parent);


void fn_80079B9C(void *unused, void *parent, void *node);


void fn_80079CD8(void *arg0);


void fn_80079E08(void *arg0);


void fn_80079E14(void *arg0);


void fn_80079F44(void *arg0);


void fn_80079F50(void *proc);


void fn_8007A024(void *arg0);


void fn_8007A198(void *arg0);


void fn_8007A1A4(void *arg0);


void fn_8007A2A0(void *arg0);


void fn_8007A2AC(void *arg0);


#if TARGET_PC
#ifdef __cplusplus
extern "C"
#endif
void fe9_node_over_hole(void);
#endif
void fn_8007A368(void *arg0);
#pragma dont_inline on
void fn_8007A46C(void *p);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8007A524(void *arg0, s32 arg1, s32 arg2) {
    void **fn_8006EDD8(void *, s32);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009EB0(void *, s32, u8, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_80007884(void);
    extern f64 lbl_803693C8;
    extern f32 lbl_803693D4;
    extern f64 lbl_803693F0;
    extern f32 lbl_803693EC;
    extern f32 lbl_80366E00;
    int w2;
    s32 h2;
    s16 x;
    s16 y;
    s32 mode;
    void *obj;
    void *info;
    void **pp;
    void *entry;
    register void *state;
    int w;
    int h;
    register u8 tint;
    u8 pad;
    f32 stackpad[4];

    mode = arg2;
    obj = *(void **)((u8 *)arg0 + 0x30);
    info = *(void **)((u8 *)obj + 0x34);
    if ((*(u16 *)((u8 *)info + 0x18) & 2) == 0) {
        mode -= 6;
    }
    if ((u32)(mode - 7) <= 1U || mode == 9) {
        if (*(u16 *)((u8 *)info + 0xC) == *(u16 *)((u8 *)info + 0x10)) {
            return;
        }
    }
    if (arg2 == 7) {
        x = *(u16 *)((u8 *)info + 0xC);
        y = *(u16 *)((u8 *)info + 0xE);
    } else {
        x = *(u16 *)((u8 *)info + 0x10);
        y = *(u16 *)((u8 *)info + 0x12);
    }
    switch (arg1) {
    case 0: break;
    case 1: case 3: mode++; break;
    case 2: mode += 2; break;
    }
    pp = fn_8006EDD8(*(void **)((u8 *)obj + 0x30), 0);
    entry = *pp;
    w = *(u16 *)((u8 *)entry + 2);
    h = *(u16 *)((u8 *)entry + 0);
    obj = *(void **)((u8 *)arg0 + 0x30);
    if ((*(u16 *)((u8 *)obj + 0x46) & 1) != 0) {
        x = (s16)(w - x);
    }
    x = (s16)((f32)x + (*(f32 *)((u8 *)obj + 0x38) - (f32)(w >> 1)));
    y = (s16)((f32)y + (*(f32 *)((u8 *)obj + 0x3C) - (f32)h));
    pp = fn_8006EDD8(*(void **)((u8 *)obj + 0x30), mode);
    entry = *pp;
    w2 = *(u16 *)((u8 *)entry + 2);
    h2 = *(u16 *)((u8 *)entry + 0);
    if ((*(u16 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x46) & 1) != 0) {
        x = (s16)(x - w2);
    }
    fn_8000A258();
    state = *(void **)((u8 *)arg0 + 0x30);
    obj = state;
    tint = *(u8 *)((u8 *)*(void **)((u8 *)obj + 0x34) + 0x1D);
    fn_80009D74(lbl_803693D4, lbl_803693D4, lbl_80366E00 + ((f32)(u32)tint / lbl_803693EC), *(f32 *)((u8 *)obj + 0x4C));
    obj = *(void **)((u8 *)arg0 + 0x30);
    fn_80009EB0(*(void **)((u8 *)obj + 0x30), mode, *(u8 *)((u8 *)obj + 0x40), 0x11);
    fn_8000A248();
    fn_80007898(1);
#if TARGET_PC /* eyes / mouth over the base's hole: no lines around them with MSAA (gx_aurora.cpp) */
    fe9_node_over_hole();
#endif
    if ((*(u16 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x46) & 1) != 0) {
        fn_80007838((f32)x, (f32)y, (f32)w2, lbl_803693D4);
        fn_80007818((f32)(x + w2), (f32)(y + h2), lbl_803693D4, (f32)h2);
    } else {
        fn_80007838((f32)x, (f32)y, lbl_803693D4, lbl_803693D4);
        fn_80007818((f32)(x + w2), (f32)(y + h2), (f32)w2, (f32)h2);
    }
    state = *(void **)((u8 *)arg0 + 0x30);
    obj = state;
    tint = *(u8 *)((u8 *)obj + 0x41);
    pad = *(u8 *)((u8 *)obj + 0x42);
    fn_800076AC(tint, tint, tint, pad);
    fn_80007884();
    (void)stackpad[0];
}

void fn_8007A8D8(void *arg0) {
    s32 fn_8000CEE4(s32);
    void **fn_8006EDD8(void *, s32);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009EB0(void *, s32, u8, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_80007884(void);
    extern f64 lbl_803693C8;
    extern f32 lbl_803693D4;
    extern f64 lbl_803693F0;
    extern f32 lbl_803693EC;
    extern f32 lbl_80366E00;
    double stackpad[2];
    s32 w2;
    s32 h2;
    s16 x;
    s16 y;
    s32 base;
    s32 mode;
    u8 *obj;
    void *info;
    void **pp;
    void *entry;
    s32 w;
    s32 h;
    u8 tint;
    f32 alpha;
    u8 pad;
    u16 flags;
    s32 timer;

    timer = *(s16 *)((u8 *)arg0 + 0x36);
    if (timer > 0) {
        *(s16 *)((u8 *)arg0 + 0x36) = (s16)(timer - 1);
        if (*(s16 *)((u8 *)arg0 + 0x36) == 0) {
            *(s16 *)((u8 *)arg0 + 0x36) = (s16)(fn_8000CEE4(8) + 1);
            *(s16 *)((u8 *)arg0 + 0x34) = (s16)((*(s16 *)((u8 *)arg0 + 0x34) + 1) & 3);
        }
    }

    obj = *(void **)((u8 *)arg0 + 0x30);
    base = 1;
    flags = *(u16 *)(obj + 0x46);
    info = *(void **)(obj + 0x34);
    x = *(u16 *)((u8 *)info + 0x14);
    y = *(u16 *)((u8 *)info + 0x16);
    if ((flags & 2) != 0) {
        base = 4;
    }
    mode = base;
    switch (*(s16 *)((u8 *)arg0 + 0x34)) {
    case 0:
        if ((flags & 0x20) != 0) {
            *(s16 *)((u8 *)arg0 + 0x36) = -1;
        }
        break;
    case 1:
    case 3:
        mode += 1;
        if ((flags & 0x40) != 0) {
            *(s16 *)((u8 *)arg0 + 0x36) = -1;
        }
        break;
    case 2:
        mode = base + 2;
        if ((flags & 0x80) != 0) {
            *(s16 *)((u8 *)arg0 + 0x36) = -1;
        }
        break;
    }

    obj = *(void **)((u8 *)arg0 + 0x30);
    pp = fn_8006EDD8(*(void **)(obj + 0x30), 0);
    entry = *pp;
    w = *(u16 *)((u8 *)entry + 2);
    h = *(u16 *)((u8 *)entry + 0);
    obj = *(void **)((u8 *)arg0 + 0x30);
    if ((*(u16 *)(obj + 0x46) & 1) != 0) {
        x = (s16)(w - x);
    }
    x = (s16)((f32)x + (*(f32 *)(obj + 0x38) - (f32)(w >> 1)));
    y = (s16)((f32)y + (*(f32 *)(obj + 0x3C) - (f32)h));
    pp = fn_8006EDD8(*(void **)(obj + 0x30), mode);
    entry = *pp;
    w2 = *(u16 *)((u8 *)entry + 2);
    h2 = *(u16 *)((u8 *)entry + 0);
    if ((*(u16 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x46) & 1) != 0) {
        x -= w2;
    }
    fn_8000A258();
    obj = *(void **)((u8 *)arg0 + 0x30);
    tint = *(u8 *)((u8 *)*(void **)(obj + 0x34) + 0x1D);
    alpha = *(f32 *)(obj + 0x4C);
    fn_80009D74(lbl_803693D4, lbl_803693D4, lbl_80366E00 + ((f32)(u32)tint / lbl_803693EC), alpha);
    obj = *(void **)((u8 *)arg0 + 0x30);
    fn_80009EB0(*(void **)(obj + 0x30), mode, *(u8 *)(obj + 0x40), 0x11);
    fn_8000A248();
    fn_80007898(1);
#if TARGET_PC /* eyes / mouth over the base's hole: no lines around them with MSAA (gx_aurora.cpp) */
    fe9_node_over_hole();
#endif
    if ((*(u16 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0x46) & 1) != 0) {
        fn_80007838((f32)x, (f32)y, (f32)w2, lbl_803693D4);
        fn_80007818((f32)(x + w2), (f32)(y + h2), lbl_803693D4, (f32)h2);
    } else {
        fn_80007838((f32)x, (f32)y, lbl_803693D4, lbl_803693D4);
        fn_80007818((f32)(x + w2), (f32)(y + h2), (f32)w2, (f32)h2);
    }
    obj = *(void **)((u8 *)arg0 + 0x30);
    tint = *(u8 *)(obj + 0x41);
    pad = *(u8 *)(obj + 0x42);
    fn_800076AC(tint, tint, tint, pad);
    fn_80007884();
    (void)stackpad[0];
}

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_8007ACCC(void *arg0);


void fn_8007ACE4(void *arg0);


void fn_8007AD08(void *arg0, s16 arg1, s16 arg2);


void fn_8007AD30(void *arg0, s32 arg1);


void fn_8007AD6C(void *arg0);


void fn_8007ADC8(s32 index);


/* Ease the face slot's tint (+0x41) toward the target; clear when the frame count finishes. */
void fn_8007AE18(void *proc);


void fn_8007AF00(void *arg0);


void fn_8007AF48(void *arg0);


void fn_8007B01C(void *arg0);


void fn_8007B044(void *arg0);


void fn_8007B104(void *arg0);


void fn_8007B128(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8007B1C4(void *arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4);


void fn_8007B4D8(s32 arg0, s32 arg1, u32 a2, void *a3);
#pragma opt_common_subs off
#pragma dont_inline off
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma opt_common_subs reset
#pragma global_optimizer reset
void fn_8007B990(void *arg0);


void fn_8007B9EC(void *arg0);


void *fn_8007BA4C(void *name, s32 flags);


void *fn_8007BC3C(s32 a, s32 b, s32 c, s32 d, s32 e);


void *fn_8007BD30(s32 index, void *name, s32 x, s32 y, u32 flags, s32 unused, void *parent);


void fn_8007C018(void *arg0);


void fn_8007C04C(void *arg0);


void fn_8007C318(s32 unused, u32 arg1);


void fn_8007C34C(void);
#pragma global_optimizer off
 void *fn_8007C378_Pick(void);

u8 *fn_8007C378(u8 *);
#pragma global_optimizer reset
void *fn_8007C3BC(void *arg0);


s32 fn_8007C3F8(void);


s32 fn_8007C400(void);


void fn_8007C408(void);


s32 fn_8007C484(void *arg0);


void fn_8007C4D4(void *arg0, s32 arg1);
#include "common.h"
#include "structs.h"

extern u16 lbl_802EF4C8[12];
extern s32 lbl_802EF4E0[];
extern void *fn_8001CB64(void *);
extern void *fn_800285C0(void *);
extern u16 lbl_8026C0B8[];
#include "global.h"
extern u8 D_802EF4C8[24];
extern u16 lbl_80288CAC;
#include "global.h"
extern void* (*fn_80024398_ptr)(void*, s32, s32);

extern u16 lbl_80288CAC;
#include "common.h"
#include "structs.h"
extern u16 lbl_80312040[8];
#include <common.h>

extern u16 lbl_802EF4C8[12];
extern s32 lbl_802EF4E0[502];
#include "global.h"
