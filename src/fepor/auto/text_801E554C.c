// Segment 0x801e554c-0x801e8b38 of fepor unit text_801E554C (tools/carve.py).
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
#pragma opt_propagation off
#pragma opt_loop_invariants off
void fn_801E554C(u8 *arg0) {
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A248(void);
    s32 fn_800102BC(s32, f32);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void*, u32);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800076EC(void);
    void fn_80007790(f32, f32, f32, f32);
    void fn_80007668(s32 *);
    void fn_80007884(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    u8 fn_80105BC0(void *, u8);
    s8 fn_801E4A60(void *, u8);
    void fn_801E5C1C(void *, s16, s16, s16, s16, s32, void *);
    extern f32 lbl_8036B70C, lbl_8036B710, lbl_8036B714, lbl_8036B6E8, lbl_8036B6EC, lbl_8036B718, lbl_8036B71C;
    extern u8 lbl_80330708[];
    extern u8 lbl_80332000[];
    extern s16 lbl_8036833C[4];

    struct Node { struct Node *prev; struct Node *next; u8 *data; };

    u8 color[4];
    s32 color_word;
    u8 *self;
    struct Node *node;
    s16 *rect;
    s32 row;
    s32 y1;
    s16 y0;
    u8 *tbl74;
    u8 *tbl84;
    struct Node *end;
    s8 t;
    s16 pad;
    s16 pad2;
    s16 y;
    s32 yline;
    s16 w;
    s16 x2;
    s32 rem;
    s32 page;
    s8 p;
    s8 lim;
    u8 in_view;
    u8 mark;
    s32 sel;
    void *str;
    void *str2;
    s32 unk36;
    struct Node *cur;

    self = arg0;
    fn_8000A258();
    fn_80009D74(lbl_8036B70C, lbl_8036B710, lbl_8036B714, lbl_8036B6E8);
    fn_8000A248();

    unk36 = *(s16 *)(self + 0x36);
    end = (struct Node *)(self + 0x54);
    node = *(struct Node **)(self + 0x58);
    row = (s8)(unk36 / 32);
    t = row;
    if (row >= 0) {
        goto walk_fwd_chk;
        walk_fwd:
        node = node->next;
        t -= 1;
        walk_fwd_chk:
        if (t > 0) goto walk_fwd;
    } else {
        goto walk_back_chk;
        walk_back:
        node = node->prev;
        t += 1;
        walk_back_chk:
        if (t < 0) goto walk_back;
    }

    rem = unk36 % 32;
    y0 = 8 - rem;
    y1 = y0 + (s16)((0x20 - fn_800102BC(-1, lbl_8036B6E8)) >> 1);
    rect = lbl_8036833C;
    tbl74 = lbl_80330708 + 0x74;
    tbl84 = lbl_80330708 + 0x84;
    goto loop_chk;

    loop_body:
    if ((s8)node->data[0] < 0) {
        pad = (s16)((0x20 - (s16)(rect[3] - rect[1])) >> 1);
        pad2 = (s16)(pad + 0xC);
        fn_8006ECCC(*(s32 *)(self + 0x64), lbl_80332000, 0xC);
        fn_8000A258();
        fn_8000A174(lbl_80332000, 0x11);
        fn_8000A248();
        fn_80007898(1);
        y = (s16)((((s8)(row - page) << 5) + 8) - rem);
        yline = y + pad;
        fn_8000770C(lbl_8036B718, (f32)(s16)yline, (f32)lbl_8036833C[0], (f32)rect[1],
                    (f32)(s16)(rect[2] - lbl_8036833C[0]), (f32)(s16)(rect[3] - rect[1]));
        fn_800076EC();
        x2 = (s16)(0x208 - (s16)(rect[2] - lbl_8036833C[0]));
        fn_8000A258();
        fn_8000A174(lbl_80332000, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x2, (f32)(s16)yline, (f32)lbl_8036833C[0], (f32)rect[1],
                    (f32)(s16)(rect[2] - lbl_8036833C[0]), (f32)(s16)(rect[3] - rect[1]));
        color[0] = 0xFF;
        w = (s16)(rect[2] - lbl_8036833C[0]);
        color[1] = 0xFF;
        color[2] = 0xFF;
        x2 = (s16)(0x208 - w);
        color[3] = 0x4C;
        fn_8000A258();
        fn_8000A174(0, 0x12);
        fn_8000A248();
        fn_80007898(4);
        {
            f32 fy = lbl_8036B71C + (f32)(s16)(y + pad2);
            fn_80007790(lbl_8036B71C + (f32)(s16)(w + 8), fy,
                        lbl_8036B71C + (f32)x2, fy);
        }
        color_word = *(s32 *)color;
        fn_80007668(&color_word);
        fn_80007884();
    } else {
        if (fn_801E4A60(self, node->data[4]) == (s8)row) {
            str = fn_8000E0E4(((void **)*(void **)(self + 0x4C))[(s8)node->data[4]]);
            sel = 0;
            t = (s8)*(u8 *)(self + 0x33);
            cur = *(struct Node **)(self + 0x58);
            {
                s8 idx = (s8)node->data[4];
                if (t >= 0) {
                    goto sel_fwd_chk;
                    sel_fwd:
                    cur = cur->next;
                    t -= 1;
                    sel_fwd_chk:
                    if (t > 0) goto sel_fwd;
                } else {
                    goto sel_back_chk;
                    sel_back:
                    cur = cur->prev;
                    t += 1;
                    sel_back_chk:
                    if (t < 0) goto sel_back;
                }
                switch ((s8)*(u8 *)(self + 0x31)) {
                case 0:
                    sel = (idx == (s8)*(u8 *)(self + 0x32));
                    break;
                case 1:
                    switch ((s8)*(u8 *)(self + 0x30)) {
                    case 0:
                        sel = (idx == (s8)cur->data[2]);
                        break;
                    case 1:
                        sel = (idx == (s8)cur->data[1]);
                        break;
                    case 2:
                        sel = (idx == (s8)cur->data[4]);
                        break;
                    }
                    break;
                }
            }
            fn_801E5C1C(self, 0x13, (s16)(y0 + 3), 0x5A, 0x1A, sel, str);
        }
        mark = 0;
        if (fn_80105BC0(tbl74, node->data[0]) != 0) {
            mark = fn_80105BC0(tbl84, node->data[0]) != 0 ? 1 : 0x14;
        }
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0x88, (s16)y1, mark, 1, 0, (f32)lbl_8036B6E8,
                    (f32)lbl_8036B6EC, fn_8000E0E4(*(void **)(node->data + 0xC)));
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        str2 = fn_8000E0E4(((void **)*(void **)(self + 0x44))[(s8)node->data[2]]);
        {
            s16 x = (s16)((s16)((0x58 - fn_80010B78(str2, -1, lbl_8036B6E8)) >> 1) + 0x140);
            fn_8001003C(x, (s16)y1, mark, 1, 0, (f32)lbl_8036B6E8, (f32)lbl_8036B6EC, str2);
        }
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0x1A0, (s16)y1, mark, 1, 0,
                    (f32)lbl_8036B6E8,
                    (f32)lbl_8036B6EC, fn_8000E0E4(((void **)*(void **)(self + 0x48))[(s8)node->data[1]]));
    }

    node = node->next;
    y1 += 0x20;
    y0 += 0x20;
    row++;

    loop_chk:
    unk36 = *(s16 *)(self + 0x36);
    rem = unk36 % 32;
    page = unk36 / 32;
    p = (s8)page;
    lim = p + 8;
    if (rem != 0) {
        lim = p + 9;
    }
    in_view = (p <= (s8)row && (s8)row <= lim);
    if (in_view != 0 && node != end) {
        goto loop_body;
    }
}
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma push
#pragma opt_propagation off
void fn_801E5C1C(s32 unused, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5, void *arg6) {
    s32 fn_80010B78(void *, s32, f32);
    s32 fn_800102BC(s32, f32);
    void fn_8000A258(void);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007790(f32, f32, f32, f32);
    void fn_80007668(s32 *);
    void fn_80007884(void);
    void fn_8001019C(s16, s16, u8, void *, ...);
    void fn_80009C0C(f32);
    void fn_800077D8(f32, f32, f32, f32);
    extern f32 lbl_8036B6E8;
    extern f32 lbl_8036B71C;
    extern f32 lbl_8036B720;
    extern f32 lbl_8036B724;
    u8 border[4];
    u8 fill[4];
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 f_top;
    f32 f_right;
    f32 f_bottom;
    f32 f_left;
    s16 x;
    s16 y;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    s16 half_w;
    s16 half_h;
    u32 c;
    s16 tw;
    s32 th;
    s32 mode;
    s32 px;
    s32 py;

    tw = (s16)fn_80010B78(arg6, -1, lbl_8036B6E8);
    th = fn_800102BC(-1, lbl_8036B6E8);
    x = arg1;
    y = arg2;
    left = (s16)(x - 1);
    top = (s16)(y - 1);
    right = (s16)(x + arg3);
    bottom = (s16)(y + arg4);
    half_w = (s16)((arg3 - tw) >> 1);
    half_h = (s16)((arg4 - (s16)th) >> 1);

    c = 0x0B4A39FF;
    if (arg5 != 0) {
        c = 0x318D7FFF;
    }
    border[0] = (u8)(c >> 24);
    c = 0x0B4A39FF;
    if (arg5 != 0) {
        c = 0x318D7FFF;
    }
    border[1] = (u8)(c >> 16);
    c = 0x0B4A39FF;
    if (arg5 != 0) {
        c = 0x318D7FFF;
    }
    border[2] = (u8)(c >> 8);
    c = 0x0B4A39FF;
    if (arg5 != 0) {
        c = 0x318D7FFF;
    }
    border[3] = (u8)c;

    fill[0] = 0x1E;
    fill[1] = 0x1E;
    fill[2] = 0x1E;
    fill[3] = 0xFF;

    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(4);
    f_top = lbl_8036B71C + (f32)top;
    f_left = lbl_8036B71C + (f32)left;
    f_right = lbl_8036B71C + (f32)right;
    fn_80007790(f_left, f_top, f_right, f_top);
    sp14 = *(s32 *)border;
    fn_80007668(&sp14);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(4);
    f_bottom = lbl_8036B71C + (f32)bottom;
    fn_80007790(f_right, f_top, f_right, f_bottom);
    sp10 = *(s32 *)border;
    fn_80007668(&sp10);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(4);
    fn_80007790(f_right, f_bottom, f_left, f_bottom);
    spC = *(s32 *)border;
    fn_80007668(&spC);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(4);
    fn_80007790(f_left, f_bottom, f_left, f_top);
    sp8 = *(s32 *)border;
    fn_80007668(&sp8);
    fn_80007884();

    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    px = (s32)(s16)(x + half_w);
    py = y + half_h;
    mode = 0x16;
    py = (s16)py;
    if (arg5 != 0) {
        mode = 0x15;
    }
    fn_8001019C((s16)px, (s16)py, (u8)mode, arg6);

    fn_8000A258();
    fn_80009C0C(lbl_8036B720);
    fn_8000A248();

    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)arg1, (f32)arg2, (f32)arg3, (f32)arg4);
    sp18 = *(s32 *)fill;
    fn_80007668(&sp18);

    fn_8000A258();
    fn_80009C0C(lbl_8036B724);
    fn_8000A248();
}
void fn_801E601C(u8 *arg0) {
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A248(void);
    s32 fn_800102BC(s32, f32);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void*, u32);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800076EC(void);
    void fn_80007790(f32, f32, f32, f32);
    void fn_80007668(s32 *);
    void fn_80007884(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    u8 fn_80105BC0(void *, u8);
    s8 fn_801E4A60(void *, u8);
    void fn_801E5C1C(void *, s16, s16, s16, s16, s32, void *);
    extern f32 lbl_8036B70C, lbl_8036B710, lbl_8036B714, lbl_8036B6E8, lbl_8036B6EC, lbl_8036B718, lbl_8036B71C;
    extern u8 lbl_80330708[];
    extern u8 lbl_80332000[];
    extern s16 lbl_8036833C[4];

    struct Node { struct Node *prev; struct Node *next; u8 *data; };

    u8 color[4];
    s32 color_word;
    u8 *self;
    struct Node *node;
    s32 y1;
    s16 *rect;
    s32 row;
    s16 y0;
    u8 *tbl74;
    struct Node *end;
    u8 *tbl84;
    s8 t;
    s16 pad;
    s16 pad2;
    s16 y;
    s32 yline;
    s16 w;
    s16 x2;
    s32 rem;
    s32 page;
    s8 p;
    s8 lim;
    u8 in_view;
    u8 mark;
    s32 sel;
    void *str;
    void *str2;
    s32 unk36;
    struct Node *cur;

    self = arg0;
    fn_8000A258();
    fn_80009D74(lbl_8036B70C, lbl_8036B710, lbl_8036B714, lbl_8036B6E8);
    fn_8000A248();

    unk36 = *(s16 *)(self + 0x36);
    end = (struct Node *)(self + 0x54);
    node = *(struct Node **)(self + 0x58);
    row = (s8)(unk36 / 32);
    t = row;
    if (row >= 0) {
        goto walk_fwd_chk;
        walk_fwd:
        node = node->next;
        t -= 1;
        walk_fwd_chk:
        if (t > 0) goto walk_fwd;
    } else {
        goto walk_back_chk;
        walk_back:
        node = node->prev;
        t += 1;
        walk_back_chk:
        if (t < 0) goto walk_back;
    }

    rem = unk36 % 32;
    y0 = 8 - rem;
    y1 = y0 + (s16)((0x20 - fn_800102BC(-1, lbl_8036B6E8)) >> 1);
    rect = lbl_8036833C;
    tbl74 = lbl_80330708 + 0x74;
    tbl84 = lbl_80330708 + 0x84;
    goto loop_chk;

    loop_body:
    if ((s8)node->data[0] < 0) {
        pad = (s16)((0x20 - (s16)(rect[3] - rect[1])) >> 1);
        pad2 = (s16)(pad + 0xC);
        fn_8006ECCC(*(s32 *)(self + 0x64), lbl_80332000, 0xC);
        fn_8000A258();
        fn_8000A174(lbl_80332000, 0x11);
        fn_8000A248();
        fn_80007898(1);
        y = (s16)((((s8)(row - page) << 5) + 8) - rem);
        yline = y + pad;
        fn_8000770C(lbl_8036B718, (f32)(s16)yline, (f32)lbl_8036833C[0], (f32)rect[1],
                    (f32)(s16)(rect[2] - lbl_8036833C[0]), (f32)(s16)(rect[3] - rect[1]));
        fn_800076EC();
        x2 = (s16)(0x208 - (s16)(rect[2] - lbl_8036833C[0]));
        fn_8000A258();
        fn_8000A174(lbl_80332000, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x2, (f32)(s16)yline, (f32)lbl_8036833C[0], (f32)rect[1],
                    (f32)(s16)(rect[2] - lbl_8036833C[0]), (f32)(s16)(rect[3] - rect[1]));
        color[0] = 0xFF;
        w = (s16)(rect[2] - lbl_8036833C[0]);
        color[1] = 0xFF;
        color[2] = 0xFF;
        x2 = (s16)(0x208 - w);
        color[3] = 0x4C;
        fn_8000A258();
        fn_8000A174(0, 0x12);
        fn_8000A248();
        fn_80007898(4);
        {
            f32 fy = lbl_8036B71C + (f32)(s16)(y + pad2);
            fn_80007790(lbl_8036B71C + (f32)(s16)(w + 8), fy,
                        lbl_8036B71C + (f32)x2, fy);
        }
        color_word = *(s32 *)color;
        fn_80007668(&color_word);
        fn_80007884();
    } else {
        if (fn_801E4A60(self, node->data[1]) == (s8)row) {
            str = fn_8000E0E4(((void **)*(void **)(self + 0x48))[(s8)node->data[1]]);
            sel = 0;
            t = (s8)*(u8 *)(self + 0x33);
            cur = *(struct Node **)(self + 0x58);
            {
                s8 idx = (s8)node->data[1];
                if (t >= 0) {
                    goto sel_fwd_chk;
                    sel_fwd:
                    cur = cur->next;
                    t -= 1;
                    sel_fwd_chk:
                    if (t > 0) goto sel_fwd;
                } else {
                    goto sel_back_chk;
                    sel_back:
                    cur = cur->prev;
                    t += 1;
                    sel_back_chk:
                    if (t < 0) goto sel_back;
                }
                switch ((s8)*(u8 *)(self + 0x31)) {
                case 0:
                    sel = (idx == (s8)*(u8 *)(self + 0x32));
                    break;
                case 1:
                    switch ((s8)*(u8 *)(self + 0x30)) {
                    case 0:
                        sel = (idx == (s8)cur->data[2]);
                        break;
                    case 1:
                        sel = (idx == (s8)cur->data[1]);
                        break;
                    case 2:
                        sel = (idx == (s8)cur->data[4]);
                        break;
                    }
                    break;
                }
            }
            fn_801E5C1C(self, 0x13, (s16)(y0 + 3), 0x5A, 0x1A, sel, str);
        }
        mark = 0;
        if (fn_80105BC0(tbl74, node->data[0]) != 0) {
            mark = fn_80105BC0(tbl84, node->data[0]) != 0 ? 1 : 0x14;
        }
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0x88, (s16)y1, mark, 1, 0, (f32)lbl_8036B6E8,
                    (f32)lbl_8036B6EC, fn_8000E0E4(*(void **)(node->data + 0xC)));
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        str2 = fn_8000E0E4(((void **)*(void **)(self + 0x44))[(s8)node->data[2]]);
        {
            s16 x = (s16)((s16)((0x58 - fn_80010B78(str2, -1, lbl_8036B6E8)) >> 1) + 0x140);
            fn_8001003C(x, (s16)y1, mark, 1, 0, (f32)lbl_8036B6E8, (f32)lbl_8036B6EC, str2);
        }
    }

    node = node->next;
    y1 += 0x20;
    y0 += 0x20;
    row++;

    loop_chk:
    unk36 = *(s16 *)(self + 0x36);
    rem = unk36 % 32;
    page = unk36 / 32;
    p = (s8)page;
    lim = p + 8;
    if (rem != 0) {
        lim = p + 9;
    }
    in_view = (p <= (s8)row && (s8)row <= lim);
    if (in_view != 0 && node != end) {
        goto loop_body;
    }
}
static inline s16 G0_801E6694(const void *p) {
    return *(s16 *)((u8 *)p + 0x36);
}
static inline s8 W4_fn_801E4A60(void * w0, s32 w1) {
    s8 fn_801E4A60(void *, s32);
    return fn_801E4A60(w0, w1);
}
static inline u8 W5_fn_80105BC0(void * w0, u8 w1) {
    u8 fn_80105BC0(void *, u8);
    return fn_80105BC0(w0, w1);
}
void fn_801E6694(void *self) {
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A248(void);
    s32 fn_800102BC(s32, f32);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void*, u32);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800076EC(void);
    void fn_80007790(f32, f32, f32, f32);
    void fn_80007668(s32 *);
    void fn_80007884(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    u8 fn_80105BC0(void *, u8);
    s8 fn_801E4A60(void *, u8);
    void fn_801E5C1C(void *, s16, s16, s16, s16, s32, void *);
    extern const f32 lbl_8036B70C, lbl_8036B710, lbl_8036B714, lbl_8036B6E8, lbl_8036B6EC, lbl_8036B718, lbl_8036B71C;
    extern u8 lbl_80330708[];
    extern u8 lbl_80332000[];
    extern s16 lbl_8036833C[4];

    struct Node { struct Node *prev; struct Node *next; u8 *data; };

    u8 color[4];
    s32 color_word;
    struct Node *node;
    struct Node *sent;
    void *tbl74;
    void *tbl84;
    s8 row;
    s8 t;
    s16 y0;
    s32 y1;
    s16 pad;
    s16 pad2;
    s16 y;
    s16 w;
    s16 x2;
    s32 yline;
    s32 rem;
    s32 page;
    s32 lim;
    u8 in_view;
    u8 mark;
    u32 sel;
    void *str;
    s32 unk36;
    struct Node *cur;

    fn_8000A258();
    fn_80009D74(lbl_8036B70C, lbl_8036B710, lbl_8036B714, lbl_8036B6E8);
    fn_8000A248();

    unk36 = G0_801E6694(self);
    sent = (struct Node *)((u8 *)self + 0x54);
    node = *(struct Node **)((u8 *)self + 0x58);
    row = (s8)(unk36 / 32);
    t = row;
    if (row >= 0) {
        goto walk_fwd_chk;
        walk_fwd:
        node = node->next;
        t -= 1;
        walk_fwd_chk:
        if (t > 0) goto walk_fwd;
    } else {
        goto walk_back_chk;
        walk_back:
        node = node->prev;
        t += 1;
        walk_back_chk:
        if (t < 0) goto walk_back;
    }

    rem = unk36 % 32;
    y0 = (s16)(8 - rem);
    y1 = y0 + (s16)((0x20 - fn_800102BC(-1, lbl_8036B6E8)) >> 1);
    tbl74 = lbl_80330708 + 0x74;
    tbl84 = lbl_80330708 + 0x84;
    goto loop_chk;

    loop_body:
    if ((s8)node->data[0] < 0) {
        pad = (s16)((0x20 - (s16)(lbl_8036833C[3] - lbl_8036833C[1])) >> 1);
        pad2 = (s16)(pad + 0xC);
        fn_8006ECCC(*(s32 *)((u8 *)self + 0x64), lbl_80332000, 0xC);
        fn_8000A258();
        fn_8000A174(lbl_80332000, 0x11);
        fn_8000A248();
        fn_80007898(1);
        y = (s16)((((s8)(row - (s8)page) << 5) + 8) - rem);
        yline = y + pad;
        w = (s16)(lbl_8036833C[2] - lbl_8036833C[0]);
        fn_8000770C(lbl_8036B718, (f32)(s16)yline, (f32)lbl_8036833C[0], (f32)lbl_8036833C[1],
                    (f32)w, (f32)(s16)(lbl_8036833C[3] - lbl_8036833C[1]));
        fn_800076EC();
        x2 = (s16)(0x208 - (s16)(lbl_8036833C[2] - lbl_8036833C[0]));
        fn_8000A258();
        fn_8000A174(lbl_80332000, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_8000770C((f32)x2, (f32)(s16)yline, (f32)lbl_8036833C[0], (f32)lbl_8036833C[1],
                    (f32)(s16)(lbl_8036833C[2] - lbl_8036833C[0]), (f32)(s16)(lbl_8036833C[3] - lbl_8036833C[1]));
        color[0] = 0xFF;
        w = (s16)(lbl_8036833C[2] - lbl_8036833C[0]);
        color[1] = 0xFF;
        color[2] = 0xFF;
        x2 = (s16)(0x208 - w);
        color[3] = 0x4C;
        fn_8000A258();
        fn_8000A174(0, 0x12);
        fn_8000A248();
        fn_80007898(4);
        {
            f32 fy = lbl_8036B71C + (f32)(s16)(y + pad2);
            fn_80007790(lbl_8036B71C + (f32)(s16)(w + 8), fy,
                        lbl_8036B71C + (f32)x2, fy);
        }
        color_word = *(s32 *)color;
        fn_80007668(&color_word);
        fn_80007884();
    } else {
        if (W4_fn_801E4A60(self, node->data[2]) == (s8)row) {
            str = fn_8000E0E4(((void **)*(void **)((u8 *)self + 0x44))[(s8)node->data[2]]);
            sel = 0;
            t = (s8)*(u8 *)((u8 *)self + 0x33);
            cur = *(struct Node **)((u8 *)self + 0x58);
            {
                s32 idx = (s8)node->data[2];
                if (t >= 0) {
                    goto sel_fwd_chk;
                    sel_fwd:
                    cur = cur->next;
                    t -= 1;
                    sel_fwd_chk:
                    if (t > 0) goto sel_fwd;
                } else {
                    goto sel_back_chk;
                    sel_back:
                    cur = cur->prev;
                    t += 1;
                    sel_back_chk:
                    if (t < 0) goto sel_back;
                }
                switch ((s8)*(u8 *)((u8 *)self + 0x31)) {
                case 0:
                    sel = (idx == (s8)*(u8 *)((u8 *)self + 0x32));
                    break;
                case 1:
                    switch ((s8)*(u8 *)((u8 *)self + 0x30)) {
                    case 0:
                        sel = (idx == (s8)cur->data[2]);
                        break;
                    case 1:
                        sel = (idx == (s8)cur->data[1]);
                        break;
                    case 2:
                        sel = (idx == (s8)cur->data[4]);
                        break;
                    }
                    break;
                }
            }
            fn_801E5C1C(self, 0x13, (s16)(y0 + 3), 0x5A, 0x1A, sel, str);
        }
        mark = 0;
        if (W5_fn_80105BC0(tbl74, node->data[0]) != 0) {
            mark = (u8)(fn_80105BC0(tbl84, node->data[0]) != 0 ? 1 : 0x14);
        }
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0x88, (s16)y1, mark, 1, 0, lbl_8036B6E8,
                    lbl_8036B6EC, fn_8000E0E4(*(void **)(node->data + 0xC)));
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0x148, (s16)y1, mark, 1, 0,
                    lbl_8036B6E8,
                    lbl_8036B6EC, fn_8000E0E4(((void **)*(void **)((u8 *)self + 0x48))[(s8)node->data[1]]));
    }

    node = node->next;
    y1 += 0x20;
    y0 += 0x20;
    row += 1;

    loop_chk:
    unk36 = *(s16 *)((u8 *)self + 0x36);
    rem = unk36 % 32;
    page = unk36 / 32;
    lim = (s8)page + 8;
    if (rem != 0) {
        lim = (s8)page + 9;
    }
    in_view = 0;
    if ((s8)page <= (s8)row && (s8)row <= (s8)lim) {
        in_view = 1;
    }
    if (in_view != 0 && node != sent) {
        goto loop_body;
    }
}
typedef struct { s16 x, y, x2, y2; } Rect;
static inline void DrawSub(Rect *r, f32 dx, f32 dy) {
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    fn_8000770C(dx, dy, (f32)r->x, (f32)r->y, (f32)(s16)(r->x2 - r->x), (f32)(s16)(r->y2 - r->y));
}
static inline void DrawRect(Rect *r) {
    void fn_800077B0(f32, f32, f32, f32);
    fn_800077B0((f32)r->x, (f32)r->y, (f32)(s16)(r->x2 - r->x), (f32)(s16)(r->y2 - r->y));
}
void fn_801E6CEC(void *arg0) {
    typedef struct { u8 r, g, b, a; } Color;
    void fn_80007358(f32, f32);
    void fn_80007668(Color *);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007790(f32, f32, f32, f32);
    void fn_800077B0(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B8C(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_80057020(void *);
    void fn_8006ECCC(void *, void *, s32);
    extern u8 lbl_80332000[];
    extern Rect lbl_80368304;
    extern Rect lbl_8036831C;
    extern Rect lbl_80368324;
    extern Rect lbl_8036832C;
    extern Rect lbl_80368334;
    extern Rect lbl_80368344;
    extern Rect lbl_8036834C;
    extern Rect lbl_80368354;
    extern u16 lbl_8036B6D8;
    extern u8 lbl_8036B6DA;
    extern f32 lbl_8036B6E8;
    extern f32 lbl_8036B6EC;
    extern f32 lbl_8036B6F0;
    extern f32 lbl_8036B70C;
    extern f32 lbl_8036B710;
    extern f32 lbl_8036B71C;
    extern f32 lbl_8036B728;
    extern f32 lbl_8036B72C;
    extern f32 lbl_8036B730;
    extern f32 lbl_8036B734;
    extern f32 lbl_8036B738;
    extern f32 lbl_8036B73C;
    extern f32 lbl_8036B740;
    extern f32 lbl_8036B744;
    extern f32 lbl_8036B748;
    extern f32 lbl_8036B74C;
    extern f32 lbl_8036B750;
    extern f32 lbl_8036B754;

    u8 pal[3];
    s16 w1, w2, w3, h2;
    s16 xL, xR;
    Color c0, c1;
    s32 y0;
    f32 fy1, fy0;
    s16 h2_3, w1_3, w2_3, w3_3;
    s16 h;
    Color tmp0, tmp1, tmp2, tmp3;
    s16 h2_1, w1_1, w2_1, w3_1;
    s16 h2_2, w1_2, w2_2, w3_2;

    fn_8000A258();
    fn_80009D74(lbl_8036B70C, lbl_8036B728, lbl_8036B6F0, lbl_8036B6E8);
    fn_80009B8C(0xFF);
    fn_8000A248();
    *(u16 *)pal = lbl_8036B6D8;
    pal[2] = lbl_8036B6DA;
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, pal[(s8)((u8 *)arg0)[0x30]]);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    DrawSub(&lbl_80368304, 0.0f, 0.0f);
    h = (s16)(lbl_80368304.y2 - lbl_80368304.y);
    c0.r = 0xC5; c0.g = 0xA6; c0.b = 0x4B; c0.a = 0xFF;
    c1.r = 0x66; c1.g = 0x45; c1.b = 0x18; c1.a = 0xFF;
    fn_8000A258();
    fn_8000A174(NULL, 0x12);
    fn_8000A248();
    fn_80007898(4);
    y0 = h + 0x136;
    fy0 = lbl_8036B71C + (f32)h;
    fy1 = lbl_8036B71C + (f32)(s16)y0;
    fn_80007790(lbl_8036B71C, fy0, lbl_8036B71C, fy1);
    tmp0 = c0;
    fn_80007668(&tmp0);
    fn_80007884();
    fn_8000A258();
    fn_8000A174(NULL, 0x12);
    fn_8000A248();
    fn_80007898(4);
    fn_80007790(lbl_8036B72C, fy0, lbl_8036B72C, fy1);
    tmp1 = c1;
    fn_80007668(&tmp1);
    fn_80007884();
    fn_8000A258();
    fn_8000A174(NULL, 0x12);
    fn_8000A248();
    fn_80007898(4);
    fn_80007790(lbl_8036B730, fy0, lbl_8036B730, fy1);
    tmp2 = c0;
    fn_80007668(&tmp2);
    fn_80007884();
    fn_8000A258();
    fn_8000A174(NULL, 0x12);
    fn_8000A248();
    fn_80007898(4);
    fn_80007790(lbl_8036B734, fy0, lbl_8036B734, fy1);
    tmp3 = c1;
    fn_80007668(&tmp3);
    fn_80007884();
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 0xD);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    DrawSub(&lbl_80368344, lbl_8036B6EC, (f32)(s16)y0);
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 0xE);
    w1 = (s16)(lbl_80368344.x2 - lbl_80368344.x);
    w2 = (s16)(lbl_80368354.x2 - lbl_80368354.x);
    h2 = (s16)(lbl_8036834C.y2 - lbl_8036834C.y);
    w3 = (s16)((0x220 - w1) - w2);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(9);
    fn_800077D8((f32)w1, (f32)(s16)y0, (f32)w3, (f32)h2);
    DrawRect(&lbl_8036834C);
    fn_80007358(lbl_8036B6EC, lbl_8036B6EC);
    fn_80007884();
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 0xF);
    xR = (s16)(0x220 - (s16)(lbl_80368354.x2 - lbl_80368354.x));
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    DrawSub(&lbl_80368354, (f32)xR, (f32)(s16)y0);
    fn_8000A258();
    fn_80009D74(lbl_8036B70C, lbl_8036B710, lbl_8036B6F0, lbl_8036B6E8);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036B738);
    fn_8000A248();
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 8);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(9);
    fn_800077D8(lbl_8036B6EC, lbl_8036B6EC, lbl_8036B73C, lbl_8036B740);
    DrawRect(&lbl_8036831C);
    fn_80007358(lbl_8036B6EC, lbl_8036B6EC);
    fn_80007884();
    fn_8000A258();
    fn_80009D74(lbl_8036B6EC, lbl_8036B6EC, lbl_8036B6F0, lbl_8036B6E8);
    fn_8000A248();
    fn_8000A258();
    fn_80009D74(lbl_8036B70C, lbl_8036B710, lbl_8036B744, lbl_8036B6E8);
    fn_8000A248();
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 9);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    DrawSub(&lbl_80368324, lbl_8036B748, lbl_8036B74C);
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 0xA);
    h2_1 = (s16)(lbl_80368324.y2 - lbl_80368324.y);
    w2_1 = (s16)(lbl_80368334.y2 - lbl_80368334.y);
    w3_1 = (s16)((0x12E - h2_1) - w2_1);
    w1_1 = (s16)(lbl_8036832C.x2 - lbl_8036832C.x);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(9);
    fn_800077D8(lbl_8036B748, (f32)(s16)(h2_1 + 4), (f32)w1_1, (f32)w3_1);
    DrawRect(&lbl_8036832C);
    fn_80007358(lbl_8036B6EC, lbl_8036B6EC);
    fn_80007884();
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 0xB);
    xL = (s16)(0x132 - (s16)(lbl_80368334.y2 - lbl_80368334.y));
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    DrawSub(&lbl_80368334, lbl_8036B748, (f32)xL);
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 9);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    DrawSub(&lbl_80368324, lbl_8036B750, lbl_8036B74C);
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 0xA);
    h2_2 = (s16)(lbl_80368324.y2 - lbl_80368324.y);
    w2_2 = (s16)(lbl_80368334.y2 - lbl_80368334.y);
    w3_2 = (s16)((0x12E - h2_2) - w2_2);
    w1_2 = (s16)(lbl_8036832C.x2 - lbl_8036832C.x);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(9);
    fn_800077D8(lbl_8036B750, (f32)(s16)(h2_2 + 4), (f32)w1_2, (f32)w3_2);
    DrawRect(&lbl_8036832C);
    fn_80007358(lbl_8036B6EC, lbl_8036B6EC);
    fn_80007884();
    fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 0xB);
    xL = (s16)(0x132 - (s16)(lbl_80368334.y2 - lbl_80368334.y));
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    DrawSub(&lbl_80368334, lbl_8036B750, (f32)xL);
    if ((s32)((u8 *)arg0)[0x30] == 2) {
        fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 9);
        fn_8000A258();
        fn_8000A174(lbl_80332000, 0x11);
        fn_8000A248();
        fn_80007898(1);
        DrawSub(&lbl_80368324, lbl_8036B754, lbl_8036B74C);
        fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 0xA);
        h2_3 = (s16)(lbl_80368324.y2 - lbl_80368324.y);
        w2_3 = (s16)(lbl_80368334.y2 - lbl_80368334.y);
        w3_3 = (s16)((0x12E - h2_3) - w2_3);
        w1_3 = (s16)(lbl_8036832C.x2 - lbl_8036832C.x);
        fn_8000A258();
        fn_8000A174(lbl_80332000, 0x11);
        fn_8000A248();
        fn_80007898(9);
        fn_800077D8(lbl_8036B754, (f32)(s16)(h2_3 + 4), (f32)w1_3, (f32)w3_3);
        DrawRect(&lbl_8036832C);
        fn_80007358(lbl_8036B6EC, lbl_8036B6EC);
        fn_80007884();
        fn_8006ECCC(*(void **)((u8 *)arg0 + 0x64), lbl_80332000, 0xB);
        xL = (s16)(0x132 - (s16)(lbl_80368334.y2 - lbl_80368334.y));
        fn_8000A258();
        fn_8000A174(lbl_80332000, 0x11);
        fn_8000A248();
        fn_80007898(1);
        DrawSub(&lbl_80368334, lbl_8036B754, (f32)xL);
    }
    fn_80057020(*(void **)((u8 *)arg0 + 0x5C));
}
#pragma push
#pragma global_optimizer off
void fn_801E7D18(void *arg0) {
    f32 fn_800067BC(s32, u8, f32, f32, f32, f32);
    void fn_80009B8C(s32);
    void fn_80009C20( f32, f32, f32, f32, f32, f32, f32, f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800102BC(s32, f32);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    void fn_8008BF68(s16, s16, s32);
    void fn_801E7FC0(void *);
    extern f64 lbl_8036B6E0;
    extern f32 lbl_8036B6E8;
    extern f32 lbl_8036B6EC;
    extern f32 lbl_8036B718;
    extern f32 lbl_8036B758;
    extern f32 lbl_8036B75C;
    extern f32 lbl_8036B760;
    extern f32 lbl_8036B764;
    extern f32 lbl_8036B768;
    extern f32 lbl_8036B76C;
    extern f32 lbl_8036B770;
    extern f64 lbl_8036B778;

    void *self;
    s8 row;
    s32 mode;
    s32 div;
    s16 y;
    s16 x;
    s32 flag;
    s32 m;
    f32 fade;
    f32 scale;
    s16 xpos;
    s16 drawX;
    s16 drawY;

    self = arg0;
    fn_8000A258();
    fn_80009D74(lbl_8036B6EC, lbl_8036B6EC, lbl_8036B758, lbl_8036B6E8);
    fn_80009B8C(0xFF);
    fn_8000A248();

    mode = (s8)*(u8 *)((u8 *)self + 0x31);
    switch (mode) {
    case 0:
        fn_801E7FC0(self);
        break;
    case 1:
        div = *(s16 *)((u8 *)self + 0x38) / 32;
        row = (s8)*(u8 *)((u8 *)self + 0x33) - div;
        y = (s16)((0x20 - fn_800102BC(-1, lbl_8036B6E8)) >> 1);
        x = *(s16 *)((u8 *)self + 0x3C);
        y = (s16)((s16)(y + 0x62) + (row << 5));
        if (x < 0 || *(s16 *)((u8 *)self + 0x3E) < 0) {
            *(s16 *)((u8 *)self + 0x3C) = 0xA0;
            *(s16 *)((u8 *)self + 0x3E) = y;
        } else {
            *(s16 *)((u8 *)self + 0x3C) = (x + 0xA0 + 1) >> 1;
            *(s16 *)((u8 *)self + 0x3E) = (*(s16 *)((u8 *)self + 0x3E) + y + 1) >> 1;
        }
        drawX = *(s16 *)((u8 *)self + 0x3C);
        drawY = *(s16 *)((u8 *)self + 0x3E);
        flag = 0;
        if (*(u8 *)((u8 *)self + 0x2D) == 0 && *(u8 *)((u8 *)self + 0x2E) == 0) {
            flag = 1;
        }
        fn_8008BF68(drawX, drawY, flag);
        break;
    }

    m = *(u8 *)((u8 *)self + 0x31);
    if (m == 1) {
        if (*(u8 *)((u8 *)arg0 + 0x34) < 8) {
            *(u8 *)((u8 *)self + 0x34) = *(volatile u8 *)((u8 *)self + 0x34) + 1;
        }
    } else if (*(u8 *)((u8 *)arg0 + 0x34) != 0) {
        *(u8 *)((u8 *)self + 0x34) = *(volatile u8 *)((u8 *)self + 0x34) - 1;
    }

    fade = fn_800067BC(5, *(u8 *)((u8 *)self + 0x34), lbl_8036B6EC, lbl_8036B6E8, (f32)*(u8 *)((u8 *)self + 0x34), lbl_8036B718);
    div = *(s16 *)((u8 *)self + 0x38) / 32;
    row = (s8)*(u8 *)((u8 *)self + 0x33) - div;
    scale = (f32)*(u8 *)((u8 *)self + 0x34) * lbl_8036B75C;
    fn_8000A258();
    xpos = (s16)((row << 5) + 0x62);
    fn_80009C20(lbl_8036B760, (f32)xpos, lbl_8036B764, lbl_8036B768, lbl_8036B76C, scale, scale, lbl_8036B6EC);
    fn_80009B8C((s32)(lbl_8036B770 * fade));
    fn_8000A248();
    fn_8008AB7C(0xC4, 0x10, 0x188, 0x18, 0x19, 0x4B, 1);
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}
#pragma global_optimizer reset
#pragma pop
#pragma pop
#pragma optimization_level reset
#pragma peephole on
void fn_801E7FC0(void *arg0) {
    s32 fn_800102BC(s32, f32);
    void fn_8008BF68(s16, s16, s32);
    s32 fn_801E4A60(void *, s8);
    extern f32 lbl_8036B6E8;
    void *self;
    s8 row;
    s8 v;
    s16 x;
    s16 y;
    s32 flag;
    s32 y1;
    self = arg0;
    v = (s8)fn_801E4A60(self, (s8)*(u8 *)((u8 *)self + 0x32));
    row = (s8)(v - (*(s16 *)((u8 *)self + 0x38) / 32));
    y = (s16)((0x20 - fn_800102BC(-1, lbl_8036B6E8)) >> 1);
    x = *(s16 *)((u8 *)self + 0x3C);
    y = (s16)((s16)(y + 0x62) + (row << 5));
    if (x < 0 || *(s16 *)((u8 *)self + 0x3E) < 0) {
        *(s16 *)((u8 *)self + 0x3C) = 0x28;
        *(s16 *)((u8 *)self + 0x3E) = y;
    } else {
        y1 = y + 1;
        *(s16 *)((u8 *)self + 0x3C) = (s16)((x + 0x29) >> 1);
        *(s16 *)((u8 *)self + 0x3E) = (s16)((*(s16 *)((u8 *)self + 0x3E) + y1) >> 1);
    }
    flag = 0;
    x = *(s16 *)((u8 *)self + 0x3C);
    y = *(s16 *)((u8 *)self + 0x3E);
    if (*(u8 *)((u8 *)self + 0x2D) == 0 && *(u8 *)((u8 *)self + 0x2E) == 0) flag = 1;
    fn_8008BF68(x, y, flag);
}

#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_unroll off
static inline void **AdvF_E80B4(void **node, s8 n) {
    while (n > 0) { node = (void **)node[1]; n--; }
    return node;
}
static inline void **AdvB_E80B4(void **node, s8 n) {
    while (n < 0) { node = (void **)*node; n++; }
    return node;
}
static inline void **Advance_E80B4(void **node, s8 n) {
    if (n >= 0) {
        node = AdvF_E80B4(node, n);
    } else {
        node = AdvB_E80B4(node, n);
    }
    return node;
}
static inline s8 G0_801E80B4(const void *p) {
    return *(s8 *)((u8 *)p + 0x33);
}
void fn_801E80B4(void *arg0) {
    u8 fn_801E8B38(void *, void *, s32);
    s32 fn_80230BCC(s32);
    void fn_8000C188(void *);
    void fn_8000C070(void*, u32);
    void fn_80057860(void *, s16);
    u8 fn_80166D8C(void *);
    void fn_801E4900(s16 *, void *);
    void fn_80167190(void *, void *, f32, f32);
    void fn_801475FC(void *, s32);
    u8 fn_801E85A4(void *, s8);
    void *fn_8000E0E4(void *);
    void fn_80056AE0(void *, void *);
    extern u32 *lbl_80367240;
    extern u8 lbl_80330D68[];
    extern u8 lbl_8027EB78[];
    extern f64 lbl_8036B6E0;
    s16 sp1C[2];
    s16 sp18[2];
    s16 sp14[2];
    s16 sp10[2];
    TabListIterator begin;
    TabListIterator it;
    s32 old33;
    u8 *p33;
    s32 max;
    u8 t;
    u32 *pad;
    u32 cur;
    u32 buttons;
    u32 held;
    s32 pos;
    s32 tgt;
    s32 pos32;
    s32 tgt32;
    void *str;
    void **node;
    u8 idx;
    s8 mode;
    u8 b;
    s32 zero;
    s16 scroll;

    old33 = G0_801E80B4(arg0);
    p33 = (u8 *)((u8 *)arg0 + 0x33);
    pad = lbl_80367240;
    held = *(u32 *)((u8 *)pad + 0x10);
    cur = *(u32 *)((u8 *)pad + 4);
    buttons = cur & (*(u32 *)((u8 *)pad + 8) ^ cur);
    max = *(s32 *)((u8 *)arg0 + 0x50);

    if (held & 0x08000008U) {
        t = *p33;
        if ((s8)t == 0) {
            if (buttons == held) {
                *p33 = (u8)(max - 1);
            }
        } else {
            *p33 = (u8)(t - 1);
        }
    } else if (held & 0x04000004U) {
        t = *p33;
        max = max - 1;
        if ((u32)max == (u32)(s8)t) {
            if (buttons == held) {
                *p33 = 0;
            }
        } else {
            *p33 = (u8)(t + 1);
        }
    }

    idx = *p33;
    if (old33 != (s8)idx) {
        if (fn_801E8B38(arg0, p33, old33) != 0) {
            if (fn_80230BCC((s32)(old33 - (s8)*p33)) <= 2) {
                pos = *(s16 *)((u8 *)arg0 + 0x36);
                tgt = *(s16 *)((u8 *)arg0 + 0x38);
                if (pos == tgt) {
                    fn_8000C188(arg0);
                } else {
                    pos32 = pos;
                    tgt32 = tgt;
                    if ((s16)pos32 < (s16)tgt32) {
                        *(s16 *)((u8 *)arg0 + 0x36) = (s16)(*(s16 *)((u8 *)arg0 + 0x3A) + pos);
                    } else {
                        *(s16 *)((u8 *)arg0 + 0x36) = (s16)(pos - *(s16 *)((u8 *)arg0 + 0x3A));
                    }
                    scroll = *(s16 *)((u8 *)arg0 + 0x36);
                fn_80057860(*(void **)((u8 *)arg0 + 0x5C), scroll);
                    if (*(s16 *)((u8 *)arg0 + 0x36) == *(s16 *)((u8 *)arg0 + 0x38)) {
                        fn_8000C188(arg0);
                    }
                }
                fn_8000C070(arg0, 4);
            } else if ((s8)*p33 < old33) {
                *(s16 *)((u8 *)arg0 + 0x36) = 0;
                *(s16 *)((u8 *)arg0 + 0x38) = 0;
                scroll = *(s16 *)((u8 *)arg0 + 0x36);
                fn_80057860(*(void **)((u8 *)arg0 + 0x5C), scroll);
            } else {
                *(s16 *)((u8 *)arg0 + 0x36) = *(s16 *)((u8 *)arg0 + 0x38);
                scroll = *(s16 *)((u8 *)arg0 + 0x36);
                fn_80057860(*(void **)((u8 *)arg0 + 0x5C), scroll);
            }
        }
        if (fn_80166D8C(lbl_80330D68) != 0) {
            fn_801E4900(sp14, arg0);
            str = NULL;
            *(s32 *)sp1C = *(s32 *)sp14;
            switch ((s8)*(u8 *)((u8 *)arg0 + 0x31)) {
            case 0:
                str = lbl_8027EB78 + 0x15B;
                break;
            case 1:
                str = lbl_8027EB78 + 0x166;
                break;
            }
            fn_80167190(lbl_80330D68, str, (f32)sp1C[0], (f32)sp1C[1]);
        }
        fn_801475FC(lbl_8027EB78 + 0x199, 0x64);
        return;
    }

    if (buttons & 0x01000001U) {
        begin.node = *(void ***)((u8 *)arg0 + 0x58);
        it = begin;
        node = Advance_E80B4(it.node, idx);
        mode = (s8)*(u8 *)((u8 *)arg0 + 0x30);
        switch (mode) {
        case 0:
            b = ((u8 *)node[2])[2];
            break;
        case 1:
            b = ((u8 *)node[2])[1];
            break;
        case 2:
            b = ((u8 *)node[2])[4];
            break;
        }
        *(u8 *)((u8 *)arg0 + 0x32) = b;
        zero = 0;
        *(u8 *)((u8 *)arg0 + 0x31) = (u8)zero;
        switch (zero) {
        case 0:
            fn_80056AE0(*(void **)((u8 *)arg0 + 0x60), fn_8000E0E4(lbl_8027EB78 + 0x182));
            break;
        case 1:
            fn_80056AE0(*(void **)((u8 *)arg0 + 0x60), fn_8000E0E4(lbl_8027EB78 + 0x18D));
            break;
        }
        if (fn_801E85A4(arg0, (s8)*(u8 *)((u8 *)arg0 + 0x32)) != 0) {
            *(s16 *)((u8 *)arg0 + 0x3A) = 0x10;
            pos = *(s16 *)((u8 *)arg0 + 0x36);
            tgt = *(s16 *)((u8 *)arg0 + 0x38);
            if (pos == tgt) {
                fn_8000C188(arg0);
            } else {
                pos32 = pos;
                tgt32 = tgt;
                if ((s16)pos32 < (s16)tgt32) {
                    *(s16 *)((u8 *)arg0 + 0x36) = (s16)(*(s16 *)((u8 *)arg0 + 0x3A) + pos);
                } else {
                    *(s16 *)((u8 *)arg0 + 0x36) = (s16)(pos - *(s16 *)((u8 *)arg0 + 0x3A));
                }
                scroll = *(s16 *)((u8 *)arg0 + 0x36);
                fn_80057860(*(void **)((u8 *)arg0 + 0x5C), scroll);
                if (*(s16 *)((u8 *)arg0 + 0x36) == *(s16 *)((u8 *)arg0 + 0x38)) {
                    fn_8000C188(arg0);
                }
            }
            fn_8000C070(arg0, 4);
        }
        if (fn_80166D8C(lbl_80330D68) != 0) {
            fn_801E4900(sp10, arg0);
            str = NULL;
            *(s32 *)sp18 = *(s32 *)sp10;
            switch ((s8)*(u8 *)((u8 *)arg0 + 0x31)) {
            case 0:
                str = lbl_8027EB78 + 0x15B;
                break;
            case 1:
                str = lbl_8027EB78 + 0x166;
                break;
            }
            fn_80167190(lbl_80330D68, str, (f32)sp18[0], (f32)sp18[1]);
        }
        fn_801475FC(lbl_8027EB78 + 0x13F, 0x64);
    }
}
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
s32 fn_801E85A4(void *arg0, s32 arg1) {
#if TARGET_PC   /* callers pass the window object as an s32 (upper register half undefined): widen it */
    arg0 = (void *)fe9_i2p((u32)(uintptr_t)arg0);
#endif
    s8 fn_801E4A60(void *, s32); /* the callee takes a u8 and masks it itself */
    s32 fn_801E8734(void *, s32);
    s32 fn_801E87EC(void *, s32);
    s8 fn_801E8920(void *, s32);
    s32 result;
    s8 v0;
    s8 v1;
    s8 field50;
    s16 f36;
    s32 q;
    s32 rem;
    s32 band;
    u8 inrange;

    result = 0;
    v0 = fn_801E4A60(arg0, arg1);
    v1 = fn_801E8920(arg0, arg1);
    field50 = *(s32 *)((u8 *)arg0 + 0x50);
    if (v0 > 0) {
        v0 -= 1;
    }
    if (v1 < field50 - 1) {
        v1 += 1;
    }
    f36 = *(s16 *)((u8 *)arg0 + 0x36);
    q = f36 / 32;
    rem = f36 % 32;
    band = (s8)q + 8;
    if (rem != 0) {
        band = (s8)q + 9;
    }
    inrange = 0;
    if ((s8)q <= v0) {
        if (v0 <= (s8)band) {
            inrange = 1;
        }
    }
    if (inrange == 0) {
        if ((s8)q < v0) {
            result = fn_801E87EC(arg0, arg1);
        } else {
            result = fn_801E8734(arg0, arg1);
        }
    } else {
        band = (s8)q + 8;
        if (rem != 0) {
            band = (s8)q + 9;
        }
        inrange = 0;
        if ((s8)q <= v1) {
            if (v1 <= (s8)band) {
                inrange = 1;
            }
        }
        if (inrange == 0) {
            if ((s8)q < v1) {
                result = fn_801E87EC(arg0, arg1);
            } else {
                result = fn_801E8734(arg0, arg1);
            }
        }
    }
    return result;
}
#pragma pop
s32 fn_801E8734(void *arg0, s32 arg1) {
    s8 fn_801E4A60(void *, s32); /* the callee takes a u8 and masks it itself */
    s32 v;
    s32 lower;
    s32 q, r, lo;
    u8 ok;
    s8 count;
    count = fn_801E4A60(arg0, arg1);
    if (count > 0) count--;
    v = M2C_FIELD(arg0, s16 *, 0x36);
    q = v / 32;
    lower = (s8)q;
    lo = lower + 8;
    if (v % 32 != 0) lo = lower + 9;
    { s32 upper = (s8)lo; s32 index = (s8)count;
    ok = 0;
    if (lower <= index && index <= upper) ok = 1;
    }
    if (!ok) {
        M2C_FIELD(arg0, s16 *, 0x38) = v - ((s8)((s8)q - count) << 5);
        return 1;
    }
    return 0;
}
s32 fn_801E87EC(void *arg0, s32 arg1)
{
  s8 fn_801E4A60(void *, s32); /* the callee takes a u8 and masks it itself */
  s8 fn_801E8920(void *, s32);
  s8 v0;
  s8 v1;
  s32 f36;
  s32 q;
  s32 rem;
  s32 band;
  s32 t;
  s32 lower;
  s32 first;
  s32 last;
  u8 inrange;
  v0 = fn_801E4A60(arg0, arg1);
  v1 = fn_801E8920(arg0, arg1);
  if (v0 > 0)
  {
    v0--;
  }
  if (((u32) v1) < ((u32) ((*((s32 *) (((s8 *) arg0) + 0x50))) - 1)))
  {
    v1++;
  }
  f36 = *((s16 *) (((s8 *) arg0) + 0x36));
  q = f36 / 32;
  first = v0;
  last = v1;
  t = (s8) ((last - first) + 1);
  rem = f36 % 32;
  lower = (s8) q;
  band = lower + 8;
  if (rem)
  {
    band = lower + 9;
  }
  {
    s32 index = v1;
    s32 upper = (s8) band;
    inrange = 0;
    if ((lower <= index) && (index <= upper))
    {
      inrange = 1;
      rem = f36 % 32;
    }
  }
  if (!inrange)
  {
    if (t <= 9)
    {
      *((s16 *) (((s8 *) arg0) + 0x38)) = (((s8) (last - (((s8) q) + 8))) << 5) + f36;
    }
    else
    {
      *((s16 *) (((s8 *) arg0) + 0x38)) = f36 - (((s8) (((s8) q) - first)) << 5);
    }
    return 1;
  }
  return 0;
}
#pragma push
#pragma global_optimizer on
#pragma optimization_level 4
#pragma opt_common_subs off
s8 fn_801E8920(void *arg0, s32 arg1) {
    typedef struct Frame {
        u8 sp8;
        u8 pad9[3];
        u8 spC;
        u8 padD[3];
        u8 sp10;
        u8 pad11[3];
        u8 sp14;
        u8 pad15[3];
        u8 sp18;
        u8 pad19[3];
        u8 sp1C;
        u8 pad1D[3];
        void *sp20;
        void *sp24;
        void *sp28;
        void *sp2C;
        void *sp30;
        void *sp34;
        void *sp38;
        void *sp3C;
        void *sp40;
        void *sp44;
        void *sp48;
        void *sp4C;
        void *sp50;
        void *sp54;
        void *sp58;
        void *sp5C;
        void *sp60;
        void *sp64;
        void *sp68;
        void *sp6C;
        void *sp70;
        void *sp74;
    } Frame;
    Frame fr;
    Frame *p;
    void *head;
    void *tail;
    u8 match;
    void *node;
    void *data;
    s8 key;
    s8 count;
    s8 flag;
    s8 mode;

    p = &fr;
    mode = *(s8 *)((char *)arg0 + 0x30);
    head = (char *)arg0 + 0x54;
    tail = *(void **)((char *)arg0 + 0x58);

    p->sp3C = head;
    p->sp38 = head;
    p->sp34 = head;
    p->sp30 = head;
    p->sp70 = head;
    p->sp2C = tail;
    p->sp28 = tail;
    p->sp24 = tail;
    p->sp20 = tail;
    p->sp6C = tail;

    switch (mode) {
    case 0:
        p->sp18 = (u8)arg1;
        p->sp1C = (u8)arg1;
        key = (s8)(arg1 & 0xFF);
        p->sp60 = tail;
        p->sp64 = p->sp70;
        goto cond0;
    incr0:
        p->sp64 = node;
    cond0:
        if (*(void *volatile *)&p->sp64 == tail)
            goto found0;
        match = 0;
        node = *(void **)*(void *volatile *)&p->sp64;
        data = *(void **)((char *)node + 8);
        if ((s8)*(u8 *)data >= 0) {
            if (key == (s8)*((u8 *)data + 2))
                match = 1;
        }
        if (!match)
            goto incr0;
    found0:
        p->sp68 = p->sp64;
        p->sp74 = p->sp64;
        break;
    case 1:
        p->sp10 = (u8)arg1;
        p->sp14 = (u8)arg1;
        key = (s8)(arg1 & 0xFF);
        p->sp54 = tail;
        p->sp58 = p->sp70;
        goto cond1;
    incr1:
        p->sp58 = node;
    cond1:
        if (*(void *volatile *)&p->sp58 == tail)
            goto found1;
        match = 0;
        node = *(void **)*(void *volatile *)&p->sp58;
        data = *(void **)((char *)node + 8);
        if ((s8)*(u8 *)data >= 0) {
            if (key == (s8)*((u8 *)data + 1))
                match = 1;
        }
        if (!match)
            goto incr1;
    found1:
        p->sp5C = p->sp58;
        p->sp74 = p->sp58;
        break;
    case 2:
        p->sp8 = (u8)arg1;
        p->spC = (u8)arg1;
        key = (s8)(arg1 & 0xFF);
        p->sp48 = tail;
        p->sp4C = p->sp70;
        goto cond2;
    incr2:
        p->sp4C = node;
    cond2:
        if (*(void *volatile *)&p->sp4C == tail)
            goto found2;
        match = 0;
        node = *(void **)*(void *volatile *)&p->sp4C;
        data = *(void **)((char *)node + 8);
        if ((s8)*(u8 *)data >= 0) {
            if (key == (s8)*((u8 *)data + 4))
                match = 1;
        }
        if (!match)
            goto incr2;
    found2:
        p->sp50 = p->sp4C;
        p->sp74 = p->sp4C;
        break;
    }

    goto test;
next:
    p->sp74 = node;
test:
    node = *(void **)p->sp74;
    data = *(void **)((char *)node + 8);
    if ((s8)*(u8 *)data < 0)
        goto next;
    count = 0;
    p->sp40 = p->sp74;
    p->sp44 = p->sp6C;
    while (p->sp40 != p->sp6C) {
        count++;
        p->sp40 = *(void **)p->sp40;
    }
    return (s8)(count - 1);
}
#pragma pop
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
s32 fn_801E8B38(void *arg0, u8 *arg1, s8 arg2);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_801E8D34(u8 *arg0);
#pragma pop
s32 fn_801E91E8(void *arg0, u8 *arg1);
#pragma push
#pragma optimization_level 2
#pragma scheduling on
#pragma opt_propagation off
#pragma opt_common_subs off
s32 fn_801E9410(void *arg0);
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