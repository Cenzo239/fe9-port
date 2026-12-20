// Cut from fepor-decomp unit auto__text_800195BC.c (tools/cut_fepor.py).
/* Functions from 0x800195BC to 0x8001EE58, found by decomp-toolkit. */
#include "common.h"

static inline u32 Bin_ReadU32In(u8 **cursor) {
    u8 *p = *cursor;
    u32 b2, b1, b0, b3, value;
    if (!p) return 0;
    b2 = p[2]; b1 = p[1]; b0 = p[0]; b3 = p[3];
    value = (b0 << 24) + (b1 << 16) + (b2 << 8) + b3;
    *cursor = p + 4;
    return value;
}

static inline void Status_ReadName(void *status, u8 **cursor) {
    void fn_80105DAC(void *, u32);
    fn_80105DAC(status, Bin_ReadU32In(cursor));
}
static inline void Person_ReadWeaponLevels(void *levels, u8 **cursor) {
    void fn_8001CC48(void *, u32);
    fn_8001CC48(levels, Bin_ReadU32In(cursor));
}

void *fn_800195BC(void);


void fn_800195CC(void);


void fn_800195D0(void *arg0);


f32 fn_800195EC(void);


void *fn_800195F4(void);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
extern "C" void fn_80019604(void *arg0);
#pragma pop

f32 fn_800197B4(s32 unused, s32 idx);


void *fn_800197F4(void);


f32 fn_80019804(void);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_8001980C(void *arg0);
#pragma pop
void *fn_800199E8(void);
#pragma push
#pragma cplusplus on
#pragma optimization_level 2
extern "C" void fn_800199F8(void *arg0) {
    void fn_8000A274(s32);
    void fn_801475FC(void *, s32);
    extern u8 lbl_80268330[];
    extern u8 lbl_80330708[];
    extern void *lbl_80367240;
    extern f32 lbl_80368C88;
    extern f32 lbl_80368CA4;
    extern f32 lbl_80368CF0;
    extern f32 lbl_80368CF4;
    extern f32 lbl_80368CF8;
    extern f32 lbl_80368D0C;
    extern f32 lbl_80368D20;
    extern f32 lbl_80368D24;
    extern f32 lbl_80368D28;
    extern f32 lbl_80368D2C;

    struct VObj {
        u8 pad[0x74];
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual f32 v2(s32) = 0;
    };

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 lo;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_r30;

    temp_r5 = *(s32 *)((u8 *)lbl_80367240 + 4);
    if (temp_r5 & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ temp_r5) & 0x40) {
        *(s32 *)((u8 *)arg0 + 0x20) = (*(s32 *)((u8 *)arg0 + 0x20) + 1) & 3;
        *(f32 *)((u8 *)arg0 + 0xC) = ((VObj *)arg0)->v2(*(s32 *)((u8 *)arg0 + 0x20));
    }
    temp_r5_2 = *(s32 *)((u8 *)lbl_80367240 + 4);
    temp_r3 = temp_r5_2 & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ temp_r5_2);
    var_r30 = temp_r3;
    if ((lbl_80330708[0x9E] >> 7) & 1) {
        if (temp_r3 & 0x10000000) {
            var_r30 = temp_r3 & 0xEFFFFFFF;
            var_r30 |= 0x20000000;
        } else if (temp_r3 & 0x20000000) {
            var_r30 = temp_r3 & 0xDFFFFFFF;
            var_r30 |= 0x10000000;
        }
    }
    if (var_r30 & 0x10000000) {
        temp_f1 = *(f32 *)((u8 *)arg0 + 4);
        if (temp_f1 < lbl_80368CF8) {
            *(f32 *)((u8 *)arg0 + 4) = temp_f1 + lbl_80368CF8;
            fn_801475FC(lbl_80268330 + 0x18C, 0x64);
        }
    }
    if (var_r30 & 0x20000000) {
        temp_f1_2 = *(f32 *)((u8 *)arg0 + 4);
        if (temp_f1_2 > lbl_80368CF4) {
            *(f32 *)((u8 *)arg0 + 4) = temp_f1_2 - lbl_80368CF8;
            fn_801475FC(lbl_80268330 + 0x18C, 0x64);
        }
    }
    temp_f1_3 = *(f32 *)((u8 *)arg0 + 4);
    if (temp_f1_3 > lbl_80368CF8) {
        *(f32 *)((u8 *)arg0 + 4) = lbl_80368CF8;
    }
    temp_f1_3 = *(f32 *)((u8 *)arg0 + 4);
    if (temp_f1_3 < lbl_80368CF4) {
        *(f32 *)((u8 *)arg0 + 4) = lbl_80368CF4;
    }
    lo = lbl_80368D20;
    temp_f1_3 = *(f32 *)((u8 *)arg0 + 4);
    if (lo < temp_f1_3 && temp_f1_3 < lbl_80368D24) {
        *(f32 *)((u8 *)arg0 + 4) = lbl_80368C88;
    }
    if (lbl_80330708[0x9D] & 1) {
        *(f32 *)((u8 *)arg0 + 8) =
            ((f32)(s8)*(u8 *)(*(u8 **)lbl_80367240 + 5) * lbl_80368D0C) + *(f32 *)((u8 *)arg0 + 8);
    } else {
        *(f32 *)((u8 *)arg0 + 8) =
            *(f32 *)((u8 *)arg0 + 8) - ((f32)(s8)*(u8 *)(*(u8 **)lbl_80367240 + 5) * lbl_80368D0C);
    }
    temp_f1_4 = *(f32 *)((u8 *)arg0 + 8);
    if (temp_f1_4 < lbl_80368C88) {
        *(f32 *)((u8 *)arg0 + 8) = temp_f1_4 * lbl_80368CA4;
    }
    temp_f1_5 = *(f32 *)((u8 *)arg0 + 8);
    if (temp_f1_5 > lbl_80368CF0) {
        temp_f1_5 = lbl_80368CF0 + temp_f1_5;
        *(f32 *)((u8 *)arg0 + 8) = temp_f1_5 * lbl_80368CA4;
    }
    fn_8000A274((s32)(lbl_80368D28 - lbl_80368D2C * (f32)*(u8 *)(*(u8 **)lbl_80367240 + 7)));
}
#pragma pop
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
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_80019FC4(void);
#pragma pop
void fn_8001A5D0(void *arg0);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void fn_8001A5E4(void);
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma use_lmw_stmw reset
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_8001AC18(void);
#pragma pop

