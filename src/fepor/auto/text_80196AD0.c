// Cut from fepor-decomp unit auto__text_801833E8.c (tools/cut_fepor.py).
/* Functions from 0x801833E8 to 0x801A2AB4, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void * fn_800E2CF4__pt(void *, void *, void *) __asm__(FE9_SYM_PFX "fn_800E2CF4");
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
void fn_80188B4C(void *anim);
#pragma pop
void fn_80188DBC(void *arg0);


void fn_80188EF4(void *arg0);
#pragma push
#pragma optimization_level 3
void fn_80188FAC(void *p);
#pragma pop
void fn_801890B4(void *anim);
#pragma global_optimizer off
/* Advance a unit move animation: lerp xyz, optional fast-forward, update camera. */
void fn_8018931C(void *anim, f32 scaleArg);
#pragma dont_inline on
#pragma global_optimizer off
void fn_80189698(void *self);
#pragma global_optimizer reset
#pragma dont_inline reset
void fn_8018A0A8(void *arg0);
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
        fn_80009D74((0.0f), (0.0f), depth, (1.0f));
        if (p[1]) fn_80009EB0(*(s32 *)(self + 0x34), index, 0, 0x11);
        else fn_80009F90(*(s32 *)(self + 0x34), index, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007870((0.0f));
        fn_80007838(x, y, (0.0f), (0.0f));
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
void fn_80196AD0(void *arg0, s32 arg1) {
    void fn_800076AC(u8, u8, u8, u8);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, u32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800E2E50(void *);
    s32 fn_800E2E58(void *);
    s32 fn_800E2E60(void *);
    s32 fn_800E2E68(void *);
    void fn_800E35F4(void *, s32, s32 *, s32 *, s32, s32, s32, s32, s32, s32);
    extern f64 lbl_8036AE90;
    extern f64 lbl_8036AE98;

    s32 uv[4];
    s32 rect[4];
    s32 copy[4];
    s32 copyb[4];
    s32 w;
    s32 h;
    s32 a;
    s32 sum;
    s32 pad;
    s32 half;
    s32 diff;
    s32 x0;
    s32 ySave;
    s32 dh;
    s32 alpha;
    s32 sp8;
    s32 spC;
    void *obj38;
    u8 r;
    u8 g;
    u8 bl;
    void *self;
    s32 layer;

    self = arg0;
    layer = arg1;

    uv[3] = 0; uv[2] = 0; uv[1] = 0; uv[0] = 0;
    rect[3] = 0; rect[2] = 0; rect[1] = 0; rect[0] = 0;

    w = fn_800E2E68(*(void **)((u8 *)self + 0x60));
    h = fn_800E2E60(*(void **)((u8 *)self + 0x60));
    a = fn_800E2E58(*(void **)((u8 *)self + 0x60));
    sum = h + fn_800E2E50(*(void **)((u8 *)self + 0x60));

    diff = *(s32 *)((u8 *)self + 0x78) - 0x28;
    if (diff >= 0) {
        pad = diff * 5 + 1;
        half = h / 2;
        uv[1] = sum;
        uv[2] = a;
        uv[0] = pad + a;
        uv[3] = half + sum;
        sp8 = 0xFF;
        spC = 0;
        obj38 = *(void **)((u8 *)self + 0x38);
        x0 = w - pad;
        x0 = *(s32 *)((u8 *)obj38 + 0x60) + x0;
        x0 = *(s32 *)((u8 *)self + 0x48) + x0;
        rect[0] = x0;
        ySave = half + *(s32 *)((u8 *)obj38 + 0x64);
        ySave = *(s32 *)((u8 *)self + 0x4C) + ySave;
        rect[2] = x0 + pad;
        rect[1] = ySave;
        rect[3] = ySave + half;
        fn_800E35F4(*(void **)((u8 *)self + 0x60), layer, uv, rect,
                               *(s32 *)((u8 *)self + 0x44), 0xFF, 0xFF, 0xFF, sp8, spC);
        copy[0] = rect[0];
        bl = *(u8 *)((u8 *)self + 0x52);
        ySave = rect[1];
        dh = rect[3] - ySave;
        copy[2] = rect[2];
        g = *(u8 *)((u8 *)self + 0x51);
        r = *(u8 *)((u8 *)self + 0x50);
        copy[3] = rect[3];
        copy[1] = ySave;
        obj38 = *(void **)((u8 *)self + 0x38);
        alpha = (s32)(*(f32 *)((u8 *)obj38 + 0x6C) * (f32)*(u8 *)((u8 *)self + 0x53));
        fn_8000A258();
        {
            s32 t = *(s32 *)((u8 *)self + 0x44) - 1;
            fn_80009D74((0.0f), (0.0f), (f32)t, (1.0f));
        }
        fn_8000A174(0, 0x20);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)copy[0], (f32)ySave, (f32)(copy[2] - copy[0]), (f32)dh);
        fn_800076AC(r, g, bl, (u8)alpha);
        fn_80007884();
    }

    /* the first part of the bar (up to 0x28) is always drawn */
    {
        diff = *(s32 *)((u8 *)self + 0x78);
        if (diff > 0x28) {
            diff = 0x28;
        }
        pad = diff * 5 + 1;
        half = h / 2;
        uv[1] = sum;
        uv[2] = a;
        uv[0] = pad + a;
        uv[3] = half + sum;
        sp8 = 0xFF;
        spC = 0;
        obj38 = *(void **)((u8 *)self + 0x38);
        x0 = w - pad;
        x0 = *(s32 *)((u8 *)obj38 + 0x60) + x0;
        x0 = *(s32 *)((u8 *)self + 0x48) + x0;
        rect[0] = x0;
        ySave = *(s32 *)((u8 *)self + 0x4C) + *(s32 *)((u8 *)obj38 + 0x64);
        rect[2] = x0 + pad;
        rect[1] = ySave;
        rect[3] = ySave + half;
        fn_800E35F4(*(void **)((u8 *)self + 0x60), layer, uv, rect,
                               *(s32 *)((u8 *)self + 0x44), 0xFF, 0xFF, 0xFF, sp8, spC);
        copyb[0] = rect[0];
        bl = *(u8 *)((u8 *)self + 0x52);
        ySave = rect[1];
        dh = rect[3] - ySave;
        copyb[2] = rect[2];
        g = *(u8 *)((u8 *)self + 0x51);
        r = *(u8 *)((u8 *)self + 0x50);
        copyb[3] = rect[3];
        copyb[1] = ySave;
        alpha = (s32)(*(f32 *)((u8 *)(*(void **)((u8 *)self + 0x38)) + 0x6C) * (f32)*(u8 *)((u8 *)self + 0x53));
        fn_8000A258();
        {
            s32 t = *(s32 *)((u8 *)self + 0x44) - 1;
            fn_80009D74((0.0f), (0.0f), (f32)t, (1.0f));
        }
        fn_8000A174(0, 0x20);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)copyb[0], (f32)ySave, (f32)(copyb[2] - copyb[0]), (f32)dh);
        fn_800076AC(r, g, bl, (u8)alpha);
        fn_80007884();
    }
}

