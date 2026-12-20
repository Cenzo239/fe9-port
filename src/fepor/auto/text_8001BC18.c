// Segment 0x8001bc18-0x8001c284 of fepor unit text_800195BC (tools/carve.py).
/* Functions from 0x800195BC to 0x8001EE58, found by decomp-toolkit. */
#include "common.h"

void *fn_800195BC(void);


void fn_800195CC(void);


void fn_800195D0(void *arg0);


f32 fn_800195EC(void);


void *fn_800195F4(void);
#pragma cplusplus on
extern "C" void fn_80019604(void *arg0);
#pragma cplusplus reset

f32 fn_800197B4(s32 unused, s32 idx);


void *fn_800197F4(void);


f32 fn_80019804(void);


void fn_8001980C(void *arg0);


void *fn_800199E8(void);
#pragma cplusplus on
extern "C" void fn_800199F8(void *arg0);
#pragma cplusplus reset
f32 fn_80019C80(s32 unused, s32 idx);


/* Classify an ID string by prefix (PID_/JID_/IID_/FID_/msg/EID_/AID_/RID_/SID_). */
s32 fn_80019CC0(char *idName);


s32 fn_80019DA8(u8 arg0);


s32 fn_80019DBC(u8 arg0);


void fn_80019DD0(void);


s32 fn_80019DF0(u8 arg0);


void fn_80019E04(void);
#pragma dont_inline on
s32 fn_80019E24(s32 arg0);
#pragma dont_inline reset

void fn_80019E48(void);


s32 fn_80019E68(s32 arg0);


void fn_80019E8C(s8 *);


s32 fn_80019EAC(s32 arg0);


s32 fn_80019ED0(s32 arg0);


void *fn_80019F04(int arg0);


void *fn_80019F3C(void *arg0, s16 arg1);


void fn_80019FC4(void);


void fn_8001A5D0(void *arg0);
#pragma use_lmw_stmw on
void fn_8001A5E4(void);
#pragma use_lmw_stmw reset
void fn_8001AC18(void);
#pragma global_optimizer off
void fn_8001B134(const char *);
#pragma scheduling off
#pragma global_optimizer off
f32 fn_8001B84C(u8 **arg0);
#pragma global_optimizer reset
#pragma scheduling reset
u32 fn_8001B894(u8 **arg0);
#pragma global_optimizer reset
#pragma scheduling reset
#pragma global_optimizer off
#pragma scheduling off
u32 fn_8001B8E0(u8 **arg0);
#pragma global_optimizer reset
#pragma scheduling reset
#pragma peephole off
u16 fn_8001B91C(u8 **arg0);
#pragma peephole on
u8 fn_8001B940(u8 **arg0);


s32 fn_8001B954(s32 *arg0);


s32 fn_8001B95C(void *arg0);


extern u8 lbl_802842A4[];
void *fn_8001B964(void *arg0, s16 arg1);


void fn_8001B9DC(void *arg0);


u32 fn_8001B9F4(void *arg0);


s32 *fn_8001BC18(void *arg0) {
    s32 *fn_800C29D0(void *, s32);
    extern u8 lbl_803206EC[];
    extern s32 lbl_80368D30;
    s32 sp8;
    s32 mask;

    mask = *((u8 *)arg0 + 5) & 0x3F;
    if (mask == 0) {
#if TARGET_PC
        /* the original returns its own stack slot (sp+8), a copy of the RGBA constant that
           the caller reads at once; on the host that slot is dead by then -> a static copy */
        static s32 dflt;
        dflt = lbl_80368D30;
        return &dflt;
#else
        sp8 = lbl_80368D30;
        return &sp8;
#endif
    }
    return fn_800C29D0(lbl_803206EC, mask);
}

