// Segment 0x800a022c-0x800a0e74 of fepor unit text_800A022C (tools/carve.py).
/* Functions from 0x8009F85C to 0x800A399C, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void fn_8018DCC0__pt(s32) __asm__(FE9_SYM_PFX "fn_8018DCC0");
void * fn_8000BCA4__pt(void *) __asm__(FE9_SYM_PFX "fn_8000BCA4");
#endif
#if TARGET_PC /* called without a declaration further down (C++ host TU) */
void ConsoleSetVisible(s32);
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

s32 fn_800A022C(void) {
    M2C_UNK fn_80018E0C();
    fn_80018E0C();
    return 0;
}

void *fn_800A0250(void) {
    extern u16 lbl_8026D8D8[];
    return (char *)lbl_8026D8D8 + 0x3C3;
}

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
s32 fn_800A0260(s32 a, s32 b, void *item) {
    enum { MENU_TOGGLE_ON = 0, MENU_TOGGLE_OFF = 2 };
    void fn_8000BCA4(void *);
    void fn_8018DC98(void);
    void fn_8018DCC0(void);
    extern u8 lbl_80366E24;
    extern u8 lbl_8026D8D8[];

    lbl_80366E24 ^= 1;
    *((u8 *)item + 0x39) = lbl_80366E24 ? MENU_TOGGLE_ON : MENU_TOGGLE_OFF;
    if (lbl_80366E24) {
        fn_8000BCA4(lbl_8026D8D8 + 0x3D0);
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
        fn_8018DCC0__pt((s32)fe9_c32(fn_8000BCA4__pt(lbl_8026D8D8 + 0x3D0)));
#else
        fn_8018DCC0();
#endif

    } else {
        fn_8018DC98();
    }
    return 0;
}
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

u32 fn_800A02C8(void) {
    extern u8 lbl_80366E24;
    u32 var_r3;

    var_r3 = 2;
    if (lbl_80366E24 != 0) {
        var_r3 = 0;
    }
    return (u8)var_r3;
}

void *fn_800A02E4(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x3E0;
}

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
s32 fn_800A02F4(s32 a, s32 b, void *item) {
    enum { MENU_TOGGLE_ON = 0, MENU_TOGGLE_OFF = 2 };

    lbl_80367707 ^= 1;
    *((u8 *)item + 0x39) = lbl_80367707 ? MENU_TOGGLE_ON : MENU_TOGGLE_OFF;
    return 0;
}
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

u32 fn_800A031C(void) {
    extern u8 lbl_80367707;
    u32 var_r3;

    var_r3 = 2;
    if (lbl_80367707 != 0) {
        var_r3 = 0;
    }
    return (u8)var_r3;
}

void *fn_800A0338(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x3EB;
}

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
s32 fn_800A0348(s32 a, s32 b, void *item) {
    enum { MENU_TOGGLE_ON = 0, MENU_TOGGLE_OFF = 2 };

    lbl_80367705 ^= 1;
    *((u8 *)item + 0x39) = lbl_80367705 ? MENU_TOGGLE_ON : MENU_TOGGLE_OFF;
    return 0;
}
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

u32 fn_800A0370(void) {
    extern u8 lbl_80367705;
    u32 var_r3;

    var_r3 = 2;
    if (lbl_80367705 != 0) {
        var_r3 = 0;
    }
    return (u8)var_r3;
}

void *fn_800A038C(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x3f6;
}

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
s32 fn_800A039C(s32 a, s32 b, void *item) {
    enum { MENU_TOGGLE_ON = 0, MENU_TOGGLE_OFF = 2 };

    lbl_80367704 ^= 1;
    *((u8 *)item + 0x39) = lbl_80367704 ? MENU_TOGGLE_ON : MENU_TOGGLE_OFF;
    return 0;
}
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

u32 fn_800A03C4(void) {
    extern u8 lbl_80367704;
    u32 var_r3;

    var_r3 = 2;
    if (lbl_80367704 != 0) {
        var_r3 = 0;
    }
    return (u8)var_r3;
}

void *fn_800A03E0(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x403;
}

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
s32 fn_800A03F0(s32 a, s32 b, void *item) {
    enum { MENU_TOGGLE_ON = 0, MENU_TOGGLE_OFF = 2 };

    lbl_80367703 ^= 1;
    *((u8 *)item + 0x39) = lbl_80367703 ? MENU_TOGGLE_ON : MENU_TOGGLE_OFF;
    return 0;
}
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

