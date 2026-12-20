// Cut from fepor-decomp unit text_80109244.c (tools/cut_fepor.py).
/* Segment 0x80109244-0x80109b00 of fepor unit text_8010554C (tools/carve.py).*/
/* Functions from 0x8010554C to 0x80110128, found by decomp-toolkit. */
#include "common.h"

typedef struct SoundTweenProc {
    u8 pad0[0x18];
    void *parent;
    u8 pad1C[0x14];
    void *target;
    u8 param, mode;
    u8 pad36[2];
    f32 time, duration, start, end;
} SoundTweenProc;

static inline s32 fn_8010EF74_cost(u8 *map, s8 x, s8 y) {
    return (*(s16 **)(map + 0x14190))[x + (y << 6)];
}

static inline u8 fn_8010CF28_check(void *a, void *b) {
    u8 fn_80015610(void *, void *);
    return fn_80015610(a, b) == 1;
}

extern double lbl_8036A128;
extern double lbl_8036A120;
extern f32 lbl_8036A134;

typedef struct AiParam {
    void *p;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    s32 unk8;
    u8 bC[4];
} AiParam;

typedef struct AiBest {
    void *unit;
    s16 y;
    s16 x;
    u8 rank;
} AiBest;

#pragma cplusplus on
struct UnkObject {
    u8 pad[4];
    virtual void v0();
    virtual void v1(s32);
};
#pragma cplusplus off

struct UnkCycler {
    u8 pad0[4];
    u8 unk4;
    u8 unk5;
    u16 unk6;
    u8 pad8[0x14 - 8];
    struct UnkObject *unk14[];
};

struct Arg0 {
    u8 pad0[0x30];
    struct UnkCycler *unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    u8 unk60;
    u8 unk61;
};

extern u16 lbl_802737A0[];

static inline void *GetUnitIfBitSet(u32 *bits, u8 id) {
    void *fn_80019DF0(u8);
    s32 n = id;

    if (n < 0) {
        return NULL;
    } else {
        u32 *p = bits;

        while (n >= 32) {
            p++;
            n -= 32;
        }
        if (!(*p & (1 << n))) {
            return NULL;
        }
        return fn_80019DF0(id);
    }
}

void fn_8010554C(void);


s32 fn_801055B0(s32 arg0);


void fn_80105624(s32 arg0);


s32 fn_8010568C(s32 arg0, void *key);


s32 fn_80105710(void *arg0);


void *fn_801057BC(void *arg0);


void *fn_80105814(void *arg0);


void *fn_8010586C(void *arg0);


s32 fn_801058C4(void *arg0, void *arg1);
#pragma use_lmw_stmw on


void fn_80105A04(s32 arg0, s32 arg1);


void fn_80105A30(s32 arg0, s32 arg1);


/* Sum Res entry byte 0x1A for every set bit in a status/ability mask (ids 0..0x61). */
s32 fn_80105A5C(s32 *bits);


s32 fn_80105BC0(void *arg0, u8 arg1);


s32 fn_80105C5C(s32 *arg0, u8 arg1);


void fn_80105CEC(s32 *arg0, u8 arg1);


void fn_80105D4C(s32 *arg0, u8 arg1);


/* Set the status bit whose Res entry name matches name (ids 0..0x61). */
void fn_80105DAC(s32 *bits, s32 name);


u8 fn_80105E88(s32 arg0, s32 arg1);
#pragma use_lmw_stmw on
/* Load a dispos file and place units / build move paths; mode selects how entries are applied. */
void fn_80105F0C(void *path, u32 defer, s32 mode);


void fn_80106290(u8 *arg0);
#pragma use_lmw_stmw reset

extern void fn_8002297C(void* arg0);
extern s32 fn_80183AB4(s32 arg0, s8 arg1, s8 arg2, void* arg3);
extern s32 fn_80184264(void* arg0, u16 arg1, void* arg2);
/* Bind move or warp anims for each dispos entry, then refresh the unit map. */
void fn_801065A8(void *proc);


void fn_80106690(void *arg0);


void fn_8010671C(void *arg0);
#pragma use_lmw_stmw on
void fn_80106728(u8 *arg0);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_801069A0(u8 *arg0);
#pragma optimization_level 3
u8 fn_80106BCC(void *name);
#pragma optimization_level reset
u8 fn_80106DC8(void *name, u8 *out);
#pragma optimization_level reset
#pragma use_lmw_stmw reset

