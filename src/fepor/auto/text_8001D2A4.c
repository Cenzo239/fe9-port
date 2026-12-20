// Segment 0x8001d2a4-0x8001e4d0 of fepor unit text_800195BC (tools/carve.py).
/* Functions from 0x800195BC to 0x8001EE58, found by decomp-toolkit. */
#include "common.h"

void *fn_800195BC(void);


void fn_800195CC(void);


void fn_800195D0(void *arg0);


f32 fn_800195EC(void);


void *fn_800195F4(void);
#pragma cplusplus on
extern "C" void fn_80019604(void *arg0);
#pragma cplusplus reset

f32 fn_800197B4(s32 unused, s32 idx);


void *fn_800197F4(void);


f32 fn_80019804(void);


void fn_8001980C(void *arg0);


void *fn_800199E8(void);
#pragma cplusplus on
extern "C" void fn_800199F8(void *arg0);
#pragma cplusplus reset
f32 fn_80019C80(s32 unused, s32 idx);


/* Classify an ID string by prefix (PID_/JID_/IID_/FID_/msg/EID_/AID_/RID_/SID_). */
s32 fn_80019CC0(char *idName);


s32 fn_80019DA8(u8 arg0);


s32 fn_80019DBC(u8 arg0);


void fn_80019DD0(void);


s32 fn_80019DF0(u8 arg0);


void fn_80019E04(void);
#pragma dont_inline on
s32 fn_80019E24(s32 arg0);
#pragma dont_inline reset

void fn_80019E48(void);


s32 fn_80019E68(s32 arg0);


void fn_80019E8C(s8 *);


s32 fn_80019EAC(s32 arg0);


s32 fn_80019ED0(s32 arg0);


void *fn_80019F04(int arg0);


void *fn_80019F3C(void *arg0, s16 arg1);


void fn_80019FC4(void);


void fn_8001A5D0(void *arg0);
#pragma use_lmw_stmw on
void fn_8001A5E4(void);
#pragma use_lmw_stmw reset
void fn_8001AC18(void);
#pragma global_optimizer off
void fn_8001B134(const char *);
#pragma scheduling off
#pragma global_optimizer off
f32 fn_8001B84C(u8 **arg0);
#pragma global_optimizer reset
#pragma scheduling reset
u32 fn_8001B894(u8 **arg0);
#pragma global_optimizer reset
#pragma scheduling reset
#pragma global_optimizer off
#pragma scheduling off
u32 fn_8001B8E0(u8 **arg0);
#pragma global_optimizer reset
#pragma scheduling reset
#pragma peephole off
u16 fn_8001B91C(u8 **arg0);
#pragma peephole on
u8 fn_8001B940(u8 **arg0);


s32 fn_8001B954(s32 *arg0);


s32 fn_8001B95C(void *arg0);


extern u8 lbl_802842A4[];
void *fn_8001B964(void *arg0, s16 arg1);


void fn_8001B9DC(void *arg0);


u32 fn_8001B9F4(void *arg0);


s32 *fn_8001BC18(void *arg0);


extern u8 lbl_80268330;
#pragma use_lmw_stmw on
void fn_8001BC5C(void *arg0, u8 a, u8 b, u8 c, u8 d);
#pragma use_lmw_stmw reset
void fn_8001BCF4(void *arg0);


void fn_8001BD4C(void *arg0, s32 arg1);


void fn_8001BDC8(void *arg0, s32 arg1);


void fn_8001BE44(void *arg0, s32 arg1);


void fn_8001BEC0(void *arg0, s32 arg1);


void fn_8001BF3C(void *arg0, s32 arg1);


s8 fn_8001BFB8(u8 *arg0);


s8 fn_8001BFFC(u8 *arg0);


s8 fn_8001C040(u8 *arg0);


s8 fn_8001C084(u8 *arg0);


extern u8 lbl_80367220;
extern s32 lbl_80367228;
extern s32 lbl_8036722C;
s32 fn_8001C0C8(u8 *arg0);


void fn_8001C15C(void *arg0, void *arg1);


void fn_8001C21C(void *arg0, s32 arg1);


extern f32 lbl_80368D5C;
extern f32 lbl_80368D60;
extern f64 lbl_80368D68;
extern f64 lbl_80368D70;
double fabs(double);
#pragma scheduling on
s32 fn_8001C284(void *arg0, u8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5);
#pragma scheduling reset
void *fn_8001C4FC(void *dstItem, void *srcItem);


void *fn_8001C5F8(void *arg0, s16 arg1);


