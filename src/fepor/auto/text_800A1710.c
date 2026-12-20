// Segment 0x800a1710-0x800a1d28 of fepor unit text_800A022C (tools/carve.py).
/* Functions from 0x8009F85C to 0x800A399C, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
s32 fn_80047178__pt(void *, s32, s32) __asm__(FE9_SYM_PFX "fn_80047178");
void fn_80049D08__pt(s32) __asm__(FE9_SYM_PFX "fn_80049D08");
s32 fn_80040844__pt(void *) __asm__(FE9_SYM_PFX "fn_80040844");
void fn_80049D30__pt(s32) __asm__(FE9_SYM_PFX "fn_80049D30");
#endif

static inline u8 *MenuCmd_FindStatus(s32 slot) {
    void *fn_800AA794(void);
    void *fn_80105C5C(void *, u8);
    u8 *unit = fn_800AA794();
    s32 count = 0;
    s32 i = count;
    for (; i < 0x62; i++) {
        u8 *status = fn_80105C5C(unit + 0x1BC, (u8)i);
        if (status != 0) {
            if (count == slot) return status;
            count++;
        }
    }
    return 0;
}

extern s32 lbl_80367788;
extern u8 lbl_80367704;

/* Draw a menu text item, then overlay the cursor unit's weapon exp and rank letter. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset


#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern s32 lbl_8036773C;

extern s32 lbl_80367550;

extern s32 lbl_8036757C;

extern s32 lbl_803676D4;

extern s32 lbl_803676F8;

#pragma global_optimizer off

#pragma opt_lifetimes off

#pragma opt_lifetimes on
#pragma global_optimizer reset
extern u8 lbl_80366E25;

extern u8 lbl_80367708;
#pragma global_optimizer off

#pragma global_optimizer reset

#pragma cplusplus on

#pragma cplusplus reset

s32 fn_800A022C(void);


void *fn_800A0250(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
s32 fn_800A0260(s32 a, s32 b, void *item);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

u32 fn_800A02C8(void);


void *fn_800A02E4(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
extern u8 lbl_80367707;
s32 fn_800A02F4(s32 a, s32 b, void *item);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

u32 fn_800A031C(void);


void *fn_800A0338(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
extern u8 lbl_80367705;
s32 fn_800A0348(s32 a, s32 b, void *item);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

u32 fn_800A0370(void);


void *fn_800A038C(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
s32 fn_800A039C(s32 a, s32 b, void *item);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

u32 fn_800A03C4(void);


void *fn_800A03E0(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
extern u8 lbl_80367703;
s32 fn_800A03F0(s32 a, s32 b, void *item);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

u32 fn_800A0418(void);


void *fn_800A0434(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
extern u8 lbl_80367702;
s32 fn_800A0444(s32 a, s32 b, void *item);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

u32 fn_800A046C(void);


void *fn_800A0488(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
extern u8 lbl_80367706;
s32 fn_800A0498(s32 a, s32 b, void *item);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

u32 fn_800A04C0(void);


void *fn_800A04DC(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
extern u8 lbl_80367701;
s32 fn_800A04EC(s32 a, s32 b, void *item);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

u32 fn_800A0514(void);


void *fn_800A0530(void);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
extern u8 lbl_80367700;
s32 fn_800A0540(s32 a, s32 b, void *item);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

u32 fn_800A0568(void);


void *fn_800A0584(void);


s32 fn_800A0594(void);


void *fn_800A05B8(void);


s32 fn_800A05C8(void);


void *fn_800A05EC(void);


s32 fn_800A05FC(void);


void *fn_800A0638(void);


s32 fn_800A0648(void);


void *fn_800A069C(void);


s32 fn_800A06AC(void);


void *fn_800A06D8(void);


s32 fn_800A06E8(void);


void *fn_800A073C(void);


s32 fn_800A074C(void);


void *fn_800A0778(void);


s32 fn_800A0788(void);


void *fn_800A07B4(void);


s32 fn_800A07C4(void);


void *fn_800A07F4(void);


s32 fn_800A0804(void);


void *fn_800A0828(void);


s32 fn_800A08FC(void);


/* Toggle show/hide of the map object under the battle cursor, then refresh the map. */
s32 fn_800A09B8(s32 unused0, s32 unused1, void *item);


void *fn_800A0AA8(void);


s32 fn_800A0AB8(void);


void *fn_800A0AF0(void);


s32 fn_800A0B00(void);


void *fn_800A0B34(void);


extern s32 lbl_803676A4;
s32 fn_800A0B44(s32 arg0, s32 arg1);


char *fn_800A0B70(void);


u8 fn_800A0BC0(void);


s32 fn_800A0BFC(s32 arg0, s32 arg1, void *arg2);


