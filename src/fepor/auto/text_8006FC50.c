// Cut from fepor-decomp unit auto__MsgWin_Open.c (tools/cut_fepor.py).
/* Functions from 0x8005AE20 to 0x80072408, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#pragma cplusplus on
struct UiSelectionHandler {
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
virtual void v13() = 0;
virtual void select(void *, void *) = 0;
virtual void deselect(void *, void *) = 0;
};
#pragma cplusplus reset

typedef struct MaterialColor { u8 r, g, b, a; } MaterialColor;


static inline u8 *GActor_FindAnimation(u8 *p) {
    while (p) {
        u8 *anim = *(u8 **)(p + 0x44);
        if (anim) return anim;
        p = *(u8 **)(p + 4);
    }
    return 0;
}

typedef struct {
    s32 at0[16];
    s32 at40[8];
    s32 at60[8];
    s32 at80[16];
} StagePool;

/* Structure definition for the argument passed to fn_80063A14*/
typedef struct {
    void* unk0;
    void* unk4;
    void* unk8;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    void* unk20;
    void* unk24;
    void* unk28;
    void* unk2C;
    void* unk30;
    s32 unk34;
} SomeStruct;

struct UnkStruct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};

extern u16 lbl_80330708[1400];
extern f32 lbl_803692E0;
extern f32 lbl_80369300;
extern f32 lbl_8036930C;
extern f64 lbl_803692C0;
extern f32 lbl_803692B8;
extern u16 jumptable_80285D18[];
extern char lbl_8026B590[];
extern f32 lbl_803691E0;
extern f32 lbl_803691E4;
extern f32 lbl_803691E8;
extern u8 lbl_8026B658[];

static inline u8 *FindEntryByName(char *name) {
    extern u8 lbl_802F04E0[];
    s32 strcmp();
    u8 *e;
    char *start;
    u32 hash;
    s32 i;

    if (*name == '/') {
        name++;
    }
    start = name;
    hash = 0;
    while (*name != 0) {
        if (*name >= 'A' && *name <= 'Z') {
            *name += 0x20;
        }
        hash = *name++ + hash * 37;
    }
    for (i = 0, e = lbl_802F04E0; i < 0x400; i++, e += 0x7C) {
        if (hash == *(u32 *)(e + 0x2C) && strcmp(start, e) == 0) {
            return lbl_802F04E0 + i * 0x7C;
        }
    }
    return NULL;
}

static inline u32 FindUnk48(void *arg0) {
    u32 temp;
    void *current = arg0;
    while (current != NULL) {
        temp = M2C_FIELD(current, u32 *, 0x48);
        if (temp != 0U) {
            return temp;
        }
        current = M2C_FIELD(current, void **, 4);
    }
    return 0U;
}

static inline u32 CalcUnk48Size(u32 found) {
    s16 t = M2C_FIELD(M2C_FIELD(found, void **, 0x48), s16 *, 0xA);
    return (((t * 12) + 31) & ~31) / 2 * 2;
}

static inline u32 AddUnk48Size(u32 base, void *node) {
    void *current = node;

    while (current != NULL) {
        u32 temp = M2C_FIELD(current, u32 *, 0x48);
        if (temp != 0U) {
            return base + CalcUnk48Size(temp);
        }
        current = M2C_FIELD(current, void **, 4);
    }
    return base + CalcUnk48Size(0);
}

#pragma use_lmw_stmw on

#pragma use_lmw_stmw off

#pragma global_optimizer off

static inline u32 HashString(u8 *s) {
    u32 hash;
    u8 b;
    hash = 0;
    while ((b = *s, (s8)b != 0)) {
        hash += b;
        s++;
        hash <<= 4;
    }
    return hash;
}

static inline u32 ColFromHash(u32 hash) {
    extern u32 lbl_802F03A8[0x4D];
    u32 *p;
    s32 i;
    s32 ctr;
    p = lbl_802F03A8;
    i = 0;
    for (ctr = 0x4D; ctr != 0; ctr--) {
        if (hash == *p) {
            switch (i) {
            case 9:
            case 0x21:
                return 0x1C;
            default:
                return (u8)i;
            }
        }
        p++;
        i++;
    }
    return 0;
}

