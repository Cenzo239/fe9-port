// Cut from fepor-decomp unit auto__text_801833E8.c (tools/cut_fepor.py).
/* Functions from 0x801833E8 to 0x801A2AB4, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void fn_8000C188__pt(void *) __asm__(FE9_SYM_PFX "fn_8000C188");
#endif
#include "global.h"


typedef struct MoveSoundButtons { u32 words[7]; } MoveSoundButtons;
typedef struct MoveClassKind { u8 value; } MoveClassKind;
typedef struct UiDrawRect { s32 v[4]; } UiDrawRect;

typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
    void *val;
} ListNode;

typedef struct ListIter {
    ListNode *node;
} ListIter;

typedef struct List {
    s32 size;
} List;


static inline s32 CountUnitItemReferences(u8 *unit,u8 *target) {
void **fn_80037BBC(void *,s32);
s32 count=0; s32 i; u8 *entry; void *item;
if((*(u64 *)(target+0x38)&5ULL)!=0) {
for(i=count;i<4;i++) { entry=(u8 *)fn_80037BBC(unit,i);item=*(void **)entry; if(!item) break;
if(!(entry[5]&63) && target==item) count++;
}
} else {
for(i=0,entry=unit+0x1EC;i<4;i++,entry+=8) { item=*(void **)entry;if(!item) break;
if(!(entry[5]&63) && target==item) count++;
}
}
return count;
}

typedef struct PathHeightPoint { s32 index; f32 height; f32 rawHeight; } PathHeightPoint;
extern u16 gUnkGlobalVar_803306E0[];

#pragma optimization_level 4
#pragma inline auto

extern u16 lbl_8036719C;
extern u16 lbl_8036719E;
extern u32 lbl_803671A0;
extern u32 lbl_803671A8;

extern const f32 lbl_8036AE88;
extern const f32 lbl_8036AE8C;
extern f64 lbl_8036AE90;
extern f64 lbl_8036AE98;


typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    void *unkC;
    void *unk10;
    void *unk14;
    void *unk18;
    u32 unk1C;
    void *unk20;
    void *unk24;
    void *unk28;
    void *unk2C;
    void *unk30;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 unk43;
    s32 unk44;
    s32 unk48;
    f32 unk4C;
    f32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    u8 unk64;
} StructEF0C;


extern u8 lbl_8036728B;
extern u16 lbl_80295C60[];
extern f32 lbl_8036AF74;
extern f64 lbl_8036AF78;

#pragma cplusplus on
extern "C" void *fn_8017A000(void *arg0, s16 *arg1, s16 *arg2, s32 arg3);
extern "C" void *fn_80193950(void *, s16, s16, s16);
extern "C" u8 lbl_8029656C[];
extern "C" u16 lbl_80291AC8[];
#pragma cplusplus reset

f32 fn_801833E8(void);


s32 fn_801833F0(void);


s32 fn_801833F8(void);


s32 fn_80183400(void);
#pragma use_lmw_stmw on
void fn_80183434(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw reset
void fn_80183584(void);


void fn_801835D0(void);


s32 fn_8018361C(void);


void fn_80183624(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" s32 fn_801836D4(void *arg0);
#pragma cplusplus reset
void fn_80183734(void);


void fn_80183780(void);


s32 fn_801837CC(void);


void fn_801837D4(void);


void fn_80183820(void);


s32 fn_8018386C(void);


void fn_80183874(void);


void fn_801838A0(void);


s32 fn_801838CC(void);


s32 fn_801838D4(void);


void fn_801838F4(void);


void fn_80183920(void);


s32 fn_8018394C(void);


s32 fn_80183954(void);
#pragma opt_common_subs off
s32 fn_80183974(void);
#pragma opt_common_subs reset
extern u16 lbl_80295A78[36];
s32 fn_80183A5C(void);


void fn_80183A90(s32 arg0);


void fn_80183AB4(s32 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_80183B24(s32 arg0, s32 arg1);


void *fn_80183B5C(void *arg0, void *arg1);


void *fn_80183BE4(void *arg0, void *arg1);
#pragma use_lmw_stmw on
void *fn_80183C6C(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma use_lmw_stmw reset
void fn_80183D7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_80183DEC(s32 arg0, s32 arg1, s32 arg2);
#pragma use_lmw_stmw on
void fn_80183E3C(s32 arg0, s32 arg1, s32 arg2, s8 arg3, s8 arg4, s32 arg5);
#pragma use_lmw_stmw reset
void fn_80183EAC(s32 arg0, s32 arg1, s8 arg2, s8 arg3, s32 arg4);


void *fn_80183F30(void *unit, void *parent);
#pragma opt_common_subs off
#pragma use_lmw_stmw on
/* Find or create a MoveAnim for unit and append the given path steps. */
void *fn_80184264(void *unit, u8 *path, u16 flagsIn, void *parent);
#pragma optimization_level 3
void fn_80184578(s32 arg0, u8 *arg1, u32 arg2);
#pragma optimization_level reset
void fn_80184618(s32 arg0, u32 arg1);


/* Unlink any existing E_MuFlash for this unit, then start a new flash (palette index, duration). */
void *fn_80184688(s32 unit, s32 colorIdx, s32 duration, u32 priority);


extern u16 *gUnitArray;
void *fn_80184750(void *unit, u32 dir, s32 frames, s32 priority);
#pragma cplusplus on
extern "C" void *fn_801848D8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma cplusplus reset
void *fn_80184A00(void *unit, u32 target, s32 frames, s32 priority);


void *fn_80184AFC(void *unit, s32 frames, s32 priority, f32 angle);


void fn_80184BE8(s32 arg0, s32 arg1, s32 arg2, u32 arg3);


void *fn_80184C7C(s32 unit, s32 arg1, s32 hitCount, void *proc);
#pragma global_optimizer off
void fn_80184F20(s32 arg0);
#pragma global_optimizer on
void fn_80185060(void *arg0, void *arg1);
#pragma inline
void fn_80185078(void *arg0, void *arg1);

void fn_801850A8(void *arg0);


/* Play an SE at the bound unit, then start an E_MuFlash tint (palette 0xB, duration 8). */
void fn_80185164(void *proc);


void fn_80185244(void *arg0);
#pragma push
#pragma opt_propagation off
void fn_80185280(void *arg0);
#pragma pop
void fn_8018548C(void *arg0);


void fn_801854B4(void *arg0);
#pragma push
#pragma cplusplus on
#pragma scheduling on
extern "C" void fn_80050BCC(void *, s32);
#pragma cplusplus off
#pragma scheduling on
void fn_801854D8(void *arg0);
#pragma cplusplus off
void fn_80185564(void *arg0);


void fn_80185674(void *arg0);


void fn_801857F0(void *arg0);
#pragma global_optimizer off
void fn_80185830(void *arg0);
#pragma global_optimizer reset
void fn_80185A64(void *arg0);


void fn_80185AF4(void *arg0);


s32 fn_80185B94(void *arg0);


void *fn_80185BD4(void *arg0);


/* On pad button 0, start an E_MuFlash tint for the bound unit and clear this process func. */
void fn_80185F40(void *proc);


void fn_80186028(void *arg0);


/* Place the bound unit at tile (x+0.5,y+0.5) and hide it, or advance the process when flags&4. */
void fn_80186080(void *proc);


void fn_8018614C(void *arg0);


void fn_80186260(void *arg0);


void fn_80186318(void *arg0);


void fn_801863BC(void *arg0);


void fn_801863F8(void *arg0);
#pragma global_optimizer off
void fn_80186648(u8 *arg0);
#pragma global_optimizer on
void fn_80186780(void *proc);


void fn_801869D0(void *arg0);
#pragma opt_strength_reduction off
/* Clear prior E_MuBlend/E_MuTransfer procs for the unit, scale hit count by class level, then start E_MuBlend mode 0. */
void fn_80186BC0(void *proc);


void fn_80186E10(void *arg0);


void fn_80186F0C(void *proc);
#pragma opt_strength_reduction on

void fn_8018715C(void *arg0);


