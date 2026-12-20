// Cut from fepor-decomp unit auto__text_80143784.c (tools/cut_fepor.py).
/* Functions from 0x80132800 to 0x80149F38, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
struct MenuCenteredLabel {
virtual void v0()=0;
virtual void *getText()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual void v16()=0;
virtual void v17()=0;
virtual void v18()=0;
virtual void v19()=0;
virtual void v20()=0;
virtual u8 test(s32)=0;
};
struct MenuCenteredPanel { u32 pad;
virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual void v16()=0;
virtual void v17()=0;
virtual void v18()=0;
virtual void v19()=0;
virtual void v20()=0;
virtual void v21()=0;
virtual void v22()=0;
virtual void v23()=0;
virtual void v24()=0;
virtual void v25()=0;
virtual void v26()=0;
virtual void v27()=0;
virtual void v28()=0;
virtual void v29()=0;
virtual void v30()=0;
virtual void v31()=0;
virtual void v32()=0;
virtual void v33()=0;
virtual void v34()=0;
virtual void v35()=0;
virtual void v36()=0;
virtual void v37()=0;
virtual s32 height()=0;
};
#pragma cplusplus reset
#pragma cplusplus on
struct MenuDDEntry { u8 pad[0x40]; u8 id; };
struct MenuDD { u8 pad[4];
virtual s32 v0()=0;
virtual s32 v1()=0;
virtual s32 v2()=0;
virtual s32 v3()=0;
virtual s32 v4()=0;
virtual s32 v5()=0;
virtual s32 v6()=0;
virtual s32 v7()=0;
virtual s32 v8()=0;
virtual s32 v9()=0;
virtual s32 v10()=0;
virtual s32 v11()=0;
virtual s32 v12()=0;
virtual s32 v13()=0;
virtual s32 v14()=0;
virtual s32 v15()=0;
virtual s32 v16()=0;
virtual s32 v17()=0;
virtual s32 v18()=0;
virtual s32 v19()=0;
virtual s32 v20()=0;
virtual s32 v21()=0;
virtual s32 v22()=0;
virtual s32 v23()=0;
virtual s32 v24()=0;
virtual s32 v25()=0;
virtual s32 v26()=0;
virtual s32 v27()=0;
virtual s32 v28()=0;
virtual s32 v29()=0;
virtual s32 v30()=0;
virtual s32 v31()=0;
virtual s32 v32()=0;
virtual s32 v33()=0;
virtual s32 v34()=0;
virtual s32 v35()=0;
};
struct Menu349 {
virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void prepare()=0;
virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0; virtual void v8()=0; virtual void v9()=0; virtual void v10()=0;
virtual void draw(s16,s16,s16,s16,u8)=0;
};
struct Menu42 {
virtual void v0()=0; virtual void v1()=0; virtual void v2()=0;
virtual void draw(s32)=0;
virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0;
virtual void v8()=0; virtual void v9()=0; virtual s32 page()=0;
virtual void v11()=0; virtual void v12()=0; virtual void v13()=0;
virtual s32 item(void *)=0; virtual void row(s16,s16,s32,void *,s32)=0;
virtual void v16()=0; virtual void prepare()=0;
};
struct Menu42Callback { void (Menu42::*method)(s32); s32 arg; };
static inline void Menu42Visit(void *first, void *last, Menu42Callback cb) {
while(first!=last) {
Menu42 *obj=*(Menu42 **)((u8*)first+8);
(obj->*cb.method)(cb.arg);
first=*(void **)((u8*)first+4);
}
}
#pragma cplusplus reset
#include "common.h"
#include "dolphin/os.h"

extern u16 lbl_80331FB8[36]; // 72 bytes 
extern f32 lbl_8036A6D0;
extern f32 lbl_8036A6C4;
extern f64 lbl_8036A720;

extern u16 lbl_80331FB8[36]; // 72 bytes = 36 * 2-byte entries
extern f32 lbl_8036A5A8;
extern f32 lbl_8036A5AC;
extern f32 lbl_8036A5B8;

extern u8 lbl_803301A8[1344];

static inline s32 mul_ss(s32 a, s32 b) {
    return a * b;
}

static inline f32 mul_ss_f(s32 a, s32 b) {
    return (f32)(a * b);
}

typedef struct Vec2s {
    s16 x;
    s16 y;
} Vec2s;

typedef struct {
    u8 unk0;
} Unk1;


typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
    void *val;
} ListNode;

typedef struct ListIter {
    ListNode *node;
} ListIter;

typedef struct List {
    s32 size;
} List;

typedef struct Anim Anim;
typedef void (*AnimFn)(Anim *);

struct Anim {
    u8 pad0[8];
    AnimFn *funcs;      /* +0x08 */
    u8 flags;           /* +0x0C */
    u8 unk_d;           /* +0x0D */
    u8 unk_e;           /* +0x0E */
    u8 pad_f;           /* +0x0F */
    u8 unk_10;          /* +0x10 */
    u8 delay;           /* +0x11 */
    s16 unk_12;         /* +0x12 */
    u8 pad14[2];
    u8 cur;             /* +0x16 */
    u8 prev;            /* +0x17 */
    AnimFn *draw;       /* +0x18 */
    u8 pad1C[0xC];
    u8 start;           /* +0x28 */
    u8 end;             /* +0x29 */
    u8 pad2A[2];
    u16 frame;          /* +0x2C */
    u16 frames;         /* +0x2E */
};