void fn_80196F10(void *self, s32 arg) {
    extern void fn_800E35F4(void *, s32, s32 *, s32 *, s32, s32, s32, s32, s32, s32);
    extern void fn_8000A258(void);
    extern void fn_80009D74(f32, f32, f32, f32);
    extern void fn_8000A174(s32, s32);
    extern void fn_8000A248(void);
    extern void fn_80007898(s32);
    extern void fn_800077D8(f32, f32, f32, f32);
    extern void fn_800076AC(u8, u8, u8, u8);
    extern void fn_80007884(void);
    extern s32 fn_800E2E50(void *);
    extern s32 fn_800E2E58(void *);
    extern s32 fn_800E2E60(void *);
    extern s32 fn_800E2E68(void *);
    s32 copy2b[4];
    s32 copy2a[4];
    s32 copy4[4];
    s32 rect2a[4];
    s32 rect1a[4];
    s32 rect2c[4];
    s32 rect1c[4];
    s32 rect2b[4];
    s32 rect1b[4];
    s32 rect2d[4];
    s32 rect1d[4];
        s32 ySave, d;
    void *obj38;
    s32 a, padbase, h;
    u8 bl, g, r;
    s32 alpha, b, c, pad, x0, y0, yp, db;

    padbase = *(s32 *)((u8 *)self + 0x70) - 0x28;
    copy2b[3] = 0; copy2b[2] = 0; copy2b[1] = 0; copy2b[0] = 0;
    rect1a[3] = 0; rect1a[2] = 0; rect1a[1] = 0; rect1a[0] = 0;
    rect2a[3] = 0; rect2a[2] = 0; rect2a[1] = 0; rect2a[0] = 0;
    fn_800E2E68(*(void **)((u8 *)self + 0x60));
    d = fn_800E2E60(*(void **)((u8 *)self + 0x60));
    a = fn_800E2E58(*(void **)((u8 *)self + 0x60));
    b = fn_800E2E50(*(void **)((u8 *)self + 0x60));
    pad = padbase * 5 + 1;
    db = d + b;
    rect1a[0] = a;
    rect1a[1] = db;
    rect1a[2] = pad + a;
    rect1a[3] = d + db;
    obj38 = *(void **)((u8 *)self + 0x38);
    x0 = (s32)(*(f32 *)((u8 *)obj38 + 0x68) + (f32)(*(s32 *)((u8 *)self + 0x48) + *(s32 *)((u8 *)obj38 + 0x60)));
    rect2a[0] = x0;
    y0 = *(s32 *)((u8 *)self + 0x4C) + *(s32 *)((u8 *)obj38 + 0x64);
    yp = y0 + 4;
    rect2a[1] = y0;
    rect2a[3] = yp + d;
    rect2a[1] = yp;
    rect2a[2] = x0 + pad;
    fn_800E35F4(*(void **)((u8 *)self + 0x60), arg, rect1a, rect2a,
                *(s32 *)((u8 *)self + 0x44), 0x5A, 0x5A, 0x5A,
                (s32)((255.0f) * *(f32 *)((u8 *)obj38 + 0x6C)), 0);
    *(s32 *)((u8 *)self + 0x44) = *(s32 *)((u8 *)self + 0x44) - 1;

    padbase = *(s32 *)((u8 *)self + 0x78) - 0x28;
    if (padbase >= 0) {
        rect1b[3] = 0; rect1b[2] = 0; rect1b[1] = 0; rect1b[0] = 0;
        rect2b[3] = 0; rect2b[2] = 0; rect2b[1] = 0; rect2b[0] = 0;
        fn_800E2E68(*(void **)((u8 *)self + 0x60));
        d = fn_800E2E60(*(void **)((u8 *)self + 0x60));
        a = fn_800E2E58(*(void **)((u8 *)self + 0x60));
        b = fn_800E2E50(*(void **)((u8 *)self + 0x60));
        pad = padbase * 5 + 1;
        db = d + b;
        rect1b[0] = a;
        rect1b[1] = db;
        rect1b[2] = pad + a;
        rect1b[3] = d + db;
        obj38 = *(void **)((u8 *)self + 0x38);
        x0 = (s32)(*(f32 *)((u8 *)obj38 + 0x68) + (f32)(*(s32 *)((u8 *)self + 0x48) + *(s32 *)((u8 *)obj38 + 0x60)));
        rect2b[0] = x0;
        y0 = *(s32 *)((u8 *)self + 0x4C) + *(s32 *)((u8 *)obj38 + 0x64);
        yp = y0 + 4;
        rect2b[1] = y0;
        rect2b[3] = yp + d;
        rect2b[1] = yp;
        rect2b[2] = x0 + pad;
        fn_800E35F4(*(void **)((u8 *)self + 0x60), arg, rect1b, rect2b,
                    *(s32 *)((u8 *)self + 0x44), 0xFF, 0xFF, 0xFF,
                    (s32)((255.0f) * *(f32 *)((u8 *)obj38 + 0x6C)), 0);

        obj38 = *(void **)((u8 *)self + 0x38);
        copy2b[0] = rect2b[0];
        bl = *(u8 *)((u8 *)self + 0x52);
        copy2b[1] = rect2b[1];
        copy2b[2] = rect2b[2];
        g = *(u8 *)((u8 *)self + 0x51);
        r = *(u8 *)((u8 *)self + 0x50);
        copy2b[3] = rect2b[3];
        ySave = rect2b[1];
    h = rect2b[3] - ySave;
        copy2a[0] = rect2b[0];
        copy2a[1] = rect2b[1];
        copy2a[2] = rect2b[2];
        copy2a[3] = rect2b[3];
        alpha = (s32)(*(f32 *)((u8 *)obj38 + 0x6C) * (f32)*(u8 *)((u8 *)self + 0x53));
        fn_8000A258();
        {
            s32 t = *(s32 *)((u8 *)self + 0x44) - 1;
            fn_80009D74((0.0f), (0.0f), (f32)t, (1.0f));
        }
        fn_8000A174(0, 0x20);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)copy2a[0], (f32)ySave, (f32)(copy2a[2] - copy2a[0]), (f32)h);
        fn_800076AC(r, g, bl, (u8)alpha);
        fn_80007884();
        *(s32 *)((u8 *)self + 0x44) = *(s32 *)((u8 *)self + 0x44) + 1;
    }

    h = *(s32 *)((u8 *)self + 0x78);
    if (h > 0x28) {
        h = 0x28;
    }
    rect1c[3] = 0; rect1c[2] = 0; rect1c[1] = 0; rect1c[0] = 0;
    rect2c[3] = 0; rect2c[2] = 0; rect2c[1] = 0; rect2c[0] = 0;
    fn_800E2E68(*(void **)((u8 *)self + 0x60));
    d = fn_800E2E60(*(void **)((u8 *)self + 0x60));
    a = fn_800E2E58(*(void **)((u8 *)self + 0x60));
    b = fn_800E2E50(*(void **)((u8 *)self + 0x60));
    db = d + b;
    rect1c[0] = a;
    rect1c[1] = db;
    rect1c[2] = a + 0xC9;
    rect1c[3] = d + db;
    obj38 = *(void **)((u8 *)self + 0x38);
    x0 = (s32)(*(f32 *)((u8 *)obj38 + 0x68) + (f32)(*(s32 *)((u8 *)self + 0x48) + *(s32 *)((u8 *)obj38 + 0x60)));
    rect2c[0] = x0;
    y0 = *(s32 *)((u8 *)self + 0x4C) + *(s32 *)((u8 *)obj38 + 0x64);
    yp = y0 - 8;
    rect2c[1] = y0;
    rect2c[3] = yp + d;
    rect2c[1] = yp;
    rect2c[2] = x0 + 0xC9;
    fn_800E35F4(*(void **)((u8 *)self + 0x60), arg, rect1c, rect2c,
                *(s32 *)((u8 *)self + 0x44), 0x5A, 0x5A, 0x5A,
                (s32)((255.0f) * *(f32 *)((u8 *)obj38 + 0x6C)), 0);
    *(s32 *)((u8 *)self + 0x44) = *(s32 *)((u8 *)self + 0x44) - 1;

    rect1d[3] = 0; rect1d[2] = 0; rect1d[1] = 0; rect1d[0] = 0;
    rect2d[3] = 0; rect2d[2] = 0; rect2d[1] = 0; rect2d[0] = 0;
    fn_800E2E68(*(void **)((u8 *)self + 0x60));
    d = fn_800E2E60(*(void **)((u8 *)self + 0x60));
    a = fn_800E2E58(*(void **)((u8 *)self + 0x60));
    b = fn_800E2E50(*(void **)((u8 *)self + 0x60));
    pad = h * 5 + 1;
    db = d + b;
    rect1d[0] = a;
    rect1d[1] = db;
    rect1d[2] = pad + a;
    rect1d[3] = d + db;
    obj38 = *(void **)((u8 *)self + 0x38);
    x0 = (s32)(*(f32 *)((u8 *)obj38 + 0x68) + (f32)(*(s32 *)((u8 *)self + 0x48) + *(s32 *)((u8 *)obj38 + 0x60)));
    rect2d[0] = x0;
    y0 = *(s32 *)((u8 *)self + 0x4C) + *(s32 *)((u8 *)obj38 + 0x64);
    yp = y0 - 8;
    rect2d[1] = y0;
    rect2d[3] = yp + d;
    rect2d[1] = yp;
    rect2d[2] = x0 + pad;
    fn_800E35F4(*(void **)((u8 *)self + 0x60), arg, rect1d, rect2d,
                *(s32 *)((u8 *)self + 0x44), 0xFF, 0xFF, 0xFF,
                (s32)((255.0f) * *(f32 *)((u8 *)obj38 + 0x6C)), 0);

    obj38 = *(void **)((u8 *)self + 0x38);
    copy2b[0] = rect2d[0];
    bl = *(u8 *)((u8 *)self + 0x52);
    copy2b[1] = rect2d[1];
    copy2b[2] = rect2d[2];
    g = *(u8 *)((u8 *)self + 0x51);
    r = *(u8 *)((u8 *)self + 0x50);
    copy2b[3] = rect2d[3];
    ySave = rect2d[1];
    h = rect2d[3] - ySave;
    copy4[0] = rect2d[0];
    copy4[1] = rect2d[1];
    copy4[2] = rect2d[2];
    copy4[3] = rect2d[3];
    alpha = (s32)(*(f32 *)((u8 *)obj38 + 0x6C) * (f32)*(u8 *)((u8 *)self + 0x53));
    fn_8000A258();
    {
        s32 t = *(s32 *)((u8 *)self + 0x44) - 1;
        fn_80009D74((0.0f), (0.0f), (f32)t, (1.0f));
    }
    fn_8000A174(0, 0x20);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)copy4[0], (f32)ySave, (f32)(copy4[2] - copy4[0]), (f32)h);
    fn_800076AC(r, g, bl, (u8)alpha);
    fn_80007884();
}

