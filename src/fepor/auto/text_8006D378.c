// Cut from fepor-decomp unit auto__text_8005F84C.c (tools/cut_fepor.py).
/* Functions from 0x8005AE20 to 0x80072408, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#pragma push
#pragma inline on
static inline s32 Material_TakeSlot(u8 *count, s32 *ids)
{
    u8 index = *count;
    *count = index + 1;
    return ids[index];
}
#pragma pop
static inline void GMaterial_InsertSlot688D4(u32 value, u32 *slots) {
    u32 entry;
    s32 j;
    for (j=0;j<8;j++) {
        entry=slots[j];
        if (entry==value) break;
        if (!entry) { slots[j]=value; break; }
    }
}

static inline void *GActor_FindInherited(void *p, u32 offset) {
    while (p) {
        void *matrices = *(void **)((u8 *)p + offset);
        if (matrices) return matrices;
        p = *(void **)((u8 *)p + 4);
    }
    return 0;
}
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
static inline u8 GActor_HasFrameEvent(u8 *actor) {
    s32 i;
    for (i = 0; i < 2; i++, actor += 4) {
        if (*(u16 *)(actor + 0x7C) == 4) return 1;
        if (*(u16 *)(actor + 0x7E) == 4) return 1;
    }
    return 0;
}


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

void fn_8005F84C(void *arg0);


void fn_8005F894(void *arg0, s32 arg1);


void fn_8005F8E4(void *arg0);


u16 fn_8005F92C(void *arg0,u16 *arg1);
#pragma global_optimizer off
s32 fn_8005F9B8(u8 *arg0, u32 arg1);
#pragma global_optimizer reset
s32 fn_8005FA14(void *arg0, s32 arg1);
#pragma inline_depth(8)
#pragma scheduling off
void fn_8005FA94(void *arg0, s32 arg1);
#pragma inline_max_size(48)
#pragma scheduling on
#pragma auto_inline off
void fn_8005FC74(u8 *self, void *arg1, s32 arg2);
#pragma auto_inline reset
#pragma inline_max_size reset
void fn_8005FEE8(void *arg0, f32 frame);
#pragma cplusplus on
#pragma cplusplus reset
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma inline_depth(8)
#pragma opt_dead_code off
void fn_80060060(void *arg0);
#pragma pop

s32 fn_80060440(void *arg0);


f32 fn_80060460(void *arg0);


f32 fn_80060468(void *arg0);


u32 fn_80060470(void *arg0);


u32 fn_8006049C(void *arg0);


u32 fn_800604C8(void *arg0);


u32 fn_800604F4(void *arg0);


u32 fn_80060520(void *arg0);


u32 fn_800605E0(void *arg0);


u32 fn_8006060C(void *arg0);


u32 fn_80060638(void *arg0);


u32 fn_80060664(void *arg0);


u32 fn_80060690(void *arg0);
#pragma push
#pragma optimization_level 2
void fn_800606BC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
#pragma push
#pragma opt_common_subs off
void fn_800608AC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
#pragma push
#pragma optimization_level 4
void fn_800609DC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
f32 fn_80060BA4(u8 *actor, s32 index);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
void fn_80060F70(void *actor, s32 index, f32 *out);
#pragma opt_common_subs reset
static inline void *GActor_FindNode_Model(void *p) {
    for (; p; p = M2C_FIELD(p, void **, 4)) {
        void *v = M2C_FIELD(p, void **, 0x40);
        if (v) return v;
    }
    return 0;
}

s32 fn_8006135C(void *arg0, void *name);


void fn_8006140C(void *arg0);


void fn_800616A0(void *arg0);


s32 fn_80061824(s32 arg0);


void *fn_80061870(void);


int fn_800618E4(void *arg0);


void fn_800062CC(void *, void *, s32);
void fn_800062EC(void *, void *, s32);
void fn_80062920(void *, s32, f32 *, u8 *, void *, void *);
void fn_80063614(void *, void *, s16, f32 *, f32);
void C_QUATMtx(f32 *, void *);
void C_QUATSlerp(f32 *, f32 *, f32 *, f32);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
#pragma inline_depth(0)
void fn_80061A08(void *arg0);
#pragma pop
#pragma push
#pragma optimization_level 4
void fn_80062920(void *arg0, s32 arg1, f32 *arg2, u8 *arg3, void *arg4, void *arg5);
#pragma pop
void fn_80063614(void *arg0, void *arg1, s16 arg2, f32 *arg3, f32 farg0);
#pragma opt_strength_reduction reset
void fn_80063934(u32);
#pragma inline_depth(8)
M2C_UNK fn_80063954(char *arg0);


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
extern "C" void *fn_800639B4(char *arg0);
#pragma inline_depth(0)
#pragma cplusplus off
void fn_80063A14(SomeStruct *arg0);


f32 fn_80063C2C(void **arg0, s32 arg1, f32 frame);


f32 fn_80063EC8(void **arg0, s32 arg1, f32 frame);


extern f32 lbl_803691E4;
extern f32 lbl_8036920C;
f32 fn_80064164(void **arg0, s32 arg1, f32 frame);


f32 fn_80064400(void **arg0, s32 arg1, f32 frame);


f32 fn_8006469C(void **arg0, s32 arg1, f32 frame);


void *fn_8005C84C(s32);
#pragma push
#pragma opt_dead_code off
u8 fn_80064938(void **arg0, s32 arg1, void *arg2, f32 frame);
#pragma pop
u8 fn_80064BBC(void *arg0, s32 arg1, void *arg2, f32 farg0);


void fn_80064C4C(void *arg0, void *arg1, f32 frame);


s32 fn_80064F24(s16 *arr, s32 key, s32 n);


s32 fn_80064FC4(u16 *a,u16 *b,u16 *out);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
s32 fn_800651FC(void ***arg0, u16 *out, f32 lo, f32 hi);
#pragma pop
#pragma global_optimizer reset
s32 fn_800653C8(void ***arg0, u16 *out);
#pragma global_optimizer off

#pragma global_optimizer off
s32 fn_80065484(void ***arg0, s32 arg1, u16 arg2);
#pragma global_optimizer reset
s32 fn_8006555C(void ***arg0, s32 arg1, u32 arg2);


void *fn_80065634(void ***arg0, s32 arg1);
#pragma optimization_level 2
/* Walk a node chain and accumulate each node's euler rotations (degrees) into out, using the node's axis order. */
void *fn_800656C8(void *node, void *out);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma dont_inline off
#pragma auto_inline on
#pragma inline_max_size(1000)
#pragma inline_depth(2)
void fn_80065AF8(s32 arg0, void *arg1, void *arg2, void *arg3);
#pragma inline_depth(0)
#pragma pop

