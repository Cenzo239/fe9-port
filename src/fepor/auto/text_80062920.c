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
void fn_80062920(void *arg0, s32 arg1, f32 *arg2, u8 *arg3, void *arg4, void *arg5)
{
    void PSMTXIdentity(void *);
    void PSMTXCopy(void *, void *);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    void PSMTXQuat(void *, f32 *);
    void fn_8006DA64(void *, s32, void *);
    extern f32 lbl_803691E4;
    extern f32 lbl_803691E8;
    extern u8 lbl_8026B658[];

    f32 m108[12];
    f32 mD8[12];
    f32 mA8[12];
    f32 m78[12];
    f32 m48[12];
    f32 m18[12];
    f32 q[4];
    s32 flags;
    s32 order;

    if (arg1 & 0x10) {
        if (arg4 != NULL) {
            PSMTXCopy(arg4, mD8);
        } else {
            flags = *(s32 *)((u8 *)arg5 + 0xC);
            if (flags & 1) {
                f32 rx, ry, rz;
                rz = arg2[5];
                ry = arg2[4];
                rx = arg2[3];
                order = *(u16 *)((u8 *)arg0 + 0xEE);
                PSMTXIdentity(mD8);
                switch (order) {
                case 1:
                    if (lbl_803691E4 != rx) {
                        PSMTXRotRad(mD8, 0x58, lbl_803691E8 * rx);
                    }
                    if (lbl_803691E4 != ry) {
                        PSMTXRotRad(m78, 0x59, lbl_803691E8 * ry);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    if (lbl_803691E4 != rz) {
                        PSMTXRotRad(m78, 0x5A, lbl_803691E8 * rz);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    break;
                case 2:
                    if (lbl_803691E4 != ry) {
                        PSMTXRotRad(mD8, 0x59, lbl_803691E8 * ry);
                    }
                    if (lbl_803691E4 != rz) {
                        PSMTXRotRad(m78, 0x5A, lbl_803691E8 * rz);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    if (lbl_803691E4 != rx) {
                        PSMTXRotRad(m78, 0x58, lbl_803691E8 * rx);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    break;
                case 3:
                    if (lbl_803691E4 != rz) {
                        PSMTXRotRad(mD8, 0x5A, lbl_803691E8 * rz);
                    }
                    if (lbl_803691E4 != rx) {
                        PSMTXRotRad(m78, 0x58, lbl_803691E8 * rx);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    if (lbl_803691E4 != ry) {
                        PSMTXRotRad(m78, 0x59, lbl_803691E8 * ry);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    break;
                case 4:
                    if (lbl_803691E4 != rx) {
                        PSMTXRotRad(mD8, 0x58, lbl_803691E8 * rx);
                    }
                    if (lbl_803691E4 != rz) {
                        PSMTXRotRad(m78, 0x5A, lbl_803691E8 * rz);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    if (lbl_803691E4 != ry) {
                        PSMTXRotRad(m78, 0x59, lbl_803691E8 * ry);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    break;
                case 5:
                    if (lbl_803691E4 != ry) {
                        PSMTXRotRad(mD8, 0x59, lbl_803691E8 * ry);
                    }
                    if (lbl_803691E4 != rx) {
                        PSMTXRotRad(m78, 0x58, lbl_803691E8 * rx);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    if (lbl_803691E4 != rz) {
                        PSMTXRotRad(m78, 0x5A, lbl_803691E8 * rz);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    break;
                case 6:
                    if (lbl_803691E4 != rz) {
                        PSMTXRotRad(mD8, 0x5A, lbl_803691E8 * rz);
                    }
                    if (lbl_803691E4 != ry) {
                        PSMTXRotRad(m78, 0x59, lbl_803691E8 * ry);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    if (lbl_803691E4 != rx) {
                        PSMTXRotRad(m78, 0x58, lbl_803691E8 * rx);
                        PSMTXConcat(m78, mD8, mD8);
                    }
                    break;
                default:
                    fn_8006DA64(lbl_8026B658 + 0x1B, 0xED, lbl_8026B658 + 0x23);
                    break;
                }
            } else if (flags & 2) {
                q[0] = arg2[0x6C / 4];
                q[1] = arg2[0x70 / 4];
                q[2] = arg2[0x74 / 4];
                q[3] = arg2[0x78 / 4];
                PSMTXQuat(mD8, q);
            }
        }
        if (arg1 & 0x40) {
            f32 rx2, ry2, rz2;
            rz2 = arg2[0x2C / 4];
            ry2 = arg2[0x28 / 4];
            rx2 = arg2[0x24 / 4];
            order = *(u16 *)((u8 *)arg0 + 0xEE);
            PSMTXIdentity(mA8);
            switch (order) {
            case 1:
                if (lbl_803691E4 != rx2) {
                    PSMTXRotRad(mA8, 0x58, lbl_803691E8 * rx2);
                }
                if (lbl_803691E4 != ry2) {
                    PSMTXRotRad(m48, 0x59, lbl_803691E8 * ry2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                if (lbl_803691E4 != rz2) {
                    PSMTXRotRad(m48, 0x5A, lbl_803691E8 * rz2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                break;
            case 2:
                if (lbl_803691E4 != ry2) {
                    PSMTXRotRad(mA8, 0x59, lbl_803691E8 * ry2);
                }
                if (lbl_803691E4 != rz2) {
                    PSMTXRotRad(m48, 0x5A, lbl_803691E8 * rz2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                if (lbl_803691E4 != rx2) {
                    PSMTXRotRad(m48, 0x58, lbl_803691E8 * rx2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                break;
            case 3:
                if (lbl_803691E4 != rz2) {
                    PSMTXRotRad(mA8, 0x5A, lbl_803691E8 * rz2);
                }
                if (lbl_803691E4 != rx2) {
                    PSMTXRotRad(m48, 0x58, lbl_803691E8 * rx2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                if (lbl_803691E4 != ry2) {
                    PSMTXRotRad(m48, 0x59, lbl_803691E8 * ry2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                break;
            case 4:
                if (lbl_803691E4 != rx2) {
                    PSMTXRotRad(mA8, 0x58, lbl_803691E8 * rx2);
                }
                if (lbl_803691E4 != rz2) {
                    PSMTXRotRad(m48, 0x5A, lbl_803691E8 * rz2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                if (lbl_803691E4 != ry2) {
                    PSMTXRotRad(m48, 0x59, lbl_803691E8 * ry2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                break;
            case 5:
                if (lbl_803691E4 != ry2) {
                    PSMTXRotRad(mA8, 0x59, lbl_803691E8 * ry2);
                }
                if (lbl_803691E4 != rx2) {
                    PSMTXRotRad(m48, 0x58, lbl_803691E8 * rx2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                if (lbl_803691E4 != rz2) {
                    PSMTXRotRad(m48, 0x5A, lbl_803691E8 * rz2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                break;
            case 6:
                if (lbl_803691E4 != rz2) {
                    PSMTXRotRad(mA8, 0x5A, lbl_803691E8 * rz2);
                }
                if (lbl_803691E4 != ry2) {
                    PSMTXRotRad(m48, 0x59, lbl_803691E8 * ry2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                if (lbl_803691E4 != rx2) {
                    PSMTXRotRad(m48, 0x58, lbl_803691E8 * rx2);
                    PSMTXConcat(m48, mA8, mA8);
                }
                break;
            default:
                fn_8006DA64(lbl_8026B658 + 0x1B, 0xED, lbl_8026B658 + 0x23);
                break;
            }
            PSMTXConcat(mA8, mD8, mD8);
        }
        if (arg1 & 0x800) {
            f32 rx3, ry3, rz3;
            rz3 = arg2[0x68 / 4];
            ry3 = arg2[0x64 / 4];
            rx3 = arg2[0x60 / 4];
            order = *(u16 *)((u8 *)arg0 + 0xEE);
            PSMTXIdentity(mA8);
            switch (order) {
            case 1:
                if (lbl_803691E4 != rx3) {
                    PSMTXRotRad(mA8, 0x58, lbl_803691E8 * rx3);
                }
                if (lbl_803691E4 != ry3) {
                    PSMTXRotRad(m18, 0x59, lbl_803691E8 * ry3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                if (lbl_803691E4 != rz3) {
                    PSMTXRotRad(m18, 0x5A, lbl_803691E8 * rz3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                break;
            case 2:
                if (lbl_803691E4 != ry3) {
                    PSMTXRotRad(mA8, 0x59, lbl_803691E8 * ry3);
                }
                if (lbl_803691E4 != rz3) {
                    PSMTXRotRad(m18, 0x5A, lbl_803691E8 * rz3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                if (lbl_803691E4 != rx3) {
                    PSMTXRotRad(m18, 0x58, lbl_803691E8 * rx3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                break;
            case 3:
                if (lbl_803691E4 != rz3) {
                    PSMTXRotRad(mA8, 0x5A, lbl_803691E8 * rz3);
                }
                if (lbl_803691E4 != rx3) {
                    PSMTXRotRad(m18, 0x58, lbl_803691E8 * rx3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                if (lbl_803691E4 != ry3) {
                    PSMTXRotRad(m18, 0x59, lbl_803691E8 * ry3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                break;
            case 4:
                if (lbl_803691E4 != rx3) {
                    PSMTXRotRad(mA8, 0x58, lbl_803691E8 * rx3);
                }
                if (lbl_803691E4 != rz3) {
                    PSMTXRotRad(m18, 0x5A, lbl_803691E8 * rz3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                if (lbl_803691E4 != ry3) {
                    PSMTXRotRad(m18, 0x59, lbl_803691E8 * ry3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                break;
            case 5:
                if (lbl_803691E4 != ry3) {
                    PSMTXRotRad(mA8, 0x59, lbl_803691E8 * ry3);
                }
                if (lbl_803691E4 != rx3) {
                    PSMTXRotRad(m18, 0x58, lbl_803691E8 * rx3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                if (lbl_803691E4 != rz3) {
                    PSMTXRotRad(m18, 0x5A, lbl_803691E8 * rz3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                break;
            case 6:
                if (lbl_803691E4 != rz3) {
                    PSMTXRotRad(mA8, 0x5A, lbl_803691E8 * rz3);
                }
                if (lbl_803691E4 != ry3) {
                    PSMTXRotRad(m18, 0x59, lbl_803691E8 * ry3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                if (lbl_803691E4 != rx3) {
                    PSMTXRotRad(m18, 0x58, lbl_803691E8 * rx3);
                    PSMTXConcat(m18, mA8, mA8);
                }
                break;
            default:
                fn_8006DA64(lbl_8026B658 + 0x1B, 0xED, lbl_8026B658 + 0x23);
                break;
            }
            PSMTXConcat(mD8, mA8, mD8);
        }
        if (arg1 & 0x80) {
            PSMTXTrans(mA8, arg2[0x30 / 4], arg2[0x34 / 4], arg2[0x38 / 4]);
            PSMTXConcat(mA8, mD8, mD8);
            PSMTXTrans(mA8, -arg2[0x30 / 4], -arg2[0x34 / 4], -arg2[0x38 / 4]);
            PSMTXConcat(mD8, mA8, mD8);
            if (arg1 & 0x200) {
                PSMTXTrans(mA8, arg2[0x48 / 4], arg2[0x4C / 4], arg2[0x50 / 4]);
                PSMTXConcat(mA8, mD8, mD8);
            }
        }
    } else {
        PSMTXIdentity(mD8);
    }
    if (arg1 & 8) {
        PSMTXScale(m108, arg2[0], arg2[1], arg2[2]);
        if (arg1 & 0x100) {
            PSMTXTrans(mA8, arg2[0x3C / 4], arg2[0x40 / 4], arg2[0x44 / 4]);
            PSMTXConcat(mA8, m108, m108);
            PSMTXTrans(mA8, -arg2[0x3C / 4], -arg2[0x40 / 4], -arg2[0x44 / 4]);
            PSMTXConcat(m108, mA8, m108);
            if (arg1 & 0x400) {
                PSMTXTrans(mA8, arg2[0x54 / 4], arg2[0x58 / 4], arg2[0x5C / 4]);
                PSMTXConcat(mA8, m108, m108);
            }
        }
        PSMTXConcat(mD8, m108, mD8);
    }
    if (arg1 & 0x20) {
        PSMTXTrans(mA8, arg2[0x18 / 4], arg2[0x1C / 4], arg2[0x20 / 4]);
        PSMTXConcat(mA8, mD8, mD8);
    }
    PSMTXCopy(mD8, arg3 + *(u16 *)((u8 *)arg0 + 0xEC) * 0x30);
#if TARGET_PC
    /* FE9_TRACE_NODEMTX=FLAGS[,FLAGS..]: the node matrix of every call whose arg1 is one of
       FLAGS (0: all), to compare with a Dolphin hook of this function (tools/port/oracle,
       P4_DOLPHIN.md) */
    {
        char *getenv(const char *);
        int printf(const char *, ...);
        int fflush(void *);
        unsigned long strtoul(const char *, char **, int);
        static int sTrace = -1;
        static unsigned long sFlags[4];
        int k, hit;
        if (sTrace < 0) {
            char *e = getenv("FE9_TRACE_NODEMTX");
            sTrace = e != NULL;
            for (k = 0; e && k < 4; k++) {
                sFlags[k] = strtoul(e, &e, 0);
                if (*e != ',') break;
                e++;
            }
        }
        hit = sFlags[0] == 0;
        for (k = 0; k < 4; k++)
            if (sFlags[k] != 0 && sFlags[k] == (unsigned long)(u32)arg1) hit = 1;
        if (sTrace && hit) {
            f32 *m = (f32 *)(arg3 + *(u16 *)((u8 *)arg0 + 0xEC) * 0x30);
            printf("fe9-node: obj %08x flags %x node %u order %u out %08x keys %g %g %g %g %g %g %g %g %g "
                   "mtx %g %g %g %g %g %g %g %g %g %g %g %g\n",
                   (unsigned)(unsigned long)arg0, (unsigned)arg1, *(u16 *)((u8 *)arg0 + 0xEC),
                   *(u16 *)((u8 *)arg0 + 0xEE), (unsigned)(unsigned long)arg3, arg2[0], arg2[1], arg2[2],
                   arg2[3], arg2[4], arg2[5], arg2[6], arg2[7], arg2[8], m[0], m[1], m[2], m[3], m[4], m[5],
                   m[6], m[7], m[8], m[9], m[10], m[11]);
            fflush(NULL);
        }
    }
#endif
}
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
void fn_8006D378(s32 arg0);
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