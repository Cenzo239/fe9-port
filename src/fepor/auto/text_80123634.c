// Segment 0x80123634-0x80123988 of fepor unit text_80120CCC (tools/carve.py).
/* Functions from 0x80120CCC to 0x80127D80, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void * fn_800E2CF4__pt(void *, void *, void *) __asm__(FE9_SYM_PFX "fn_800E2CF4");
#endif

typedef struct SkyVector { f32 x, y, z; } SkyVector;
typedef struct SkyProc {
 u8 pad[0x30];
 void *parent;
 s32 skyIndex;
 SkyVector position;
 f32 scale;
 f32 speed;
} SkyProc;

extern f64 lbl_8036A2C8;

typedef struct {
    s32 field_0x84;
} SomeStruct;

extern f32 lbl_8036A30C;
volatile f32 GXRegs_8036A30C[0x800] : 0xCC010000;

void fn_80120CCC(u16 *arg0);


void fn_80120CE0(void *arg0);


void fn_80120CFC(u16 *flags);


void fn_80120DD4(void *arg0, s32 arg1);


/* Ease the target object's tint (+0x41) toward the end value; clear when done. */
void fn_80120E4C(void *proc);
#pragma global_optimizer off
#pragma peephole on
#pragma scheduling on
void fn_80120F0C(void);
#pragma scheduling on
#pragma peephole on
#pragma global_optimizer on

void fn_80120F94(void);
#pragma global_optimizer off
void fn_80120FE8(void *arg0, s16 arg1, s16 arg2, s32 arg3);
#pragma global_optimizer on
/* Draw the tooltip balloon sprite and its text when UI input is idle. */
void fn_801210CC(void *tip);


void fn_80121328(void *arg0);


void fn_80121338(void *arg0);


void fn_801213EC(void *arg0);
#pragma opt_unroll off
#pragma opt_common_subs off
#pragma global_optimizer off
void fn_80121414(void);
#pragma global_optimizer on

void fn_801214A4(void);
#pragma opt_common_subs reset
#pragma opt_unroll reset
#pragma global_optimizer on
void fn_80121630(void *arg0);
#pragma global_optimizer on

#pragma cplusplus on
extern "C" void fn_80121754(void);
#pragma cplusplus reset

void fn_801217AC(void);


void fn_801218B4(void *proc);


extern u8 lbl_8032BDE8[16];
void fn_80121A70(void);


int fn_80121A98(void *arg0);


void fn_80121D30(void);


void fn_80121D60(void *arg0, u8 *arg1);


void fn_80122000(void *arg0);


void fn_8012205C(void *arg0);


void fn_801220B8(void *arg0);


void fn_80122114(void *arg0, u8 arg1);


void fn_80122170(void *arg0, void *arg1, u16 arg2);


void fn_801221E4(s32 arg0);


void fn_80122238(void *arg0, void *parent);


void fn_801222A4(void *arg0, void *parent);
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
typedef struct { u8 x0; u8 pad[0x3f]; void *x40; } It_80122314;
typedef struct { u8 pad0[0x30]; It_80122314 *items[5]; s8 x44; s8 count; s8 x46, x47; u8 x48, x49; } P_80122314;
static inline void Set_80122314(It_80122314 *q, u8 v) { q->x0 = v; q->x40 = q; }
static inline void Clr_80122314(P_80122314 *p, u8 v) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->items[i]) Set_80122314(p->items[i], v);
    }
    p->x46 = 0; p->x47 = 0; p->x48 = 0;
}
void fn_80122314(u8 *o);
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

void fn_80122450(void *talk, void *parent, u8 flag);


void fn_80122524(void *arg0);


void fn_801225D4(void *arg0, void *parent);


void fn_801226D0(void *arg0, void *parent);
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
typedef struct { u8 x0; u8 pad[0x3f]; void *x40; } It_80122780;
typedef struct { u8 pad0[0x30]; It_80122780 *items[5]; u8 x44; s8 count; u8 x46, x47, x48; } P_80122780;
static inline void Set_80122780(It_80122780 *q, u8 v) { q->x0 = v; q->x40 = q; }
static inline void Clr_80122780(P_80122780 *p, u8 v) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->items[i]) Set_80122780(p->items[i], v);
    }
    p->x46 = 0; p->x47 = 0; p->x48 = 0;
}
void fn_80122780(u8 *o);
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

