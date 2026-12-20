#include "m2c_prelude.h"

/* fn_801DC454: opens the message window (x330 of the menu state) for a task and,
   for a titled message (x3C == 1), shows entry x40 of the entry table (x51A) at the
   window's first (x14 == 0) or second anchor, 40 pixels lower when the window has
   flag 4. */

typedef struct MsgWindow_801DC454 {
    s16 flags;          /* 0x00 */
    u8 pad2[0xc];
    s16 x0e;            /* 0x0E */
    s16 x10;            /* 0x10 */
    s16 x12;            /* 0x12 */
    s16 x14;            /* 0x14 */
} MsgWindow_801DC454;

typedef struct Entry_801DC454 {
    s16 flags;          /* 0x00 */
    s16 x2;             /* 0x02 */
    u8 pad4[4];
    s16 x8;             /* 0x08 */
    s16 xa;             /* 0x0A */
    u8 padc[8];
} Entry_801DC454;

typedef struct State_801DC454 {
    u8 pad0[0x14];
    s8 x14;                        /* 0x14 */
    u8 pad15[0x330 - 0x15];
    MsgWindow_801DC454 win;        /* 0x330 */
    u8 pad346[0x51a - 0x346];
    Entry_801DC454 entries[1];     /* 0x51A */
} State_801DC454;

typedef struct Task_801DC454 {
    u8 pad0[0x30];
    State_801DC454 *state;  /* 0x30 */
    void *msg;              /* 0x34 */
    u8 pad38[4];
    u8 withTitle;           /* 0x3C */
    u8 pad3d[3];
    s32 entry;              /* 0x40 */
    u8 withButtons;         /* 0x44 */
} Task_801DC454;

void fn_801DDBA8(void *w, void *msg, u8 withTitle, u8 withButtons, s16 type);

static inline void ShowEntry(Entry_801DC454 *e, s16 x, s16 y) {
    e->flags |= 1;
    e->flags &= ~2;
    e->flags &= ~4;
    e->x2 = 100;
    e->x8 = x;
    e->xa = y;
}

static inline s32 IsTall(MsgWindow_801DC454 *w) {
    return (w->flags >> 2) & 1;
}

void fn_801DC454(Task_801DC454 *t) {
    State_801DC454 *st = t->state;
    MsgWindow_801DC454 *w = &st->win;
    s16 dy;

    fn_801DDBA8(w, t->msg, t->withTitle, t->withButtons, 0);
    if (t->withTitle == 1) {
        dy = (IsTall(w) == 1) ? 0x28 : 0;
        if (st->x14 == 0) {
            ShowEntry(&st->entries[t->entry], w->x0e, w->x10 + dy);
        } else {
            ShowEntry(&st->entries[t->entry], w->x12, w->x14 + dy);
        }
    }
}
