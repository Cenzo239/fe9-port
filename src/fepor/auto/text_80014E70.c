// Segment 0x80014e70-0x80015574 of fepor unit text_800119C0 (tools/carve.py).
/* Functions from 0x800119C0 to 0x80016EE8, found by decomp-toolkit. */
#include "common.h"

u16 *fn_800119C0(void);


s32 fn_800119D0(void);


s32 fn_800119D8(void);


void *fn_800119E0(void *arg0, s16 arg1);


void fn_80011A5C(void *arg0);


void fn_80011D20(void);


void fn_80011EDC(void *arg0);
#pragma global_optimizer off
#pragma scheduling off
void fn_80013778(void *arg0, u8 *arg1);
#pragma scheduling reset
#pragma global_optimizer on
void fn_80013864(void);


void fn_80013874(void *arg0);


s32 fn_80013880(void);


s32 fn_800138BC(void *arg0);


u32 fn_800138F4(void);
#pragma dont_inline on
#pragma scheduling off
void fn_80013A6C(s32 arg0);
#pragma scheduling reset
s32 fn_80013A90(void *arg0);
#pragma global_optimizer off
s32 fn_80013AE8(void *arg0, void *arg1, u8 arg2);
#pragma global_optimizer on
u32 fn_80013B60(void *arg0);


void fn_80013BD4(void);


s32 fn_80013C78(char *name);


s32 fn_80013D4C(void);


s32 fn_80013E24(s32 arg0);


void fn_80013F48(void *arg0);


s32 fn_80013F6C(void *arg0, s32 arg1);


s32 fn_80014000(s32 arg0, s32 arg1);


void fn_800140B4(void *arg0, u8 arg1);


void fn_800142B0(s32 arg0);


s32 fn_800142B8(void);


void fn_800142C0(s32 *arg0, s16 *arg1);


s32 fn_800142D4(s32 arg0);


void fn_800142E4(void);


s32 fn_80014310(void *arg0);


s32 fn_8001434C(void *arg0);


s32 fn_80014398(void *arg0);


s32 fn_80014400(void *arg0);


s32 fn_80014468(void *arg0);


s32 fn_800144D0(void *arg0);


s32 fn_8001451C(void *arg0);


s32 fn_80014558(void *arg0);


s32 fn_80014594(void *arg0);


s32 fn_800145E0(void *arg0);


s32 fn_8001462C(void *arg0);


s32 fn_80014690(void *arg0);


extern s32 fn_8006785C(s16, s32, void *);
s32 fn_800146E8(void *arg0);


s32 fn_8001473C(void *arg0);


void fn_80014790(void);
#pragma global_optimizer off
void main(void);

u8 fn_80014E70(void) {
    extern u8 lbl_803671B8;
    return lbl_803671B8;
}

void fn_80014E78(void) {
    extern u8 lbl_803671B8;
    extern void OSYieldThread(void);
    while (lbl_803671B8 == 0) {
        OSYieldThread();
    }
}

extern u8 lbl_803671B8;
extern s32 lbl_803671B4;
void fn_80014EA8(void) {
    fn_80146F0C();
    lbl_803671B8 = 1;
    while (1) {
        OSSuspendThread(lbl_803671B4);
        fn_80146D44();
        OSResumeThread(lbl_803671B4);
        VIWaitForRetrace();
    }
}

#pragma optimization_level 3
s32 fn_80014EDC(u32 arg0) {
    u32 fn_8000D354(void *);
    void *fn_8000E0E4(void *);
    extern void *lbl_80367210;
    s32 var_r31;

    arg0 = (u32)((u8 *)lbl_80367210 + ((arg0 & 0xFF) << 2));
    var_r31 = *(s32 *)((u8 *)arg0 + 4);
    if (fn_8000D354((void *)var_r31) != 0U) {
        var_r31 = (s32)fn_8000E0E4((void *)var_r31);
    }
    return var_r31;
}
#pragma optimization_level reset
void fn_80014F30(void *arg0, s32 arg1) {
    s8 fn_8017A9DC(s32);
    M2C_FIELD(arg0, s8 *, 0) = fn_8017A9DC(arg1);
    M2C_FIELD(arg0, s8 *, 1) = fn_8017A9DC(arg1);
    M2C_FIELD(arg0, s8 *, 2) = fn_8017A9DC(arg1);
    M2C_FIELD(arg0, s8 *, 3) = fn_8017A9DC(arg1);
}

void fn_80014F94(void *arg0, s32 arg1) {
    M2C_UNK fn_8017A5EC(s32, u8);
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 1));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 2));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 3));
}

