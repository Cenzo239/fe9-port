// Segment 0x80025338-0x80025970 of fepor unit text_800233D0 (tools/carve.py).
/* Functions from 0x8001EEEC to 0x80028864, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
struct MenuSelection24768 { u8 pad[0x40]; u8 index; };
struct MenuController24768 { u32 pad;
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
virtual void v11(void *) = 0;
virtual void v12(void *) = 0;
virtual void v13(void *) = 0;
virtual u8 v14(void *) = 0;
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
virtual void * v27() = 0;
virtual void * v28() = 0;
};
struct MenuItem24768 {
virtual void v0() = 0;
virtual void v1() = 0;
virtual void * v2() = 0;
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
virtual void v15(void *,void *) = 0;
virtual void * v16(void *) = 0;
};
#pragma cplusplus off

typedef struct {
    s32 field_0x0;
    s32 field_0x4;
    s32 field_0x8;
    s32 field_0xC;
    s32 field_0x10;
    s32 field_0x14;
    s32 field_0x18;
    s32 field_0x1C;
    s32 field_0x20;
    s32 field_0x24;
    s32 field_0x28;
    s32 field_0x2C;
    s32 field_0x30;
    s32 field_0x34;
    s32 field_0x38;
} Actor;

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma fp_contract off
#pragma global_optimizer off

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer reset

u8 *fn_8001FC7C(void *arg0, u8 *arg1, s8 arg2, s8 arg3);

extern u8 lbl_80366DB8[8];
s32 fn_8000CEE4(s32);

#pragma optimization_level 2
#pragma scheduling on

#pragma scheduling reset
#pragma optimization_level reset

extern u16 jumptable_80284514[12];

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
#pragma fp_contract on

typedef struct {
    s32 width;
    s32 height;
    u8 pad8[5];
    u8 unitMap[0x6100];
    u8 pad1;
    s16 costMap[0x4040];
    s8 fogMap[64];
} Map_802CA518;
extern Map_802CA518 lbl_802CA518;

f32 fn_800233D0(void *arg0, s8 arg1, s8 arg2, u8 arg3);
#pragma fp_contract on
f32 fn_80023430(void *arg0, f32 x, f32 y);
#pragma fp_contract reset
extern f32 lbl_80368D8C;
#pragma global_optimizer off
#pragma use_lmw_stmw on
/* Clear directional edge flags on tiles whose neighbor height samples are nearly coplanar. */
void fn_800237A0(void *map);


void fn_80023A4C(void *arg0);
#pragma global_optimizer off
void fn_80023B80(void *arg0);
#pragma global_optimizer on
void fn_80023D14(void *arg0);
#pragma use_lmw_stmw reset
#pragma global_optimizer on
void fn_80023DC0(void);


void fn_80023DE8(void);


void fn_80023E18(void *);


s16 fn_80023E38(void);


s16 fn_80023E84(void);


void fn_80023ED0(void);
#pragma cplusplus on
extern "C" f32 fn_80023EE0(void *arg0);
#pragma cplusplus reset
void fn_80023FF4(u8 *self);
#pragma cplusplus on
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void *fn_8000B908(u8);
#pragma cplusplus reset