#pragma optimization_level 4
void fn_80065E68(u32);
#pragma inline_depth(0)
u32 fn_80065E88(s32 arg0, s32 arg1);

static inline void *fn_80065EE8_Body(void *res, char *p) {
    void fn_80065F48(void *);
    if (!(fn_8005C6A0(p) & 0x4000)) {
        fn_80065F48(res);
        fn_8005C5A8(p);
    }
    return res;
}
#pragma inline_depth(4)
void *fn_80065EE8(char *arg0);
#pragma inline_depth(0)

#pragma optimization_level 2
void fn_80065F48(void *arg0);
#pragma optimization_level reset
void fn_80066124(u32 arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_800661A8(void *arg0);
#pragma pop
void fn_80066D00(s32 mode);


void fn_80066F64(void);
#pragma optimization_level 3
void fn_80067058(void);
#pragma optimization_level reset
void fn_8006720C(void *arg0);
#pragma global_optimizer off
void fn_80067304(void *arg0);
#pragma push
#pragma optimization_level 3
#pragma pop
#pragma global_optimizer reset
void fn_800673E4(void *arg0, void *arg1);


void *fn_80067440(s32 arg0);
#pragma scheduling off
void fn_80067460(void *arg0);
#pragma scheduling reset
s32 fn_80067478(void);


void fn_80067480(void);


void fn_80067490(s32 type);
#pragma peephole off
void fn_800675C8(void *arg0);
#pragma peephole on
s32 fn_800675E0(void);
#pragma push
#pragma opt_propagation off
void fn_800675E8(void *arg0);
#pragma pop
void fn_80067708(s32 arg0, s32 arg1, void *arg2, void *arg3);
#pragma use_lmw_stmw reset
void fn_8006785C(s32 arg0, void *arg1, void *arg2);
#pragma global_optimizer off
void fn_80067984(void *camIn);
#pragma global_optimizer reset
void fn_80067C48(void *camIn, f32 farg0, f32 farg1);


void fn_80067DA4(void *camIn);


/* Build default 640x480 ortho, reset view/pos matrices, and apply camera scissor/viewport/projection to GX.*/
void fn_80067EDC(void *camIn);


void *fn_80067FD0(void);


s32 fn_80067FDC(void);


void fn_80067FE8(void *arg0, void *arg1, void *arg2);


void fn_8006805C(f32 arg0, f32 arg1);
#pragma global_optimizer off
void fn_80068070(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
#pragma global_optimizer reset
void fn_800680AC(u16 arg0, u16 arg1, u16 arg2, u16 arg3);


void fn_800680D0(void *arg0, u8 arg1);


void fn_80068124(void *source, void *dest);


void *fn_8006826C(s32 arg0);


s32 fn_80068548(void);


void fn_80068550(s32 arg0);
#pragma push
#pragma optimization_level 4
void fn_80068558(void *arg0, void *arg1, void *arg2);
#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
#pragma dont_inline off
#pragma auto_inline on
#pragma inline_max_size(1000)
#pragma inline_depth(8)
s32 fn_800688D4(void *arg0, void *arg1, u32 arg2, s32 arg3);
#pragma pop
s32 fn_80068CFC(void *arg0, s32 arg1);


s32 fn_80068D84(void *arg0, s32 arg1, void *arg2, void *arg3);


/* Set GX cull mode from material mirror flag (0x1000) and node cull bits (0x1800). */
void fn_80069010(s32 *mat, void *node);
#pragma push
#pragma opt_common_subs off
void fn_800690D4(void *arg0, void *arg1, void *arg2);
#pragma pop
void fn_80069354(void *arg0, void **arg1, void *arg2, void *arg3, void *arg4);
#pragma pop
/* Compute material color/alpha and bind it to GX channel + optional TEV stages. */
s32 fn_80069810(void *mat, s32 animCtx, void *matParam, void *obj);


void fn_80069C7C(void);
#pragma global_optimizer off
#pragma push
#pragma optimization_level 4
void fn_80069C98(void);
#pragma pop
#pragma global_optimizer off
void *fn_80069CFC(void);
#pragma global_optimizer off
void *fn_80069D58(void);
#pragma global_optimizer reset
u8 fn_80069DB4(void);
#pragma global_optimizer off
void *fn_80069DBC(void);
#pragma global_optimizer off
void *fn_80069E18(void);
#pragma global_optimizer on

#pragma global_optimizer on
u8 fn_80069E74(void);


extern u16 lbl_80285E88[0x20];
s32 fn_80069E7C(void);
#pragma global_optimizer off
void *fn_80069EA8(void);
#pragma global_optimizer on
void fn_80069F04(s32 arg0);
#pragma use_lmw_stmw on
#pragma inline_depth(3)


#pragma use_lmw_stmw on
void fn_80069F2C(s32 mode, void *node);

s32 fn_8006A374(void);


s32 fn_8006A37C(void);


void fn_8006A384(s32 *arg0);


void GXSetNumChans(s32);
void GXClearVtxDesc(void);
void GXSetVtxDescv(s32 *);
void GXSetVtxAttrFmtv(s32, s32 *);
/* Build GX vtx-desc and attr-fmt lists from format flags, then apply them. */
void fn_8006A6C8(s32 format, u8 fracA, u8 fracB, u8 texFrac, u8 useFracA);


void fn_8006A930(void *node, void *actor, s32 work);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
#pragma fp_contract off
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
#pragma fp_contract off
#pragma opt_lifetimes off
void fn_8006B39C(void *node, void *actor, s32 work);
#pragma pop
#pragma global_optimizer off
#pragma fp_contract off
void fn_8006C100(f32 *src, f32 *dst);
#pragma optimization_level 4
#pragma fp_contract on
#pragma global_optimizer reset

#pragma use_lmw_stmw on
void fn_8006C2A4(void *arg0,s32 arg1);

void fn_8006C6F8(void *arg0);


/* Apply GX blend, Z-mode, and channel-update state from a material's flag word. */
void fn_8006C748(void *mat, s32 pass);


void fn_8006C944(u32 *arg0);


void fn_8006C9E8(u32 *arg0);




void fn_8006CA68(void *arg0);


void fn_8006CA8C(void *arg0);


void fn_8006CAB0(s32 arg0);
#pragma push
#pragma optimization_level 1
#pragma opt_common_subs off
void fn_8006CAD4(u32 *node);
#pragma pop
void fn_8006CC6C(s32 arg0);
#pragma push
#pragma opt_propagation off
void *fn_8006CCBC(char *name, s32 flags);
#pragma pop
void *fn_8006CE14(char *name);
#pragma use_lmw_stmw on
void fn_8006CF60(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
#if TARGET_PC
#include "fe9/gekko.h"
/* Host: CPU envelope skinning without the locked cache and the paired-single kernels
   (fn_8006D828 blends up to n palette matrices with u8 weights through GQR7; fn_8006D54C /
   fn_8006D66C transform quantized xyz triples through GQR6: per unit a position (rotated and
   translated) then 1 or 3 directions (rotated only); checked against the exact asm of
   fn_8006D54C.c). The envelope batches (0x18 bytes:
   u16 matrix[4], u8 weight[4], s32 offset, u16 size, u8 vertex offset, u8 n, u16 count2,
   u16 count4) and the vertex blocks are big-endian model data (GX reads the result). */
void OSReport(const char *, ...);
static f32 fe9_skin_ld(const u8 *p) {
    u8 t[4];
    u32 ty = (fe9_gqr[6] >> 16) & 7;
    if (ty == 5 || ty == 7) { t[0] = p[1]; t[1] = p[0]; }
    else if (ty == 4 || ty == 6) t[0] = p[0];
    else { t[0] = p[3]; t[1] = p[2]; t[2] = p[1]; t[3] = p[0]; }
    return fe9_psq_l(t, 6);
}
static void fe9_skin_st(u8 *p, f32 v) {
    u8 t[4];
    u32 ty = fe9_gqr[6] & 7;
    fe9_psq_st(t, v, 6);
    if (ty == 5 || ty == 7) { p[0] = t[1]; p[1] = t[0]; }
    else if (ty == 4 || ty == 6) p[0] = t[0];
    else { p[0] = t[3]; p[1] = t[2]; p[2] = t[1]; p[3] = t[0]; }
}
static s32 fe9_skin_qsz(u32 ty) { return ty == 4 || ty == 6 ? 1 : ty == 5 || ty == 7 ? 2 : 4; }
static void fe9_skin_xf(f32 m[3][4], u8 *p, s32 units, s32 per) {
    s32 lq = fe9_skin_qsz((fe9_gqr[6] >> 16) & 7), sq = fe9_skin_qsz(fe9_gqr[6] & 7);
    u8 *in = p, *out = p;
    s32 i, k;
    /* fn_8006D66C (per 4) with a single unit takes its short path: only the position and the
       first direction are transformed, the other two stay as loaded (in place) */
    s32 lim = per == 4 && units == 1 ? 2 : per;
    for (i = 0; i < units; i++) {
        for (k = 0; k < lim; k++) {
            f32 x = fe9_skin_ld(in), y = fe9_skin_ld(in + lq), z = fe9_skin_ld(in + 2 * lq);
            f32 t = k == 0 ? 1.0f : 0.0f;
            in += 3 * lq;
            fe9_skin_st(out, m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3] * t);
            fe9_skin_st(out + sq, m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3] * t);
            fe9_skin_st(out + 2 * sq, m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3] * t);
            out += 3 * sq;
        }
    }
}
void fn_8006D378(s32 arg0) {
    u32 fn_80060638(void *);
    u32 fn_80060520(void *);
    u32 fn_80060470(void *);
    void fn_8006D52C(u32);
    void fn_8006D53C(u32);
    static u8 lc[0x2000];
    u8 *mesh, *entry;
    u32 tex, vtx, base;
    s32 i, n, k, r, c;
    {
        u8 *gs = (u8 *)fe9_p32(fn_80060638((void *)arg0));
        if (gs == NULL || *(u32 *)(gs + 0x48) == 0) {
            /* no envelope block (seen with the player phase effect model): the console would
               read through a null pointer; skip, report once */
            static int once;
            if (!once++) OSReport("fe9: fn_8006D378: model %x without envelope block, skinning skipped\n", gs ? fe9_c32(gs) : 0);
            return;
        }
        mesh = (u8 *)fe9_p32(*(u32 *)(gs + 0x48));
    }
    tex = fn_80060520((void *)arg0);
    {   /* the renderer may still have to read these vertices for the last picture (gx_aurora.cpp) */
        void fe9_gfx_skin_write(const void *p);
        fe9_gfx_skin_write(fe9_p32(tex));
    }
    vtx = fn_80060470((void *)arg0);
    entry = (u8 *)fe9_p32(*(u32 *)mesh);
    base = *(u32 *)(mesh + 4);
    fn_8006D52C((mesh[0xc] << 8) + 7);
    fn_8006D53C(0x804);
    /* fn_8006D52C / fn_8006D53C (upstream TARGET_PC models, PR #8) keep GQR6 / GQR7 in
       skinPcGqr6 / skinPcGqr7 (r8005F84C/skin_pc.h); the skinning here reads the host GQR model */
    {
        extern u32 skinPcGqr6, skinPcGqr7;
        fe9_gqr[6] = skinPcGqr6;
        fe9_gqr[7] = skinPcGqr7;
    }
    n = *(s16 *)(mesh + 8);
    for (i = 0; i < n; i++, entry += 0x18) {
        f32 m[3][4];
        u32 off = fe9_ld32(entry + 0xC);
        u32 size = ((u32)fe9_ld16(entry + 0x10) + 0x1F) & ~0x1Fu;
        if (size > sizeof(lc)) size = sizeof(lc);
        for (r = 0; r < 3; r++)
            for (c = 0; c < 4; c++)
                m[r][c] = 0.0f;
        for (k = 0; k < entry[0x13] && k < 4; k++) {
            /* one matrix: used as it is (the kernel skips the weight) */
            f32 w = entry[0x13] <= 1 ? 1.0f : fe9_psq_l(entry + 8 + k, 7);
            f32 *src = (f32 *)fe9_p32(vtx) + fe9_ld16(entry + 2 * k) * 12;
            for (r = 0; r < 3; r++)
                for (c = 0; c < 4; c++)
                    m[r][c] += w * src[r * 4 + c];
        }
        __builtin_memcpy(lc, fe9_p32(base + off), size);
        fe9_skin_xf(m, lc + entry[0x12], fe9_ld16(entry + 0x14), 2);
        fe9_skin_xf(m, lc + entry[0x12], fe9_ld16(entry + 0x16) >> 1, 4);
        __builtin_memcpy(fe9_p32(tex + off), lc, size);
    }
}
#else
void fn_8006D378(s32 arg0) {
    u32 fn_80060638(void *);
    u32 fn_80060520(void *);
    u32 fn_80060470(void *);
    void fn_8006D52C(s32);
    void fn_8006D53C(s32);
    void fn_8006D54C(s32, s32, s32, u16);
    void fn_8006D66C(s32, s32, s32, u16);
    void fn_8006D828(s32, void *, void *, s32);
    void LCLoadBlocks(s32, s32, s32);
    void LCStoreBlocks(s32, s32, s32);
    void LCQueueWait(s32);
    s32 tex;
    s32 vtx;
    u8 *mesh;
    u8 *entry;
    s32 i;
    mesh = *(u8 **)((u8 *)fn_80060638((void *)arg0) + 0x48);
    tex = fn_80060520((void *)arg0);
    entry = *(u8 **)mesh;
    vtx = fn_80060470((void *)arg0);
    fn_8006D52C((mesh[0xc] << 8) + 7);
    fn_8006D53C(0x804);
    LCLoadBlocks(0xE0000000, *(s32 *)(mesh + 4) + *(s32 *)(entry + 0xc), (s32)(*(u16 *)(entry + 0x10) + 0x1f) / 32);
    for (i = 0; i < *(s16 *)(mesh + 8) - 1;) {
        LCLoadBlocks(0xE0000000 + (((i + 1) & 1) << 12), *(s32 *)(mesh + 4) + *(s32 *)(entry + 0x24), (s32)(*(u16 *)(entry + 0x28) + 0x1f) / 32);
        fn_8006D828(vtx, entry, entry + 8, entry[0x13]);
        LCQueueWait(1);
        arg0 = 0xE0000000 + ((i & 1) << 12);
        fn_8006D54C(0, arg0 + entry[0x12], arg0 + entry[0x12], *(u16 *)(entry + 0x14));
        fn_8006D66C(0, arg0 + entry[0x12], arg0 + entry[0x12], *(u16 *)(entry + 0x16));
        LCStoreBlocks(tex + *(s32 *)(entry + 0xc), arg0, (s32)(*(u16 *)(entry + 0x10) + 0x1f) / 32);
        i++;
        entry += 0x18;
    }
    fn_8006D828(vtx, entry, entry + 8, entry[0x13]);
    arg0 = 0xE0000000 + ((i & 1) << 12);
    fn_8006D54C(0, arg0 + entry[0x12], arg0 + entry[0x12], *(u16 *)(entry + 0x14));
    fn_8006D66C(0, arg0 + entry[0x12], arg0 + entry[0x12], *(u16 *)(entry + 0x16));
    LCStoreBlocks(tex + *(s32 *)(entry + 0xc), arg0, (s32)(*(u16 *)(entry + 0x10) + 0x1f) / 32);
}
#endif
#pragma pop
#pragma optimization_level reset
asm void fn_8006D52C(register u32 type);


