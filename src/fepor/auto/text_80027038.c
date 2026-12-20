// Segment 0x80027038-0x8002807c of fepor unit text_800233D0 (tools/carve.py).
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
// hoisted
#pragma cplusplus off
void fn_8002297C(void *);
#pragma cplusplus reset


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


void fn_80027038(u8 *arg0) {
void fn_8003DCDC(void *,void *,u8,u8 *,u8 *);
void fn_8003816C(void *,u8,u8);
void fn_80050C90(void *);
void fn_8003EA84(void *,void *);
void fn_8003E8DC(void *);
s8 fn_80037E00(void *);
void fn_8009542C(void *,u8);
void fn_801A4BE0(void *);
void fn_8003EA24(void *,u8,u8);
void *fn_8002F658(s32 *,s32);
void *fn_8002F740(void *);
extern u8 lbl_80330EAC[];
extern s32 lbl_802EF4E0[];
s32 i;
u8 y,x;
u8 *p=arg0;
switch(p[8]) {
case 0x13: case 0x14:
fn_8003DCDC(*(void **)p,*(void **)(p+4),p[0x14],&x,&y);
fn_8003816C(*(void **)(p+4),x,y);
fn_80050C90(*(void **)(p+4)); break;
case 0x19: fn_8003EA84(*(void **)p,*(void **)(p+4)); break;
case 0xf: case 0x15: case 0x1d: case 0x2a: fn_8003E8DC(*(void **)p); fn_8003E8DC(*(void **)(p+4)); break;
case 0x10:
if(fn_80037E00(*(void **)p)<0 && !lbl_80330EAC[0x2c7]) fn_8009542C(*(void **)p,p[0xa]);
break;
case 4: case 0x34: if(!(*(u32 *)(lbl_80330EAC+0xcac)&0x2000)) fn_801A4BE0(lbl_80330EAC); break;
case 0x1b: {
void *rescued=*(void **)(*(u8 **)p+0x194);
fn_8003EA24(*(void **)p,p[0xd],p[0xe]);
fn_8003EA84(*(void **)(p+4),rescued); break;
}
case 0x1c: {
void *rescued=*(void **)(*(u8 **)(p+4)+0x194);
fn_8003EA24(*(void **)(p+4),p[0xf],p[0x10]);
fn_8003EA84(*(void **)p,rescued); break;
}
case 0x12: case 0x2b:
for(i=0;i<lbl_802EF4E0[0];i++) {
u8 *unit=fn_8002F740(fn_8002F658(lbl_802EF4E0,i));
*(u32 *)(unit+0x1a0)&=~1;
}
fn_801A4BE0(lbl_80330EAC); break;
}
}

