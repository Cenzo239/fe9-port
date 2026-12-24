// Segment 0x80025c5c-0x80026678 of fepor unit text_800233D0 (tools/carve.py).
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


extern "C" void fn_80025338(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset
s32 fn_80025440(void);


s32 fn_80025478(void);
#pragma cplusplus on
extern "C" void fn_800254B0(void *arg0);
#pragma cplusplus reset
void *fn_800254DC(void);
#pragma cplusplus on
extern "C" void fn_800254EC(void *arg0);
#pragma cplusplus reset
void *fn_80025518(void);


void *fn_80025528(void);


s32 fn_80025538(void);


s32 fn_80025540(void);


s32 fn_80025548(void);


s32 fn_80025550(void);


s32 fn_80025558(void);


s32 fn_80025560(void);


s32 fn_80025568(void);


s32 fn_80025570(void);


s32 fn_80025578(void);


s32 fn_80025580(void);


s32 fn_80025588(void);


s32 fn_80025590(void);


s32 fn_80025598(void);


s32 fn_800255A0(void);


s32 fn_800255A8(s32 **arg0, s32 arg1);


void fn_800255B8(void);


f32 fn_800255BC(void);


s32 fn_800255C4(void);


s32 fn_800255CC(void);


void fn_800255D4(void);


s32 fn_800255D8(void);


s32 fn_800255E0(void);


void fn_800255E8(void);


s32 fn_800255EC(void);


void *fn_800255F4(void);


s32 fn_80025604(void);


s32 fn_8002560C(void);


void *fn_80025614(void);


void fn_80025624(void *arg0, s8 arg1);


void fn_80025680(void *arg0, s32 arg1);


void fn_80025690(void *arg0, s32 arg1);


void fn_800256A0(void *arg0, s32 arg1);


void fn_800256CC(void *pad);


extern u8 lbl_802EF438[144];
void *fn_8002595C(s32 arg0);


void fn_80025970(void);


void fn_80025BA0(void);


/* Read a two-unit record from stream: deployment ids become lbl_802B14E4 pointers, then trailing bytes. */
void fn_80025C5C(void *dst, s32 stream) {
    u8 fn_8017A9DC(s32);
    void fn_8017A810(s32, s32, void *);
    extern u8 lbl_802B14E4[];
    u8 id;

    id = fn_8017A9DC(stream);
    if (id != 0) {
        *(void **)dst = (id != 0) ? lbl_802B14E4 + (id - 1) * 0x280 : NULL;
    } else {
        *(void **)dst = NULL;
    }
    id = fn_8017A9DC(stream);
    if (id != 0) {
        *(void **)((char *)dst + 0x4) = (id != 0) ? lbl_802B14E4 + (id - 1) * 0x280 : NULL;
    } else {
        *(void **)((char *)dst + 0x4) = NULL;
    }
    *(u8 *)((char *)dst + 0x8) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0x9) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0xA) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0xB) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0xC) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0xD) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0xE) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0xF) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0x10) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0x11) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0x12) = fn_8017A9DC(stream);
    fn_8017A810(stream, 1, (void *)((char *)dst + 0x13));
    *(u8 *)((char *)dst + 0x14) = fn_8017A9DC(stream);
    *(u8 *)((char *)dst + 0x15) = fn_8017A9DC(stream);
    fn_8017A810(stream, 1, (void *)((char *)dst + 0x16));
}

/* Serialize a unit pair: unit ids then the trailing byte fields. */
void fn_80025DCC(void *pair, s32 stream) {
    void *unit;
    void *unit2;

    unit = *(void **)pair;
    if (unit != NULL) {
        fn_8017A5EC(stream, *(u8 *)((char *)unit + 0x198));
    } else {
        fn_8017A5EC(stream, 0U);
    }
    unit2 = *(void **)((char *)pair + 0x4);
    if (unit2 != NULL) {
        fn_8017A5EC(stream, *(u8 *)((char *)unit2 + 0x198));
    } else {
        fn_8017A5EC(stream, 0U);
    }
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0x8));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0x9));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0xA));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0xB));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0xC));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0xD));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0xE));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0xF));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0x10));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0x11));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0x12));
    fn_8017A430(stream, 1, (void *)((char *)pair + 0x13));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0x14));
    fn_8017A5EC(stream, *(u8 *)((char *)pair + 0x15));
    fn_8017A430(stream, 1, (void *)((char *)pair + 0x16));
}