u32 fn_8000D2BC();                                  /* extern */
u8 fn_8001B940(u32 *);                              /* extern */
u8 fn_8001B894(u32 *);                              /* extern */
void fn_80107B54(u32 *, u32 *, u8);                 /* extern */
void fn_80106F68(void *name, s8 *outX, s8 *outY);


extern u16 lbl_802B14E4[];
void fn_801070FC(void *name);
#pragma global_optimizer off
#pragma global_optimizer reset
#pragma use_lmw_stmw on
#pragma optimization_level 3
void fn_80107294(void *name, s32 arg1);
#pragma optimization_level reset
#pragma use_lmw_stmw reset

extern void *fn_80016BDC(char *);
#pragma optimization_level 3
s32 fn_80107468(u8 *entry);
#pragma optimization_level reset
/* Parse a dispos entry and bind it to a map unit (create or pick from list 5). */
s32 fn_8010764C(u8 *entry);
#pragma use_lmw_stmw on
s32 fn_80107874(void *arg0, void *arg1);
#pragma use_lmw_stmw on
/* Parse one dispos unit record from a BE binary cursor into a 0x68-byte buffer. */
void fn_80107B54(u32 *cursor, u32 *out, u8 dispos_id);


s32 fn_80107D64(void *arg0, u8 *arg1, u8 *arg2, u8 arg3, s32 arg4, void *arg5);
#pragma use_lmw_stmw reset

s32 fn_8010866C(void);


s32 fn_80108694(void);


void fn_801086CC(void *arg0, void *name);
#pragma cplusplus on
extern "C" void fn_80108718(void *arg0, s32 arg1, s32 arg2, s32 arg3);


