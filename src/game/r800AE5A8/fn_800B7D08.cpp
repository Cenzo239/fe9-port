#include "m2c_prelude.h"

struct Base0 { s32 x0; s32 x4; };
struct Snd : Base0 { virtual u8 IsPlaying(); u8 flags; u8 pad[0x30 - 0xd]; };
extern "C" {
extern Snd lbl_8032FF08[];
void fn_80148888(Snd *, s16);
void fn_80148980(Snd *, s16);
void fn_80146B00(void);
s32 fn_800B7D08(s32 a, s32 b) {
    u8 playing = 0;
    Snd *s = &lbl_8032FF08[(u8)a];
    if ((s->flags & 1) && s->IsPlaying()) playing = 1;
    if (playing) fn_80148888(s, b);
    if (a == 0) fn_80146B00();
    return 1;
}
s32 fn_800B7DB4(s32 a, s32 b) {
    u8 playing = 0;
    Snd *s = &lbl_8032FF08[(u8)a];
    if ((s->flags & 1) && s->IsPlaying()) playing = 1;
    if (playing) fn_80148980(s, b);
    if (a == 0) fn_80146B00();
    return 1;
}
}

/* in fn_800B7D08.cpp */
