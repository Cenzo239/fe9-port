// Segment 0x801e8d34-0x801e960c of fepor unit text_801E554C (tools/carve.py).
// Cut from fepor-decomp unit auto__text_801E4540_fix.c (tools/cut_fepor.py).
/* Functions from 0x801E4540 to 0x801EA8C0, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

static inline u8 TabMenu_MatchesEntry(s8 key, const u8 *data, s32 offset) {
 u8 match = 0;
 if ((s8)data[0] >= 0 && key == (s8)data[offset]) match = 1;
 return match;
}

typedef struct TabListIterator { void **node; } TabListIterator;
typedef struct Key_801E9E30 { u8 value; } Key_801E9E30;

struct UnkStruct {
    u32 field_0[0x10];
    u32 field_8;
};

#pragma global_optimizer off
void fn_801E4540(void);
#pragma global_optimizer on
s32 fn_801E45FC(void);


void fn_801E460C(void *arg0);


void fn_801E4900(s16 *arg0, void *arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
s8 fn_801E4A60(void *arg0, u8 arg1);
#pragma pop
#pragma global_optimizer off
void fn_801E4C48(void *arg0, s8 arg1);
#pragma global_optimizer on
void fn_801E4CF8(void *arg0);
#pragma push
#pragma optimization_level 3
#pragma global_optimizer off
#pragma opt_lifetimes off
void fn_801E4D54(void *arg0);
#pragma pop
void fn_801E4E8C(void *arg0);
#pragma global_optimizer on

#pragma global_optimizer off
#pragma use_lmw_stmw on
static inline void fn_801E4FB8_Impl(void *arg0, void *end, u8 *entry, s32 index) {
    void fn_8013FCE0(void *, void *, void *, void *);
    struct { u8 value; } keyCopy, key;
    void *sp[5];
    void *node;
    u8 found;

    sp[4] = *(void **)((u8 *)arg0 + 0x58);
    for (;;) {
        keyCopy.value = index + 1;
        key = keyCopy;
        node = sp[4];
        goto search;
    next:
        node = *(void **)((u8 *)node + 4);
    search:
        if (node != end) {
            s8 *p = *(s8 **)((u8 *)node + 8);
            found = 0;
            if (p[0] >= 0 && (s8)key.value == p[2]) {
                found = 1;
            }
            if (!found) {
                goto next;
            }
        }
        sp[2] = node;
        sp[4] = node;
        if (node == end) {
            break;
        }
        sp[3] = entry;
        entry[2] = index;
        sp[1] = node;
        fn_8013FCE0(&sp[0], (u8 *)arg0 + 0x50, &sp[1], &sp[3]);
        entry += 0x18;
        index++;
    }
}

void fn_801E4FB8(void *arg0);
#pragma use_lmw_stmw reset
#pragma global_optimizer on
/* Draw the 3-tab menu frame (header + tabs) and the selected tab's contents. */
void fn_801E50E4(void *menu);

void fn_801E551C(void);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void fn_801E554C(u8 *arg0);
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma push
#pragma opt_propagation off
void fn_801E5C1C(s32 unused, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5, void *arg6);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void fn_801E601C(u8 *arg0);
#pragma pop
void fn_801E6694(void *self);

void fn_801E6CEC(void *arg0);

