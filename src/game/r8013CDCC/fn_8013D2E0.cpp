#include "m2c_prelude.h"

extern "C" {
struct Slot_8013D2E0 *fn_8000B908(u8);
void fn_801475FC(const char *, s32);
u8 fn_80166D8C(void *);
void fn_80166DD0(void *, void *, f32, f32);
void fn_80167190(void *, void *, f32, f32);
extern char lbl_80276908[];
extern u8 lbl_80330D68[0x128];
extern s32 lbl_80367110;
struct Pad_8013D2E0 {
    u32 pad0;
    u32 held;
    u32 prev;
    u32 repeat;
};
extern Pad_8013D2E0 *lbl_80367240;
}

struct Item_8013D2E0 {
    virtual void v08(); virtual void v0C();
    virtual void *v10();
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30();
    virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(void *, void *);
    virtual void v44(void *, void *);
    virtual void *v48(void *);
};

struct Slot_8013D2E0 {
    u8 pad0[0x30];
    s16 x;
    s16 y;
    Item_8013D2E0 *item;
};

struct WinBase_8013D2E0 {
    u32 pad0;
};

struct Win_8013D2E0 : WinBase_8013D2E0 {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88();
    virtual s16 v8C();
    virtual s16 v90();
};

struct Menu_8013D2E0 {
    u8 pad0[0x30];
    s16 x;
    s16 y;
    u8 pad34[0xC];
    u8 slots[0x20];
    s8 count;
    u8 pad61;
    s8 cur;
    s8 prev;
};

static inline u32 getRep_8013D2E0() {
    return lbl_80367240->repeat;
}

static inline u32 getTrig_8013D2E0() {
    return lbl_80367240->held & (lbl_80367240->prev ^ lbl_80367240->held);
}

static inline bool isBlocked_8013D2E0() {
    return (lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20);
}

extern "C" void fn_8013D2E0(Win_8013D2E0 *arg0, Menu_8013D2E0 *arg1) {
    s32 count = arg1->count;
#if TARGET_PC /* r4 (the menu) passes through to this virtual (asm: r4 untouched before the bctrl; the callee reads it), WIN64_ABI.md */
    s16 rows = fe9_vcall<s16>((void *)arg0, 0x4, 0x8C, (void *)arg1);
#else
    s16 rows = arg0->v8C();
#endif
    s16 cols = arg0->v90();
    s16 col;
    s16 row = arg1->cur / cols;
    col = arg1->cur % cols;
    if (!isBlocked_8013D2E0()) {
        u32 rep = getRep_8013D2E0();
        u32 trig = getTrig_8013D2E0();
        arg1->prev = *(volatile s8 *)&arg1->cur;
        if (cols > 1) {
            s16 rowLen = count - row * cols;
            if (rowLen > cols) {
                rowLen = cols;
            }
            if (rep & 0x01000001) {
                if (col > 0) {
                    arg1->cur--;
                } else if (rep == trig) {
                    arg1->cur += rowLen - 1;
                }
            } else if (rep & 0x02000002) {
                if (col < rowLen - 1) {
                    arg1->cur++;
                } else if (rep == trig) {
                    arg1->cur -= rowLen - 1;
                }
            }
        }
        if (rep & 0x08000008) {
            if (row == 0) {
                if (rep == trig) {
                    s32 last = count - 1;
                    arg1->cur += (rows - 1) * cols;
                    if (arg1->cur > last) {
                        arg1->cur = last;
                    }
                }
            } else {
                arg1->cur -= cols;
            }
        } else if (rep & 0x04000004) {
            if (row == rows - 1) {
                if (rep == trig) {
                    arg1->cur -= (rows - 1) * cols;
                }
            } else {
                s32 last = count - 1;
                arg1->cur += cols;
                if (arg1->cur > last) {
                    arg1->cur = last;
                }
            }
        }
        if (arg1->cur != arg1->prev) {
            Slot_8013D2E0 *oldSlot = fn_8000B908(arg1->slots[arg1->prev]);
            oldSlot->item->v44(arg1, oldSlot);
            Slot_8013D2E0 *newSlot = fn_8000B908(arg1->slots[arg1->cur]);
            newSlot->item->v40(arg1, newSlot);
            if (fn_80166D8C(lbl_80330D68) != 0) {
                Slot_8013D2E0 *sx = fn_8000B908(arg1->slots[arg1->cur]);
                f32 x = (f32)(arg1->x + sx->x);
                Slot_8013D2E0 *sy = fn_8000B908(arg1->slots[arg1->cur]);
                f32 y = (f32)(arg1->y + sy->y);
                void *found = fn_8000B908(arg1->slots[arg1->cur])->item->v10();
                if (found != NULL) {
                    fn_80167190(lbl_80330D68, found, x, y);
                } else {
                    Slot_8013D2E0 *s = fn_8000B908(arg1->slots[arg1->cur]);
                    fn_80166DD0(lbl_80330D68, s->item->v48(s), x, y);
                }
            }
            fn_801475FC(lbl_80276908 + 0x83, 0x64);
        }
    }
}