u32 fn_800A0418(void) {
    extern u8 lbl_80367703;
    u32 var_r3;

    var_r3 = 2;
    if (lbl_80367703 != 0) {
        var_r3 = 0;
    }
    return (u8)var_r3;
}

void *fn_800A0434(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x415;
}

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
s32 fn_800A0444(s32 a, s32 b, void *item) {
    enum { MENU_TOGGLE_ON = 0, MENU_TOGGLE_OFF = 2 };

    lbl_80367702 ^= 1;
    *((u8 *)item + 0x39) = lbl_80367702 ? MENU_TOGGLE_ON : MENU_TOGGLE_OFF;
    return 0;
}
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

u32 fn_800A046C(void) {
    extern u8 lbl_80367702;
    u32 var_r3;

    var_r3 = 2;
    if (lbl_80367702 != 0) {
        var_r3 = 0;
    }
    return (u8)var_r3;
}

void *fn_800A0488(void) {
    extern u8 lbl_8026D8D8[];
    return (char *)&lbl_8026D8D8 + 0x424;
}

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
s32 fn_800A0498(s32 a, s32 b, void *item) {
    enum { MENU_TOGGLE_ON = 0, MENU_TOGGLE_OFF = 2 };

    lbl_80367706 ^= 1;
    *((u8 *)item + 0x39) = lbl_80367706 ? MENU_TOGGLE_ON : MENU_TOGGLE_OFF;
    return 0;
}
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

u32 fn_800A04C0(void) {
    extern u8 lbl_80367706;
    u32 var_r3;

    var_r3 = 2;
    if (lbl_80367706 != 0) {
        var_r3 = 0;
    }
    return (u8)var_r3;
}

void *fn_800A04DC(void) {
    extern u16 lbl_8026D8D8[];
    return (char *)&lbl_8026D8D8 + 0x42B;
}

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
s32 fn_800A04EC(s32 a, s32 b, void *item) {
    enum { MENU_TOGGLE_ON = 0, MENU_TOGGLE_OFF = 2 };

    lbl_80367701 ^= 1;
    *((u8 *)item + 0x39) = lbl_80367701 ? MENU_TOGGLE_ON : MENU_TOGGLE_OFF;
    return 0;
}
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

u32 fn_800A0514(void) {
    extern u8 lbl_80367701;
    u32 var_r3;

    var_r3 = 2;
    if (lbl_80367701 != 0) {
        var_r3 = 0;
    }
    return (u8)var_r3;
}

void *fn_800A0530(void) {
    extern u16 lbl_8026D8D8[];
    return (char *)&lbl_8026D8D8 + 0x437;
}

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
s32 fn_800A0540(s32 a, s32 b, void *item) {
    enum { MENU_TOGGLE_ON = 0, MENU_TOGGLE_OFF = 2 };

    lbl_80367700 ^= 1;
    *((u8 *)item + 0x39) = lbl_80367700 ? MENU_TOGGLE_ON : MENU_TOGGLE_OFF;
    return 0;
}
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

u32 fn_800A0568(void) {
    extern u8 lbl_80367700;
    u32 var_r3;

    var_r3 = 2;
    if (lbl_80367700 != 0) {
        var_r3 = 0;
    }
    return (u8)var_r3;
}

void *fn_800A0584(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x444;
}

s32 fn_800A0594(void) {
    M2C_UNK fn_800C418C();
    fn_800C418C();
    return 5;
}

void *fn_800A05B8(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x454;
}

s32 fn_800A05C8(void) {
    M2C_UNK fn_8005BCAC();
    fn_8005BCAC();
    return 5;
}

void *fn_800A05EC(void) {
    extern u16 lbl_8026D8D8[];
    return (char *)lbl_8026D8D8 + 0x460;
}

s32 fn_800A05FC(void) {
    void ConsoleSetVisible(s32);
    s32 ConsolePrintf(const char *, ...);
    extern u16 lbl_8026D8D8[];

    ConsoleSetVisible(0);
    ConsolePrintf((const char *)((u8 *)lbl_8026D8D8 + 0x46F));
    return 5;
}