#pragma global_optimizer off

#pragma global_optimizer on

#pragma cplusplus on

#pragma global_optimizer off

#pragma global_optimizer reset
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma scheduling on
#pragma opt_lifetimes off

#pragma opt_lifetimes reset
#pragma scheduling reset
#pragma use_lmw_stmw reset

void fn_8001C4FC(void *);

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma push
#pragma global_optimizer on
#pragma scheduling on

#pragma pop
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma global_optimizer off

#pragma global_optimizer reset
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma global_optimizer off

#pragma optimization_level reset
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma scheduling on
#pragma scheduling on
#pragma global_optimizer off
#pragma optimization_level 3
#pragma peephole off

#pragma peephole reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma scheduling reset
#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset
#pragma global_optimizer off
#pragma cplusplus on

#pragma cplusplus reset
#pragma global_optimizer reset

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma global_optimizer off
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma cplusplus reset
#pragma global_optimizer reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma cplusplus on
/* C++ destructor for a unit-panel widget (lbl_802918A0): destroy embeds, clear list, base dtor, optional free. */

#pragma cplusplus reset

#pragma cplusplus on
/* C++ destructor for a mid unit-panel widget (lbl_80291944): destroy embeds, clear list, base dtor, optional free. */

#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

extern f32 lbl_8036A620;
extern f32 lbl_8036A628;
extern f64 lbl_8036A630;
extern u8 lbl_802767E0[192];
extern void fn_8000A258(void);
extern s32 fn_8000A174(s32, u16);
extern void fn_8000A248(void);
extern void *fn_8000E0E4(s32);
extern void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
extern s32 fn_8007CCE8(s32, f32, f32);

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma cplusplus reset
#pragma peephole off

#pragma peephole on

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus reset

extern s32 fn_80138AB8(void *);

#pragma dont_inline on

#pragma dont_inline reset

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80009C0C(f32);
extern "C" void fn_8001019C(s16, s16, u8, char *, ...);
extern "C" s32 fn_800102BC(s32, f32);
extern "C" s32 fn_800C3D48(void *);
extern "C" u8 fn_8014D8DC(void *);
extern "C" void fn_80155F20(s32, s32, s16, s16, s32, s32);
extern "C" void fn_80161AA8(s16, s16, s16, s16, s32, u8 *);

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off

#pragma global_optimizer on
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma global_optimizer off
#pragma cplusplus on

#pragma cplusplus reset
#pragma global_optimizer reset

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma global_optimizer on
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
/* C++ destructor for a UI panel (lbl_80291AC8): destroy embeds, clear list, run base dtor, optional free. */

#pragma cplusplus reset

#pragma cplusplus on
/* C++ destructor for a UI panel (lbl_80291B1C): destroy embeds, clear list, run base dtor, optional free. */

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
struct RefObj {
    virtual ~RefObj();
    s32 refCount;
};
extern "C" void fn_8015B954(s32, s32, s32);
extern "C" void fn_8013692C(s32, s32, s32, s32, s32, s32);

