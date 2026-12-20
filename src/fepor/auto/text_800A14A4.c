// Segment 0x800a14a4-0x800a1710 of fepor unit text_800A022C (tools/carve.py).
/* Functions from 0x8009F85C to 0x800A399C, found by decomp-toolkit. */
#include "common.h"

static inline u8 *MenuCmd_FindStatus(s32 slot) {
    void *fn_800AA794(void);
    void *fn_80105C5C(void *, u8);
    u8 *unit = fn_800AA794();
    s32 count = 0;
    s32 i = count;
    for (; i < 0x62; i++) {
        u8 *status = fn_80105C5C(unit + 0x1BC, (u8)i);
        if (status != 0) {
            if (count == slot) return status;
            count++;
        }
    }
    return 0;
}

extern s32 lbl_80367788;
extern u8 lbl_80367704;

/* Draw a menu text item, then overlay the cursor unit's weapon exp and rank letter. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset


#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern s32 lbl_8036773C;

extern s32 lbl_80367550;

extern s32 lbl_8036757C;

extern s32 lbl_803676D4;

extern s32 lbl_803676F8;

#pragma global_optimizer off

#pragma opt_lifetimes off

#pragma opt_lifetimes on
#pragma global_optimizer reset
extern u8 lbl_80366E25;

extern u8 lbl_80367708;
#pragma global_optimizer off

#pragma global_optimizer reset

#pragma cplusplus on

#pragma cplusplus reset

s32 fn_800A022C(void);


void *fn_800A0250(void);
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
s32 fn_800A0260(s32 a, s32 b, void *item);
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

u32 fn_800A02C8(void);


void *fn_800A02E4(void);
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
extern u8 lbl_80367707;
s32 fn_800A02F4(s32 a, s32 b, void *item);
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

u32 fn_800A031C(void);


void *fn_800A0338(void);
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
extern u8 lbl_80367705;
s32 fn_800A0348(s32 a, s32 b, void *item);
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

u32 fn_800A0370(void);


void *fn_800A038C(void);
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
s32 fn_800A039C(s32 a, s32 b, void *item);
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

u32 fn_800A03C4(void);


void *fn_800A03E0(void);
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
extern u8 lbl_80367703;
s32 fn_800A03F0(s32 a, s32 b, void *item);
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

u32 fn_800A0418(void);


void *fn_800A0434(void);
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
extern u8 lbl_80367702;
s32 fn_800A0444(s32 a, s32 b, void *item);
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

u32 fn_800A046C(void);


void *fn_800A0488(void);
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
extern u8 lbl_80367706;
s32 fn_800A0498(s32 a, s32 b, void *item);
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

u32 fn_800A04C0(void);


void *fn_800A04DC(void);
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
extern u8 lbl_80367701;
s32 fn_800A04EC(s32 a, s32 b, void *item);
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

u32 fn_800A0514(void);


void *fn_800A0530(void);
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
extern u8 lbl_80367700;
s32 fn_800A0540(s32 a, s32 b, void *item);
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

u32 fn_800A0568(void);


void *fn_800A0584(void);


s32 fn_800A0594(void);


void *fn_800A05B8(void);


s32 fn_800A05C8(void);


void *fn_800A05EC(void);


s32 fn_800A05FC(void);


void *fn_800A0638(void);


s32 fn_800A0648(void);


void *fn_800A069C(void);


s32 fn_800A06AC(void);


void *fn_800A06D8(void);


s32 fn_800A06E8(void);


void *fn_800A073C(void);


s32 fn_800A074C(void);


void *fn_800A0778(void);


s32 fn_800A0788(void);


void *fn_800A07B4(void);


s32 fn_800A07C4(void);


void *fn_800A07F4(void);


s32 fn_800A0804(void);


void *fn_800A0828(void);


s32 fn_800A08FC(void);


/* Toggle show/hide of the map object under the battle cursor, then refresh the map. */
s32 fn_800A09B8(s32 unused0, s32 unused1, void *item);


