// Segment 0x80138e58-0x80139e5c of fepor unit text_80132800 (tools/carve.py).
/* Functions from 0x80132800 to 0x80149F38, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_STEP fn_80060060
#endif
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

void *fn_80132800(void);


void *fn_80132810(void);


s32 fn_80132820(s32 arg0, s32 arg1);


void *fn_8013284C(void);


void *fn_8013285C(void);


s32 fn_8013286C(void);


s32 fn_80132874(void);


void *fn_8013287C(void);


void *fn_8013288C(void);


s32 fn_8013289C(void);


s32 fn_801328A4(void);


void *fn_801328EC(void);


void *fn_801328FC(void);


s32 fn_8013290C(void);


s32 fn_80132914(void);


void *fn_8013294C(void);


void *fn_8013295C(void);


s32 fn_8013296C(void);


s32 fn_80132974(void);


void *fn_801329A8(void);


void *fn_801329B8(void);


s32 fn_801329C8(void);


s32 fn_801329D0(void);


void *fn_80132A0C(void);


void *fn_80132A1C(void);


s32 fn_80132A2C(void);


s32 fn_80132A34(void);


void *fn_80132A3C(void);


void *fn_80132A4C(void);


s32 fn_80132A5C(void);


s32 fn_80132A64(void);


void *fn_80132B00(s32 arg0, s32 arg1);


void fn_80132B58(void *arg0);


void fn_80132BA0(void *arg0);


void fn_80132BD8(s32 arg0);


void fn_80132C14(s32 arg0);
#pragma global_optimizer off
void fn_80132C5C(void *arg0);
#pragma global_optimizer on
void fn_80132CDC(void *);
#pragma cplusplus on
extern "C" void fn_80132CFC(void *arg0);
#pragma global_optimizer off
extern "C" void fn_80132FD0(void *arg0);
#pragma global_optimizer reset
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80133230(void *self, void *other);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" void fn_80133760(void *arg0, s32 arg1);


extern "C" void fn_80133C74(void *arg0);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

void fn_80133E50(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);
#pragma use_lmw_stmw on
#pragma scheduling on
#pragma opt_lifetimes off
void fn_80133EA4(s32 *arg0, void *arg1);
#pragma opt_lifetimes reset
#pragma scheduling reset
#pragma use_lmw_stmw reset
s32 fn_80133FA4(void *arg0);


void fn_8001C4FC(void *);
void fn_80133FBC(void *arg0, void *arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_8013406C(void *arg0, s32 arg1);
#pragma push
#pragma global_optimizer on
#pragma scheduling on
extern "C" void fn_80134280(const void *arg0_c);
#pragma pop
#pragma cplusplus reset
#pragma use_lmw_stmw reset

s16 fn_8013432C(void *panel);


void *fn_801343F8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_801344AC(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

s32 fn_80134718(void *arg0);
#pragma cplusplus on
extern "C" void fn_80134730(void *arg0);
#pragma global_optimizer off
extern "C" void fn_8013475C(void *arg0);
#pragma global_optimizer reset
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma global_optimizer off
extern "C" volatile unsigned char fn_80134988(void *arg0, void *arg1);
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset
extern "C" void fn_80134B58(void *arg0);
#pragma cplusplus reset
void fn_80134BD0(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);
#pragma use_lmw_stmw on
#pragma scheduling on
#pragma global_optimizer off
#pragma optimization_level 3
#pragma peephole off
void fn_80134C24(s32 *arg0, void *arg1);
#pragma peephole reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma scheduling reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80134CE8(void *arg0);
#pragma cplusplus reset
void *fn_80134DA8(void *arg0, s16 arg1);


s32 fn_80134E40(void);
#pragma use_lmw_stmw on
void fn_80134E48(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma use_lmw_stmw reset
void *fn_80134F74(void *arg0, s16 arg1);


s32 fn_80134FF0(void);


void *fn_80134FF8(void *arg0, s16 arg1);


s32 fn_80135074(void);


s32 fn_8013507C(void);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80135084(void *arg0, s32 arg1);


extern "C" void fn_801352F0(void *arg0);


extern "C" void fn_8013535C(void *self, s32 argX, s32 argY, void *argItem);
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8013547C(void *arg0);


extern "C" void fn_801354E8(void *arg0, s16 arg1, s16 arg2, s32 unused, void *arg4, u8 arg5);
#pragma cplusplus reset


s32 fn_80135664(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_801356D0(void *arg0, s32 arg1);
#pragma cplusplus reset

#pragma cplusplus reset
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_8013577C(void *arg0);
#pragma cplusplus reset
#pragma global_optimizer reset

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80135AC0(void *self, void *other);
#pragma global_optimizer off
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80135CE8(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma global_optimizer reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801360FC(void *arg0);
#pragma cplusplus reset

void fn_80136168(void *arg0, s16 arg1, s16 arg2, s32 unused, void *arg4, u8 arg5);


s32 fn_80136268(void *arg0, void *arg1);


s32 fn_801362C8(void *arg0);
#pragma scheduling on
void fn_80136320(s32 *arg0, s16 *arg1);
#pragma scheduling reset
void *fn_801363C4(void *arg0, s16 arg1);
#pragma global_optimizer off
void fn_80136430(void *arg0);
#pragma global_optimizer reset
s16 fn_80136474(void *arg0);
#pragma cplusplus on
/* C++ destructor for a unit-panel widget (lbl_802918A0): destroy embeds, clear list, base dtor, optional free. */
extern "C" void *fn_801364A0(void *self, s16 doFree);