#pragma cplusplus on
/* Space each child gfx ent evenly across parent width (v18); y = panel v37-v38. */

#pragma cplusplus reset

#pragma cplusplus reset

#pragma optimization_level 2
#pragma scheduling on

#pragma scheduling reset
#pragma optimization_level reset

#pragma opt_lifetimes off

#pragma opt_lifetimes reset
#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma use_lmw_stmw reset
extern "C" void fn_8015AD7C(s32, s32, s32, s16, s32, s32);
s32 fn_80009B80(u8);

extern "C" void *fn_8000B908(u8);

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8015B820(s32, s32, s32);

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset
#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma optimization_level 3

#pragma optimization_level reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
#pragma cplusplus on

#pragma cplusplus off

void fn_80059C2C(s32, s32, s32, s32, s32);

void fn_8013FBC8(s32 *, s32 *);
s32 fn_8013FBD4(s32);
void fn_8013FBDC(s16 *, s16 *);
void fn_8013FC00(s16 *, s16 *);
void fn_8013FC14(s16 *, s16 *);
void fn_8013FC28(s32 *, s32 *, s16 *);
s32 fn_8013FBC0(s32);
s32 fn_80138AB8(void *);

Vec2s *fn_8013FC64(Vec2s *);
#pragma inline_depth(0)

#pragma inline_depth(8)

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma scheduling off

#pragma scheduling on

#pragma scheduling on

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma optimization_level 3

#pragma optimization_level reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma opt_common_subs off

#pragma opt_common_subs off

#pragma opt_common_subs on
#pragma scheduling off

#pragma global_optimizer off

#pragma global_optimizer reset
#pragma scheduling on

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

struct UiPageSelector {
virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual s32 page()=0;
};

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer on

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus on

extern "C" void fn_80143784(void *arg0, void *arg1);
#pragma cplusplus reset
extern "C" void fn_801439F0(void *arg0, s32 arg1, s32 arg2);
#pragma cplusplus on
extern "C" void *fn_80143A84(void *arg0);
#pragma cplusplus on
extern "C" void fn_80143B24(void *arg0);
#pragma cplusplus off
void clear();
#pragma cplusplus reset
#pragma cplusplus reset
extern "C" void fn_80143BC8(s32 *arg0, void *arg1);

extern "C" s16 fn_80143C58(void *arg0);


