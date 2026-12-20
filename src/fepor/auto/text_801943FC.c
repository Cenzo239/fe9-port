// Segment 0x801943fc-0x80194da0 of fepor unit text_801833E8 (tools/carve.py).
/* Functions from 0x801833E8 to 0x801A2AB4, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
typedef struct MoveSoundButtons { u32 words[7]; } MoveSoundButtons;
typedef struct MoveClassKind { u8 value; } MoveClassKind;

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
s32 i; u8 *entry; void *item; s32 count=0;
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

extern f32 lbl_8036AE88;
extern f32 lbl_8036AE8C;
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


void *fn_801848D8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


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
#pragma opt_strength_reduction off
void fn_80185280(void *arg0);
#pragma opt_strength_reduction on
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


void fn_80187344(void *arg0);
#pragma global_optimizer off
void fn_801877C4(void *arg0);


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
#pragma use_lmw_stmw on
void fn_8018851C(void *arg0);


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


void fn_80188FAC(void *p);


void fn_801890B4(u8 *self);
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
void fn_8018A91C(void *arg0, f32 angle);

/* Poll pad button IDs 0x14-0x1B to start/stop GActor node-link anims using lbl_80278E24 names. */
void fn_8018AD1C(void *self);


void fn_8018B004(void *arg0);


void fn_8018B010(void *arg0);


void fn_8018B060(u8 *arg0);


void fn_8018B2C4(void *arg0);


void fn_8018B2FC(void *arg0);
#pragma fp_contract off
#pragma global_optimizer off
void fn_8018B31C(void *arg0);
#pragma global_optimizer on
#pragma fp_contract on
void fn_8018B3AC(void *arg0);


void fn_8018B3DC(void *arg0);


void fn_8018B434(void *arg0);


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


void fn_8018BAC8(void *arg0);
#pragma dont_inline on
void fn_8018BC28(void *arg0);
#pragma dont_inline reset
void fn_8018C680(void *arg0);
#pragma opt_strength_reduction off
void fn_8018C6C0(void *arg0);
#pragma opt_strength_reduction on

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


void fn_8018D034(void *arg0);


void fn_8018D218(void *arg0);


