#include "m2c_prelude.h"

typedef struct { s32 h; u32 vol; u8 pad[8]; } E10;
typedef struct { u8 pad[0xf0]; E10 *tbl0; u8 pad2[0x38]; u16 x12c; } SoundSys3;
extern SoundSys3 lbl_80317338;
u8 fn_8024B370(s32);
void fn_8024B4B0(u8, s32, s32, s32);
void fn_800B24D8(s32 i, s32 vol) {
    E10 *e = &lbl_80317338.tbl0[i];
    if (fn_8024B370(e->h)) {
        if ((u8)vol > 0x7f) vol = 0x7f;
        e->vol = (u8)vol;
        fn_8024B4B0(e->vol, 0, e->h, 0);
        if (lbl_80317338.x12c) fn_8024B4B0(0, 0, e->h, 0);
    }
}