void *fn_800A0638(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x48c;
}

s32 fn_800A0648(void) {
    void ConsoleSetVisible(s32);
    s32 ConsolePrintf(const char *, ...);
    void fn_8000D048(void);
    extern u16 lbl_8026D8D8[];

    ConsoleSetVisible(0);
    ConsolePrintf((const char *)((u8 *)lbl_8026D8D8 + 0x496));
    fn_8000D048();
    ConsolePrintf((const char *)((u8 *)lbl_8026D8D8 + 0x4AD));
    return 5;
}

void *fn_800A069C(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x4b0;
}

s32 fn_800A06AC(void) {
    M2C_UNK ConsoleSetVisible(M2C_UNK);
    M2C_UNK fn_801EC7B4();
    ConsoleSetVisible(0);
    fn_801EC7B4();
    return 5;
}

void *fn_800A06D8(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x4bb;
}

s32 fn_800A06E8(void) {
    void ConsoleSetVisible(s32);
    s32 ConsolePrintf(const char *, ...);
    void fn_8005BCD0(void);
    extern u16 lbl_8026D8D8[];

    ConsoleSetVisible(0);
    ConsolePrintf((const char *)((u8 *)lbl_8026D8D8 + 0x4C6));
    fn_8005BCD0();
    ConsolePrintf((const char *)((u8 *)lbl_8026D8D8 + 0x4AD));
    return 5;
}

void *fn_800A073C(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x4dc;
}

s32 fn_800A074C(void) {
    M2C_UNK fn_800C4384();
    ConsoleSetVisible(0);
    fn_800C4384();
    return 5;
}

void *fn_800A0778(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x4E9;
}

s32 fn_800A0788(void) {
    M2C_UNK fn_801B84C0();
    ConsoleSetVisible(0);
    fn_801B84C0();
    return 6;
}

void *fn_800A07B4(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x4EE;
}

s32 fn_800A07C4(void) {
    extern u16 lbl_80330708[1400];
    fn_8014DD10((u8 *)lbl_80330708 + 0x3c4);
    return 6;
}

void *fn_800A07F4(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x4F2;
}

s32 fn_800A0804(void) {
    M2C_UNK fn_80016538();
    fn_80016538();
    return 0;
}

void *fn_800A0828(void) {
    /* Label for the map object under the battle cursor: hidden, visible, or neither. */
    s32 fn_80040844(void);
    s32 fn_8004721C(s32, s32, s32, s32, s32);
    u8 fn_80049D58(s32);
    u8 fn_80049D6C(u8 *);
    extern u8 lbl_80330708[];
    extern u16 lbl_8026D8D8[];
    f32 cy;
    f32 cx;
    s32 obj;
    s32 map;

    cy = *(f32 *)(lbl_80330708 + 0x538);
    cx = *(f32 *)(lbl_80330708 + 0x534);
    map = fn_80040844();
    obj = fn_8004721C(map, (s32)cx, (s32)cy, 0x800, 0x10);
    if (obj != 0) {
        if (fn_80049D6C((u8 *)obj) != 0) {
            return (u8 *)lbl_8026D8D8 + 0x4FC;
        }
    }
    if ((u32)obj != 0) {
        if (fn_80049D58(obj) != 0) {
            return (u8 *)lbl_8026D8D8 + 0x509;
        }
    }
    return (u8 *)lbl_8026D8D8 + 0x516;
}

s32 fn_800A08FC(void) {
    s32 fn_80040844(void);
    s32 fn_8004721C(s32, s32, s32, s32, s32);
    u8 fn_80049D58(s32);
    u8 fn_80049D6C(u8 *);
    extern u8 lbl_80330708[];
    f32 f31;
    f32 f30;
    s32 r31;
    s32 tmp;

    f31 = *(f32 *)(lbl_80330708 + 0x538);
    f30 = *(f32 *)(lbl_80330708 + 0x534);
    tmp = fn_80040844();
    r31 = fn_8004721C(tmp, (s32)f30, (s32)f31, 0x800, 0x10);
    if (r31 != 0) {
        if (fn_80049D6C((u8 *)r31) != 0) {
            return 0;
        }
    }
    if ((u32)r31 != 0) {
        if (fn_80049D58(r31) != 0) {
            return 0;
        }
    }
    return 2;
}