#pragma use_lmw_stmw on

#pragma optimization_level reset
#pragma use_lmw_stmw off

#pragma optimization_level 4

#pragma optimization_level reset

extern void *lbl_803672F4;

/* Return whether the named file is ready: load-done (0x2000) or absent (0x8000). */

void fn_8005C8D8();

/* Forever drain the FileCache async work ring, sleeping when empty. */

/* After DVD load: optionally start ARAM DMA (flag 8), else expand buffer / spawn archive children and mark load-done. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
/* Return the byte size of the named file-cache entry, or 0 if absent. */

/* Return 1 if a file-cache entry with this name exists, else 0. */

#pragma no_register_save_helpers on
#pragma use_lmw_stmw on

/* Mark the named file-cache entry as relocated (flags |= 0x4000). */

#pragma opt_common_subs off

#pragma opt_common_subs reset

#pragma global_optimizer off

#pragma global_optimizer on
void fn_8005D690(u8 *);
/* Look up a file-cache entry by path/name and release it. */

#pragma global_optimizer off

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma global_optimizer reset
/* Drop one ref on a file-cache entry; when the count hits zero, cancel loads, wait, and free it. */

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer on

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma dont_inline on

#pragma dont_inline reset

#pragma use_lmw_stmw reset

#pragma dont_inline reset

#pragma global_optimizer off

#pragma global_optimizer on

#pragma peephole off

#pragma peephole on

extern u32 fn_80065E88(s32, s32);
extern void fn_80065E68(u32);

#pragma global_optimizer off
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
#pragma global_optimizer reset
static inline u32 GetListField44(void *p) {
    while (p != NULL) {
        u32 v = *(u32 *)((u8 *)p + 0x44);
        if (v != 0) {
            return v;
        }
        p = *(void **)((u8 *)p + 4);
    }
    return 0;
}

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma inline_depth(8)
#pragma scheduling off

#pragma inline_max_size(48)
#pragma scheduling on
#pragma auto_inline off

#pragma auto_inline reset
#pragma inline_max_size reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma opt_common_subs off

#pragma opt_common_subs reset
static inline void *GActor_FindNode_Model(void *p) {
    for (; p; p = M2C_FIELD(p, void **, 4)) {
        void *v = M2C_FIELD(p, void **, 0x40);
        if (v) return v;
    }
    return 0;
}

void fn_800062CC(void *, void *, s32);
void fn_800062EC(void *, void *, s32);
void fn_80062920(void *, s32, f32 *, u8 *, void *, void *);
void fn_80063614(void *, void *, s16, f32 *, f32);
void C_QUATMtx(f32 *, void *);
void C_QUATSlerp(f32 *, f32 *, f32 *, f32);
#pragma inline_depth(0)

#pragma inline_depth(8)

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma inline_depth(8)

static inline void *fn_800639B4_Body(void *res, char *p) {
    M2C_UNK fn_80063A14(M2C_UNK);
    if (!(fn_8005C6A0(p) & 0x4000)) {
        fn_80063A14((M2C_UNK)res);
        fn_8005C5A8(p);
    }
    return res;
}
#pragma cplusplus on
extern "C" void fn_80063A14(SomeStruct *);

#pragma inline_depth(0)
#pragma cplusplus off

extern f32 lbl_803691E4;
extern f32 lbl_8036920C;

void *fn_8005C84C(s32);

#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma optimization_level 2
/* Walk a node chain and accumulate each node's euler rotations (degrees) into out, using the node's axis order. */

#pragma optimization_level 4
#pragma inline_depth(3)
#pragma use_lmw_stmw on

#pragma optimization_level reset

#pragma optimization_level 4

#pragma inline_depth(0)

static inline void *fn_80065EE8_Body(void *res, char *p) {
    void fn_80065F48(void *);
    if (!(fn_8005C6A0(p) & 0x4000)) {
        fn_80065F48(res);
        fn_8005C5A8(p);
    }
    return res;
}
#pragma inline_depth(4)

#pragma inline_depth(0)

#pragma optimization_level 2

#pragma optimization_level reset

#pragma optimization_level 3

#pragma optimization_level reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma scheduling off

#pragma scheduling reset

#pragma peephole off

