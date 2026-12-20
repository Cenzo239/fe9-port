// Segment 0x8001b134-0x8001b84c of fepor unit text_8001A5E4 (tools/carve.py).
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
extern "C" void fn_800199F8(void *arg0);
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
#if TARGET_PC
/* AnimData / EffectData pointer fields: relocated in host byte order by the IS container
   loader (fn_8003F87C); the other fields stay big-endian */
#define FE8_PTR(p) (*(u32 *)(p))
#else
#define FE8_PTR(p) (((p)[0] << 24) + ((p)[1] << 16) + ((p)[2] << 8) + (p)[3])
#endif
void fn_8001B134(const char *path) {
    void *fn_8003FCCC(const char *);
    void ConsolePrintf(char *, ...);
    u8 *fn_8000D2BC(char *);
    s32 fn_8000D354(char *);
    void fn_8000D3EC(u32, void *);
    void fn_80019FC4(void);
    void fn_8001A5E4(void);
    void fn_8001AC18(void);
    void fn_8001B9DC(void *);
    void fn_8003B844(void *, s32);
    void fn_8005B820(void);
    void *fn_800C42AC(s32);
    void fn_800C4588(s32);
    void fn_8017A7D4(void *, void *);
    void *fn_8017A950(void *);
    void fn_801B8798(void);
    void *__construct_new_array(void *, void *, s32, s32, s32);
    extern char lbl_80268510[];
    extern u8 lbl_802842B8[];
    extern u8 lbl_802842A4[];
    extern void *lbl_803671E8;
    extern void *lbl_803671EC;
    extern void *lbl_803671F0;
    extern void *lbl_803671F4;
    extern s32 lbl_803671F8;
    extern void *lbl_803671FC;
    extern s32 lbl_80367200;
    extern s32 lbl_80367204;
    extern void *lbl_80367208;
    extern void *lbl_8036720C;
    extern void *lbl_80367210;
    extern void *lbl_80367214;

    struct {
        void *ptr;
        s32 unk4;
        u8 pad[4];
        u8 flag;
        u8 pad2[3];
        void *vt;
    } tmp;
    u8 *s0;
    u8 *src;
    u8 *rec;
    u8 *p;
    s32 n;
    s32 i;
    s32 val;

    fn_8003FCCC(path);
    fn_8003FCCC(lbl_80268510 + 0xCF);
    fn_8003FCCC(lbl_80268510 + 0xDB);

    s0 = fn_8000D2BC(lbl_80268510 + 0x94) + 4;
    if (s0 == 0) {
        val = 0;
    } else {
        val = (s0[0] << 24) + (s0[1] << 16) + (s0[2] << 8) + s0[3];
        s0 += 4;
    }
    ConsolePrintf(lbl_80268510 + 0xA1, val);

    ConsolePrintf(lbl_80268510 + 0xB6,
        s0 == 0 ? 0 : (s0[0] << 24) + (s0[1] << 16) + (s0[2] << 8) + s0[3]);
    ConsolePrintf(lbl_80268510 + 0xCB);
    ConsolePrintf(lbl_80268510 + 0xE9);

    lbl_803671E8 = fn_8000D2BC(lbl_80268510 + 0x60) + 4;
    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x113);
    fn_8001AC18();
    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x139);
    fn_8001A5E4();
    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x159);
    fn_80019FC4();
    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x17D);

    p = fn_8000D2BC(lbl_80268510 + 0x3E);
    src = p + 4;
    n = (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];
    lbl_803671F8 = n;
    lbl_803671F4 = __construct_new_array(fn_800C42AC(n * 0x14 + 0x10), fn_8001B9DC, 0, 0x14, n);
    rec = lbl_803671F4;
    for (i = 0; i < lbl_803671F8; i++) {
        if (src == 0) {
            val = 0;
        } else {
            val = FE8_PTR(src);
            src += 4;
        }
        *(s32 *)(rec + 0) = val;
        if (src == 0) {
            val = 0;
        } else {
            val = FE8_PTR(src);
            src += 4;
        }
        *(s32 *)(rec + 4) = val;
        rec[8] = src[0];
        rec[9] = src[1];
        rec[10] = src[2];
        rec[11] = src[3];
        rec[12] = src[4];
        rec[13] = src[5];
        rec[14] = src[6];
        rec[15] = src[7];
        *(s32 *)(rec + 0x10) = (src[8] << 24) + (src[9] << 16) + (src[10] << 8) + src[11];
        fn_8000D3EC(*(u32 *)(rec + 0), rec);
        rec += 0x14;
        src = (u8 *)(((u32)src + 0xF) & ~3);
    }

    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x1AB);

    p = fn_8000D2BC(lbl_80268510 + 0x53);
    src = p + 4;
    n = (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];
    lbl_803671F0 = src;
    fn_8003B844(src, n);

    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x1CD);

    lbl_8036720C = fn_8000D2BC(lbl_80268510 + 0x8) + 4;
    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x1F1);

    lbl_803671EC = fn_8000D2BC(lbl_80268510 + 0x47) + 4;
    fn_8005B820();
    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x211);

    p = fn_8000D2BC(lbl_80268510 + 0x33);
    src = p + 4;
    n = (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];
    lbl_80367200 = n;
    lbl_803671FC = __construct_new_array(fn_800C42AC(n * 0xC + 0x10), 0, 0, 0xC, n);
    rec = lbl_803671FC;
    for (i = 0; i < lbl_80367200; i++) {
        if (src == 0) {
            val = 0;
        } else {
            val = FE8_PTR(src);
            src += 4;
        }
        *(s32 *)(rec + 0) = val;
        rec[4] = src[0];
        rec[5] = src[1];
        rec[6] = src[2];
        rec[7] = src[3];
        src += 4;
        if (src == 0) {
            val = 0;
        } else {
            val = FE8_PTR(src);
            src += 4;
        }
        *(s32 *)(rec + 8) = val;
        fn_8000D3EC(*(u32 *)(rec + 0), rec);
        rec += 0xC;
        src = (u8 *)(((u32)src + 3) & ~3);
    }

    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x23B);

    fn_8017A7D4(&tmp, fn_8000D2BC(lbl_80268510 + 0x27));
    lbl_80367208 = fn_8017A950(&tmp);
    tmp.vt = lbl_802842B8;
    lbl_80367204 = tmp.unk4;
    tmp.vt = lbl_802842A4;
    if (tmp.flag != 0) {
        fn_800C4588((s32)tmp.ptr);
        tmp.ptr = 0;
        tmp.flag = 0;
    }

    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x265);

    lbl_80367210 = (void *)fn_8000D354(lbl_80268510 + 0x1D);
    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x287);

    lbl_80367214 = fn_8000D2BC(lbl_80268510 + 0x13) + 4;
    fn_801B8798();
    ConsolePrintf(lbl_80268510 + 0x10B);
    ConsolePrintf(lbl_80268510 + 0x2A3);
    ConsolePrintf(lbl_80268510 + 0x2CD);
}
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
