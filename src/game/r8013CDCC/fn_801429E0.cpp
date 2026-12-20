#include "m2c_prelude.h"

extern "C" {
void fn_8013ED84(s32, s16);
void fn_801475FC(const char *, s32);
extern char lbl_80276B3C[];
extern s32 lbl_80367110;
struct Pad_801429E0 {
    s32 pad0;
    s32 held;
    s32 prev;
    s32 repeat;
};
extern Pad_801429E0 *lbl_80367240;
}

struct Entry_801429E0 {
    s32 count;
    u8 pad[0x8];
};

struct Obj_801429E0 {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C();
    virtual s32 v30();
    u8 pad4[0x44];
    s32 f48;
    u8 pad4C[2];
    s16 f4E[11];
    s16 f64[14];
    s16 f80;
    u8 pad82[2];
    f32 f84;
    u8 pad88[8];
    Entry_801429E0 f90[1];
    s32 get80() { return f80; }
};

static inline bool isBlocked_801429E0() {
    return (lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20);
}

extern "C" void fn_801429E0(Obj_801429E0 *arg0) {
    s16 cur;
    s32 idx = arg0->v30();
    s16 count = *(s32 *)((u8 *)arg0 + 0x90 + idx * 0xC);
    s16 *pScroll = &arg0->f4E[idx];
    s16 *pCur = &arg0->f64[idx];
    if (count == 0) {
        *pScroll = 0;
        *pCur = 0;
        return;
    }
    s16 vis = arg0->get80();
    if (!isBlocked_801429E0()) {
        cur = *pCur;
        s32 held = lbl_80367240->held;
        s32 rep = lbl_80367240->repeat;
        s32 trig = held & (lbl_80367240->prev ^ held);
        if ((s16)arg0->f84 == 0) {
            if (rep & 0x08000008) {
                if (cur == 0) {
                    if (rep == trig) {
                        *pCur = count - 1;
                        *pScroll = (count > vis) ? (count - vis) : 0;
                    }
                } else {
                    *pCur = cur - 1;
                    if (*pCur > 0 && *pCur - *pScroll == 0) {
                        (*pScroll)--;
                        arg0->f84 = -32.0f;
                    }
                }
                if (cur != *pCur) {
                    fn_801475FC(lbl_80276B3C + 0x1D, 0x64);
                }
            } else if (rep & 0x04000004) {
                s32 last = count - 1;
                if (cur == last) {
                    if (rep == trig) {
                        *pCur = 0;
                        *pScroll = 0;
                    }
                } else {
                    *pCur = cur + 1;
                    if (*pCur < last && vis - 1 == *pCur - *pScroll) {
                        (*pScroll)++;
                        arg0->f84 = 32.0f;
                    }
                }
                if (cur != *pCur) {
                    fn_801475FC(lbl_80276B3C + 0x1D, 0x64);
                }
            }
        }
    }
    fn_8013ED84(arg0->f48, (s16)((*pScroll << 5) - (s32)arg0->f84));
}