#pragma peephole on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma global_optimizer off

#pragma global_optimizer reset

/* Build default 640x480 ortho, reset view/pos matrices, and apply camera scissor/viewport/projection to GX.*/

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma use_lmw_stmw on

#pragma opt_loop_invariants off

/* Set GX cull mode from material mirror flag (0x1000) and node cull bits (0x1800). */

#pragma use_lmw_stmw on

/* Compute material color/alpha and bind it to GX channel + optional TEV stages. */

#pragma global_optimizer off
#pragma push
#pragma optimization_level 4

#pragma pop
#pragma global_optimizer off

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer off

#pragma global_optimizer on

#pragma global_optimizer on

extern u16 lbl_80285E88[0x20];

#pragma global_optimizer off

#pragma global_optimizer on

#pragma use_lmw_stmw on
#pragma inline_depth(3)


#pragma use_lmw_stmw on

void GXSetNumChans(s32);
void GXClearVtxDesc(void);
void GXSetVtxDescv(s32 *);
void GXSetVtxAttrFmtv(s32, s32 *);
/* Build GX vtx-desc and attr-fmt lists from format flags, then apply them. */

#pragma global_optimizer off
#pragma fp_contract off

#pragma optimization_level 4
#pragma fp_contract on
#pragma global_optimizer reset

#pragma use_lmw_stmw on

/* Apply GX blend, Z-mode, and channel-update state from a material's flag word. */

#pragma optimization_level 1

#pragma optimization_level reset

#pragma use_lmw_stmw on

#pragma optimization_level 3

#pragma optimization_level reset

/* True if s contains _pat_ (or, if pat is null, if s is _..._). Used by fn_8006135C. */

#pragma use_lmw_stmw on
/* Set up GX fifos and VI render mode; reuse existing demo XFB pointers. */

#pragma use_lmw_stmw reset

extern s32 lbl_8036732C;
extern u32 lbl_80367334;
extern s32 lbl_803682A0;
extern f32 lbl_803692C8;
extern f64 lbl_803692D0;
extern f32 lbl_803692CC;
/* Enable DEMO GP hang stats (non-zero limit) or disable them (0); program GX FIFO for the overlay. */

#pragma global_optimizer off

#pragma global_optimizer on

#pragma global_optimizer off

#pragma global_optimizer reset
extern void fn_8005D2CC(u32);

#pragma global_optimizer off

#pragma global_optimizer off
#pragma opt_strength_reduction off

#pragma opt_strength_reduction on
#pragma global_optimizer on

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
/* Begin Prim2D for a UiWin: transform, fade-tinted color, and lock/pause alpha. */

#pragma cplusplus reset

void fn_8006FBE4(s32 arg0, u32 arg1, u32 arg2, u32 arg3);


