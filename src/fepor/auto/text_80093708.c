// Segment 0x80093708-0x80094614 of fepor unit text_8009326C (tools/carve.py).
// Cut from fepor-decomp unit auto__text_80092438.c (tools/cut_fepor.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

static inline u8 Item_CheckRank(u32 limit, u32 rank) {
    limit = (u8)(limit + (u8)(limit == 0));
    return limit <= rank;
}

static inline u8 Item_CheckSpecialFlags(u64 flags) {
    if (!(flags & 8)) return 0;
    if (flags & ((u64)0x100 << 32)) return 0;
    return 1;
}

static inline u8 Item_CheckUnitFlags(void *unit, u64 flags) {
    u8 fn_80105BC0(void *, s32);
    if (flags & 0x200) {
        if (fn_80105BC0((u8 *)unit + 0x1BC, 9)) return 1;
        return 0;
    }
    if (((*((u8 *)unit + 0x1A5) >> 4) & 7) == 0) return 1;
    if (flags & 2) return 0;
    if (flags & 4) return 0;
    if (flags & 0x40) return 1;
    return 1;
}

static inline u8 Item_CheckUseMask(void *unit, void *item, u64 flags, u64 mask) {
    u8 fn_800940B0(void *, void *);
    if (!(flags & mask)) return 0;
    if (!Item_CheckUnitFlags(unit, flags)) return 0;
    if (!fn_800940B0(unit, item)) return 0;
    return 1;
}
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;

extern u8 lbl_80330708[1400];

extern u16 *lbl_803674E0;

#pragma inline

extern f32 lbl_8036A118;
extern f32 lbl_8036A120;
extern f32 lbl_8036A130;
extern f32 lbl_8036A154;

extern f32 lbl_80369768;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

/* record returned by fn_80037BD0; bit 6 of byte 5 is set/cleared by fn_800946F0 */
typedef struct {
    u32 unk0;
    u8 unk4;
    u8 unk5_bit7:1;
    u8 unk5_bit6:1;
    u8 unk5:6;
} Unk80037BD0;

extern u8 lbl_80289EB8[16];
extern u8 lbl_8026CFE8[72];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

static inline u8 Unit_CheckItemState(void *unit, u64 flags) {
    u8 fn_80105BC0(void *, s32);
    if (flags & 0x200) {
        if (fn_80105BC0((u8 *)unit + 0x1BC, 9)) return 1;
        return 0;
    }
    if (((*(u8 *)((u8 *)unit + 0x1A5) >> 4) & 7) == 0) return 1;
    if (flags & 2) return 0;
    if (flags & 4) return 0;
    if (flags & 0x40) return 1;
    return 1;
}
static inline u8 Unit_CheckItemMask(void *unit, void *item, u64 flags, u64 mask) {
    u8 fn_800940B0(void *, void *);
    if (!(flags & mask)) return 0;
    if (!Unit_CheckItemState(unit, flags)) return 0;
    if (!fn_800940B0(unit, item)) return 0;
    return 1;
}
static inline u8 Unit_CanEquipWeapon(void *unit, void *item) {
    u8 fn_800940B0(void *, void *);
    if (!(*(u64 *)((u8 *)item + 0x38) & 1)) return 0;
    if (!fn_800940B0(unit, item)) return 0;
    return 1;
}
static inline u8 Unit_CheckItemFlag8(u64 flags) {
    if (!(flags & 8)) return 0;
    if (flags & ((u64)0x100 << 32)) return 0;
    return 1;
}
#pragma scheduling reset

/* If status 0x24-0x28 is set and the matching wpnExp slot is 0, set that slot to 1. */
void fn_80092438(void *unit);
#pragma use_lmw_stmw on
s32 fn_80092528(void *arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
s32 fn_800927EC(void *arg0, void *arg1);
#pragma pop
u8 fn_80092ADC(void *arg0, s32 arg1);
#pragma optimization_level reset
u8 fn_80092C50(void *arg0, u8 arg1, u8 arg2);


s32 fn_80092DC4(void *arg0, u16 *arg1);
#pragma opt_peephole off
u8 fn_80092F38(void *arg0);
#pragma opt_peephole reset
u8 fn_80092F9C(void *arg0);


s32 fn_80093010(void *arg0, void *arg1);
#pragma cplusplus off
extern void *fn_80037BD0(void *, s32);
#pragma cplusplus reset
#pragma optimization_level 3
void *fn_80037BBC(void *, s32);
static inline s32 fn_80093088_FindEmptyHeld(void *unit) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (*(u32 *)fn_80037BBC(unit, i) == 0) return i;
    }
    return -1;
}

s32 fn_80093088(void *arg0);
#pragma optimization_level reset
void fn_80093154(s32 arg0, s32 arg1, s32 arg2);


void fn_800931B0(s32 arg0, u8 arg1, s32 arg2);


void fn_800931E4(s32 arg0, u8 arg1, s32 arg2);


s32 fn_80093218(void *arg0, void *arg1);


#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
u8 fn_8009326C(void *arg0, void *arg1);
#pragma pop

