#include "m2c_prelude.h"

typedef struct { u16 flags; u16 x2; u8 pad[0x28]; u32 x2c; u8 x30[0x28]; void *x58; u8 pad2[4]; s32 x60; s32 x64; u8 pad3[0xc]; s32 x74; u8 pad4[0x13c - 0x78]; } Ch;
typedef struct { u8 pad[0xf8]; Ch *ch; u8 pad2[0x38]; s32 x134[4]; } SoundSys;
extern SoundSys lbl_80317338;
extern u32 lbl_80367818;
void DCFlushRange(void *, u32);
void ARQPostRequest(void *, u32, s32, s32, void *, s32, u32, void *);
void fn_800B1368(void);
void fn_800B125C(s32 result, u32 req) {
    Ch *e = lbl_80317338.ch;
    s32 i;
    for (i = 0; i < 3; e++, i++) {
        if (e->flags != 0 && e->x2c + 0x40 == req) {
            if (result >= 0) {
                s32 addr;
                e->x60 += e->x74;
                addr = e->x64 + lbl_80317338.x134[e->x2];
                DCFlushRange(e->x58, 0x8000);
                ARQPostRequest(e->x30, (lbl_80367818++ << 16) | i, 0, 0, e->x58, addr, 0x8000, fn_800B1368);
                e->x64 += e->x74;
            }
            return;
        }
    }
}
