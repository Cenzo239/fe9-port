// Cut from fepor-decomp unit auto__text_80016F40.c (tools/cut_fepor.py).
/* Functions from 0x80016F40 to 0x80019558, found by decomp-toolkit. */
#include "common.h"

extern u16 lbl_80330708[700]; // 1400 bytes / 2 = 700 u16s

void* fn_8014C5A8(u16 *, u8);
extern u8 lbl_802841B0[16];

typedef struct Vec3_800193D8 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800193D8;

typedef struct CamPathInitialEntry { u8 kind; s32 duration; Vec3_800193D8 pos; } CamPathInitialEntry;
static inline void CamPath_AppendInitial(u8 *p, s32 duration, s32 kind, Vec3_800193D8 v) {
 Vec3_800193D8 *dest; Vec3_800193D8 copy;
 *(u8 *)(*(u8 **)(p+0x40)+p[0x44]*20)=kind;
 (*(CamPathInitialEntry **)(p+0x40))[p[0x44]].duration=duration;
 copy=v;
 dest=(Vec3_800193D8 *)(*(u8 **)(p+0x40)+p[0x44]*20+8);
 dest->x=copy.x;dest->y=copy.y;dest->z=copy.z;
 p[0x44]++;
}
static inline u8 CamPath_FindInitialKey(s32 count, u8 **list, f32 time) {
 s32 i; u8 *keys;
 if (count == 0) return 0;
 keys = *list;
 for (i=count; i>0; --i,keys+=0x14) if ((f32)*(s32 *)(keys+4)==time) return 1;
 return 0;
}
static inline u8 CamPath_FindZeroKey(s32 count, u8 **list) {
 s32 i; u8 *keys; f32 time; f32 keyTime; extern f32 lbl_80368C88;
 if (count == 0) return 0;
 keys = *list;
 time = 0.0f;
 for (i=count; i>0; --i,keys+=0x14) { keyTime = (f32)*(s32 *)(keys+4); if (keyTime==time) return 1; }
 return 0;
}
static inline u8 CamPath_HasInitialKey(s32 count, u8 *keys) {
    s32 i;
    extern f32 lbl_80368C88;
    if (count == 0) return 0;
    for (i = count; i > 0; --i, keys += 0x14) {
        if ((f32)*(s32 *)(keys + 4) == lbl_80368C88) return 1;
    }
    return 0;
}

static inline void Vec3_Copy_800193D8(Vec3_800193D8 *dst, Vec3_800193D8 src) {
    dst->x = src.x;
    dst->y = src.y;
    dst->z = src.z;
}


void fn_80016F40(void);


void *fn_80016F78(void *arg0);


