/* wip draft (hand, written from asm): fn_801CD5CC. Not built; check_regs class regs (register allocation only). */
#include "m2c_prelude.h"

extern "C" void fn_801475FC(void *, s32);
extern "C" u8 lbl_8027DE18[0x30];
extern "C" s16 lbl_80366EA8;
extern "C" s16 lbl_80366EAA;
extern "C" s32 lbl_80367110;
extern "C" s32 *lbl_80367240;

static inline const s16 &Min(const s16 &a, const s16 &b) { return (b < a) ? b : a; }

static inline u8 Busy() { u8 busy = 0; if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) busy = 1; return busy; }
static inline s16 Count(u8 *o) {
    u32 *p = (u32 *)(o + 0x3c);
    s16 n = 0;
    while (*p != 0) { n++; p++; }
    return n;
}

extern "C" void fn_801CD5CC(u8 *o) {
    if (Busy()) return;
    {
        s32 trg = lbl_80367240[1] & (lbl_80367240[2] ^ lbl_80367240[1]);
        s32 rep = lbl_80367240[3];
        if (rep & 0x11000041) {
            s16 n = Count(o);
            s32 m = Min(n, lbl_80366EA8);
            s16 old = *(s16 *)(o + 0x70);
            *(s16 *)(o + 0x70) = old - 1;
            if ((s16)(old - 1) < 0) *(s16 *)(o + 0x70) = (rep == trg) ? m : 0;
            if (old != *(s16 *)(o + 0x70)) fn_801475FC(lbl_8027DE18 + 8, 0x64);
        } else if (rep & 0x22000022) {
            s16 n = Count(o);
            s32 m = Min(n, lbl_80366EAA);
            s16 old = *(s16 *)(o + 0x70);
            *(s16 *)(o + 0x70) = old + 1;
            if ((u32)(s16)(old + 1) > (u32)m) *(s16 *)(o + 0x70) = (rep == trg) ? 0 : m;
            if (old != *(s16 *)(o + 0x70)) fn_801475FC(lbl_8027DE18 + 8, 0x64);
        }
    }
}