#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
#pragma use_lmw_stmw on
void fn_801976A4(void *self, s32 arg) {
    void fn_800076AC(u8, u8, u8, u8);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800E2E50(void *);
    s32 fn_800E2E58(void *);
    s32 fn_800E2E60(void *);
    s32 fn_800E2E68(void *);
    void fn_800E35F4(void *, s32, s32 *, s32 *, s32, s32, s32, s32, s32, s32);
    extern f64 lbl_8036AE90;
    extern f64 lbl_8036AE98;

    UiDrawRect copy, copyb, rect2, rect1, rect2b, rect1b;
    s32 b;
    s32 pad;
    s32 d;
    s32 a;
    void *obj38;
    u8 r, g, bl;
    s32 sp8, spC, alpha, h;


    copy.v[3]=0;copy.v[2]=0;copy.v[1]=0;copy.v[0]=0;
    pad = *(s32 *)((u8 *)self + 0x70);
    rect1.v[3] = 0; rect1.v[2] = 0; rect1.v[1] = 0; rect1.v[0] = 0;
    rect2.v[3] = 0; rect2.v[2] = 0; rect2.v[1] = 0; rect2.v[0] = 0;
    a = fn_800E2E58(*(void **)((u8 *)self + 0x60));
    b = fn_800E2E50(*(void **)((u8 *)self + 0x60));
    fn_800E2E68(*(void **)((u8 *)self + 0x60));
    d = fn_800E2E60(*(void **)((u8 *)self + 0x60));
    pad = pad * 5 + 1;
    rect1.v[0] = a;
    rect1.v[1] = b;
    rect1.v[2] = pad + a;
    rect1.v[3] = d + b;
    obj38 = *(void **)((u8 *)self + 0x38);
    b = (s32)((f32)(*(s32 *)((u8 *)self + 0x48) + *(s32 *)((u8 *)obj38 + 0x60)) + *(f32 *)((u8 *)obj38 + 0x68));
    rect2.v[0] = b;
    b = *(s32 *)((u8 *)self + 0x4C) + *(s32 *)((u8 *)obj38 + 0x64);
    rect2.v[2] = rect2.v[0] + pad;
    rect2.v[1] = b;
    rect2.v[1] -= 1;
    rect2.v[3] = rect2.v[1] + d;
    sp8 = (s32)((255.0f) * *(f32 *)((u8 *)obj38 + 0x6C));
    spC = 0;
    fn_800E35F4(*(void **)((u8 *)self + 0x60), arg, rect1.v, rect2.v,
                *(s32 *)((u8 *)self + 0x44), 0x5A, 0x5A, 0x5A, sp8, 0);

    *(s32 *)((u8 *)self + 0x44) = *(s32 *)((u8 *)self + 0x44) - 1;

    pad = *(s32 *)((u8 *)self + 0x78);
    rect1b.v[3] = 0; rect1b.v[2] = 0; rect1b.v[1] = 0; rect1b.v[0] = 0;
    rect2b.v[3] = 0; rect2b.v[2] = 0; rect2b.v[1] = 0; rect2b.v[0] = 0;
    a = fn_800E2E58(*(void **)((u8 *)self + 0x60));
    b = fn_800E2E50(*(void **)((u8 *)self + 0x60));
    fn_800E2E68(*(void **)((u8 *)self + 0x60));
    d = fn_800E2E60(*(void **)((u8 *)self + 0x60));
    pad = pad * 5 + 1;
    rect1b.v[0] = a;
    rect1b.v[1] = b;
    rect1b.v[2] = pad + a;
    rect1b.v[3] = d + b;
    obj38 = *(void **)((u8 *)self + 0x38);
    b = (s32)((f32)(*(s32 *)((u8 *)self + 0x48) + *(s32 *)((u8 *)obj38 + 0x60)) + *(f32 *)((u8 *)obj38 + 0x68));
    rect2b.v[0] = b;
    b = *(s32 *)((u8 *)self + 0x4C) + *(s32 *)((u8 *)obj38 + 0x64);
    rect2b.v[2] = rect2b.v[0] + pad;
    rect2b.v[1] = b;
    rect2b.v[1] -= 1;
    rect2b.v[3] = rect2b.v[1] + d;
    sp8 = (s32)((255.0f) * *(f32 *)((u8 *)obj38 + 0x6C));
    spC = 0;
    fn_800E35F4(*(void **)((u8 *)self + 0x60), arg, rect1b.v, rect2b.v,
                *(s32 *)((u8 *)self + 0x44), 0xFF, 0xFF, 0xFF, sp8, 0);

    copy.v[0]=rect2b.v[0]; copy.v[1]=rect2b.v[1]; copy.v[2]=rect2b.v[2]; copy.v[3]=rect2b.v[3];
    alpha = (s32)(*(f32 *)(*(u8 **)((u8 *)self + 0x38) + 0x6C) * (f32)*(u8 *)((u8 *)self + 0x53));
    bl = *(u8 *)((u8 *)self + 0x52);
    g = *(u8 *)((u8 *)self + 0x51);
    r = *(u8 *)((u8 *)self + 0x50);
    copyb = copy;
    h = copyb.v[3] - copyb.v[1];
    fn_8000A258();
    {
        fn_80009D74((0.0f), (0.0f), (f32)(*(s32 *)((u8 *)self + 0x44) - 1), (1.0f));
    }
    fn_8000A174(0, 0x20);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)copyb.v[0], (f32)copyb.v[1], (f32)(copyb.v[2] - copyb.v[0]), (f32)h);
    fn_800076AC(r, g, bl, (u8)alpha);
    fn_80007884();
}
#pragma pop
#pragma cplusplus on
extern "C" void fn_80197A78(void *arg0, s32 arg1)
{
    extern void fn_800076AC(u8, u8, u8, u8);
    extern void fn_800077D8(f32, f32, f32, f32);
    extern void fn_80007884(void);
    extern void fn_80007898(s32);
    extern void fn_80009D74(f32, f32, f32, f32);
    extern void fn_8000A174(s32, s32);
    extern void fn_8000A248(void);
    extern void fn_8000A258(void);
    extern s32 fn_800E2E50(void *);
    extern s32 fn_800E2E58(void *);
    extern s32 fn_800E2E60(void *);
    extern s32 fn_800E2E68(void *);
    extern void fn_800E35F4(void *, s32, s32 *, s32 *, s32, s32, s32, s32, s32, s32);
    extern void fn_80196AD0(void *, s32);
    extern void fn_80196F10(void *, s32);
    extern void fn_801976A4(void *, s32);

    s32 copy[4];
    s32 rect2[4];
    s32 rect1[4];
    s32 copyb[4];
    s32 rect2b[4];
    s32 rect1b[4];
    void *self;
    s32 a, b, c, d, pad, x0, y0, h, alpha;
    void *obj38;
    u8 r, g, bl;

    self = arg0;
    switch (*(s32 *)((u8 *)self + 0x6C)) {
    case 0:
        if (*(s32 *)((u8 *)self + 0x70) <= 0x28) {
            fn_801976A4(self, arg1);
        } else {
            fn_80196F10(self, arg1);
        }
        break;
    case 1:
        if (*(s32 *)((u8 *)self + 0x70) <= 0x28) {
            rect1[3] = 0; rect1[2] = 0; rect1[1] = 0; rect1[0] = 0;
            rect2[3] = 0; rect2[2] = 0; rect2[1] = 0; rect2[0] = 0;
            a = fn_800E2E58(*(void **)((u8 *)self + 0x60));
            b = fn_800E2E50(*(void **)((u8 *)self + 0x60));
            c = fn_800E2E68(*(void **)((u8 *)self + 0x60));
            d = fn_800E2E60(*(void **)((u8 *)self + 0x60));
            pad = *(s32 *)((u8 *)self + 0x78) * 5 + 1;
            rect1[1] = b;
            rect1[2] = a;
            rect1[3] = d + b;
            rect1[0] = pad + a;
            obj38 = *(void **)((u8 *)self + 0x38);
            x0 = *(s32 *)((u8 *)self + 0x48) + (*(s32 *)((u8 *)obj38 + 0x60) + (c - pad));
            rect2[0] = x0;
            y0 = *(s32 *)((u8 *)self + 0x4C) + *(s32 *)((u8 *)obj38 + 0x64);
            rect2[2] = x0 + pad;
            rect2[1] = y0;
            rect2[3] = y0 + d;
            fn_800E35F4(*(void **)((u8 *)self + 0x60), arg1, rect1, rect2,
                        *(s32 *)((u8 *)self + 0x44), 0xFF, 0xFF, 0xFF, 0xFF, 0);
            obj38 = *(void **)((u8 *)self + 0x38);
            copy[0] = rect2[0];
            bl = *(u8 *)((u8 *)self + 0x52);
            y0 = rect2[1];
            copy[1] = y0;
            copy[2] = rect2[2];
            g = *(u8 *)((u8 *)self + 0x51);
            r = *(u8 *)((u8 *)self + 0x50);
            copy[3] = rect2[3];
            h = rect2[3] - y0;
            alpha = (s32)(*(f32 *)((u8 *)obj38 + 0x6C) * (f32)*(u8 *)((u8 *)self + 0x53));
            fn_8000A258();
            {
                s32 t = *(s32 *)((u8 *)self + 0x44) - 1;
                fn_80009D74((0.0f), (0.0f), (f32)t, (1.0f));
            }
            fn_8000A174(0, 0x20);
            fn_8000A248();
            fn_80007898(1);
            fn_800077D8((f32)copy[0], (f32)y0, (f32)(copy[2] - copy[0]), (f32)h);
            fn_800076AC(r, g, bl, (u8)alpha);
            fn_80007884();
        } else {
            fn_80196AD0(self, arg1);
        }
        break;
    case 2:
        rect1b[3] = 0; rect1b[2] = 0; rect1b[1] = 0; rect1b[0] = 0;
        rect2b[3] = 0; rect2b[2] = 0; rect2b[1] = 0; rect2b[0] = 0;
        {
            s32 rem = *(s32 *)((u8 *)self + 0x84) % 100;
            a = fn_800E2E58(*(void **)((u8 *)self + 0x60));
            b = fn_800E2E50(*(void **)((u8 *)self + 0x60));
            c = fn_800E2E68(*(void **)((u8 *)self + 0x60));
            d = fn_800E2E60(*(void **)((u8 *)self + 0x60));
            rect1b[0] = a;
            rect1b[1] = b;
            rect1b[2] = c + a;
            rect1b[3] = d + b;
            obj38 = *(void **)((u8 *)self + 0x38);
            x0 = *(s32 *)((u8 *)self + 0x48) + *(s32 *)((u8 *)obj38 + 0x60);
            rect2b[0] = x0;
            y0 = *(s32 *)((u8 *)self + 0x4C) + *(s32 *)((u8 *)obj38 + 0x64);
            rect2b[2] = x0 + (c * rem) / 100;
            rect2b[1] = y0;
            rect2b[3] = y0 + d;
            fn_800E35F4(*(void **)((u8 *)self + 0x60), arg1, rect1b, rect2b,
                        *(s32 *)((u8 *)self + 0x44), 0xFF, 0xFF, 0xFF, 0xFF, 0);
            obj38 = *(void **)((u8 *)self + 0x38);
            copyb[0] = rect2b[0];
            bl = *(u8 *)((u8 *)self + 0x52);
            y0 = rect2b[1];
            copyb[1] = y0;
            copyb[2] = rect2b[2];
            g = *(u8 *)((u8 *)self + 0x51);
            r = *(u8 *)((u8 *)self + 0x50);
            copyb[3] = rect2b[3];
            h = rect2b[3] - y0;
            alpha = (s32)(*(f32 *)((u8 *)obj38 + 0x6C) * (f32)*(u8 *)((u8 *)self + 0x53));
            fn_8000A258();
            {
                s32 t = *(s32 *)((u8 *)self + 0x44) - 1;
                fn_80009D74((0.0f), (0.0f), (f32)t, (1.0f));
            }
            fn_8000A174(0, 0x20);
            fn_8000A248();
            fn_80007898(1);
            fn_800077D8((f32)copyb[0], (f32)y0, (f32)(copyb[2] - copyb[0]), (f32)h);
            fn_800076AC(r, g, bl, (u8)alpha);
            fn_80007884();
        }
        break;
    }
}
#pragma global_optimizer reset
extern "C" void fn_80197F5C(void *arg0) {
void fn_80123300(void *,s32); void fn_801232F4(void *,f32,f32); void fn_801475FC(void *,s32);
f64 sin(f64);
extern void *lbl_80368278;
extern u8 lbl_8027A780[];
extern const f32 lbl_8036AE88,lbl_8036AE8C,lbl_8036AEA0,lbl_8036AEA4;
struct Obj {u8 pad[0x40];
virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0;
virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0;
virtual void v8()=0; virtual void v9()=0; virtual void v10()=0;
virtual void color(u8,u8,u8,u8)=0;
};
u8 *self=(u8 *)arg0; u8 *owner=*(u8 **)self;
s32 value; f32 zero,wave; Obj *obj; u8 c;
value=(*(s32 *)(self+0x78));
if(value>0 && (*(s32 *)(self+0x7C))<value) {
if(--(*(s32 *)(self+0x8C))<=0) {
(*(s32 *)(self+0x78))--;(*(s32 *)(self+0x8C))=1;
fn_80123300((*(void * *)(self+0x64)),(*(s32 *)(self+0x78)));
if((*(s32 *)(self+0x7C))==(value=(*(s32 *)(self+0x78))) || value==0) {
fn_801232F4((*(void * *)(self+0x64)),(1.0f),*(f32 *)((u8 *)lbl_80368278+0xAC));(*(s32 *)(self+0x8C))=-1;
}
}
}
value=(*(s32 *)(self+0x78));
if(value<(*(s32 *)(self+0x70)) && (*(s32 *)(self+0x7C))>value) {
if(--(*(s32 *)(self+0x8C))<=0) {
(*(s32 *)(self+0x78))++;(*(s32 *)(self+0x8C))=3;
fn_801475FC(lbl_8027A780+8,100);fn_80123300((*(void * *)(self+0x64)),(*(s32 *)(self+0x78)));
if((*(s32 *)(self+0x7C))==(*(s32 *)(self+0x78))) (*(s32 *)(self+0x8C))=-1;
}
}
if((*(s32 *)(self+0x88))>(*(s32 *)(self+0x84))) {
if(--(*(s32 *)(self+0x8C))<=0) {
(*(s32 *)(self+0x84))++;(*(s32 *)(self+0x8C))=1;
fn_801475FC(lbl_8027A780+0x1C,100);fn_80123300((*(void * *)(self+0x64)),(*(s32 *)(self+0x84))%100);
if((*(s32 *)(self+0x88))==(*(s32 *)(self+0x84))) (*(s32 *)(self+0x8C))=-1;
}
}
if((*(s32 *)(self+0x6C))!=2 && (*(s32 *)(self+0x98))==0) {
wave=(255.0f)*(f32)sin((f32)*(s32 *)(owner+0x44) * *(f32 *)((u8 *)lbl_80368278+0xD4));
if(wave<(0.0f)) wave*=(-1.0f);
(*(u8 *)(self+0x52))=64;(*(u8 *)(self+0x51))=64;(*(u8 *)(self+0x50))=64;(*(u8 *)(self+0x53))=(s8)(s32)wave;
}
if((*(s32 *)(self+0x98))!=0) {
(*(u8 *)(self+0x50))=255; (*(u8 *)(self+0x52))=64; (*(u8 *)(self+0x51))=64; (*(u8 *)(self+0x53))=(s8)(s32)(*(f32 *)(self+0x90));
if((*(u8 *)(self+0x9C))!=0) {
obj=(Obj *)(*(void * *)(self+0x68)); if(obj) obj->color(255,255,255,(*(u8 *)(self+0x53)));
} else {
obj=(Obj *)(*(void * *)(self+0x64));c=255-(*(u8 *)(self+0x53));obj->color(255,c,c,255);
}
zero=(0.0f); (*(f32 *)(self+0x90))+=(*(f32 *)(self+0x94));
if((*(f32 *)(self+0x90))<zero) {
(*(f32 *)(self+0x90))=zero; ((Obj *)(*(void * *)(self+0x64)))->color(255,255,255,255);
}
(*(s32 *)(self+0x98))--;
}
}
extern "C" void *fn_80198288(void *arg0, void *arg1, void *arg2) {
    void fn_800E2CF4(void *);
    void fn_800C9ABC(void *, void *, void *);
    void fn_800C8DCC(void *, void *, void *);
    void fn_800C96F8(void *, void *, u32);
    void fn_800C9A60(void *, s32);
    void *fn_800C93EC(void *);
    s32 fn_800E7FB4(void *, void *);
    void fn_80123300(void *, s32);
    u32 strlen(const char *);
    extern u8 lbl_80296778[];
    extern u8 lbl_8027A780[];

    typedef struct {
        u32 size;
        u32 cap;
        char *data;
    } String;

    struct VObj {
        u8 pad[0x10];
        virtual void *v0(char *, void *) = 0;
        virtual void *v1(char *, void *) = 0;
        virtual void *v2(char *, void *) = 0;
    };

    typedef struct {
        void *unk00;
        u8 pad04[0x3C];
        void *vtable;
        u8 pad44[0x10];
        String str54;
        void *unk60;
        void *unk64;
        void *unk68;
        s32 unk6C;
        s32 unk70;
        s32 unk74;
        s32 unk78;
        s32 unk7C;
        s32 unk80;
        s32 unk84;
        s32 unk88;
        s32 unk8C;
        f32 unk90;
        f32 unk94;
        s32 unk98;
        u8 unk9C;
    } Obj;

    char sp12C[0x20];
    char sp10C[0x20];
    char spEC[0x20];
    char spCC[0x20];
    char spAC[0x20];
    char sp8C[0x20];
    String sp80;
    String sp74;
    String sp68;
    String sp5C;
    String sp50;
    String sp44;
    String sp38;
    String sp2C;
    String sp20;
    u8 sp1C[4];
    u8 sp18[4];
    u8 sp14[4];
    u8 sp10[4];
    u8 spC[4];
    u8 sp8[4];
    void *saved;
    Obj *path;
    Obj *self;
    Obj *buf;
    s32 temp;
    f32 z;

    path = (Obj *)arg2;
    self = (Obj *)arg0;
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_800E2CF4__pt(arg0, arg1, arg2);
#else
    fn_800E2CF4(arg0);
#endif

    self->vtable = lbl_80296778;

    self->str54.size = 0;
    self->str54.cap = 0;
    self->str54.data = 0;
    self->str54.cap = 0;

    saved = self->unk00;

    sp80.cap = 0;
    sp74.cap = 0;
    sp68.cap = 0;
    sp80.size = 0;
    sp80.data = 0;
    sp80.cap = 0;
    sp74.size = 0;
    sp74.data = 0;
    sp74.cap = 0;
    sp68.size = 0;
    sp68.data = 0;
    sp68.cap = 0;

    fn_800C9ABC(&sp5C, lbl_8027A780 + 0x2E, &sp1C);
    fn_800C8DCC(sp12C, path, &sp5C);
    buf = (Obj *)sp12C;
    fn_800C96F8(&self->str54, buf, strlen((char *)buf));
    fn_800C9A60(&sp5C, -1);

    fn_800C9ABC(&sp50, lbl_8027A780 + 0x36, &sp18);
    fn_800C8DCC(sp10C, path, &sp50);
    buf = (Obj *)sp10C;
    fn_800C96F8(&sp74, buf, strlen((char *)buf));
    fn_800C9A60(&sp50, -1);

    fn_800C9ABC(&sp44, lbl_8027A780 + 0x3E, &sp14);
    fn_800C8DCC(spEC, path, &sp44);
    buf = (Obj *)spEC;
    fn_800C96F8(&sp68, buf, strlen((char *)buf));
    fn_800C9A60(&sp44, -1);

    fn_800C9ABC(&sp38, lbl_8027A780 + 0x47, &sp10);
    fn_800C8DCC(spCC, path, &sp38);
    self->unk6C = *(s32 *)spCC;
    fn_800C9A60(&sp38, -1);

    fn_800C9ABC(&sp2C, lbl_8027A780 + 0x4C, &spC);
    fn_800C8DCC(spAC, path, &sp2C);
    temp = *(s32 *)spAC;
    self->unk78 = temp;
    self->unk74 = temp;
    self->unk70 = temp;
    fn_800C9A60(&sp2C, -1);

    self->unk7C = self->unk74;
    self->unk8C = 0;

    fn_800C9ABC(&sp20, lbl_8027A780 + 0x4F, &sp8);
    fn_800C8DCC(sp8C, path, &sp20);
    temp = *(s32 *)sp8C;
    self->unk84 = temp;
    self->unk80 = temp;
    fn_800C9A60(&sp20, -1);

    self->unk88 = self->unk80;
    self->unk90 = (0.0f);
    self->unk94 = (0.0f);
    self->unk98 = 0;
    self->unk9C = 0;
    self->unk60 = (void *)fn_800E7FB4(saved, &self->str54);

    self->unk64 = ((VObj *)saved)->v2((char *)(lbl_8027A780 + 0x53), fn_800C93EC(&sp74));
    self->unk68 = ((VObj *)saved)->v2((char *)(lbl_8027A780 + 0x5A), fn_800C93EC(&sp68));

    if (self->unk6C != 2) {
        fn_80123300(self->unk64, self->unk74);
    } else {
        fn_80123300(self->unk64, self->unk80);
    }

    fn_800C9A60(&sp68, -1);
    fn_800C9A60(&sp74, -1);
    fn_800C9A60(&sp80, -1);
    return self;
}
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
extern f32 lbl_8036ACEC;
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