#if TARGET_PC
void fn_8006FC50(void *arg0, void *fe9_r4) {
#else
void fn_8006FC50(void *arg0) {
#endif
    u16 fn_8008B1B0(s32, s32);
    void *fn_800C42AC(s32);
    void fn_800C426C(void *);
    void strcpy(char *, char *);
    s32 strlen(char *);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007124(void *);
    void fn_80007884(void);
    s32 fn_800102BC(s32, f32);
    extern f32 lbl_803692E0;
    extern f64 lbl_803692E8;
    extern f32 lbl_803692FC;
    extern f32 lbl_80369300;
#pragma cplusplus on
    struct Obj {
        u8 pad[4];
        virtual char *v0() = 0;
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
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual s32 v16() = 0;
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
        virtual void v27() = 0;
        virtual void v28() = 0;
        virtual void v29() = 0;
    };
    char *buf = 0;
    char *line = 0;
    Obj *self;
    char *p;
    f32 posX;
    f32 posY;
    char c;

    self = (Obj *)arg0;
#if TARGET_PC /* r4 (the caller's second argument) passes through to this virtual (asm: r4 untouched before the bctrl; the callee reads it); a call without it leaves x1 garbage on the host (monkey campaign 9) */
    fe9_vcall<void>((void *)self, 0x4, 0x7C, fe9_r4);
#else
    self->v29();
#endif
    fn_8008B1B0(0, 0);
    buf = (char *)fn_800C42AC(strlen(self->v0()) + 1);
    line = buf;
    strcpy(buf, self->v0());
    posX = (f32)(s16)self->v16();
    posY = lbl_803692FC;
    fn_8000A258();
    fn_80009C0C(lbl_80369300);
    fn_8000A174(0, 0x13);
    fn_8000A248();
    for (p = buf; (c = *p) != 0; p++) {
        if ((s8)c == 0xA) {
            *p = 0;
            fn_80007898(6);
            fn_80007858(posX, posY);
            fn_800076AC(0, 0, 0, 0xFF);
            fn_80007124(line);
            fn_80007884();
            posY += (f32)(fn_800102BC(-1, lbl_803692E0) + 2);
            line = p + 1;
        }
    }
    fn_80007898(6);
    fn_80007858(posX, posY);
    fn_800076AC(0, 0, 0, 0xFF);
    fn_80007124(line);
    fn_80007884();
    fn_800C426C(buf);
    fn_8000A258();
    fn_80009C0C(lbl_803692E0);
    fn_8000A248();
#pragma cplusplus reset
}

#pragma push
#pragma opt_propagation off
void fn_8006FE44(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus off
#pragma pop
void fn_80070018(s32 arg0, u32 arg1, u32 arg2, u32 arg3);


void fn_80070084(void *arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma cplusplus reset


extern u8 lbl_80366DE9;
u8 fn_800701E0(s32 arg0, s32 arg1, u8 arg2);


void fn_800701FC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


u32 fn_800703C4(void);


s32 fn_800703D4(void);
#pragma cplusplus on
extern "C" void fn_800703DC(void *arg0, void *arg1);
#pragma push
#pragma optimization_level 4
#pragma cplusplus on
extern "C" void fn_800704F0(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus off
#pragma pop
#pragma cplusplus off
void fn_80070678(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80070798(u8 *self, u8 *arg1);
#pragma cplusplus on
#pragma cplusplus reset


extern u16 lbl_80286860[];
void fn_800708B0(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_800708F8(void *win, void *state);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *fn_8000B908(u8);
#pragma cplusplus on
extern "C" void fn_80070B3C(void *arg0, void *arg1);
#pragma cplusplus reset
extern "C" void fn_80070BF4(s32 arg0, void *arg1);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80070C24(void *arg0, s32 arg1, void *arg2);
#pragma cplusplus on
extern "C" void fn_80070C98(void *win, void *state);
#pragma cplusplus reset

#pragma cplusplus reset
void fn_80070EDC(void);
#pragma cplusplus on
extern "C" s32 fn_80070EE0(void *arg0, s32 unused, s32 arg2);
#pragma cplusplus reset
void fn_80070F3C(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80070F54(void *self, void *unit, f32 x, f32 y);
#pragma cplusplus reset

void fn_80071410(s32 unused, void *arg1, f32 f1, f32 f2);
#pragma cplusplus on
extern "C" void fn_8007149C(void *self, u8 *list, u8 *data, u8 mode, f32 x, f32 y);

extern "C" M2C_UNK fn_8000A258();
extern "C" M2C_UNK fn_8000A248();
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" void fn_8008B464(s32, s32, s32);
extern "C" void fn_80071740(void *arg0, s32 arg1, f32 x, f32 y);


extern "C" void fn_800717EC(void *arg0, s32 color, s32 alpha, s32 texId, s32 flags, f32 x, f32 y, f32 z);
#pragma inline_depth(0)
#pragma cplusplus reset
void fn_800719E4(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset

void fn_80071B34(void);


void fn_80071B54(void);


void fn_80071B88(void);
#pragma cplusplus on
extern "C" void fn_80071BC0(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset
void fn_80071CE8(void *arg0, void *arg1);


/* Average obj screen pos toward its linked gfx entity, then draw the route icon. */
void fn_80071D28(void *unused, void *obj);


void fn_80071E0C(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80071F5C(void *unused, void *win);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80072088(void *arg0, void *arg1);


void fn_800720C8(s32 unused, void *arg1);


void fn_80072100(void *arg0, void *arg1);


s32 fn_80072150(void);


u32 fn_80072160(void);


void fn_80072170(void *arg0);


s32 fn_80072194(void);


s32 fn_8007219C(void);


s32 fn_800721A4(void);


s32 fn_800721AC(void);


void fn_800721B4(void *arg0);


s32 fn_800721D8(void);


s32 fn_800721E0(void);


s16 fn_800721E8(void *arg0);


void *fn_800721F0(void);


s32 fn_80072200(void);


s32 fn_80072208(void);


s32 fn_80072210(void);


s32 fn_80072218(void);


s16 fn_80072220(void *arg0);


s16 fn_80072228(void *arg0);


s32 fn_80072230(void);


f32 fn_80072238(void);


void *fn_80072240(void);


void *fn_80072250(void);


void *fn_80072260(void);


s32 fn_80072270(void);


s32 fn_80072278(void);


s32 fn_80072280(void);


s32 fn_80072288(void);


s32 fn_80072290(void);
#pragma cplusplus on
extern "C" s16 fn_80072298(void *arg0);

extern "C" s16 fn_800722DC(void *arg0);
#pragma cplusplus reset
s32 fn_80072320(void);


s32 fn_80072328(u8 *arg0);


s32 fn_8007234C(void);


s32 fn_80072354(void);


s32 fn_8007235C(void);


s32 fn_80072364(void);


s32 fn_8007236C(void);


s32 fn_80072374(void);


s32 fn_8007237C(void);


s32 fn_80072384(void);


s32 fn_8007238C(void);


s32 fn_80072394(void);


s32 fn_8007239C(void);


void *fn_800723A4(void);


void *fn_800723B4(void);


s32 fn_800723C4(void);


s32 fn_800723CC(void);


s32 fn_800723D4(void);


s32 fn_800723DC(void);


void fn_800723E4(void *arg0);

extern void *lbl_803672F8;

extern u8 lbl_80366DE9;
extern struct Unit {
    /* Some fields are guessed based on usage and context of similar structs */
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
} Unit; 
#include "common.h"
#include "global.h"

extern u16 lbl_8026B980[8];
#include "common.h"
#include "global.h"
extern f32 lbl_803692E0;
extern f32 lbl_80369310;
extern f32 lbl_80369314;
extern f32 lbl_80369318;
extern f32 lbl_8036931C;
extern f32 lbl_80369320;
extern f32 lbl_80369324;
extern f32 lbl_80369328;
extern f32 lbl_8036932C;
extern f32 lbl_80369330;
extern f32 lbl_80369334;
extern f32 lbl_80369338;
extern u8 lbl_80330EAC[];

extern u8 lbl_8030F4E0[];
extern u8 lbl_803672EB;
extern u32 lbl_803672EC;
extern s32 RunQueueBits_80368518;
extern s32 RunQueueHint_8036851C;
extern void *RunQueue_80339478[256];
/* Functions from 0x8005AE20 to 0x80072408, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
} Struct_80067304;

typedef struct { f32 x, y, z; } Vec3f_67304;
extern Vec3f_67304 lbl_8026B744;
extern Vec3f_67304 lbl_8026B750;
extern f32 lbl_80369224;
extern f32 lbl_80369228;
extern s32 lbl_8036C444;
extern s32 lbl_8036C448;
#include "common.h"
#include "global.h"

extern f32 lbl_803692E0;
extern f32 lbl_803692F8;
extern f64 lbl_803692E8;
#include "global.h"

extern f32 lbl_803692F0;
#include "common.h"
#include "global.h"

extern s32 lbl_80366DDC;
extern f32 lbl_80369248;
extern const s32 lbl_8026B75C[3];
#include "common.h"
#include "global.h"

extern void GXReadXfRasMetric(s32* a, s32* b, s32* c, s32* d);
extern void GXGetGPStatus(void* a, void* b, u8* c, u8* d, void* e, s32 f, s32 g, s32 h);
extern void OSReport(const char* fmt, ...);
extern char lbl_8026B990[];
#include "common.h"
#include "global.h"

extern f32 lbl_803691E0;
extern f32 lbl_80369200;
extern f32 lbl_80369208;
#include "common.h"
#include "structs.h"

extern f32 lbl_80369218;
extern f32 lbl_8036921C;
extern u8 lbl_8026B6E8[];
