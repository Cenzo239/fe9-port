#include "m2c_prelude.h"

extern char lbl_8026EC50[];
extern void *lbl_80367820;
extern u8 lbl_80319BA8[];
extern u8 lbl_80319EC0[];
void *MemAlloc(s32, const char *, s32);
void *memset(void *, s32, u32);
s32 OSCreateThread(void *, void *(*)(void *), void *, void *, u32, s32, u16);
s32 OSResumeThread(void *);
void OSReport(const char *, ...);
void *fn_800B50E4(void *);
void fn_800B503C(void) {
    lbl_80367820 = MemAlloc(0x9800, lbl_8026EC50 + 0x3a, 0);
    memset(lbl_80367820, 0, 0x9800);
    if (!OSCreateThread(lbl_80319BA8, fn_800B50E4, 0, lbl_80319EC0 + 0x4000, 0x4000, 16, 1)) {
        OSReport(lbl_8026EC50 + 0x3b);
        while (1) {}
    }
    OSResumeThread(lbl_80319BA8);
}