void *fn_80014FF8(void *ctrl) {
    /* Select an MM_* message tag from two control bytes and expand it via fn_8000E0E4. */
    void *fn_8000E0E4(void *);
    extern u8 lbl_80268018[];
    u8 variant;
    u8 kind;
    u8 useAlt;
    void *tag;

    variant = *(u8 *)((u8 *)ctrl + 1);
    switch ((s32) variant) {
    case 0:
        useAlt = 1;
        break;
    case 3:
        useAlt = 0;
        break;
    default:
        return &lbl_80268018[0x1D];
    }
    kind = *(u8 *)ctrl;
    switch ((s32) kind) {
    case 0:
        if (useAlt != 0) {
            tag = &lbl_80268018[0x1D];
        } else {
            tag = &lbl_80268018[0x22];
        }
        return fn_8000E0E4(tag);
    case 1:
        if (useAlt != 0) {
            tag = &lbl_80268018[0x28];
        } else {
            tag = &lbl_80268018[0x2E];
        }
        return fn_8000E0E4(tag);
    case 2:
        if (useAlt != 0) {
            tag = &lbl_80268018[0x34];
        } else {
            tag = &lbl_80268018[0x3A];
        }
        return fn_8000E0E4(tag);
    case 3:
        if (useAlt != 0) {
            tag = &lbl_80268018[0x40];
        } else {
            tag = &lbl_80268018[0x46];
        }
        return fn_8000E0E4(tag);
    case 4:
        if (useAlt != 0) {
            tag = &lbl_80268018[0x4C];
        } else {
            tag = &lbl_80268018[0x52];
        }
        return fn_8000E0E4(tag);
    default:
        return &lbl_80268018[0x1D];
    }
}

/* True if this unit-list command can run: phase 0, and the allegiance list is large enough. */
s32 fn_8001512C(u8 *cmd) {
    u8 fn_8014D8BC(void *);
    extern u8 lbl_80330708[];
    extern u32 lbl_802CA264[];
    s32 count;
    void *node;
    s32 kind;

    if ((u8)fn_8014D8BC(lbl_80330708) == 0) {
        return 0;
    }
    kind = cmd[1];
    switch (kind) {
    case 0:
        count = 0;
        node = (void *)lbl_802CA264[kind * 3];
        while (node != NULL) {
            node = *(void **)((u8 *)node + 0x184);
            count += 1;
        }
        return count > 1;
    case 3:
        count = 0;
        node = (void *)lbl_802CA264[kind * 3];
        while (node != NULL) {
            node = *(void **)((u8 *)node + 0x184);
            count += 1;
        }
        return count > 0;
    default:
        return 0;
    }
}

void fn_8001520C(void *arg0, u8 arg1) {
    M2C_FIELD(arg0, u8 *, 1) = arg1;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (arg1 == 3);
    M2C_FIELD(arg0, s8 *, 2) = -1;
    M2C_FIELD(arg0, s8 *, 3) = -1;
}

/* Walk a unit list and grant support points to same-faction partners under the rank cap. */
void fn_80015234(void **listHead) {
    void fn_80036998(void *, s32);
    s32 fn_80036A24(void *);
    void *fn_80036FD0(void *, s32);
    u8 fn_8003701C(void *);
    void *partner;
    void *unit;
    s32 i;

    unit = *listHead;
    while (unit != NULL) {
        if (*(u32 *)((u8 *)unit + 0x188) != 0) {
            for (i = 0; i < (s32)fn_8003701C(unit); i++) {
                partner = fn_80036FD0(unit, i);
                if (partner != NULL &&
                    *(u32 *)((u8 *)partner + 0x190) == *(u32 *)((u8 *)unit + 0x190) &&
                    fn_80036A24(unit) < 5 &&
                    fn_80036A24(partner) < 5) {
                    fn_80036998(unit, i);
                }
            }
        }
        unit = *(void **)((u8 *)unit + 0x184);
    }
}

void fn_800152F8(s8 arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5, s8 arg6, s8 arg7, void *arg_sp8) {
    M2C_FIELD(arg_sp8, s8 *, 0) = arg0;
    M2C_FIELD(arg_sp8, s8 *, 1) = arg1;
    M2C_FIELD(arg_sp8, s8 *, 2) = arg2;
    M2C_FIELD(arg_sp8, s8 *, 3) = arg3;
    M2C_FIELD(arg_sp8, s8 *, 4) = arg4;
    M2C_FIELD(arg_sp8, s8 *, 5) = arg5;
    M2C_FIELD(arg_sp8, s8 *, 6) = arg6;
    M2C_FIELD(arg_sp8, s8 *, 7) = arg7;
}