void *fn_800A0AA8(void);


s32 fn_800A0AB8(void);


void *fn_800A0AF0(void);


s32 fn_800A0B00(void);


void *fn_800A0B34(void);


extern s32 lbl_803676A4;
s32 fn_800A0B44(s32 arg0, s32 arg1);


char *fn_800A0B70(void);


u8 fn_800A0BC0(void);


s32 fn_800A0BFC(s32 arg0, s32 arg1, void *arg2);


/* Format the name of the map object under the battle cursor; disable item if none. */
void *fn_800A0C44(void *unused, void *item);


extern s32 lbl_80367670;
extern void *fn_80024398(void *, s32, s32);
s32 fn_800A0D08(s32 arg0, s32 arg1, void *arg2);


char *fn_800A0D48(void);


u8 fn_800A0DB0(void);


extern s32 lbl_80367660;
s32 fn_800A0DE4(s32 arg0, s32 arg1, void *arg2);


char *fn_800A0E24(void);
#pragma optimization_level 2
s32 fn_800A0E74(void);
#pragma optimization_level 3
#pragma optimization_level reset
char *fn_800A101C(void);
#pragma optimization_level reset
s32 fn_800A1078(void);


char *fn_800A10C0(void);


s32 fn_800A1178(void);


char *fn_800A11F0(void);


char *fn_800A1240(void);


char *fn_800A1290(void);


s32 fn_800A12DC(void);


char *fn_800A1354(void);


s32 fn_800A13A0(void);


char *fn_800A13FC(void);


s32 fn_800A1448(void);
#pragma cplusplus on
extern "C" void fn_800A14A4(void *unused, void *parent, void *item) {
#pragma cplusplus on
#pragma use_lmw_stmw on
    struct Model {
        u8 pad[4];
        virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
        virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
        virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
        virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
        virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
        virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
        virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
        virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
        virtual void v24() = 0; virtual f32 v25() = 0;
    };
    void sprintf(u8 *, void *, ...);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007124(void *);
    void fn_8000727C(f32);
    void fn_80007884(void);
    extern u8 lbl_80330708[];
    extern u8 lbl_8026D8D8[];
    extern u8 lbl_80312270[];
    extern u8 lbl_8026D7C8[];
    extern f32 lbl_803699F8;
    extern f32 lbl_803699FC;
    extern f32 lbl_803699E8;
    struct {
        u32 vals[5];
        u8 last;
        u32 names[3];
    } buf;
    s32 index;
    u8 *tbl;
    s32 off;
    u8 *p0;
    u8 *p1;
    u8 *p2;

    (void)unused;
    tbl = lbl_8026D7C8;
    index = *((u8 *)item + 0x3A);
    buf.names[0] = *(u32 *)(tbl + 0xF8);
    buf.names[1] = *(u32 *)(tbl + 0xFC);
    buf.names[2] = *(u32 *)(tbl + 0x100);
    buf.vals[0] = *(u32 *)(tbl + 0x10);
    buf.vals[1] = *(u32 *)(tbl + 0x14);
    buf.vals[2] = *(u32 *)(tbl + 0x18);
    buf.vals[3] = *(u32 *)(tbl + 0x104);
    buf.vals[4] = *(u32 *)(tbl + 0x108);
    buf.last = tbl[0x10C];
    sprintf(lbl_80312270, lbl_8026D8D8 + 0x629, buf.names[index], buf.vals[*(u8 *)(lbl_80330708 + index + 0x15)]);
    fn_8000A258();
    fn_80009D74((f32)*(s16 *)((u8 *)parent + 0x30), (f32)*(s16 *)((u8 *)parent + 0x32),
        (*(Model **)((u8 *)parent + 0x3C))->v25() - lbl_803699F8, lbl_803699FC);
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_80007898(5);
    fn_80007858((f32)*(s16 *)((u8 *)item + 0x30), (f32)*(s16 *)((u8 *)item + 0x32));
    off = index * 3;
    p0 = (u8 *)buf.vals + 12;
    p1 = (u8 *)buf.vals + 13;
    p2 = (u8 *)buf.vals + 14;
    fn_800076AC(p0[off], p1[off], p2[off], 0xFF);
    fn_80007124(lbl_80312270);
    fn_8000727C(lbl_803699E8);
    fn_80007884();
#pragma cplusplus reset
}
#pragma cplusplus reset
s32 fn_800A1658(s32 arg0,s32 arg1,void *arg2) {
extern u8 *lbl_80367240; extern u8 lbl_80330708[]; void fn_8014D244(u8 *,u8,u8);
u32 previous,current,changed; s32 idx; u8 val; u8 initial;
previous=*(u32*)(lbl_80367240+4); current=*(u32*)(lbl_80367240+8);
idx=*((u8*)arg2+0x3A)+1; initial=lbl_80330708[idx+0x14];
changed=previous & (current ^ previous); val=initial;
if(changed&0x01000001) val=(u8)(initial+2);
if(changed&0x02000002) val=(u8)((u8)val+1);
val=(u8)((s32)val%3); fn_8014D244(lbl_80330708,(u8)idx,val); return 0;
}

