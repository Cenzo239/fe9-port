/* wip draft (hand, written from asm): fn_800B7A80. Not built; compiles with cflags_game and matches (97/97) with the body in an always_inline static inline (that keeps the first fader address in r30 instead of copying it). */
#include "m2c_prelude.h"

extern "C" {
void fn_801457B4(void);
void fn_80146AF0(void);
void fn_8014876C(void *, s32, s32);
void fn_801487D0(void *, s32);
void fn_80148980(void *, s32);
}

struct Fader {
    s32 x0;
    s32 x4;
    virtual u8 isBusy();
    u8 xC;
    u8 pad[0x30 - 0xD];
    bool busy() {
        bool r = false;
        if ((xC & 1) && isBusy()) {
            r = true;
        }
        return r;
    }
};

extern Fader lbl_8032FF08[4];

#pragma push
#pragma always_inline on
extern "C" {
static inline s32 Body_fn_800B7A80(void)
{
    Fader *f;
    fn_801457B4();
    f = &lbl_8032FF08[0];
    if (f->busy()) {
        fn_801487D0(f, 0xC8);
    }
    fn_80146AF0();
    fn_8014876C(f, 0x64, 0xC8);
    f = &lbl_8032FF08[1];
    if (f->busy()) {
        fn_80148980(f, 0xC8);
    }
    f = &lbl_8032FF08[2];
    if (f->busy()) {
        fn_80148980(f, 0xC8);
    }
    f = &lbl_8032FF08[3];
    if (f->busy()) {
        fn_80148980(f, 0xC8);
    }
    return 1;
}
}
extern "C" s32 fn_800B7A80(void) { return Body_fn_800B7A80(); }
#pragma always_inline reset
#pragma pop
