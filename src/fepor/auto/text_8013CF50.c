// Cut from fepor-decomp unit auto__text_8013CDCC.c (tools/cut_fepor.py).
/* Functions from 0x80132800 to 0x80149F38, found by decomp-toolkit. */
#include "common.h"
typedef struct MenuSortTag { u8 value; } MenuSortTag;
static inline void *MenuSortAddress(void *base, s32 offset) { return (u8 *)base + offset; }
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
#pragma cplusplus on
struct MenuPopupPosition {
 s16 x, y;
 MenuPopupPosition(s16 xx, s16 yy): x(xx), y(yy) {}
 MenuPopupPosition(const MenuPopupPosition &other) { *(u32 *)this = *(const u32 *)&other; }
};
static inline u8 *MenuPopup_AdvanceNode(s16 distance, u8 *node) {
 s16 count = distance;
 if (count >= 0) {
  while (count > 0) { node = *(u8 **)(node + 4); --count; }
 } else {
  while (count < 0) { node = *(u8 **)node; ++count; }
 }
 return node + 8;
}
static inline u8 *MenuPopup_AdvanceNode(u8 *node, s16 count) { return MenuPopup_AdvanceNode(count, node); }
struct MenuPopupHost {
virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void setSelection(void *)=0;
virtual s32 getPage()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual MenuPopupPosition getPosition()=0;
};
#pragma cplusplus reset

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

s32 fn_8013CDCC(void);


void fn_8013CE10(void *arg0);


s32 fn_8013CE64(void);


void fn_8013CE7C(void *arg0);
#pragma opt_lifetimes off
void fn_8013CED0(void *arg0, void *arg1);
#pragma opt_lifetimes reset
#pragma cplusplus on
extern "C" void fn_8013CF50(void *self, void *unused, void *slot) {
    void fn_80007124(s32);
    void fn_80007220(s32, f32);
    void fn_80007668(s32 *);
    void fn_80007858(f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800102BC(s32, f32);
    s32 fn_80010B78(s32, s32, f32);
    void fn_801533F8(s32, s32, u8, s32);
    s32 *fn_8018D900(s32);
    extern f32 lbl_8036A6C0;
    extern f32 lbl_8036A6C4;
    extern f32 lbl_8036A6E8;
    extern f32 lbl_8036A6EC;
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual s32 getLabel(void *) = 0;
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
        virtual void v16() = 0;
        virtual void draw() = 0;
    };
    /* Draw a menu slot's centered label and frame (no dimming).*/
    s32 padX;
    s32 padY;
    void *item;
    s32 colorSel;
    f32 x;
    f32 y;
    void *labelObj;
    s32 label;
    void *labelObj2;
    s32 label2;

    item = slot;
#if TARGET_PC /* the console leaves unused in r4 for this virtual call (slot 0x4c); x86-64 keeps no rsi */
    fe9_vcall<void>((void *)(self), 0x0, 0x4c, (void *)(uintptr_t)(unused));
#else
    ((Obj *)self)->draw();
#endif
    fn_8000A258();
    fn_80009C0C(lbl_8036A6E8);
    fn_8000A248();
    labelObj = M2C_FIELD(item, void **, 0x34);
    label = ((Obj *)labelObj)->getLabel(item);
    padX = (0x9A - fn_80010B78(label, -1, lbl_8036A6C0)) >> 1;
    padY = (0x24 - fn_800102BC(-1, lbl_8036A6C0)) >> 1;
    x = (f32)M2C_FIELD(item, s16 *, 0x30);
    y = (f32)M2C_FIELD(item, s16 *, 0x32);
    fn_80007898(6);
    fn_80007858(x + (f32)padX, y + (f32)padY);
    if ((u8)M2C_FIELD(item, u8 *, 0x39) == 2) {
        colorSel = *fn_8018D900(0);
        fn_80007668(&colorSel);
    } else {
        fn_80007220(1, lbl_8036A6C4);
    }
    labelObj2 = M2C_FIELD(item, void **, 0x34);
    label2 = ((Obj *)labelObj2)->getLabel(item);
    fn_80007124(label2);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036A6EC);
    fn_8000A248();
    fn_801533F8((s32)x, (s32)y, M2C_FIELD(item, u8 *, 0x38), 0x10);
}
#pragma cplusplus reset
void fn_8013D10C(void);