void *fn_800241C8(void *arg0);
#pragma cplusplus on
extern "C" M2C_UNK fn_80007124();
extern "C" M2C_UNK fn_8000727C(f32);
extern "C" M2C_UNK fn_80007290(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80007858(f32, f32);
extern "C" M2C_UNK fn_80007884();
extern "C" M2C_UNK fn_80007898(M2C_UNK);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_8000A174(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8000A248();
extern "C" M2C_UNK fn_8000A258();
extern "C" void fn_80024214(void *unused, void *parent, void *item);
#pragma cplusplus on
extern "C" void fn_80024364(void *arg0);
#pragma cplusplus off
s32 fn_80024390(void);


void *fn_80024398(void *arg0, void *arg1, u32 arg2);
#pragma cplusplus on
extern "C" void fn_800246E0(void *arg0);
#pragma cplusplus reset

void fn_80024728(void *arg0);
#pragma cplusplus on
extern "C" void fn_80024734(void *arg0);
#pragma cplusplus on
extern "C" void fn_80024768(void *arg0);


extern "C" s32 fn_80024B6C(void *unused, u8 *obj);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

#pragma cplusplus reset
void fn_80024D18(s32 unused, void *arg1);


extern u32 lbl_80367240;
#pragma cplusplus on
#pragma opt_strength_reduction off
extern "C" void fn_80024D74(s32 unused, void *arg1);
#pragma opt_strength_reduction reset
extern "C" void fn_80024DE4(s32 unused, void *arg1);


extern "C" void fn_80025068(void *arg0, void *arg1);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800251EC(s32 unused, void *node);


extern "C" void fn_80025338(void *arg0) {
#pragma cplusplus on
 struct Controller { u32 pad; virtual void v0()=0; virtual void v1()=0; virtual void draw(void*)=0; virtual void v3()=0; virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0; virtual void v8()=0; virtual void v9()=0; virtual void finish(void*)=0; };
 struct Item { virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0; virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0; virtual void draw(void*,void*)=0; };
 extern f32 fn_80009C00(void);
 extern void fn_80009BF4(f32);
 extern void fn_80009B28(void);
 u8 *item;
 s32 i;
 u8 *self=(u8*)arg0;
 f32 saved;
#if TARGET_PC
 fe9_wide_hook(2, self, 0);
#endif
 (*(Controller**)(self+0x3c))->draw(self);
 saved=fn_80009C00();
 for(i=0;i<*(s8*)(self+0x60);++i) {
 item=(u8*)fn_8000B908(self[i+0x40]);
 *(s8*)(item+0x38)=(item==(u8*)fn_8000B908(self[*(s8*)(self+0x62)+0x40]));
 (*(Item**)(item+0x34))->draw(self,item);
 fn_80009BF4(saved);
 }
 if(self[0x61]==0 && *(s8*)(self+0x62)>=0) (*(Controller**)(self+0x3c))->finish(self);
 fn_80009B28();
#pragma cplusplus reset
}

#pragma cplusplus reset
s32 fn_80025440(void) {
    u8 fn_80166D8C(void *);
    extern u8 lbl_80330D68[];

    return fn_80166D8C(lbl_80330D68) ? 0x40 : 0x20;
}

s32 fn_80025478(void) {
    u8 fn_80166D8C(void *);
    extern u8 lbl_80330D68[];

    return fn_80166D8C(lbl_80330D68) ? 0x40 : 0x9;
}

#pragma cplusplus on
extern "C" void fn_800254B0(void *arg0) {
    struct Obj {
        virtual void v0();
    };
    ((Obj *)arg0)->v0();
}
#pragma cplusplus reset
void *fn_800254DC(void) {
extern u8 lbl_80268D90[];
return lbl_80268D90+0x1A;
}

#pragma cplusplus on
extern "C" void fn_800254EC(void *arg0) {
    struct Obj {
        virtual void v0();
        virtual void v1();
    };
    ((Obj *)arg0)->v1();
}
#pragma cplusplus reset
void *fn_80025518(void) {
extern u8 lbl_80268D90[];
return lbl_80268D90+0x1E;
}

void *fn_80025528(void) {
    extern u8 lbl_80268D90[];
    return &lbl_80268D90[0x2E];
}

s32 fn_80025538(void) {
    return 0;
}

s32 fn_80025540(void) {
    return 5;
}

s32 fn_80025548(void) {
    return 0;
}

s32 fn_80025550(void) {
    return 0;
}

s32 fn_80025558(void) {
    return 0;
}

s32 fn_80025560(void) {
    return 0;
}

s32 fn_80025568(void) {
    return 0;
}

s32 fn_80025570(void) {
    return 0;
}

s32 fn_80025578(void) {
    return 0;
}

s32 fn_80025580(void) {
    return 0;
}

s32 fn_80025588(void) {
    return 1;
}

s32 fn_80025590(void) {
    return 0x10;
}

s32 fn_80025598(void) {
    return 0;
}

s32 fn_800255A0(void) {
    return 0x10;
}

s32 fn_800255A8(s32 **arg0, s32 arg1) {
    return (*arg0)[arg1];
}

void fn_800255B8(void) {

}

f32 fn_800255BC(void) {
    extern f32 lbl_80368DC0;
    return lbl_80368DC0;
}

s32 fn_800255C4(void) {
    return 0;
}

s32 fn_800255CC(void) {
    return 0;
}

void fn_800255D4(void) {

}

s32 fn_800255D8(void) {
    return 0;
}

s32 fn_800255E0(void) {
    return 0xC0;
}

void fn_800255E8(void) {

}

s32 fn_800255EC(void) {
    return 0;
}

void *fn_800255F4(void) {
    extern u8 lbl_80268D90[];
    return lbl_80268D90 + 0x61;
}

s32 fn_80025604(void) {
    return 0;
}

s32 fn_8002560C(void) {
    return 0;
}

void *fn_80025614(void) {
    extern u16 lbl_80268D90[];
    return (u8 *)lbl_80268D90 + 0x8D;
}

void fn_80025624(void *arg0, s8 arg1) {
    void PADControlMotor(u8, s32);
    extern u8 lbl_80330708[];
    struct Bits {
        u8 hi : 6;
        u8 mid : 1;
        u8 lo : 1;
    };

    if (((struct Bits *)&lbl_80330708[0x9E])->mid != 1) {
        PADControlMotor(*(u8 *)((u8 *)arg0 + 0x1C), 1);
        *(s8 *)((u8 *)arg0 + 0x20) = arg1;
    }
}

void fn_80025680(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) & ~arg1);
}

