// Cut from fepor-decomp unit auto__text_801F196C.c (tools/cut_fepor.py).
/* Functions from 0x801F196C to 0x801FC620, found by decomp-toolkit. */
#include "common.h"


typedef struct {
    u8 pad[0xB0];
    char *msg;
} BattlePreviewMsgSlot;

extern void *lbl_803683F4;
extern struct {
    u32 pad0;
    u32 pad4;
    u32 *pad8;
    u32 padC;
} lbl_8029B068;
extern void* fn_800C08AC(void *, s32, void *);

extern const f32 lbl_8036B910;
extern f32 lbl_8036B914;
extern const f32 lbl_8036B918;
extern f32 lbl_8036B91C;
extern f32 lbl_8036B920;
extern f32 lbl_8036B924;
extern f32 lbl_8036B928;
extern f32 lbl_8036B92C;
extern f32 lbl_8036B930;
extern const f32 lbl_8036B934;
extern f32 lbl_8036B938;
extern f32 lbl_8036B93C;
extern f32 lbl_8036B940;
extern f32 lbl_8036B944;
extern f64 lbl_8036B900;
extern f64 lbl_8036B948;
extern void* lbl_8029A8C8[];
extern void fn_80050E80(void);
extern void fn_8005C7C8(void*);
extern void fn_8003F670();
extern void fn_80013D4C(void);
extern void fn_8005BCAC(void);
extern void fn_800C4B8C(void);

extern void* lbl_80367240;
extern u16 lbl_80280B58[18];

void fn_801F196C(M2C_UNK **arg0);


void fn_801F1D70(s32 arg0);


void fn_801F1DC4(void *arg0);


void fn_801F1DD8(s32 arg0);


void fn_801F1E38(void *arg0);


void fn_801F1E78(void *arg0);


void fn_801F1E8C(void *arg0);


void fn_801F1EC4(void *arg0);


void fn_801F20A8(s32 arg0);


