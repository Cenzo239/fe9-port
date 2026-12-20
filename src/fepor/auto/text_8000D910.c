// Segment 0x8000d910-0x8000e0e4 of fepor unit text_8000D910 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_8000D598.c (tools/cut_fepor.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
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

s32 fn_8000D598(s8 *arg0);
#pragma push
#pragma use_lmw_stmw on
#pragma peephole on
void fn_8000D5C8(void);
#pragma pop
void fn_8000D864(s32 arg0, char *arg1);


void *fn_8000D8BC(s32 arg0, char *arg1);
#pragma opt_common_subs off
u8 *fn_8000D910(u8 *arg0, u8 arg1) {
    u8 *fn_8000D354(u8 *);
    void snprintf(u8 *, s32, void *, u8 *, ...);
    void strcpy(u8 *, void *);
    extern u8 lbl_80267DC0[];
    extern u8 lbl_802AEB10[];
    extern u8 lbl_802AED10[];
    extern u8 *lbl_80366DA8;

    u8 sp8[0x80];
    u8 *entry;
    u32 need;
    u8 *src;
    u8 *dst;
    u8 *out;
    u8 *p;
    u8 *resolved;
    s8 c;
    u8 b;
    u8 c1;
    u8 sjis;

    if (arg1 == 0) {
        resolved = fn_8000D354(arg0);
        if (resolved == NULL) {
            return arg0;
        }
        if ((s32)*resolved == 0x40) {
            src = resolved + 1;
            need = 0;
            p = src;
            while ((c = *(s8 *)p) != 0) {
                if (c == 0x40) {
                    c1 = p[1];
                    p += 1;
                    switch ((s8)c1) {
                    case 0x40:
                        p += 1;
                        need += 1;
                        break;
                    case 0x7B:
                        c1 = p[1];
                        p += 3;
                        need += *(s32 *)(lbl_802AED10 + (((s8)c1 - 0x30) * 0x44));
                        break;
                    default:
                        need += 1;
                        goto count_body;
                    }
                } else {
count_body:
                    b = *p;
                    if ((((b >= 0x81U) && (b <= 0x9FU)) || ((b >= 0xE0U) && (b <= 0xFCU))) &&
                        (((c1 = p[1], c1 >= 0x40U) && (c1 <= 0x7EU)) || ((c1 >= 0x80U) && (c1 <= 0xFCU)))) {
                        sjis = 1;
                    } else {
                        sjis = 0;
                    }
                    if (sjis != 0) {
                        need += 2;
                        p += 2;
                    } else {
                        need += 1;
                        p += 1;
                    }
                }
            }
            if ((u32)(0x200 - (lbl_80366DA8 - lbl_802AEB10)) <= need) {
                lbl_80366DA8 = lbl_802AEB10;
            }
            dst = lbl_80366DA8;
            out = dst;
            while ((c = *(s8 *)src) != 0) {
                if (c == 0x40) {
                    c1 = src[1];
                    src += 1;
                    switch ((s8)c1) {
                    case 0x40:
                        src += 1;
                        *dst = 0x40;
                        dst += 1;
                        break;
                    case 0x7B:
                        c1 = src[1];
                        src += 3;
                        entry = lbl_802AED10 + (((s8)c1 - 0x30) * 0x44);
                        strcpy(dst, entry + 4);
                        dst += *(s32 *)entry;
                        break;
                    default:
                        *dst = 0x40;
                        dst += 1;
                        goto copy_body;
                    }
                } else {
copy_body:
                    b = *src;
                    if ((((b >= 0x81U) && (b <= 0x9FU)) || ((b >= 0xE0U) && (b <= 0xFCU))) &&
                        (((c1 = src[1], c1 >= 0x40U) && (c1 <= 0x7EU)) || ((c1 >= 0x80U) && (c1 <= 0xFCU)))) {
                        sjis = 1;
                    } else {
                        sjis = 0;
                    }
                    if (sjis != 0) {
                        dst[0] = src[0];
                        c1 = src[1];
                        src += 2;
                        dst[1] = c1;
                        dst += 2;
                    } else {
                        c1 = *src;
                        src += 1;
                        *dst = c1;
                        dst += 1;
                    }
                }
            }
            *dst++ = 0;
            lbl_80366DA8 = dst;
            resolved = out;
        }
        return resolved;
    }

    snprintf(sp8, 0x80, lbl_80267DC0, arg0);
    if (fn_8000D354(sp8) == NULL) {
        resolved = fn_8000D354(arg0);
        if (resolved == NULL) {
            return arg0;
        }
        if ((s32)*resolved == 0x40) {
            src = resolved + 1;
            need = 0;
            p = src;
            while ((c = *(s8 *)p) != 0) {
                if (c == 0x40) {
                    c1 = p[1];
                    p += 1;
                    switch ((s8)c1) {
                    case 0x40:
                        p += 1;
                        need += 1;
                        break;
                    case 0x7B:
                        c1 = p[1];
                        p += 3;
                        need += *(s32 *)(lbl_802AED10 + (((s8)c1 - 0x30) * 0x44));
                        break;
                    default:
                        need += 1;
                        goto count_body2;
                    }
                } else {
count_body2:
                    b = *p;
                    if ((((b >= 0x81U) && (b <= 0x9FU)) || ((b >= 0xE0U) && (b <= 0xFCU))) &&
                        (((c1 = p[1], c1 >= 0x40U) && (c1 <= 0x7EU)) || ((c1 >= 0x80U) && (c1 <= 0xFCU)))) {
                        sjis = 1;
                    } else {
                        sjis = 0;
                    }
                    if (sjis != 0) {
                        need += 2;
                        p += 2;
                    } else {
                        need += 1;
                        p += 1;
                    }
                }
            }
            if ((u32)(0x200 - (lbl_80366DA8 - lbl_802AEB10)) <= need) {
                lbl_80366DA8 = lbl_802AEB10;
            }
            dst = lbl_80366DA8;
            out = dst;
            while ((c = *(s8 *)src) != 0) {
                if (c == 0x40) {
                    c1 = src[1];
                    src += 1;
                    switch ((s8)c1) {
                    case 0x40:
                        src += 1;
                        *dst = 0x40;
                        dst += 1;
                        break;
                    case 0x7B:
                        c1 = src[1];
                        src += 3;
                        entry = lbl_802AED10 + (((s8)c1 - 0x30) * 0x44);
                        strcpy(dst, entry + 4);
                        dst += *(s32 *)entry;
                        break;
                    default:
                        *dst = 0x40;
                        dst += 1;
                        goto copy_body2;
                    }
                } else {
copy_body2:
                    b = *src;
                    if ((((b >= 0x81U) && (b <= 0x9FU)) || ((b >= 0xE0U) && (b <= 0xFCU))) &&
                        (((c1 = src[1], c1 >= 0x40U) && (c1 <= 0x7EU)) || ((c1 >= 0x80U) && (c1 <= 0xFCU)))) {
                        sjis = 1;
                    } else {
                        sjis = 0;
                    }
                    if (sjis != 0) {
                        dst[0] = src[0];
                        c1 = src[1];
                        src += 2;
                        dst[1] = c1;
                        dst += 2;
                    } else {
                        c1 = *src;
                        src += 1;
                        *dst = c1;
                        dst += 1;
                    }
                }
            }
            *dst++ = 0;
            lbl_80366DA8 = dst;
            resolved = out;
        }
        return resolved;
    }

    resolved = fn_8000D354(sp8);
    if (resolved == NULL) {
        return sp8;
    }
    if ((s32)*resolved == 0x40) {
        src = resolved + 1;
        need = 0;
        p = src;
        while ((c = *(s8 *)p) != 0) {
            if (c == 0x40) {
                c1 = p[1];
                p += 1;
                switch ((s8)c1) {
                case 0x40:
                    p += 1;
                    need += 1;
                    break;
                case 0x7B:
                    c1 = p[1];
                    p += 3;
                    need += *(s32 *)(lbl_802AED10 + (((s8)c1 - 0x30) * 0x44));
                    break;
                default:
                    need += 1;
                    goto count_body3;
                }
            } else {
count_body3:
                b = *p;
                if ((((b >= 0x81U) && (b <= 0x9FU)) || ((b >= 0xE0U) && (b <= 0xFCU))) &&
                    (((c1 = p[1], c1 >= 0x40U) && (c1 <= 0x7EU)) || ((c1 >= 0x80U) && (c1 <= 0xFCU)))) {
                    sjis = 1;
                } else {
                    sjis = 0;
                }
                if (sjis != 0) {
                    need += 2;
                    p += 2;
                } else {
                    need += 1;
                    p += 1;
                }
            }
        }
        if ((u32)(0x200 - (lbl_80366DA8 - lbl_802AEB10)) <= need) {
            lbl_80366DA8 = lbl_802AEB10;
        }
        dst = lbl_80366DA8;
        out = dst;
        while ((c = *(s8 *)src) != 0) {
            if (c == 0x40) {
                c1 = src[1];
                src += 1;
                switch ((s8)c1) {
                case 0x40:
                    src += 1;
                    *dst = 0x40;
                    dst += 1;
                    break;
                case 0x7B:
                    c1 = src[1];
                    src += 3;
                    entry = lbl_802AED10 + (((s8)c1 - 0x30) * 0x44);
                    strcpy(dst, entry + 4);
                    dst += *(s32 *)entry;
                    break;
                default:
                    *dst = 0x40;
                    dst += 1;
                    goto copy_body3;
                }
            } else {
copy_body3:
                b = *src;
                if ((((b >= 0x81U) && (b <= 0x9FU)) || ((b >= 0xE0U) && (b <= 0xFCU))) &&
                    (((c1 = src[1], c1 >= 0x40U) && (c1 <= 0x7EU)) || ((c1 >= 0x80U) && (c1 <= 0xFCU)))) {
                    sjis = 1;
                } else {
                    sjis = 0;
                }
                if (sjis != 0) {
                    dst[0] = src[0];
                    c1 = src[1];
                    src += 2;
                    dst[1] = c1;
                    dst += 2;
                } else {
                    c1 = *src;
                    src += 1;
                    *dst = c1;
                    dst += 1;
                }
            }
        }
        *dst++ = 0;
        lbl_80366DA8 = dst;
        resolved = out;
    }
    return resolved;
}
#pragma optimization_level reset
#pragma push
#pragma global_optimizer off
u8 *fn_8000E0E4(u8 *arg0);
#pragma pop
#pragma global_optimizer on
int fn_8000E7FC(int a0, int a1, int a2, int a3, int a4, int a5, float f0, float f1, float f2, float f3, float f4);
#pragma push
#pragma use_lmw_stmw on
void fn_8000E394(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8000E50C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma push
#pragma use_lmw_stmw on
void fn_8000E684(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma pop
int fn_8000E7FC(int a0, int a1, int a2, int a3, int a4, int a5, float f0, float f1, float f2, float f3, float f4);
#pragma global_optimizer reset
void fn_8001003C(s16 x, s16 y, u8 color, u8 mode, u8 flags, f32 scale, f32 angle, const char *fmt, ...);
#pragma push
#pragma use_lmw_stmw on
#pragma pop


void fn_8001019C(s32 x, s32 y, s32 color, const char *fmt, ...);


s32 fn_800102BC(s32 arg0, f32 arg1);


s32 fn_80010428(s32 arg0,s32 arg1,f32 arg2);
#pragma global_optimizer off
s32 fn_8001059C(s32 arg0,s32 arg1,f32 arg2);
#pragma global_optimizer reset
s32 fn_80010710(const char *arg0);


extern f32 lbl_80368BDC;
extern f64 lbl_80368C20;
