#include "m2c_prelude.h"

/* Sound/effect channels: two tables of 0x30-byte objects with the vtable at 8.
   fn_80147EBC/fn_80147FA8/fn_801480D8 fade the four entries of lbl_8032FF08,
   fn_801478D0 the ten entries of lbl_8032FFC8 (same layout). */
struct B0_80147EBC { s32 x0, x4; };
struct Chan_80147EBC : B0_80147EBC {
    virtual void v0();
    virtual void v1();
    virtual void Stop();          /* 0x10 */
    virtual void Pause();         /* 0x14 */
    virtual void Resume();        /* 0x18 */
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual u8 IsPaused();        /* 0x6c */
    u8 flags;                     /* 0xc */
    u8 padd[9];
    u8 x16;
    u8 pad17[0x11];
    u8 x28;
    u8 x29;
    u8 x2a;
    u8 pad2b;
    s16 x2c;
    s16 x2e;
};
extern Chan_80147EBC lbl_8032FF08[4];
extern Chan_80147EBC lbl_8032FFC8[10];
extern f32 lbl_8036A7A0;

/* Resume paused channels with a fade of t milliseconds. */
extern "C" void fn_80147EBC(s32 t) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Chan_80147EBC *c = &lbl_8032FF08[i];
        if ((c->flags & 1) && c->IsPaused()) {
            s16 n = (s32)((s32)(s16)t / lbl_8036A7A0);
            if (n <= 0) n = 1;
            c->Resume();
            c->x28 = 0;
            c->x29 = c->x2a;
            c->x2e = n;
            c->x2c = 0;
        }
    }
}

/* Pause playing channels, at once (t <= 0) or with a fade of t milliseconds. */
extern "C" void fn_80147FA8(s32 t) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Chan_80147EBC *c = &lbl_8032FF08[i];
        if ((c->flags & 1) && !c->IsPaused()) {
            if ((s16)t <= 0) {
                if (!(c->flags & 4)) c->x2a = c->x16;
                c->Pause();
            } else if (!(c->flags & 4)) {
                s16 n = (s32)((s32)(s16)t / lbl_8036A7A0);
                if (n <= 0) n = 1;
                c->x2a = c->x16;
                c->x28 = c->x16;
                c->x29 = 0;
                c->x2e = n;
                c->x2c = 0;
                c->flags |= 4;
            }
        }
    }
}

/* Stop channels, at once (t <= 0) or after a fade of t milliseconds. */
extern "C" void fn_801480D8(s32 t) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Chan_80147EBC *c = &lbl_8032FF08[i];
        if (c->flags & 1) {
            if ((s16)t <= 0) {
                c->Stop();
            } else if (!(c->flags & 8)) {
                s16 n = (s32)((s32)(s16)t / lbl_8036A7A0);
                if (n <= 0) n = 1;
                c->x28 = c->x16;
                c->x29 = 0;
                c->x2e = n;
                c->x2c = 0;
                c->flags |= 8;
            }
        }
    }
}
