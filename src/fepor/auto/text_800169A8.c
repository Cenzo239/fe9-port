// Segment 0x800169a8-0x80016de0 of fepor unit text_800119C0 (tools/carve.py).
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

u8 fn_80014E70(void);


void fn_80014E78(void);


extern u8 lbl_803671B8;
extern s32 lbl_803671B4;
void fn_80014EA8(void);
#pragma optimization_level 3
s32 fn_80014EDC(u32 arg0);
#pragma optimization_level reset
void fn_80014F30(void *arg0, s32 arg1);


void fn_80014F94(void *arg0, s32 arg1);


void *fn_80014FF8(void *ctrl);


/* True if this unit-list command can run: phase 0, and the allegiance list is large enough. */
s32 fn_8001512C(u8 *cmd);


void fn_8001520C(void *arg0, u8 arg1);


/* Walk a unit list and grant support points to same-faction partners under the rank cap. */
void fn_80015234(void **listHead);


void fn_800152F8(s8 arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5, s8 arg6, s8 arg7, void *arg_sp8);
#pragma global_optimizer off
/* Clear an 8-byte allegiance mask, then set bits by mode vs the current phase allegiance (0=self, 1=hostile/rel==1, 2=non-hostile, 3=0-3, 4=0+5, 5=all). */
void fn_80015320(u8 mode, u8 *mask);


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


void *fn_800169A8(void *arg0, s16 arg1)
{
    void fn_800C428C(void *);
    void __destroy_arr(void *, void (*)(void), s32, s32);
    void fn_8001C5F8(void);

    if (arg0 != NULL) {
        if (arg0 == NULL) {
            goto after;
        }
        if (arg0 == NULL) {
            goto after;
        }
        if (arg0 == NULL) {
            goto after;
        }
        if (arg0 == NULL) {
            goto after;
        }
        if (arg0 == NULL) {
            goto after;
        }
        if (arg0 == NULL) {
            goto after;
        }
        __destroy_arr((u8 *)arg0 + 0x1EC, fn_8001C5F8, 8, 4);
        __destroy_arr((u8 *)arg0 + 0x1CC, fn_8001C5F8, 8, 4);
    after:
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

#pragma opt_lifetimes off
void fn_80016A3C(s32 arg0) {
    extern u8 lbl_802B14E4[];
    void fn_8003CA94(void *, s32);
    s32 i;
    for (i = 0; i < 0x9F; i++) {
        fn_8003CA94(&lbl_802B14E4[i * 0x280], arg0);
    }
}
#pragma opt_lifetimes on
s32 fn_80016A9C(s32 arg0) {
    s32 fn_80037710(s32);
    extern u32 lbl_802CA264[];
    u32 v;

    v = lbl_802CA264[arg0 * 3];
    if (v != 0U) {
        return fn_80037710(v);
    }
    return 0;
}

void fn_80016ADC(void) {
    void fn_80015320(s32, u8 *);
    void fn_8004DF04(void);
    void fn_8004E178(u8 *);
    extern u8 lbl_802B14E4[];
#if TARGET_PC
    u8 sp8[8];   /* host: fn_80015320 clears 8 bytes (the console frame had room; here it hit saved registers) */
#else
    u8 sp8[4];
#endif
    u8 *pBase;
    s32 i;
    u8 *entry;
    u8 *sub;

    fn_8004DF04();
    fn_80015320(3, sp8);
    pBase = lbl_802B14E4;
    i = 1;
    do {
        if ((u8)i != 0) {
            entry = pBase + ((u8)i - 1) * 0x280;
        } else {
            entry = NULL;
        }
        if (*(u32 *)(entry + 0x188) != 0U) {
            sub = *(u8 **)(entry + 0x190);
            if (sp8[sub[8]] != 0) {
                fn_8004E178(entry);
            }
        }
        i += 1;
    } while (i <= 0x9F);
}

void *fn_80016B7C(u32 arg0) {
    extern u8 lbl_802B14E4[];
    u8 *p;
    s32 i;
    u32 v;

    if (arg0 == 0U) {
        return NULL;
    }
    p = lbl_802B14E4;
    for (i = 0; i < 0x9F; i++) {
        v = *(u32 *)(p + 0x188);
        if (v != 0U && v == arg0) {
            return &lbl_802B14E4[i * 0x280];
        }
        p += 0x280;
    }
    return NULL;
}

void *fn_80016BDC(const char *name) {
    u32 fn_8000D354(const char *);
    extern u8 lbl_802B14E4[];
    u8 *p;
    s32 i;
    u32 id;
    u32 v;

    id = fn_8000D354(name);
    if (id == 0U) {
        return NULL;
    }
    p = lbl_802B14E4;
    for (i = 0; i < 0x9F; i++) {
        v = *(u32 *)(p + 0x188);
        if (v != 0U && v == id) {
            return &lbl_802B14E4[i * 0x280];
        }
        p += 0x280;
    }
    return NULL;
}

#pragma optimization_level 3
void fn_80016C58(void) {
    void fn_8003D68C(void *, s32);
    void fn_800156A0(void *, void *);
    void fn_8003B6F0(void *, s32);
    void fn_80015718(void *, void *);
    void fn_8003816C(void *, s8, s8);
    void fn_8001594C(void *, s8);
    extern u8 lbl_802CA264[];
    extern u8 lbl_802B14E4[];
    void *unit;
    void *list4;
    s32 i;
    s32 j;
    s32 alleg;

    {
        void *cur;
        cur = *(void **)(lbl_802CA264 + 4);
        while (cur != NULL) {
            unit = *(void **)((u8 *)cur + 0x180);
            fn_8003D68C(cur, 5);
            cur = unit;
        }
    }

    i = 0;
    unit = lbl_802B14E4;
    list4 = lbl_802CA264 + 0x30;
    do {
        if (*(u32 *)((u8 *)unit + 0x188) != 0) {
            alleg = (*(u8 **)((u8 *)unit + 0x190))[8];
            if (alleg != 0) {
                if (alleg < 0) {
                } else if (alleg < 4) {
                    fn_800156A0(lbl_802CA264 + alleg * 0xC, unit);
                    fn_8003B6F0(unit, -1);
                    fn_80015718(list4, unit);
                }
            }
        }
        i += 1;
        unit = (u8 *)unit + 0x280;
    } while (i < 0x9F);

    j = 0;
    {
        void *cur;
        cur = *(void **)(lbl_802CA264 + 0x3C);
        while (cur != NULL) {
            unit = *(void **)((u8 *)cur + 0x184);
            fn_8003816C(cur, (s8)((j % 16) * 4 + 1), (s8)((j / 16) * 4 + 0x41));
            cur = unit;
            j += 1;
        }
    }

    fn_8001594C(lbl_802CA264, 0);
    fn_8001594C(lbl_802CA264 + 0xC, 1);
    fn_8001594C(lbl_802CA264 + 0x18, 2);
    fn_8001594C(lbl_802CA264 + 0x24, 3);
}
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