#pragma optimization_level 2
s32 fn_8009339C(void *arg0,void *arg1);
#pragma optimization_level reset
u8 fn_800934CC(void *arg0, void *arg1);
#pragma optimization_level 3
static inline u8 Item_CheckMask10_80093708(void *unit, void *item, u64 flags) {
    u8 fn_800940B0(void *, void *);
    if (!(flags & 0x10)) return 0;
    return fn_800940B0(unit, item);
}
static inline u8 CheckUse_80093708(void *unit, void *item, u64 flags) {
    if (flags & 1) return Item_CheckUseMask(unit, item, flags, 1);
    if (flags & 4) return Item_CheckUseMask(unit, item, flags, 4);
    return 0;
}
static inline u8 CheckSpecial_80093708(void *unit, void *item, u64 flags) {
    if (flags & 8) return Item_CheckSpecialFlags(flags);
    if (flags & 0x10) return Item_CheckMask10_80093708(unit, item, flags);
    return 0;
}
u8 fn_80093708(void *arg0, void *arg1) {
    u64 flags = *(u64 *)((u8 *)arg1 + 0x38);
    if (flags & 5) return CheckUse_80093708(arg0, arg1, flags);
    if (flags & 0x18) return CheckSpecial_80093708(arg0, arg1, flags);
    return 0;
}
#pragma optimization_level reset

u8 fn_800939FC(void *arg0, void *arg1) {
    s32 fn_800061F4(void);
    u8 fn_8001C914(void *, void *);
    void *fn_8001C9BC(void *);
    u8 fn_800940B0(void *, void *);
    u8 fn_80105BC0(void *, s32);
    struct { unsigned ok : 8; unsigned result : 8; } t;
    u32 lo;
    u32 hi;
    u64 flags;
    u64 flags2;
    u8 tmp;
    void *rec;
    u8 var_r0;

    t.result = 0;
#if TARGET_PC
    /* host: the item data's 64-bit flag word at 0x38 is held as a native host u64, so the
       big-endian hi/lo word split would swap the halves */
    flags = *(u64 *)((u8 *)arg1 + 0x38);
#else
    lo = *(u32 *)((u8 *)arg1 + 0x3C);
    hi = *(u32 *)((u8 *)arg1 + 0x38);
    flags = (u64)lo | ((u64)hi << 32);
#endif
    flags2 = flags;

    if (flags & 8) {
        if (fn_800061F4() == 0x10) {
            rec = fn_8001C9BC(arg1);
            if (rec == NULL) {
                var_r0 = 0;
            } else if (*(u32 *)rec == 0) {
                var_r0 = 0;
            } else {
                var_r0 = *((u8 *)rec + 4);
            }
            if (var_r0 == 0) {
                return 0;
            }
            return fn_8001C914(arg0, arg1);
        }
        rec = fn_8001C9BC(arg1);
        if (rec == NULL) {
            var_r0 = 0;
        } else if (*(u32 *)rec == 0) {
            var_r0 = 0;
        } else {
            var_r0 = *((u8 *)rec + 5);
        }
        if (var_r0 == 0) {
            return 0;
        }
        return fn_8001C914(arg0, arg1);
    }
    if (flags & 5) {
        if (flags & 1) t.result = Item_CheckUseMask(arg0, arg1, flags, 1);
        else if (flags & 4) t.result = Item_CheckUseMask(arg0, arg1, flags, 4);
        return t.result;
    }
    if (flags & 0x18) {
        if (flags & 8) {
            t.result = Item_CheckSpecialFlags(flags);
        } else {
            if (flags & 0x10) {
                if (!(flags2 & 0x10)) {
                    tmp = t.result;
                } else {
                    tmp = fn_800940B0(arg0, arg1);
                }
                t.result = tmp;
            }
        }
        return t.result;
    }
    return 0;
}
u8 fn_80093DA8(void *arg0, void *arg1) {
    u8 fn_800940B0(void *, void *);
    u8 fn_80105BC0(void *, s32);
    struct { unsigned ok : 8; unsigned result : 8; } t;
    u32 lo;
    u32 hi;
    u64 flags;
    u64 flags2;
    u8 tmp;
    u32 z;

    z = 0;
    t.result = z;
#if TARGET_PC
    /* host: the item data's 64-bit flag word at 0x38 is held as a native host u64, so the
       big-endian hi/lo word split would swap the halves */
    flags = *(u64 *)((u8 *)arg1 + 0x38);
#else
    lo = *(u32 *)((u8 *)arg1 + 0x3C);
    hi = *(u32 *)((u8 *)arg1 + 0x38);
    flags = ((u64)hi << 32) | lo;
#endif
    flags2 = flags;

    if (flags & 8) {
        return 1;
    }
    if (flags & 5) {
        if (flags & 1) t.result = Unit_CheckItemMask(arg0, arg1, flags, 1);
        else if (flags & 4) t.result = Unit_CheckItemMask(arg0, arg1, flags, 4);
        return t.result;
    }
    if (flags & 0x18) {
        if (flags & 8) {
            t.result = Unit_CheckItemFlag8(flags);
        } else {
            if (flags & 0x10) {
                if (flags2 & 0x10) {
                    tmp = fn_800940B0(arg0, arg1);
                } else {
                    tmp = t.result;
                }
                t.result = tmp;
            }
        }
        return t.result;
    }
    return z;
}
u8 fn_800940B0(void *arg0, void *arg1) {
    u8 fn_80105BC0(void *, s32);
    void *fn_80019E48(void *);

    void *other;
    void *self;
    u8 type;
    u8 result;
    u8 lim;
    void *unit;

    other = arg1;
    self = arg0;

    if (!(*(u64 *)((u8 *)other + 0x38) & 4)) {
        if (*(u64 *)((u8 *)other + 0x38) & 0x7FF80000) {
            if (*(u64 *)((u8 *)other + 0x38) & 0x200000) {
                if (fn_80105BC0((u8 *)self + 0x1BC, 0) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x400000) {
                unit = *(void **)((u8 *)self + 0x18C);
                if ((*(u16 *)((u8 *)unit + 0x3A) & 0x20) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x800000) {
                if (fn_80105BC0((u8 *)self + 0x1BC, 8) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x1000000) {
                unit = *(void **)((u8 *)self + 0x18C);
                if ((*(u16 *)((u8 *)unit + 0x3A) & 4) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x2000000) {
                if (fn_80105BC0((u8 *)self + 0x1BC, 0x4F) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x4000000) {
                if (fn_80105BC0((u8 *)self + 0x1BC, 0x56) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x8000000) {
                if (fn_80105BC0((u8 *)self + 0x1BC, 0x57) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x10000000) {
                if (fn_80105BC0((u8 *)self + 0x1BC, 0x58) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x20000000) {
                if (fn_80105BC0((u8 *)self + 0x1BC, 0x5D) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x40000000) {
                if (fn_80105BC0((u8 *)self + 0x1BC, 0x5E) != 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x80000) {
                if (fn_80105BC0((u8 *)self + 0x1BC, 7) == 0) {
                    return 0;
                }
            }
            if (*(u64 *)((u8 *)other + 0x38) & 0x100000) {
                unit = *(void **)((u8 *)self + 0x18C);
                if (unit != fn_80019E48(lbl_8026CFE8 + 0x39)) {
                    return 0;
                }
            }
        }
        type = *((u8 *)other + 0x12);
        switch (type) {
        case 8:
            return fn_80105BC0((u8 *)self + 0x1BC, 0x22);
        case 9:
            return fn_80105BC0((u8 *)self + 0x1BC, 9);
        case 7:
            if (fn_80105BC0((u8 *)self + 0x1BC, 0x23) == 0) {
                return 0;
            }
            break;
        case 11:
            return 1;
        case 10:
            return 0;
        }
    }

    type = *((u8 *)other + 0x12);
    { u8 *p = (u8 *)self; p += type; result = p[0x20C]; }

    if (type == 7) {
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x28) != 0) {
            goto clamp79;
        }
    }

    if ((*(u8 **)((u8 *)self + 0x18C))[type + 0x2C] != 0) {
        goto block_default;
    }

    switch (type) {
    case 0:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x24) != 0) {
            goto block_default;
        }
        result = 0;
        goto done;
    case 1:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x25) != 0) {
            goto block_default;
        }
        result = 0;
        goto done;
    case 2:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x26) != 0) {
            goto block_default;
        }
        result = 0;
        goto done;
    case 3:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x27) != 0) {
            goto block_default;
        }
        result = 0;
        goto done;
    case 7:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x28) != 0) {
            goto block_default;
        }
        result = 0;
        goto done;
    }

