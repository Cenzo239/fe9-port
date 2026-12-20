#include "m2c_prelude.h"

typedef struct Unit { u8 pad[0x1c]; u8 x1c[0xb]; u8 x27; u8 pad1[0x160]; void *x188; u8 pad2[4]; u8 *x190; u8 pad3[0xc]; u32 x1a0; u8 pad4[0xdc]; } Unit;
extern Unit lbl_802B14E4[];
void fn_800152F8(s32, s32, s32, s32, s32, s32, s32, s32, u8 *);
void fn_8005F7B0(void *, u8);
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
void fn_800C10D4(u8 *self) {
    u8 buf[8];
    s32 i;
    *(s32 *)(self + 0x60) += 0x10;
    fn_800152F8(0, 1, 0, 0, 0, 0, 0, 0, buf);
    for (i = 1; i <= 0x9f; i++) {
        Unit *u = GetUnit(i);
        if (u->x188 != 0 && buf[u->x190[8]] != 0 && (u->x1a0 & 0x200)) {
            s32 a;
            if (u->x1a0 & 0x40) {
                a = 0xff - *(s32 *)(self + 0x60);
                if (a < 0) a = 0;
                if (u->x27 == 0) continue;
            } else {
                a = *(s32 *)(self + 0x60);
                if (a > 0xff) a = 0xff;
                if (u->x27 == 0xff) continue;
            }
            fn_8005F7B0(u->x1c, a);
        }
    }
}