extern struct efUnit* lbl_80367A58;
/* the 0 stored in the loop is an inline's constant argument (`li r4, 0; mr r3, r4`) */
static inline void fn_8012282C_set(void *arg0, u8 v) {
    u8 *entry; u8 *walk; u8 *p; s32 i;
    p = *(u8 **)((u8 *)arg0 + 0x30);
    for (i = 0, walk = p; i < *(s8 *)(p + 0x45); walk += 4, i++) {
        entry = *(u8 **)(walk + 0x30);
        if (entry) { entry[0] = v; *(u8 **)(entry + 0x40) = entry; }
    }
    p[0x46] = 0; p[0x47] = 0; p[0x48] = 0;
}
void fn_8012282C(struct efUnit* arg0);
#pragma peephole off
#pragma dont_inline on
#pragma dont_inline reset
#pragma peephole reset


extern u8 lbl_80290288[16];
void *fn_80122998(s32 arg0);


u8 fn_801229C4(u8 *arg0);


void fn_801229F8(void *arg0);


void fn_80122A2C(void *arg0, u8 arg1);


void fn_80122A74(s32 unused, s16 *p);


void fn_80122AA8(void *arg0);


void fn_80122C84(void *arg0);


void *fn_80122CE0(void *arg0);


void fn_80122DD0(void *arg0, s16 arg1, s16 arg2);


void fn_80122DEC(void *arg0, s32 arg1, s16 arg2, s16 arg3);


void fn_80122DFC(void *arg0, s8 arg1);


void fn_80122E04(void *arg0, s8 arg1, s8 arg2);


void fn_80122E10(void *arg0, s16 arg1);


void fn_80122E18(void *arg0, s8 arg1);


void fn_80122E20(void *arg0, s8 arg1);


void fn_80122E28(void *arg0, s16 arg1, s16 arg2);


void fn_80122E34(void *arg0, u32 arg1);


extern u16 lbl_8028E090[];
void *fn_80122E80(void *arg0, s16 arg1);
#pragma use_lmw_stmw on
void fn_80122F04(void *arg0, void *arg1);
#pragma use_lmw_stmw on
void fn_80123034(void *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1);
#pragma use_lmw_stmw reset

void fn_8012323C(void *arg0);


void fn_801232F4(void *arg0, f32 farg0, f32 farg1);