asm void fn_8006D53C(register u32 type);


void fn_8006D54C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_8006D66C(s32 arg1, s32 arg2, s32 arg3);


asm void fn_8006D828(register void *mats, register u16 *idx, register u8 *weights, register s32 n);


void fn_8006D8E8(s32 arg0);


s32 fn_8006D910(s32 arg0, s32 arg1);


s32 fn_8006D948(s32 arg0);


/* True if s contains _pat_ (or, if pat is null, if s is _..._). Used by fn_8006135C. */
s32 fn_8006D980(char *s, char *pat);


void fn_8006DA5C(s32 *arg0, s32 arg1);


int fn_8006DA64(void *arg0, int arg1, int arg2);
#pragma use_lmw_stmw on
/* Set up GX fifos and VI render mode; reuse existing demo XFB pointers. */
void fn_8006DA98(void *rmode);
#pragma push
#pragma opt_propagation off
void fn_8006DDDC(void);
#pragma pop
void fn_8006DFD8(void);
#pragma pop

void fn_8006E478(void);


extern s32 lbl_8036732C;
extern u32 lbl_80367334;
extern s32 lbl_803682A0;
extern f32 lbl_803692C8;
extern f64 lbl_803692D0;
extern f32 lbl_803692CC;
/* Enable DEMO GP hang stats (non-zero limit) or disable them (0); program GX FIFO for the overlay. */
void fn_8006E568(u32 hangLimit);