s32 fn_80025F0C(s8 arg0, s8 arg1, s32 arg2) {
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_802848DC[];
    extern u8 lbl_802B14E4[];
    void *obj;
    void *unit;
    u8 id;

    if (lbl_802CA518.unitMap[arg0 + arg1 * 64] == 0) {
        return 0;
    }
    obj = fn_8000CAA0(lbl_802848DC, arg2);
    id = lbl_802CA518.unitMap[arg0 + arg1 * 64];
    if (id != 0) {
        unit = lbl_802B14E4 + (id - 1) * 0x280;
    } else {
        unit = NULL;
    }
    M2C_FIELD(obj, void **, 0x30) = unit;
    return 1;
}

void fn_80025FA4(void *arg0) {
    M2C_UNK fn_8003E8DC(s32);
    fn_8003E8DC(M2C_FIELD(arg0, s32 *, 0x30));
}

void fn_80025FC8(void) {
    extern void* lbl_80330EAC[];
    fn_801A4BE0(lbl_80330EAC);
}

void fn_80025FF0(void *arg0) {
    M2C_UNK fn_8019B704(void *, M2C_UNK);
    M2C_UNK fn_801A4958(M2C_UNK *);
    M2C_UNK fn_801A4A88(M2C_UNK *, M2C_UNK);
    M2C_UNK fn_801A75DC(M2C_UNK *, s32, M2C_UNK);
    extern M2C_UNK lbl_80330EAC[];
    fn_801A75DC(lbl_80330EAC, M2C_FIELD(arg0, s32 *, 0x30), -1);
    fn_801A4958(lbl_80330EAC);
    fn_801A4A88(lbl_80330EAC, -0xA);
    fn_8019B704(arg0, 0);
}

void fn_80026054(s32 arg0) {
    M2C_UNK fn_800BEAC0(s32, M2C_UNK, u8, u8);
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_80330EAC[];
    if ((s8)lbl_80330EAC[0x488] == 0) {
        fn_800BEAC0(arg0, 0, lbl_802EF4C8[0xF], lbl_802EF4C8[0x10]);
    }
}

s32 fn_8002609C(s32 arg0)
{
    void fn_801EDA48(s32, s32);
    void fn_801EDA88(s32, s32);
    extern u8 lbl_80330EAC[];
    u8 *chosen;
    u8 *second;

    chosen = NULL;
    if (*(s32 *)(lbl_80330EAC + 0x1A0) & 0x40000) {
        chosen = lbl_80330EAC;
    }
    second = lbl_80330EAC + 0x2E0;
    if (*(s32 *)(second + 0x1A0) & 0x40000) {
        chosen = second;
    }
    if (chosen == NULL) {
        return 0;
    }
    if (*(s32 *)(lbl_80330EAC + 0xCAC) & 0x10000000) {
        fn_801EDA48(*(s32 *)(chosen + 0x280), arg0);
    } else {
        fn_801EDA88(*(s32 *)(chosen + 0x280), arg0);
    }
    return 1;
}

void fn_80026130(void) {
    extern u8 lbl_80330EAC[];
    void fn_801A4BE0(void *);
    void fn_80050C90(void *);
    u32 tmp;

    fn_801A4BE0(lbl_80330EAC);
    if (*(u32 *)(lbl_80330EAC + 0xcac) & 0x10) {
        tmp = *(u32 *)(lbl_80330EAC + 0x280);
        if (tmp != 0) {
            fn_80050C90((void *)tmp);
        }
        tmp = *(u32 *)(lbl_80330EAC + 0x560);
        if (tmp != 0) {
            fn_80050C90((void *)tmp);
        }
    }
}