s32 fn_800A1710(void);


void *fn_800A1718(void);


s32 fn_800A1728(void);


s32 fn_800A17A8(void);


void *fn_800A1814(void);
#pragma dont_inline on
s32 fn_800A1824(void);


s32 fn_800A18A4(void);


void *fn_800A1910(void);


s32 fn_800A1920(s32 unused, s32 arg1);


void *fn_800A19B0(void);


/* Kill the unit under the cursor: zero HP, then death cleanup or death anim. */
s32 fn_800A19C0(void);


void *fn_800A1AB0(void);


void *fn_800A1AC0(void);


extern s32 lbl_80367628;
s32 fn_800A1AD0(s32 arg0, s32 arg1);


void *fn_800A1AFC(void);


extern s32 lbl_80367618;
s32 fn_800A1B0C(s32 arg0, s32 arg1);


void *fn_800A1B38(void);


extern s32 lbl_8036760C;
s32 fn_800A1B48(s32 arg0, s32 arg1);


void *fn_800A1B74(void);


extern s32 lbl_803675FC;
s32 fn_800A1B84(s32 arg0, s32 arg1);


void *fn_800A1BB0(void);


extern s32 lbl_803675EC;
s32 fn_800A1BC0(s32 arg0, s32 arg1);


void *fn_800A1BEC(void);


extern s32 lbl_803675D8;
s32 fn_800A1BFC(s32 arg0, s32 arg1);


void *fn_800A1C28(void);


extern s32 lbl_803675D0;
s32 fn_800A1C38(s32 arg0, s32 arg1);


void *fn_800A1C64(void);


s32 fn_800A1C74(s32 arg0, s32 arg1, void *arg2);
#pragma opt_strength_reduction off
s32 fn_800A1CB4(void);
#pragma opt_strength_reduction on
void *fn_800A1CF0(void);


s32 fn_800A1D00(void);


/* Draw the selected item's name and current/max uses for a unit item-menu row. */
void fn_800A1D28(s32 ctrl, s32 parent, void *item);


s32 fn_800A1EB4(s32 unused, s32 unused2, void *row);


extern u16 lbl_8026D878[];
void *fn_800A207C(s32 unused, void *arg1);


s32 fn_800A20C4(s32 unused, s32 unused2, u8 *row);
#pragma peephole on
void fn_800A2410(s32 arg0, s32 arg1, void *arg2);
#pragma global_optimizer reset
#pragma optimization_level 3
s32 fn_800A2624(void *arg0);
#pragma optimization_level reset
char *fn_800A2660(void *arg0);


s32 fn_800A26D0(void *arg0);