#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma use_lmw_stmw on
s32 fn_800271C8(void *arg0, void *proc) {
    void *fn_8000CAA0(void *, void *);
    u8 fn_80105BC0(void *, s32);
    s8 fn_8003B258(void *);
    u8 fn_8000CE68(s32);
    void fn_8003DCDC(void *, void *, s32, u8 *, u8 *);
    void *fn_8010FF24(void *, u8, u8, s32);
    void fn_80183EAC(void *, void *, s32, s32, void *);
    void fn_80183DEC(void *, void *, void *);
    void fn_801A7794(void *, void *, void *);
    void fn_801A5268(void *, u8);
    void fn_80036248(void *);
    void fn_80033418(void *);
    void fn_801A73E4(void *, void *, void *);
    void fn_801A5008(void *);
    void *fn_80037BD0(void *, s32);
    void fn_8001C7F0(void *, void *, void *);
    void fn_800BEAC0(void *, u8, u8, u8);
    u8 fn_800BE968(s32, u8, u8);
    void fn_8014D268(void *, s32);
    void *fn_80019E04(void *);
    void fn_80184750(void *, u8, s32, void *);
    void fn_800BF32C(void *);
    void fn_8003EA24(void *, u8, u8);
    void fn_80183D7C(void *, void *, s32, s32, void *);
    void *fn_80053AE8(void *);
    void fn_801475FC(void *, s32);
    void fn_800536B0(void *, f32, f32, f32);
    void fn_8012AA90(s32, s32, void *);
    void fn_8001C76C(void *);
    void fn_8001C5F8(void *, s32);
    void *fn_80019E24(u8);
    void fn_8001D818(void *, void *);
    void fn_801A6FB4(void *, void *, void *);
    void fn_801A7528(void *, void *);
    void fn_800AD64C(void *);
    s32 fn_80230BCC(s32);
    void fn_8001D780(void *, void *);
    s32 fn_800AA288(s32);
    void fn_80105F0C(void *, void *, s32);
    void fn_8002AB9C(void *, void *);
    void fn_8002AD04(void *, void *);
    void *fn_8002F658(s32 *, s32);
    s32 fn_8003AFA0(void *);
    void fn_8019C110(void *, void (*)(s32));
    void fn_8019C0C0(void *, void (*)(s32));
    void fn_8019BD8C(void *, void (*)(void));
    void fn_80026544(s32);
    void fn_80026374(s32);
    void fn_8002626C(void);
    s32 fn_80110030(void *);
    void fn_80129CA8(s32, s32, u8, s32, s32, void *);
    void fn_80025F0C(void);
    extern u8 lbl_80284668[];
    extern u8 lbl_80330EAC[];
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_8032BB58[];
    extern u8 lbl_80330708[];
    extern u8 lbl_80268E40[];
    extern f64 lbl_80368DD0;
    void fn_80029C08(void *);
    void fn_801A75DC(void *,void *,s32);
    void fn_801A4958(void *);
    void fn_8002F728(void *);
    void fn_8002F6E8(void *,u8,u8,u8,s32);
    void fn_8019C160(void *,void (*)(void *));
    void fn_80026194(void *);
    extern s32 lbl_802EF4E0[];
    typedef struct { u8 pad : 5; u8 flags : 3; } Bits;
    void *fn_8000D354(void *);
    void fn_8011D908(void *,void *);
    u8 *fn_8014C5A8(void *,s32);
    f64 conv;
    u8 item[16];
    u8 *base;
    u8 *p;
    u8 *child;
    void *event;
    u8 *unit;
    void *mapEv;
    s32 dx, dy;
    u8 idx;
    void *found;
    s32 i;
    void *entry;
    u8 b3, b2;
    s32 mag;
    u8 hitKind;
    u8 *name;
    u8 faction, fx, fy;
    u8 *info;
    u8 y13, x13, y14, x14;
    u8 *a, *b;
    s32 dir, opposite;
    u8 ax, bx, ay, by;
    u8 vx, vy;
    Bits *bits;
    u8 flag;
    void *saved_effect;
    void *saved_unit;
    s32 distance;

    base = lbl_80284668;
    p = arg0;
    conv = lbl_80368DD0;
    switch (p[8]) {
    case 0x24:
        saved_unit = *(void **)lbl_802EF4C8;
#if TARGET_PC /* PORT_HACKS 4a: r4 is still the caller's second argument (the parent process) */
        saved_effect = ((void *(*)(void *, void *))fn_80053AE8)(lbl_80268E40 + 0x1b8, proc);
#else
        saved_effect = fn_80053AE8(lbl_80268E40 + 0x1b8);
#endif
        fn_801475FC(lbl_80268E40 + 0x1c4, 100);
        fn_800536B0(saved_effect, *(f32 *)((u8 *)saved_unit + 4), *(f32 *)((u8 *)saved_unit + 8), *(f32 *)((u8 *)saved_unit + 12));
        break;
    case 0x2d:
        fn_8010FF24(lbl_8032BB58, p[0xd], p[0xe], 9);
        fn_8012AA90((s8)p[0xd], (s8)p[0xe], proc);
        flag = 1;
        bits = (Bits *)(*(u8 **)lbl_802EF4C8 + 0x1a5);
        bits->flags = flag;
        break;
    case 0x13:
        distance = 1;
        if (fn_80105BC0(*(u8 **)(p + 4) + 0x1bc, 0x11) &&
            fn_8000CE68((s8)fn_8003B258(*(void **)(p + 4)))) {
            distance = 0;
        }
        p[0x14] = distance;   /* always (stb r27, 0x14(r31)): fn_80027038 moves the target by it */
        if (!fn_80105BC0(*(u8 **)(p + 4) + 0x1bc, 4)) {
            if (distance >= 1) {
                fn_8003DCDC(*(void **)p, *(void **)(p + 4), 1, &x13, &y13);
                if (fn_8010FF24(lbl_8032BB58, x13, y13, 9))
                    goto blocked;
            }
            if (distance >= 2) {
                fn_8003DCDC(*(void **)p, *(void **)(p + 4), 2, &x13, &y13);
                if (fn_8010FF24(lbl_8032BB58, x13, y13, 9))
                    goto blocked;
            }
        }
        fn_8003DCDC(*(void **)p, *(void **)(p + 4), distance, &x13, &y13);
        fn_80183EAC(*(void **)p, *(void **)(p + 4), (s8)x13, (s8)y13, proc);
        break;
    blocked:
        child = fn_8000CAA0(base + 0x8c, proc);
        *(f32 *)(child + 0x30) = (s8)x13;
        *(f32 *)(child + 0x34) = (s8)y13;
        break;
    case 0x14:
        distance = 2;
        if (fn_80105BC0(*(u8 **)(p + 4) + 0x1bc, 0x11) &&
            fn_8000CE68((s8)fn_8003B258(*(void **)(p + 4)))) {
            distance = 0;
        }
        p[0x14] = distance;   /* always (stb r27, 0x14(r31)): fn_80027038 moves the target by it */
        if (!fn_80105BC0(*(u8 **)(p + 4) + 0x1bc, 4)) {
            if (distance >= 1) {
                fn_8003DCDC(*(void **)p, *(void **)(p + 4), 1, &x14, &y14);
                if (fn_8010FF24(lbl_8032BB58, x14, y14, 9))
                    goto blocked2;
            }
            if (distance >= 2) {
                fn_8003DCDC(*(void **)p, *(void **)(p + 4), 2, &x14, &y14);
                if (fn_8010FF24(lbl_8032BB58, x14, y14, 9))
                    goto blocked2;
            }
        }
        fn_8003DCDC(*(void **)p, *(void **)(p + 4), distance, &x14, &y14);
        fn_80183EAC(*(void **)p, *(void **)(p + 4), (s8)x14, (s8)y14, proc);
        break;
    blocked2:
        child = fn_8000CAA0(base + 0x8c, proc);
        *(f32 *)(child + 0x30) = (s8)x14;
        *(f32 *)(child + 0x34) = (s8)y14;
        break;
    case 0x19:
        fn_80183DEC(*(void **)p, *(void **)(p + 4), proc);
        break;
    case 0x1a:
        switch (((u8 *)&lbl_802CA518)[(s8)lbl_802EF4C8[0xf] + ((s8)lbl_802EF4C8[0x10] << 6) + 0x300d]) {
        case 1:
            p[8] = 0x24;
            saved_unit = *(void **)lbl_802EF4C8;
#if TARGET_PC /* PORT_HACKS 4a: r4 is still the caller's second argument (the parent process) */
        saved_effect = ((void *(*)(void *, void *))fn_80053AE8)(lbl_80268E40 + 0x1b8, proc);
#else
        saved_effect = fn_80053AE8(lbl_80268E40 + 0x1b8);
#endif
            fn_801475FC(lbl_80268E40 + 0x1c4, 100);
            fn_800536B0(saved_effect, *(f32 *)((u8 *)saved_unit + 4), *(f32 *)((u8 *)saved_unit + 8), *(f32 *)((u8 *)saved_unit + 12));
            break;
        case 2:
            fn_8000CAA0(base + 0xbc, proc);
            break;
        default:
            event = *(void **)(*(u8 **)p + 0x194);
            fn_8003EA24(*(void **)p, p[0xf], p[0x10]);
            fn_80183D7C(*(void **)p, event, *(s8 *)(p+0xf), *(s8 *)(p+0x10), proc);
            break;
        }
        break;
    case 0xf:
    case 0x15:
        fn_801A7794(lbl_80330EAC, *(void **)p, *(void **)(p + 4));
        fn_801A5268(lbl_80330EAC, p[8]);
        fn_80036248(lbl_80330EAC);
        fn_80033418(lbl_80330EAC + 0x8a0);
        fn_8000CAA0(base + 0x1a8, proc);
        break;
    case 0x27:
        mapEv = fn_8010FF24(lbl_8032BB58, p[0xf], p[0x10], 4);
        fn_801A73E4(lbl_80330EAC, *(void **)p, mapEv);
        fn_801A5008(lbl_80330EAC);
        fn_80033418(lbl_80330EAC + 0x8a0);
        fn_8000CAA0(base + 0x230, proc);
        break;
    case 0x2a:
    case 0x31:
        mapEv = fn_8010FF24(lbl_8032BB58, lbl_802EF4C8[0xd], lbl_802EF4C8[0xe], 7);
        ((u8 *)mapEv)[5] = ((u8 *)mapEv)[5] - 1;
        fn_8001C76C(item);
        fn_8001D818(item, fn_80019E24(((u8 *)mapEv)[4]));
        if (p[8] == 0x31) {
            fn_801A6FB4(lbl_80330EAC, *(void **)p, item);
            { u8 x0=p[0xd], x1=p[0xf];
            dy = fn_80230BCC(*(s8 *)(p+0x10) - (s8)p[0xe]);
            dx = fn_80230BCC((s8)x1 - (s8)x0); }
            *(s32 *)(lbl_80330EAC + 0xca8) = dx + dy;
            fn_800AD64C(proc);
            fn_8001C5F8(item, -1);
        } else {
            fn_801A7794(lbl_80330EAC, *(void **)p, *(void **)(p + 4));
            fn_801A7528(lbl_80330EAC, item);
            fn_801A5268(lbl_80330EAC, p[8]);
            fn_80036248(lbl_80330EAC);
            fn_80033418(lbl_80330EAC + 0x8a0);
            fn_8000CAA0(base + 0x1a8, proc);
            fn_8001C5F8(item, -1);
        }
        break;
    case 0x10:
        fn_8000CAA0(base + 0xf8, proc);
        break;
    case 0x34:
        fn_8000CAA0(base + 0xe0, proc);
        lbl_802EF4C8[8] = 4;
        break;
    case 4:
        fn_8001C7F0(*(void **)p, *(void **)fn_80037BD0(*(void **)p, *(s8 *)(p+0xa)), proc);
        break;
    case 7:
        a = *(u8 **)p;
        b = *(u8 **)(p + 4);
        ax=a[0x19e]; bx=b[0x19e]; ay=a[0x19f]; by=b[0x19f];
        if ((s8)ax < (s8)bx) dir = 2;
        else if ((s8)ax > (s8)bx) dir = 1;
        else if ((s8)ay < (s8)by) dir = 4;
        else if ((s8)ay > (s8)by) dir = 8;
        else dir = 16;
        dir = (u8)dir;
        fn_80184750(a, dir, 8, proc);
        switch (dir) {
        case 1: opposite = 2; break;
        case 2: opposite = 1; break;
        case 4: opposite = 8; break;
        case 8: opposite = 4; break;
        default: opposite = 16; break;
        }
        fn_80184750(*(void **)(p + 4), opposite, 8, proc);
        fn_800BF32C(proc);
        break;
    case 0x11:
        event = fn_80037BD0(*(void **)(lbl_802EF4C8 + 4), (s8)lbl_802EF4C8[0xa]);
        child = fn_8000CAA0(base + 0x130, proc);
        *(void **)(child + 0x54) = event;
        break;
    case 0x20:
        idx = lbl_80330708[0x50];
        lbl_80330708[0x50] = idx + 1;
        found = (void *)fn_800AA288(idx);
        if (found == 0) {
            found = (void *)fn_800AA288(idx - 1);
            if (found == 0) break;
        }
        unit = *(u8 **)lbl_802EF4C8;
        lbl_802CA518.unitMap[(s8)lbl_802EF4C8[0xd] + ((s8)lbl_802EF4C8[0xe] << 6)] = unit[0x198];
        fn_80105F0C(found, proc, 0);
        break;
    case 0x22:
        {
            saved_unit = *(void **)p;
            fn_8002AB9C(saved_unit, fn_80019E04(lbl_80268E40 + 0x1af));
            fn_801A75DC(lbl_80330EAC, *(void **)lbl_802EF4C8, -1);
            fn_801A4958(lbl_80330EAC);
            fn_8019C110(proc, fn_80026544);
        }
        break;
    case 0x21:
        saved_unit = *(void **)p;
        fn_8002AD04(saved_unit, fn_80019E04(lbl_80268E40 + 0x1a6));
        i = 0;
        hitKind = 3;
        while (i < lbl_802EF4E0[0]) {
            entry = fn_8002F658(lbl_802EF4E0, i);
            b3 = ((u8 *)entry)[3];
            b2 = ((u8 *)entry)[2];
            mag = fn_8003AFA0(*(void **)p);
            ((u8 *)entry)[0] = hitKind;
            i += 1;
            ((u8 *)entry)[1] = (u8)mag;
            ((u8 *)entry)[2] = b2;
            ((u8 *)entry)[3] = b3;
        }
        fn_801A75DC(lbl_80330EAC, *(void **)lbl_802EF4C8, -1);
        fn_801A4958(lbl_80330EAC);
        fn_8019C0C0(proc, fn_80026374);
        break;
    case 0x1e:
        fn_801A7794(lbl_80330EAC, *(void **)p, *(void **)(p + 4));
        fn_801A4958(lbl_80330EAC);
        fn_8019BD8C(proc, fn_8002626C);
        break;
    case 0x12:
    case 0x2b:
        if (lbl_802EF4C8[8] == 0x2b) {
            fn_80029C08(*(void **)lbl_802EF4C8);
            fn_801A75DC(lbl_80330EAC, *(void **)lbl_802EF4C8, -1);
        } else {
            fn_8002F728(lbl_802EF4E0);
            unit = *(u8 **)(lbl_802EF4C8 + 4);
            fn_8002F6E8(lbl_802EF4E0, unit[0x19e], unit[0x19f], unit[0x198], 0);
            fn_801A7794(lbl_80330EAC, *(void **)lbl_802EF4C8, *(void **)(lbl_802EF4C8 + 4));
        }
        fn_801A4958(lbl_80330EAC);
        fn_8019C160(proc, fn_80026194);
        break;
    case 0x1d:
        *(u32 *)(*(u8 **)p + 0x1a0) |= 0x2000;
        fn_8001C76C(item);
        fn_8001D780(item, lbl_80268E40 + 0x19a);
        fn_801A7794(lbl_80330EAC, *(void **)p, *(void **)(p + 4));
        fn_801A7528(lbl_80330EAC, item);
        fn_801A5268(lbl_80330EAC, 0xf);
        fn_80036248(lbl_80330EAC);
        fn_80033418(lbl_80330EAC + 0x8a0);
        fn_8000CAA0(base + 0x1a8, proc);
        fn_8001C5F8(item, -1);
        break;
    case 9: case 0xd: case 0xe: case 0x25: case 0x29: case 0x2c:
        fn_800BEAC0(proc, p[8], p[0xd], p[0xe]);
        break;
    case 0xa: case 0xb: case 0xc:
        if ((lbl_802EF4C8[0x13] & 0x10) && lbl_80330708[0x11] == 0)
            fn_8014D268(lbl_80330708, *(s32 *)(lbl_80330708 + 0x18) - 50);
        if (fn_800BE968(0xb, p[0xf], p[0x10]))
            lbl_802EF4C8[8] = 0xb;
        else if (fn_800BE968(0xc, p[0xf], p[0x10]))
            lbl_802EF4C8[8] = 0xc;
        if ((s8)lbl_802EF4C8[0xa] < 0) {
            saved_unit = *(void **)p;
            fn_8001C7F0(saved_unit, fn_80019E04(lbl_80268E40 + 0x1da), proc);
        } else
            fn_8001C7F0(*(void **)p, *(void **)fn_80037BD0(*(void **)p, *(s8 *)(p + 0xa)), proc);
        break;
    case 0x2e:
        vx = lbl_802EF4C8[0xd];
        vy = lbl_802EF4C8[0xe];
        mapEv = fn_8010FF24(lbl_8032BB58, vx, vy, 0xa);
        b3 = ((u8 *)mapEv)[3];
        mag = fn_80110030(mapEv);
        fn_80129CA8((s8)vx, (s8)vy, b3, mag, (s32)fn_80025F0C, proc);
        break;
    case 0x32:
    case 0x33:
        name = 0;
        if (p[8] == 0x32) {
            faction = p[0x14];
            switch (faction) {
            case 2: name = lbl_80268E40 + 0x13d; break;
            case 0: name = lbl_80268E40 + 0x148; break;
            case 3: name = lbl_80268E40 + 0x154; break;
            case 4: name = lbl_80268E40 + 0x160; break;
            }
            fy = p[0x10]; fx = p[0xf];
            info = fn_8014C5A8(lbl_80330708, 0);
            info[0] = faction;
            if ((s8)fx >= 0) info[2] = fx;
            if ((s8)fy >= 0) info[3] = fy;
        } else {
            faction = p[0x14];
            switch (faction) {
            case 1: name = lbl_80268E40 + 0x16b; break;
            case 0: name = lbl_80268E40 + 0x177; break;
            case 3: name = lbl_80268E40 + 0x183; break;
            case 4: name = lbl_80268E40 + 0x18f; break;
            }
            fy = p[0x10]; fx = p[0xf];
            info = fn_8014C5A8(lbl_80330708, 3);
            info[0] = faction;
            if ((s8)fx >= 0) info[2] = fx;
            if ((s8)fy >= 0) info[3] = fy;
        }
        if (name && fn_8000D354(name))
            fn_8011D908(name, proc);
        break;
    case 0x1b:
    case 0x1c:
        break;
    default:
        return 1;
    }
    return 0;
}
#pragma use_lmw_stmw reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_propagation off
#pragma opt_propagation reset
void fn_80027F98(void *arg0, u8 arg1) {
    s8 fn_8003A398(void *);
    void fn_800C1060(s32);
    extern u8 lbl_80367289;
    u8 t;
    u8 f;
    u8 *p;
    s32 v;

    if ((s8)*(u8 *)((u8 *)arg0 + 0x12) == 0) {
        *(u8 *)((u8 *)arg0 + 9) = *(u8 *)((u8 *)arg0 + 8);
    }
    *(u8 *)((u8 *)arg0 + 0x12) = 0;
    fn_8002297C(&lbl_802CA518);
    f = 1;
    t = (u8)(lbl_80367289 - 1);
    if (((u32)(( ~(t) | f) - ((u32)(f - t) >> 1)) >> 31) == 0) {
        f = 0;
    }
    if (f != 0) {
        fn_800C1060(0);
    }
    if ((s8)*(u8 *)((u8 *)*(void **)arg0 + 0x1A8) != 0) {
        v = fn_8003A398(*(void **)arg0);
        p = *(u8 **)arg0;
        *(u16 *)(p + 0x22E) = *(u16 *)(p + 0x22E) + (u16)(v - ((u8 *)arg0)[0x11]);
        if (arg1 == 0) {
            p = *(u8 **)arg0;
            *(s32 *)(p + 0x1A0) |= 1;
        }
    }
}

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