void fn_8018D25C(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
u8 fn_8018D294(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma global_optimizer off
u8 fn_8018D4CC(void *arg0, s32 arg1);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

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

#pragma cplusplus on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
extern "C" void fn_8018DE24(void *arg0);
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
extern "C" void fn_8018E98C(void *arg0, s32 arg1);


extern "C" void fn_8018E9E8(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset
void fn_8018EBC0(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_8018EC8C(void *arg0, s16 arg1, u8 arg2);

void fn_8018EEB0(void *arg0, s16 arg1);
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

void fn_8018EFE0(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void fn_8018F090(void *arg0);
#pragma cplusplus on
extern "C" void fn_8018F0CC(void *arg0, s32 arg1);
#pragma cplusplus reset

extern "C" void fn_8018F338(void *arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" s32 fn_8018F374(void *arg0);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

extern "C" void fn_8018F6E8(void *arg0, s32 arg1);


extern "C" void fn_8018F94C(void *arg0);
#pragma cplusplus on
extern "C" void fn_8018F988(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_8018F9E4(void *arg0);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

extern "C" void fn_8018FC1C(void *arg0);
#pragma opt_common_subs off
#pragma use_lmw_stmw on
extern "C" s32 fn_8018FC58(void *arg0);
#pragma cplusplus reset
#pragma opt_common_subs reset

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


void fn_80190BBC(void *arg0);
#pragma global_optimizer off
void *fn_80190C24(void *parent, void **names);
#pragma global_optimizer on
void *fn_80190D9C(void *parent, void **names);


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
extern "C" void fn_80191F2C(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801925A0(void *arg0);
#pragma cplusplus on
extern "C" void fn_801927DC(void *arg0);
#pragma cplusplus reset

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


void fn_80193668(void *arg0);
#pragma cplusplus on
extern "C" void *fn_801938F8(void *arg0, s16 arg1, s16 arg2, s16 arg3);



extern "C" void *fn_80193950(void *arg0, s16 arg1, s16 arg2, s16 arg3);
#pragma cplusplus reset

void *fn_80193AF0(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void *fn_80193B60(void *arg0, s16 *arg1, s16 *arg2, s32 arg3);
#pragma cplusplus reset

void *fn_80193BB8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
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
typedef struct N_80193C3C { struct N_80193C3C *prev, *next; } N_80193C3C;
typedef struct { N_80193C3C *n; } I_80193C3C;
void fn_80193C3C(I_80193C3C *ret, s32 *list, I_80193C3C start, I_80193C3C end);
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
extern "C" void fn_801943FC(void *arg0) {
    /* Handle unit-list cursor: A select (blocked-unit check), Y unit info, B cancel. */
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    void fn_8000D8BC(s32, s32);
    u32 *fn_8001CB64(void *);
    u32 fn_8001D2A4(void *);
    void fn_8011D79C(s32);
    void fn_8013FDA0(void *);
    u32 fn_8013FF94(void *, s32, s32);
    s32 *fn_80143A84(void *);
    void fn_801475FC(void *, s32);
    void fn_801658DC(u32, s32);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, s32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016746C(void *, void *, s32, f32, f32);
    extern u8 lbl_8027A360[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;

    class Pair {
    public:
        s16 x;
        s16 y;
        Pair() {}
        Pair(s16 a, s16 b) : x(a), y(b) {}
        Pair(const Pair &o) { *(u32 *)this = *(u32 *)&o; }
        Pair &operator=(const Pair &o) { *(u32 *)this = *(u32 *)&o; return *this; }
    };
    void fn_80140258(void *, void *, const Pair &, s32);
    struct Obj {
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
        virtual Pair getPos() = 0;
    };
    struct Child {
        u8 pad[0xC];
        s16 y;
        u8 padE[0x2E];
        s32 value;
    };

    void *listWidget;
    s32 *selected;
    Child *child;
    void *self;
    register int btn;
    register u8 blocked;
    register int flags;
    void *unit;
    u32 *bits;
    void *nest;
    s32 saved;
    u32 ret;
    s32 val;
    u32 pos1;
    u32 pos2;

    self = arg0;
    listWidget = *(void **)((u8 *)arg0 + 0x40);
    selected = fn_80143A84(listWidget);
    *(u8 *)((u8 *)listWidget + 0x4C) = 1;
    fn_8013FDA0(arg0);
    if (selected != fn_80143A84(listWidget)) {
        selected = fn_80143A84(listWidget);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            if (selected != NULL) {
                *(Pair *)&pos1 = ((Obj *)listWidget)->getPos();
                fn_80166DD0(lbl_80330D68, *selected, (f32)*(s16 *)&pos1, (f32)*((s16 *)&pos1 + 1));
            } else {
                fn_801673D0(lbl_80330D68);
            }
        }
    }
    child = (Child *)fn_8013FF94(arg0, 1, 0);
    if (selected != NULL) {
        val = *(s32 *)*selected;
    } else {
        val = 0;
    }
    child->value = val;
    flags = lbl_80367110;
    blocked = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        blocked = 1;
    }
    if (!blocked) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && selected != NULL && fn_80166D8C(lbl_80330D68) == 0) {
            unit = (void *)*selected;
            fn_801475FC((u8 *)lbl_8027A360 + 0x1a0, 0x64);
            bits = fn_8001CB64(unit);
            if ((*(u64 *)bits & 0x20000000000ULL) != 0) {
                fn_8011D79C(*(s32 *)(*(u8 **)((u8 *)self + 0x44) + 0x18));
                nest = *(void **)((u8 *)self + 0x44);
                saved = *(s32 *)((u8 *)nest + 0x30);
                ret = fn_8013FF94(self, -0x1000, 0);
                if (ret != 0) {
                    fn_801658DC(ret, saved);
                }
                fn_8000C070(self, 5);
            } else {
                fn_8000D8BC(0, (s32)((fn_8001D2A4(unit) >> 1) & 0x7FFF));
                fn_8011D79C(*(s32 *)(*(u8 **)((u8 *)self + 0x44) + 0x14));
                fn_8000C188(self);
            }
        } else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0 && selected != NULL) {
            *(Pair *)&pos2 = ((Obj *)listWidget)->getPos();
            fn_8016746C(lbl_80330D68, self, *selected, (f32)*(s16 *)&pos2, (f32)*((s16 *)&pos2 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            *(u8 *)((u8 *)listWidget + 0x4C) = 0;
            fn_80140258(self, child, Pair(0x260, child->y), 0);
            fn_8000C070(self, 6);
            fn_801475FC((u8 *)lbl_8027A360 + 0x1b0, 0x64);
        }
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma push
#pragma optimization_level 2
extern "C" void fn_8019477C(void *arg0) {
    void *fn_8013FF94(void *, s32, s32);
    void fn_801400F4(void *, void *);
    void fn_8014027C(void *, void *, s16 *, s32);
    void *fn_800C42D8(u32);
    void *fn_80143A84(void *);
    void fn_8013FF00(void *, void *);
    void fn_801658DC(void *, void *);
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80292230[];
    extern u8 lbl_802961F4[];
    extern const f32 lbl_8036AE40;
    struct { s16 x; s16 y; } spC;
    struct { s16 x; s16 y; } sp8;
    void *p;
    void *obj;
    void *msg;
    s16 tmp;
    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
    };

    p = NULL;
    obj = fn_8013FF94(arg0, 0, 0);
    if (obj == NULL) {
        obj = M2C_FIELD(arg0, void **, 0x40);
        fn_801400F4(arg0, obj);
    }
    if (M2C_FIELD(obj, s16 *, 0xA) != 0x108) {
        register int tmp = M2C_FIELD(obj, s16 *, 0xC);
        spC.x = 0x108;
        spC.y = tmp;
        fn_8014027C(arg0, obj, &spC.x, 0);
    }
    if (fn_8013FF94(arg0, 1, 0) == NULL) {
        p = fn_800C42D8(0x44);
        if (p != NULL) {
            s32 zero;
            zero = 0;
            M2C_FIELD(p, void **, 0) = lbl_8028FDB0;
            M2C_FIELD(p, u32 *, 4) = zero;
            M2C_FIELD(p, void **, 0) = lbl_80292230;
            M2C_FIELD(p, s16 *, 8) = -1;
            M2C_FIELD(p, s16 *, 0xA) = 0x260;
            M2C_FIELD(p, s16 *, 0xC) = 0x14C;
            M2C_FIELD(p, s16 *, 0xE) = 0x349;
            M2C_FIELD(p, s16 *, 0x10) = 0x193;
            M2C_FIELD(p, s16 *, 0x12) = zero;
            M2C_FIELD(p, s16 *, 0x14) = zero;
            M2C_FIELD(p, s16 *, 0x16) = 0xE9;
            M2C_FIELD(p, s16 *, 0x18) = 0x47;
            M2C_FIELD(p, s16 *, 0x1A) = zero;
            M2C_FIELD(p, s16 *, 0x1C) = zero;
            M2C_FIELD(p, u8 *, 0x1E) = 0xFF;
            M2C_FIELD(p, u8 *, 0x1F) = 0xFF;
            M2C_FIELD(p, u8 *, 0x20) = 0xFF;
            M2C_FIELD(p, u8 *, 0x21) = 0xFF;
            M2C_FIELD(p, s16 *, 0x22) = 0x1F4;
            M2C_FIELD(p, s16 *, 0x24) = zero;
            M2C_FIELD(p, f32 *, 0x28) = lbl_8036AE40;
            M2C_FIELD(p, f32 *, 0x2C) = lbl_8036AE40;
            M2C_FIELD(p, f32 *, 0x30) = lbl_8036AE40;
            M2C_FIELD(p, u32 *, 0x34) = zero;
            M2C_FIELD(p, u32 *, 0x38) = zero;
            M2C_FIELD(p, void **, 0) = lbl_802961F4;
            M2C_FIELD(p, u32 *, 0x3C) = zero;
            ((Obj *)p)->v8();
        }
        M2C_FIELD(p, s16 *, 8) = 1;
        M2C_FIELD(p, s16 *, 0x24) = 8;
        if (fn_80143A84(obj) != NULL) {
            M2C_FIELD(p, u32 *, 0x3C) = *(u32 *)(*(void **)fn_80143A84(obj));
        }
        fn_801400F4(arg0, p);
        tmp = M2C_FIELD(p, s16 *, 0xC);
        sp8.x = 0x158;
        sp8.y = tmp;
        fn_8014027C(arg0, p, &sp8.x, 0);
    }
    fn_8013FF00(arg0, obj);
    msg = M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), void **, 0x24);
    p = fn_8013FF94(arg0, -0x1000, 0);
    if (p != NULL) {
        fn_801658DC(p, msg);
    }
}
#pragma optimization_level reset
#pragma pop
extern "C" void fn_80194988(void *arg0) {
    void *fn_800C42D8(s32);
    void *fn_80194DA0(void *, s32, s32, s32, s32, s32);
    void **fn_80037BBC(void *, s32);
    void fn_801439F0(void *, void *, void *);
    u8 fn_8014D8DC(void *);
    void fn_80143570(void *);
    void fn_801400F4(void *, void *);
    void fn_8011D908(s32, void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, s32);
    extern struct { void *head; s32 unk4; s32 unk8; } lbl_802CA264[];
    extern u8 lbl_80330708[];
    extern u32 lbl_803200AC[];

    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
    };

    struct Panel {
        u8 pad0[8];
        s16 f8;
        u8 pad1[0x1A];
        s16 f24;
        u8 pad2[0x64];
        s16 f8A;
    };

    register void *walk;
    register s32 i;
    void *dst;
    void *unit;
    void *self;
    void *obj;
    void **entry;
    void *saved;
    u32 res;
    Panel *panel;

    self = arg0;
    obj = fn_800C42D8(0x12C);
    if (obj != NULL) {
        obj = fn_80194DA0(obj, 0x108, 0x84, 0x138, 0xC4, 0x1F4);
    }
    *(void **)((u8 *)self + 0x40) = obj;
    obj = *(void **)((u8 *)self + 0x40);
    if (obj != NULL) {
        *(s32 *)((u8 *)obj + 4) = *(s32 *)((u8 *)obj + 4) + 1;
    }
    panel = *(Panel **)((u8 *)self + 0x40);
    panel->f8 = 0;
    panel = *(Panel **)((u8 *)self + 0x40);
    panel->f24 = 8;
    panel = *(Panel **)((u8 *)self + 0x40);
    panel->f8A = 0xA;

    dst = *(void **)((u8 *)self + 0x40);
    unit = lbl_802CA264[0].head;
    goto loop1_cond;
loop1_body:
    for (i = 0; i < 4; i++) {
        entry = fn_80037BBC(unit, i);
        if (*(u32 *)entry == 0) {
            break;
        }
        fn_801439F0(dst, entry, unit);
    }
    i = 0;
    walk = unit;
    while (i < 4) {
        if (*(u32 *)((u8 *)walk + 0x1EC) == 0) {
            break;
        }
        fn_801439F0(dst, (u8 *)walk + 0x1EC, unit);
        i += 1;
        walk = (u8 *)walk + 8;
    }
    unit = *(void **)((u8 *)unit + 0x184);
loop1_cond:
    if (unit != NULL) {
        goto loop1_body;
    }

    dst = *(void **)((u8 *)self + 0x40);
    unit = *(void **)((u8 *)lbl_802CA264 + 0x3C);
    goto loop2_cond;
loop2_body:
    for (i = 0; i < 4; i++) {
        entry = fn_80037BBC(unit, i);
        if (*(u32 *)entry == 0) {
            break;
        }
        fn_801439F0(dst, entry, unit);
    }
    i = 0;
    walk = unit;
    while (i < 4) {
        if (*(u32 *)((u8 *)walk + 0x1EC) == 0) {
            break;
        }
        fn_801439F0(dst, (u8 *)walk + 0x1EC, unit);
        i += 1;
        walk = (u8 *)walk + 8;
    }
    unit = *(void **)((u8 *)unit + 0x184);
loop2_cond:
    if (unit != NULL) {
        goto loop2_body;
    }

    if (fn_8014D8DC(lbl_80330708) != 0) {
        dst = *(void **)((u8 *)self + 0x40);
        walk = lbl_803200AC;
        i = 0;
        while (i < 0xC8) {
            if (*(u32 *)walk != 0) {
                fn_801439F0(dst, walk, NULL);
            }
            i += 1;
            walk = (u8 *)walk + 8;
        }
    }

    fn_80143570(*(void **)((u8 *)self + 0x40));
    obj = *(void **)((u8 *)self + 0x40);
    *(s32 *)((u8 *)obj + 0x11C) = 3;
    *(u8 *)((u8 *)*(void **)((u8 *)self + 0x40) + 0x4C) = 0;
    ((Obj *)*(void **)((u8 *)self + 0x40))->v11();
    fn_801400F4(self, *(void **)((u8 *)self + 0x40));
    fn_8011D908(*(s32 *)((u8 *)*(void **)((u8 *)self + 0x44) + 4), self);
    saved = *(void **)((u8 *)*(void **)((u8 *)self + 0x44) + 0x2C);
    res = (u32)fn_8013FF94(self, -0x1000, 0);
    if (res != 0U) {
        fn_801658DC(res, (s32)saved);
    }
}

extern "C" void fn_80194BF8(void *arg0) {
    void *fn_800C42D8(s32);
    void fn_800C96F8(void *, void *, s32);
    s32 strlen(const char *);
    void fn_801400F4(void *, void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801658DC(void *, void *);
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80292230[];
    extern u8 lbl_80293C84[];
    extern u8 lbl_80293C58[];
    extern u8 lbl_8027A360[];
    u8 *w;
    void *child;
    void *text;
    s32 len;

    w = (u8 *)fn_800C42D8(0x5C);
    if (w) {
        *(void **)(w + 0x0) = lbl_8028FDB0;
        *(s32 *)(w + 0x4) = 0;
        *(void **)(w + 0x0) = lbl_80292230;
        *(s16 *)(w + 0x8) = -1;
        *(s16 *)(w + 0xA) = 0;
        *(s16 *)(w + 0xC) = 0x190;
        *(s16 *)(w + 0xE) = 0x260;
        *(s16 *)(w + 0x10) = 0x1C0;
        *(s16 *)(w + 0x12) = 0;
        *(s16 *)(w + 0x14) = 0;
        *(s16 *)(w + 0x16) = 0x260;
        *(s16 *)(w + 0x18) = 0x30;
        *(s16 *)(w + 0x1A) = 0;
        *(s16 *)(w + 0x1C) = 0;
        w[0x1E] = 0xFF;
        w[0x1F] = 0xFF;
        w[0x20] = 0xFF;
        w[0x21] = 0xFF;
        *(s16 *)(w + 0x22) = 0x5A;
        *(s16 *)(w + 0x24) = 0;
        *(f32 *)(w + 0x28) = 1.0f;
        *(f32 *)(w + 0x2C) = 1.0f;
        *(f32 *)(w + 0x30) = 1.0f;
        *(s32 *)(w + 0x34) = 0;
        *(s32 *)(w + 0x38) = 0;
        *(void **)(w + 0x0) = lbl_80293C84;
        *(s32 *)(w + 0x3C) = 0;
        *(s32 *)(w + 0x40) = 0;
        *(s32 *)(w + 0x44) = 0;
        *(s32 *)(w + 0x40) = 0;
        *(s32 *)(w + 0x48) = 0;
        w[0x4C] = 1;
        *(s16 *)(w + 0x4E) = 0;
        *(s16 *)(w + 0x50) = 0;
        *(s16 *)(w + 0x52) = 0;
        *(s16 *)(w + 0x54) = 0;
        *(void **)(w + 0x0) = lbl_80293C58;
        *(s32 *)(w + 0x58) = 1;
        *(s16 *)(w + 0x4E) = 0x30;
        *(s16 *)(w + 0x52) = 0x30;
    }
    *(s16 *)(w + 0x8) = -0x1000;
    *(s32 *)(w + 0x48) = 1;
    len = strlen((const char *)lbl_8027A360 + 0x1C0);
    fn_800C96F8(w + 0x3C, lbl_8027A360 + 0x1C0, len);
    *(s32 *)(w + 0x34) |= 0x10;
    *(s32 *)(w + 0x58) = 1;
    fn_801400F4(arg0, w);
    text = *(void **)(*(u8 **)((u8 *)arg0 + 0x44) + 0x2C);
    child = fn_8013FF94(arg0, -0x1000, 0);
    if (child) {
        fn_801658DC(child, text);
    }
}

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


void fn_80195178(void *arg0);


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
s32 fn_80196558(void *arg0, void *arg1);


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


void fn_80196F10(void *arg0, s32 arg1);
#pragma global_optimizer reset
void fn_801976A4(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma global_optimizer off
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
void fn_80199D18(u8 *o);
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
#pragma use_lmw_stmw on
s32 fn_8019ADD8(void *arg0);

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


void fn_8019E8B0(void *self);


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


s32 fn_8019F2D0(s32 x, s32 y);
#pragma use_lmw_stmw off
s32 fn_8019F4A8(s32 x, s32 y);
#pragma use_lmw_stmw reset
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


s32 fn_801A0B20(u8 unitId, s32 arg1, s32 arg2);


void fn_801A0C3C(void *arg0, u32 arg1);


void fn_801A0C68(void *arg0);


void fn_801A0CA8(void *arg0);


void fn_801A0D20(void *arg0);


s32 fn_801A0D64(u8 arg0, s32 arg1, s32 arg2);


/* Script command: warp unit unitId to (x, y) instantly and ensure MuEventInst is running. */
s32 fn_801A0E84(u8 unitId, u8 x, u8 y);


s32 fn_801A0F68(u8 arg0, u8 arg1, u8 arg2);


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
void fn_801A2570(void);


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

// This is a stub for the function, but let's see what we can extract.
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

