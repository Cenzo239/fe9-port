#include "m2c_prelude.h"

typedef struct Seq { u16 x0, x2, x4, x6; void *x8; struct Seq *next; } Seq;
typedef struct { s32 h; s32 x4; Seq *seq; s32 xc; } Slot;
typedef struct { u8 pad[0xec]; Seq *list; Slot *slots; } SoundSys;
extern SoundSys lbl_80317338;
u8 fn_8024B370(s32);
void fn_8024B3A0(s32);
s32 fn_80259584(u16, u16, void *, s32, s32);
void fn_8024B4B0(u8, s32, s32, s32);
void fn_8024B420(s32);
void fn_8024B458(s32, s32, s32);
static inline Seq *FindSeq(u32 id) { Seq *s = lbl_80317338.list; while (1) { if (s == 0) return 0; if (s->x2 == id) break; s = s->next; } return s; }
void fn_800B26B0(s32 i, u32 arg) {
    Slot *sl = &lbl_80317338.slots[i];
    Seq *s;
    if (fn_8024B370(sl->h) == 1) fn_8024B3A0(sl->h);
    sl->x4 = 0x7f;
    s = FindSeq(arg & 0xff);
    if (s != 0) {
        sl->seq = s;
        s->x4 = (arg >> 16) & 0xff;
        s->x6 = (arg >> 8) & 0xff;
        sl->xc = -1;
        sl->h = fn_80259584(s->x4, s->x6, s->x8, 0, 0);
        fn_8024B4B0(sl->x4, 0, sl->h, 0);
        fn_8024B420(sl->h);
        fn_8024B458(sl->h, sl->xc, 0);
    }
}
