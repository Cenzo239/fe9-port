#include "m2c_prelude.h"

typedef struct Seq { u16 x0, x2, x4, x6; void *x8; struct Seq *next; } Seq;
typedef struct { s32 h; s32 x4; Seq *seq; s32 xc; } Slot;
typedef struct { u8 pad[0xec]; Seq *list; Slot *slots; } SoundSys;
extern SoundSys lbl_80317338;
extern s16 lbl_80366E38;
extern s16 lbl_80367808;
u8 fn_8024B370(s32);
void fn_8024B3A0(s32);
void fn_8024B518(s32, u8, s32, u8);
void fn_800B22D8(void) {
    Slot *sl;
    s32 i;
    s32 j;
    lbl_80367808 += lbl_80366E38;
    if (lbl_80366E38 > 0) {
        if (lbl_80367808 > 0x319c) {
            lbl_80366E38 = -lbl_80366E38;
            lbl_80367808 = 0x319c;
        }
    } else {
        if (lbl_80367808 < -0x3200) {
            lbl_80366E38 = -lbl_80366E38;
            lbl_80367808 = -0x3200;
        }
    }
    sl = lbl_80317338.slots;
    for (i = 0; i < 8; i++, sl++) {
        if (sl->seq != 0 && (u32)sl->h != 0xFFFFFFFF) {
            if (lbl_80367808 >= 0) {
                for (j = 0; j < 0x10; j++) {
                    fn_8024B518(sl->h, j, 0x7f, lbl_80367808 / 200);
                    fn_8024B518(sl->h, j, 0x7e, 0);
                }
            } else {
                for (j = 0; j < 0x10; j++) {
                    fn_8024B518(sl->h, j, 0x7f, 0);
                    fn_8024B518(sl->h, j, 0x7e, -lbl_80367808 / 200);
                }
            }
            if (fn_8024B370(sl->h) != 1) {
                sl->seq->x0 |= 2;
                fn_8024B3A0(sl->h);
                sl->h = -1;
            }
        }
    }
}
