#include "m2c_prelude.h"

extern "C" {
void fn_8013ED84(s32, s16);
void fn_801475FC(const char *, s32);
extern char lbl_8027E0F8[];
extern s32 lbl_80367110;
struct Pad_801D1CAC {
    s32 pad0;
    s32 held;
    s32 prev;
    s32 repeat;
};
extern Pad_801D1CAC *lbl_80367240;
}

struct Obj_801D1CAC {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual s16 v38();
    u8 pad4[0x44];
    s32 f48;
    u8 pad4C[2];
    s16 cur;       // 0x4E
    u8 pad50[4];
    s16 scroll;    // 0x54
    s16 step;      // 0x56
    u8 pad58[4];
    f32 f5C;       // 0x5C
    u8 pad60[0xC];
    s32 count;     // 0x6C
    u8 pad70[0x15];
    s8 f85;        // 0x85
    u8 pad86[8];
    s16 f8E;       // 0x8E
    u8 pad90[0x1D];
    s8 fAD;        // 0xAD
    u8 padAE[8];
    s16 fB6;       // 0xB6
    s32 getCur() { return cur; }
};

static inline bool isBlocked_801D1CAC() {
    return (lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20);
}

extern "C" void fn_801D1CAC(Obj_801D1CAC *arg0) {
    s16 vis = arg0->v38();
    s16 count = arg0->count;
    if (vis > count) {
        vis = count;
    }
    s16 oldCur = arg0->getCur();
    if (!isBlocked_801D1CAC()) {
        s16 cur = *(volatile s16 *)&arg0->cur;
        s32 rep = lbl_80367240->repeat;
        s32 trig = lbl_80367240->held & (lbl_80367240->prev ^ lbl_80367240->held);
        if ((s16)arg0->f5C == 0) {
            if (rep & 0x08000008) {
                if (oldCur == 0) {
                    if (rep == trig) {
                        s32 last = count - 1;
                        s32 diff = count - vis;
                        arg0->cur = cur + last;
                        arg0->scroll = (diff > 0) ? diff : 0;
                        if (arg0->cur > last) {
                            arg0->cur = last;
                        }
                    }
                } else {
                    arg0->cur = cur - 1;
                    if (arg0->cur > 0 && arg0->cur - arg0->scroll == 0) {
                        arg0->scroll--;
                        arg0->f5C = (f32)-arg0->step;
                    }
                }
                if (cur != arg0->cur) {
                    arg0->f8E = 1;
                    arg0->f85 = 1;
                }
            } else if (rep & 0x04000004) {
                if (oldCur == count - 1) {
                    if (rep == trig) {
                        arg0->cur = cur - (count - 1);
                        arg0->scroll = 0;
                    }
                } else {
                    arg0->cur = cur + 1;
                    if (arg0->cur > count - 1) {
                        arg0->cur = count - 1;
                    }
                    if (arg0->cur < count - 1 && vis - 1 == arg0->cur - arg0->scroll) {
                        arg0->scroll++;
                        arg0->f5C = (f32)arg0->step;
                    }
                }
                if (cur != arg0->cur) {
                    arg0->fB6 = 1;
                    arg0->fAD = 1;
                }
            }
        }
        if (cur != arg0->cur) {
            fn_801475FC(lbl_8027E0F8 + 8, 0x64);
        }
    }
    fn_8013ED84(arg0->f48, (s16)((s16)arg0->scroll * arg0->step - (s32)arg0->f5C));
}
