#include "m2c_prelude.h"

#pragma cplusplus on

struct Opt_801FF190 {
    u8 pad0[4];
    const char *label; /* 0x04 */
    u8 x8;             /* 0x08 */
    u8 flags;          /* 0x09 */
    u8 padA[2];
};

struct MsgWin_801FF190 {
    u32 x0;
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual s16 GetW(); /* 0x50 */
    s16 x;              /* 0x08 */
    s16 y;              /* 0x0A */
    s16 w;              /* 0x0C */
    s16 h;              /* 0x0E */
    u8 pad10[0x10];
    const char *msg;    /* 0x20 */
    s8 x24;             /* 0x24 */
    u8 pad25[0xB];
};

extern "C" {
void fn_80024398(MsgWin_801FF190 *, s32, s32);
void *fn_800C42D8(u32 size);
void fn_8013CE10(Opt_801FF190 *);
void fn_8013CE7C(Opt_801FF190 *);
void fn_8013CED0(MsgWin_801FF190 *, void *);
extern u8 lbl_8029B5D0[0xC];
extern void *lbl_8029B69C[];
extern Opt_801FF190 lbl_803392D0;
extern Opt_801FF190 lbl_803392DC;
extern s8 lbl_8036843C;
extern s8 lbl_8036843D;
}

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_7A "MESS_PROG_YES"
#define S_88 "MESS_PROG_NO"
#define S_95 "MESS_PROG_ASK"
static void StringPool_80281F00(const char **p) {
    *p = "-\000C\000B\000A\000ProgressiveProc\000ProgressiveMessageProc\000MESS_PROG_PROG\000MESS_PROG_INTR\000window/progressive.tpl\000Mess/videomode.m\000LOGO";
    *p = S_7A;
    *p = S_88;
    *p = S_95;
}

extern "C" void fn_801FF190(s32 arg0) {
    MsgWin_801FF190 *win;

    if (lbl_8036843C == 0) {
        fn_8013CE7C(&lbl_803392D0);
        lbl_8036843C = 1;
    }
    if (lbl_8036843D == 0) {
        fn_8013CE10(&lbl_803392DC);
        lbl_8036843D = 1;
    }
    lbl_803392D0.label = S_7A;
    lbl_803392D0.x8 = 1;
    lbl_803392D0.flags |= 1;
    lbl_803392DC.label = S_88;
    lbl_803392DC.x8 = 1;
    lbl_803392DC.flags |= 1;
    win = (MsgWin_801FF190 *)fn_800C42D8(sizeof(MsgWin_801FF190));
    if (win != NULL) {
        fn_8013CED0(win, lbl_8029B5D0);
        *(void ***)((u8 *)win + 4) = lbl_8029B69C;
        win->w = 0x180;
        win->x = (0x260 - win->GetW()) >> 1;
        win->y = 0x120;
        win->x24 = 1;
    }
    win->msg = S_95;
    fn_80024398(win, arg0, 0);
}
#pragma cplusplus reset