block_default:
    if (fn_80105BC0((u8 *)self + 0x1BC, 2) == 0) {
        goto clamp79;
    }
    if (result > 0xFB) {
        result = 0xFB;
    }
    goto done;

clamp79:
    if (result > 0x79) {
        result = 0x79;
    }
done:
    lim = *((u8 *)other + 0x16);
    return (u8)((u32)result >= (u32)(u8)(lim + (u8)(lim == 0)));
}

/* True if unit may equip itemData: flag 0x200 needs status 9; else allow when +0x1A5 high nibble is 0, deny on flags 2/4, else allow. */
s32 fn_80094614(void *unit, void *itemData);


void fn_800946F0(s32 arg0);


s32 fn_80094768(void *arg0);


void fn_800947E0(s32 arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_800949A4(void *arg0, s8 arg1);


s32 fn_80094A08(s32 arg0);


s32 fn_80094A54(s32 arg0, s32 arg1);


s32 fn_80094ABC(void *arg0, void **arg1);


s32 fn_80094C10(s32 unit, void *item);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void *fn_80094CDC(void *arg0, s32 arg1);
#pragma pop
#pragma optimization_level 2
void *fn_80095070(void *arg0, s32 arg1);
#pragma push
#pragma opt_common_subs off
void *fn_800951D0(void *arg0, s32 arg1);
#pragma pop
void *fn_8009542C(void *unit, s8 slot);
#pragma use_lmw_stmw reset