s32 fn_800A2748(void *arg0);
#pragma optimization_level 3
s32 fn_800A279C(void *arg0);
#pragma optimization_level reset
char *fn_800A27D8(void *arg0);


s32 fn_800A2848(void *arg0);


s32 fn_800A28C0(void *arg0);


char *fn_800A2914(void);


s32 fn_800A2974(void);


s32 fn_800A29E8(void);


void *fn_800A2A40(void);


s32 fn_800A2A50(void);


void fn_800A2A58(void *arg0, void *arg1);
#pragma use_lmw_stmw on
s32 fn_800A2A7C(s32 arg0, s32 arg1, void *arg2);

/* Draw a menu text item, then overlay the cursor unit's skill rank. */
void fn_800A2BA8(s32 unused, s32 parent, void *item);


f32 fn_800A2CC0(void);


s32 fn_800A2CC8(void);


s32 fn_800A2CD0(void *a, void *b, s32 arg);


void fn_800A2D78(s32 arg0, s32 arg1, void *arg2);
#pragma opt_common_subs off
s32 fn_800A2FC4(s32 arg0, s32 arg1, void *arg2);
#pragma opt_common_subs reset
s32 fn_800A30D8(void);


f32 fn_800A30E0(void);


void *fn_800A30E8(void);


extern void *fn_800241C8(s32);
extern void fn_8014DE70(s32);
s32 fn_800A30F8(s32 arg0, s32 arg1);


void *fn_800A3128(void);


s32 fn_800A3138(s32 unused, s32 arg1);


void *fn_800A318C(void);


s32 fn_800A319C(void);


void *fn_800A31C0(void);


s32 fn_800A31D0(s32 arg0, s32 arg1);


s32 fn_800A320C(void);
#pragma optimization_level 3
s32 fn_800A3278(void *a, void *b, void *arg);
#pragma optimization_level reset
void fn_800A3314(s32 arg0,s32 arg1,void *item);


char *fn_800A3490(void);


s32 fn_800A34E8(void);


f32 fn_800A3554(void);


void *fn_800A355C(void);


extern s32 lbl_80367528;
s32 fn_800A356C(s32 arg0, s32 arg1);


u16 *fn_800A3598(void);


s32 fn_800A35A8(s32 unused, s32 arg1);


void *fn_800A35E4(void);


s32 fn_800A35F4(s32 arg0, s32 arg1);


void *fn_800A3624(void);


s32 fn_800A3634(void);


void *fn_800A3658(void);


s32 fn_800A3668(s32 arg0, s32 arg1);


void *fn_800A3698(void);


s32 fn_800A36A8(s32 arg0, s32 arg1);


void *fn_800A36D8(void);


s32 fn_800A36E8(s32 unused, s32 arg1);


void *fn_800A3724(void);


s32 fn_800A3734(s32 unused, s32 arg1);
#pragma use_lmw_stmw on
void fn_800A3770(void);
#pragma use_lmw_stmw reset
void fn_800A3808(void);


f32 fn_800A3828(void);


void *fn_800A3830(void *arg0, void *arg1);


s32 fn_800A3864(s32 unused, s32 arg1, void *arg2);


void *fn_800A3904(void);


s32 fn_800A3914(void);


void *fn_800A391C(void);


s32 fn_800A392C(void);


void *fn_800A3934(void);


s32 fn_800A3944(void);


void *fn_800A394C(void);


s32 fn_800A395C(void);


void fn_800A3964(void *arg0);


void fn_800A3980(void *arg0);

extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
extern u8 lbl_803200AC[];
#include "global.h"
extern u32* lbl_80367240;
extern u8 lbl_80330708[];
extern u16 lbl_8026D8D8;
extern u16 lbl_8026D8D8;
#include "global.h"

extern u16 lbl_8026D8D8;
extern u16 lbl_80312270;
extern u8 lbl_80330708[1400];
#include "global.h"

extern u8 lbl_803200AC[];
extern u16 sConsole;
extern s32 fn_800C3468(u16*);