void fn_80123300(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_80123308(void *arg0, s32 arg1);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80123634(void *arg0) {
    struct Obj {
        u8 pad[0x40];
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
        virtual void v11() = 0;
        virtual void v12() = 0;
        u8 pad2[0x28];
        f32 f6c;
        f32 f70;
        f32 f74;
    };
    Obj *self = (Obj *)arg0;

    self->v12();
    if (self->f6c < self->f70) {
        self->f6c = self->f6c + self->f74;
        if (self->f6c >= self->f70) {
            self->f6c = self->f70;
        }
    } else if (self->f6c > self->f70) {
        self->f6c = self->f6c - self->f74;
        if (self->f6c <= self->f70) {
            self->f6c = self->f70;
        }
    }
}
#pragma cplusplus reset
void *fn_801236CC(void *arg0, void *arg1, void *arg2) {
    void fn_800E2CF4(u8 *, void *, void *);
    void fn_800C9ABC(void *, void *, void *);
    void fn_800C8DCC(void *, void *, void *);
    void fn_800C96F8(void *, void *, u32);
    void fn_800C9A60(void *, s32);
    s32 fn_800C9400(void *, u32, u32, char *, u32);
    s32 fn_800E7FB4(void *, void *);
    u32 strlen(const char *);
    extern u8 lbl_802902E8[];
    extern u8 lbl_80274DB0[];
    extern const f32 lbl_8036A2F8;
    extern const f32 lbl_8036A2E8;

    typedef struct {
        u32 size;
        u32 cap;
        char *data;
    } String;

    typedef struct {
        void *unk00;
        u8 pad04[0x3C];
        void *vtable;
        u8 pad44[0x10];
        String str54;
        s32 unk60;
        s32 unk64;
        s32 unk68;
        f32 unk6C;
        f32 unk70;
        f32 unk74;
        f32 unk78;
        f32 unk7C;
        f32 unk80;
        f32 unk84;
        f32 unk88;
        f32 unk8C;
        s32 unk90;
        s32 unk94;
    } Obj;

    typedef struct {
        char pad[0x2B];
        char left[4];
    } LeftTbl;

    char spC0[0x20];
    char spA0[0x20];
    char sp80[0x20];
    char sp60[0x20];
    String sp54;
    String sp48;
    String sp3C;
    String sp30;
    String sp24;
    String sp18;
    u8 sp14[4];
    u8 sp10[4];
    u8 spC[4];
    u8 sp8[4];
    void *saved;
    Obj *path;
    Obj *self;
    Obj *buf;
    char *left;
    u32 len;
    f32 t0;
    f32 t1;

    path = (Obj *)arg2;
    self = (Obj *)arg0;
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_800E2CF4__pt(arg0, arg1, arg2);
#else
    fn_800E2CF4(arg0, (void *)arg1, (void *)arg2);
#endif
    self->vtable = lbl_802902E8;

    self->str54.size = 0;
    self->str54.cap = 0;
    self->str54.data = 0;
    self->str54.cap = 0;

    saved = self->unk00;

    sp54.cap = 0;
    sp48.cap = 0;
    sp54.size = 0;
    sp54.data = 0;
    sp54.cap = 0;
    sp48.size = 0;
    sp48.data = 0;
    sp48.cap = 0;

    fn_800C9ABC(&sp3C, lbl_80274DB0 + 0x12, &sp14);
    fn_800C8DCC(spC0, path, &sp3C);
    buf = (Obj *)spC0;
    fn_800C96F8(&self->str54, buf, strlen((char *)buf));
    fn_800C9A60(&sp3C, -1);

    fn_800C9ABC(&sp30, lbl_80274DB0 + 0x1A, &sp10);
    fn_800C8DCC(spA0, path, &sp30);
    buf = (Obj *)spA0;
    fn_800C96F8(&sp48, buf, strlen((char *)buf));
    fn_800C9A60(&sp30, -1);

    fn_800C9ABC(&sp24, lbl_80274DB0 + 0x1F, &spC);
    fn_800C8DCC(sp80, path, &sp24);
    self->unk68 = *(s32 *)sp80;
    fn_800C9A60(&sp24, -1);

    t1 = lbl_8036A2F8;
    self->unk6C = t1;
    self->unk70 = t1;
    t0 = lbl_8036A2E8;
    self->unk74 = t0;
    self->unk78 = t0;
    self->unk80 = t0;
    self->unk7C = t0;
    self->unk84 = t0;
    self->unk88 = t0;
    self->unk8C = t0;
    self->unk90 = 0;

    fn_800C9ABC(&sp18, lbl_80274DB0 + 0x23, &sp8);
    fn_800C8DCC(sp60, path, &sp18);
    self->unk94 = *(s32 *)sp60;
    fn_800C9A60(&sp18, -1);

    len = strlen(((LeftTbl *)lbl_80274DB0)->left);
    left = (char *)(lbl_80274DB0 + 0x2B);
    if (fn_800C9400(&sp48, 0, sp48.size, left, len) == 0) {
        self->unk64 = 1;
    } else {
        self->unk64 = 0;
    }
    self->unk60 = fn_800E7FB4(saved, &self->str54);
    fn_800C9A60(&sp48, -1);
    fn_800C9A60(&sp54, -1);
    return self;
}

void fn_8012391C(void *arg0) {
    void *fn_8000C0C0(void *);
    void fn_8000C60C(void *);
    void fn_80123988(void *);
    extern u8 lbl_80290408[];
    extern u8 lbl_8036728A;
    void *temp_r3;
    void *ptr;

    temp_r3 = fn_8000C0C0(lbl_80290408);
    if (temp_r3 == NULL || *(s32 *)((u8 *)temp_r3 + 0x34) != lbl_8036728A) {
        ptr = *(void **)((u8 *)arg0 + 0x30);
        if (ptr != NULL) {
            fn_8000C60C(ptr);
        }
        *(void **)((u8 *)arg0 + 0x30) = NULL;
        fn_80123988(arg0);
    }
}

#pragma global_optimizer on
#pragma scheduling on
void fn_80123988(SkyProc *self);
#pragma scheduling on
#pragma optimization_level reset
#pragma global_optimizer on

s32 fn_80123BA8(void);


void fn_80123BE8(void);


void fn_80123BEC(void *arg0);


void fn_80123C2C(void *arg0);


void fn_80123CA0(void *arg0);


void fn_80123CFC(void *);
#pragma use_lmw_stmw on
void fn_80123D1C(void *arg0);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_80124424(void *self);


void fn_801246FC(void *arg0);


void fn_801248E4(void *arg0);
#pragma use_lmw_stmw on
#pragma peephole off
void fn_8012497C(void *arg0);
#pragma peephole reset
void fn_80124E58(void *arg0, f32 *arg1, f32 *arg2);
#pragma use_lmw_stmw reset

void fn_80125130(void *arg0);


/* Set up GX point sprites and draw each particle in the FX list (pos + alpha). */
void fn_80125388(void *arg0);


void fn_801255D4(void *arg0);


void fn_80125624(void *arg0);


void fn_80125818(void *arg0);


void fn_801258E4(void *arg0);


void fn_80125AE0(void *arg0);
#pragma scheduling off
void fn_80125B94(void *arg0);
#pragma scheduling on
s32 fn_80125BB0(void);


void fn_80125DD8(void *arg0);


void fn_80125E5C(void *arg0);


void fn_80125EB8(void *arg0);
#pragma global_optimizer off
void fn_80125F3C(void *arg0);
#pragma global_optimizer reset
void fn_80125FC8(void *arg0);


void fn_8012600C(void *arg0);


void fn_8012601C(void *arg0);


void fn_80126050(void *arg0);


void fn_80126074(void *arg0);


void fn_801260D4(void);


void fn_801260E4(void *arg0);


extern u8 lbl_80290480[16];
void fn_80126184(void);


void fn_801261AC(s32 arg0);
#pragma global_optimizer off
void fn_80126204(void);
#pragma global_optimizer on
void fn_801262A8(s32 arg0);


/* Register tutorial/script command names and their handlers. */
void fn_801262F0(void);


u8 fn_80126830(void);


void fn_8012684C(s8 arg0);


u8 fn_8012687C(void);


void fn_8012688C(s8 arg0);


void fn_8012689C(s32 arg0);


void fn_801268D4(s32 arg0);


void fn_8012690C(s32 arg0);


void fn_80126944(void);


extern u16 lbl_80290564[];
s32 fn_80126A60(void);


void fn_80126A98(s32 arg0);


void fn_80126B34(s32 arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80126C44(void);


void fn_80126C54(void *arg0);


s32 fn_80126C90(void);


s32 fn_80126CB4(void);


s32 fn_80126CE8(void);


s32 fn_80126D0C(void);


s32 fn_80126D40(u8 arg0);


s32 fn_80126D78(u8 arg0);


s32 fn_80126DB0(u8 arg0);


s32 fn_80126DE8(u8 arg0);


s32 fn_80126E20(void);


extern u16 lbl_8029053C[];
s32 fn_80126E50(void);


extern u16 lbl_80290528[];
s32 fn_80126E80(void);


s32 fn_80126EB0(s32 arg0, s32 arg1);


s32 fn_80126F34(char *);


s32 fn_80126F58(s32);


s32 fn_80126F7C(void);


s32 fn_80126FA0(s32 arg0);


s32 fn_80127000(void *arg0);


s32 fn_80127028(void);


s32 fn_80127054(void);


void fn_80127084(void);


void *fn_801270A4(void);


void fn_80127150(void *arg0);


void fn_80127170(s32 arg0);


void fn_801271B0(s32 arg0);


void fn_80127594(void *arg0);


s32 fn_801275BC(s32 arg0);


void fn_8012767C(void);
#pragma global_optimizer off
void fn_80127700(void *self);
#pragma global_optimizer on
s32 fn_801278EC(void);


s32 fn_80127918(void);


s32 fn_801279D4(void);


s32 fn_80127A00(void);


void fn_80127AC4(void);


u8 fn_80127B50(s32 arg0);


s32 fn_80127BA8(void *arg0);


void *fn_80127C48(void);


void fn_80127C70(void);


void fn_80127C74(void);


void fn_80127C78(void *arg0);


void fn_80127CDC(void);


extern u32 lbl_80367110;
#include "common.h"

extern f32 lbl_8036A278;
extern f32 lbl_8036A27C;
extern f32 lbl_8036A280;
extern f32 lbl_8036A284;
extern f32 lbl_8036A288;
extern f32 lbl_8036A28C;
extern f32 lbl_8036A290;
extern f32 lbl_8036A294;
extern f32 lbl_8036A298;
extern f64 lbl_8036A2A0;

extern s32 *fn_8018D900(s32);
extern void fn_80007124(void *);
extern void fn_80007668(s32 *);
extern void fn_800076AC(s32, s32, s32, s32);
extern void fn_80007790(f32, f32, f32, f32);
extern void fn_80007858(f32, f32);
extern void fn_80007884(void);
extern void fn_80007898(s32);
extern void fn_80009B8C(u8);
extern void fn_80009B98(void);
extern void fn_80009BC0(void *, s32);
extern void fn_80009D74(f32, f32, f32, f32);
extern void fn_8000A174(s32, s32);
extern void fn_8000A248(void);
extern void fn_8000A258(void);
extern void fn_80057020(u32);
extern void fn_80057860(s32);
extern s32 sprintf(void *, void *, s32);
extern s32 strrchr(void *, s32);

void fn_80121D30(void);
#include "common.h"
extern f32 lbl_8036A30C;
extern f32 lbl_8036A35C;
extern f32 lbl_8036A3B8;
extern s32 lbl_80274F68[2];
extern u8 lbl_8036728A;
extern void* jumptable_80290434[];
extern f32 lbl_8036A308;
extern f32 lbl_8036A30C;
extern void *lbl_80274F74;
extern void *lbl_80367A68;
#include "global.h"
#include "unit.h"

extern u32* gUnitStructs; // lbl_80367240
extern u8* gSomeGlobal;