/* Format the name of the map object under the battle cursor; disable item if none. */
void *fn_800A0C44(void *unused, void *item);


extern s32 lbl_80367670;
extern void *fn_80024398(void *, s32, s32);
s32 fn_800A0D08(s32 arg0, s32 arg1, void *arg2);


char *fn_800A0D48(void);


u8 fn_800A0DB0(void);


extern s32 lbl_80367660;
s32 fn_800A0DE4(s32 arg0, s32 arg1, void *arg2);


char *fn_800A0E24(void);
#pragma optimization_level 2
s32 fn_800A0E74(void);
#pragma optimization_level 3
#pragma optimization_level reset
char *fn_800A101C(void);
#pragma optimization_level reset
s32 fn_800A1078(void);


char *fn_800A10C0(void);


s32 fn_800A1178(void);


char *fn_800A11F0(void);


char *fn_800A1240(void);


char *fn_800A1290(void);


s32 fn_800A12DC(void);


char *fn_800A1354(void);


s32 fn_800A13A0(void);


char *fn_800A13FC(void);


s32 fn_800A1448(void);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_800A14A4(void *unused, void *parent, void *item);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma cplusplus reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
s32 fn_800A1658(s32 arg0,s32 arg1,void *arg2);


s32 fn_800A1710(void) {
    return 0;
}

void *fn_800A1718(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x62F;
}

s32 fn_800A1728(void) {
    extern f32 lbl_80330708[];
    s32 fn_80040844(void);
    s32 fn_80047178(s32, s32, s32);
    s32 fn_80049D84(s32);
    s32 temp_r31;
    s32 temp_r30;
    u8 temp_r4;

    temp_r31 = (s32) lbl_80330708[0x14A];
    temp_r30 = (s32) lbl_80330708[0x149];
    temp_r4 = (u8) fn_80049D84(fn_80047178(fn_80040844(), (s8) temp_r30, (s8) temp_r31));
    return (temp_r4 != 0) ? 0 : 2;
}

s32 fn_800A17A8(void) {
    s32 fn_80040844(void);
    s32 fn_80047178(s32, s32, s32);
    s32 fn_80049D08(s32);
    extern f32 lbl_80330708[];
    s8 temp_r31;
    s8 temp_r30;

    temp_r31 = (s8)lbl_80330708[0x14A];
    temp_r30 = (s8)lbl_80330708[0x149];
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_80049D08__pt(fn_80047178__pt(fe9_i2p((u32)fn_80040844__pt(lbl_80330708)), temp_r30, temp_r31));
#else
    fn_80049D08(fn_80047178(fn_80040844(), temp_r30, temp_r31));
#endif
    return 0;
}

void *fn_800A1814(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x640;
}

#pragma dont_inline on
s32 fn_800A1824(void) {
    extern f32 lbl_80330708[];
    s32 fn_80040844(void);
    s32 fn_80047178(s32, s32, s32);
    s32 fn_80049D84(s32);
    s32 temp_r31;
    s32 temp_r30;
    u8 temp_r4;

    temp_r31 = (s32) lbl_80330708[0x14A];
    temp_r30 = (s32) lbl_80330708[0x149];
    temp_r4 = (u8) fn_80049D84(fn_80047178(fn_80040844(), (s8) temp_r30, (s8) temp_r31));
    return (temp_r4 != 0) ? 0 : 2;
}

s32 fn_800A18A4(void) {
    s32 fn_80040844(void);
    s32 fn_80047178(s32, s32, s32);
    s32 fn_80049D30(s32);
    extern f32 lbl_80330708[];
    s8 temp_r31;
    s8 temp_r30;

    temp_r31 = (s8)lbl_80330708[0x14A];
    temp_r30 = (s8)lbl_80330708[0x149];
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_80049D30__pt(fn_80047178__pt(fe9_i2p((u32)fn_80040844__pt(lbl_80330708)), temp_r30, temp_r31));
#else
    fn_80049D30(fn_80047178(fn_80040844(), temp_r30, temp_r31));
#endif
    return 0;
}

void *fn_800A1910(void) {
    extern u16 lbl_8026D8D8[];
    return (u16*)((char*)lbl_8026D8D8 + 0x651);
}

s32 fn_800A1920(s32 unused, s32 arg1) {
    void *fn_800AA794(void);
    u8 fn_80105BC0(void *, s32);
    void fn_8003BD58(void *);
    void *fn_800241C8(s32);
    void fn_801B79A0(void *, s32, s32, s32);
    extern u8 lbl_8026D8D8[];
    void *temp_r31;
    void *temp_r3;

    temp_r31 = fn_800AA794();
    if (temp_r31 == NULL) {
        return 0x10;
    }
    if (fn_80105BC0((u8 *)temp_r31 + 0x1BC, 8) == 0) {
        return 0x10;
    }
    fn_8003BD58(temp_r31);
    temp_r3 = fn_800241C8(arg1);
    fn_801B79A0(lbl_8026D8D8 + 0x660, 0, *(s32 *)((u8 *)temp_r3 + 0x18), 0);
    return 6;
}