extern "C" void fn_801365A0(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset
s16 fn_801366E4(void *arg0);
#pragma cplusplus on
/* C++ destructor for a mid unit-panel widget (lbl_80291944): destroy embeds, clear list, base dtor, optional free. */
extern "C" void *fn_8013670C(void *self, s16 doFree);


struct Rect367FC {
s16 left,top,right,bottom;
s16 width() { return right-left; }
s16 height() { return bottom-top; }
void set(s16 l,s16 t,s16 r,s16 b) { left=l; top=t; right=r; bottom=b; }
};
extern "C" void fn_801367FC(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on


extern "C" void fn_8013692C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void *fn_80136AC4(void *arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
#pragma cplusplus on
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
struct Obj_80136CD4 {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual s16 v4() const; virtual s16 v5() const;
 u8 pad[4]; s32 kind; u8 pad2[0xC]; f32 scale;
};
extern "C" s32 fn_80136CD4(const Obj_80136CD4 *self);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset
#pragma cplusplus reset
s32 fn_80136D78(void);


s32 fn_80136D80(void);
#pragma cplusplus on
extern "C" void *fn_80136D88(void *arg0, s16 arg1);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *fn_80136E00(void *arg0, s16 arg1);
#pragma cplusplus reset

s32 fn_80136E68(void);


s32 fn_80136E70(void);


s32 fn_80136E78(void);
#pragma cplusplus on
#pragma cplusplus on
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
struct Obj_80136E80 {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual s16 v4() const; virtual s16 v5() const;
 u8 pad[4]; s32 kind; u8 pad2[0xC]; f32 scale;
};
extern "C" s32 fn_80136E80(const Obj_80136E80 *self);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset
#pragma cplusplus reset

s32 fn_80136F24(void);


void fn_80136F2C(ListIter *ret, List *list, ListIter *start, ListIter *end);
#pragma cplusplus on
extern "C" void fn_80136FDC(void *arg0);

extern "C" void fn_80137024(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8013729C(void *arg0, s32 arg1);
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
void fn_801377BC(void *self,s16 x,s16 y,s32 message,s8 current,s8 maximum,s8 threshold);


void fn_801378E8(void *arg0, s32 arg1);


void *fn_801378F0(void *arg0, s16 arg1);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8013795C(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma peephole off
void fn_80137D74(void *self,s16 x,s16 y,s32 message,s8 current,s8 maximum,s8 threshold);
#pragma peephole on
void fn_80137EA0(void *arg0, s32 arg1);


void *fn_80137EA8(void *arg0, s16 arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80137F14(void *arg0, s32 arg1);
#pragma cplusplus reset

void fn_80138808(void *arg0, s32 arg1);


void fn_80138898(void *arg0);


void fn_801388D4(void);


s32 fn_80138908(void *);


extern s32 fn_80138AB8(void *);
f32 fn_8013893C(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma dont_inline on
s32 fn_80138AB8(void *arg0);
#pragma dont_inline reset

f32 fn_80138AC0(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void *fn_80138C3C(void *arg0, s16 arg1);


void *fn_80138CA8(void *arg0, s16 arg1);


void fn_80138D14(void *arg0);


void fn_80138D44(void *arg0);


void fn_80138D88(void *arg0);


void *fn_80138DCC(void *arg0, s16 arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80138E58(void *self, void *other) {
    struct Obj {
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
        virtual s32 v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16(s16, s16, s32, s16, u8) = 0;
        virtual void v17() = 0;
        virtual void v18(void *) = 0;
    };
    void *fn_80009E44(void *);
    void PSMTXTransApply(void *, void *, f32, f32, f32);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    s32 fn_800102BC(s32, f32);
    void fn_8008BF68(s16, s32, u8);
    void fn_80009B98(void);
    void fn_80009B80(s32);
    extern f32 lbl_8036A668;
    extern f32 lbl_8036A66C;
    extern f32 lbl_8036A670;
    extern f32 lbl_8036A674;
    extern f32 lbl_8036A678;
    s16 t5a;
    u8 r30;
    s32 r29;
    s16 r28;
    s16 r27;
    s16 t24;
    u8 flag;
    void *ptr;
    u8 sp8[8];
    void *tmp;

#if TARGET_PC /* the console leaves other in r4 for this virtual call (slot 0x14); x86-64 keeps no rsi */
    fe9_vcall<void>((void *)(self), 0x0, 0x14, (void *)(uintptr_t)(other));
#else
    ((Obj *)self)->v3();
#endif
    tmp = fn_80009E44(sp8);
    PSMTXTransApply(tmp, tmp, lbl_8036A668, lbl_8036A668, lbl_8036A66C);
    r29 = ((Obj *)self)->v11();
    {
        s16 t4e = *(s16 *)((u8 *)self + 0x4E);
        s16 t58 = *(s16 *)((u8 *)self + 0x58);
        s16 t62 = *(s16 *)((u8 *)self + 0x62);
        s32 quot = t4e / t58;
        s16 t52 = *(s16 *)((u8 *)self + 0x52);
        s32 t62m = t62 - 0x20;
        s16 t56 = *(s16 *)((u8 *)self + 0x56);
        t5a = *(s16 *)((u8 *)self + 0x5A);
        s16 t64 = *(s16 *)((u8 *)self + 0x64);
        r28 = (s16)((r29 * (s16)(t4e - quot * t58)) + t62m);
        r27 = (s16)((t5a * (s16)((s16)quot - t56)) + t64);
        if (t52 < 0 || *(s16 *)((u8 *)self + 0x54) < 0) {
            *(s16 *)((u8 *)self + 0x52) = r28;
            *(s16 *)((u8 *)self + 0x54) = r27;
        } else {
            *(s16 *)((u8 *)self + 0x52) = (t52 + r28 + 1) >> 1;
            *(s16 *)((u8 *)self + 0x54) = (*(s16 *)((u8 *)self + 0x54) + r27 + 1) >> 1;
        }
    }
    if (*(u8 *)((u8 *)self + 0x4C) != 0 && *(u32 *)((u8 *)self + 0x70) != 0) {
        u8 b1 = *(u8 *)((u8 *)other + 0x2D);
        r30 = 0;
        flag = r30;
        if (b1 == 0) {
            if (*(u8 *)((u8 *)other + 0x2E) == 0) {
                flag = 1;
            }
        }
        if (flag) {
            if (*(u32 *)((u8 *)other + 0x34) != 0) {
                ptr = (*(void ***)((u8 *)other + 0x38))[2];
            } else {
                ptr = 0;
            }
            if (ptr == self) {
                r30 = 1;
            }
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036A670);
        fn_8000A248();
        t24 = *(s16 *)((u8 *)self + 0x5A);
        {
            s32 h = fn_800102BC(-1, lbl_8036A674);
            s16 xpos = *(s16 *)((u8 *)self + 0x52);
            h = ((s32)(s16)t24 - h) >> 1;
            s16 ypos = *(s16 *)((u8 *)self + 0x54);
            fn_8008BF68((s16)(xpos + 0x20), ypos + h, r30);
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036A678);
        fn_8000A248();
        ((Obj *)self)->v16((s16)((r28 - *(s16 *)((u8 *)self + 0x62)) + 0x20), r27, r29, t5a, r30);
    }
    ((Obj *)self)->v18(other);
    fn_8000A258();
    fn_80009B98();
    fn_80009B80(0x80);
    fn_8000A248();
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80139084(void *arg0, s32 arg1) {
    struct Node;
    struct Obj {
        virtual void v0()=0; virtual void v1()=0; virtual void v2()=0;
        virtual void v3(s32)=0; virtual void v4()=0; virtual void v5()=0;
        virtual void v6()=0; virtual void v7()=0; virtual void v8()=0;
        virtual void v9()=0; virtual void v10()=0;
        virtual s32 v11()=0;
        virtual void v12()=0;
        virtual s32 v13()=0;
        virtual u8 v14(void *)=0;
        virtual void v15()=0; virtual void v16()=0; virtual void v17()=0;
        u8 pad4[6];
        s16 unkA, unkC;
        u8 padE[0x12-0xE];
        s16 a12, a14, a16, a18;
        u8 pad1a[0x22-0x1A];
        s16 a22;
        u8 pad24[0x56-0x24];
        s16 a56, a58, a5a;
        f32 a5c;
        s16 a60, a62, a64;
        s16 rect[4];
        u32 a70;
        u8 pad74[4];
        Node *list;
    };
    struct Node { Node *prev; Node *next; void *obj; void *spr; };
    void fn_8013A5A0(void *, s32);
    void fn_8013F748(void *, s16 *, s16 *);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXScaleApply(void *, void *, f32, f32, f32);
    void PSMTXTransApply(void *, void *, f32, f32, f32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, u32);
    void fn_80009B8C(s32);
    void fn_80009BC0(void (*)(void *), s16 *);
    void fn_8013F920(void *);
    void fn_80007898(s32);
    void fn_80007340(void *, s32);
    void fn_80007884(void);
    void fn_80009C0C(f32);
    void fn_8004BD1C(void *, f32 *, f32);
    void fn_8005F7E0(void *, s32, s32, s32);
    void fn_8005F7B0(void*, u8);
    void fn_8005F780(void *, s32);
    void fn_80060060(void *);
    void fn_800609DC(void *);
    void fn_8004DDB8(s32);
    void fn_80009B98(void);
    extern f32 lbl_8036A67C, lbl_8036A680, lbl_8036A684;
    extern f32 lbl_8036A668, lbl_8036A688, lbl_8036A674, lbl_8036A68C;
    extern void fn_80069F04;
    extern void fn_8013B120;
    u8 sp1C[0x30];
    u8 sp4C[0x30];
#if TARGET_PC /* fn_8004BD1C writes three floats (x, y, z): on the host the third landed on sp4C[0]
   (the sprite matrices lost their x scale: unit sprites drawn edge-on) */
    f32 sp10[3];
#else
    f32 sp10[2];
#endif
    s32 spC;
    s32 sp8;
    s16 s14, s16v, s18;
    s16 rows, index, width, scroll, row_h, sign, n, row, endrow, col, y, x, t;
    s16 *rect;
    s16 w, h;
    s32 visible, ypos, xpos, arg;
    Node *node;
    void *spr;
    f32 fx, fy, baseX, baseY;
    Obj *self;

    self = (Obj *)arg0;
    arg = arg1;
    sp8 = *(s32 *)((u8 *)self + 0x12);
    spC = *(s32 *)((u8 *)self + 0x16);
    s14 = *((s16 *)&sp8 + 1);
    s16v = *(s16 *)&spC;
    s18 = *((s16 *)&spC + 1);
    self->a12 = (s16)(*(s16 *)&sp8 + 0x20);
    self->a14 = s14;
    self->a16 = s16v;
    self->a18 = s18;
    fn_8013A5A0(self, arg);
    self->a12 = *(s16 *)&sp8;
    self->a14 = s14;
    self->a16 = s16v;
    self->a18 = s18;
    self->v3(arg);

    h = (s16)(self->a18 - self->a14);
    rect = self->rect;
    w = (s16)(self->a16 - self->a12);
    rect[0] = 0; rect[1] = 0; rect[2] = w; rect[3] = h;
    fn_8013F748(self, rect, rect);
    rect = self->rect + 2;
    fn_8013F748(self, rect, rect);

    rows = self->a58;
    visible = self->v13();
    {
        s16 page0 = self->a56;
        index = (s16)(self->a58 * page0);
    }
    width = (s16)self->v11();
    scroll = (s16)self->a5c;
    row_h = self->a5a;
    if (scroll < 0) {
        sign = -1;
    } else {
        t = scroll;
        sign = (s16)((u32)(- (s32)t & ~(s32)t) >> 31);
    }
    if (sign > 0 && (s16)(index - rows) >= 0) {
        index = (s16)(index - rows);
    }
    node = self->list;
    n = index;
    if (index >= 0) {
        while (n > 0) { node = node->next; n = (s16)(n - 1); }
    } else {
        while (n < 0) { node = node->prev; n = (s16)(n + 1); }
    }

    PSMTXRotRad(sp1C, 0x79, lbl_8036A67C);
    PSMTXRotRad(sp4C, 0x78, lbl_8036A680);
    PSMTXConcat(sp4C, sp1C, sp4C);
    PSMTXScaleApply(sp4C, sp4C, lbl_8036A684, lbl_8036A684, lbl_8036A684);
    fn_8000A258();
    fn_80009D74(lbl_8036A668, lbl_8036A668, lbl_8036A688 + (f32)self->a22, lbl_8036A674);
    fn_8000A174(0, 0x410);
    fn_80009B8C(0xFF);
    if ((s16)self->a5c != 0) {
        fn_80009BC0(fn_8013F920, self->rect);
    }
    fn_8000A248();
    fn_80007898(0xB);
    fn_80007340(&fn_8013B120, 0);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036A68C);
    fn_8000A248();

    endrow = (s16)visible;
    row = (s16)((-(s32)sign & ~(s32)sign) >> 31);
    if (sign < 0) {
        endrow = (s16)(endrow + 1);
    }
    ypos = (s32)(s16)row * (s32)row_h;
    for (; (s16)row < (s16)endrow; ypos += row_h, row = (s16)(row + 1)) {
        col = 0;
        xpos = 0;
#if TARGET_PC /* the asm adds the row height too (add r0,r3,r0 with lha 0x5a): the sprites sat one row high */
        y = (s16)((s16)scroll + (s16)ypos + self->a64 + row_h);
#else
        y = (s16)((s16)scroll + (s16)ypos + self->a64);
#endif
        while ((s16)col < (s16)rows) {
            if ((u32)(s16)index >= self->a70) goto done;
            x = (s16)((s16)xpos + (self->a62 + 0x10));
            baseY = (f32)(s16)(y + self->unkC);
            baseX = (f32)(s16)(x + self->unkA);
            spr = node->spr;
            fn_8004BD1C(node->obj, sp10, lbl_8036A684);
#if TARGET_PC /* the asm: x = (x + unkA) + off[0], y = (y + unkC) + off[1] (the draft crossed them:
               the unit sprites of a list were laid out along x, a row at the top of the Support screen) */
            fx = baseX + sp10[0];
            fy = baseY + sp10[1];
#else
            fx = baseY + sp10[0];
            fy = baseX + sp10[1];
#endif
            PSMTXTransApply(sp4C, (u8 *)spr + 0x10, fx, fy, (f32)self->a22);
            if (self->v14(node->obj) != 0) {
                fn_8005F7E0(spr, 0x80, 0x80, 0x80);
            } else {
                fn_8005F7E0(spr, 0x40, 0x40, 0x40);
            }
            fn_8005F7B0(spr, 0xFF);
            fn_8005F780(spr, 0xFF);
            CALM_STEP(spr);
            fn_800609DC(spr);
            fn_80007898(0xB);
            fn_80007340(&fn_80069F04, (s32)spr);
            fn_80007884();
            node = node->next;
            xpos += width;
            col = (s16)(col + 1);
            index = (s16)(index + 1);
        }
    }
done:
    fn_8004DDB8(self->a22 - 1);
    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
}

extern "C" void fn_80139538(void *arg0, s32 arg1) {
    void fn_80139E88(void *, s32);
    void fn_801475FC(void*, int);
    extern u32 lbl_80367110;
    extern u32 *lbl_80367240;
    extern u8 lbl_802768A0[];
    s32 visible, row;
    s16 page, old, total;
    s32 pages;
    struct Menu {
        virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
        virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
        virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
        virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
        virtual void v12() = 0; virtual s32 count() = 0;
    };
    s32 size, held, edge, repeat;
    u8 blocked;

    visible = ((Menu *)arg0)->count();
    size = M2C_FIELD(arg0, s16 *, 0x58);
    total = M2C_FIELD(arg0, s32 *, 0x70);
    pages = size + total;
    pages = pages - 1;
    pages = pages / size;
    pages = (s16)pages;
    if ((s16)visible > pages)
        visible = pages;
    row = M2C_FIELD(arg0, s16 *, 0x4E);
    blocked = 0;
    page = row / size;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20))
        blocked = 1;
    if (!blocked) {
        held = lbl_80367240[1];
        edge = (s32)lbl_80367240[2] ^ held;
        repeat = lbl_80367240[3];
        edge = held & edge;
        {
            struct State {
                u8 pad[0x4E];
                s16 selection;
            };
            old = ((State *)arg0)->selection;
        }
        if ((s16)row == 0x7FFF) {
            s32 last = (pages - 1) * size;
            if (edge & 0x08000008)
                M2C_FIELD(arg0, s16 *, 0x4E) = last;
            else if (edge & 0x04000004) {
                M2C_FIELD(arg0, s16 *, 0x4E) = 0;
                M2C_FIELD(arg0, s16 *, 0x56) = 0;
            }
            goto changed;
        }
        if (page == pages - 1 && (repeat & 0x04000004)) {
            M2C_FIELD(arg0, s16 *, 0x4E) = 0x7FFF;
            goto changed;
        }
        if (page == 0 && (edge & 0x08000008)) {
            M2C_FIELD(arg0, s16 *, 0x56) = pages - visible;
            M2C_FIELD(arg0, s16 *, 0x4E) = 0x7FFF;
            goto changed;
        }
    }
    fn_80139E88(arg0, arg1);
    return;
changed:
    if (old != M2C_FIELD(arg0, s16 *, 0x4E))
        fn_801475FC(lbl_802768A0 + 0x1D, 100);
}

extern "C" void fn_801396C4(void *self, void *other) {
struct Obj {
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
virtual s32 v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual void v16(s16,s16,s32,s16,u8)=0;
};
void fn_8013A39C(void *,void *);
void fn_8000A258(void);
void fn_80009C0C(f32);
void fn_8000A248(void);
void fn_80009B80(s32);
s32 fn_800102BC(s32,f32);
void fn_8008BF68(s16,s32,u8);
extern f32 lbl_8036A670,lbl_8036A674,lbl_8036A678;
s32 x;
s16 height;
s16 y;
u8 active;
s32 width;
s16 old;
if(M2C_FIELD(self,s16 *,0x4E)!=0x7FFF) {fn_8013A39C(self,other);return;}
((Obj *)self)->v3();
width=((Obj *)self)->v11();
old=M2C_FIELD(self,s16 *,0x52);
height=M2C_FIELD(self,s16 *,0x5A);
y=M2C_FIELD(self,s16 *,0x18)-M2C_FIELD(self,s16 *,0x14);
x=M2C_FIELD(self,s16 *,0x62);
if(old<0 || M2C_FIELD(self,s16 *,0x54)<0) {
M2C_FIELD(self,s16 *,0x52)=x;
M2C_FIELD(self,s16 *,0x54)=y;
} else {
M2C_FIELD(self,s16 *,0x52)=(old+((s16)x+1))>>1;
M2C_FIELD(self,s16 *,0x54)=(M2C_FIELD(self,s16 *,0x54)+(y+1))>>1;
}
if(M2C_FIELD(self,u8 *,0x4C)) {
u8 flag;
void *ptr;
s32 h;
active=0;
flag=active;
if(!M2C_FIELD(other,u8 *,0x2D)&&!M2C_FIELD(other,u8 *,0x2E))flag=1;
if(flag) {
ptr=M2C_FIELD(other,u32 *,0x34)?M2C_FIELD(M2C_FIELD(other,void **,0x38),void **,8):0;
if(ptr==self)active=1;
}
fn_8000A258();fn_80009C0C(lbl_8036A670);fn_8000A248();
h=M2C_FIELD(self,s16 *,0x5A);
fn_8008BF68(M2C_FIELD(self,s16 *,0x52),M2C_FIELD(self,s16 *,0x54)+(s16)(((s16)h-fn_800102BC(-1,lbl_8036A674))>>1),active);
fn_8000A258();fn_80009C0C(lbl_8036A678);fn_8000A248();
((Obj *)self)->v16((s16)(x-M2C_FIELD(self,s16 *,0x62)),y,width,height,active);
}
fn_8000A258();fn_80009B80(0x80);fn_8000A248();
}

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
extern "C" void fn_80139884(void *arg0, s32 arg1)
{
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3(s32) = 0;
        s16 GetLineHeight() {
            return M2C_FIELD(this, s16 *, 0x5A);
        }
    };

    extern u8 lbl_802768A0[];
    extern u8 lbl_803200AC[];
    extern u8 lbl_80330708[];
    extern f32 lbl_8036A674;
    extern f32 lbl_8036A6A0;

    u8 color[4];
    s16 width;
    s16 margin;
    s16 height;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s32 lineHeight;
    s32 measured;
    s32 difference;
    u8 flag;
    s16 y;
    s16 drawY;
    s32 shadow;
    char *expanded;

#if TARGET_PC /* the console leaves arg1 in r4 for this virtual call (slot 0x10); x86-64 keeps no rsi */
    fe9_vcall<void>((void *)(arg0), 0x0, 0x10, (void *)(uintptr_t)(arg1));
#else
    ((Obj *)arg0)->v2();
#endif

    fn_80155F20(
        0,
        0,
        (s16)(M2C_FIELD(arg0, s16 *, 0xE) -
              M2C_FIELD(arg0, s16 *, 0xA)),
        (s16)(M2C_FIELD(arg0, s16 *, 0x10) -
              M2C_FIELD(arg0, s16 *, 0xC)),
        0xFF,
        0x10
    );

    ((Obj *)arg0)->v3(arg1);

    left = M2C_FIELD(arg0, s16 *, 0x12);
    right = M2C_FIELD(arg0, s16 *, 0x16);
    width = (s16)(right - left);

    margin = M2C_FIELD(arg0, s16 *, 0x62);

    top = M2C_FIELD(arg0, s16 *, 0x14);
    bottom = M2C_FIELD(arg0, s16 *, 0x18);
    height = (s16)(bottom - top);

    color[0] = 0xFF;
    color[1] = 0xFF;
    color[2] = 0xFF;
    color[3] = 0x33;

    fn_80161AA8(
        margin,
        height,
        (s16)(margin + (s16)((s16)(right - left) - (margin << 1))),
        height,
        0x10,
        color
    );

    fn_8000A258();
    fn_8000A174(
        0,
        M2C_FIELD(arg0, s32 *, 0x34) | 0x13
    );
    fn_8000A248();

    fn_8000A258();
    fn_80009C0C(lbl_8036A6A0);
    fn_8000A248();

    lineHeight = ((Obj *)arg0)->GetLineHeight();

    measured = fn_800102BC(-1, lbl_8036A674);
    difference = (s16)lineHeight - measured;

    flag = 0;
    y = (s16)(difference >> 1);

    if (!fn_8014D8DC(lbl_80330708) ||
        fn_800C3D48(lbl_803200AC) < 0) {
        flag = 1;
    }

    shadow = 6;

    if (flag) {
        shadow = 0;
    }

    expanded = (char *)fn_8000E0E4(
        (s32)lbl_802768A0 + 0x3E
    );

    drawY = (s16)(height + y);

    fn_8001019C(
        margin,
        drawY,
        shadow,
        (char *)lbl_802768A0 + 0x39,
        expanded
    );
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80139A50(s32 *arg0, void *arg1) {
struct Obj { virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0; virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0; virtual void v8()=0; virtual void v9()=0; virtual void v10()=0; virtual s32 v11()=0; };
struct Point { s16 x; s16 y; };
struct Point *fn_8013F748(void *, struct Point *, struct Point *);
Point out2,in2,in,out;
if (*(s16 *)((u8 *)arg1+0x4e)!=0x7fff) {
s32 width=((Obj*)arg1)->v11();
s32 index=*(s16*)((u8*)arg1+0x4e);
s32 cols=*(s16*)((u8*)arg1+0x58);
s32 scroll=*(s16*)((u8*)arg1+0x56);
s32 height=*(s16*)((u8*)arg1+0x5a);
s32 x=*(s16*)((u8*)arg1+0x62);
s32 y=*(s16*)((u8*)arg1+0x64);
s16 row=index/cols;
s16 col=index%cols;
s16 adj=row-scroll;
in.x=width*col+x;
in.y=height*adj+y;
*arg0=*(s32*)fn_8013F748(arg1,&out,&in);
} else {
s32 top=*(s16*)((u8*)arg1+0x14);
s32 bottom=*(s16*)((u8*)arg1+0x18);
s32 x=*(s16*)((u8*)arg1+0x62);
in2.x=x; in2.y=bottom-top;
*arg0=*(s32*)fn_8013F748(arg1,&out2,&in2);
}
}
#pragma cplusplus reset

#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_80139B3C(void *self, void *other) {
    struct Obj {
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
        virtual s32 v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16(s16, s16, s32, s16, u8) = 0;
        virtual void v17() = 0;
        virtual void v18(void *) = 0;
    };
    extern void fn_8000A258(void);
    extern void fn_80009C0C(f32);
    extern void fn_8000A248(void);
    extern s32 fn_800102BC(s32, f32);
    extern void fn_8008BF68(s16, s32, u8);
    extern void fn_80009B98(void);
    extern void fn_80009B80(s32);
    extern f32 lbl_8036A670;
    extern f32 lbl_8036A674;
    extern f32 lbl_8036A678;
    extern f32 lbl_8036A6A4;
    extern f32 lbl_8036A6A8;
    s16 t5a;
    u8 r30;
    s32 r29;
    s16 r28;
    s16 r27;
    s16 t24;
    u8 flag;
    void *ptr;
    f32 f;
    s16 x;
    s16 y;

#if TARGET_PC /* the console leaves other in r4 for this virtual call (slot 0x14); x86-64 keeps no rsi */
    fe9_vcall<void>((void *)(self), 0x0, 0x14, (void *)(uintptr_t)(other));
#else
    ((Obj *)self)->v3();
#endif
    r29 = ((Obj *)self)->v11();
    {
        s16 t56;
        s16 t62;
        s16 t58;
        s16 t4e;
        s16 t52;
        s32 quot;
        s16 t64;
        t4e = *(s16 *)((u8 *)self + 0x4E);
        t58 = *(s16 *)((u8 *)self + 0x58);
        t52 = *(s16 *)((u8 *)self + 0x52);
        quot = t4e / t58;
        t56 = *(s16 *)((u8 *)self + 0x56);
        t5a = *(s16 *)((u8 *)self + 0x5A);
        t62 = *(s16 *)((u8 *)self + 0x62);
        t64 = *(s16 *)((u8 *)self + 0x64);
        r27 = (s16)(t5a * (s16)((s16)quot - t56) + t64);
        r28 = (s16)(r29 * (s16)(t4e - quot * t58) + t62);
        if (t52 < 0 || *(s16 *)((u8 *)self + 0x54) < 0) {
            *(s16 *)((u8 *)self + 0x52) = r28;
            *(s16 *)((u8 *)self + 0x54) = r27;
        } else {
            *(s16 *)((u8 *)self + 0x52) = (t52 + r28 + 1) >> 1;
            *(s16 *)((u8 *)self + 0x54) = (*(s16 *)((u8 *)self + 0x54) + r27 + 1) >> 1;
        }
    }
    if (*(u8 *)((u8 *)self + 0x4C) != 0 && *(u32 *)((u8 *)self + 0x70) != 0) {
        r30 = 0;
        flag = r30;
        if (*(u8 *)((u8 *)other + 0x2D) == 0) {
            if (*(u8 *)((u8 *)other + 0x2E) == 0) {
                flag = 1;
            }
        }
        if (flag) {
            if (*(u32 *)((u8 *)other + 0x34) != 0) {
                ptr = (*(void ***)((u8 *)other + 0x38))[2];
            } else {
                ptr = 0;
            }
            if (ptr == self) {
                r30 = 1;
            }
        }
        fn_8000A258();
        if (r30 != 0) {
            f = lbl_8036A6A4;
        } else {
            f = lbl_8036A670;
        }
        fn_80009C0C(f);
        fn_8000A248();
        t24 = *(s16 *)((u8 *)self + 0x5A);
        x = (s16)fn_800102BC(-1, lbl_8036A674);
        y = (s16)((t24 - x) >> 1);
        fn_8008BF68(*(s16 *)((u8 *)self + 0x52), *(s16 *)((u8 *)self + 0x54) + y, r30);
        fn_8000A258();
        if (r30 != 0) {
            f = lbl_8036A6A8;
        } else {
            f = lbl_8036A678;
        }
        fn_80009C0C(f);
        fn_8000A248();
        ((Obj *)self)->v16((s16)(r28 - *(s16 *)((u8 *)self + 0x62)), r27, r29, t5a, r30);
    }
    ((Obj *)self)->v18(other);
    fn_8000A258();
    fn_80009B98();
    fn_80009B80(0x80);
    fn_8000A248();
}
#pragma global_optimizer on
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80139D60(void *arg0, void *arg1) {
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
    };
    void fn_8015547C(s16, s16, s32, s32, u8, s32);
    extern f32 lbl_8036A66C;
    extern f32 lbl_8036A668;
    void *self = arg0;
    void *other = arg1;
    bool flag;
    bool sel;
    void *p;
    f32 f;

    ((Obj *)self)->v2();
    s32 left=*(s16*)((u8*)self+0xA);
    s32 right=*(s16*)((u8*)self+0xE);
    s32 top=*(s16*)((u8*)self+0xC);
    s32 bottom=*(s16*)((u8*)self+0x10);
    fn_8015547C(0,0,(s16)(right-left),(s16)(bottom-top),0xFF,0x10);

    sel = 0;
    flag = sel;
    if (*(u8 *)((u8 *)other + 0x2D) == 0 && *(u8 *)((u8 *)other + 0x2E) == 0) {
        flag = 1;
    }
    if (flag) {
        if (*(void **)((u8 *)other + 0x34) != NULL) {
            p = *(void **)((u8 *)*(void **)((u8 *)other + 0x38) + 8);
        } else {
            p = NULL;
        }
        if (p == self) {
            sel = 1;
        }
    }
    f = sel ? lbl_8036A66C : lbl_8036A668;
    *(f32 *)((u8 *)self + 0xA8) = f;
    f = sel ? lbl_8036A66C : lbl_8036A668;
    *(f32 *)((u8 *)self + 0xD0) = f;
}
extern "C" void fn_80139E5C(void *arg0);
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_80139E88(void *arg0);


extern "C" void fn_8013A20C(void *arg0);
#pragma cplusplus reset
#pragma global_optimizer reset

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8013A39C(void *self, void *other);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8013A5A0(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma global_optimizer on
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8013A9F4(void *arg0);
#pragma cplusplus reset
void fn_8013AA60(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);


void fn_8013AAB4(void *arg0, s32 arg1, s16 arg2, s32 arg3, void *arg4, u8 arg5);
#pragma cplusplus on
#pragma optimization_level 3
#pragma optimization_level reset
#pragma cplusplus reset


s32 fn_8013AC00(void *arg0, s32 arg1);


void *fn_8013AC54(void *arg0);
#pragma cplusplus on
extern "C" void fn_8013ACC4(s32 *arg0, void *arg1);


extern "C" void fn_8013AD70(void *arg0, void *arg1);


extern "C" void fn_8013AF08(void *arg0, s16 arg1);
#pragma cplusplus reset

void fn_8013B064(void *arg0, void *arg1);


void fn_8013B120(void);
#pragma cplusplus on
extern "C" void *fn_8013B154(void *self, s16 doFree);
#pragma cplusplus reset

void fn_8013B254(void *arg0);


void fn_8013B308(void);


s16 fn_8013B30C(void *arg0);


void fn_8013B32C(void);


s16 fn_8013B330(void *arg0);


s16 fn_8013B35C(void *arg0);
#pragma cplusplus on
/* C++ destructor for a UI panel (lbl_80291AC8): destroy embeds, clear list, run base dtor, optional free. */
extern "C" void *fn_8013B364(void *self, s16 doFree);


extern "C" void fn_8013B464(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void fn_8013B594(void *arg0, s16 arg1);
#pragma cplusplus on
/* C++ destructor for a UI panel (lbl_80291B1C): destroy embeds, clear list, run base dtor, optional free. */
extern "C" void *fn_8013B59C(void *self, s16 doFree);
#pragma cplusplus reset

void fn_8013B69C(void *arg0, s16 arg1);


s16 fn_8013B6A4(void *arg0);


void fn_8013B6AC(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void *fn_8013B7E8(void *self, s16 doFree);


extern "C" void fn_8013B8D8(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
typedef struct N_8013BA08 { struct N_8013BA08 *prev, *next; s32 owner; void *obj; } N_8013BA08;
typedef struct { N_8013BA08 *n; } I_8013BA08;
void fn_8013BA08(I_8013BA08 *ret, s32 *list, I_8013BA08 start, I_8013BA08 end);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

#pragma use_lmw_stmw on
void fn_8013BAD4(void **outNode, s32 *listHead, void ***insertBefore, s32 *unitPtr);
#pragma use_lmw_stmw reset
int fn_8013BBF8(void *arg0);


void *fn_8013BC10(void *arg0, void *arg1);


void *fn_8013BE3C(s32 arg0);


void *fn_8013BFFC(s32 arg0);
#pragma cplusplus on
extern "C" void fn_8013C194(void *self, void *arg1, void *slot);
#pragma cplusplus reset
void fn_8013C388(void *arg0);


s32 fn_8013C3AC(void);
#pragma cplusplus on
extern "C" void fn_8013C3B4(void *unused, void *arg1);
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_8013C600(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_8013C814(void *arg0);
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
extern "C" void fn_8013CA2C(void *arg0);


extern "C" void fn_8013CA68(void *arg0, void *arg1);
#pragma cplusplus on
/* Space each child gfx ent evenly across parent width (v18); y = panel v37-v38. */
extern "C" void fn_8013CCA0(void *panel, void *group);
#pragma cplusplus reset

#pragma cplusplus reset
void fn_8013CD7C(void);
#pragma optimization_level 2
#pragma scheduling on