void *fn_8001C690(void *arg0, void *arg1);


void *fn_8001C76C(void *arg0);


void fn_8001C7F0(void *unused, void *arg1, void *arg2);
// hoisted
#pragma cplusplus off
void strcat(void *, void *);
#pragma cplusplus reset


s32 fn_8001C878(void *unused, void *arg1, void *arg2);


u32 fn_8001C914(void *arg0, void *arg1);


u32 fn_8001C9BC(void *arg0);


s32 fn_8001CA2C(void *arg0);


void *fn_8001CB64(void *arg0);
#pragma peephole off
#pragma scheduling off
s32 fn_8001CBA0(u8 *arg0);
#pragma peephole reset
#pragma scheduling reset
void fn_8001CC48(u8 *dst, u8 *src);


/* Returns the next weapon-rank exp threshold above the current value (EâDâCâBâAâS). */
s32 fn_8001CCE4(u8 exp);


void *fn_8001CDE4(u8 arg0);


s32 fn_8001CE78(void *arg0);
#pragma peephole off
u32 fn_8001CFA8(u8 arg0);
#pragma peephole reset
void fn_8001D018(s32 arg0, s32 arg1);


void fn_8001D044(s32 arg0, s32 arg1);


void *fn_8001D070(u8 *p, u8 mode);


u16 fn_8001D2A4(void* arg0) {
    void** temp_r4 = (void**)arg0;
    u16 var_r5 = 0;

    if (*temp_r4 != NULL) {
        var_r5 = *(u16*)((char*)*temp_r4 + 0x10);
    }

    return (u16)(var_r5 * *(u8*)((char*)arg0 + 4));
}

void *fn_8001D2C8(void *arg0) {
    u8 *fn_800C2E3C(u8 *, s32);
    void *fn_8000D354(void *);
    void *fn_8000E0E4(void *);
    extern u8 lbl_803206EC[];
    u8 flag;
    void *inner;
    s32 mask;

    if (*(void **)arg0 == NULL) {
        return NULL;
    }
    mask = *((u8 *)arg0 + 5) & 0x3F;
    if (mask != 0) {
        flag = (u8)((s8)*fn_800C2E3C(lbl_803206EC, mask) != 0);
    } else {
        flag = 0;
    }
    if (flag == 0) {
        inner = *(void **)arg0;
        if (fn_8000D354(*(void **)((u8 *)inner + 4)) != NULL) {
            return fn_8000E0E4(*(void **)((u8 *)inner + 4));
        }
        return *(void **)inner;
    }
    return fn_800C2E3C(lbl_803206EC, *((u8 *)arg0 + 5) & 0x3F);
}

u8 fn_8001D37C(void *arg0) {
    s32 fn_800C2ACC(void *, s32);
    extern u8 lbl_803206EC[];
    s8 result;
    s32 mask;
    s32 diff;
    u8 *inner;

    if (*(void **)arg0 == NULL) {
        return 0U;
    }
    mask = *((u8 *)arg0 + 5) & 0x3F;
    if (mask == 0) {
        result = 0;
    } else {
        result = fn_800C2ACC(lbl_803206EC, mask);
    }
    inner = *(u8 **)arg0;
    diff = inner[0x1B] - result;
    if (diff < 1) {
        diff = 1;
    }
    return (u8)diff;
}

u8 fn_8001D3FC(void *arg0) {
    s32 fn_800C2BA8(void *, s32);
    extern u8 lbl_803206EC[];
    s8 result;
    s32 mask;
    s32 var;
    u8 *inner;
    if (*(void **)arg0 == NULL) {
        return 0U;
    }
    mask = *((u8 *)arg0 + 5) & 0x3F;
    if (mask == 0) {
        result = 0;
    } else {
        result = fn_800C2BA8(lbl_803206EC, mask);
    }
    inner = *(u8 **)arg0;
    var = inner[0x1C] + result * 3;
    if (var < 0) {
        var = 0;
    }
    return (u8)var;
}

u8 fn_8001D47C(void *arg0) {
    s32 fn_800C2C84(void *, s32);
    extern u8 lbl_803206EC[];
    s8 result;
    s32 mask;
    s32 var;
    u8 *inner;

    if (*(void **)arg0 == NULL) {
        return 0U;
    }
    mask = *((u8 *)arg0 + 5) & 0x3F;
    if (mask == 0) {
        result = 0;
    } else {
        result = fn_800C2C84(lbl_803206EC, mask);
    }
    inner = *(u8 **)arg0;
    var = inner[0x1A] + result * 5;
    if (var < 1) {
        var = 1;
    }
    return (u8)var;
}