extern u8 lbl_80268330;
#pragma use_lmw_stmw on
void fn_8001BC5C(void *arg0, u8 a, u8 b, u8 c, u8 d) {
    s32 fn_800C29E8(u8 *, s32, void *);
    s32 fn_800C3260(u8 *);
    extern u8 lbl_803206EC[];
    extern u32 lbl_8036C408;
    u32 sp8;

    if (!(((u8 *)arg0)[5] & 0x3F)) {
        ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C3260(lbl_803206EC) & 0x3F));
    }
    sp8 = lbl_8036C408;
    ((u8 *)&sp8)[0] = a;
    ((u8 *)&sp8)[1] = b;
    ((u8 *)&sp8)[2] = c;
    ((u8 *)&sp8)[3] = d;
    ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C29E8(lbl_803206EC, ((u8 *)arg0)[5] & 0x3F, &sp8) & 0x3F));
}
#pragma use_lmw_stmw reset
void fn_8001BCF4(void *arg0) {
    s32 fn_800C2EF8(u8 *, s32, u8 *);
    extern u8 lbl_803206EC[];
    extern u8 lbl_80268820[];
    u8 mask = ((u8 *)arg0)[5] & 0x3F;
    if (mask) {
        ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C2EF8(lbl_803206EC, mask, lbl_80268820 + 0x3B) & 0x3F));
    }
}

void fn_8001BD4C(void *arg0, s32 arg1) {
    s32 fn_800C2EF8(u8 *, s32, s32);
    s32 fn_800C3260(u8 *);
    extern u8 lbl_803206EC[];
    if (!(((u8 *)arg0)[5] & 0x3F)) {
        ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C3260(lbl_803206EC) & 0x3F));
    }
    ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C2EF8(lbl_803206EC, ((u8 *)arg0)[5] & 0x3F, arg1) & 0x3F));
}

void fn_8001BDC8(void *arg0, s32 arg1) {
    s32 fn_800C2AE0(u8 *, s32, s32);
    s32 fn_800C3260(u8 *);
    extern u8 lbl_803206EC[];
    if (!(((u8 *)arg0)[5] & 0x3F)) {
        ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C3260(lbl_803206EC) & 0x3F));
    }
    ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C2AE0(lbl_803206EC, ((u8 *)arg0)[5] & 0x3F, arg1) & 0x3F));
}

void fn_8001BE44(void *arg0, s32 arg1) {
    s32 fn_800C2BBC(u8 *, s32, s32);
    s32 fn_800C3260(u8 *);
    extern u8 lbl_803206EC[];
    if (!(((u8 *)arg0)[5] & 0x3F)) {
        ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C3260(lbl_803206EC) & 0x3F));
    }
    ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C2BBC(lbl_803206EC, ((u8 *)arg0)[5] & 0x3F, arg1) & 0x3F));
}

void fn_8001BEC0(void *arg0, s32 arg1) {
    s32 fn_800C2C98(u8 *, s32, s32);
    s32 fn_800C3260(u8 *);
    extern u8 lbl_803206EC[];
    if (!(((u8 *)arg0)[5] & 0x3F)) {
        ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C3260(lbl_803206EC) & 0x3F));
    }
    ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C2C98(lbl_803206EC, ((u8 *)arg0)[5] & 0x3F, arg1) & 0x3F));
}

void fn_8001BF3C(void *arg0, s32 arg1) {
    s32 fn_800C2D74(u8 *, s32, s32);
    s32 fn_800C3260(u8 *);
    extern u8 lbl_803206EC[];
    if (!(((u8 *)arg0)[5] & 0x3F)) {
        ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C3260(lbl_803206EC) & 0x3F));
    }
    ((u8 *)arg0)[5] = (u8)((((u8 *)arg0)[5] & ~0x3F) | (fn_800C2D74(lbl_803206EC, ((u8 *)arg0)[5] & 0x3F, arg1) & 0x3F));
}

s8 fn_8001BFB8(u8 *arg0) {
    s32 fn_800C2ACC(void *, s32);
    extern u8 lbl_803206EC[];
    s32 result;
    s32 mask;

    mask = arg0[5] & 0x3F;
    if (mask == 0) {
        result = 0;
    } else {
        result = (s8)fn_800C2ACC(lbl_803206EC, mask);
    }
    return (s8)result;
}

s8 fn_8001BFFC(u8 *arg0) {
    s32 fn_800C2BA8(void *, s32);
    extern u8 lbl_803206EC[];
    s32 result;
    s32 mask;

    mask = arg0[5] & 0x3F;
    if (mask == 0) {
        result = 0;
    } else {
        result = (s8)fn_800C2BA8(lbl_803206EC, mask);
    }
    return (s8)result;
}