void fn_80026194(s32 arg0) {
    void fn_801A75DC(void *, void *, s32);
    void fn_801A4958(void *);
    void fn_801A48A4(void *, s32);
    void fn_8019BE54(s32, void (*)(void));
    void fn_80026204(void);
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_80330EAC[];

    fn_801A75DC(lbl_80330EAC, *(void **)lbl_802EF4C8, -1);
    fn_801A4958(lbl_80330EAC);
    fn_801A48A4(lbl_80330EAC, 0xA);
    fn_8019BE54(arg0, fn_80026204);
}

void fn_80026204(void) {
    void *fn_8002F658(s32 *, s32);
    void *fn_8002F740(void *);
    extern s32 lbl_802EF4E0[];
    s32 i;
    void *obj;
    s32 flags;

    for (i = 0; i < lbl_802EF4E0[0]; i++) {
        obj = fn_8002F740(fn_8002F658(lbl_802EF4E0, i));
        flags = *(s32 *)((u8 *)obj + 0x1A0);
        *(s32 *)((u8 *)obj + 0x1A0) = flags & ~1;
    }
}

void fn_8002626C(void) {
    extern u8 lbl_802EF4C8[];

    struct {
        unsigned int pad : 29;
        unsigned int flags : 3;
    } *bits;

    u8 *ptr;
    u32 *state;

    ptr = *(u8 **)(lbl_802EF4C8 + 4);

#if TARGET_PC /* the low 3 bits of byte 0x1A5 (status turns, disc byte order) */
    (void)bits;
    ptr[0x1A5] = (u8)((ptr[0x1A5] & ~7) | 1);
#else
    bits = (void *)(ptr + 0x1A2);
    bits->flags = 1;
#endif

    state = *(u32 **)lbl_802EF4C8;
    state[0x1A0 / 4] |= 0x1000;
}

#pragma use_lmw_stmw on
void fn_8002629C(s32 *ctx, s32 parent) {
    /* Bless kind-1: fill target hits with unit MAG, queue death anim, start E_RoundSky. */
    void *fn_80019E04(void *);
    void fn_8002AD04(s32, void *);
    void *fn_8002F658(s32 *, s32);
    s32 fn_8003AFA0(s32);
    void fn_8019C0C0(s32, void *);
    void fn_801A4958(void *);
    void fn_801A75DC(void *, void *, s32);
    void fn_80026374(s32);
    extern u8 lbl_80268E40[];
    extern s32 lbl_802EF4E0[];
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_80330EAC[];
    s32 *self;
    s32 other;
    s32 unit;
    u8 b3;
    u8 b2;
    s32 i;
    s32 hitKind;
    void *entry;
    s32 mag;

    self = ctx;
    other = parent;
    unit = *self;
    fn_8002AD04(unit, fn_80019E04(lbl_80268E40 + 0x1A6));
    i = 0;
    hitKind = 3;
    while (i < lbl_802EF4E0[0]) {
        entry = fn_8002F658(lbl_802EF4E0, i);
        b3 = ((u8 *)entry)[3];
        b2 = ((u8 *)entry)[2];
        mag = fn_8003AFA0(*self);
        ((u8 *)entry)[0] = hitKind;
        i += 1;
        ((u8 *)entry)[1] = (u8)mag;
        ((u8 *)entry)[2] = b2;
        ((u8 *)entry)[3] = b3;
    }
    fn_801A75DC(lbl_80330EAC, *(void **)lbl_802EF4C8, -1);
    fn_801A4958(lbl_80330EAC);
    fn_8019C0C0(other, fn_80026374);
}
#pragma use_lmw_stmw reset
extern u8 lbl_802847EC[16];
void fn_80026374(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_802847EC[16];
    fn_8000CAA0(lbl_802847EC, arg0);
}

