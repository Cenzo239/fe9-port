// Cut from fepor-decomp unit auto__text_80132800.c (tools/cut_fepor.py).
/* Functions from 0x80132800 to 0x80149F38, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
    struct PortraitPanelObject {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3(s32) = 0;
        u8 pad4[6];
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        s16 unk12;
        s16 unk14;
        s16 unk16;
        s16 unk18;
        u8 pad1A[0x22 - 0x1A];
        s16 unk22;
        u8 pad24[0x34 - 0x24];
        u32 unk34;
        u8 pad38[4];
        void *unk3C;
        u32 unk40;
        s16 unk44;
        s16 unk46;
        s16 unk48;
        s16 unk4A;
        s32 unk4C;
        u8 *unk50;
    };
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
extern const f32 lbl_8036A5AC;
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

typedef struct MenuGridLayout {
    u8 pad00[0x12];
    s16 left;
    s16 top;
    s16 right;
    u8 pad18[0x26];
    s16 index;
    u8 pad40[4];
    s16 columns;
    s16 rowHeight;
    s16 xOffset;
    s16 yOffset;
} MenuGridLayout;
static inline s16 MenuGridColumn(s32 index, s32 columns) { return index % columns; }

static inline s16 MenuGridColumnWidth(const void *self, s32 columns) {
    s16 width = *(s16 *)((u8 *)self + 0x16) - *(s16 *)((u8 *)self + 0x12);
    return width / columns;
}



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
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_80132CFC(void *arg0);
#pragma cplusplus on
#pragma global_optimizer on
extern "C" void fn_80132FD0(void *arg0);

extern "C" void fn_80133230(void *self, void *other);
#pragma pop
#pragma cplusplus reset

#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" void fn_80133760(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma opt_lifetimes off
extern "C" void fn_80133C74(void *arg0);
#pragma opt_lifetimes reset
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
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
#pragma opt_strength_reduction off
extern "C" void fn_8013406C(void *arg0, s32 arg1);
#pragma pop
#pragma push
#pragma global_optimizer on
#pragma scheduling on
extern "C" void fn_80134280(void *arg0);
#pragma pop
#pragma cplusplus reset
#pragma use_lmw_stmw reset

s16 fn_8013432C(void *panel);


void *fn_801343F8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
#pragma cplusplus on
#pragma use_lmw_stmw on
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
#pragma opt_lifetimes off



void fn_80134C24(s32 *arg0, const s16 *arg1);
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
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80135084(void *arg0, s32 arg1);
#pragma pop
#pragma cplusplus on
extern "C" void fn_801352F0(void *arg0);


extern "C" void fn_8013535C(void *self, s32 argX, s32 argY, void *argItem);
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8013547C(void *arg0);


extern "C" void fn_801354E8(void *arg0, s32 arg1, s32 arg2, s32 unused, void *arg4, u8 arg5);
#pragma cplusplus reset
s32 fn_80135664(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_801356D0(void *arg0, s32 arg1);
#pragma cplusplus reset

#pragma push
#pragma optimization_level 4
#pragma cplusplus on
#pragma global_optimizer on
#pragma opt_common_subs off
extern "C" void fn_8013577C(void *arg0);
#pragma pop

#pragma push
#pragma opt_common_subs off
#pragma cplusplus on
extern "C" void fn_80135AC0(void *self, void *other);
#pragma pop
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80135CE8(u8 *self, s32 arg1);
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
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void *fn_8013692C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma pop
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma opt_propagation off
#pragma opt_common_subs off
extern "C" void *fn_80136AC4(void *arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" s32 fn_80136CD4(void *arg0);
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
extern "C" s32 fn_80136E80(void *arg0);
#pragma cplusplus reset

s32 fn_80136F24(void);


void fn_80136F2C(ListIter *ret, List *list, ListIter *start, ListIter *end);
#pragma cplusplus on
extern "C" void fn_80136FDC(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
extern "C" void fn_80137024(void *arg0, s32 arg1);
#pragma pop
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_8013729C(void *arg0, s32 arg1);
#pragma pop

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
#pragma push
#pragma cplusplus on
#pragma optimization_level 2
#pragma opt_common_subs off
extern "C" void fn_80137F14(PortraitPanelObject *self, s32 arg1);
#pragma pop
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
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
#pragma opt_strength_reduction off
extern "C" void fn_80138E58(void *self, void *other);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_80139084(void *arg0, s32 arg1);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
extern "C" void fn_80139538(void *arg0, s32 arg1);
#pragma optimization_level 2
#pragma opt_propagation off
extern "C" void fn_801396C4(void *self, void *other);
#pragma opt_propagation reset
#pragma optimization_level reset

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
extern "C" void fn_80139884(void *arg0, s32 arg1);
#pragma cplusplus reset

#pragma push
#pragma cplusplus on
#pragma opt_common_subs off
extern "C" void fn_80139A50(s32 *arg0, void *arg1);
#pragma pop

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_80139B3C(void *self, void *other);
#pragma global_optimizer on
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80139D60(void *arg0, void *arg1);

extern "C" void fn_80139E5C(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
extern "C" void fn_80139E88(void *arg0);
#pragma pop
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
#pragma push
#pragma optimization_level 3
void fn_8013AAB4(void *arg0, s32 arg1, s16 arg2, s32 arg3, void *arg4, u8 arg5);
#pragma cplusplus on
#pragma optimization_level 3
#pragma optimization_level reset
#pragma cplusplus reset
#pragma pop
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

void fn_8013BA08(void **ret, s32 *list, void **start, void **end);
#pragma use_lmw_stmw on
void fn_8013BAD4(void **outNode, s32 *listHead, void ***insertBefore, s32 *unitPtr);
#pragma use_lmw_stmw reset
int fn_8013BBF8(void *arg0);
#pragma push
#pragma optimization_level 2
void *fn_8013BC10(void *arg0, void *arg1);
#pragma pop
void *fn_8013BE3C(s32 arg0);


void *fn_8013BFFC(s32 arg0);
#pragma cplusplus on
extern "C" void fn_8013C194(void *self, void *arg1, void *slot);
#pragma cplusplus reset
void fn_8013C388(void *arg0);


s32 fn_8013C3AC(void);
#pragma cplusplus on
extern "C" void fn_8013C3B4(void *unused, void *arg1) {
    void *fn_8000B908(u8);
    s32 fn_80166D8C(void *);
    void fn_80167190(void *, void *, f32, f32);
    void fn_801475FC(void *, s32);
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_80330D68[];
    extern u8 lbl_80276908[];
    extern f64 lbl_8036A6C8;
    struct Inner {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void *v2() = 0;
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
        virtual void v14(void *, void *) = 0;
        virtual void v15(void *, void *) = 0;
    };
    s32 gate;
    s32 flags;
    s32 btn;
    s32 cur;
    void *pad;
    f32 f31;
    f32 f30;
    void *tmp;
    void *res;
    u8 *p;

    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if ((u8)gate == 0) {
        u8 prevCursor;
        s32 prevButtons;
        pad = lbl_80367240;
        prevCursor = *(u8 *)((u8 *)arg1 + 0x62);
        cur = *(s32 *)((u8 *)pad + 4);
        prevButtons = *(s32 *)((u8 *)pad + 8);
        *(u8 *)((u8 *)arg1 + 0x63) = prevCursor;
        btn = cur & (prevButtons ^ cur);
        if ((s8)*(u8 *)((u8 *)arg1 + 0x62) != 0) {
            if ((btn & 0x01000001) != 0) {
                *(u8 *)((u8 *)arg1 + 0x62) = *(u8 *)((u8 *)arg1 + 0x62) - 1;
            }
        }
        if ((s8)*(u8 *)((u8 *)arg1 + 0x62) != ((s8)*(u8 *)((u8 *)arg1 + 0x60) - 1)) {
            if ((btn & 0x02000002) != 0) {
                *(u8 *)((u8 *)arg1 + 0x62) = *(u8 *)((u8 *)arg1 + 0x62) + 1;
            }
        }
        if ((s8)*(u8 *)((u8 *)arg1 + 0x62) != (s8)*(u8 *)((u8 *)arg1 + 0x63)) {
            if ((u8)fn_80166D8C(lbl_80330D68) != 0) {
                p = (u8 *)arg1;
                p += (s8)*(u8 *)((u8 *)arg1 + 0x62);
                tmp = fn_8000B908(p[0x40]);
                f31 = (f32)(*(s16 *)((u8 *)arg1 + 0x30) + *(s16 *)((u8 *)tmp + 0x30));
                p = (u8 *)arg1;
                p += (s8)*(u8 *)((u8 *)arg1 + 0x62);
                tmp = fn_8000B908(p[0x40]);
                f30 = (f32)(*(s16 *)((u8 *)arg1 + 0x32) + *(s16 *)((u8 *)tmp + 0x32));
                p = (u8 *)arg1;
                p += (s8)*(u8 *)((u8 *)arg1 + 0x62);
                tmp = fn_8000B908(p[0x40]);
                res = (*(Inner **)((u8 *)tmp + 0x34))->v2();
                if (res != NULL) {
                    fn_80167190(lbl_80330D68, res, f31, f30);
                }
            }
        }
        if (*(s8 *)((u8 *)arg1 + 0x62) != *(s8 *)((u8 *)arg1 + 0x63)) {
            p = (u8 *)arg1;
            p += *(s8 *)((u8 *)arg1 + 0x63);
            tmp = fn_8000B908(p[0x40]);
            (*(Inner **)((u8 *)tmp + 0x34))->v15(arg1, tmp);
            p = (u8 *)arg1;
            p += *(s8 *)((u8 *)arg1 + 0x62);
            tmp = fn_8000B908(p[0x40]);
            (*(Inner **)((u8 *)tmp + 0x34))->v14(arg1, tmp);
            fn_801475FC(lbl_80276908 + 0x56, 0x64);
        }
    }
}
#pragma cplusplus reset

#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
#pragma cplusplus on
#if TARGET_PC
extern "C" void *fn_80009E44(f32 *arg0);
extern "C" void fe9_mouse_targets(const void *owner, int first, int n, const float *rects, int cur, int active, const float *m);
#endif
extern "C" void fn_8013C600(void *arg0, void *arg1) {
    struct Inner {
        virtual void v0() = 0;
        virtual s32 v1() = 0;
    };
    struct Outer {
        u8 pad[4];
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
        virtual s32 v14() = 0;
        virtual s32 v15() = 0;
        virtual s32 v16() = 0;
        virtual s32 v17() = 0;
        virtual s32 v18() = 0;
        virtual s32 v19() = 0;
        virtual s32 v20() = 0;
        virtual s32 v21() = 0;
        virtual s32 v22() = 0;
        virtual s32 v23() = 0;
        virtual s32 v24() = 0;
        virtual s32 v25() = 0;
        virtual s32 v26() = 0;
        virtual s32 v27() = 0;
        virtual s32 v28() = 0;
        virtual s32 v29() = 0;
        virtual s32 v30() = 0;
        virtual s32 v31() = 0;
        virtual s32 v32() = 0;
        virtual s32 v33() = 0;
        virtual s32 v34() = 0;
        virtual s32 v35() = 0;
        virtual s32 v36() = 0;
        virtual s32 v37() = 0;
        virtual s32 v38() = 0;
        virtual s32 v39() = 0;
        virtual s32 v40() = 0;
        virtual s32 v41() = 0;
        virtual s32 v42() = 0;
    };
    void *fn_8000B908(u8);
    s32 fn_800102BC(s32, f32);
    s32 fn_80010B78(s32, s32, f32);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8008BF68(s16, s32, s32);
    void fn_8008AB7C(s32, s32, s16, s32, s32, s32, s32);
    extern f32 lbl_8036A6C0;
    extern f32 lbl_8036A6D0;
    extern f64 lbl_8036A6C8;
    extern const f32 lbl_8036A6D4;
    extern f32 lbl_8036A6D8;
    extern f32 lbl_8036A6DC;
    s32 iconH;
    s32 iconW;
    s32 flag;
    s32 v;
    s16 t3a;
    s16 t38;
    s32 halfW;
    s16 w;
    s16 x;
    void *item;
    void *self;
    u8 *a1;
    f32 scaled;
    f32 sum;
    s16 y;
    s16 v38;
    s16 y3a;

    self = arg0;
    a1 = (u8 *)arg1;
    item = fn_8000B908(a1[0x40 + (s8)a1[0x62]]);
    x = *(s16 *)((u8 *)item + 0x30);
    y = *(s16 *)((u8 *)item + 0x32);
    w = (s16)fn_800102BC(-1, lbl_8036A6C0);
    v = ((Inner *)*(void **)((u8 *)item + 0x34))->v1();
    halfW = (s16)fn_80010B78(v, -1, lbl_8036A6C0);
    x = (s16)(x - (halfW / 2));
    t38 = *(s16 *)(a1 + 0x38);
    if (t38 < 0 || *(s16 *)(a1 + 0x3a) < 0) {
        *(s16 *)(a1 + 0x38) = x;
        *(s16 *)(a1 + 0x3a) = y;
    } else {
        *(s16 *)(a1 + 0x38) = (s16)((t38 + x) / 2);
        t3a = *(s16 *)(a1 + 0x3a);
        *(s16 *)(a1 + 0x3a) = (s16)((t3a + y) / 2);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036A6D0);
    fn_8000A248();
    v38 = (s16)((Outer *)self)->v38();
    scaled = (f32)(v38 - w) * lbl_8036A6D4;
    y3a = *(s16 *)(a1 + 0x3a);
    sum = scaled + (f32)y3a;
#if TARGET_PC
    {   /* mouse.cpp: every entry's label (centred on its node; as wide as its text) */
        f32 r[40 * 4];
        s32 i, n = (s8)a1[0x60], hh = (s16)((Outer *)self)->v20();
        if (n > 40) n = 40;
        if (hh < 16) hh = 24;
        for (i = 0; i < n; i++) {
            void *e = fn_8000B908(a1[0x40 + i]);
            s32 ex = *(s16 *)((u8 *)e + 0x30), ey = *(s16 *)((u8 *)e + 0x32);
            s32 hw = (s16)fn_80010B78(((Inner *)*(void **)((u8 *)e + 0x34))->v1(), -1, lbl_8036A6C0);
            r[i * 4 + 0] = ex - hw / 2 - 16, r[i * 4 + 1] = ey, r[i * 4 + 2] = ex + hw / 2 + 16, r[i * 4 + 3] = ey + hh;
        }
        fe9_mouse_targets(a1, 0, n, r, (s8)a1[0x62], a1[0x2d] == 0 && a1[0x2e] == 0, (const float *)fn_80009E44(0));
    }
