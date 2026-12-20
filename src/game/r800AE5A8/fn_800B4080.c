#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (hand, written from asm): fn_800B4080. Not built; check_regs class renamed (saved registers permuted). */

void fn_800AF0B4(void);
void fn_800B22D8(void);
void fn_8024B714(s32);
s32 fn_8024B7DC(s32);

typedef struct Snd {
    u8 pad[0xf4];
    u8 *tbl;
    u8 pad2[0x26e0 - 0xf8];
} Snd;
extern Snd lbl_80317338;

static inline void StopIdx(s32 i) {
    u8 *e = lbl_80317338.tbl + i * 0x14;
    if (*(u16 *)e != 0) {
        fn_8024B714(*(s32 *)(e + 0xc));
        *(u16 *)e = 0;
    }
}

static inline void Tick(s32 z) {
    s32 i;
    u8 *e = lbl_80317338.tbl;
    for (i = z; i < 0x28; i++, e += 0x14) {
        if (*(u16 *)e != 0) {
            e[9]++;
            if ((u32)fn_8024B7DC(*(s32 *)(lbl_80317338.tbl + i * 0x14 + 0xc)) == 0xFFFFFFFF) StopIdx(i);
        }
    }
}

void fn_800B4080(void) {
    fn_800B22D8();
    Tick(0);
    fn_800AF0B4();
}
#pragma use_lmw_stmw reset