void fn_80025690(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) | arg1);
}

void fn_800256A0(void *arg0, s32 arg1) {
    s32 temp_r4;

    temp_r4 = ~(arg1 | arg1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & temp_r4);
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) & temp_r4);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) & temp_r4);
}

void fn_800256CC(void *pad) {
    /* Copy PAD buttons, OR stick/C-stick dir flags past Â±0x23, then apply disable mask. */
    u32 disableMask;
    void *status;
    void *status2;
    void *status3;
    void *status4;
    void *status5;
    void *status6;
    void *status7;
    void *status8;
    void *status9;
    void *status10;

    *(s32 *)((u8 *)pad + 4) = (s32)*(u16 *)(*(void **)pad);
    if ((s8)*((u8 *)*(void **)pad + 2) < -0x23) {
        *(s32 *)((u8 *)pad + 4) = (s32)(*(s32 *)((u8 *)pad + 4) | 0x01000000);
    }
    if ((s8)*((u8 *)*(void **)pad + 2) > 0x23) {
        *(s32 *)((u8 *)pad + 4) = (s32)(*(s32 *)((u8 *)pad + 4) | 0x02000000);
    }
    if ((s8)*((u8 *)*(void **)pad + 3) < -0x23) {
        *(s32 *)((u8 *)pad + 4) = (s32)(*(s32 *)((u8 *)pad + 4) | 0x04000000);
    }
    if ((s8)*((u8 *)*(void **)pad + 3) > 0x23) {
        *(s32 *)((u8 *)pad + 4) = (s32)(*(s32 *)((u8 *)pad + 4) | 0x08000000);
    }
    if ((s8)*((u8 *)*(void **)pad + 4) < -0x23) {
        *(s32 *)((u8 *)pad + 4) = (s32)(*(s32 *)((u8 *)pad + 4) | 0x10000000);
    }
    if ((s8)*((u8 *)*(void **)pad + 4) > 0x23) {
        *(s32 *)((u8 *)pad + 4) = (s32)(*(s32 *)((u8 *)pad + 4) | 0x20000000);
    }
    if ((s8)*((u8 *)*(void **)pad + 5) < -0x23) {
        *(s32 *)((u8 *)pad + 4) = (s32)(*(s32 *)((u8 *)pad + 4) | 0x40000000);
    }
    if ((s8)*((u8 *)*(void **)pad + 5) > 0x23) {
        *(s32 *)((u8 *)pad + 4) = (s32)(*(s32 *)((u8 *)pad + 4) | 0x80000000);
    }
    disableMask = *(u32 *)((u8 *)pad + 0x18);
    if (disableMask != 0) {
        *(s32 *)((u8 *)pad + 4) = (s32)(*(s32 *)((u8 *)pad + 4) & ~disableMask);
        if (*(u32 *)((u8 *)pad + 0x18) & 0x01000000) {
            status2 = *(void **)pad;
            if ((s8)*((u8 *)status2 + 2) < 0) {
                *((u8 *)status2 + 2) = 0U;
            }
        }
        if (*(u32 *)((u8 *)pad + 0x18) & 0x02000000) {
            status3 = *(void **)pad;
            if ((s8)*((u8 *)status3 + 2) > 0) {
                *((u8 *)status3 + 2) = 0U;
            }
        }
        if (*(u32 *)((u8 *)pad + 0x18) & 0x04000000) {
            status4 = *(void **)pad;
            if ((s8)*((u8 *)status4 + 3) < 0) {
                *((u8 *)status4 + 3) = 0U;
            }
        }
        if (*(u32 *)((u8 *)pad + 0x18) & 0x08000000) {
            status5 = *(void **)pad;
            if ((s8)*((u8 *)status5 + 3) > 0) {
                *((u8 *)status5 + 3) = 0U;
            }
        }
        if (*(u32 *)((u8 *)pad + 0x18) & 0x10000000) {
            status6 = *(void **)pad;
            if ((s8)*((u8 *)status6 + 4) < 0) {
                *((u8 *)status6 + 4) = 0U;
            }
        }
        if (*(u32 *)((u8 *)pad + 0x18) & 0x20000000) {
            status7 = *(void **)pad;
            if ((s8)*((u8 *)status7 + 4) > 0) {
                *((u8 *)status7 + 4) = 0U;
            }
        }
        if (*(u32 *)((u8 *)pad + 0x18) & 0x40000000) {
            status8 = *(void **)pad;
            if ((s8)*((u8 *)status8 + 5) < 0) {
                *((u8 *)status8 + 5) = 0U;
            }
        }
        if (*(u32 *)((u8 *)pad + 0x18) & 0x80000000) {
            status9 = *(void **)pad;
            if ((s8)*((u8 *)status9 + 5) > 0) {
                *((u8 *)status9 + 5) = 0U;
            }
        }
        if (*(u32 *)((u8 *)pad + 0x18) & 0x40) {
            status10 = *(void **)pad;
            if ((u8)*((u8 *)status10 + 6) != 0) {
                *((u8 *)status10 + 6) = 0U;
            }
        }
        if (*(u32 *)((u8 *)pad + 0x18) & 0x20) {
            status = *(void **)pad;
            if ((u8)*((u8 *)status + 7) != 0) {
                *((u8 *)status + 7) = 0U;
            }
        }
    }
}