void fn_800263A0(void *arg0) {
 void fn_801A75DC(void *, void *, s32);
 void fn_801A4958(void *);
 void *fn_8002F658(s32 *, s32);
 void *fn_8002F740(void *);
 void fn_801A4A88(void *, u8);
 void fn_801A4BE0(void *);
 void fn_80033418(void *);
 void fn_8019C00C(void *,s32);
 void fn_8000C070(void *,s32);
 extern s32 lbl_802EF4E0[];
 extern u8 lbl_802EF4C8[],lbl_80330EAC[];
 s32 idx;
 void *obj;
 u8 *entry;
 s32 *p=lbl_802EF4E0;
 idx=*(s32*)((u8*)arg0+0x60);
 if(idx==*p) {
 fn_801A75DC(lbl_80330EAC,*(void**)lbl_802EF4C8,-1);
 fn_801A4958(lbl_80330EAC);
 } else {
 obj=fn_8002F740(fn_8002F658(p,idx));
 entry=fn_8002F658(lbl_802EF4E0,idx);
 fn_801A75DC(lbl_80330EAC,obj,-1);
 fn_801A4958(lbl_80330EAC);
 if((s8)entry[1]!=0) fn_801A4A88(lbl_80330EAC,entry[1]);
 fn_801A4BE0(lbl_80330EAC);
 fn_80033418(lbl_80330EAC+0x8a0);
 fn_8019C00C(arg0,0);
 ++*(s32*)((u8*)arg0+0x60);
 fn_8000C070(arg0,0);
 }
}

void fn_800264BC(s32 *arg0, s32 arg1) {
    void *fn_80019E04(void *);
    void fn_8002AB9C(s32, void *);
    void fn_8019C110(s32, void *);
    void fn_801A4958(void *);
    void fn_801A75DC(void *, void *, s32);
    extern u8 lbl_80268E40[];
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_80330EAC[];
    void fn_80026544(void);

    s32 temp_r31;

    temp_r31 = *arg0;
    fn_8002AB9C(temp_r31, fn_80019E04(lbl_80268E40 + 0x1AF));
    fn_801A75DC(lbl_80330EAC, *(void **)lbl_802EF4C8, -1);
    fn_801A4958(lbl_80330EAC);
    fn_8019C110(arg1, fn_80026544);
}

extern u8 lbl_802847C8[16];
void fn_80026544(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_802847C8[16];
    fn_8000CAA0(lbl_802847C8, arg0);
}

void fn_80026570(void *arg0) {
    void fn_801A75DC(void *, void *, s32);
    void fn_801A4958(void *);
    void *fn_8002F658(s32 *, s32);
    void *fn_8002F740(void *);
    void fn_8019C070(void *, void (*)(void));
    void fn_8000C070(void *, s32);
    void fn_8002662C(void);
    extern s32 lbl_802EF4E0[];
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_80330EAC[];
    s32 *p;
    s32 idx;
    void *obj;

    p = lbl_802EF4E0;
    idx = *(s32 *)((u8 *)arg0 + 0x60);
    if (idx == *p) {
        fn_801A75DC(lbl_80330EAC, *(void **)lbl_802EF4C8, -1);
        fn_801A4958(lbl_80330EAC);
        return;
    }
    obj = fn_8002F740(fn_8002F658(p, idx));
    fn_801A75DC(lbl_80330EAC, obj, -1);
    fn_801A4958(lbl_80330EAC);
    fn_8019C070(arg0, fn_8002662C);
    *(s32 *)((u8 *)arg0 + 0x60) = *(s32 *)((u8 *)arg0 + 0x60) + 1;
    fn_8000C070(arg0, 0);
}

void fn_8002662C(void) {
    extern u8 lbl_80330EAC[];

    fn_80104480(lbl_80330EAC + 0x1A4);
    fn_80104480(*(u8 **)(lbl_80330EAC + 0x280) + 0x1A4);
}

void fn_8002666C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
}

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