void fn_801E7D18(void *arg0);
#pragma pop
#pragma optimization_level reset
#pragma peephole on
void fn_801E7FC0(void *arg0);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_unroll off
void fn_801E80B4(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
s32 fn_801E85A4(void *arg0, s32 arg1);
#pragma pop
s32 fn_801E8734(void *arg0, s32 arg1);

s32 fn_801E87EC(void *arg0, s32 arg1);
#pragma push
#pragma global_optimizer on
#pragma optimization_level 4
#pragma opt_common_subs off
s8 fn_801E8920(void *arg0, s32 arg1);
#pragma pop
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
s32 fn_801E8B38(void *arg0, u8 *arg1, s8 arg2);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_801E8D34(u8 *arg0) {
    s32 fn_801E9410(void *);
    u8 fn_801E85A4(void *, s32);
    s32 fn_80230BCC(s32);
    void fn_8000C188(void *);
    void fn_8000C070(void *, s32);
    void fn_80057860(s32, s16);
    s8 fn_801E4A60(void *, u8);
    u8 fn_80166D8C(void *);
    void fn_801E4900(s16 *, void *);
    void fn_80167190(void *, void *, f32, f32);
    void fn_801475FC(void *, s32);
    s8 fn_801E8920(void *, u8);
    void *fn_8000E0E4(void *);
    void fn_80056AE0(void *, void *);
    u8 fn_801E91E8(void *, void *);
    extern u32 *lbl_80367240;
    extern u8 lbl_80330D68[];
    extern u8 lbl_8027EB78[];
    extern f64 lbl_8036B6E0;
    s32 mode;
    s32 max;
    s32 old32;
    u32 cur;
    u32 buttons;
    u32 held;
    u32 *pad;
    u8 t;
    s32 pos32;
    s32 tgt32;
    s16 t36;
    s8 lo;
    s8 hi;
    void *str;
    s16 sp14[2];
    s16 sp10[2];
    s16 spC[2];
    s16 sp8[2];
    max = fn_801E9410(arg0);
    pad = lbl_80367240;
    held = pad[3];
    cur = pad[1];
    old32 = *(s8 *)(arg0 + 0x32);
    buttons = cur & (pad[2] ^ cur);

    if (held & 0x08000008U) {
        t = *(u8 *)(arg0 + 0x32);
        if ((s8)t == 0) {
            if (buttons == held) {
                *(u8 *)(arg0 + 0x32) = (u8)(max - 1);
            }
        } else {
            *(u8 *)(arg0 + 0x32) = t - 1;
        }
    } else if (held & 0x04000004U) {
        t = *(u8 *)(arg0 + 0x32);
        max = max - 1;
        if ((u32)max == (u32)(s8)t) {
            if (buttons == held) {
                *(u8 *)(arg0 + 0x32) = 0;
            }
        } else {
            *(u8 *)(arg0 + 0x32) = t + 1;
        }
    }

    if (old32 != (s8)*(u8 *)(arg0 + 0x32)) {
        if (fn_801E85A4(arg0, *(u8 *)(arg0 + 0x32))) {
            if (fn_80230BCC(old32 - (s8)*(u8 *)(arg0 + 0x32)) == 1) {
                *(s16 *)(arg0 + 0x3A) = 0x10;
                pos32 = *(s16 *)(arg0 + 0x36);
                tgt32 = *(s16 *)(arg0 + 0x38);
                if (pos32 == tgt32) {
                    fn_8000C188(arg0);
                } else {
                    if ((s16)pos32 < (s16)tgt32) {
                        *(s16 *)(arg0 + 0x36) = (s16)(*(s16 *)(arg0 + 0x3A) + pos32);
                    } else {
                        *(s16 *)(arg0 + 0x36) = (s16)(pos32 - *(s16 *)(arg0 + 0x3A));
                    }
                    t36 = *(s16 *)(arg0 + 0x36);
                    fn_80057860(*(s32 *)(arg0 + 0x5C), t36);
                    if (*(s16 *)(arg0 + 0x36) == *(s16 *)(arg0 + 0x38)) {
                        fn_8000C188(arg0);
                    }
                }
                fn_8000C070(arg0, 4);
            } else if ((s8)*(u8 *)(arg0 + 0x32) < old32) {
                *(u8 *)(arg0 + 0x33) = 0;
                *(s16 *)(arg0 + 0x36) = 0;
                *(s16 *)(arg0 + 0x38) = 0;
                t36 = *(s16 *)(arg0 + 0x36);
                fn_80057860(*(s32 *)(arg0 + 0x5C), t36);
            } else {
                *(u8 *)(arg0 + 0x33) = (u8)fn_801E4A60(arg0, *(u8 *)(arg0 + 0x32));
                *(s16 *)(arg0 + 0x36) = *(s16 *)(arg0 + 0x38);
                t36 = *(s16 *)(arg0 + 0x36);
                fn_80057860(*(s32 *)(arg0 + 0x5C), t36);
            }
        }
        if (fn_80166D8C(lbl_80330D68)) {
            fn_801E4900(spC, arg0);
            str = NULL;
            *(s32 *)sp14 = *(s32 *)spC;
            switch ((s8)*(u8 *)(arg0 + 0x31)) {
            case 0:
                str = lbl_8027EB78 + 0x15B;
                break;
            case 1:
                str = lbl_8027EB78 + 0x166;
                break;
            }
            fn_80167190(lbl_80330D68, str, (f32)sp14[0], (f32)sp14[1]);
        }
        fn_801475FC(lbl_8027EB78 + 0x1AB, 0x64);
        return;
    }

    if (buttons & 0x02000002U) {
        lo = fn_801E4A60(arg0, *(u8 *)(arg0 + 0x32));
        hi = fn_801E8920(arg0, *(u8 *)(arg0 + 0x32));
        mode = 1;
        *(u8 *)(arg0 + 0x31) = mode;
        switch (mode) {
        case 0:
            fn_80056AE0(*(void **)(arg0 + 0x60), fn_8000E0E4(lbl_8027EB78 + 0x182));
            break;
        case 1:
            fn_80056AE0(*(void **)(arg0 + 0x60), fn_8000E0E4(lbl_8027EB78 + 0x18D));
            break;
        }
        if ((s8)*(u8 *)(arg0 + 0x33) > hi) {
            *(u8 *)(arg0 + 0x33) = (u8)hi;
        }
        if ((s8)*(u8 *)(arg0 + 0x33) < lo) {
            *(u8 *)(arg0 + 0x33) = (u8)lo;
        }
        if (fn_801E91E8(arg0, arg0 + 0x33)) {
            *(s16 *)(arg0 + 0x3A) = 0x10;
            pos32 = *(s16 *)(arg0 + 0x36);
            tgt32 = *(s16 *)(arg0 + 0x38);
            if (pos32 == tgt32) {
                fn_8000C188(arg0);
            } else {
                if ((s16)pos32 < (s16)tgt32) {
                    *(s16 *)(arg0 + 0x36) = (s16)(*(s16 *)(arg0 + 0x3A) + pos32);
                } else {
                    *(s16 *)(arg0 + 0x36) = (s16)(pos32 - *(s16 *)(arg0 + 0x3A));
                }
                t36 = *(s16 *)(arg0 + 0x36);
                fn_80057860(*(s32 *)(arg0 + 0x5C), t36);
                if (*(s16 *)(arg0 + 0x36) == *(s16 *)(arg0 + 0x38)) {
                    fn_8000C188(arg0);
                }
            }
            fn_8000C070(arg0, 4);
        }
        if (fn_80166D8C(lbl_80330D68)) {
            fn_801E4900(sp8, arg0);
            str = NULL;
            *(s32 *)sp10 = *(s32 *)sp8;
            switch ((s8)*(u8 *)(arg0 + 0x31)) {
            case 0:
                str = lbl_8027EB78 + 0x15B;
                break;
            case 1:
                str = lbl_8027EB78 + 0x166;
                break;
            }
            fn_80167190(lbl_80330D68, str, (f32)sp10[0], (f32)sp10[1]);
        }
        fn_801475FC(lbl_8027EB78 + 0x13F, 0x64);
    }
}
#pragma pop
s32 fn_801E91E8(void *arg0, u8 *arg1) {
    s32 top, bottom, position;
    
    u8 var_r7;
    void *var_r5;
    s32 var_r0;
    s32 var_r8;
    s32 temp_r7;
    s32 scroll;
    u8 temp_r8;
    s32 temp_r9;
    s32 temp_r6;
    s8 var_r6_2;

    position = *(s16 *)((u8 *)arg0 + 0x36);
    top = (s8)(position / 32);
    bottom = top + 8;
    if (position % 32) bottom = top + 9;
    bottom = (s8)bottom;
    var_r7 = *arg1;
    var_r8 = 0;
    if ((s8)var_r7 <= top) {
        var_r5 = *(void **)((u8 *)arg0 + 0x58);
        var_r0 = 0;
        if ((s8)var_r7 >= 0) {
            while ((s8)var_r7 > 0) {
                var_r5 = *(void **)((u8 *)var_r5 + 4);
                var_r7 -= 1;
            }
        } else {
            while ((s8)var_r7 < 0) {
                var_r5 = *(void **)var_r5;
                var_r7 += 1;
            }
        }
        do {
            temp_r8 = *arg1;
            if ((((s8)temp_r8 >= 0) && ((s8)(temp_r8 - (*(s16 *)((u8 *)arg0 + 0x38) / 32)) < 0))
                || (((s8)temp_r8 > 0) && ((s8)(temp_r8 - (*(s16 *)((u8 *)arg0 + 0x38) / 32)) == 0))) {
                temp_r7 = *(s16 *)((u8 *)arg0 + 0x36);
                var_r0 = 1;
                *(s16 *)((u8 *)arg0 + 0x38) = (s16)(temp_r7 - ((s8)(((s8)(temp_r7 / 32) - temp_r8) + 1) << 5));
            }
            if ((s8)*(u8 *)(*(void **)((u8 *)var_r5 + 8)) >= 0) {
                break;
            }
            var_r5 = *(void **)var_r5;
            *arg1 -= 1;
        } while (1);
        var_r8 = var_r0;
    } else if (bottom <= (s8)var_r7) {
        var_r5 = *(void **)((u8 *)arg0 + 0x58);
        var_r8 = 0;
        if ((s8)var_r7 >= 0) {
            while ((s8)var_r7 > 0) {
                var_r5 = *(void **)((u8 *)var_r5 + 4);
                var_r7 -= 1;
            }
        } else {
            while ((s8)var_r7 < 0) {
                var_r5 = *(void **)var_r5;
                var_r7 += 1;
            }
        }
        do {
            temp_r9 = *(s8 *)arg1;
            temp_r6 = *(s32 *)((u8 *)arg0 + 0x50) - 1;
            if ((((u32)temp_r9 <= (u32)temp_r6) && ((s8)(temp_r9 - (*(s16 *)((u8 *)arg0 + 0x38) / 32)) > 8))
                || (((u32)temp_r9 < (u32)temp_r6) && ((s8)(temp_r9 - (*(s16 *)((u8 *)arg0 + 0x38) / 32)) == 8))) {
                scroll = *(s16 *)((u8 *)arg0 + 0x36);
                var_r6_2 = (s8)(temp_r9 - ((s8)(scroll / 32) + 8));
                if ((u32)temp_r9 < (u32)temp_r6) {
                    var_r6_2 += 1;
                }
                var_r8 = 1;
                *(s16 *)((u8 *)arg0 + 0x38) = (s16)((var_r6_2 << 5) + scroll);
            }
            if ((s8)*(u8 *)(*(void **)((u8 *)var_r5 + 8)) >= 0) {
                break;
            }
            var_r5 = *(void **)((u8 *)var_r5 + 4);
            *arg1 += 1;
        } while (1);
    }
    return var_r8;
}
#pragma push
#pragma optimization_level 2
#pragma scheduling on
#pragma opt_propagation off
#pragma opt_common_subs off
s32 fn_801E9410(void *arg0) {
typedef struct {void *node;} It;
It aeCopy, ae, aCopy, a, beCopy, be, bCopy, b, ceCopy, ce, cCopy, c;
It beginACopy, beginA, endACopy, endA, beginBCopy, beginB, endBCopy, endB, beginCCopy, beginC, endCCopy, endC;
struct {s8 value;} initA, keyA, initB, keyB, initC, keyC;
s32 previous;
s32 count0, count1, count2;
void *end0, *end1, *end2;
s32 ret;
u8 found;
u8 value;
switch ((s8)*((u8 *)arg0 + 0x30)) {
case 0:
end0 = (u8 *)arg0 + 0x54;
arg0 = *(void **)((u8 *)arg0 + 0x58);
endACopy.node = end0;
beginACopy.node = arg0;
beginA = beginACopy;
aCopy = beginA; a = aCopy;
endA = endACopy; aeCopy = endA; ae = aeCopy;
initA.value = -1; keyA = initA;
count0 = 0;
while (a.node != end0) {
previous = (s8)*(u8 *)&keyA.value;
value = (*(u8 **)((u8 *)a.node + 8))[2];
if (previous != (s8)value) { *(u8 *)&keyA.value = value; found = 1; } else found = 0;
if (found) count0++;
a.node = *(void **)((u8 *)a.node + 4);
}
ret = count0;
break;
case 1:
end1 = (u8 *)arg0 + 0x54;
arg0 = *(void **)((u8 *)arg0 + 0x58);
endBCopy.node = end1;
beginBCopy.node = arg0;
beginB = beginBCopy;
bCopy = beginB; b = bCopy;
endB = endBCopy; beCopy = endB; be = beCopy;
initB.value = -1; keyB = initB;
count1 = 0;
while (b.node != end1) {
previous = (s8)*(u8 *)&keyB.value;
value = (*(u8 **)((u8 *)b.node + 8))[1];
if (previous != (s8)value) { *(u8 *)&keyB.value = value; found = 1; } else found = 0;
if (found) count1++;
b.node = *(void **)((u8 *)b.node + 4);
}
ret = count1;
break;
case 2:
end2 = (u8 *)arg0 + 0x54;
arg0 = *(void **)((u8 *)arg0 + 0x58);
endCCopy.node = end2;
beginCCopy.node = arg0;
beginC = beginCCopy;
cCopy = beginC; c = cCopy;
endC = endCCopy; ceCopy = endC; ce = ceCopy;
initC.value = -1; keyC = initC;
count2 = 0;
while (c.node != end2) {
previous = (s8)*(u8 *)&keyC.value;
value = (*(u8 **)((u8 *)c.node + 8))[4];
if (previous != (s8)value) { *(u8 *)&keyC.value = value; found = 1; } else found = 0;
if (found) count2++;
c.node = *(void **)((u8 *)c.node + 4);
}
ret = count2;
break;
default:
ret = (s32)arg0;
break;
}
return ret;
}
#pragma pop
/* Clear the status under the tab-menu cursor and run its clear event. */
void fn_801E960C(void *menu);


void fn_801E96D0(void *menu);
#pragma optimization_level 2
void fn_801E97D4(void *arg0);


void fn_801E9864(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma optimization_level reset
void fn_801E9958(void *);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Initialize a tab menu: look up assets, copy defaults, build text widgets, attach draw callbacks. */
void fn_801E9978(void *menu);


void fn_801E9B80(void *arg0);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_801E9C24(void);


void *fn_801E9C70(void *arg0);


void fn_801E9D0C(void);


void fn_801E9D3C(s32 arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Reload four map resources and refresh the unit map, preserving unit bitmasks. */
void fn_801E9D68(void);
#pragma global_optimizer on
#pragma use_lmw_stmw reset

void fn_801E9E30(s32 *arg0, u8 *arg1);


void fn_801EA018(void *arg0, const u8 *arg1);
#pragma push
#pragma optimization_level 3
struct Key { u8 value; };
void fn_801EA248(s32 *arg0, const u8 *arg1);
#pragma pop
void fn_801EA430(void *arg0);
#pragma optimization_level reset
void fn_801EA514(s32 *arg0, s32 *arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_801EA618(s32 *arg0,s32 *arg1,u8 *unused);
#pragma pop
void fn_801EA7BC(void *arg0, void *arg1);


/* Functions from 0x801E4540 to 0x801EA8C0, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

extern f32 lbl_8036B6E8;
#include "global.h"
#include "ef.h"

extern u16* lbl_80332020;