void *fn_800A19B0(void) {
    extern u16 lbl_8026D8D8[];
    return (u16*)((char*)lbl_8026D8D8 + 0x667);
}

/* Kill the unit under the cursor: zero HP, then death cleanup or death anim. */
s32 fn_800A19C0(void) {
    void *fn_8000BCA4(void *);
    void fn_8000C070(void *, s32);
    void fn_800A6A3C(void);
    void *fn_800AA794(void);
    void fn_800283C8(void *, void *);
    void fn_80027F98(void *, s32);
    void fn_800381EC(void *, s32);
    void fn_8003E8DC(void *);
    void fn_8002297C(void *);
    void fn_801A75DC(void *, void *, s32);
    void fn_801A4958(void *);
    void fn_8019B704(void *, s32);
    extern u8 lbl_8026D8D8[];
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_802CA518[];
    extern u8 lbl_80330EAC[];
    void *proc;
    void *unit;
    u8 *person;

    proc = fn_8000BCA4(lbl_8026D8D8 + 0x531);
    if (proc == NULL) {
        return 0x10;
    }
    fn_8000C070(proc, 9);
    fn_800A6A3C();
    unit = fn_800AA794();
    fn_800283C8(lbl_802EF4C8, unit);
    fn_80027F98(lbl_802EF4C8, 1);
    fn_800381EC(unit, 0);
    person = *(u8 **)((u8 *)unit + 0x190);
    if (person[8] != 0) {
        fn_8003E8DC(unit);
        fn_8002297C(lbl_802CA518);
        return 6;
    }
    fn_8003E8DC(unit);
    fn_801A75DC(lbl_80330EAC, unit, -1);
    fn_801A4958(lbl_80330EAC);
    fn_8019B704(proc, 0);
    return 6;
}

void *fn_800A1AB0(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x66f;
}

void *fn_800A1AC0(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x673;
}

extern s32 lbl_80367628;
s32 fn_800A1AD0(s32 arg0, s32 arg1) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    fn_80024398(&lbl_80367628, arg1, 0);
    return 0;
}

void *fn_800A1AFC(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x679;
}

extern s32 lbl_80367618;
s32 fn_800A1B0C(s32 arg0, s32 arg1) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    fn_80024398(&lbl_80367618, arg1, 0);
    return 0;
}

void *fn_800A1B38(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x684;
}

extern s32 lbl_8036760C;
s32 fn_800A1B48(s32 arg0, s32 arg1) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    fn_80024398(&lbl_8036760C, arg1, 0);
    return 0;
}

void *fn_800A1B74(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x688;
}

extern s32 lbl_803675FC;
s32 fn_800A1B84(s32 arg0, s32 arg1) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    fn_80024398(&lbl_803675FC, arg1, 0);
    return 0;
}

void *fn_800A1BB0(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x68C;
}

extern s32 lbl_803675EC;
s32 fn_800A1BC0(s32 arg0, s32 arg1) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    fn_80024398(&lbl_803675EC, arg1, 0);
    return 0;
}

void *fn_800A1BEC(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x693;
}

extern s32 lbl_803675D8;
s32 fn_800A1BFC(s32 arg0, s32 arg1) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    fn_80024398(&lbl_803675D8, arg1, 0);
    return 0;
}

void *fn_800A1C28(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x6A0;
}

extern s32 lbl_803675D0;
s32 fn_800A1C38(s32 arg0, s32 arg1) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    fn_80024398(&lbl_803675D0, arg1, 0);
    return 0;
}

void *fn_800A1C64(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x6AB;
}

s32 fn_800A1C74(s32 arg0, s32 arg1, void *arg2) {
    extern u64 lbl_80367588;
    if (*(u8 *)((char *)arg2 + 0x39) != 0) {
        return 0x10;
    }
    fn_80024398(&lbl_80367588, arg1, 0);
    return 0;
}

#pragma opt_strength_reduction off
s32 fn_800A1CB4(void) { void *fn_800AA794(void); void *p = fn_800AA794(); p = *(void **)((u8 *)p + 0x188); return *(s32 *)((u8 *)p + 0x50) == 0 ? 2 : 0; }
#pragma opt_strength_reduction on
void *fn_800A1CF0(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x6b8;
}

s32 fn_800A1D00(void) {
    M2C_UNK fn_80037AB8(void *);
    M2C_UNK fn_800AA794();

#if TARGET_PC /* round 40 made the register argument explicit; an integer for a pointer parameter is the window pointer (as host_tu's zarg pass did) */
    fn_80037AB8((void *)fe9_parg(fn_800AA794()).p);
#else
    fn_80037AB8((void *)fn_800AA794());
#endif
    return 6;
}