s8 fn_8001C040(u8 *arg0) {
    s32 fn_800C2C84(void *, s32);
    extern u8 lbl_803206EC[];
    s32 result;
    s32 mask;

    mask = arg0[5] & 0x3F;
    if (mask == 0) {
        result = 0;
    } else {
        result = (s8)fn_800C2C84(lbl_803206EC, mask);
    }
    return (s8)result;
}

s8 fn_8001C084(u8 *arg0) {
    s32 fn_800C2D60(void *, s32);
    extern u8 lbl_803206EC[];
    s32 result;
    s32 mask;

    mask = arg0[5] & 0x3F;
    if (mask == 0) {
        result = 0;
    } else {
        result = (s8)fn_800C2D60(lbl_803206EC, mask);
    }
    return (s8)result;
}

extern u8 lbl_80367220;
extern s32 lbl_80367228;
extern s32 lbl_8036722C;
s32 fn_8001C0C8(u8 *arg0)
{
    extern u8 lbl_80367220;
    extern s32 lbl_8036722C;
    extern s32 lbl_80367228;

    void *temp_r7;
    unsigned long long *p;
    u8 other;

    if ((s8)lbl_80367220 == 0) {
        lbl_8036722C = 0;
        lbl_80367228 = 0;
        lbl_80367220 = 1;
    }

    temp_r7 = *(void **)arg0;
    if (temp_r7 != NULL) {
        p = (unsigned long long *)((u8 *)temp_r7 + 0x38);
    } else {
        p = (unsigned long long *)&lbl_80367228;
    }

    if ((*p & 0x318ULL) != 0) {
        return 0;
    }

    if (temp_r7 != NULL) {
        other = *((u8 *)temp_r7 + 0x18);
    } else {
        other = 0;
    }

    if (arg0[4] == other) {
        return 0;
    }
    return 1;
}

void fn_8001C15C(void *arg0, void *arg1) {
    void fn_800C3220(void *, s32);
    u16 fn_8017A9B0(void *);
    s32 fn_80019E24(s32);
    extern u8 lbl_803206EC[];
    typedef struct {
        u8 pad : 1;
        u8 flag : 1;
        u8 rest : 6;
    } Bit6;
    Bit6 *bf;
    s32 mask;
    u16 temp;

    temp = fn_8017A9B0(arg1);
    if (temp == 0) {
        *(s32 *)((u8 *)arg1 + 4) = *(s32 *)((u8 *)arg1 + 4) + 2;
        bf = (Bit6 *)((u8 *)arg0 + 5);
        bf->rest = 0;
        *(s32 *)arg0 = 0;
        *((u8 *)arg0 + 4) = 0;
        bf->pad = 0;
        bf->flag = 0;
        mask = *((u8 *)arg0 + 5) & 0x3F;
        if (mask != 0) {
            fn_800C3220(lbl_803206EC, mask);
            bf->rest = 0;
        }
    } else {
        *(s32 *)arg0 = fn_80019E24(temp);
#if TARGET_PC
        /* item slot +4 uses (u8), +5 flags / forge index (u8): the stream holds them as one
           big-endian u16; stored byte-wise so the u8 views see the console layout */
        {
            u16 v = fn_8017A9B0(arg1);
            ((u8 *)arg0)[4] = (u8)(v >> 8);
            ((u8 *)arg0)[5] = (u8)v;
        }
#else
        *((u16 *)arg0 + 2) = fn_8017A9B0(arg1);
#endif
    }
}

void fn_8001C21C(void *arg0, s32 arg1) {
    M2C_UNK fn_8017A574(s32, M2C_UNK);
    M2C_UNK fn_8017A5C4(s32, u16);
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0);
    if (temp_r3 == NULL) {
        fn_8017A574(arg1, 0);
        return;
    }
    fn_8017A5C4(arg1, M2C_FIELD(temp_r3, u16 *, 0xE));
#if TARGET_PC
    fn_8017A5C4(arg1, (u16)(((u8 *)arg0)[4] << 8 | ((u8 *)arg0)[5]));   /* see fn_8001C15C */
#else
    fn_8017A5C4(arg1, M2C_FIELD(arg0, u16 *, 4));