extern "C" void fn_80143C9C(void *unit);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset
extern "C" void fn_80143E0C(void *unit, s16 arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_80143F64(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus off

#pragma cplusplus on
extern "C" void fn_80144000(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8014402C(void *panel, s32 animArg);

extern "C" void fn_8014413C(void *arg0);


extern "C" void fn_801441A4(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma optimization_level 2
extern "C" void fn_8014433C(void *arg0, s16 arg1, s16 arg2, s16 arg3, s32 *arg4, s32 arg5, s32 arg6);
#pragma optimization_level reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

void *fn_80144584(void *arg0, s16 arg1);


void fn_80144D84(ListIter *ret, List *list, ListIter *start, ListIter *end);

void *fn_80144610(void *arg0, s16 arg1);


void fn_80144688(void);


s32 fn_8014468C(void);


void fn_80144694(void);
#pragma cplusplus on
extern "C" void fn_80144698(void *arg0);
#pragma cplusplus reset
extern void fn_801446C4(void *arg0);
void fn_801446C4(void *arg0);


void fn_801447A4(void *arg0, s32 arg1);


void *fn_801447B4(void *arg0, s16 arg1);


s32 fn_80144850(void *arg0);
#pragma cplusplus on
extern "C" void fn_8014485C(void *arg0);
#pragma cplusplus reset
void *fn_8014488C(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void *fn_80144918(void *self, s16 doFree);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *fn_80144A0C(void *arg0, s16 arg1);


extern "C" void fn_80144A74(void *arg0);
#pragma cplusplus off
void fn_80144B1C(void **arg0, void *arg1);


void fn_80144B38(void *arg0, void *arg1);


void fn_80144B5C(void);


void fn_80144B60(s32 *arg0, u8 *arg1);


s32 fn_80144D74(s32 arg0);


s32 *fn_80144D7C(void *);


void fn_80144D80(void);
#pragma opt_propagation off
void fn_80144D84(ListIter *ret, List *list, ListIter *start, ListIter *end);
#pragma opt_propagation reset
void fn_80144E34(ListIter *ret, List *list, ListIter *it);
#pragma cplusplus on
extern "C" void fn_80144EAC(void *arg0, void *arg1, void *arg2, void *arg3);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
extern "C" void fn_80144F78(List *dst, List *src);
#pragma pop
#pragma cplusplus off

int fn_8014510C(void *arg0);


void fn_80145124(u32 *arg0, ListNode **arg1, List *arg2);


void fn_8014517C(void);


void fn_8014519C(void);
#pragma cplusplus on
extern "C" void fn_801451BC(void);
#pragma cplusplus reset

void fn_801452A8(u8);


s32 fn_801452C8(u8);


s32 fn_801452E8(void);


s32 fn_80145308(void);


void fn_801453F0(void);


void fn_80145488(void);


void fn_80145520(void);


/* Stop BGM volume fades; snap lbl_80367AEE to 0, or start a fade-out over `frames` ticks. */
void fn_801455B8(s32 frames);


void fn_80145684(void);


void fn_8014571C(void);


void fn_801457B4(void);


typedef struct BgmFadeFields { u8 pad[0x30]; f32 timer, duration, volume; } BgmFadeFields;
void fn_80145828(void);


void fn_8014589C(void *proc);


void fn_8014595C(void *arg0);


/* Ease BGM volume up to 100 over the process duration; snap and clear if UI skips. */
void fn_80145A1C(void *proc);


void fn_80145ADC(void *arg0);


/* Ease BGM volume up to 100 over the process duration; snap and clear if UI skips. */
void fn_80145B9C(void *proc);


void fn_80145C5C(void *proc);


/* Ease lbl_80367AEC up to 100 over the process duration; snap and clear if UI skips. */
void fn_80145D1C(void *proc);


/* Ease lbl_80367AEC down to 70 over the process duration; snap and clear if UI skips. */
void fn_80145DDC(void *proc);


void fn_80145E9C(s32);


void *fn_80145EBC(void *arg0);


s32 fn_80145F58(void *arg0, void **arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void *fn_80145FE8(void) {
    u8 fn_800BDD08(void *, void *);
    void *fn_8014D8FC(void *);
    s32 strcmp(void *, void *);
    extern u8 lbl_80276BC8[];
    extern u8 lbl_80330708[];
    extern u8 lbl_80330EAC[];
    u8 *battle = lbl_80330EAC;
    void *a;
    void *b;
    s32 var_r28;
    void *pa;
    void *pb;
    u8 state;

    pa = *(void **)(battle + 0x188);
    pb = *(void **)(battle + 0x468);
    a = *(void **)pa;
    b = *(void **)pb;
    state = *(u8 *)((u8 *)fn_8014D8FC(lbl_80330708) + 0x3C);
    var_r28 = state;
    if (var_r28 >= 0x32) {
        var_r28 = var_r28 - 0x32;
    }
    if ((strcmp(a, lbl_80276BC8 + 0xA6) == 0) || (strcmp(b, lbl_80276BC8 + 0xA6) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0xC3) == 0) || (strcmp(b, lbl_80276BC8 + 0xC3) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0xCF) == 0) || (strcmp(b, lbl_80276BC8 + 0xCF) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0xDA) == 0) || (strcmp(b, lbl_80276BC8 + 0xDA) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0xE7) == 0) || (strcmp(b, lbl_80276BC8 + 0xE7) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0xF2) == 0) || (strcmp(b, lbl_80276BC8 + 0xF2) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0xFD) == 0) || (strcmp(b, lbl_80276BC8 + 0xFD) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x109) == 0) || (strcmp(b, lbl_80276BC8 + 0x109) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x114) == 0) || (strcmp(b, lbl_80276BC8 + 0x114) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x11F) == 0) || (strcmp(b, lbl_80276BC8 + 0x11F) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x12C) == 0) || (strcmp(b, lbl_80276BC8 + 0x12C) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x139) == 0) || (strcmp(b, lbl_80276BC8 + 0x139) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x146) == 0) || (strcmp(b, lbl_80276BC8 + 0x146) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x150) == 0) || (strcmp(b, lbl_80276BC8 + 0x150) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x15B) == 0) || (strcmp(b, lbl_80276BC8 + 0x15B) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if (((strcmp(a, lbl_80276BC8 + 0x168) == 0) || (strcmp(b, lbl_80276BC8 + 0x168) == 0)) && (var_r28 == 0x10)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x173) == 0) || (strcmp(b, lbl_80276BC8 + 0x173) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x17F) == 0) || (strcmp(b, lbl_80276BC8 + 0x17F) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x18A) == 0) || (strcmp(b, lbl_80276BC8 + 0x18A) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x197) == 0) || (strcmp(b, lbl_80276BC8 + 0x197) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x1A1) == 0) || (strcmp(b, lbl_80276BC8 + 0x1A1) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x1AD) == 0) || (strcmp(b, lbl_80276BC8 + 0x1AD) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if (((strcmp(a, lbl_80276BC8 + 0x1B9) == 0) || (strcmp(b, lbl_80276BC8 + 0x1B9) == 0)) && (var_r28 == 0x16)) {
        return lbl_80276BC8 + 0x1C1;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x1CF) == 0) || (strcmp(b, lbl_80276BC8 + 0x1CF) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x1DB) == 0) || (strcmp(b, lbl_80276BC8 + 0x1DB) == 0)) {
        return lbl_80276BC8 + 0x1C1;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x1E6) == 0) || (strcmp(b, lbl_80276BC8 + 0x1E6) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x1F3) == 0) || (strcmp(b, lbl_80276BC8 + 0x1F3) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x201) == 0) || (strcmp(b, lbl_80276BC8 + 0x201) == 0)) {
        return lbl_80276BC8 + 0x1C1;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x20F) == 0) || (strcmp(b, lbl_80276BC8 + 0x20F) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x21C) == 0) || (strcmp(b, lbl_80276BC8 + 0x21C) == 0) ||
        (strcmp(a, lbl_80276BC8 + 0x22C) == 0) || (strcmp(b, lbl_80276BC8 + 0x22C) == 0) ||
        (strcmp(a, lbl_80276BC8 + 0x240) == 0) || (strcmp(b, lbl_80276BC8 + 0x240) == 0)) {
        return lbl_80276BC8 + 0x254;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x269) == 0) || (strcmp(b, lbl_80276BC8 + 0x269) == 0)) {
        return lbl_80276BC8 + 0xB5;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x274) == 0) || (strcmp(b, lbl_80276BC8 + 0x274) == 0)) {
        return lbl_80276BC8 + 0x1C1;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x280) == 0) || (strcmp(b, lbl_80276BC8 + 0x280) == 0)) {
        return lbl_80276BC8 + 0x28C;
    }
    if ((strcmp(a, lbl_80276BC8 + 0x2A2) == 0) || (strcmp(b, lbl_80276BC8 + 0x2A2) == 0)) {
        if (fn_800BDD08(lbl_80330708 + 0xB4, lbl_80276BC8 + 0x2AF) == 0) {
            return lbl_80276BC8 + 0x2C4;
        }
        return lbl_80276BC8 + 0x28C;
    }
    if (*(u8 *)(*(u8 **)(battle + 0x190) + 8) == 0) {
        if (var_r28 < 0x13) {
            return lbl_80276BC8 + 0x2D7;
        }
        return lbl_80276BC8 + 0x2E4;
    }
    if (var_r28 < 0x13) {
        return lbl_80276BC8 + 0x2F1;
    }
    return lbl_80276BC8 + 0x2FE;
}
#pragma pop
s32 fn_80146AE4(void);