#endif
    fn_8008BF68(*(s16 *)(a1 + 0x38), (s32)sum, 1);
    if (*(u8 *)((u8 *)self + 0x24) != 0) {
        iconW = ((Outer *)self)->v35();
        iconH = ((Outer *)self)->v20();
        fn_8000A258();
        fn_80009C0C(lbl_8036A6D8);
        fn_8000A248();
        flag = 0;
        if (a1[0x2d] == 0 && a1[0x2e] == 0) {
            flag = 1;
        }
        fn_8008AB7C(*(s16 *)(a1 + 0x38) + (halfW >> 1),
            *(s16 *)(a1 + 0x3a) + ((s16)iconH >> 1),
            iconW, 0x18, 0x19, 0x4c, flag);
        fn_8000A258();
        fn_80009C0C(lbl_8036A6DC);
        fn_8000A248();
    }
}
#pragma pop
#pragma cplusplus on
#if TARGET_PC
extern "C" void fn_8013C814(void *arg0, void *fe9_r4) {
#else
extern "C" void fn_8013C814(void *arg0) {
#endif
    struct Outer {
        u8 pad[4];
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
        virtual s32 v14() = 0;
        virtual s32 v15() = 0;
        virtual s32 v16() = 0;
        virtual s32 v17() = 0;
        virtual s32 v18() = 0;
        virtual s32 v19() = 0;
        virtual s32 v20() = 0;
        virtual s32 v21() = 0;
        virtual s32 v22() = 0;
        virtual s32 v23() = 0;
        virtual s32 v24() = 0;
        virtual s32 v25() = 0;
        virtual s32 v26() = 0;
        virtual s32 v27() = 0;
        virtual s32 v28() = 0;
        virtual s32 v29() = 0;
        virtual s32 v30() = 0;
        virtual s32 v31() = 0;
        virtual s32 v32() = 0;
        virtual s32 v33() = 0;
        virtual s32 v34() = 0;
        virtual s32 v35() = 0;
        virtual s32 v36() = 0;
        virtual s32 v37() = 0;
        virtual s32 v38() = 0;
        virtual s32 v39() = 0;
    };
    void *fn_8000E0E4(void *);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    s32 fn_80010B78(void *, s32, f32);
    s32 fn_800102BC(s32, f32);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007124(void *);
    void fn_80007884(void);
    void fn_80009B80(s32);
    extern u8 lbl_80276908[];
    extern f32 lbl_8036A6C0;
    extern f32 lbl_8036A6D0;
    extern f32 lbl_8036A6C8;
    f32 f31;
    f32 f30;
    void *v36v;
    void *ptr;
    Outer *self;
    s32 half;

    self = (Outer *)arg0;
    v36v = 0;
#if TARGET_PC /* r4 (the menu) passes through to this virtual (asm: r4 untouched before the bctrl); fn_8013CA68 takes the
                 fade and the size from it. Without it the Yes / No windows are invisible on Windows, where the
                 second argument's register (rdx) is overwritten by the vtable lookup */
    fe9_vcall<void>(arg0, 0x4, 0xA4, fe9_r4);
#else
    self->v39();
#endif
    if (*(u32 *)((u8 *)self + 0x20) != 0) {
        ptr = fn_8000E0E4(*(void **)((u8 *)self + 0x20));
    } else {
        ptr = &lbl_80276908[0x72];
    }
    if (ptr != 0) {
        fn_8000A258();
        fn_80009C0C(lbl_8036A6D0);
        fn_8000A174(0, 0x13);
        fn_8000A248();
        if (*(u32 *)((u8 *)self + 0x20) != 0) {
            ptr = fn_8000E0E4(*(void **)((u8 *)self + 0x20));
        } else {
            ptr = &lbl_80276908[0x72];
        }
        half = (s16)self->v18() / 2;
        f31 = (f32)(half - (fn_80010B78(ptr, -1, lbl_8036A6C0) / 2));
        half = ((s16)self->v38() - fn_800102BC(-1, lbl_8036A6C0)) / 2;
        v36v = (void *)(s32)(s16)self->v36();
        f30 = (f32)(half + ((s16)(s32)v36v - (s16)self->v38()));
        fn_80007898(6);
        fn_80007858(f31, f30);
        fn_800076AC(0, 0, 0, 0xff);
        if (*(u32 *)((u8 *)self + 0x20) != 0) {
            ptr = fn_8000E0E4(*(void **)((u8 *)self + 0x20));
        } else {
            ptr = &lbl_80276908[0x72];
        }
        fn_80007124(ptr);
        fn_80007884();
    }
    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
}

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
struct RefObj {
    virtual ~RefObj();
    s32 refCount;
};
extern "C" void fn_8015B954(s32, s32, s32);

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