/* Draw the selected item's name and current/max uses for a unit item-menu row. */
void fn_800A1D28(s32 ctrl, s32 parent, void *item);


s32 fn_800A1EB4(s32 unused, s32 unused2, void *row);


extern u16 lbl_8026D878[];
void *fn_800A207C(s32 unused, void *arg1);


s32 fn_800A20C4(s32 unused, s32 unused2, u8 *row);
#pragma peephole on
void fn_800A2410(s32 arg0, s32 arg1, void *arg2);
#pragma global_optimizer reset
#pragma optimization_level 3
s32 fn_800A2624(void *arg0);
#pragma optimization_level reset
char *fn_800A2660(void *arg0);


s32 fn_800A26D0(void *arg0);


s32 fn_800A2748(void *arg0);
#pragma optimization_level 3
s32 fn_800A279C(void *arg0);
#pragma optimization_level reset
char *fn_800A27D8(void *arg0);


s32 fn_800A2848(void *arg0);


s32 fn_800A28C0(void *arg0);


char *fn_800A2914(void);


s32 fn_800A2974(void);


s32 fn_800A29E8(void);


void *fn_800A2A40(void);


s32 fn_800A2A50(void);


void fn_800A2A58(void *arg0, void *arg1);
#pragma use_lmw_stmw on
s32 fn_800A2A7C(s32 arg0, s32 arg1, void *arg2);

/* Draw a menu text item, then overlay the cursor unit's skill rank. */
void fn_800A2BA8(s32 unused, s32 parent, void *item);


f32 fn_800A2CC0(void);


s32 fn_800A2CC8(void);


s32 fn_800A2CD0(void *a, void *b, s32 arg);


void fn_800A2D78(s32 arg0, s32 arg1, void *arg2);
#pragma opt_common_subs off
s32 fn_800A2FC4(s32 arg0, s32 arg1, void *arg2);
#pragma opt_common_subs reset
s32 fn_800A30D8(void);


f32 fn_800A30E0(void);


void *fn_800A30E8(void);


extern void *fn_800241C8(s32);
extern void fn_8014DE70(s32);
s32 fn_800A30F8(s32 arg0, s32 arg1);


void *fn_800A3128(void);


s32 fn_800A3138(s32 unused, s32 arg1);


void *fn_800A318C(void);


s32 fn_800A319C(void);


void *fn_800A31C0(void);


s32 fn_800A31D0(s32 arg0, s32 arg1);


s32 fn_800A320C(void);
#pragma optimization_level 3
s32 fn_800A3278(void *a, void *b, void *arg);
#pragma optimization_level reset
void fn_800A3314(s32 arg0,s32 arg1,void *item);


char *fn_800A3490(void);


s32 fn_800A34E8(void);


f32 fn_800A3554(void);


void *fn_800A355C(void);


extern s32 lbl_80367528;
s32 fn_800A356C(s32 arg0, s32 arg1);


u16 *fn_800A3598(void);


s32 fn_800A35A8(s32 unused, s32 arg1);


void *fn_800A35E4(void);


s32 fn_800A35F4(s32 arg0, s32 arg1);


void *fn_800A3624(void);


s32 fn_800A3634(void);


void *fn_800A3658(void);


s32 fn_800A3668(s32 arg0, s32 arg1);


void *fn_800A3698(void);


s32 fn_800A36A8(s32 arg0, s32 arg1);


void *fn_800A36D8(void);


s32 fn_800A36E8(s32 unused, s32 arg1);


void *fn_800A3724(void);


s32 fn_800A3734(s32 unused, s32 arg1);
#pragma use_lmw_stmw on
void fn_800A3770(void);
#pragma use_lmw_stmw reset
void fn_800A3808(void);


f32 fn_800A3828(void);


void *fn_800A3830(void *arg0, void *arg1);


s32 fn_800A3864(s32 unused, s32 arg1, void *arg2);


void *fn_800A3904(void);


s32 fn_800A3914(void);


void *fn_800A391C(void);


s32 fn_800A392C(void);


void *fn_800A3934(void);


s32 fn_800A3944(void);


void *fn_800A394C(void);


s32 fn_800A395C(void);


void fn_800A3964(void *arg0);


void fn_800A3980(void *arg0);

extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u8 lbl_803200AC[];
#include "global.h"
extern u32* lbl_80367240;
extern u8 lbl_80330708[];
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
#include "global.h"

extern u16 lbl_8026D8D8;
extern u16 lbl_80312270;
extern u8 lbl_80330708[1400];
#include "global.h"

extern u8 lbl_803200AC[];
extern u16 sConsole;
extern s32 fn_800C3468(u16*);