u8 fn_8001D500(void *arg0) {
    s32 fn_800C2D60(void *, s32);
    extern u8 lbl_803206EC[];
    s8 result;
    s32 mask;
    s32 var;
    u8 *inner;

    if (*(void **)arg0 == NULL) {
        return 0U;
    }
    mask = *((u8 *)arg0 + 5) & 0x3F;
    if (mask == 0) {
        result = 0;
    } else {
        result = fn_800C2D60(lbl_803206EC, mask);
    }
    inner = *(u8 **)arg0;
    var = inner[0x19] + result;
    if (var < 1) {
        var = 1;
    }
    return (u8)var;
}

void fn_8001D580(void *arg0) {
    void fn_800C3220(void *, s32);
    extern u8 lbl_803206EC[];
    typedef struct {
        u8 pad : 1;
        u8 flag : 1;
        u8 rest : 6;
    } Bit6;
    Bit6 *bf;
    s32 mask;

    *(s32 *)arg0 = 0;
    *((u8 *)arg0 + 4) = 0;
    bf = (Bit6 *)((u8 *)arg0 + 5);
    bf->pad = 0;
    bf->flag = 0;
    mask = *((u8 *)arg0 + 5) & 0x3F;
    if (mask != 0) {
        fn_800C3220(lbl_803206EC, mask);
        bf->rest = 0;
    }
}

s32 fn_8001D5F4(void *arg0, u8 arg1) {
    void fn_800C3220(void *, s32);
    extern u8 lbl_803206EC[];
    typedef struct {
        u8 pad : 1;
        u8 flag : 1;
        u8 rest : 6;
    } BitField;
    BitField *bf;

    *(u8 *)((u8 *)arg0 + 4) = arg1;
    if (*(u8 *)((u8 *)arg0 + 4) == 0) {
        *(s32 *)arg0 = 0;
        *(u8 *)((u8 *)arg0 + 4) = 0;
        bf = (BitField *)((u8 *)arg0 + 5);
        bf->pad = 0;
        bf->flag = 0;
        if (bf->rest != 0) {
            fn_800C3220(lbl_803206EC, bf->rest);
            bf->rest = 0;
        }
        return 1;
    }
    return 0;
}

s32 fn_8001D684(void *item) {
    /* Decrement item uses unless unbreakable; clear the slot when uses hit 0. */
    void fn_800C3220(void *, s32);
    extern u8 lbl_80367220;
    extern s32 lbl_80367228;
    extern s32 lbl_8036722C;
    extern u8 lbl_803206EC[];
    typedef struct {
        u8 pad : 1;
        u8 flag : 1;
        u8 rest : 6;
    } Bit6;
    unsigned long long *flags;
    Bit6 *bf;
    s32 mask;

    if ((s8)lbl_80367220 == 0) {
        lbl_8036722C = 0;
        lbl_80367228 = 0;
        lbl_80367220 = 1;
    }

    if (*(void **)item != 0) {
        flags = (unsigned long long *)((u8 *)*(void **)item + 0x38);
    } else {
        flags = (unsigned long long *)&lbl_80367228;
    }

    if ((*flags & 0x10000000000ULL) != 0) {
        return 0;
    }

    *((u8 *)item + 4) = *((u8 *)item + 4) - 1;
    if (*((u8 *)item + 4) == 0) {
        *(void **)item = 0;
        *((u8 *)item + 4) = 0;
        bf = (Bit6 *)((u8 *)item + 5);
        bf->pad = 0;
        bf->flag = 0;
        mask = *((u8 *)item + 5) & 0x3F;
        if (mask != 0) {
            fn_800C3220(lbl_803206EC, mask);
            bf->rest = 0;
        }
        return 1;
    }
    return 0;
}

s32 fn_8001D780(void *arg0, void *arg1)
{
    void *fn_8000D354(void *);
    void fn_800C3220(void *, s32);
    extern u8 lbl_803206EC[];
    typedef struct {
        u8 pad : 1;
        u8 flag : 1;
        u8 rest : 6;
    } Bit6;
    Bit6 *bf;
    s32 mask;
    void *result;

    result = fn_8000D354(arg1);
    *(s32 *)arg0 = 0;
    *((u8 *)arg0 + 4) = 0;
    bf = (Bit6 *)((u8 *)arg0 + 5);
    bf->pad = 0;
    bf->flag = 0;
    mask = *((u8 *)arg0 + 5) & 0x3F;
    if (mask != 0) {
        fn_800C3220(lbl_803206EC, mask);
        bf->rest = 0;
    }
    *(void **)arg0 = result;
    *((u8 *)arg0 + 4) = *((u8 *)result + 0x18);
    return 1;
}