s32 fn_8006E650(void);


s32 fn_8006E658(void);


void fn_8006E660(void);
#pragma global_optimizer off
void fn_8006E748(void);
#pragma global_optimizer on
void fn_8006E838(void *arg0);


s32 fn_8006EB9C(void);


s32 fn_8006EBA4(void *arg0, s32 arg1);
#pragma global_optimizer off
void fn_8006EBC4(void *arg0, void *arg1, void *arg2, u32 arg3, s32 arg4);

void fn_8006ECCC(void *arg0, void *tex, s32 idx);
#pragma global_optimizer reset
extern void fn_8005D2CC(u32);
void fn_8006EDA0(s32 *arg0);


s32 fn_8006EDD8(void *arg0, s32 arg1);
#pragma global_optimizer off
int fn_8006EDE8(void *arg0, void *arg1, int arg2);

void fn_8006EEFC(void *arg0, void *arg1);


void fn_8006F00C(s8 arg0);


s32 fn_8006F014(void);
#pragma global_optimizer off
#pragma opt_strength_reduction off
void fn_8006F020(void *arg0, void *arg1, void *arg2, void *arg3);
#pragma opt_common_subs off
void fn_8006F09C(s32 arg0, s32 arg1, s32 arg2);
#pragma opt_common_subs on