#pragma global_optimizer off
/* Clear an 8-byte allegiance mask, then set bits by mode vs the current phase allegiance (0=self, 1=hostile/rel==1, 2=non-hostile, 3=0-3, 4=0+5, 5=all). */
void fn_80015320(u8 mode, u8 *mask) {
    extern u8 lbl_80330708[];
    u8 zero;
    u8 phaseAllegiance;
    u8 rel2;
    u8 rel3;
    u8 *p;

    zero = 0;
    p = mask;
    *p++ = zero;
    *p++ = zero;
    *p++ = zero;
    *p++ = zero;
    *p++ = zero;
    *p++ = zero;
    *p++ = zero;
    *p = zero;
    phaseAllegiance = lbl_80330708[0x11];
    switch (mode) {
    case 0:
        mask[phaseAllegiance] = 1;
        return;
    case 1:
        if (phaseAllegiance == 0) {
            zero = zero;
            goto case1_after;
        }
        if (phaseAllegiance == 1) {
            zero = 1;
            goto case1_after;
        }
        zero = 2;
    case1_after:
        if ((u8)zero == 1) {
            mask[0] = 1;
        }
        if ((u32)(((u32)(1 - phaseAllegiance) | (u32)(phaseAllegiance - 1)) >> 31) == 1) {
            mask[1] = 1;
        }
        if (phaseAllegiance == 2) {
            rel2 = 0;
        } else if (phaseAllegiance == 1) {
            rel2 = 1;
        } else {
            rel2 = 2;
        }
        if ((u8)rel2 == 1) {
            mask[2] = 1;
        }
        if (phaseAllegiance == 3) {
            rel3 = 0;
        } else if (phaseAllegiance == 1) {
            rel3 = 1;
        } else {
            rel3 = 2;
        }
        if ((u8)rel3 == 1) {
            mask[3] = 1;
        }
        return;
    case 2:
        if (phaseAllegiance == 0) {
            zero = zero;
            goto case2_after;
        }
        if (phaseAllegiance == 1) {
            zero = 1;
            goto case2_after;
        }
        zero = 2;
    case2_after:
        if ((u8)zero != 1) {
            mask[0] = 1;
        }
        if ((u32)(((u32)(1 - phaseAllegiance) | (u32)(phaseAllegiance - 1)) >> 31) != 1) {
            mask[1] = 1;
        }
        if (phaseAllegiance == 2) {
            rel2 = 0;
        } else if (phaseAllegiance == 1) {
            rel2 = 1;
        } else {
            rel2 = 2;
        }
        if ((u8)rel2 != 1) {
            mask[2] = 1;
        }
        if (phaseAllegiance == 3) {
            rel3 = 0;
        } else if (phaseAllegiance == 1) {
            rel3 = 1;
        } else {
            rel3 = 2;
        }
        if ((u8)rel3 != 1) {
            mask[3] = 1;
        }
        return;
    case 3:
        mask[0] = 1;
        mask[1] = 1;
        mask[2] = 1;
        mask[3] = 1;
        return;
    case 4:
        mask[0] = 1;
        mask[5] = 1;
        return;
    case 5:
        mask[0] = 1;
        mask[1] = 1;
        mask[2] = 1;
        mask[3] = 1;
        mask[4] = 1;
        mask[5] = 1;
        mask[6] = 1;
        mask[7] = 1;
        return;
    }
}

char *fn_80015574(s32 arg0);
#pragma global_optimizer reset
s32 fn_80015610(void *arg0, void *arg1);


s32 fn_80015648(u8 arg0, u8 arg1);


s32 fn_80015680(void **arg0);


void fn_800156A0(void *arg0, void *arg1);


void fn_80015718(void *arg0, void *arg1);
#pragma optimization_level 3
void fn_800157DC(void *arg0, void *arg1);
#pragma optimization_level reset
void fn_800158A0(void *arg0);


void fn_8001594C(void *arg0, s8 arg1);


void fn_80015960(s32 arg0);


void fn_8001598C(void);


/* Tick E_DispLoadWhole: clear when all units' display resources are ready, or after timeout. */
void fn_80015A2C(void *proc);


void fn_80015B00(void *arg0);


void fn_80015C18(void);


void fn_80015CBC(void);


void fn_80015D54(void);


void fn_80015DEC(void);


/* Draw map units (shadows/models/icons) for allegiances 0-3 unless suppressed by game flags. */
void fn_80015ED4(void);


void fn_80015FA4(void);


void fn_800160D4(void);


void fn_80016180(void);


void fn_8001621C(void);


void fn_800162B8(void);


void fn_80016358(void);


void fn_800163F8(void);


void fn_80016498(void);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_80016538(void);
#pragma global_optimizer on
#pragma use_lmw_stmw off
void fn_80016628(s32 arg0);
#pragma use_lmw_stmw reset
void fn_800167E4(void *arg0);


void *fn_800169A8(void *arg0, s16 arg1);
#pragma opt_lifetimes off
void fn_80016A3C(s32 arg0);
#pragma opt_lifetimes on
s32 fn_80016A9C(s32 arg0);


void fn_80016ADC(void);


void *fn_80016B7C(u32 arg0);


void *fn_80016BDC(const char *name);
#pragma optimization_level 3
void fn_80016C58(void);
#pragma optimization_level reset
void fn_80016DE0(void);
#pragma dont_inline on
#pragma global_optimizer off
#include "common.h"
#include "common.h"

extern void* lbl_80367190;
extern u16 lbl_80367196;
extern s32 lbl_803671A8;
#include "common.h"
extern u32 lbl_802CA264[];
extern u32 lbl_80330708[];
#include "global.h"
#include "common.h"
extern s32 lbl_80367184;
extern s32 lbl_8036718C;
extern void *lbl_80367180;
extern s32 lbl_803671A4;
extern s32 lbl_80367198;
