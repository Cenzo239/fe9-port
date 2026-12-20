#include "m2c_prelude.h"

struct Vec {
    f32 x, y, z;
};

extern "C" {
void PSMTXMultVec(void *, Vec *, Vec *);
f32 PSVECMag(Vec *);
void PSVECSubtract(Vec *, Vec *, Vec *);
f32 fn_800067BC(s32, f32, f32, f32, f32);
u8 *fn_80068548(void);
extern u8 lbl_80366E90;
extern u8 lbl_80367AF6;
}

struct Base_8014953C {
    u32 pad0;
    u32 pad4;
};

struct VBase_8014953C : Base_8014953C {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58();
    virtual u16 v5C();
    virtual s32 v60();
};

struct Obj_8014953C : VBase_8014953C {
    u8 padC[2];
    s8 f0E;
    s8 f0F;
    s8 f10;
    u8 pad11[0xB];
    Vec f1C;
};

extern "C" s32 fn_8014953C(Obj_8014953C *arg0) {
    u8 *cam = fn_80068548();
    f32 scale = (f32)lbl_80366E90;
    if (scale <= 0.0f) {
        scale = 1.0f;
    }
    arg0->f10 = lbl_80367AF6 + arg0->v60();
    Vec diff, v1, v2;
    PSMTXMultVec(cam + 0xA4, &arg0->f1C, &v1);
    PSMTXMultVec(cam + 0xA4, (Vec *)(cam + 0xE0), &v2);
    PSVECSubtract(&v1, &v2, &diff);
    if (PSVECMag(&diff) == 0.0f) {
        arg0->f0E = 0x40;
        arg0->f0F = 0x40;
    } else {
        f32 denom = 10.0f * scale;
        f32 pan = (64.0f * diff.x) / denom;
        f32 span = (-64.0f * diff.y) / denom;
        if (pan < -64.0f) pan = -64.0f;
        if (pan > 63.0f) pan = 63.0f;
        if (span < -64.0f) span = -64.0f;
        if (span > 63.0f) span = 63.0f;
        arg0->f0E = (s8)(64.0f + pan);
        arg0->f0F = (s8)(64.0f + span);
    }
    PSVECSubtract(&arg0->f1C, (Vec *)(cam + 0xD4), &diff);
    f32 maxDist = scale * (f32)arg0->v5C();
    f32 dist = PSVECMag(&diff);
    if (dist > maxDist) {
        dist = maxDist;
    }
    return (s32)fn_800067BC(0, 100.0f, 0.0f, dist, maxDist);
}
