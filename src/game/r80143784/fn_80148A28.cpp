#include "m2c_prelude.h"

extern "C" {
s32 fn_8014953C(void *);
extern u8 lbl_80367AEA;
extern u8 lbl_80367AEB;
}

struct OpsBase_80148A28 {
    u8 pad[0x18];
};

struct OpsObj_80148A28 : OpsBase_80148A28 {
    virtual void v08(u8, u8, u8, u16);
    virtual void v0C();
};

struct Base_80148A28 {
    u32 pad0;
    u32 pad4;
};

struct VBase_80148A28 : Base_80148A28 {
    virtual u8 v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50();
    virtual u8 v54();
};

struct Obj_80148A28 : VBase_80148A28 {
    u8 flags;      // 0x0C
    u8 vol;        // 0x0D
    u8 f0E;        // 0x0E
    u8 f0F;        // 0x0F
    u8 f10;        // 0x10
    u8 delay;      // 0x11
    s16 f12;       // 0x12
    u8 pad14[2];   // 0x14
    u8 curVol;     // 0x16
    u8 prevVol;    // 0x17
    u32 pad18;     // 0x18
    u8 pad1C[0xC]; // 0x1C
    u8 startVol;   // 0x28
    u8 endVol;     // 0x29
    u8 pad2A[2];   // 0x2A
    u16 frame;     // 0x2C
    u16 total;     // 0x2E
};

extern "C" void fn_80148A28(Obj_80148A28 *arg0) {
    s32 distVol = 100;
    if (arg0->flags & 1) {
        if (arg0->delay == 0) {
            if (arg0->flags & 2) {
                distVol = fn_8014953C(arg0);
            }
            if (arg0->frame <= arg0->total) {
                arg0->curVol = (u8)((f32)arg0->startVol + ((f32)arg0->frame * ((f32)arg0->endVol - (f32)arg0->startVol)) / (f32)arg0->total);
                arg0->frame++;
                if (arg0->frame > arg0->total && (arg0->flags & 4)) {
                    arg0->v14();
                    arg0->flags &= ~4;
                }
                if (arg0->frame > arg0->total && (arg0->flags & 8)) {
                    arg0->v10();
                    arg0->flags &= ~8;
                }
            }
            if (arg0->curVol != arg0->prevVol || lbl_80367AEA != lbl_80367AEB || (arg0->flags & 2)) {
                u8 master = (lbl_80367AEA * distVol) / 100;
                arg0->vol = (master * (arg0->curVol * arg0->v54())) / 10000;
                arg0->prevVol = arg0->curVol;
            }
            ((OpsObj_80148A28 *)arg0)->v0C();
            bool alive = false;
            if ((arg0->flags & 1) && arg0->v08() != 0) {
                alive = true;
            }
            if (!alive) {
                arg0->flags &= ~1;
            }
        } else {
            arg0->delay--;
            if (arg0->delay == 0) {
                if (arg0->flags & 2) {
                    distVol = fn_8014953C(arg0);
                }
                u8 master = (lbl_80367AEA * distVol) / 100;
                arg0->vol = (master * (arg0->curVol * arg0->v54())) / 10000;
                ((OpsObj_80148A28 *)arg0)->v08(arg0->vol, arg0->f0E, arg0->f10, arg0->f12);
                ((OpsObj_80148A28 *)arg0)->v0C();
            }
        }
    }
}