extern "C" void *fn_80108788(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus reset
s32 fn_80108948(void);


s32 fn_80108970(void);
#pragma cplusplus on
extern "C" void fn_801089A8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


extern "C" void *fn_80108A18(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus reset

void fn_80108BD0(void *arg0, s32 x, s32 y, s32 w);


void fn_80108C80(s32 arg0, s32 arg1);


void fn_80108CB8(void *arg0);


void fn_80108F38(void);


void fn_80108F58(void *arg0);


void fn_80108FA8(s8 *);


void fn_80109020(u8 *arg0);


s32 fn_801090C0(s8 *arg0);


void fn_8010913C(void *arg0);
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
void *fn_80109180(void *a, void *kind);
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
extern "C" void fn_801091D8(void *arg0);
#pragma cplusplus reset
void fn_80009B80(s8 arg0);
void fn_80009B8C(s8 arg0);
void fn_80009C20(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8);
void fn_80109244(struct Arg0 *arg0);


void fn_80109448(void *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5) {
extern u32 lbl_80367110;
void *fn_8000CAF0(void *,void *);
extern u8 lbl_8028F374[];
SoundTweenProc *proc;
void *target;
f32 cur;
if(lbl_80367110&1) { if((1.2345679e+08f) != arg4) {switch((u8)arg1) {
case 0: *(f32 *)((u8 *)arg0+64)=arg4; break;
case 1: *(f32 *)((u8 *)arg0+68)=arg4; break;
case 2: *(f32 *)((u8 *)arg0+72)=arg4; break;
case 3: *(f32 *)((u8 *)arg0+76)=arg4; break;
case 4: *(f32 *)((u8 *)arg0+80)=arg4; break;
case 5: *(f32 *)((u8 *)arg0+84)=arg4; break;
case 6: *(f32 *)((u8 *)arg0+88)=arg4; break;
case 7: *(f32 *)((u8 *)arg0+84)=arg4; *(f32 *)((u8 *)arg0+88)=arg4; break;
case 8: *(f32 *)((u8 *)arg0+92)=arg4; break;
case 9: *((u8 *)arg0+96)=(s32)arg4; break;
case 10: *((u8 *)arg0+97)=(s32)arg4; break;
}
} return; }
if(arg3==arg4) {if((1.2345679e+08f) != arg3) {switch((u8)arg1) {
case 0: *(f32 *)((u8 *)arg0+64)=arg3; break;
case 1: *(f32 *)((u8 *)arg0+68)=arg3; break;
case 2: *(f32 *)((u8 *)arg0+72)=arg3; break;
case 3: *(f32 *)((u8 *)arg0+76)=arg3; break;
case 4: *(f32 *)((u8 *)arg0+80)=arg3; break;
case 5: *(f32 *)((u8 *)arg0+84)=arg3; break;
case 6: *(f32 *)((u8 *)arg0+88)=arg3; break;
case 7: *(f32 *)((u8 *)arg0+84)=arg3; *(f32 *)((u8 *)arg0+88)=arg3; break;
case 8: *(f32 *)((u8 *)arg0+92)=arg3; break;
case 9: *((u8 *)arg0+96)=(s32)arg3; break;
case 10: *((u8 *)arg0+97)=(s32)arg3; break;
}
} return;}
proc=fn_8000CAF0(lbl_8028F374,arg0);
proc->target=proc->parent;
proc->param=arg1; proc->mode=arg2;
if((1.2345679e+08f)==arg3) {
target=proc->target;
switch((u8)arg1) {
case 0: cur=*(f32 *)((u8 *)target+64); break;
case 1: cur=*(f32 *)((u8 *)target+68); break;
case 2: cur=*(f32 *)((u8 *)target+72); break;
case 3: cur=*(f32 *)((u8 *)target+76); break;
case 4: cur=*(f32 *)((u8 *)target+80); break;
case 5: case 7: cur=*(f32 *)((u8 *)target+84); break;
case 6: cur=*(f32 *)((u8 *)target+88); break;
case 8: cur=*(f32 *)((u8 *)target+92); break;
case 9: cur=*((u8 *)target+96); break;
case 10: cur=*((u8 *)target+97); break;
default:cur=(0.0f);break;}
proc->start=cur;
} else { proc->start=arg3; }
proc->end=arg4;
proc->duration=(f32)(s32)arg5;
proc->time=0.0f;
if((1.2345679e+08f)!=arg3) {switch((u8)arg1) {
case 0: *(f32 *)((u8 *)arg0+64)=arg3; break;
case 1: *(f32 *)((u8 *)arg0+68)=arg3; break;
case 2: *(f32 *)((u8 *)arg0+72)=arg3; break;
case 3: *(f32 *)((u8 *)arg0+76)=arg3; break;
case 4: *(f32 *)((u8 *)arg0+80)=arg3; break;
case 5: *(f32 *)((u8 *)arg0+84)=arg3; break;
case 6: *(f32 *)((u8 *)arg0+88)=arg3; break;
case 7: *(f32 *)((u8 *)arg0+84)=arg3; *(f32 *)((u8 *)arg0+88)=arg3; break;
case 8: *(f32 *)((u8 *)arg0+92)=arg3; break;
case 9: *((u8 *)arg0+96)=(s32)arg3; break;
case 10: *((u8 *)arg0+97)=(s32)arg3; break;
}
} }

#pragma global_optimizer off
void fn_801097DC(void *arg0) {
    f32 zero;
    f32 val;
    u8 kind;
    void *target;

    zero = (1.2345679e+08f);
    val = *(f32 *)((u8 *)arg0 + 0x44);
    kind = *(u8 *)((u8 *)arg0 + 0x34);
    target = *(void **)((u8 *)arg0 + 0x30);
    if (zero == val) {
        return;
    }
    switch (kind) {
    case 0:
        *(f32 *)((u8 *)target + 0x40) = val;
        break;
    case 1:
        *(f32 *)((u8 *)target + 0x44) = val;
        break;
    case 2:
        *(f32 *)((u8 *)target + 0x48) = val;
        break;
    case 3:
        *(f32 *)((u8 *)target + 0x4C) = val;
        break;
    case 4:
        *(f32 *)((u8 *)target + 0x50) = val;
        break;
    case 5:
        *(f32 *)((u8 *)target + 0x54) = val;
        break;
    case 6:
        *(f32 *)((u8 *)target + 0x58) = val;
        break;
    case 7:
        *(f32 *)((u8 *)target + 0x54) = val;
        *(f32 *)((u8 *)target + 0x58) = val;
        break;
    case 8:
        *(f32 *)((u8 *)target + 0x5C) = val;
        break;
    case 9:
        *(u8 *)((u8 *)target + 0x60) = (u8)(s32)val;
        break;
    case 10:
        *(u8 *)((u8 *)target + 0x61) = (u8)(s32)val;
        break;
    }
}
#pragma global_optimizer reset
void fn_80109890(void *arg0) {
    extern f32 lbl_8036A138, lbl_8036A13C;
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_8000C188(void *);
    f32 zero;
    f32 val;
    u8 kind;
    void *target;
    *(f32*)((u8*)arg0+0x38) += 16.666666f;
    if (*(f32*)((u8*)arg0+0x38) >= *(f32*)((u8*)arg0+0x3C)) {
        *(f32*)((u8*)arg0+0x38) = *(f32*)((u8*)arg0+0x3C);
        fn_8000C188(arg0);
    }
    val = fn_800067BC(*(u8*)((u8*)arg0+0x35), *(f32*)((u8*)arg0+0x40), *(f32*)((u8*)arg0+0x44), *(f32*)((u8*)arg0+0x38), *(f32*)((u8*)arg0+0x3C));
    zero=(1.2345679e+08f);
    kind=*(u8*)((u8*)arg0+0x34);
    target=*(void**)((u8*)arg0+0x30);
    if(zero==val) return;
    switch(kind) {
case 0: *(f32*)((u8*)target+64)=val; break;
case 1: *(f32*)((u8*)target+68)=val; break;
case 2: *(f32*)((u8*)target+72)=val; break;
case 3: *(f32*)((u8*)target+76)=val; break;
case 4: *(f32*)((u8*)target+80)=val; break;
case 5: *(f32*)((u8*)target+84)=val; break;
case 6: *(f32*)((u8*)target+88)=val; break;
    case 7: *(f32*)((u8*)target+0x54)=val; *(f32*)((u8*)target+0x58)=val; break;
    case 8: *(f32*)((u8*)target+0x5C)=val; break;
    case 9: *(u8*)((u8*)target+0x60)=(u8)(s32)val; break;
    case 10: *(u8*)((u8*)target+0x61)=(u8)(s32)val; break;
    }
}

f32 fn_801099A0(void *arg0, u8 arg1) {

    switch (arg1) {
    case 0:
        return *(f32 *)((u8 *)arg0 + 0x40);
    case 1:
        return *(f32 *)((u8 *)arg0 + 0x44);
    case 2:
        return *(f32 *)((u8 *)arg0 + 0x48);
    case 3:
        return *(f32 *)((u8 *)arg0 + 0x4C);
    case 4:
        return *(f32 *)((u8 *)arg0 + 0x50);
    case 5:
    case 7:
        return *(f32 *)((u8 *)arg0 + 0x54);
    case 6:
        return *(f32 *)((u8 *)arg0 + 0x58);
    case 8:
        return *(f32 *)((u8 *)arg0 + 0x5C);
    case 9:
        return (f32)*(u8 *)((u8 *)arg0 + 0x60);
    case 10:
        return (f32)*(u8 *)((u8 *)arg0 + 0x61);
    default:
        return (0.0f);
    }
}

void fn_80109A54(void *arg0, u8 arg1, f32 arg2)
{
    u8 *p = (u8 *)arg0;

    if (1.2345679e+08f == arg2) {
        return;
    }
    switch (arg1) {
    case 0: *(f32 *)(p + 0x40) = arg2; break;
    case 1: *(f32 *)(p + 0x44) = arg2; break;
    case 2: *(f32 *)(p + 0x48) = arg2; break;
    case 3: *(f32 *)(p + 0x4C) = arg2; break;
    case 4: *(f32 *)(p + 0x50) = arg2; break;
    case 5: *(f32 *)(p + 0x54) = arg2; break;
    case 6: *(f32 *)(p + 0x58) = arg2; break;
    case 7:
        *(f32 *)(p + 0x54) = arg2;
        *(f32 *)(p + 0x58) = arg2;
        break;
    case 8: *(f32 *)(p + 0x5C) = arg2; break;
    case 9: p[0x60] = (u8)(s32)arg2; break;
    case 10: p[0x61] = (u8)(s32)arg2; break;
    }
}

void fn_80109B00(void *arg0, s8 arg1);


u8 fn_80109B0C(void *arg0);


void fn_80109B18(void *arg0, s8 arg1);


u8 fn_80109B24(void *arg0);


void fn_80109B30(void *arg0, u8 arg1);


u8 fn_80109B48(void *arg0);


void fn_80109B54(void *arg0, f32 farg0);


f32 fn_80109BA8(void *arg0);


void fn_80109BB4(void *arg0, u8 arg1);


void fn_80109C1C(void *arg0, u8 arg1);


void fn_80109C80(void *arg0, u8 arg1);


/* Process tick: ease the sound object's volume byte (+0x60), then clear when done. */
void fn_80109CE8(void *proc);


void fn_80109DC0(void *arg0, u32 kind);


void fn_80109EEC(void *arg0);
#pragma cplusplus on
extern "C" void fn_80109F88(void *arg0, void *arg1);


extern "C" void fn_8010A330(void *arg0);
#pragma cplusplus off

extern u16 lbl_80312060[32];
void fn_8010A4D4(void *arg0);


/* Draw a UI text label with left/center/right alignment and the given alpha. */
void fn_8010A53C(void *label, s32 alpha);
#pragma use_lmw_stmw on
void fn_8010A704(void *arg0, u8 arg1);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8010A998(void *sprite, u8 alpha);
#pragma cplusplus reset
void fn_8010AB78(void *arg0);


void fn_8010ABC0(void *arg0);


void fn_8010AC4C(void);


void fn_8010AC50(void);


void fn_8010AC54(void);


s32 fn_8010AC58(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_8010AD94(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_8010AEC8(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010B01C(void *arg0, s8 arg1, s8 arg2);

u8 fn_8010B30C(void *arg0, s16 arg1, s16 arg2);
#pragma use_lmw_stmw reset

s32 fn_8010B60C(void *arg0, void *arg1);
#pragma use_lmw_stmw on
u8 fn_8010B658(void *arg0);
#pragma use_lmw_stmw reset
/* AI: pick a reachable approach tile and set the unit's move destination. */
u8 fn_8010B8E4(void *unit);
#pragma use_lmw_stmw on
u8 fn_8010BB74(void *arg0);
#pragma use_lmw_stmw reset

u8 fn_8010BDE0(s32 unit);
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma opt_strength_reduction off
u8 fn_8010BEB8(void *arg0);
#pragma optimization_level reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma opt_strength_reduction off
s32 fn_8010C244(void *arg0);
#pragma optimization_level reset
#pragma use_lmw_stmw reset
#pragma opt_strength_reduction reset

s32 fn_8010C4B0(void *arg0);


/* Latch and return whether unit HP is below the AI low-HP threshold (hysteresis via flag bit0). */
s32 fn_8010C504(void *unit);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010C674(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma opt_strength_reduction reset

s32 fn_8010CA94(void);


s32 fn_8010CA9C(void);


s32 fn_8010CAA4(void);


void fn_8010CAAC(void *, s32, u8 (*)(void *));
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010CACC(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010CF28(s32 arg0, void *arg1, s16 *arg2, s16 *arg3);
#pragma opt_strength_reduction reset

void fn_8010D364(void *, s32, u8 (*)(void *));
#pragma use_lmw_stmw on
s32 fn_8010D384(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma use_lmw_stmw on
s32 fn_8010D984(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma use_lmw_stmw reset

#pragma opt_propagation off
s32 fn_8010DFC0(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma use_lmw_stmw on
u32 fn_8010E3F0(void *arg0, s32 arg1);

s32 fn_8010E804(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010EA20(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

void fn_8010EF34(void *, s32, u8 (*)(void *));


void fn_8010EF54(void *, s32, u8 (*)(void *));
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010EF74(void *arg0, s32 arg1, u8 (*arg2)(void *));


s32 fn_8010F3F4(void *arg0, s16 arg1, s16 arg2, s16 *arg3, s16 *arg4);
#pragma opt_strength_reduction reset

u8 fn_8010F52C(void *arg0, s32 arg1);
#pragma use_lmw_stmw on


void fn_8010F970(void);


void *fn_8010F9BC(void *arg0, s8 arg1, s8 arg2, u8 arg3);


extern u8 lbl_803679E0;
extern M2C_UNK lbl_803679E4;
void fn_8001C5F8(void);
extern u8 lbl_8032BDDC[];
M2C_UNK *fn_8010FA2C(void *arg0);


void fn_8010FAA8(void);


void fn_8010FB7C(s32 arg0, s32 arg1);


void fn_8010FBA8(s32 arg0, s32 arg1);


void fn_8010FBD4(void);


extern u8 lbl_8028F2D0[];
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8010FBD8(void *arg0);
#pragma global_optimizer on
void fn_8010FD70(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4);
#pragma global_optimizer off
void fn_8010FDB8(void *arg0, s8 arg1, s8 arg2, s8 arg3, void *arg4);
#pragma global_optimizer reset
void fn_8010FE08(void *arg0, s8 arg1, s8 arg2, u8 arg3);


void *fn_8010FEEC(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4);


void *fn_8010FF24(void *arg0, s8 arg1, s8 arg2, u8 arg3);


s32 fn_8010FF88(void *arg0);


void fn_8010FF90(void *arg0);


s32 fn_80110030(void *arg0);


s32 fn_80110048(void *arg0);
#pragma peephole off
s32 fn_80110094(void);
#pragma peephole reset
#include "global.h"
extern u16 lbl_8028F3AC;
#include "common.h"
#include "units.h"
extern u8 D_801A39D4;
extern u8 D_8017C3CC;

#pragma optimization_level 3
#pragma use_lmw_stmw on
u8 fn_8010F670(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma optimization_level reset
u8 fn_8010F7B4(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset
