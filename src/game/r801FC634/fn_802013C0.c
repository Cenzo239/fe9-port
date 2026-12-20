#include "m2c_prelude.h"

#pragma cplusplus on

struct Opt_802013C0 {
    u8 pad0[4];
    const char *label; /* 0x04 */
    u8 x8;             /* 0x08 */
    u8 flags;          /* 0x09 */
    u8 padA[2];
};

struct MsgWin_802013C0 {
    u32 x0;
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual s16 GetW(); /* 0x50 */
    virtual s16 GetH(); /* 0x54 */
    s16 x;              /* 0x08 */
    s16 y;              /* 0x0A */
    s16 w;              /* 0x0C */
    s16 h;              /* 0x0E */
    u8 pad10[0x10];
    const char *msg;    /* 0x20 */
    s8 x24;             /* 0x24 */
    u8 pad25[0xB];
};

struct Proc_802013C0 {
    u8 pad0[0x62];
    s8 x62;
    s8 x63;
};

extern "C" {
s32 OSGetEuRgb60Mode(void);
Proc_802013C0 *fn_80024398(MsgWin_802013C0 *, s32, s32);
void *fn_800C42D8(u32 size);
void fn_8013CE10(Opt_802013C0 *);
void fn_8013CE7C(Opt_802013C0 *);
void fn_8013CED0(MsgWin_802013C0 *, void *);
extern u8 lbl_8029B798[0xC];
extern void *lbl_8029B864[];
extern Opt_802013C0 lbl_80339348;
extern Opt_802013C0 lbl_80339354;
extern s8 lbl_8036844C;
extern s8 lbl_8036844D;
}

#define S_YES "MESS_EURGB60HZ_YES"
#define S_NO  "MESS_EURGB60HZ_NO"
#define S_ASK "MESS_EURGB60HZ_ASK"

static void StringPool_802820B8(const char **p) {
    *p = "-\000C\000B\000A\000EuRgb60HzProc\000EuRgb60HzMessageProc\000MESS_EURGB60HZ_60HZ\000MESS_EURGB60HZ_50HZ\000window/eurgb60hz.tpl\000Mess/videomode.m\000LOGO";
    *p = S_YES;
    *p = S_NO;
    *p = S_ASK;
}

extern "C" void fn_802013C0(s32 arg0) {
    MsgWin_802013C0 *win;
    Proc_802013C0 *proc;
    s8 pal;

    if (lbl_8036844C == 0) {
        fn_8013CE7C(&lbl_80339348);
        lbl_8036844C = 1;
    }
    if (lbl_8036844D == 0) {
        fn_8013CE10(&lbl_80339354);
        lbl_8036844D = 1;
    }
    lbl_80339348.label = S_YES;
    lbl_80339348.x8 = 1;
    lbl_80339348.flags |= 1;
    lbl_80339354.label = S_NO;
    lbl_80339354.x8 = 1;
    lbl_80339354.flags |= 1;
    win = (MsgWin_802013C0 *)fn_800C42D8(sizeof(MsgWin_802013C0));
    if (win != NULL) {
        fn_8013CED0(win, lbl_8029B798);
        *(void ***)((u8 *)win + 4) = lbl_8029B864;
        win->w = 0x1C0;
        win->h = 0xAC;
        win->x = (0x260 - win->GetW()) >> 1;
        win->y = 0x1A8 - win->GetH();
        win->x24 = 1;
    }
    win->msg = S_ASK;
    proc = fn_80024398(win, arg0, 0);
    pal = OSGetEuRgb60Mode() == 0;
    proc->x62 = pal;
    proc->x63 = pal;
}
#pragma cplusplus reset
