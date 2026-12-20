// Segment 0x800a20c4-0x800a2624 of fepor unit text_800A022C (tools/carve.py).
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
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_800A14A4(void *unused, void *parent, void *item);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma cplusplus reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
s32 fn_800A1658(s32 arg0,s32 arg1,void *arg2);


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


s32 fn_800A20C4(s32 unused, s32 unused2, u8 *row) {
void *fn_800AA794(void);
u8 fn_8003D13C(u8 *);
u8 fn_800386B0(void *);
s8 fn_8003C114(void *);
s8 fn_800386E0(void *);
s8 fn_8003A1E0(void *);
void fn_8003712C(void *);
extern u8 *lbl_80367240;
u8 *unit;
s32 value;
u32 flags;
unit=fn_800AA794(); value=0;
if(row[0x3a]==1 && !fn_8003D13C(unit))return 0;
switch(row[0x3a]) {
case 0: value=*(s8 *)(unit+410); break;
case 1: value=fn_800386B0(unit); break;
case 2: value=*(s8 *)(unit+427); break;
case 3: value=*(s8 *)(unit+424); break;
case 4: value=*(s8 *)(unit+428); break;
case 5: value=*(s8 *)(unit+429); break;
case 6: value=*(s8 *)(unit+430); break;
case 7: value=*(s8 *)(unit+431); break;
case 8: value=*(s8 *)(unit+432); break;
case 9: value=*(s8 *)(unit+433); break;
case 10: value=*(s8 *)(unit+434); break;
case 11: value=*(s8 *)(unit+425); break;
case 12: value=*(s8 *)(unit+426); break;
case 13:value=fn_8003C114(unit);break;
case 14:value=fn_800386E0(unit);break;
case 15:value=*(u16 *)(unit+0x228);break;
case 17:value=fn_8003A1E0(unit);break;
}
flags=*(u32 *)(lbl_80367240+0x10);
if(flags&0x01000001)value--;
if(flags&0x02000002)value++;
switch(row[0x3a]) {
case 0: if(value>20)value=20; if(value<1)value=1; unit[410]=value;break;
case 1: if(value>99)value=99; if(value<0)value=0; unit[411]=value;break;
case 2:  if(value<1)value=1; unit[427]=value;break;
case 3:  if(value<1)value=1; unit[424]=value;break;
case 4:  if(value<0)value=0; unit[428]=value;break;
case 5:  if(value<0)value=0; unit[429]=value;break;
case 6:  if(value<0)value=0; unit[430]=value;break;
case 7:  if(value<0)value=0; unit[431]=value;break;
case 8:  if(value<0)value=0; unit[432]=value;break;
case 9:  if(value<0)value=0; unit[433]=value;break;
case 10:  if(value<0)value=0; unit[434]=value;break;
case 11:  if(value<0)value=0; unit[425]=value;break;
case 12:  if(value<0)value=0; unit[426]=value;break;
case 13:if(value<0)value=0;if(value>20)value=20;unit[0x19c]=value;break;
case 14:if(value<0)value=0;if(value>100)value=100;unit[0x19d]=value;break;
case 15:*(u16 *)(unit+0x228)=value;break;
case 17:if(value>99)value=99;if(value<0)value=0;
(*(u8 **)(unit+0x188))[0x1c]=value-(*(u8 **)(unit+0x18c))[0x3d];break;
}
fn_8003712C(unit);return 0;
}

#pragma peephole on
void fn_800A2410(s32 arg0, s32 arg1, void *arg2)
{
    void *fn_800AA794(void);
    u8 fn_800386B0(void *);
    s8 fn_8003B658(void *);
    s8 fn_8003B614(void *);
    s8 fn_8003B5D0(void *);
    s8 fn_8003B58C(void *);
    s8 fn_8003B548(void *);
    s8 fn_8003B518(void *);
    s8 fn_8003B4D4(void *);
    s8 fn_8003B490(void *);
    s8 fn_8003A5B4(void *);
    s8 fn_8003A398(void *);
    s8 fn_8003C114(void *);
    s8 fn_800386E0(void *);
    f32 fn_80037904(void *, s32);
    s8 fn_8003A1E0(void *);

    void sprintf(u8 *, void *, ...);
    void fn_80024214(s32, s32, void *);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    void fn_80007124(void *);
    void fn_8000727C(f32);
    void fn_80007290(s32, s32, s32, s32);
    void fn_80007884(void);

    extern u8 lbl_8026D8D8[];
    extern f32 lbl_80369A00;
    extern f32 lbl_803699E8;

    u8 buffer[8];
    u8 *item;
    u8 *unit;
    s32 value;
    f32 result;

    item = (u8 *)arg2;
    unit = (u8 *)fn_800AA794();

    value = 0;

    switch (item[0x3A]) {
    case 0:
        value = *(s8 *)(unit + 0x19A);
        break;

    case 1:
        value = fn_800386B0(unit);
        break;

    case 2:
        value = fn_8003B658(unit);
        break;

    case 3:
        value = *(s8 *)(unit + 0x1A8);
        break;

    case 4:
        value = fn_8003B614(unit);
        break;

    case 5:
        value = fn_8003B5D0(unit);
        break;

    case 6:
        value = fn_8003B58C(unit);
        break;

    case 7:
        value = fn_8003B548(unit);
        break;

    case 8:
        value = fn_8003B518(unit);
        break;

    case 9:
        value = fn_8003B4D4(unit);
        break;

    case 10:
        value = fn_8003B490(unit);
        break;

    case 11:
        value = fn_8003A5B4(unit);
        break;

    case 12:
        value = fn_8003A398(unit);
        break;

    case 13:
        value = fn_8003C114(unit);
        break;

    case 14:
        value = fn_800386E0(unit);
        break;

    case 15:
        value = *(u16 *)(unit + 0x228);
        break;

    case 16:
        result = fn_80037904(unit, -1);
        value = (s32)(lbl_80369A00 * result);
        break;

    case 17:
        value = fn_8003A1E0(unit);
        break;
    }

    sprintf(
        buffer,
        lbl_8026D8D8 + 0x6D2,
        value
    );

    fn_80024214(arg0, arg1, item);

    fn_80007898(5);

    fn_80007858(
        (f32)(*(s16 *)(item + 0x30) + 0x50),
        (f32)*(s16 *)(item + 0x32)
    );

    fn_80007124(buffer);
    fn_8000727C(lbl_803699E8);

    if (item[0x38] != 0) {
        fn_80007290(0xFF, 0xFF, 0, 0xFF);
    }

    if (item[0x39] == 2) {
        fn_80007290(0, 0, 0, 0xFF);
    }

    fn_80007884();
}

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
