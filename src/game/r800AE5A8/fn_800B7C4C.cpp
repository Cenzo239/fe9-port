#include "m2c_prelude.h"

struct Base0 { s32 x0; s32 x4; };
struct Snd : Base0 { virtual u8 IsPlaying(); u8 flags; u8 pad[0x30 - 0xd]; };
extern "C" {
extern Snd lbl_8032FF08[];
void fn_801487D0(Snd *, s16);
void fn_8014876C(Snd *, s32, s16);
void fn_80146AF0(void);
s32 fn_800B7C4C(s32 a, s32 b) {
    u8 playing = 0;
    Snd *s = &lbl_8032FF08[(u8)a];
    if ((s->flags & 1) && s->IsPlaying()) playing = 1;
    if (playing) fn_801487D0(s, b);
    if (a == 0) {
        fn_80146AF0();
        fn_8014876C(s, 100, b);
    }
    return 1;
}
}