void fn_801872CC(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_common_subs on
void fn_80187344(void *arg0);
#pragma pop
void fn_801877C4(void *arg0);
#pragma pop
#pragma global_optimizer off
void fn_80187BD4(void *arg0);
#pragma global_optimizer reset
void fn_80187D70(void *arg0);
#pragma opt_strength_reduction on
#pragma optimization_level 4
void fn_80187FBC(void *arg0);
#pragma optimization_level 4
#pragma opt_strength_reduction on

#pragma global_optimizer off
void fn_8018820C(void *arg0);
#pragma global_optimizer on
void fn_80188368(void *arg0);
#pragma push
#pragma optimization_level 3
void fn_8018851C(void *arg0);
#pragma pop
void fn_80188820(void *anim);


static inline u8 MoveAnim_IsBlendMode(u8 mode) {
    u8 enabled = 1;
    if (!(1 >= (u8)(mode - 1))) enabled = 0;
    return enabled;
}

#pragma push
void fn_80188B4C(void *anim) {
    void fn_80050C90(void *);
    void fn_8004FE98(void *, s32);
    void fn_8000A388(void *, void *, void *);
    void fn_80185078(void *, void *);
    void fn_80050BCC(void *, s32);
    s32 ConsolePrintf(const char *, ...);
    void fn_8014746C(s32, s32);
    void fn_800C4588(void *);

    extern u16 lbl_80295A78[36];
    extern u8 lbl_80367289;
    extern u8 lbl_802CA518[];
    extern u8 lbl_803301A8[];
    extern u8 lbl_80278E24[];

    u8 fadeKey[0x34];
    u8 *self;
    s8 x;
    s32 y;
    u8 *unit;
    s16 degrees;
    f32 angle;
    u16 flags;
    s32 alpha;
    u8 blend;
    u8 slot;

    self = (u8 *)anim;
    if (M2C_FIELD(self, u16 *, 0x52) & 0x80) {
        unit = M2C_FIELD(self, u8 **, 0x30);
        x = (s8)unit[0x19E];
        y = *(s8 *)(unit + 0x19F);
        fn_80050C90(unit);

        unit = M2C_FIELD(self, u8 **, 0x30);
        switch (self[0x5A]) {
        case 4:  degrees = 0;   break;
        case 6:  degrees = 45;  break;
        case 2:  degrees = 90;  break;
        case 10: degrees = 135; break;
        case 8:  degrees = 180; break;
        case 9:  degrees = 225; break;
        case 1:  degrees = 270; break;
        case 5:  degrees = 315; break;
        default: degrees = 0;   break;
        }

        angle = (f32)degrees;
        *(void **)(fadeKey + 0x30) = unit;
        fn_8000A388(lbl_80295A78, fn_80185078, fadeKey);

        if (angle != (f32)M2C_FIELD(unit, s16 *, 0x15C) / 50.0f) {
            M2C_FIELD(unit, s16 *, 0x15C) = (s16)(50.0f * angle);
        }

        unit = M2C_FIELD(self, u8 **, 0x30);
        if (unit[2] != 0) {
            fn_8004FE98(unit, 0);
        }

        flags = M2C_FIELD(self, u16 *, 0x52);
        alpha = 255;
        if (flags & 0x10) {
            alpha = 255;
        }
        if (flags & 0x20) {
            alpha = 0;
        }
        blend = MoveAnim_IsBlendMode(lbl_80367289);
        if (blend) {
            unit = M2C_FIELD(self, u8 **, 0x30);
            if (M2C_FIELD(unit, u8 **, 0x190)[8] == 1 &&
                (lbl_802CA518 + x + y * 0x40)[0x200D] == 0) {
                alpha = 0;
            }
        }

        fn_80050BCC(M2C_FIELD(self, void **, 0x30), alpha);
    }

    slot = self[0x6A];
    if ((s8)slot != -1) {
        ConsolePrintf((const char *)(lbl_80278E24 + 0x4C3),
                   **(const char ***)(lbl_803301A8 + slot * 0x30));
        fn_8014746C(self[0x6A], 250);
    }

    fn_800C4588(M2C_FIELD(self, void **, 0x54));
    M2C_FIELD(self, void **, 0x54) = NULL;
    fn_800C4588(M2C_FIELD(self, void **, 0x6C));
    M2C_FIELD(self, void **, 0x6C) = NULL;
}

#pragma pop
void fn_80188DBC(void *arg0) {
    void fn_8000A388(void *, void *, void *);
    void *fn_8000CA64(void *, s32);
    void fn_80185078(void *, void *);
    extern u16 lbl_80295A78[36];
    u8 sp8[0x34];
    void *unit;
    void *proc;
    u8 dir;
    s16 angle;
    f32 fangle;

    if ((*(u16 *)((u8 *)arg0 + 0x52) & 0xF) == 0) {
        return;
    }
    dir = ((u8 *)arg0)[0x5A];
    unit = *(void **)((u8 *)arg0 + 0x30);
    switch (dir) {
    case 4:
        angle = 0;
        break;
    case 6:
        angle = 0x2D;
        break;
    case 2:
        angle = 0x5A;
        break;
    case 10:
        angle = 0x87;
        break;
    case 8:
        angle = 0xB4;
        break;
    case 9:
        angle = 0xE1;
        break;
    case 1:
        angle = 0x10E;
        break;
    case 5:
        angle = 0x13B;
        break;
    default:
        angle = 0;
        break;
    }
    fangle = (f32)angle;
    *(void **)(sp8 + 0x30) = unit;
    fn_8000A388(&lbl_80295A78, fn_80185078, sp8);
    if (fangle == ((f32)*(s16 *)((u8 *)unit + 0x15C) / 50.0f)) {
        return;
    }
    proc = fn_8000CA64(&lbl_80295A78, 0);
    *(void **)((u8 *)proc + 0x30) = unit;
    *(f32 *)((u8 *)proc + 0x34) = fangle;
    *(s32 *)((u8 *)proc + 0x38) = 0x10;
}

void fn_80188EF4(void *arg0) {
    void fn_8000C188(void);
    f32 fn_80059F64(f32, f32, f32, f32);
    void fn_8005F7B0(void *, u8);
    extern f64 lbl_8036AD10;
    void *ptr;

    *(f32 *)((char *)arg0 + 0x3C) += 1.0f;
    if (*(f32 *)((char *)arg0 + 0x3C) >= *(f32 *)((char *)arg0 + 0x38)) {
        *(f32 *)((char *)arg0 + 0x3C) = *(f32 *)((char *)arg0 + 0x38);
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
        fn_8000C188__pt(arg0);
#else
        fn_8000C188();
#endif

    }
    ptr = (void *)(*(s32 *)((char *)arg0 + 0x30) + 0x1C);
    fn_8005F7B0(ptr, (u8)(s32)fn_80059F64((f32)*(u8 *)((char *)arg0 + 0x50),
        (f32)*(u8 *)((char *)arg0 + 0x51),
        *(f32 *)((char *)arg0 + 0x38),
        *(f32 *)((char *)arg0 + 0x3C)));
}

#pragma push
#pragma optimization_level 3
void fn_80188FAC(void *p) {
    void fn_8000C070(void *, s32);
    extern u8 lbl_80367289;
    extern u8 lbl_802CA518[];
    s32 x, y;
    void *unit;

    M2C_FIELD(p, f32 *, 0x38) = 16.0f;
    M2C_FIELD(p, f32 *, 0x3C) = 0.0f;
    M2C_FIELD(p, u8 *, 0x50) = 255;
    M2C_FIELD(p, u8 *, 0x51) = 255;
    unit = M2C_FIELD(p, void **, 0x30);
    x = M2C_FIELD(unit, f32 *, 4);
    y = M2C_FIELD(unit, f32 *, 8);
    switch (M2C_FIELD(p, u16 *, 0x52) & 0x30) {
    case 0x10:
        M2C_FIELD(p, u8 *, 0x50) = 0;
        break;
    case 0x20:
        M2C_FIELD(p, u8 *, 0x51) = 0;
        break;
    }
    if (MoveAnim_IsBlendMode(lbl_80367289) &&
        M2C_FIELD(M2C_FIELD(M2C_FIELD(p, void **, 0x30), void **, 0x190), u8 *, 8) == 1 &&
        lbl_802CA518[(s8)x + ((s8)y << 6) + 0x200D] == 0) {
        fn_8000C070(p, 0);
    }
}
#pragma pop
static inline s32 alpha_801890B4(u8 *self) {
    s32 alpha = (M2C_FIELD(self, u16 *, 0x52) & 0x10) ? 255 : 255;
    if (M2C_FIELD(self, u16 *, 0x52) & 0x20) {
        alpha = 0;
    }
    return alpha;
}
#pragma push
#pragma optimization_level 3
#pragma always_inline on
static inline void Body_801890B4(void *anim) {
    void fn_80050C90(void *);
    void fn_8004FE98(void *, s32);
    void fn_8000A388(void *, void *, void *);
    void fn_80185078(void *, void *);
    void fn_80050BCC(void *, s32);
    s32 ConsolePrintf(const char *, ...);
    void fn_8014746C(s32, s32);
    void fn_800C4588(void *);

    extern u16 lbl_80295A78[36];
    extern u8 lbl_80367289;
    extern u8 lbl_802CA518[];
    extern u8 lbl_803301A8[];
    extern u8 lbl_80278E24[];

    u8 fadeKey[0x34];
    u8 *self;
    s8 x;
    s32 y;
    u8 *unit;
    s16 degrees;
    f32 angle;
    s32 alpha;
    u8 blend;
    u8 slot;

    self = (u8 *)anim;
    if (M2C_FIELD(self, u16 *, 0x52) & 0x80) {
        unit = M2C_FIELD(self, u8 **, 0x30);
        x = unit[0x19E];
        y = ((s8 *)unit)[0x19F];
        fn_80050C90(unit);

        unit = M2C_FIELD(self, u8 **, 0x30);
        switch (self[0x5A]) {
        case 4:  degrees = 0;   break;
        case 6:  degrees = 45;  break;
        case 2:  degrees = 90;  break;
        case 10: degrees = 135; break;
        case 8:  degrees = 180; break;
        case 9:  degrees = 225; break;
        case 1:  degrees = 270; break;
        case 5:  degrees = 315; break;
        default: degrees = 0;   break;
        }

        angle = (f32)degrees;
        *(void **)(fadeKey + 0x30) = unit;
        fn_8000A388(lbl_80295A78, fn_80185078, fadeKey);

        if (angle != (f32)M2C_FIELD(unit, s16 *, 0x15C) / 50.0f) {
            M2C_FIELD(unit, s16 *, 0x15C) = (s16)(50.0f * angle);
        }

        unit = M2C_FIELD(self, u8 **, 0x30);
        if (unit[2] != 0) {
            fn_8004FE98(unit, 0);
        }

        alpha = alpha_801890B4(self);
        blend = MoveAnim_IsBlendMode(lbl_80367289);
        if (blend) {
            unit = M2C_FIELD(self, u8 **, 0x30);
            if (M2C_FIELD(unit, u8 **, 0x190)[8] == 1 &&
                (lbl_802CA518 + x + y * 0x40)[0x200D] == 0) {
                alpha = 0;
            }
        }

        fn_80050BCC(M2C_FIELD(self, void **, 0x30), alpha);
    }

    slot = self[0x6A];
    if ((s8)slot != -1) {
        ConsolePrintf((const char *)(lbl_80278E24 + 0x4C3),
                   **(const char ***)(lbl_803301A8 + slot * 0x30));
        fn_8014746C(self[0x6A], 250);
    }

    fn_800C4588(M2C_FIELD(self, void **, 0x54));
    M2C_FIELD(self, void **, 0x54) = NULL;
    fn_800C4588(M2C_FIELD(self, void **, 0x6C));
    M2C_FIELD(self, void **, 0x6C) = NULL;
}
#pragma always_inline reset
void fn_801890B4(void *anim) {
    Body_801890B4(anim);
}
#pragma pop

#pragma global_optimizer off
/* Advance a unit move animation: lerp xyz, optional fast-forward, update camera. */
#if TARGET_PC /* mods (docs/port/MODS.md): speed.map = fast reports Game Speed Fast */
#ifdef __cplusplus
extern "C" {
#endif
int fe9_gamespeed(int v);
#ifdef __cplusplus
}
#endif
#define FE9_GAMESPEED(v) fe9_gamespeed(v)
#else
#define FE9_GAMESPEED(v) (v)
#endif
void fn_8018931C(void *anim, f32 scaleArg) {
    void fn_8000C188(void *);
    void fn_80050BCC(void *, s32);
    f32 fn_80059F64(f32, f32, f32, f32);
    void fn_8014CAD4(void *, f32, f32);
    extern u8 lbl_80330708[];
    extern u8 lbl_803301A8[];
    extern void *lbl_80367240;
    extern f32 lbl_8036AD18, lbl_8036ACF8, lbl_8036AD08, lbl_8036AD1C, lbl_8036ACD8;
    f32 duration;



    f32 step;
    f32 scale;
    f64 dy, dx;
    f32 minimum;
    f32 distance;
    u8 fast;
    u32 flags;
    u8 index;
    u8 *p;
    duration = M2C_FIELD(anim, f32 *, 0x38);
    flags = M2C_FIELD(lbl_80367240, u32 *, 4);
    if (M2C_FIELD(anim, u16 *, 0x52) & 0x80)
        fast = 0;
    else if (FE9_GAMESPEED(((u32)lbl_80330708[0x9C] >> 5U) & 1U) == 1U)
        fast = 1;
    else if (lbl_80330708[0x57] >= 2 && (flags & 0x100))
        fast = 1;
    else
        fast = 0;
    if (fast) {
        step = duration * lbl_8036AD18;
        if (step < (1.0f))
            step = (1.0f);
        M2C_FIELD(M2C_FIELD(anim, void **, 0x34), f32 *, 0x5C) = lbl_8036AD08;
    } else {
        M2C_FIELD(M2C_FIELD(anim, void **, 0x34), f32 *, 0x5C) = step = (1.0f);
    }
    if (M2C_FIELD(anim, u16 *, 0x52) & 0x8000) {
        scaleArg = lbl_8036AD1C * (f32)__fabs(M2C_FIELD(anim, f32 *, 0x48) - M2C_FIELD(anim, f32 *, 0x44));
        if (scaleArg < (1.0f))
            scaleArg = (1.0f);
        duration = (s32)(duration * scaleArg);
    }
    M2C_FIELD(anim, f32 *, 0x3C) += step;
    if (M2C_FIELD(anim, f32 *, 0x3C) >= duration) {
        M2C_FIELD(anim, f32 *, 0x3C) = duration;
        M2C_FIELD(anim, u8 *, 0x58)++;
        fn_8000C188(anim);
    }
    {
        f32 x = fn_80059F64(lbl_8036ACD8 + (f32)(s8)M2C_FIELD(anim, u8 *, 0x40),
                          lbl_8036ACD8 + (f32)(s8)M2C_FIELD(anim, u8 *, 0x42),
                          duration, M2C_FIELD(anim, f32 *, 0x3C));
        f32 y;
        f32 z;
        y = fn_80059F64(lbl_8036ACD8 + (f32)(s8)M2C_FIELD(anim, u8 *, 0x41),
                      lbl_8036ACD8 + (f32)(s8)M2C_FIELD(anim, u8 *, 0x43),
                      duration, M2C_FIELD(anim, f32 *, 0x3C));
        z = fn_80059F64(M2C_FIELD(anim, f32 *, 0x44), M2C_FIELD(anim, f32 *, 0x48), duration,
                      M2C_FIELD(anim, f32 *, 0x3C));
        p = M2C_FIELD(anim, u8 **, 0x30);
        dy = __fabs(y - M2C_FIELD(p, f32 *, 8));
        dx = __fabs(x - M2C_FIELD(p, f32 *, 4));
        M2C_FIELD(anim, f32 *, 0x4C) = M2C_FIELD(anim, f32 *, 0x4C) + ((f32)dx + (f32)dy);
        M2C_FIELD(M2C_FIELD(anim, void **, 0x30), f32 *, 4) = x;
        M2C_FIELD(M2C_FIELD(anim, void **, 0x30), f32 *, 8) = y;
        M2C_FIELD(M2C_FIELD(anim, void **, 0x30), f32 *, 12) = z;
        if (M2C_FIELD(anim, u16 *, 0x52) & 0x40) {
            *(f32 *)(lbl_80330708 + 0x524) = x;
            *(f32 *)(lbl_80330708 + 0x528) = y;
            fn_8014CAD4(lbl_80330708, x, y);
            *(f32 *)(lbl_80330708 + 0x534) = x;
            *(f32 *)(lbl_80330708 + 0x538) = y;
        }
        fn_80050BCC(M2C_FIELD(anim, void **, 0x30),
                    (s32)fn_80059F64((f32)M2C_FIELD(anim, u8 *, 0x50), (f32)M2C_FIELD(anim, u8 *, 0x51),
                                   duration, M2C_FIELD(anim, f32 *, 0x3C)));
        index = M2C_FIELD(anim, u8 *, 0x6A);
        if ((s8)index != -1) {
            p = lbl_803301A8 + index * 0x30;
            M2C_FIELD(p, f32 *, 0x1C) = x;
            M2C_FIELD(p, f32 *, 0x20) = y;
            M2C_FIELD(p, f32 *, 0x24) = z;
            p[12] |= 2;
        }
    }
}

#pragma dont_inline on
#pragma global_optimizer off
void fn_80189698(void *self) {
    void fn_8000A388(void *, void *, void *);
    void *fn_8000CA64(void *, void *);
    void fn_8000C070(void*, u32);
    u8 fn_8004C0F0(void *);
    u8 fn_8004C00C(void *);
    void fn_8004FE90(void *, u8);
    void fn_8004FE98(void *, s32);
    char *fn_800506E0(void *, s32);
    void *fn_800508C4(void *);
    f32 fn_80059F64(f32, f32, f32, f32);
    void fn_8005FC74(void *, void *, s32);
    void fn_8005FEE8(void *, f32);
    s32 fn_80060440(void *);
    void *fn_800639B4(void *);
    f32 fn_80023430(void *, f32, f32);
    void fn_8012B3C0(s32, s32, s32);
    void fn_80185078(void *, void *);
    extern u8 lbl_80295A00[];
    extern u8 lbl_80330708[];
    extern u8 lbl_802CA518[];
    extern u8 lbl_802B14E4[];
    extern u8 lbl_80367289;
    extern void *lbl_80367240;
    extern f32 lbl_8036ACEC, lbl_8036ACF0, lbl_8036ACF4, lbl_8036ACF8, lbl_8036ACE8, lbl_8036ACD8;

    u8 key1a[0x38];
    u8 key1b[0x38];
    u8 key2a[0x38];
    u8 key2b[0x38];
    u8 keyAng[0x38];
    u8 *base;
    u32 dir;
    u32 bump;
    void *unit;
    s32 yShift;
    s32 ox, oy, x, y;
    s32 frames;

    M2C_FIELD(self, f32 *, 0x3C) = (0.0f);
    base = lbl_80295A00;
    dir = M2C_FIELD(self, u8 **, 0x54)[M2C_FIELD(self, u8 *, 0x58)];
    M2C_FIELD(self, u8 *, 0x40) = M2C_FIELD(self, u8 *, 0x42);
    M2C_FIELD(self, u8 *, 0x41) = M2C_FIELD(self, u8 *, 0x43);

    switch (dir) {
    case 16: {
        u8 fast;
        u32 padFlags;
        void *end;
        void *old;
        void *model;
        s32 frame;
        s32 lvl;
        f32 start;
        void *obj;
        void *proc;
        s32 count;
        M2C_FIELD(M2C_FIELD(self, void **, 0x30), f32 *, 0x78) = (1.0f);
        padFlags = M2C_FIELD(lbl_80367240, u32 *, 4);
        if (M2C_FIELD(self, u16 *, 0x52) & 0x80)
            fast = 0;
        else if (FE9_GAMESPEED(((u32)lbl_80330708[0x9C] >> 5U) & 1U) == 1U)
            fast = 1;
        else if (lbl_80330708[0x57] >= 2 && (padFlags & 0x100))
            fast = 1;
        else
            fast = 0;
        if (fast) {
            obj = M2C_FIELD(self, void **, 0x30);
            count = 0x10;
            if (fn_8004C0F0(obj)) {
                M2C_FIELD(key1a, void **, 0x30) = obj;
                fn_8000A388(base + 0, fn_80185078, key1a);
                M2C_FIELD(key1b, void **, 0x30) = obj;
                fn_8000A388(base + 0x20, fn_80185078, key1b);
                lvl = M2C_FIELD(fn_800508C4(obj), u8 *, 9);
                if (lvl > 0x14) {
                    if (lvl > 0x28)
                        count <<= 1;
                    else
                        count = (s32)((f32)count + fn_80059F64((0.0f), lbl_8036ACF4, lbl_8036ACF0, (f32)(lvl - 0x14)));
                }
                if (count == 0 || fn_80060440((u8 *)obj + 0x1C) >= 4) {
                    fn_8004FE98(obj, 0);
                } else {
                    proc = fn_8000CA64(base + 0, 0);
                    M2C_FIELD(proc, void **, 0x30) = obj;
                    M2C_FIELD(proc, void **, 0x34) = (u8 *)obj + 0x1C;
                    M2C_FIELD(proc, s32 *, 0x38) = 0;
                    M2C_FIELD(proc, s32 *, 0x3C) = count;
                    M2C_FIELD(proc, s32 *, 0x40) = 0;
                    end = fn_800639B4(fn_800506E0(M2C_FIELD(proc, void **, 0x30), 0));
                    model = M2C_FIELD(proc, void **, 0x34);
                    frame = 0;
                    old = M2C_FIELD(model, void **, 0x44);
                    if (old) {
                        start = (f32)M2C_FIELD(old, s32 *, 0x14);
                        frame = (s32)fn_80059F64((f32)M2C_FIELD(end, s32 *, 0x14), (f32)M2C_FIELD(end, s32 *, 0x18),
                                               (f32)M2C_FIELD(old, s32 *, 0x18) - start,
                                               M2C_FIELD(model, f32 *, 0x58) - start);
                    }
                    fn_8005FC74(M2C_FIELD(proc, void **, 0x34), end, 1);
                    fn_8005FEE8(M2C_FIELD(proc, void **, 0x34), (f32)frame);
                    fn_8004FE90(M2C_FIELD(proc, void **, 0x30), (u8)M2C_FIELD(proc, s32 *, 0x38));
                }
            }
        } else {
            obj = M2C_FIELD(self, void **, 0x30);
            count = 0x10;
            if (fn_8004C0F0(obj)) {
                M2C_FIELD(key2a, void **, 0x30) = obj;
                fn_8000A388(base + 0, fn_80185078, key2a);
                M2C_FIELD(key2b, void **, 0x30) = obj;
                fn_8000A388(base + 0x20, fn_80185078, key2b);
                lvl = M2C_FIELD(fn_800508C4(obj), u8 *, 9);
                if (lvl > 0x14) {
                    if (lvl > 0x28)
                        count <<= 1;
                    else
                        count = (s32)((f32)count + fn_80059F64((0.0f), lbl_8036ACF4, lbl_8036ACF0, (f32)(lvl - 0x14)));
                }
                if (count == 0 || fn_80060440((u8 *)obj + 0x1C) >= 4) {
                    fn_8004FE98(obj, 0);
                } else {
                    proc = fn_8000CA64(base + 0, 0);
                    M2C_FIELD(proc, void **, 0x30) = obj;
                    M2C_FIELD(proc, void **, 0x34) = (u8 *)obj + 0x1C;
                    M2C_FIELD(proc, s32 *, 0x38) = 0;
                    M2C_FIELD(proc, s32 *, 0x3C) = count;
                    M2C_FIELD(proc, s32 *, 0x40) = 0;
                    end = fn_800639B4(fn_800506E0(M2C_FIELD(proc, void **, 0x30), 0));
                    model = M2C_FIELD(proc, void **, 0x34);
                    frame = 0;
                    old = M2C_FIELD(model, void **, 0x44);
                    if (old) {
                        start = (f32)M2C_FIELD(old, s32 *, 0x14);
                        frame = (s32)fn_80059F64((f32)M2C_FIELD(end, s32 *, 0x14), (f32)M2C_FIELD(end, s32 *, 0x18),
                                               (f32)M2C_FIELD(old, s32 *, 0x18) - start,
                                               M2C_FIELD(model, f32 *, 0x58) - start);
                    }
                    fn_8005FC74(M2C_FIELD(proc, void **, 0x34), end, 1);
                    fn_8005FEE8(M2C_FIELD(proc, void **, 0x34), (f32)frame);
                    fn_8004FE90(M2C_FIELD(proc, void **, 0x30), (u8)M2C_FIELD(proc, s32 *, 0x38));
                }
            }
        }
        {
            void *u = M2C_FIELD(self, void **, 0x30);
            f32 z0 = (0.0f);
            M2C_FIELD(u, f32 *, 0x10) = z0;
            M2C_FIELD(u, f32 *, 0x14) = z0;
            M2C_FIELD(u, f32 *, 0x18) = z0;
        }
        fn_8000C070(self, 0);
        return;
    }
    case 1:
        M2C_FIELD(self, u8 *, 0x42) = M2C_FIELD(self, u8 *, 0x40) - 1;
        M2C_FIELD(self, u8 *, 0x43) = M2C_FIELD(self, u8 *, 0x41);
        break;
    case 2:
        M2C_FIELD(self, u8 *, 0x42) = M2C_FIELD(self, u8 *, 0x40) + 1;
        M2C_FIELD(self, u8 *, 0x43) = M2C_FIELD(self, u8 *, 0x41);
        break;
    case 4:
        M2C_FIELD(self, u8 *, 0x42) = M2C_FIELD(self, u8 *, 0x40);
        M2C_FIELD(self, u8 *, 0x43) = M2C_FIELD(self, u8 *, 0x41) + 1;
        break;
    case 8:
        M2C_FIELD(self, u8 *, 0x42) = M2C_FIELD(self, u8 *, 0x40);
        M2C_FIELD(self, u8 *, 0x43) = M2C_FIELD(self, u8 *, 0x41) - 1;
        break;
    case 0: case 3: case 5: case 6: case 7: case 9:
    case 10: case 11: case 12: case 13: case 14: case 15:
        break;
    }

    x = M2C_FIELD(self, s8 *, 0x42);
    y = M2C_FIELD(self, s8 *, 0x43);
    ox = M2C_FIELD(self, s8 *, 0x40);
    oy = M2C_FIELD(self, s8 *, 0x41);
    yShift = y << 6;
    {
        u8 mapId = (lbl_802CA518 + x + yShift)[0xD];
        bump = M2C_FIELD(self, u8 **, 0x54)[M2C_FIELD(self, u8 *, 0x58) + 1];
        if (mapId != 0)
            unit = lbl_802B14E4 + (mapId - 1) * 0x280;
        else
            unit = 0;
    }

    if (!(M2C_FIELD(self, u16 *, 0x52) & 0x200) && unit != 0 && unit != M2C_FIELD(self, void **, 0x30) && fn_8004C00C(unit) == 0) {
        u8 fast;
        u32 padFlags = M2C_FIELD(lbl_80367240, u32 *, 4);
        void *proc;
        s32 bit80 = M2C_FIELD(self, u16 *, 0x52) & 0x80;
        if (bit80)
            fast = 0;
        else if (FE9_GAMESPEED(((u32)lbl_80330708[0x9C] >> 5U) & 1U) == 1U)
            fast = 1;
        else if (lbl_80330708[0x57] >= 2 && (padFlags & 0x100))
            fast = 1;
        else
            fast = 0;
        if (bit80 != 0) {
            void *parent = M2C_FIELD(self, void **, 0x18);
            if (!(M2C_FIELD(unit, u32 *, 0x1A0) & 0x10000DC)) {
                proc = fn_8000CA64(base + 0x184, parent);
                M2C_FIELD(proc, void **, 0x30) = unit;
                M2C_FIELD(proc, s32 *, 0x38) = dir;
                M2C_FIELD(proc, s32 *, 0x3C) = bump;
                M2C_FIELD(proc, u8 *, 0x64) = fast;
            }
        } else if (!(M2C_FIELD(unit, u32 *, 0x1A0) & 0x10000DC)) {
            proc = fn_8000CA64(base + 0x184, 0);
            M2C_FIELD(proc, void **, 0x30) = unit;
            M2C_FIELD(proc, s32 *, 0x38) = dir;
            M2C_FIELD(proc, s32 *, 0x3C) = bump;
            M2C_FIELD(proc, u8 *, 0x64) = fast;
        }
    }

    if (M2C_FIELD(self, u16 *, 0x52) & 0x8000) {
        {
            u8 *p = (u8 *)M2C_FIELD(self, void **, 0x6C) + M2C_FIELD(self, u8 *, 0x58) * 0xC;
            M2C_FIELD(self, f32 *, 0x44) = *(f32 *)(p + 4);
        }
        {
            u8 *p = (u8 *)M2C_FIELD(self, void **, 0x6C) + M2C_FIELD(self, u8 *, 0x58) * 0xC;
            M2C_FIELD(self, f32 *, 0x48) = *(f32 *)(p + 0x10);
        }
    } else {
        f32 h0;
        f32 mapX;
        void *obj;
        obj = M2C_FIELD(self, void **, 0x30);
        h0 = M2C_FIELD(obj, f32 *, 0xC);
        mapX = lbl_8036ACD8 + (f32)x;
        M2C_FIELD(self, f32 *, 0x44) = h0;
        M2C_FIELD(self, f32 *, 0x48) = fn_80023430(lbl_802CA518, mapX, lbl_8036ACD8 + (f32)y);
        fn_8012B3C0(x, y, 0);
    }

    M2C_FIELD(self, u8 *, 0x50) = 0xFF;
    M2C_FIELD(self, u8 *, 0x51) = 0xFF;
    switch (M2C_FIELD(self, u16 *, 0x52) & 0x30) {
    case 0x10:
        if (M2C_FIELD(self, u8 *, 0x58) == 0)
            M2C_FIELD(self, u8 *, 0x50) = 0;
        break;
    case 0x20:
        if ((s32)M2C_FIELD(self, u8 *, 0x58) == (s32)M2C_FIELD(self, u8 *, 0x59) - 1)
            M2C_FIELD(self, u8 *, 0x51) = 0;
        break;
    }

    {
        u8 flag = 1;
        u32 mode = (u8)(lbl_80367289 - 1);
        u32 test = ((u32)flag | ~mode) - (((u32)flag - mode) >> 1);
        if ((test >> 31) == 0)
            flag = 0;
        if (flag) {
            void *obj;
            obj = M2C_FIELD(self, void **, 0x30);
            if (M2C_FIELD(obj, u8 **, 0x190)[8] == 1) {
                u8 *mapTile = lbl_802CA518 + 0x200D;
                if (mapTile[ox + (oy << 6)] == 0)
                    M2C_FIELD(self, u8 *, 0x50) = 0;
                if (mapTile[x + yShift] == 0)
                    M2C_FIELD(self, u8 *, 0x51) = 0;
            }
        }
    }

    {
        u8 fast;
        u32 padFlags;
        frames = (s32)M2C_FIELD(self, f32 *, 0x38);
        padFlags = M2C_FIELD(lbl_80367240, u32 *, 4);
        if (M2C_FIELD(self, u16 *, 0x52) & 0x80)
            fast = 0;
        else if (FE9_GAMESPEED(((u32)lbl_80330708[0x9C] >> 5U) & 1U) == 1U)
            fast = 1;
        else if (lbl_80330708[0x57] >= 2 && (padFlags & 0x100))
            fast = 1;
        else
            fast = 0;
        if (fast)
            frames = frames / 2;
    }

    {
        s16 angle;
        f32 degrees;
        f32 scale;
        void *obj;
        void *proc;
        obj = M2C_FIELD(self, void **, 0x30);
        switch (dir & 0xFF) {
        case 4: angle = 0; break;
        case 6: angle = 0x2D; break;
        case 2: angle = 0x5A; break;
        case 10: angle = 0x87; break;
        case 8: angle = 0xB4; break;
        case 9: angle = 0xE1; break;
        case 1: angle = 0x10E; break;
        case 5: angle = 0x13B; break;
        default: angle = 0; break;
        }
        degrees = (f32)angle;
        M2C_FIELD(keyAng, void **, 0x30) = obj;
        fn_8000A388(base + 0x78, fn_80185078, keyAng);
        scale = lbl_8036ACE8;
        if (degrees != (f32)M2C_FIELD(obj, s16 *, 0x15C) / scale) {
            if (frames <= 0) {
                M2C_FIELD(obj, s16 *, 0x15C) = (s16)(s32)(scale * degrees);
            } else {
                proc = fn_8000CA64(base + 0x78, 0);
                M2C_FIELD(proc, void **, 0x30) = obj;
                M2C_FIELD(proc, f32 *, 0x34) = degrees;
                M2C_FIELD(proc, s32 *, 0x38) = frames;
            }
        }
    }
}
#pragma global_optimizer reset
#pragma dont_inline reset
void fn_8018A0A8(void *arg0) {
 void * fn_8000CA64(void*, u32);
 void fn_8000A388(void *,void *,void *);
 u8 fn_8004C0F0(void *);
 void *fn_800508C4(void *);
 void fn_8004FE98(void *,s32);
 char *fn_800506E0(void *,s32);
 void *fn_800639B4(void *);
 s32 fn_80060440(void *);
 void fn_8005FC74(void *,void *,s32);
 void fn_8005FEE8(void *,f32);
 void fn_8004FE90(void *,u8);
 f32 fn_80059F64(f32,f32,f32,f32);
 extern u8 lbl_80295A00[];
 extern f32 lbl_8036ACEC,lbl_8036AD20,lbl_8036AD0C,lbl_8036ACF0,lbl_8036AD24,lbl_8036ACE8;
 u8 *base=lbl_80295A00;
 void *info;

 M2C_FIELD(arg0,u8 *,0x58)=0;
 M2C_FIELD(arg0,f32 *,0x4c)=(0.0f);
 if(*M2C_FIELD(arg0,u8 **,0x54)==16) {
 if(M2C_FIELD(arg0,u16 *,0x52)&0x30) fn_8000C070(arg0,2); else fn_8000C070(arg0,0);
 return;
 }
 info=fn_800508C4(M2C_FIELD(arg0,void **,0x30));
 M2C_FIELD(arg0,void **,0x34)=(u8*)M2C_FIELD(arg0,void **,0x30)+0x1c;
 M2C_FIELD(arg0,f32 *,0x38)=(s32)((M2C_FIELD(info,u8 *,9)*10)/16.666666f);
 if(M2C_FIELD(arg0,f32 *,0x38)<8.0f) M2C_FIELD(arg0,f32 *,0x38)=8.0f;
 if(M2C_FIELD(arg0,u16 *,0x52)&0x100) {
 u8 key1a[0x38], key1b[0x38];
 void *obj = M2C_FIELD(arg0,void **,0x30);
 s32 count=8;
 void *proc; s32 frame; void *end; void *old; void *model; s32 lvl; f32 start;
 if(fn_8004C0F0(obj)) {
 M2C_FIELD(key1a,void **,0x30)=obj;
 fn_8000A388(base,fn_80185078,key1a);
 M2C_FIELD(key1b,void **,0x30)=obj;
 fn_8000A388(base+0x20,fn_80185078,key1b);
 lvl=M2C_FIELD(fn_800508C4(obj),u8 *,9);
 if(lvl>20) { if(lvl>40) count<<=1; else count=(s32)(count+fn_80059F64((0.0f),lbl_8036AD0C,lbl_8036ACF0,(f32)(lvl-20))); }
 if(count==0 || fn_80060440((u8*)obj+0x1c)>=4) fn_8004FE98(obj,15);
 else {
 proc=fn_8000CA64(base,0);
 M2C_FIELD(proc,void **,0x30)=obj;
 M2C_FIELD(proc,void **,0x34)=(u8*)obj+0x1c;
 M2C_FIELD(proc,s32 *,0x38)=15;
 M2C_FIELD(proc,s32 *,0x3c)=count;
 M2C_FIELD(proc,s32 *,0x40)=0;
 end=fn_800639B4(fn_800506E0(M2C_FIELD(proc,void **,0x30),15));
 model=M2C_FIELD(proc,void **,0x34); frame=0;
 old=M2C_FIELD(model,void **,0x44);
 if(old) { start=(f32)M2C_FIELD(old,s32 *,0x14); frame=(s32)fn_80059F64((f32)M2C_FIELD(end,s32 *,0x14),(f32)M2C_FIELD(end,s32 *,0x18),(f32)M2C_FIELD(old,s32 *,0x18)-start,M2C_FIELD(model,f32 *,0x58)-start); }
 fn_8005FC74(M2C_FIELD(proc,void **,0x34),end,1);
 fn_8005FEE8(M2C_FIELD(proc,void **,0x34),(f32)frame);
 fn_8004FE90(M2C_FIELD(proc,void **,0x30),(u8)M2C_FIELD(proc,s32 *,0x38));
 }
 }
 M2C_FIELD(arg0,f32 *,0x38)*=lbl_8036AD24;
} else {
 u8 key2a[0x38], key2b[0x38];
 void *obj = M2C_FIELD(arg0,void **,0x30);
 s32 count=8;
 void *proc; s32 frame; void *end; void *old; void *model; s32 lvl; f32 start;
 if(fn_8004C0F0(obj)) {
 M2C_FIELD(key2a,void **,0x30)=obj;
 fn_8000A388(base,fn_80185078,key2a);
 M2C_FIELD(key2b,void **,0x30)=obj;
 fn_8000A388(base+0x20,fn_80185078,key2b);
 lvl=M2C_FIELD(fn_800508C4(obj),u8 *,9);
 if(lvl>20) { if(lvl>40) count<<=1; else count=(s32)(count+fn_80059F64((0.0f),lbl_8036AD0C,lbl_8036ACF0,(f32)(lvl-20))); }
 if(count==0 || fn_80060440((u8*)obj+0x1c)>=4) fn_8004FE98(obj,1);
 else {
 proc=fn_8000CA64(base,0);
 M2C_FIELD(proc,void **,0x30)=obj;
 M2C_FIELD(proc,void **,0x34)=(u8*)obj+0x1c;
 M2C_FIELD(proc,s32 *,0x38)=1;
 M2C_FIELD(proc,s32 *,0x3c)=count;
 M2C_FIELD(proc,s32 *,0x40)=0;
 end=fn_800639B4(fn_800506E0(M2C_FIELD(proc,void **,0x30),1));
 model=M2C_FIELD(proc,void **,0x34); frame=0;
 old=M2C_FIELD(model,void **,0x44);
 if(old) { start=(f32)M2C_FIELD(old,s32 *,0x14); frame=(s32)fn_80059F64((f32)M2C_FIELD(end,s32 *,0x14),(f32)M2C_FIELD(end,s32 *,0x18),(f32)M2C_FIELD(old,s32 *,0x18)-start,M2C_FIELD(model,f32 *,0x58)-start); }
 fn_8005FC74(M2C_FIELD(proc,void **,0x34),end,1);
 fn_8005FEE8(M2C_FIELD(proc,void **,0x34),(f32)frame);
 fn_8004FE90(M2C_FIELD(proc,void **,0x30),(u8)M2C_FIELD(proc,s32 *,0x38));
 }
 }
 
}
 if(M2C_FIELD(arg0,u16 *,0x52)&0x30) {
 u8 key[0x38]; s16 angle; f32 degrees; void *obj=M2C_FIELD(arg0,void **,0x30);
 switch(*M2C_FIELD(arg0,u8 **,0x54)) {
 case 4:angle=0;break; case 6:angle=45;break; case 2:angle=90;break; case 10:angle=135;break;
 case 8:angle=180;break;case 9:angle=225;break;case 1:angle=270;break;case 5:angle=315;break;
 default:angle=0;break;
 }
 degrees=(f32)angle;
 M2C_FIELD(key,void **,0x30)=obj;
 fn_8000A388(base+0x78,fn_80185078,key);
 if(degrees!=M2C_FIELD(obj,s16 *,0x15c)/lbl_8036ACE8) M2C_FIELD(obj,s16 *,0x15c)=(s32)(lbl_8036ACE8*degrees);
 }
 M2C_FIELD(M2C_FIELD(arg0,void **,0x30),u32 *,0x1a0)&=~0x40;
 fn_80188820(arg0);
}
#pragma peephole reset
void fn_8018A6F4(void *anim);
#pragma global_optimizer reset
void fn_8018A7E4(void *arg0);
#pragma scheduling off
#pragma global_optimizer off
void fn_8018A7FC(void *arg0);
#pragma scheduling reset
#pragma global_optimizer reset
void fn_8018A824(void *proc);
#pragma cplusplus off
void fn_8018A91C(void *arg0);

/* Poll pad button IDs 0x14-0x1B to start/stop GActor node-link anims using lbl_80278E24 names. */
void fn_8018AD1C(void *self);


void fn_8018B004(void *arg0);


void fn_8018B010(void *arg0);
#pragma opt_lifetimes off
void fn_8018B060(void *arg0);
#pragma opt_lifetimes on
void fn_8018B2C4(void *arg0);


void fn_8018B2FC(void *arg0);
#pragma fp_contract off
#pragma global_optimizer off
void fn_8018B31C(void *arg0);
#pragma global_optimizer on
#pragma fp_contract on
void fn_8018B3AC(void *arg0);


void fn_8018B3DC(void *arg0);
#pragma push
#pragma opt_common_subs off
void fn_8018B434(void *arg0);
#pragma pop
void fn_8018B698(void *arg0);


void fn_8018B6A4(void *arg0);


void fn_8018B6DC(void *arg0);


void fn_8018B854(void *arg0);


void fn_8018B884(void *arg0);


void fn_8018B89C(void *arg0);
#pragma scheduling off
#pragma global_optimizer off
void fn_8018B920(void *arg0);
#pragma global_optimizer reset
#pragma scheduling reset
void fn_8018B934(void *arg0);
#pragma fp_contract reset
void fn_8018BA34(void *arg0);
#pragma push
#pragma opt_common_subs off
void fn_8018BAC8(void *arg0);
#pragma pop
void fn_8018BC28(void *arg0);
#pragma dont_inline reset
void fn_8018C680(void *arg0);
#pragma push
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void fn_8018C6C0(void *arg0);
#pragma pop

void fn_8018C964(void *arg0);


void fn_8018C9A4(void *arg0);


void fn_8018C9CC(void *arg0);


extern u8 lbl_80296044[];
#pragma opt_strength_reduction off
void fn_8018CA68(u32 arg0);
#pragma opt_strength_reduction reset
void fn_8018CAD8(s32 arg0, s32 arg1, s32 arg2);


void fn_8018CB7C(void *);


void fn_8018CB9C(void *arg0);


void fn_8018CC3C(void *arg0);


/* Ease light intensity from start to end over duration, scale channels 0/2 from channel 1, then finish the process. */
void fn_8018CCB8(void *proc);


void fn_8018CF08(void);


void fn_8018CF48(s32 arg0);
#pragma use_lmw_stmw on
void fn_8018CFA4(s32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_8018D034(void *arg0);
#pragma pop
void fn_8018D218(void *arg0);


void fn_8018D25C(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
static inline s32 AiItemTableIndex_inl(void *unit, void **entry) {
    u32 *fn_8000D2BC(char *);
    u8 fn_8003DAC4(void *, void **);
    s32 strcmp(s32, u32);
    extern u8 lbl_802798D0[];
    u32 *tbl = fn_8000D2BC((char *)((u32)lbl_802798D0 + 0x1D));
    s32 dist;
    s32 val;
    u32 t;
    if (!fn_8003DAC4(unit, entry)) {
        return -1;
    }
    dist = 0;
    while ((t = *tbl) != 0) {
        if (*(u32 *)entry != 0) {
            val = *(s32 *)*(void **)entry;
        } else {
            val = 0;
        }
        if (strcmp(val, t) == 0) {
            return dist;
        }
        tbl++;
        dist++;
    }
    return -1;
}

u8 fn_8018D294(void *arg0, s32 arg1);
#pragma push
#pragma opt_common_subs off
u8 fn_8018D4CC(void *arg0, s32 arg1);
#pragma pop

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_8018D7A4(s32 arg0, s32 arg1);


void fn_8018D7FC(void *arg0, void *arg1);


void fn_8018D864(void *arg0, s8 arg1, s8 arg2);
#pragma optimization_level 4
#pragma inline auto
extern u8 lbl_80296088[160];
extern f64 lbl_8036AD88;
extern f32 lbl_8036AD68;
extern f32 lbl_8036AD6C;
extern f32 lbl_8036AD70;
extern f32 lbl_8036AD74;
extern f32 lbl_8036AD78;
extern f32 lbl_8036AD7C;
extern f32 lbl_8036AD80;
extern f32 lbl_8036AD84;
#pragma optimization_level 4
#pragma inline auto
void *fn_8018D900(u8 arg0);
#pragma fp_contract on

void fn_8018DAD4(void);


void fn_8018DB10(void);


void fn_8018DB4C(void);


void fn_8018DB90(void);


void fn_8018DBD8(void);


void fn_8018DC18(void);


void fn_8018DC58(void);


extern u8 lbl_80296128[16];
void fn_8018DC98(void);


void fn_8018DCC0(s32 arg0);
#pragma global_optimizer off
void fn_8018DD0C(void *arg0);
#pragma global_optimizer off
void fn_8018DD3C(void *arg0);
#pragma global_optimizer on
void fn_8018DDA8(void *arg0);


static inline void Ui_DrawStatusPanelTextureAt(u8 *self, u16 index, f32 x, f32 y, f32 depth, u32 color, s32 alpha)
{
    void **fn_8006EDD8(s32, s32);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009EB0(s32, s32, s32, s32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007870(f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_800075D8(void);
    void fn_80007884(void);
    extern f32 lbl_8036ADA0, lbl_8036ADA4;
    void **p;
    u16 h, w;
    u8 *rgb = (u8 *)&color;
    if (index != 0xFFFF) {
        p = fn_8006EDD8(*(s32 *)(self + 0x34), index);
        h = *(u16 *)((u8 *)*p + 2);
        w = *(u16 *)*p;
        fn_8000A258();
        fn_80009D74(lbl_8036ADA0, lbl_8036ADA0, depth, lbl_8036ADA4);
        if (p[1]) fn_80009EB0(*(s32 *)(self + 0x34), index, 0, 0x11);
        else fn_80009F90(*(s32 *)(self + 0x34), index, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007870(lbl_8036ADA0);
        fn_80007838(x, y, lbl_8036ADA0, lbl_8036ADA0);
        fn_80007818(x + (f32)h, y + (f32)w, (f32)h, (f32)w);
        fn_800076AC(rgb[0], rgb[1], rgb[2], alpha);
        fn_800075D8();
        fn_80007884();
    }
}

#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
extern "C" void fn_8018DE24(void *arg0);
#pragma pop
#pragma cplusplus on
extern "C" void fn_8018E98C(void *arg0, s32 arg1);
#pragma push
#pragma optimization_level 2
extern "C" void fn_8018E9E8(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
#pragma cplusplus reset
void fn_8018EBC0(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off

static inline s32 Convoy_CountMatchingEC8C(void *target) {
    s32 count = 0;
    s32 i;
    extern u8 lbl_803200AC[];
    u8 *entry;
    if (!target) return count;
    entry = lbl_803200AC;
    for (i = 0; i < 200; i++, entry += 8) {
        void *item = *(void **)entry;
        if (item && !(entry[5] & 0x3F) && target == item) count++;
    }
    return count;
}

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
#pragma push
#pragma optimization_level 4
#pragma optimization_level 3
void fn_8018EC8C(void *arg0, s16 arg1, u8 arg2);
#pragma pop
#pragma push
#pragma opt_propagation off
void fn_8018EEB0(void *arg0, s16 arg1);
#pragma pop

void fn_8018EFE0(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void fn_8018F090(void *arg0);
#pragma cplusplus on
extern "C" void fn_8018F0CC(void *arg0, s32 arg1);
#pragma cplusplus reset

extern "C" void fn_8018F338(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction on
extern "C" s32 fn_8018F374(void *arg0);
#pragma pop

#pragma optimization_level 3
#pragma opt_lifetimes off
extern "C" void fn_8018F6E8(void *arg0, s32 arg1);
#pragma opt_lifetimes on
#pragma optimization_level reset
extern "C" void fn_8018F94C(void *arg0);
#pragma cplusplus on
extern "C" void fn_8018F988(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_8018F9E4(void *arg0);
#pragma pop
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

extern "C" void fn_8018FC1C(void *arg0);
#pragma push
#pragma optimization_level 4
extern "C" s32 fn_8018FC58(void *arg0);
#pragma pop
#pragma cplusplus reset

void *fn_8018FFB4(void *arg0, s16 arg1);
#pragma global_optimizer off
void fn_80190020(void *arg0);
#pragma global_optimizer reset
void *fn_80190074(void *arg0, s16 arg1);


void fn_801900E0(void *arg0);


void *fn_80190130(void *arg0, s16 arg1);


void fn_8019019C(void *arg0);


void *fn_801901EC(void *arg0, s16 arg1);


void fn_80190258(void *arg0);


void fn_801902A8(void *arg0);
#pragma cplusplus on
extern "C" void fn_801903D8(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_80190440(void *arg0);
#pragma global_optimizer on
#pragma cplusplus reset
extern "C" void fn_80190590(void *arg0);


/* Bind or clear the forge preview GActor for a weapon (xwp/forge/<name>_b.*). */
extern "C" void fn_801905FC(void *panel, s32 **weapon);
#pragma cplusplus reset

void *fn_80190818(void *arg0, s16 arg1);


void fn_801908B4(void);
#pragma cplusplus on
extern "C" void fn_801908B8(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_80190920(void *arg0);
#pragma cplusplus reset

s32 fn_801909E4(void *arg0, s32 *arg1);


void fn_80190A1C(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset


void fn_80190B00(void *arg0);


void *fn_80190B50(void *arg0, s16 arg1);
#pragma global_optimizer off
static inline s32 fn_80190BBC_add(s32 b, s32 x) { return b + x; }
void fn_80190BBC(void *arg0);
#pragma global_optimizer on
void *fn_80190C24(void *parent, void **names);
#pragma push
#pragma optimization_level 3
void *fn_80190D9C(void *parent, void **names);
#pragma pop
void fn_80190F14(void *);
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_80190F34(void *panel);
#pragma cplusplus reset
#pragma global_optimizer on

void fn_801910B4(void *arg0);


void fn_80191138(void *arg0);
#pragma cplusplus on
extern "C" void fn_80191194(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80191224(void *arg0);
#pragma cplusplus reset
void fn_8019129C(void *arg0);


void fn_801912C0(void *arg0);


void fn_80191374(void *arg0);


void fn_80191428(void *arg0);


void fn_801914DC(void *arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80191590(void *arg0);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_80191794(void *panel);


void fn_80191938(void *arg0);


void fn_801919B8(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma opt_common_subs off
void fn_80191AD0(void *panel);
#pragma opt_common_subs reset
void fn_80191C7C(void *arg0);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_80191CFC(void *arg0);
#pragma cplusplus on
#pragma push
#pragma optimization_level 3
#pragma global_optimizer off
extern "C" void fn_80191F2C(void *arg0);
#pragma pop
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801925A0(void *arg0);
#pragma push
#pragma optimization_level 4
extern "C" void fn_801927DC(void *arg0);
#pragma pop

#pragma cplusplus reset

#pragma global_optimizer reset
#pragma cplusplus reset

void fn_80192DB8(void *arg0);


void fn_80192E54(void *arg0);


void fn_80192EE8(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80192F70(void *arg0);


extern "C" void fn_80193344(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_80193540(void *self);
#pragma push
#pragma optimization_level 3
static inline u8 Unit_FindKeyInMask(s32 key, u8 *sp8) {
    extern u8 lbl_802B14E4[];
    s8 fn_80091DE0(void *, s32);
    s32 i;
    void *unit;
    u8 found=0;
    for (i = 1; i <= 0x9F; i++) {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + ((u8)i - 1) * 0x280;
        } else {
            unit = NULL;
        }
        if (*(u32 *)((u8 *)unit + 0x188) != 0 &&
            sp8[*(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8)] != 0 &&
            (s8)fn_80091DE0(unit, key) >= 0) {
            found = 1;
            break;
        }
    }
    return found;
}
void fn_80193668(void *arg0);
#pragma pop
#pragma cplusplus on
extern "C" void *fn_801938F8(void *arg0, s16 arg1, s16 arg2, s16 arg3);



extern "C" void *fn_80193950(void *arg0, s16 arg1, s16 arg2, s16 arg3);
#pragma cplusplus reset

void *fn_80193AF0(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void *fn_80193B60(void *arg0, s16 *arg1, s16 *arg2, s32 arg3);
#pragma cplusplus reset

void *fn_80193BB8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);


void fn_80193C3C(void **out, s32 *count, void **p_cur, void **p_end);
#pragma cplusplus on
/* Clone item into a new node and insert it before pos in the item list. */
extern "C" void fn_80193CFC(void *outNode, void *list, void *posRef, void *item);
#pragma cplusplus reset

int fn_80193DC0(void *arg0);


void *fn_80193DD8(u32 arg0);


void fn_80193E58(void);


void fn_80193E5C(void);


void fn_80193E88(void *arg0);


void fn_80193F3C(void *);
#pragma cplusplus on
extern "C" void fn_80140304(void *, s32);
extern "C" void fn_80193F5C(void *arg0);


extern "C" void fn_80193FE0(void *arg0);
#pragma cplusplus reset
void fn_80194064(void *arg0);


void fn_801940C0(void *arg0);


void fn_80194174(void);
#pragma cplusplus on
#pragma scheduling off
void fn_80194178(void *arg0);
#pragma scheduling reset
#pragma cplusplus reset

void fn_80194374(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_801943FC(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8019477C(void *arg0);

extern "C" void fn_80194988(void *arg0);


extern "C" void fn_80194BF8(void *arg0);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

void *fn_80194DA0(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);


extern u8 lbl_802966D8[16];
  void fn_80194E10(void);


s32 fn_80194E38(void);


  void *fn_80194F54(s32 arg0);


void fn_80194FAC(void *arg0);


void fn_801950CC(void *arg0);


void fn_801950FC(void *arg0);
#pragma scheduling off
void fn_8019514C(void *dst, void *src);
#pragma scheduling reset
void fn_80195170(void *arg0, s8 arg1);
#pragma opt_common_subs off
void fn_80195178(void *arg0);
#pragma optimization_level reset
void fn_80195880(void *arg0);


void fn_8019588C(void *arg0, s32 arg1);
#pragma dont_inline on
void fn_801958C8(void *arg0, s32 arg1, void *arg2);
#pragma scheduling off
#pragma scheduling reset
#pragma use_lmw_stmw on
void fn_801959FC(u8 *self);

void fn_80196018(void *arg0);
#pragma global_optimizer off
void fn_80196078(void);
#pragma global_optimizer on
/* Advance UI unit's active weapon rank, then open weapon-kind help under parent. */
s32 fn_80196194(s32 parent);


s32 fn_80196268(void *arg0);


s32 fn_80196388(s32 arg0);


s32 fn_80196420(s32 arg0, void *arg1);
#pragma global_optimizer off
s32 fn_801964C8(s32 arg0);
#pragma global_optimizer on
#pragma push
#pragma optimization_level 1
#pragma opt_lifetimes on
s32 fn_80196558(void *arg0, void *arg1);
#pragma pop
s32 fn_80196704(s32 arg0);


void fn_80196794(s32);


void fn_801967B4(void *arg0);


void fn_80196818(void *arg0);


void fn_80196840(void);


void fn_80196844(void);


extern u16 lbl_8028E090[];
void *fn_80196848(void *arg0, s16 arg1);


void fn_801968CC(void *arg0, s32 arg1);


/* Apply a scroll delta to a UI meter, or refresh its string list when delta is 0. */
void fn_801968FC(void *meter, s32 delta, u8 useAltTiming, void *stringList);


void fn_80196A58(void *arg0, s32 arg1, s32 arg2);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_80196AD0(void *arg0, s32 arg1);


void fn_80196F10(void *self, s32 arg);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
#pragma use_lmw_stmw on
void fn_801976A4(void *self, s32 arg);
#pragma pop
#pragma cplusplus on
extern "C" void fn_80197A78(void *arg0, s32 arg1);
#pragma global_optimizer reset
extern "C" void fn_80197F5C(void *arg0);

extern "C" void *fn_80198288(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset

#pragma cplusplus off

void fn_801985C4(void *arg0);


void fn_801985F0(void *arg0, s32 arg1);


void fn_801985F8(void *arg0, s32 arg1);


s32 fn_80198640(void *arg0);


void fn_801986E0(u8 *p);


s32 fn_8019906C(void *arg0);


s32 fn_801990A4(void *arg0);


s32 fn_801990DC(void *arg0);


s32 fn_80199114(void *arg0);


void fn_8019914C(void *arg0, void *arg1, void *arg2, void *arg3);
#pragma global_optimizer off
void fn_80199240(void *arg0);
#pragma global_optimizer reset
s32 fn_801992F0(void *arg0);


s32 fn_801992F8(void *arg0);


s32 fn_80199310(void *arg0);


void fn_80199318(s32 arg0, s32 arg1);


void fn_8019933C(f32 *arg0, void *arg1);


extern s32 fn_8005F7B0(u32, u8);                         /* extern */
extern void fn_8006CAD4(u32);                            /* extern */
extern u8 fn_800E49D0(void *);                           /* extern */
extern void fn_800E5A4C(void);                           /* extern */
void fn_801993E0(void *arg0);


void fn_80199484(void *arg0);


void fn_801994B8(void *arg0, s32 arg1);


extern u16 lbl_80296840[];
void* fn_80199508(void* arg0, s16 arg1);
#pragma use_lmw_stmw off
#pragma global_optimizer off
/* Construct a weapon-attach node from XML path attributes (kind, ids, effect names). */
void *fn_80199590(void *arg0, void *arg1, void *arg2);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
void fn_80199818(u8 *arg0);


void fn_801998B0(void *arg0);


void fn_80199A60(void *arg0, s32 arg1);


void fn_80199B88(void *arg0, s32 arg1);


void fn_80199C2C(void);


void fn_80199CC0(s32 arg0);


void fn_80199CEC(void *arg0);
#pragma fp_contract off
void fn_80199D18(void *arg0);
#pragma fp_contract reset
void fn_80199DE8(void *arg0);


void fn_8019A01C(void *arg0);


void fn_8019A088(void *arg0);


void fn_8019A0C8(void *arg0);


void fn_8019A1E0(u8 *self);
#pragma use_lmw_stmw on
s32 fn_8019A364(void *arg0);
#pragma peephole off
#pragma peephole on

extern s32 lbl_8036AEF8;
s32 fn_8019A7A8(void *arg0);


void fn_8019A7E8(s32 arg0);
#pragma use_lmw_stmw on
/* Start an event item command (opcodes 0x50-0x52): play SE and set up give/take/trade. */
void fn_8019A820(void *cmd);
#pragma use_lmw_stmw reset

void fn_8019AB90(void *arg0);


void fn_8019ABBC(void *arg0);


void fn_8019ABF0(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
s32 fn_8019ADD8(void *arg0);
#pragma pop
s32 fn_8019B25C(void *arg0);


void fn_8019B29C(void *arg0);


void fn_8019B2FC(void *arg0);


void fn_8019B388(void *arg0);
#pragma optimization_level 4
#pragma inline auto
extern u16 lbl_80330EAC[0x834];
#pragma optimization_level 4
#pragma inline auto
void fn_8019B51C(void *self);

void fn_8019B6B4(s32 arg0, s32 arg1);
#pragma global_optimizer off
void fn_8019B704(s32 arg0, s32 arg1);
#pragma global_optimizer reset
void fn_8019B79C(s32 arg0, s32 arg1);


void fn_8019B83C(s32 arg0, s32 arg1);


void fn_8019B8A0(s32 arg0, s32 arg1);


void fn_8019B904(void *cmd);


typedef struct { s32 x, y, z; } Word3B9;
/* Map unit-select process update: init cam zoom, handle A confirm / B cancel. */
s32 fn_8019B9F0(void *proc);


void fn_8019BC50(s32 arg0, s32 arg1, s32 arg2);


void fn_8019BCC0(s32 arg0, s32 arg1, s32 arg2);


void fn_8019BD30(u8 *arg0);


void fn_8019BD8C(s32 arg0, s32 arg1);


void fn_8019BDD4(void *arg0);


void fn_8019BE54(void *arg0, void *arg1);
#pragma global_optimizer off
void fn_8019BEA4(void *arg0);
#pragma global_optimizer on
s32 fn_8019BF5C(void *arg0);


void fn_8019C00C(s32 arg0, s32 arg1);


void fn_8019C070(s32 arg0, s32 arg1);


void fn_8019C0C0(void *arg0, void *arg1);


void fn_8019C110(void *arg0, void *arg1);


extern s32* lbl_80367240;
extern s32* lbl_8036ACC0;
extern void* fn_8005306C(void*);
extern void* fn_80053658(void*, s32, void*);
extern void* fn_800536CC(s32);
extern void* fn_800536D8(void*, s32);
extern void* fn_80053C30(s32, void*);
s32 fn_8019CC04(void *arg0);
void fn_8019C160(void *arg0, void *arg1);


void fn_8019C1B0(void *arg0);


void fn_8019C1F8(void *arg0);


void fn_8019C244(void *arg0);


extern u16 gUnkGlobalVar_80296B20[];
void fn_8019C394(s32 arg0, s32 arg1);


void fn_8019C3DC(s32 arg0, s32 arg1);


void fn_8019C424(s32 arg0, s32 arg1);


void fn_8019C46C(s32 arg0, s32 arg1);


void fn_8019C4B4(s32 arg0, s32 arg1);


void fn_8019C4FC(s32 arg0, s32 arg1);


void fn_8019C544(void *arg0);


void fn_8019C5EC(s32 arg0, s32 arg1);


void fn_8019C634(s32 arg0, s32 arg1);


void fn_8019C67C(s32 arg0, s32 arg1);


void fn_8019C6C4(s32 arg0, s32 arg1);


void fn_8019C70C(void *arg0);


void fn_8019C7B4(void *arg0);


void fn_8019C85C(s32 arg0, s32 arg1);


void fn_8019C8A4(s32 arg0, s32 arg1);


void fn_8019C8EC(void *arg0);


void fn_8019C994(s32 arg0, s32 arg1);


void fn_8019C9DC(s32 arg0, s32 arg1);


void fn_8019CA24(s32 arg0, s32 arg1);


void fn_8019CA6C(s32 arg0, s32 arg1);


void fn_8019CAB4(void *arg0);


void fn_8019CB5C(void *arg0);


s32 fn_8019CC04(void *arg0);


s32 fn_8019CC80(void *arg0);


s32 fn_8019CD40(void *proc);


/* Map-select process tick: init zoom, confirm selection on A, cancel on B. */
s32 fn_8019CED0(void *proc);


void fn_8019D038(void *arg0);


void fn_8019D068(s32 arg0);


void fn_8019D0F4(void *arg0);


void fn_8019D150(void *arg0);


void fn_8019D1DC(void *arg0);


s32 fn_8019D268(void);


u8 fn_8019D2C0(void);


void fn_8019D2FC(void *arg0);


void fn_8019D360(void *arg0);


/* Wait for the unit's map anim to finish; pad buttons can skip or cancel. */
void fn_8019D388(void *proc);


void fn_8019D458(void *arg0);


void fn_8019D4B4(void *arg0);


void fn_8019D4F4(void *arg0);


void fn_8019D51C(void *arg0, s32 arg1, char *arg2);


/* Register event-arrow script command handlers. */
void fn_8019D6C8(void);


s32 fn_8019D7A8(void);


void fn_8019D800(s32 arg0);


s32 fn_8019D850(s32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);


extern void *fn_80194F54(s32);
extern void fn_80195170(void *arg0, s8 arg1);
s32 fn_8019D8CC(s32 arg0, s32 arg1);


s32 fn_8019D90C(void);


s32 fn_8019D930(s32);


s32 fn_8019D958(s32 arg0, s32 arg1);


s32 fn_8019D9BC(s32 arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4);


void fn_8019DB28(void);


void fn_8019DB68(void);


s32 fn_8019E4EC(void);


s32 fn_8019E528(void);


s32 fn_8019E564(s32 arg0);


void fn_8019E5B0(void);


s32 fn_8019E5D4(u8 arg0, s32 arg1);


s32 fn_8019E640(s32 arg0);


s32 fn_8019E668(s32 arg0);


s32 fn_8019E690(s32 arg0);


s32 fn_8019E6B4(void);


s32 fn_8019E6D8(s32 arg0, s32 arg1, s32 arg2);


s32 fn_8019E764(void);


void fn_8019E7C0(void *arg0);


s32 fn_8019E818(s32 arg0, s32 arg1, s32 arg2);
#pragma push
#pragma optimization_level 4
void fn_8019E8B0(void *self);
#pragma pop
s32 fn_8019EA48(void);


s32 fn_8019EA74(s32 arg0, s32 arg1);


void fn_8019EAC8(void *arg0);


s32 fn_8019EAF4(s32 x, s32 y);


s32 fn_8019EC0C(s32 arg0, s32 arg1, u8 arg2);


s32 fn_8019ECB4(s32 unused, s32 x, s32 y);


s32 fn_8019ED74(void);


/* Script command: select the map object at (x,y), or refresh links when free-input is on. */
s32 fn_8019ED7C(s32 x, s32 y);


s32 fn_8019EEE0(s32 x, s32 y);


s32 fn_8019F04C(s32 x, s32 y);


/* Script command: hide the map object at (x,y) and its linked group; queue event 0x22. */
s32 fn_8019F13C(s32 x, s32 y);


s32 fn_8019F230(s32 arg0, s32 arg1);


s32 fn_8019F2D0(s32 x, long long y);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
s32 fn_8019F4A8(s32 x, s32 y);
#pragma pop
/* Show the 0x1000 map object at (x,y), clear its event, and show linked 0x800 objects. */
s32 fn_8019F688(s32 x, s32 y);
#pragma use_lmw_stmw on
/* Hide the 0x1000 map object at (x,y), queue its event, and hide linked 0x800 objects. */
s32 fn_8019F7CC(s32 x, s32 y);

s32 fn_8019F914(s32 arg0, s32 arg1);


s32 fn_8019F9B4(s32 arg0, s32 arg1);


s32 fn_8019FA50(s32 x,s32 y,s32 mode);


s32 fn_8019FC08(void);


void fn_8019FC4C(s32 arg0);


s32 fn_8019FC88(void);


s32 fn_8019FCAC(s32);


s32 fn_8019FCD0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_8019FD40(s32 id, s32 x, s32 y, s32 z);


s32 fn_8019FE2C(void);


s32 fn_8019FE54(void);


s32 fn_8019FEB8(void);


s32 fn_8019FF68(void);
#pragma optimization_level 3
s32 fn_8019FFBC(s32 arg0, s32 arg1, s32 arg2);
#pragma optimization_level reset
s32 fn_801A0060(s32 arg0, s32 arg1, s32 arg2);


int fn_801A0100(u8 arg0, u8 arg1, u8 arg2);


int fn_801A016C(u8 arg0, u8 arg1, u8 arg2);


s32 fn_801A01D8(s8 arg0);


s32 fn_801A0208(s32 arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5);


s32 fn_801A0258(void);


/* Ensure E_EventState exists; enable or disable map tile-flag overlay. */
s32 fn_801A0298(s32 enable);


s32 fn_801A0374(void);


extern u16 lbl_80330708[];
s32 fn_801A0400(s32 arg0);


s32 fn_801A0434(u8 arg0,u8 arg1);


s32 fn_801A05F4(u8 unitId, u8 wantTransformed);


void fn_801A06CC(void *);
#pragma optimization_level 3
s32 fn_801A06EC(u8 arg0, u8 arg1, s32 arg2);
#pragma optimization_level reset
/* Start MU event kind 4 for the unit at the given deployment index. */
s32 fn_801A087C(u8 unitId);


s32 fn_801A094C(u8 unitId);


s32 fn_801A0A10(u8 arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
s32 fn_801A0B20(u8 unitId, s32 arg1, s32 arg2);
#pragma pop
void fn_801A0C3C(void *arg0, u32 arg1);


void fn_801A0C68(void *arg0);


void fn_801A0CA8(void *arg0);


void fn_801A0D20(void *arg0);


s32 fn_801A0D64(u8 arg0, s32 arg1, s32 arg2);


/* Script command: warp unit unitId to (x, y) instantly and ensure MuEventInst is running. */
s32 fn_801A0E84(u8 unitId, u8 x, u8 y);
#pragma push
#pragma opt_lifetimes off
s32 fn_801A0F68(u8 arg0, u8 arg1, u8 arg2);
#pragma pop
s32 fn_801A1198(s32 arg0, s8 *arg1);


s32 fn_801A147C(void *arg0, s32 *arg1, s32 *arg2);


s32 fn_801A14D8(s32 arg0);


s32 fn_801A1604(s32 arg0);


s32 fn_801A16BC(void *arg0);


s32 fn_801A16E8(s32 arg0);


s32 fn_801A17A0(void *arg0);


s32 fn_801A17CC(s32 arg0);


s32 fn_801A1884(char *arg0);


s32 fn_801A1934(void *arg0);


s32 fn_801A1960(s32 arg0);


s32 fn_801A19D8(s32 arg0);


extern s32 lbl_801B1C80;
extern s32 lbl_801B1C84;
extern s32 lbl_801B1C88;
extern s32 lbl_801B1C8C;
/* Ensure E_EventState exists; enable or disable the E_Sepia overlay process. */
s32 fn_801A1A90(s32 enable);


s32 fn_801A1B58(s32 arg0);


s32 fn_801A1BF4(s32 value);


u16 fn_801A1CC8(void);


s32 fn_801A1D04(s32 arg0);


s32 fn_801A1DB8(s32 arg0);


s32 fn_801A1E6C(s8 x, s8 y);


/* Sample battle-map height at tile (x, y), scaled by E_EventState's scale (or 1). */
s32 fn_801A1F38(s8 x, s8 y);


s32 fn_801A2004(s32 arg0);


s32 fn_801A2098(void);


s32 fn_801A212C(void);


s32 fn_801A21C0(void);


s32 fn_801A2254(s32 arg0);


u8 fn_801A2300(void);


s32 fn_801A233C(void);


s32 fn_801A23D0(void);


s32 fn_801A2464(void);


void fn_801A24C4(void *arg0);
#pragma optimization_level 1
void fn_801A251C(void);
#pragma optimization_level reset
#pragma global_optimizer off
void fn_801A2570(void *arg0);
#pragma global_optimizer reset

void fn_801A25C4(void *);


s32 fn_801A25FC(s8 arg0);


u8 fn_801A2690(void);


void fn_801A26CC(void *arg0);


void fn_801A2730(void *arg0);


void fn_801A2764(void *arg0);


void fn_801A27A0(void *arg0);


void fn_801A27F8(void *arg0);
#include "common.h"

extern s32 lbl_8036AF6C;
extern u8 lbl_80367298;
#include "common.h"
extern u16 lbl_80291AC8[];
#include "global.h"

extern u32 lbl_80295A00[];
extern u32 lbl_80295A20[];
extern f32 lbl_8036ACE0;
extern f32 lbl_8036AD04;
extern f32 lbl_8036ACF0;

void *fn_8000A388(u32*, u32*, void*);
void *fn_8000CA64(u32*, s32);
u8 fn_8004C0F0(s32);
void *fn_8004FE90(s32, u8);
void *fn_8004FE98(s32, s32);
void *fn_800506E0(s32, s32, void*);
void *fn_800508C4(s32);
f32 fn_80059F64(f32, f32, f32, f32);
void *fn_8005FC74(void*, void*, s32);
void *fn_8005FEE8(void*, f32);
s32 fn_80060440(s32);
void *fn_800639B4(void *);
extern u16 lbl_803120A0[];
extern s32 lbl_803674F8;
extern u16 lbl_802968E8;
extern u16 lbl_802797C0[6];
extern u16 lbl_8036AE4C;
extern f32 lbl_8036AE50;
#include "common.h"

extern u16 lbl_80296FA8;
#include "global.h"
#include "unit.h"
extern u16 lbl_80295D1C[];
#include "common.h"
#include "m2c.h"

extern u16 lbl_802923E0[];
extern u16 lbl_80296018[];
extern u16 lbl_80330708[0x2B4];
#include "common.h"
#include "structs.h"
#include "ef.h"

struct UnkStruct_802EF4C8 {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    s8 unkA;
    u8 pad[0x18 - 0xB];
};

extern struct UnkStruct_802EF4C8 lbl_802EF4C8;
extern u16 lbl_80330EAC[];
extern u16 lbl_80367110;
extern u16 lbl_80330E90[4];
extern u16 lbl_80296F90[];
#include "global.h"
#include "structs.h"

extern u16 __files[160]; // 320 bytes, 160 elements
extern u8 lbl_80279DF0[29]; // 29 bytes

void *fn_800C42D8(s32);
void fn_80232058(void*, void*, void*);
void fn_8022CF78(void);
void fn_8001C690(void*, s32);

typedef struct {
    void *unk0;
    void *unk4;
} unk_struct_80193CFC;
extern u8 lbl_80295AE8[0x80];
#include "global.h"
extern u16 lbl_80295A78[36];
extern f32 lbl_8036ACE0;
extern f32 lbl_8036ACD8;
extern f32 lbl_8036ACE8;
#include "common.h"
#include "global.h"
#pragma optimization_level 4
#pragma inline auto

extern u16 lbl_802EF4E0;
extern f32 lbl_8036AF00;
extern f32 lbl_8036AF20;
#include "common.h"
#include "global.h"
extern u32 lbl_8028FDB0;
extern u32 lbl_80292208;
extern u32 lbl_80292230;
extern u32 lbl_80293B74;
extern u32 lbl_80293BB8;
extern f32 lbl_8036AE20;
#include "global.h"
#include "common.h"

extern u32* D_801B5548;
extern s32* D_801B5580;
extern s32 D_801B56A4;
extern void* D_801B574C;
extern void* D_801B5750;
extern void* D_801B5754;
extern void* D_801B5758;
extern s32 D_801BF920;
extern s32* D_800D8C74;

/* This is a stub for the function, but let's see what we can extract.*/
extern s32 D_801B56AC;
void fn_80198910(void *self, f32 *pos, s32 mode);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Sync BW00N weapon-bone matrices from the source unit actor onto this unit and its weapon actor. */
void fn_80198CA4(void *self);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_80198F8C(s32 arg0, s32 arg1);


void fn_80198FB0(void *arg0);


s32 fn_80199028(void *arg0);
#include "common.h"
#include "global.h"

extern f32 lbl_8036ADF0;
extern f32 lbl_8036ADF4;
extern u8 lbl_80279C40[];