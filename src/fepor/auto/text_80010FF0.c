// Segment 0x80010ff0-0x800113c4 of fepor unit text_80010FF0 (tools/carve.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
M2C_UNK GXSetTexCoordGen2(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
void fn_8006EBC4(s32, void *, void *, s32, s32);
void GXInitTexObjFilter(void *, s32, s32);
void GXLoadTexObj(void *, s32);
void GXLoadTlut(void *, s32);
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

#pragma push
#pragma use_lmw_stmw on
#pragma peephole on

#pragma pop

int fn_8000E7FC(int a0, int a1, int a2, int a3, int a4, int a5, float f0, float f1, float f2, float f3, float f4);

#pragma push
#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma pop

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer reset

extern f32 lbl_80368BDC;
extern f32 lbl_80368BE0;
extern f64 lbl_80368C20;

#pragma push
#pragma cplusplus on

#pragma pop

void fn_80010FF0(void) {
    M2C_UNK fn_801047D0();
    fn_801047D0();
}

#pragma global_optimizer off
s32 fn_80011010(s32 arg0) {
    u32 result;
    s32 fn_8010494C(s32);

    if (arg0 == -1) {
        arg0 = 0;
    }
    result = (u32)fn_8010494C(lbl_802AEE20[arg0]);
    return Text_FindFontIndex((u32 *)lbl_802AEE20, result);
}
#pragma global_optimizer on
void fn_800110B8(void)
{
    extern char lbl_80267DC8[];
    extern u32 lbl_80367160[2];
    extern void *lbl_80367168;
    s32 fn_800C42D8(u32);
    s32 fn_801053CC(s32);
    void fn_80105284(s32, const char *, s32);
    void fn_8006EEFC(u32 *, s32);
#pragma cplusplus on
    struct Obj {
        virtual void _0();
        virtual void _1();
        virtual void _2();
        virtual void _3();
        virtual void _4();
        virtual void _5();
        virtual s32 get();
        u32 value;
    };
    Obj *self;
    s32 object;

    object = fn_800C42D8(0x10);
    if (object)
        object = fn_801053CC(object);
    lbl_802AEE20[1] = object;
    fn_80105284(object, lbl_80267DC8, 0);

    object = fn_800C42D8(0x10);
    if (object)
        object = fn_801053CC(object);
    lbl_802AEE20[2] = object;
    fn_80105284(object, lbl_80267DC8 + 0x12, 0);

    object = fn_800C42D8(0x10);
    if (object)
        object = fn_801053CC(object);
    lbl_802AEE20[3] = object;
    fn_80105284(object, lbl_80267DC8 + 0x21, 0);

    object = fn_800C42D8(0x10);
    if (object)
        object = fn_801053CC(object);
    lbl_802AEE20[4] = object;
    fn_80105284(object, lbl_80267DC8 + 0x33, 0);

    self = (Obj *)lbl_80367160;
    lbl_80367168 = self;
    if (!self->value)
        fn_8006EEFC(&self->value, self->get());
#pragma cplusplus reset
}

void fn_800111FC(void) {
    extern s32 lbl_802AEE20[5];
    extern s32 lbl_8036716C;
    extern s8 lbl_80367170;
    s32 ret;

    if (lbl_80367170 == 0) {
        lbl_8036716C = 0;
        lbl_80367170 = 1;
    }
    if (lbl_8036716C == 0) {
        fn_80104D90(0);
        fn_8010494C(0);
        ret = fn_80104944();
        lbl_8036716C = 1;
        lbl_802AEE20[0] = ret;
    }
}

#pragma cplusplus on
extern "C" s32 fn_80011264(void **arg0) {
    struct Obj {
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
        virtual s32 v14() = 0;
        virtual s32 v15() = 0;
    };
    return ((Obj *)arg0)->v10() / ((Obj *)arg0)->v14();
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_800112C0(void **arg0) {
    struct Obj {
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
        virtual s32 v14() = 0;
        virtual s32 v15() = 0;
    };
    return ((Obj *)arg0)->v9() / ((Obj *)arg0)->v13();
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" u16 fn_8001131C(void *arg0) {
    struct Obj {
        virtual s32 v0() = 0;
        virtual s32 v1() = 0;
        virtual s32 v2() = 0;
        virtual s32 v3() = 0;
        virtual s32 v4() = 0;
        virtual s32 v5() = 0;
        virtual s32 v6() = 0;
        virtual s32 v7() = 0;
        s32 unk04;
    };
    u16 **fn_8006EDD8(s32, s32);
    Obj *obj = (Obj *)arg0;
    return **fn_8006EDD8(obj->unk04, obj->v7());
}
extern "C" u16 fn_80011368(void *arg0) {
    struct Obj {
        virtual s32 v0() = 0;
        virtual s32 v1() = 0;
        virtual s32 v2() = 0;
        virtual s32 v3() = 0;
        virtual s32 v4() = 0;
        virtual s32 v5() = 0;
        virtual s32 v6() = 0;
        virtual s32 v7() = 0;
        s32 unk04;
    };
    void **fn_8006EDD8(s32, s32);
    Obj *obj = (Obj *)arg0;
    return *(u16 *)((u8 *)*fn_8006EDD8(obj->unk04, obj->v7()) + 2);
}
#pragma cplusplus reset
s32 fn_800113B4(void) {
    return 0;
}

s32 fn_800113BC(void) {
    return 0;
}

#pragma cplusplus on
extern "C" void fn_800113C4(void *obj, s32 arg1, u8 *color, f32 x, f32 y, f32 z);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800116F0(void *arg0);
#pragma scheduling on
#pragma cplusplus reset
void fn_800117B0(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
void fn_8001185C(void);


void fn_80011910(void);
