#include "m2c_prelude.h"

/* fn_800BD704: script query of a unit stat. Unit `id` (1-based slot of the unit table, 0 = none) must exist
 * and have a class; `what` selects the value (0..48, unknown ones give 0). */

typedef struct UnitRef {
    u8 pad0[0x198];
    u8 id;
} UnitRef;
typedef struct ClassData {
    u8 pad0[0x18];
    u16 x18;
} ClassData;
typedef struct Weapon {
    u8 pad0[0x38];
    u16 x38;
} Weapon;
typedef struct Faction {
    u8 pad0[8];
    u8 id;
} Faction;
typedef struct Unit {
    u8 pad0[0x180];
    UnitRef *x180;
    UnitRef *x184;
    ClassData *cls;
    Weapon *weapon;
    Faction *faction;
    UnitRef *x194;
    u8 id;
    u8 x199;
    s8 level;
    u8 pad19B[3];
    s8 x19e;
    s8 x19f;
    u8 pad1A0[8];
    s8 x1a8;
    u8 pad1A9[0x13];
    u8 skills[0x6C];
    u16 x228;
    u16 x22a;
    u16 x22c;
    u16 x22e;
    u16 x230;
    u16 x232;
    u8 x234;
    u8 x235;
    u8 x236[0x4A];
} Unit;

u8 fn_80017318(u8 *);
f32 fn_80037904(Unit *, s32);
u8 fn_800386B0(Unit *);
s8 fn_8003A1C4(Unit *);
s8 fn_8003A398(Unit *);
s8 fn_8003A5B4(Unit *);
s8 fn_8003A778(Unit *);
s8 fn_8003AA40(Unit *);
s8 fn_8003ACF8(Unit *);
s8 fn_8003AEB0(Unit *);
s8 fn_8003AF28(Unit *);
s8 fn_8003AFA0(Unit *);
s8 fn_8003B258(Unit *);
s8 fn_8003B2D0(Unit *);
s8 fn_8003C114(Unit *);
u8 fn_80092ADC(Unit *, s32);
u8 fn_80105BC0(void *, s32);
extern Unit lbl_802B14E4[];
extern const f32 lbl_80369D18;

s32 fn_800BD704(u8 id, u32 what) {
    Unit *u;
    ClassData *cls;

    if (id != 0) {
        u = &lbl_802B14E4[id - 1];
    } else {
        u = NULL;
    }
    if (u == NULL || (cls = u->cls) == NULL) {
        return 0;
    }
    switch (what) {
    case 0:
        return 0;
    case 1:
        if (u->x184 != NULL) {
            return u->x184->id;
        }
        return 0;
    case 2:
        if (u->x180 != NULL) {
            return u->x180->id;
        }
        return 0;
    case 3:
        return u->faction->id;
    case 4:
        if (u->x194 != NULL) {
            return u->x194->id;
        }
        return 0;
    case 5:
        return u->id;
    case 6:
        return u->level;
    case 7:
        return fn_800386B0(u);
    case 8:
        return fn_8003C114(u) + (fn_80105BC0(u->skills, 9) ? 100 : 0);
    case 9:
        return u->x19e;
    case 10:
        return u->x19f;
    case 11:
        return lbl_80369D18 * fn_80037904(u, -1);
    case 12:
        return fn_8003B2D0(u);
    case 13:
        return u->x1a8;
    case 14:
        return fn_8003B258(u);
    case 15:
        return fn_8003AFA0(u);
    case 16:
        return fn_8003AF28(u);
    case 17:
        return fn_8003AEB0(u);
    case 18:
        return fn_8003ACF8(u);
    case 19:
        return fn_8003AA40(u);
    case 20:
        return fn_8003A778(u);
    case 21:
        return fn_8003A5B4(u);
    case 22:
        return fn_8003A398(u);
    case 23:
        return fn_8003A1C4(u);
    case 24:
        return u->x228;
    case 25:
        return u->x22a;
    case 27:
        return u->x22e;
    case 28:
        return u->x230;
    case 32:
        return u->x232;
    case 33:
        return u->x234;
    case 34:
        return u->x235;
    case 35:
        return fn_80017318(u->x236);
    case 36:
        return cls->x18;
    case 37:
        return u->weapon->x38;
    case 38:
        return u->x199;
    case 39:
        return fn_80092ADC(u, 0);
    case 40:
        return fn_80092ADC(u, 1);
    case 41:
        return fn_80092ADC(u, 2);
    case 42:
        return fn_80092ADC(u, 3);
    case 43:
        return fn_80092ADC(u, 4);
    case 44:
        return fn_80092ADC(u, 5);
    case 45:
        return fn_80092ADC(u, 6);
    case 46:
        return fn_80092ADC(u, 7);
    case 47:
        if (fn_80105BC0(u->skills, 0x28)) {
            return fn_80092ADC(u, 7);
        }
        return 0;
    case 48:
        return fn_80105BC0(u->skills, 0x22) != 0;
    }
    return 0;
}