/* Toggle show/hide of the map object under the battle cursor, then refresh the map. */
s32 fn_800A09B8(s32 unused0, s32 unused1, void *item) {
    s32 fn_80040844();
    s32 fn_8004721C(s32, s32, s32, s32, s32);
    void fn_800498A4(s32, s32, s32);
    u8 fn_80049D58(s32);
    u8 fn_80049D6C(u8 *);
    void fn_80044450(s32, s32);
    extern u8 lbl_80330708[];
    f32 cy;
    f32 cx;
    s32 obj;
    s32 map;

    (void)unused0;
    (void)unused1;
    if (*(u8 *)((u8 *)item + 0x39) != 0) {
        return 0;
    }
    cy = *(f32 *)(lbl_80330708 + 0x538);
    cx = *(f32 *)(lbl_80330708 + 0x534);
    map = fn_80040844();
    obj = fn_8004721C(map, (s32)cx, (s32)cy, 0x800, 0x10);
    if (obj != 0) {
        if (fn_80049D6C((u8 *)obj) != 0) {
            fn_800498A4(obj, 0, 1);
            goto after;
        }
    }
    if ((u32)obj != 0) {
        if (fn_80049D58(obj) != 0) {
            fn_800498A4(obj, 0, 0);
        }
    }
 after:
    fn_80044450(fn_80040844(), 1);
    return 0;
}

void *fn_800A0AA8(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x527;
}

s32 fn_800A0AB8(void) {
    extern u8 lbl_8026D8D8[];
    fn_8002D780(1);
    fn_8000BD98(lbl_8026D8D8 + 0x531);
    return 6;
}

void *fn_800A0AF0(void) {
    extern u16 lbl_8026D8D8[];
    return (u8 *)lbl_8026D8D8 + 0x53C;
}

s32 fn_800A0B00(void) {
    void ConsoleSetVisible(s32);
    void fn_8010FBD8(void *);
    extern u8 lbl_8032BB58[];
    ConsoleSetVisible(0);
    fn_8010FBD8(lbl_8032BB58);
    return 6;
}

void *fn_800A0B34(void) {
    extern u8 lbl_8026D8D8[];
    return (u16*)(lbl_8026D8D8 + 0x54A);
}

extern s32 lbl_803676A4;
s32 fn_800A0B44(s32 arg0, s32 arg1) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    fn_80024398(&lbl_803676A4, arg1, 0);
    return 0;
}

char *fn_800A0B70(void) {
    s32 fn_800C3E54(void *);
    void sprintf(void *, void *, ...);
    extern u8 lbl_803200AC[];
    extern char lbl_80312378[];
    extern u8 lbl_8026D8D8[];

    sprintf(lbl_80312378, lbl_8026D8D8 + 0x558, fn_800C3E54(lbl_803200AC));
    return lbl_80312378;
}

u8 fn_800A0BC0(void) {
    s32 fn_800C3E54(void *);
    extern u8 lbl_803200AC[];
    s32 result;
    s32 ret;

    result = fn_800C3E54(lbl_803200AC);
    ret = 2;
    if (result != 0) {
        ret = 0;
    }
    return (u8)ret;
}

s32 fn_800A0BFC(s32 arg0, s32 arg1, void *arg2) {
    void ConsoleSetVisible(s32);
    s32 fn_800C3468(void *);
    extern u8 lbl_803200AC[];

    if (*(u8 *)((char *)arg2 + 0x39) != 0) {
        return 0;
    }
    fn_800C3468(lbl_803200AC);
    ConsoleSetVisible(0);
    return 0;
}

/* Format the name of the map object under the battle cursor; disable item if none. */
void *fn_800A0C44(void *unused, void *item) {
    s32 fn_80040844(void);
    void *fn_80047178(s32, s32, s32);
    void sprintf(void *, void *, ...);
    extern u8 lbl_80330708[];
    extern u8 lbl_8026D8D8[];
    extern u8 lbl_80312358[];
    s32 cursorY;
    s32 cursorX;
    s32 map;
    void *obj;

    cursorY = (s32)*(f32 *)(lbl_80330708 + 0x528);
    cursorX = (s32)*(f32 *)(lbl_80330708 + 0x524);
    map = fn_80040844();
    obj = fn_80047178(map, (s8)cursorX, (s8)cursorY);
    *(u8 *)((u8 *)item + 0x39) = 2;
    if (obj == NULL) {
        return lbl_8026D8D8 + 0x563;
    }
    sprintf(lbl_80312358, lbl_8026D8D8 + 0x575, **(s32 **)((u8 *)obj + 0x10));
    *(u8 *)((u8 *)item + 0x39) = 0;
    return lbl_80312358;
}