void fn_80146AF0(void);


void fn_80146B00(void);


s32 fn_80146B10(s32 arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" s8 fn_80146BE4(void *arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" s8 fn_80146C94(void *arg0);
#pragma push
#pragma opt_lifetimes off
#pragma opt_propagation off
extern "C" void fn_80146D44(void);
#pragma pop
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_80146F0C(void);
#pragma global_optimizer off
void fn_8014702C(u8 arg0);
#pragma global_optimizer on
s32 fn_8014716C(u8 arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
#pragma opt_common_subs off
extern "C" void fn_80147188(s32 arg0);
#pragma pop

#pragma cplusplus on
/* Fade an active SE cue slot to silence over durationMs (immediate stop if <= 0). */
extern "C" void fn_8014746C(s8 slot, s16 durationMs);
#pragma cplusplus reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

s32 fn_80147578(void *, s32, f32, f32, f32);

#pragma opt_peephole on
void fn_80147548(void *arg0, const f32 *arg1, s32 arg2);

s32 fn_80147578(void *arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2);


/* Allocate an SE cue slot from a named cue and start it at the given volume. */
s8 fn_801475FC(void *cueName, int volume);
#pragma cplusplus on
extern "C" void fn_801478D0(s32 arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_801479C4(void *arg0, s16 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
s32 fn_80147B24(s32 a, u8 param, s32 duration, f32 x, f32 y, f32 z);


s8 fn_80147B9C(void *name, s8 param, s16 duration);
#pragma opt_common_subs off
#pragma cplusplus on
extern "C" void fn_80147EBC(s16 arg0);
#pragma cplusplus reset
#pragma opt_common_subs reset
void fn_80147FA8(s16 arg0);
#pragma peephole on
#pragma cplusplus on
extern "C" void fn_801480D8(s16 arg0);


extern "C" void fn_801481CC(void *arg0, s16 arg1);
#pragma cplusplus reset
#pragma peephole reset

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" s8 fn_8014832C(u8 arg0, void *arg1, s8 arg2, s16 arg3);


extern "C" s32 fn_80148618(void *arg0, void *arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma scheduling on
void fn_8014876C(void *arg0, s8 arg1, s16 arg2);
#pragma scheduling reset
extern f64 lbl_8036A788;
#pragma cplusplus on
extern "C" void fn_801487D0(void *arg0, s16 arg1);


/* Fade an FX channel's alpha to 0 over durationMs, or finish immediately if durationMs <= 0. */
extern "C" void fn_80148888(void *channel, s16 durationMs);

extern "C" void fn_80148980(void *arg0, s16 arg1);
#pragma cplusplus reset
extern u8 lbl_80367AEA;
extern u8 lbl_80367AEB;
s32 fn_8014953C(u8 *);
#pragma cplusplus on
extern "C" void fn_80148A28(void *arg0);


extern "C" void fn_80148D54(void *arg0);
#pragma cplusplus on
extern "C" void fn_801490C8(void *arg0);


s32 fn_8014953C(u8 *self);
#pragma cplusplus reset

#pragma cplusplus reset
s8 fn_80149734(void);


void fn_80149784(s8 *p, u8 v);


void fn_801497AC(s8 *p, u8 v);


void fn_801497D4(s8 *p, u8 v);


void fn_801497FC(s8 *p, u16 v);
#pragma cplusplus on
extern "C" void fn_80149824(void *arg0, s32 arg1, s32 arg2);
#pragma cplusplus reset

void fn_801498C8(void *arg0);


void fn_801498F0(void *arg0);


void fn_80149918(void *arg0);


s32 fn_80149940(void *arg0);


s32 fn_80149974(void *arg0);


s8 fn_801499A0(void);


void fn_801499F0(s8 *p, s32 vol);
#pragma cplusplus on
extern "C" void fn_80149A18(void *arg0, s32 arg1);
#pragma cplusplus reset
void fn_80149A9C(void *arg0);


void fn_80149AC4(void *arg0);


void fn_80149AEC(void *arg0);


void fn_80149B14(void *arg0);


s32 fn_80149B3C(void);


void fn_80149B44(s8 *p, s32 a);


void fn_80149B74(void *arg0);


void fn_80149BA4(void *arg0);


void fn_80149BD4(void *arg0);


void fn_80149C04(void *arg0);


void fn_80149C34(void *arg0);


void fn_80149C64(void *arg0);
#pragma cplusplus on
extern "C" void fn_80149C94(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma cplusplus reset

void fn_80149D1C(void *arg0);


s32 fn_80149D4C(void *arg0);
#pragma cplusplus on
extern "C" void fn_80149D84(void *arg0);
#pragma cplusplus reset
void fn_80149DB0(void);
#pragma cplusplus on
extern "C" void fn_80149DB4(void *arg0);
#pragma cplusplus reset
void fn_80149E50(void);


void fn_80149E54(void);


void fn_80149E58(void);


void fn_80149E5C(void);


void fn_80149E60(void);


void fn_80149E64(void);


void fn_80149E68(void);


s32 fn_80149E6C(void);


void fn_80149E74(void);


u8 fn_80149E78(void **arg0);


s32 fn_80149E84(void **arg0);


s32 fn_80149EA8(void **arg0);


void fn_80149ECC(void);


void fn_80149ED0(void);


void fn_80149ED4(void);


void fn_80149ED8(void);


void fn_80149EDC(void);


u8 fn_80149EE0(void **arg0);


s32 fn_80149EEC(void **arg0);


s32 fn_80149F10(void **arg0);


s32 fn_80149F1C(void **arg0);


void fn_80149F28(void);


void fn_80149F2C(void);


s32 fn_80149F30(void);
#include "common.h"
#include "global.h"

typedef struct {
    void *unk0;
    s32 unk4;
} Struct801405E0;

typedef struct {
    Struct801405E0 *unk0;
    s32 unk4;
} Struct801405E0_2;

typedef struct {
    Struct801405E0_2 *unk38;
    s32 unk34;
    s32 unk3C;
} Struct8013FC68_Args;
extern u32 lbl_80291A74;
extern u32 lbl_80291B70;
extern u32 lbl_80295478;
extern u8 lbl_803301A8[];
extern u8 lbl_8032FF08[];
#include "common.h"
extern u32 lbl_802922F0;

extern u8 lbl_80292298[];
extern f32 lbl_8036A730;
extern f64 lbl_8036A738;
#include "structs.h"
extern s32 gUnknown_0x8013C030;
#include "global.h"
#include "unit.h"
extern u32 lbl_802918E0;
extern u32 lbl_80295478;

extern s32 fn_800B503C(void);
extern s32 fn_800B412C(void);
extern void VISetPostRetraceCallback(void *arg0);
extern s32 fn_800C44F4(s32 arg0);
extern void fn_800B36D8(void *arg0, void *arg1);
extern void fn_800C4664(s32 arg0);
extern void fn_800B34B0(s32 arg0);
extern void fn_800B3490(void);
extern void fn_800B2928(void *arg0);
extern void* fn_8003FCCC(void *arg0);
extern s32 fn_8000D3EC(s32 arg0, void *arg1);
extern s32 OSGetSoundMode(s32 arg0);
extern s32 fn_800B28FC(s32 arg0);
extern void fn_800B4060(void);
extern u8* gUnknown_802C9248;
extern f32 lbl_8036A674;
extern u8 lbl_802768A0[];
extern f32 lbl_8036A6B0;
extern f32 lbl_8036A6B4;
extern u8 lbl_80367AD2;
extern u8 lbl_80367AD3;
extern u32 lbl_8028459C;
extern u32 lbl_8032FED8;
extern u32 lbl_80292090;
extern u32 lbl_80291BEC;
extern u32 lbl_80276908;
extern u32 lbl_80291EAC;
extern u32 lbl_8032FEE4;
extern u32 lbl_80291E48;
extern u32 lbl_802845E8;
extern u32 lbl_80291BD4;
extern u32 lbl_80291DA0;
extern u32 lbl_80291C50;
extern u32 lbl_802920E0;
extern f32 lbl_8036A6B8;

void* fn_800C42D8(int);
#include "common.h"
#include "dolphin/os.h"

extern f32 lbl_8036A6C0;
extern f32 lbl_8036A6C4;
extern f32 lbl_8036A6C8;
extern u16 lbl_80291730[];
#include "common.h"
#include "dolphin/os.h"

extern f64 lbl_8036A600;

typedef s32 (*FuncPtr0)(void);