s32 fn_8001D818(void *arg0, void *arg1) {
    void fn_800C3220(void *, s32);
    extern u8 lbl_803206EC[];
    typedef struct {
        u8 pad : 1;
        u8 flag : 1;
        u8 rest : 6;
    } Bit6;
    Bit6 *bf;
    s32 mask;

    *(s32 *)arg0 = 0;
    *((u8 *)arg0 + 4) = 0;
    bf = (Bit6 *)((u8 *)arg0 + 5);
    bf->pad = 0;
    bf->flag = 0;
    mask = *((u8 *)arg0 + 5) & 0x3F;
    if (mask != 0) {
        fn_800C3220(lbl_803206EC, mask);
        bf->rest = 0;
    }
    *(void **)arg0 = arg1;
    *((u8 *)arg0 + 4) = *((u8 *)arg1 + 0x18);
    return 1;
}

char *fn_8001D8A8(u16 *flags) {
    /* Concatenate lbl_80268820 attribute labels for each set bit in *flags into lbl_802CA4BC. */
    extern char lbl_802CA4BC[];
    extern char lbl_80268820[];
    char *buf;
    u16 *p;

    p = flags;
    buf = lbl_802CA4BC;
    buf[0] = 0;
    if (*p & 1) {
        strcat(buf, lbl_80268820 + 0xD4);
    }
    if (*p & 2) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0xD8);
    }
    if (*p & 4) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0xDC);
    }
    if (*p & 8) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0xE4);
    }
    if (*p & 0x10) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0xE8);
    }
    if (*p & 0x20) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0xEE);
    }
    if (*p & 0x40) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0xF4);
    }
    if (*p & 0x80) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0xF8);
    }
    if (*p & 0x100) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0xFC);
    }
    if (*p & 0x200) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0x100);
    }
    if (*p & 0x400) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0x106);
    }
    if (*p & 0x800) {
        strcat(lbl_802CA4BC, lbl_80268820 + 0x10E);
    }
    return lbl_802CA4BC;
}

/* OR one map-move SFX category bit into *flags from the category name (mage, fly, â¦). */
void fn_8001DA94(u16 *flags, char *name) {
    s32 strcmp(char *, char *);
    extern u8 lbl_80268820[];

    if (name != NULL) {
        if (strcmp(name, (char *)lbl_80268820 + 0x113) == 0) {
            *flags |= MSFX_FLAG_MAGE;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x118) == 0) {
            *flags |= MSFX_FLAG_FLY;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x11C) == 0) {
            *flags |= MSFX_FLAG_KNIGHT;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x123) == 0) {
            *flags |= MSFX_FLAG_ARMOR;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x129) == 0) {
            *flags |= MSFX_FLAG_ALIZE;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x12F) == 0) {
            *flags |= MSFX_FLAG_HUMAN;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x135) == 0) {
            *flags |= MSFX_FLAG_BEAST;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x13B) == 0) {
            *flags |= MSFX_FLAG_DRAGON;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x142) == 0) {
            *flags |= MSFX_FLAG_BIRD;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x147) == 0) {
            *flags |= MSFX_FLAG_FINAL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x14D) == 0) {
            *flags |= MSFX_FLAG_HERO;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x152) == 0) {
            *flags |= MSFX_FLAG_BOSS;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x157) == 0) {
            *flags |= MSFX_FLAG_DOORBREAK;
        }
    }
}

u8 fn_8001DD04(void *unit) {
    s8 fn_8003AFA0(void *);
    s8 temp_r3;
    u8 var_r3;

    temp_r3 = fn_8003AFA0(unit);
    var_r3 = (u8) ((s32) (((u32) temp_r3 >> 0x1FU) + temp_r3) >> 1);
    if (var_r3 < 5U) {
        var_r3 = 5;
    }
    if (var_r3 > 0xFU) {
        var_r3 = 0xF;
    }
    return var_r3;
}

u8 fn_8001DD54(void *arg0, s32 arg1) {
    s8 temp_r3;
    u8 var_r3;

    var_r3 = M2C_FIELD(arg0, u8 *, 0x1E);
    if (var_r3 == 0xFF) {
        temp_r3 = fn_8003AFA0(arg1);
        var_r3 = (u8) ((s32) (((u32) temp_r3 >> 0x1FU) + temp_r3) >> 1);
        if (var_r3 < 5U) {
            var_r3 = 5;
        }
        if (var_r3 > 0xFU) {
            var_r3 = 0xF;
        }
    }
    return var_r3;
}