#endif
}

extern f32 lbl_80368D5C;
extern f32 lbl_80368D60;
extern f64 lbl_80368D68;
extern f64 lbl_80368D70;
double fabs(double);
#pragma scheduling on
s32 fn_8001C284(void *arg0, u8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5);
#pragma scheduling reset
void *fn_8001C4FC(void *dstItem, void *srcItem);


void *fn_8001C5F8(void *arg0, s16 arg1);


void *fn_8001C690(void *arg0, void *arg1);


void *fn_8001C76C(void *arg0);


void fn_8001C7F0(void *unused, void *arg1, void *arg2);


s32 fn_8001C878(void *unused, void *arg1, void *arg2);


u32 fn_8001C914(void *arg0, void *arg1);


u32 fn_8001C9BC(void *arg0);


s32 fn_8001CA2C(void *arg0);


void *fn_8001CB64(void *arg0);
#pragma peephole off
#pragma scheduling off
s32 fn_8001CBA0(u8 *arg0);
#pragma peephole reset
#pragma scheduling reset
void fn_8001CC48(u8 *dst, u8 *src);


/* Returns the next weapon-rank exp threshold above the current value (EâDâCâBâAâS). */
s32 fn_8001CCE4(u8 exp);


void *fn_8001CDE4(u8 arg0);


s32 fn_8001CE78(void *arg0);
#pragma peephole off
u32 fn_8001CFA8(u8 arg0);
#pragma peephole reset
void fn_8001D018(s32 arg0, s32 arg1);


void fn_8001D044(s32 arg0, s32 arg1);


void *fn_8001D070(u8 *p, u8 mode);


u16 fn_8001D2A4(void* arg0);


void *fn_8001D2C8(void *arg0);


u8 fn_8001D37C(void *arg0);


u8 fn_8001D3FC(void *arg0);


u8 fn_8001D47C(void *arg0);


u8 fn_8001D500(void *arg0);


void fn_8001D580(void *arg0);


s32 fn_8001D5F4(void *arg0, u8 arg1);


s32 fn_8001D684(void *item);


s32 fn_8001D780(void *arg0, void *arg1);


s32 fn_8001D818(void *arg0, void *arg1);


char *fn_8001D8A8(u16 *flags);


/* OR one map-move SFX category bit into *flags from the category name (mage, fly, â¦). */
void fn_8001DA94(u16 *flags, char *name);


u8 fn_8001DD04(void *);


u8 fn_8001DD54(void *arg0, s32 arg1);


u8 fn_8001DDB4(void *arg0);


u8 fn_8001DDBC(void *arg0);


s32 fn_8001DDC4(u8 arg0);


u8 fn_8001DDE8(void *arg0);


void fn_8001DE1C(u8 *obj, char *name);


/* Returns the display name for weapon type kind (0â11); kind 7 picks an alternate if flag != 0. */
char *fn_8001E4D0(u8 kind, u8 flag);


char *fn_8001E5D0(u8 arg0, u8 arg1);


void fn_8001E71C(u8 *arg0);


/* Map a special item IID string to its ItemData kind (0x81â0x87), or 0xC for normal items. */
s32 fn_8001E7C0(char *iid);


s32 fn_8001EB44(const char *arg0);


void *fn_8001ED1C(void *arg0);


s32 fn_8001ED58(void *arg0);


void fn_8001EDA0(u8 *arg0);


void fn_8001EDB8(u8 *out, void *key);


extern void *lbl_80367204;
extern s32 lbl_80367208;
#include "common.h"
extern void *lbl_80367204;
extern s32 lbl_80367208;
#include "common.h"
extern void *lbl_80367240;
extern f64 lbl_80368C98;
extern f64 lbl_80368D18;
extern f32 lbl_80368C88;
extern f32 lbl_80368C8C;
extern f32 lbl_80368CA4;
extern f32 lbl_80368CE4;
extern f32 lbl_80368D08;
extern f32 lbl_80368D0C;
extern f32 lbl_80368D10;
#include "common.h"
#include "global.h"
#include "m2c_macros.h"
extern u16 lbl_803206EC;
s32 fn_800C3260(u16 *);
s32 fn_800C2D74(u16 *, s32, s32);
