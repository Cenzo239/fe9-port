#include "m2c_prelude.h"

/* fn_8011E12C: talk window update step. Runs the control-code interpreter (fn_8011E4B8) until it stops
 * (0 = end: delete the process, 2 = wait), waits for the window, then highlights the speaking portrait slot
 * and prints the next character (two bytes for a non-ASCII one). Returns 0 = end, 2 = wait, 3 = printed. */

typedef struct TalkSlot {
    u8 pad0[0x34];
    char **name;
    f32 x;
    f32 y;
    u8 pad40[3];
    s8 x43;
} TalkSlot;
typedef struct TalkWin {
    u8 pad0[0x68];
    u8 open;
} TalkWin;
typedef struct TalkUi {
    u8 pad0[0x30];
    u8 *text;
    u8 pad34[0x10];
    TalkWin *win;
    TalkSlot *slots[4];
    void *x58;
    u8 pad5C[2];
    s8 curSlot;
    u8 pad5F;
    u8 x60;
    u8 pad61;
    u8 x62;
    u8 pad63[2];
    s8 prevSlot;
    u8 pad66;
    u8 x67;
} TalkUi;
typedef struct TalkCounters {
    u16 x0;
    u16 steps;
} TalkCounters;

void fn_8000C188(void *);
u8 fn_80109B24(void *);
#if TARGET_PC /* the text cursor is a 32-bit slot (pp32 in the definition): TalkUi keeps the GameCube layout */
s32 fn_8011E4B8(TalkUi *o, void *text);
#else
s32 fn_8011E4B8(TalkUi *o, u8 **text);
#endif
void fn_80120DD4(void *, u8);
void fn_80120FE8(char *, s32, s32, void *);
void fn_80121D60(void *, const char *);
void fn_80122114(void *, u8);
void fn_801222A4(TalkWin *, void *);
void fn_801226D0(TalkWin *, void *);
u8 fn_801229C4(TalkWin *);
void fn_80122A2C(TalkWin *, u8);
extern u8 lbl_8032BDE8[];
extern TalkCounters lbl_80367A58;

static inline s8 FindSlot(TalkUi *o) {
    s32 want = o->curSlot;
    if (want < 0) return -1;
    if (o->slots[0] && o->slots[0]->x43 == want) return 0;
    if (o->slots[1] && o->slots[1]->x43 == want) return 1;
    if (o->slots[2] && o->slots[2]->x43 == want) return 2;
    if (o->slots[3] && o->slots[3]->x43 == want) return 3;
    return -1;
}

static inline TalkSlot *CurSlot(TalkUi *o) {
    s8 slot = FindSlot(o);
    return slot < 0 ? NULL : o->slots[slot];
}

static inline u8 SlotColor(TalkUi *o) {
    if (o->x58 && fn_80109B24(o->x58) && fn_80109B24(o->x58) != 0xFF) return fn_80109B24(o->x58);
    return 0xFF;
}

static inline void ColorSlots(TalkUi *o) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (o->slots[i]) {
            if (o->slots[i]->x43 == o->curSlot) fn_80120DD4(o->slots[i], SlotColor(o));
            else fn_80120DD4(o->slots[i], SlotColor(o) - 0x4d);
        }
    }
}

static inline void PutChar(TalkUi *o) {
    fn_80122114(lbl_8032BDE8, *o->text);
    fn_80122A2C(o->win, *o->text++);
}

s32 fn_8011E12C(TalkUi *o) {
    TalkSlot *s;
    s8 c;

retry:
    {
        u8 r;
        lbl_80367A58.steps++;
        r = fn_8011E4B8(o, &o->text);
        switch (r) {
        case 0:
            fn_8000C188(o);
            return 0;
        case 1:
            goto retry;
        case 2:
            return 2;
        case 3:
            break;
        }
    }
    if (fn_801229C4(o->win)) {
        fn_801226D0(o->win, o);
        return 2;
    }
    if (!o->win->open) {
        fn_801222A4(o->win, o);
        return 2;
    }
    s = CurSlot(o);
    if (s != NULL) {
        fn_80121D60(lbl_8032BDE8, *s->name);
        if (!o->x67) {
            o->x67 = 1;
            fn_80120FE8(*s->name, s->x, s->y, o);
            if (o->prevSlot != o->curSlot) {
                o->prevSlot = o->curSlot;
                ColorSlots(o);
            }
        }
    }
    c = *o->text;
    if (c >= 0x20 && c < 0x7F) {
        PutChar(o);
    } else {
        PutChar(o);
        PutChar(o);
    }
    o->x60 = o->x62;
    return 3;
}