#pragma global_optimizer off
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void fn_8001B134(const char *);
#pragma pop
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


s32 *fn_8001BC18(void *arg0);


extern u8 lbl_80268330;
#pragma use_lmw_stmw on
void fn_8001BC5C(void *arg0, u8 a, u8 b, u8 c, u8 d);
#pragma use_lmw_stmw reset
void fn_8001BCF4(void *arg0);


void fn_8001BD4C(void *arg0, s32 arg1);


void fn_8001BDC8(void *arg0, s32 arg1);


void fn_8001BE44(void *arg0, s32 arg1);


void fn_8001BEC0(void *arg0, s32 arg1);


void fn_8001BF3C(void *arg0, s32 arg1);


s8 fn_8001BFB8(u8 *arg0);


s8 fn_8001BFFC(u8 *arg0);


s8 fn_8001C040(u8 *arg0);


s8 fn_8001C084(u8 *arg0);


extern u8 lbl_80367220;
extern s32 lbl_80367228;
extern s32 lbl_8036722C;
s32 fn_8001C0C8(u8 *arg0);


void fn_8001C15C(void *arg0, void *arg1);


void fn_8001C21C(void *arg0, s32 arg1);


extern f32 lbl_80368D5C;
extern f32 lbl_80368D60;
extern f64 lbl_80368D68;
extern f64 lbl_80368D70;
double fabs(double);
#pragma push
#pragma opt_propagation off
s32 fn_8001C284(void *arg0, u8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5);
#pragma pop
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


/* Returns the next weapon-rank exp threshold above the current value (E→D→C→B→A→S). */
s32 fn_8001CCE4(u8 exp);


void *fn_8001CDE4(u8 arg0);


s32 fn_8001CE78(void *arg0);
#pragma peephole off
u32 fn_8001CFA8(u8 arg0);
#pragma peephole reset
void fn_8001D018(s32 arg0, s32 arg1);


void fn_8001D044(s32 arg0, s32 arg1);
#pragma push
#pragma opt_lifetimes off
void *fn_8001D070(u8 *p, u8 mode);
#pragma pop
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


/* OR one map-move SFX category bit into *flags from the category name (mage, fly, …). */
void fn_8001DA94(u16 *flags, char *name);


u8 fn_8001DD04(void *);


u8 fn_8001DD54(void *arg0, s32 arg1);


u8 fn_8001DDB4(void *arg0);


u8 fn_8001DDBC(void *arg0);


s32 fn_8001DDC4(u8 arg0);


u8 fn_8001DDE8(void *arg0);


void fn_8001DE1C(u8 *obj, char *name);


/* Returns the display name for weapon type kind (0–11); kind 7 picks an alternate if flag != 0. */
char *fn_8001E4D0(u8 kind, u8 flag);


char *fn_8001E5D0(u8 arg0, u8 arg1);


void fn_8001E71C(u8 *arg0);


/* Map a special item IID string to its ItemData kind (0x81–0x87), or 0xC for normal items. */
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