void fn_8013D13C(void);
#pragma cplusplus on
extern "C" void fn_8013D140(void *arg0);
#pragma cplusplus on
extern "C" void fn_8013D18C(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma push
#pragma optimization_level 4
extern "C" void fn_8013D2E0(void *arg0, void *arg1);
#pragma pop

extern "C" void fn_8013D6E0(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset


extern "C" void fn_8013D85C(void *self, void *host, void *slot);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8013DAD8(void *self, void *host, void *slot);
#pragma cplusplus reset
void fn_8013DD1C(s32 arg0, void *arg1);
#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma global_optimizer on
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_8013DD90(MenuDD *self,u8 *ctx);
#pragma pop
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
extern "C" void fn_8015AD7C(s32, s32, s32, s16, s32, s32);
s32 fn_80009B80(u8);
extern "C" void fn_8013DF7C(void *panel, s32 count);
#pragma push
#pragma optimization_level 4
extern "C" void fn_8013E080(void *arg0, void *arg1);
#pragma pop
extern "C" void *fn_8000B908(u8);
extern "C" void fn_8013E218(void *arg0, void *arg1);


extern "C" void fn_8013E2C8(void *arg0);
#pragma cplusplus reset

void fn_8013E300(void);


void *fn_8013E314(void *arg0, s16 arg1);


s32 fn_8013E380(void);


s32 fn_8013E388(void);


s32 fn_8013E390(void);
#pragma cplusplus on
extern "C" void fn_8015B820(s32, s32, s32);
extern "C" void fn_8013E398(void *arg0);
#pragma cplusplus reset
void *fn_8013E3D4(void *arg0, s16 arg1);


void *fn_8013E440(void);


s32 fn_8013E450(void);


s32 fn_8013E458(void);


s32 fn_8013E460(void);


s32 fn_8013E468(void);


s32 fn_8013E470(void);
#pragma cplusplus on
extern "C" void fn_8013E478(void *arg0);
#pragma cplusplus reset
void fn_8013E4BC(void *arg0, s32 arg1);


u8 fn_8013E4CC(void *arg0, s32 arg1);


void fn_8013E4DC(void *arg0, s32 arg1);


void *fn_8013E4E4(void *arg0, s16 arg1);


void *fn_8013E540(void *arg0, s16 arg1);


s32 fn_8013E588(void);
#pragma cplusplus on
extern "C" void fn_8013E590(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
extern "C" s16 fn_8013E5BC(void *arg0);


extern "C" s16 fn_8013E63C(void *arg0);


extern "C" s16 fn_8013E644(void *arg0);


extern "C" s32 fn_8013E64C(void);


extern "C" s16 fn_8013E654(void *arg0);


extern "C" f32 fn_8013E65C(void *arg0);


extern "C" s16 fn_8013E664(void *arg0);


extern "C" s16 fn_8013E66C(void *arg0);


extern "C" s32 fn_8013E674(void);
#pragma cplusplus reset

s16 fn_8013E67C(void *arg0);
#pragma cplusplus on
extern "C" s16 fn_8013E684(void *arg0, void *arg1);
#pragma cplusplus reset
s16 fn_8013E6D8(void *arg0);


s16 fn_8013E6E0(void *arg0);


s16 fn_8013E6E8(void *arg0);


s16 fn_8013E6F0(void *arg0);
#pragma cplusplus on
extern "C" s16 fn_8013E6F8(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s16 fn_8013E780(void *arg0);
#pragma cplusplus reset
s32 fn_8013E7E8(s32 unused, void *arg1);


void *fn_8013E7F4(void);


void *fn_8013E804(void);


void *fn_8013E814(void);


s32 fn_8013E824(void);


s16 fn_8013E82C(void *arg0);


s16 fn_8013E834(void *arg0);


void *fn_8013E83C(void *arg0, s16 arg1);


void *fn_8013E898(void *arg0, s16 arg1);


void *fn_8013E8F4(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void fn_8013E960(void *arg0, s32 arg1);
#pragma optimization_level 3
extern "C" void fn_8013E9BC(void *arg0);
#pragma optimization_level reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8013EB6C(void *arg0);
#pragma cplusplus reset
void fn_8013EBA8(void *arg0);
#pragma cplusplus on
extern "C" void fn_8013EBD8(void *arg0);
#pragma cplusplus reset
void fn_8013ED84(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void *fn_8013EDD4(void *self, s16 doFree);
#pragma cplusplus reset
s16 fn_8013EED8(void *arg0);


s16 fn_8013EEEC(void *arg0);
#pragma cplusplus on
extern "C" void fn_8013EF00(void *arg0);
#pragma cplusplus reset

void *fn_8013EFCC(void *arg0, s16 arg1);
#pragma cplusplus on
extern "C" void *fn_8013F038(void *arg0, s16 arg1, u8 arg2);
#pragma cplusplus reset

#pragma cplusplus on
#pragma cplusplus on
extern "C" void fn_8013F0F0(void *arg0, void *arg1);


extern "C" void fn_8013F1A0(void *arg0, void *arg1);


extern "C" void *fn_8013F2A4(void *self, s16 doFree);
#pragma cplusplus off

void fn_8013F3C0(void);


void fn_8013F3C4(void);


void fn_8013F3C8(void);


void fn_8013F3CC(void);


void fn_80059C2C(s32, s32, s32, s32, s32);
#pragma push
#pragma optimization_level 2
#pragma global_optimizer off
void fn_8013F3D0(void *arg0);
#pragma pop
void fn_8013F54C(void *arg0);


void *fn_8013F6B8(void *arg0, void *arg1, void *arg2);


s32 *fn_8013FBC8(s32 *, s32 *);
s32 fn_8013FBD4(s32);
s16 *fn_8013FBDC(s16 *, s16 *);
void fn_8013FC00(s16 *, s16 *);
void fn_8013FC14(s16 *, s16 *);
void fn_8013FC28(s32 *, s32 *, s16 *);
s32 fn_8013FBC0(s32);
s32 fn_80138AB8(void *);

Vec2s *fn_8013FC64(Vec2s *);
#pragma global_optimizer off
Vec2s *fn_8013F748(void *arg0, Vec2s *arg1, Vec2s *arg2);
#pragma global_optimizer on
void fn_8013F920(void *unused, void *rectSrc);


s32 fn_8013FA10(void *);


f32 fn_8013FA44(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_8013FBC0(s32 arg0);


s32 *fn_8013FBC8(s32 *arg0, s32 *arg1);


s32 fn_8013FBD4(s32 arg0);
#pragma global_optimizer off
s16 *fn_8013FBDC(s16 *dst, s16 *src);
#pragma global_optimizer reset
void fn_8013FC00(s16 *dst, s16 *src);
#pragma scheduling off
void fn_8013FC14(s16 *dst, s16 *src);
#pragma scheduling on
void fn_8013FC28(s32 *dst, s32 *src, s16 *off);
#pragma scheduling on
Vec2s *fn_8013FC64(Vec2s *p);


void fn_8013FC68(ListIter *ret, List *list, ListIter *it);
#pragma cplusplus on
extern "C" void fn_8013FCE0(void *outNode, void *list, void *posRef, void *value);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8013FDA0(void *arg0);
#pragma cplusplus on
extern "C" void fn_8013FE0C(void *arg0);
#pragma cplusplus reset

#pragma cplusplus reset
void fn_8013FEC0(void *arg0);


void fn_8013FED0(void *arg0);


void fn_8013FEE0(void);


void fn_8013FEF0(void);


void fn_8013FF00(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void *fn_8013FF94(void *arg0, s16 arg1, u8 arg2);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8014004C(void *arg0, void *arg1);
#pragma cplusplus reset
void fn_801400F4(void *arg0, void *arg1);
#pragma global_optimizer off
void fn_8014017C(s32 arg0, void *arg1, void *arg2, s32 arg3);
#pragma global_optimizer on
void fn_80140210(void *arg0, void *arg1, void *arg2);


void fn_80140234(void *arg0, void *arg1, void *arg2);


void fn_80140258(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_8014027C(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_801402A0(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_801402C4(void *, void *, u8, u8);


void fn_801402E4(void *, void *, u8, u8);
#pragma cplusplus on
extern "C" void *fn_80140304(void *self, s16 doFree);
#pragma cplusplus reset

void *fn_801403F0(void *arg0);
#pragma cplusplus on
extern "C" void fn_8014042C(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801405E0(void *self);
#pragma cplusplus reset

void fn_801406B0(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void *fn_80140830(void *arg0, void *arg1, Vec2s *arg2, void *arg3, void (*arg4)(Vec2s *, void *), u8 arg5);


s32 fn_80140B04(s32 arg0);


void fn_80140B0C(void *self);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_80140CC8(void *self);
#pragma cplusplus reset

void fn_80140D98(void *arg0);


void *fn_80140E58(void *arg0, void *arg1, u8 arg2, s32 arg3);


void fn_80141040(void *self);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_801411AC(void *self);
#pragma cplusplus reset

#pragma push
#pragma optimization_level 3
void fn_8014127C(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
void *fn_801414F8(void *arg0, void *arg1, s16 *arg2, u8 arg3, s32 arg4);
#pragma optimization_level reset
void fn_80141630(void *self, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_801418A0(void *self);
#pragma cplusplus reset

#pragma push
#pragma optimization_level 4
void fn_80141970(void *self, s32 arg1);
#pragma pop
#pragma opt_common_subs off
void *fn_80141B00(void *arg0, void *arg1, u8 arg2, u8 arg3);
#pragma opt_common_subs off
void *fn_80141D94(void *arg0, void *arg1, u8 arg2, u8 arg3);
#pragma opt_common_subs on
#pragma scheduling off
void fn_80142018(Vec2s *out, s16 *arg0);
#pragma global_optimizer off
void fn_8014203C(void *arg0, Vec2s *size);
#pragma global_optimizer reset
#pragma scheduling on
int fn_80142060(void *arg0);


void fn_80142078(void *arg0);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_801422C0(void *arg0);
#pragma pop
#pragma cplusplus reset
void fn_8014246C(void *arg0);


void fn_801426B4(void *arg0);


void fn_801426C0(void *arg0);
#pragma cplusplus on
extern "C" void fn_80142714(void *arg0);
#pragma cplusplus reset
void fn_80142780(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);


void fn_801427D4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4, s32 arg5);


void fn_80142814(s32 arg0, s16 arg1, s16 arg2, s32 arg3, s32 *arg4, s32 arg5);


s32 fn_8014284C(s32 unused, void **itemRef);
#pragma cplusplus on
extern "C" void fn_80142934(void *arg0, s32 arg1);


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
extern "C" void fn_801429E0(void *arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer on
extern "C" void fn_80142C00(void *self, void *other);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs on
#pragma opt_strength_reduction on
#pragma use_lmw_stmw on
extern "C" void fn_80142ED0(Menu42 *self, s32 arg);
#pragma pop
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80143424(void *arg0);
#pragma cplusplus reset
void fn_80143490(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);


void fn_801434E4(s32 arg0, s16 arg1, s16 arg2, s32 arg3, s32 *arg4, s32 arg5);


s32 fn_8014351C(void *arg0, s32 arg1);
#pragma push
#pragma opt_strength_reduction off
void fn_80143570(void *arg0);
#pragma pop
#pragma cplusplus on
extern "C" s16 fn_801435E0(void *arg0, u32 arg1);
#pragma cplusplus reset

#pragma cplusplus on