extern s32 lbl_80367670;
extern void *fn_80024398(void *, s32, s32);
s32 fn_800A0D08(s32 arg0, s32 arg1, void *arg2) {
    if (*(u8 *)((char *)arg2 + 0x39) != 0) {
        return 0;
    }
    fn_80024398(&lbl_80367670, arg1, 0);
    return 0;
}

char *fn_800A0D48(void)
{
    extern u8 lbl_8026D8D8[];
    extern char lbl_80312338[];

    extern void *fn_800AA794(void);
    extern s32 fn_800A8A88(void *);
    extern s32 sprintf(char *, const char *, ...);

    u8 *unit;
    s32 value;

    unit = (u8 *)fn_800AA794();

    if (unit == 0) {
        return (char *)lbl_8026D8D8 + 0x582;
    }

    value = fn_800A8A88(*(void **)(unit + 0x188));

    sprintf(
        lbl_80312338,
        (const char *)lbl_8026D8D8 + 0x590,
        value
    );

    return lbl_80312338;
}

u8 fn_800A0DB0(void) {
    u32 fn_800AA794(void);
    u32 result;
    u32 r0;
    result = fn_800AA794();
    r0 = 2;
    if (result != 0) {
        r0 = 0;
    }
    return (u8)r0;
}

extern s32 lbl_80367660;
s32 fn_800A0DE4(s32 arg0, s32 arg1, void *arg2) {
    if (*(u8 *)((char *)arg2 + 0x39) != 0) {
        return 0;
    }
    fn_80024398(&lbl_80367660, arg1, 0);
    return 0;
}

char *fn_800A0E24(void) {
    s32 fn_801E3308(void *);
    void sprintf(void *, void *, ...);
    extern u8 lbl_80331FB8[];
    extern char lbl_80312270[];
    extern u8 lbl_8026D8D8[];

    sprintf(lbl_80312270, lbl_8026D8D8 + 0x599, (u8)fn_801E3308(lbl_80331FB8));
    return lbl_80312270;
}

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


s32 fn_800A1710(void);


void *fn_800A1718(void);


s32 fn_800A1728(void);


s32 fn_800A17A8(void);


void *fn_800A1814(void);
#pragma dont_inline on
s32 fn_800A1824(void);


s32 fn_800A18A4(void);


void *fn_800A1910(void);


s32 fn_800A1920(s32 unused, s32 arg1);


void *fn_800A19B0(void);


/* Kill the unit under the cursor: zero HP, then death cleanup or death anim. */
s32 fn_800A19C0(void);


void *fn_800A1AB0(void);


void *fn_800A1AC0(void);


extern s32 lbl_80367628;
s32 fn_800A1AD0(s32 arg0, s32 arg1);


void *fn_800A1AFC(void);


extern s32 lbl_80367618;
s32 fn_800A1B0C(s32 arg0, s32 arg1);


void *fn_800A1B38(void);


extern s32 lbl_8036760C;
s32 fn_800A1B48(s32 arg0, s32 arg1);


void *fn_800A1B74(void);


extern s32 lbl_803675FC;
s32 fn_800A1B84(s32 arg0, s32 arg1);


void *fn_800A1BB0(void);


extern s32 lbl_803675EC;
s32 fn_800A1BC0(s32 arg0, s32 arg1);


void *fn_800A1BEC(void);


extern s32 lbl_803675D8;
s32 fn_800A1BFC(s32 arg0, s32 arg1);


void *fn_800A1C28(void);


extern s32 lbl_803675D0;
s32 fn_800A1C38(s32 arg0, s32 arg1);


void *fn_800A1C64(void);


s32 fn_800A1C74(s32 arg0, s32 arg1, void *arg2);
#pragma opt_strength_reduction off
s32 fn_800A1CB4(void);
#pragma opt_strength_reduction on
void *fn_800A1CF0(void);


s32 fn_800A1D00(void);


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