void *fn_80017010(u8 *arg0) {
    void *fn_8000E0E4(void *);
    extern u8 lbl_80268128[];
    void *var_r31;
    u8 *temp_r3;
    u8 temp_r4;
    u8 var_r0;

    temp_r4 = *arg0;
    var_r31 = lbl_80268128 + 0x1D;

    switch (temp_r4) {
    case 0:
    case 5:
    case 6:
        temp_r3 = fn_8014C5A8(lbl_80330708, temp_r4);
        if (temp_r3 == NULL) {
            var_r0 = 0;
        } else {
            switch (*temp_r3) {
            case 0:
                var_r0 = 0;
                break;
            case 1:
                var_r0 = 8;
                break;
            case 2:
                var_r0 = 7;
                break;
            case 3:
                var_r0 = 4;
                break;
            case 4:
                var_r0 = 5;
                break;
            default:
                var_r0 = 0;
                break;
            }
        }
        switch (var_r0) {
        case 7:
            var_r31 = lbl_80268128 + 0x22;
            break;
        case 4:
            var_r31 = lbl_80268128 + 0x28;
            break;
        case 5:
            var_r31 = lbl_80268128 + 0x2E;
            break;
        default:
            break;
        }
        break;
    case 3:
        temp_r3 = fn_8014C5A8(lbl_80330708, temp_r4);
        if (temp_r3 == NULL) {
            var_r0 = 0;
        } else {
            switch (*temp_r3) {
            case 0:
                var_r0 = 0;
                break;
            case 1:
                var_r0 = 8;
                break;
            case 2:
                var_r0 = 7;
                break;
            case 3:
                var_r0 = 4;
                break;
            case 4:
                var_r0 = 5;
                break;
            default:
                var_r0 = 0;
                break;
            }
        }
        switch (var_r0) {
        case 0:
            var_r31 = lbl_80268128 + 0x34;
            break;
        case 4:
            var_r31 = lbl_80268128 + 0x3A;
            break;
        case 5:
            var_r31 = lbl_80268128 + 0x40;
            break;
        case 8:
            var_r31 = lbl_80268128 + 0x46;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
    if (var_r31 != NULL) {
        var_r31 = fn_8000E0E4(var_r31);
    }
    return var_r31;
}

void *fn_80017240(u8 *arg0);


s32 fn_80017290(u8 *arg0);


s32 fn_800172D4(u8 *arg0);


s32 fn_80017318(u8 *arg0);


void fn_800173B4(u8 *arg0, void *arg1);


void fn_80017414(void *arg0, s32 arg1);


void fn_800174A8(void *arg0, s32 arg1);


void fn_8001753C(s16 *arg0);


u8 *fn_80017570(u32 arg0);


s32 fn_8001772C(void);


void fn_80017774(void);


void fn_8001779C(s32 arg0);


void fn_800177E0(s32 arg0);


void fn_80017840(s32 arg0, s32 arg1, f32 x, f32 y, f32 z);


extern s32 lbl_80367110;
extern f32 lbl_80368C88;
extern f64 lbl_80368C98;
extern f32 lbl_80368CA0;
extern f32 lbl_80368C8C;
extern u8 lbl_802CA434[];
void fn_8000C188(void *);
void fn_80017C1C(void *, f32);
f32 fn_80059F64(f32, f32, f32, f32);
f32 fn_80059F78(s32, f32, f32, f32, f32);
f32 fn_8005A028(s32, f32, f32, f32, f32);
/* Advance a camera-path process: tick/skip timer, ease progress, apply to camera. */
void fn_80017998(void *proc);


void fn_80017BFC(void *);


static inline Vec3_800193D8 CamPath_Eval(void **keysPtr, s32 n, f32 farg0) {
    f32 fn_80059500(f32, f32, f32, f32, f32);
    extern s32 lbl_80268318[];
    extern f32 lbl_80368C88;
    extern f32 lbl_80368C8C;
    Vec3_800193D8 def = *(Vec3_800193D8 *)lbl_80268318;
    Vec3_800193D8 a = def;
    Vec3_800193D8 out = def;
    s32 i;
    void *pt;
    if (n == 0) {
        return a;
    }
    pt = *keysPtr;
    for (i = 0; i < n; i++, pt = (u8 *)pt + 0x14) {
        s32 key = *(s32 *)((u8 *)pt + 4);
        if ((f32)key >= farg0) {
            if (i == 0) {
                out.x = *(f32 *)((u8 *)pt + 8);
                out.y = *(f32 *)((u8 *)pt + 0xC);
                out.z = *(f32 *)((u8 *)pt + 0x10);
            } else {
                s32 prevKey = *(s32 *)((u8 *)pt - 0x10);
                f32 denom = (f32)(key - prevKey);
                f32 t = (lbl_80368C88 == denom) ? lbl_80368C8C : (farg0 - (f32)prevKey) / denom;
                void *p0 = (i >= 2) ? (void *)((u8 *)pt - 0x28) : (void *)((u8 *)pt - 0x14);
                void *p2 = (i < n - 1) ? (void *)((u8 *)pt + 0x14) : pt;
                out.x = fn_80059500(*(f32 *)((u8 *)p0 + 8), *(f32 *)((u8 *)pt - 0xC), *(f32 *)((u8 *)pt + 8), *(f32 *)((u8 *)p2 + 8), t);
                out.y = fn_80059500(*(f32 *)((u8 *)p0 + 0xC), *(f32 *)((u8 *)pt - 8), *(f32 *)((u8 *)pt + 0xC), *(f32 *)((u8 *)p2 + 0xC), t);
                out.z = fn_80059500(*(f32 *)((u8 *)p0 + 0x10), *(f32 *)((u8 *)pt - 4), *(f32 *)((u8 *)pt + 0x10), *(f32 *)((u8 *)p2 + 0x10), t);
            }
            return out;
        }
    }
    {
        u8 *last = (u8 *)pt + ((n - 1) * 0x14) + 8;
        out.x = *(f32 *)(last + 0);
        out.y = *(f32 *)(last + 4);
        out.z = *(f32 *)(last + 8);
        return out;
    }
}

#pragma use_lmw_stmw on
void fn_80017C1C(void *arg0, f32 farg0);
#pragma use_lmw_stmw reset

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void fn_800180F4(void *arg0, u8 arg1);
#pragma pop
void fn_8001840C(void *arg0);


void fn_80018594(void *arg0);


void fn_800187F0(void);


void fn_8001885C(void);


/* Returns 1 if active cam look-at (XY) or eye moved past the last snapshot beyond a threshold. */
s32 fn_800188A4(u8 tight);


s32 fn_80018A08(u8 arg0);
#pragma cplusplus on
extern "C" void fn_80018AAC(void);
#pragma cplusplus off
s32 fn_80018ADC(void);


void fn_80018AE4(void);


void fn_80018AF4(void);


void fn_80018B04(void);


void fn_80018B18(void);
#pragma push
#pragma cplusplus on
#pragma optimization_level 3
#pragma opt_common_subs off
#pragma opt_instruction_scheduling off
extern "C" void fn_80018B24(void);
#pragma pop
#pragma cplusplus on
extern "C" void fn_80018E0C(void);
#pragma peephole on
#pragma global_optimizer off
#pragma peephole on
extern "C" void fn_80018EC0(void);
#pragma push
#pragma opt_propagation off
extern "C" void fn_80018F08(void);
#pragma pop
extern "C" void fn_80019208(void *arg0);
#pragma peephole reset
#pragma optimization_level reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
static inline void fn_80018F08_init(u8 *base, u8 *slot) {
    s32 fn_80068548(void);
    extern u8 lbl_803671C1;
    extern f32 lbl_80368C88;
    extern f32 lbl_80368CC8;
    extern f32 lbl_80368CA0;
    struct Obj {
        u8 pad[0x74];
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual f32 v2(s32) = 0;
    };
    f32 f1;
    *(s32 *)(slot + 0x20) = 0;
    *(s32 *)slot = fn_80068548();
    *(f32 *)(slot + 0x10) = lbl_80368C88;
    *(f32 *)(slot + 0x4) = lbl_80368C88;
    *(f32 *)(slot + 0x14) = lbl_80368CC8;
    *(f32 *)(slot + 0x8) = lbl_80368CC8;
    f1 = ((Obj *)slot)->v2(*(s32 *)(slot + 0x20));
    *(f32 *)(slot + 0x18) = f1;
    *(f32 *)(slot + 0xC) = f1;
    slot[0x24] = 1;
    lbl_803671C0 = 0;
    lbl_803671C1 = 0;
    *(f32 *)(slot + 0x40) = lbl_80368C88;
    *(f32 *)(slot + 0x4C) = lbl_80368C88;
    *(f32 *)(slot + 0x44) = lbl_80368C88;
    *(f32 *)(slot + 0x50) = lbl_80368C88;
    *(f32 *)(slot + 0x48) = lbl_80368C88;
    *(f32 *)(slot + 0x54) = lbl_80368C88;
    *(f32 *)(slot + 0x28) = lbl_80368CA0;
    *(f32 *)(slot + 0x34) = lbl_80368CA0;
    *(f32 *)(slot + 0x58) = lbl_80368C88;
    *(f32 *)(slot + 0x5C) = lbl_80368C88;
    *(f32 *)(slot + 0x60) = lbl_80368C88;
    *(f32 *)(slot + 0x64) = lbl_80368C88;
    *(f32 *)(slot + 0x68) = lbl_80368C88;
    *(f32 *)(slot + 0x6C) = lbl_80368C88;
    *(s32 *)(slot + 0x1C) = 0;
    *(f32 *)(slot + 0x70) = lbl_80368C8C;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80019384(void *arg0, s32 arg1);
#pragma cplusplus reset

void fn_800193CC(void *arg0, f32 farg0);
#pragma use_lmw_stmw on
void fn_800193D8(void *arg0);
#pragma use_lmw_stmw reset