extern u8 lbl_802EF438[144];
void *fn_8002595C(s32 arg0) {
    return (u8 *)lbl_802EF438 + arg0 * 0x24;
}

void fn_80025970(void);


void fn_80025BA0(void);


/* Read a two-unit record from stream: deployment ids become lbl_802B14E4 pointers, then trailing bytes. */
void fn_80025C5C(void *dst, s32 stream);


/* Serialize a unit pair: unit ids then the trailing byte fields. */
void fn_80025DCC(void *pair, s32 stream);


s32 fn_80025F0C(s8 arg0, s8 arg1, s32 arg2);


void fn_80025FA4(void *arg0);


void fn_80025FC8(void);


void fn_80025FF0(void *arg0);


void fn_80026054(s32 arg0);


s32 fn_8002609C(s32 arg0);


void fn_80026130(void);


void fn_80026194(s32 arg0);


void fn_80026204(void);


void fn_8002626C(void);
#pragma use_lmw_stmw on
void fn_8002629C(s32 *ctx, s32 parent);
#pragma use_lmw_stmw reset
extern u8 lbl_802847EC[16];
void fn_80026374(s32 arg0);


void fn_800263A0(void *arg0);


void fn_800264BC(s32 *arg0, s32 arg1);


extern u8 lbl_802847C8[16];
void fn_80026544(s32 arg0);


