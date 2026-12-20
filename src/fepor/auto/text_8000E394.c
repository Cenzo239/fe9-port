// Segment 0x8000e394-0x8000e7fc of fepor unit text_8000D910 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_8000D598.c (tools/cut_fepor.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
struct TextWidthFontInterface {
    virtual s32 v0() = 0;
    virtual s32 v1() = 0;
    virtual s32 v2() = 0;
    virtual s32 v3() = 0;
    virtual s32 v4() = 0;
    virtual s32 v5() = 0;
    virtual s32 v6() = 0;
    virtual s32 v7() = 0;
    virtual s32 v8() = 0;
    virtual s32 v9() = 0;
    virtual s32 v10() = 0;
    virtual s32 v11() = 0;
    virtual s32 v12() = 0;
    virtual s32 v13() = 0;
};
#pragma cplusplus reset

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
} Struct_8000B090;

extern s32 lbl_802AEE20[5]; // array of 5 pointers
static inline s32 Text_FindFontIndex(u32 *p, u32 result) {
    s32 i;
    for(i=0;i<5;i++,p++) {
        if(*p==result) return i;
    }
    return -1;
}
extern f64 lbl_80368C28;    // global float constant
extern u16 jumptable_80283AE8[];

extern f64 lbl_80368C28;

extern u16 lbl_80367140;

extern void *(*lbl_80366DA0)(s32);
extern f32 lbl_80368B94, lbl_80368BB8, lbl_80368B98;
extern u32 lbl_802ADAFC[9];

extern void *fn_8000A738(void *, s32);
extern void fn_8000B5F0(void *);
extern void fn_8000B70C(void *);

typedef struct HashKey {
    u32 h1;
    u32 h2;
} HashKey;

extern struct UnkStruct_802AEE80 gUnk_802AEE80;

extern s32 gUnknown_0x80369C84;
extern s32 gUnknown_0x80369C88;

s32 fn_8000D598(s8 *arg0);
#pragma push
#pragma use_lmw_stmw on
#pragma peephole on
void fn_8000D5C8(void);
#pragma pop
void fn_8000D864(s32 arg0, char *arg1);


void *fn_8000D8BC(s32 arg0, char *arg1);
#pragma opt_common_subs off
u8 *fn_8000D910(u8 *arg0, u8 arg1);
#pragma optimization_level reset
#pragma push
#pragma global_optimizer off
u8 *fn_8000E0E4(u8 *arg0);
#pragma pop
#pragma global_optimizer on
int fn_8000E7FC(int a0, int a1, int a2, int a3, int a4, int a5, float f0, float f1, float f2, float f3, float f4);
#pragma push
#pragma use_lmw_stmw on
void fn_8000E394(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s32 index;
    u32 *table;
    u32 result;

    index = 3;
    if (index == -1) {
        index = 0;
    }
    result = (u32)fn_8010494C(lbl_802AEE20[index]);
    table = (u32 *)lbl_802AEE20;
    index = Text_FindFontIndex(table, result);

    fn_8000E7FC(arg0, arg1, arg2, arg3, arg4, arg5,
                farg0, farg1, farg2, farg3, farg4);

    if (index == -1) {
        index = 0;
    }
    result = (u32)fn_8010494C(lbl_802AEE20[index]);
    Text_FindFontIndex(table, result);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8000E50C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s32 fontId;
    s32 index;
    u32 *table;
    u32 result;

    fontId = 2;
    if (fontId == -1) {
        fontId = 0;
    }
    result = (u32)fn_8010494C(lbl_802AEE20[fontId]);
    table = (u32 *)lbl_802AEE20;
    index = Text_FindFontIndex(table, result);

    fn_8000E7FC(arg0, arg1, arg2, arg3, arg4, arg5,
                farg0, farg1, farg2, farg3, farg4);

    if (index == -1) {
        index = 0;
    }
    result = (u32)fn_8010494C(lbl_802AEE20[index]);
    Text_FindFontIndex(table, result);
}
#pragma push
#pragma use_lmw_stmw on
void fn_8000E684(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s32 fontId;
    s32 index;
    u32 *table;
    u32 result;

    fontId = 0;
    if (fontId == -1) {
        fontId = 0;
    }
    result = (u32)fn_8010494C(lbl_802AEE20[fontId]);
    table = (u32 *)lbl_802AEE20;
    index = Text_FindFontIndex(table, result);

    fn_8000E7FC(arg0, arg1, arg2, arg3, arg4, arg5,
                farg0, farg1, farg2, farg3, farg4);

    if (index == -1) {
        index = 0;
    }
    result = (u32)fn_8010494C(lbl_802AEE20[index]);
    Text_FindFontIndex(table, result);
}
#pragma pop
int fn_8000E7FC(int a0, int a1, int a2, int a3, int a4, int a5, float f0, float f1, float f2, float f3, float f4);
#pragma global_optimizer reset
void fn_8001003C(s16 x, s16 y, u8 color, u8 mode, u8 flags, f32 scale, f32 angle, const char *fmt, ...);
#pragma push
#pragma use_lmw_stmw on
#pragma pop


void fn_8001019C(s32 x, s32 y, s32 color, const char *fmt, ...);


s32 fn_800102BC(s32 arg0, f32 arg1);


s32 fn_80010428(s32 arg0,s32 arg1,f32 arg2);
#pragma global_optimizer off
s32 fn_8001059C(s32 arg0,s32 arg1,f32 arg2);
#pragma global_optimizer reset
s32 fn_80010710(const char *arg0);


extern f32 lbl_80368BDC;
extern f64 lbl_80368C20;