u8 fn_8001DDB4(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x1E);
}

u8 fn_8001DDBC(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x1E);
}

s32 fn_8001DDC4(u8 arg0) {
    if ((arg0 >= 4U) && (arg0 <= 7U)) {
        return 1;
    }
    return 0;
}

u8 fn_8001DDE8(void *arg0) {
    return (u8)((*(unsigned long long *)((u8 *)arg0 + 0x38) & 0x40EULL) != 0);
}

void fn_8001DE1C(u8 *obj, char *name) {
    s32 strcmp(char *, char *);
    extern u8 lbl_80268820[];
    unsigned long long *flags;

    flags = (unsigned long long *)(obj + 0x38);
    if (name != NULL) {
        if (strcmp(name, (char *)lbl_80268820 + 0x161) == 0) {
            *flags |= 0x10000000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x16A) == 0) {
            *flags |= 0x20000000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x173) == 0) {
            *flags |= 0x20ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x179) == 0) {
            *flags |= 0x80ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x180) == 0) {
            *flags |= 0x400ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x188) == 0) {
            *flags |= 0x30000000200ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x18D) == 0) {
            *flags |= 0x40ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x193) == 0) {
            *flags |= 0x800ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x19A) == 0) {
            *flags |= 0x1000000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1A1) == 0) {
            *flags |= 0x1000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1A4) == 0) {
            *flags |= 0x2000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1AA) == 0) {
            *flags |= 0x4000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1B3) == 0) {
            *flags |= 0x8000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1BE) == 0) {
            *flags |= 0x10000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1C9) == 0) {
            *flags |= 0x20000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1D4) == 0) {
            *flags |= 0x200000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1DD) == 0) {
            *flags |= 0x400000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1E7) == 0) {
            *flags |= 0x800000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1F1) == 0) {
            *flags |= 0x40000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x1F9) == 0) {
            *flags |= 0x1000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x204) == 0) {
            *flags |= 0x800000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x20B) == 0) {
            *flags |= 0x2000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x215) == 0) {
            *flags |= 0x4000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x219) == 0) {
            *flags |= 0x8000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x21D) == 0) {
            *flags |= 0x10000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x221) == 0) {
            *flags |= 0x20000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x225) == 0) {
            *flags |= 0x40000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x22C) == 0) {
            *flags |= 0x400000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x232) == 0) {
            *flags |= 0x100000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x23D) == 0) {
            *flags |= 0x200000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x240) == 0) {
            *flags |= 0x2000000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x246) == 0) {
            *flags |= 0x4000000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x24E) == 0) {
            *flags |= 0x8000000000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x256) == 0) {
            *flags |= 0x80000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x260) == 0) {
            *flags |= 0x100000ULL;
        } else if (strcmp(name, (char *)lbl_80268820 + 0x26A) == 0) {
            *flags |= 0x200000000000ULL;
        }
    }
}

/* Returns the display name for weapon type kind (0â11); kind 7 picks an alternate if flag != 0. */
char *fn_8001E4D0(u8 kind, u8 flag);


char *fn_8001E5D0(u8 arg0, u8 arg1);


void fn_8001E71C(u8 *arg0);


/* Map a special item IID string to its ItemData kind (0x81â0x87), or 0xC for normal items. */
s32 fn_8001E7C0(char *iid);


s32 fn_8001EB44(const char *arg0);


void *fn_8001ED1C(void *arg0);


s32 fn_8001ED58(void *arg0);


void fn_8001EDA0(u8 *arg0);


void fn_8001EDB8(u8 *out, void *key);


extern void *lbl_80367204;
extern s32 lbl_80367208;
#include "common.h"
extern void *lbl_80367204;
extern s32 lbl_80367208;
#include "common.h"
extern void *lbl_80367240;
extern f64 lbl_80368C98;
extern f64 lbl_80368D18;
extern f32 lbl_80368C88;
extern f32 lbl_80368C8C;
extern f32 lbl_80368CA4;
extern f32 lbl_80368CE4;
extern f32 lbl_80368D08;
extern f32 lbl_80368D0C;
extern f32 lbl_80368D10;
#include "common.h"
#include "global.h"
#include "m2c_macros.h"
extern u16 lbl_803206EC;
s32 fn_800C3260(u16 *);
s32 fn_800C2D74(u16 *, s32, s32);