/* Initialize Card Link UI: place six slots, build the caption, load the panel texture. */
void fn_801F20F0(void *proc);
#pragma use_lmw_stmw on
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801F230C(void *arg0) {
    typedef struct {
        u32 unk0;
        void *msg;
        u8 tex;
        u8 pad[3];
    } CardLinkEntry_801F230C;
    typedef struct {
        u8 pad0[0x1A];
        struct {
            s16 x;
            s16 y;
            s16 alpha;
            u8 active;
            u8 pad;
        } slots[6];
    } CardLinkObj_801F230C;
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B80(u8);
    void fn_80009B8C(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    void **fn_8006EDD8(s32, s32);
    void fn_8007CB3C(void *, s32);
    void fn_8008BF68(s16, s16, s32);
    s32 *fn_8018D900(s32);
    extern u8 lbl_8027F730[];
    extern void *lbl_8029A8C8[];
    extern const f32 lbl_8036B808;
    extern const f32 lbl_8036B80C;
    extern const f32 lbl_8036B810;
    extern const f32 lbl_8036B814;
    extern const f32 lbl_8036B818;
    extern const f32 lbl_8036B81C;
    extern const f32 lbl_8036B820;
    extern const f32 lbl_8036B824;
    extern const f32 lbl_8036B828;
    extern const f32 lbl_8036B82C;
    extern const f32 lbl_8036B830;
    extern const f32 lbl_8036B834;
    extern const f32 lbl_8036B838;
    extern const f32 lbl_8036B83C;

    u8 col0[4];
    u8 col1[4];
    u8 col2[4];
    u8 col3[4];
    u8 col4[4];
    u8 col5[4];
    u8 col6[4];
    f32 f29;
    f32 f30;
    u16 w0, h0;
    u16 w1, h1;
    u16 w2, h2;
    u16 w3, h3;
    u16 w4, h4;
    u16 w5, h5;
    void *p;
    s32 i;
    u16 w;
    u16 h;
    f32 qy;
    f32 qx;
    f32 lx;
    f32 ly;
    u16 tex;
    void **pp;
    void *texp;
    s16 tmp;
    void *obj;
    s32 t;
    u16 tw;

    obj = *(void **)((u8 *)arg0 + 0x30);
    if (!(*(s32 *)obj & 1)) {
        if (*(s16 *)((u8 *)obj + 0xC) > 0) {
            (*(s16 *)((u8 *)obj + 0xC))--;
            t = 4 - *(s16 *)((u8 *)obj + 0xC);
            *(s16 *)((u8 *)obj + 8) = (s16)fn_800067BC(
                4, (f32)*(s16 *)((u8 *)obj + 0xE), (f32)*(s16 *)((u8 *)obj + 0x12),
                (f32)t, lbl_8036B808);
            *(s16 *)((u8 *)obj + 0xA) = (s16)fn_800067BC(
                4, (f32)*(s16 *)((u8 *)obj + 0x10), (f32)*(s16 *)((u8 *)obj + 0x14),
                (f32)t, lbl_8036B808);
        }
        p = obj;
        for (i = 0; i < 6; i++) {
            if (i == *(s32 *)((u8 *)obj + 4)) {
                *((u8 *)p + 0x20) = 1;
            } else {
                *((u8 *)p + 0x20) = 0;
            }
            if (*((u8 *)p + 0x20) != 0) {
                tmp = (s16)(*(s16 *)((u8 *)p + 0x1E) + 0xA);
                *(s16 *)((u8 *)p + 0x1E) = tmp;
                if (*(s16 *)((u8 *)p + 0x1E) > 0x80) {
                    *(s16 *)((u8 *)p + 0x1E) = 0x80;
                }
            } else {
                tmp = (s16)(*(s16 *)((u8 *)p + 0x1E) - 0xA);
                *(s16 *)((u8 *)p + 0x1E) = tmp;
                if (*(s16 *)((u8 *)p + 0x1E) < 0x20) {
                    *(s16 *)((u8 *)p + 0x1E) = 0x20;
                }
            }
            p = (u8 *)p + 8;
        }

        fn_8000A258();
        fn_80009D74(lbl_8036B80C, lbl_8036B80C, lbl_8036B810, lbl_8036B814);
        fn_80009B8C(0xFF);
        fn_8000A248();
        *(s32 *)col0 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 0);
        texp = *pp;
        h0 = *(u16 *)((u8 *)texp + 2);
        w0 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 0, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B80C, lbl_8036B80C, lbl_8036B80C, lbl_8036B80C);
        qy = lbl_8036B80C + (f32)w0;
        qx = lbl_8036B80C + (f32)h0;
        fn_80007818(qx, qy, qx, qy);
        fn_800076AC(col0[0], col0[1], col0[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        *(s32 *)col1 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 3);
        texp = *pp;
        h1 = *(u16 *)((u8 *)texp + 2);
        w1 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 3, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B80C, lbl_8036B81C, lbl_8036B80C, lbl_8036B80C);
        qx = lbl_8036B80C + (f32)h1;
        fn_80007818(qx, lbl_8036B81C + (f32)w1, qx, lbl_8036B80C + (f32)w1);
        fn_800076AC(col1[0], col1[1], col1[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        *(s32 *)col2 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 3);
        texp = *pp;
        h2 = *(u16 *)((u8 *)texp + 2);
        w2 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 3, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B820, lbl_8036B81C, lbl_8036B80C + (f32)h2, lbl_8036B80C);
        fn_80007818(lbl_8036B820 + (f32)h2, lbl_8036B81C + (f32)w2, lbl_8036B80C, lbl_8036B80C + (f32)w2);
        fn_800076AC(col2[0], col2[1], col2[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0xF0, 0x3D, 2, 0, 0, lbl_8036B814, lbl_8036B80C, fn_8000E0E4(lbl_8027F730 + 0x128));

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        *(s32 *)col3 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 1);
        texp = *pp;
        h3 = *(u16 *)((u8 *)texp + 2);
        w3 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 1, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B824, lbl_8036B828, lbl_8036B80C, lbl_8036B80C);
        fn_80007818(lbl_8036B824 + (f32)h3, lbl_8036B828 + (f32)w3, lbl_8036B80C + (f32)h3, lbl_8036B80C + (f32)w3);
        fn_800076AC(col3[0], col3[1], col3[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        *(s32 *)col4 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 2);
        texp = *pp;
        h4 = *(u16 *)((u8 *)texp + 2);
        w4 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 2, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B82C, lbl_8036B830, lbl_8036B80C, lbl_8036B80C);
        fn_80007818(lbl_8036B82C + (f32)h4, lbl_8036B830 + (f32)w4, lbl_8036B80C + (f32)h4, lbl_8036B80C + (f32)w4);
        fn_800076AC(col4[0], col4[1], col4[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B834);
        fn_8000A248();
        f30 = (f32)*(s16 *)((u8 *)obj + 0x18);
        f29 = (f32)*(s16 *)((u8 *)obj + 0x16);
        *(s32 *)col5 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 4);
        texp = *pp;
        h5 = *(u16 *)((u8 *)texp + 2);
        w5 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 4, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(f29, f30, lbl_8036B80C, lbl_8036B80C);
        fn_80007818(f29 + (f32)h5, f30 + (f32)w5, lbl_8036B80C + (f32)h5, lbl_8036B80C + (f32)w5);
        fn_800076AC(col5[0], col5[1], col5[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        for (i = 0; i < 6; i++) {
            fn_8000A258();
            fn_80009B80((u8)((CardLinkObj_801F230C *)obj)->slots[i].alpha);
            fn_8000A248();
            fn_8000A258();
            fn_8000A174(0, 0x13);
            fn_8000A248();
            tw = fn_80010B78(fn_8000E0E4(((CardLinkEntry_801F230C *)lbl_8029A8C8)[i].msg), -1, lbl_8036B814);
            fn_8001003C(
                (s16)((((CardLinkObj_801F230C *)obj)->slots[i].x + 0x3C) - (tw >> 1)),
                ((CardLinkObj_801F230C *)obj)->slots[i].y, 1, 1, 0,
                lbl_8036B814, lbl_8036B80C, fn_8000E0E4(((CardLinkEntry_801F230C *)lbl_8029A8C8)[i].msg));
            tex = ((CardLinkEntry_801F230C *)lbl_8029A8C8)[i].tex + 5;
            ly = (f32)(((CardLinkObj_801F230C *)obj)->slots[i].y + 0x28);
            lx = (f32)(((CardLinkObj_801F230C *)obj)->slots[i].x + 4);
            *(s32 *)col6 = *fn_8018D900(1);
            pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), tex);
            texp = *pp;
            h = *(u16 *)((u8 *)texp + 2);
            w = *(u16 *)texp;
            fn_8000A258();
            fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), tex, 0x11);
            fn_8000A248();
            fn_80007898(1);
            fn_80007838(lx, ly, lbl_8036B80C, lbl_8036B80C);
            fn_80007818(lx + (f32)h, ly + (f32)w, lbl_8036B80C + (f32)h, lbl_8036B80C + (f32)w);
            fn_800076AC(col6[0], col6[1], col6[2], 0xFF);
            fn_800075D8();
            fn_80007884();
            fn_8000A258();
            fn_80009B80(0x80);
            fn_8000A248();
        }

        fn_8000A258();
        fn_80009C0C(lbl_8036B814);
        fn_8000A248();
        fn_8000A258();
        fn_80009C0C(lbl_8036B838);
        fn_8000A248();
        fn_8008BF68(*(s16 *)((u8 *)obj + 8), *(s16 *)((u8 *)obj + 0xA), 1);
        fn_8000A258();
        fn_80009C0C(lbl_8036B83C);
        fn_8000A248();
        fn_8007CB3C((u8 *)obj + 0x50, 0);
        fn_8000A258();
        fn_80009B8C(0xFF);
        fn_8000A248();
    }
}
#pragma pop
void fn_801F2DB4(s32 arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_801F2E08(void *arg0);
#pragma pop
void fn_801F31D0(void *arg0);


void fn_801F3214(void *proc);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801F3338(void *arg0);
#pragma pop
/* Initialize an options panel: select entry list, compute layout, build title. */
void fn_801F363C(void *proc);


void fn_801F3890(void *arg0);


void fn_801F3A88(void *arg0);
#pragma cplusplus on
extern "C" void fn_801F3C1C(void *arg0);
#pragma cplusplus reset

void fn_801F3CB0(s32 arg0);


void fn_801F3D08(void *arg0);
#pragma use_lmw_stmw on
void fn_801F3E60(void *arg0);
#pragma use_lmw_stmw reset

void fn_801F52A8(s32 unused, s16 *p);


extern u8 lbl_8029B0E0[16];
void fn_801F52DC(s32 arg0);


void fn_801F5308(void* arg0);


void fn_801F5374(void* arg0);


void fn_801F53E0(void *arg0);


void fn_801F5484(void *arg0);


void fn_801F5518(s32 arg0);


/* After a card-link scan: unlock link bonuses from the found game ID, or show an error. */
void fn_801F5544(void *proc);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs on
void fn_801F5830(u8 *self);
#pragma pop
/* While waiting on a card-link scan: end when status is 2, or cancel on B. */
void fn_801F5A28(void *proc);


/* CardLink confirm prompt: A shows the result message and ends; B dismisses and jumps to 0x63. */
void fn_801F5AEC(void *proc);


void fn_801F5BAC(void);


void fn_801F5BB0(void *arg0);


void fn_801F5C04(void *arg0);


void fn_801F5C88(void *arg0);


void fn_801F5CDC(void);


void fn_801F5D08(void *arg0);
#pragma global_optimizer off
void fn_801F5D14(void *arg0);
#pragma global_optimizer on
void fn_801F5DD0(void *arg0);
#pragma opt_common_subs off
void fn_801F5E74(void *proc);
#pragma opt_common_subs on
void fn_801F5F58(void *arg0);
#pragma opt_common_subs off
#pragma global_optimizer off
void fn_801F5FE0(void *arg0);
#pragma global_optimizer on
#pragma opt_common_subs on
void fn_801F60B0(void *arg0);


void fn_801F6164(s32 unused, s32 arg1);
#pragma global_optimizer off
void fn_801F6170(void *arg0);
#pragma global_optimizer reset
void fn_801F6260(void *arg0);
#pragma opt_common_subs off
void fn_801F6294(void *arg0);
#pragma opt_common_subs reset
extern u8 lbl_8029B198[16];
void fn_801F649C(s32 arg0);


void fn_801F64C8(void);


void fn_801F64F4(s32 arg0);


void fn_801F6538(void);


void fn_801F6594(void);


void fn_801F65C8(s32 arg0);


void fn_801F661C(s32 arg0);


void fn_801F6670(void *arg0);


extern s32 lbl_80368400;
extern u8 lbl_80368404;
void fn_801F66D4(void *arg0);


/* Draw the battle preview overlay: banner quads, title, and detail panel. */
void fn_801F676C(void *proc);
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void fn_801F690C(void *arg0, f32 farg0, f32 farg1);
#pragma pop
void fn_801F7194(void *arg0);


void fn_801F7200(void *arg0);


void fn_801F726C(void *arg0);


void fn_801F72A4(void *arg0);
#pragma push
#pragma opt_propagation off
void fn_801F7434(void *arg0);
#pragma pop
void fn_801F75D4(void *arg0);


/* Layout the battle-preview caption widget and build its text from message fragments. */
void fn_801F7750(void *proc);


void fn_801F7838(s32 arg0);


void fn_801F7880(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void fn_801F7A60(void *arg0);
#pragma pop
extern u8 lbl_8029B438[16];
void fn_801F8798(s32 arg0);


s32 fn_801F87C4(void);


void fn_801F87E0(void);


void fn_801F8850(s32 arg0);
#pragma global_optimizer off
void fn_801F8880(void);
#pragma global_optimizer on
void fn_801F892C(void);


void fn_801F894C(s32 arg0);


void fn_801F897C(void);


void fn_801F89AC(void *arg0, s32 arg1);


void fn_801F8A18(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void fn_801F8A98(void *arg0);
#pragma pop

/* Compare two staff-roll units: allegiance 6 first, then chapter/battles/class id. */
u32 fn_801F8D38(void **lhs, void **rhs);
#pragma global_optimizer off
typedef struct StaffRollTexture { u8 tex[32]; u16 width; u16 height; } StaffRollTexture;

void fn_801F8E30(void *arg0);
#pragma global_optimizer on

void fn_801F9464(void);


void fn_801F9498(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_801F94D8(void *arg0);
#pragma pop
void fn_801F99C4(void *arg0);


void fn_801F9BD8(void *arg0);


void fn_801F9C8C(void *arg0);


void fn_801F9CE0(s32 arg0);


void fn_801F9D1C(s32 arg0, s32 arg1);
#pragma push
#pragma optimization_level 3
#pragma opt_lifetimes off
#pragma opt_pointer off
void *fn_801F9D50(void *arg0);
#pragma pop
void fn_801F9DC0(u32 arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801F9E00(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_801FA00C(void *arg0);
#pragma pop
#pragma global_optimizer on

void fn_801FA478(void *arg0);


void fn_801FA4B8(s32 arg0, s32 arg1);


void fn_801FA508(void *arg0);


void fn_801FA534(void *arg0);


extern const char staff_fmt[];

#pragma global_optimizer off
void fn_801FA5DC(void *proc);
#pragma global_optimizer reset
void fn_801FA874(void *arg0);


void fn_801FA8B4(void *arg0, u8 (*compare)(void *, void *));
#pragma push
#pragma peephole on
#pragma opt_propagation off
void fn_801FAA9C(void *arg0, void *arg1, u32 arg2, void *arg3);
#pragma pop
/* Grow the staff-roll vector so it can hold at least newCap elements. */
void fn_801FB048(void *arg0, u32 newCap);


void *fn_801FB1C0(void *arg0, s16 arg1);
#pragma push
#pragma opt_lifetimes off
void fn_801FB220(void **ret, s32 *list, void **start, void **end);
#pragma pop
#pragma cplusplus on
extern "C" void *fn_800C42D8(u32);
extern "C" void fn_800C428C(void *);
extern "C" char *fn_800506E0(s32, s32, void *);
extern "C" void fn_8006140C(void *);
extern "C" void fn_800616A0(void *);
extern "C" void *fn_80061870(void);
extern "C" s32 fn_800639B4(void *);
extern "C" M2C_UNK fn_8022CF78(void);
extern "C" M2C_UNK fn_80232058(void *, const char *, ...);
extern "C" void fn_801FB2EC(void **outNode, s32 *listHead, void ***insertBefore, s32 *unitPtr);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

int fn_801FB410(void *arg0);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801FB428(void *arg0, void *arg1, s32 (*compare)(void *, void *));
#pragma use_lmw_stmw reset
#pragma global_optimizer reset

#pragma peephole off
void fn_801FB548(u32 *arg0);
#pragma peephole reset
void fn_801FB580(u32 *arg0, void **arg1, void *arg2);
#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void fn_801FB5D8(s32 *arg0, u8 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma pop
u32 fn_801FB9CC(void *arg0, u16 arg1);
#pragma opt_common_subs off
#pragma global_optimizer off
s32 fn_801FB9E0(u8 *arg0);
#pragma global_optimizer reset
s32 fn_801FBAD4(s8 *arg0);
#pragma opt_common_subs on
extern u16 lbl_8029B520[];
s32 fn_801FBC30(s32 arg0);


void fn_801FBC84(void);

void fn_801FBC48(void);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void fn_801FBC84(void);
#pragma pop
s32 fn_801FBF98(s32 arg0, s32 arg1, u16 *arg2, u8 (*arg3)(s32, u16));
#pragma push
#pragma optimization_level 4
#pragma scheduling off
void fn_801FC038(void *context, void *node);
#pragma pop

void fn_801FC400(void);


void fn_801FC404(void);


void fn_801FC408(void *arg0, void *arg1);


s32 fn_801FC42C(s32 arg0);


void fn_801FC434(void);


void fn_801FC438(void);


void *fn_801FC518(void *arg0, void *arg1, s32 arg2, s32 arg3, u16 *arg4);

#pragma opt_common_subs off
void fn_801FC43C(void *arg0, void *arg1, u16 *arg2);
#pragma dont_inline on
#pragma global_optimizer off
#pragma scheduling off
void fn_801FC4F8(void *arg0, u8 *arg1);
#pragma scheduling reset
#pragma global_optimizer reset
#pragma dont_inline reset
/* Allocate and link a new RB-tree node with u16 key under parent; rebalance and return it. */
void *fn_801FC518(void *tree, void *parent, s32 asLeft, s32 setFirst, u16 *key);
#pragma use_lmw_stmw reset
extern u16 lbl_80280B58[18];
extern u16* lbl_8027F730;
extern u16* lbl_8029A910;
extern u8 lbl_8027F710[32];
extern u8 lbl_80330708[1400];

u8 fn_801F19A0(void);


u8 fn_801F1A2C(void);


u8 fn_801F1AB8(void);


u8 fn_801F1B44(void);


u8 fn_801F1BD0(void);


u8 fn_801F1C5C(void);


u8 fn_801F1CE8(void);
#include "common.h"
extern u8 lbl_8027F710[];
extern u8 lbl_80330708[];
#include "global.h"
#include "unit.h"

extern s32 strcat(void *, void *);
extern s32 strcpy(void *, void *, s32, s32);
#include "global.h"
#include "structs.h"

extern u16 lbl_80280D38[40];