void fn_80026570(void *arg0);


void fn_8002662C(void);


void fn_8002666C(void *arg0);


void fn_80026678(void *arg0);


void fn_800266E4(s32 arg0);
#pragma opt_common_subs off
void fn_80026724(void *arg0);
#pragma opt_common_subs reset
void fn_80026770(void *arg0,u8 *arg1);


void fn_800267A0(s32 arg0);


void fn_800267F8(s32 arg0);


void fn_80026850(s32 arg0);


s32 fn_800268A8(s32 arg0);


void fn_80026994(void);


s32 fn_800269C0(s32 arg0);


void fn_80026A54(void);


s32 fn_80026A80(s32 arg0);


/* If a living player combatant has weapon-help flagged, open its weapon-kind help; else 0. */
s32 fn_80026AF4(s32 parent);


s32 fn_80026BD0(s32 arg0);


/* If the opponent is a player unit, offer the active combatant's droppable item. */
s32 fn_80026D24(s32 parent);


void fn_80026E2C(s32 arg0);


void fn_80026E88(s32 arg0);


void fn_80026F08(void);


void fn_80026F5C(void *arg0);


void fn_80026FA0(void *arg0);


void fn_80027038(u8 *arg0);
#pragma opt_propagation off
#pragma opt_lifetimes off
s32 fn_800271C8(void *arg0, void *proc);
#pragma opt_lifetimes reset
#pragma opt_propagation reset
void fn_80027F98(void *arg0, u8 arg1);


void fn_8002807C(void *arg0);


void fn_800280C8(void *arg0, s32 arg1, s32 arg2);


void fn_80028160(void *arg0);


void fn_800281D8(void *arg0);


s32 fn_800281F4(void *arg0);


void fn_8002833C(void *arg0, void *arg1);
#pragma peephole off
void fn_800283C8(void **arg0, void *arg1);
#pragma peephole reset
void fn_8002846C(void *arg0);


/* Classify whether a unit can act on the current phase; returns reason code 0-6. */
s32 fn_800284B4(void *unit);
#pragma global_optimizer off
u32 *fn_800285C0(void *arg0);
#pragma scheduling off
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
typedef struct { u8 pad[0xCAC]; u32 flags; } G_80330EAC;
void fn_800285EC(void *p);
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
#pragma scheduling reset
void fn_8002863C(void);


extern u8 lbl_80284668[];
s32 fn_80028640(void);


void fn_80028674(void);


void fn_80028694(void);


void fn_800286C8(void *arg0);
#pragma global_optimizer off
void fn_80028724(void);
#pragma global_optimizer reset
void fn_80028794(void);


void fn_800287E4(void);


void fn_80028824(s32 arg0);


s32 fn_80028854(void);

extern u8 lbl_802EF438[];
#include "common.h"
#include "unit.h"

s32 func_80025338(struct Unit* unit);
#include "global.h"
#include "ef.h"

extern u8 lbl_80330EAC[0x1000];
extern u8 lbl_80268E40[];
extern u16 lbl_80368DA0;
extern u16 lbl_80368DA4;
extern u16 lbl_80368DAC;
extern u16 lbl_80368DA8;
extern u32 lbl_8036C410;
extern u32 lbl_8036C414;
