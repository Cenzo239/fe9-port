#include "m2c_prelude.h"

struct Vec {
    f32 x, y, z;
};
typedef f32 Mtx[3][4];

extern "C" {
void PSMTXConcat(Mtx, Mtx, Mtx);
void PSMTXMultVec(Mtx, Vec *, Vec *);
void PSMTXRotRad(Mtx, char, f32);
u8 *fn_80040844(void);
f32 fn_80059F64(f32, f32, f32, f32);
void fn_8006785C(s32, void *, void *);
void fn_80067FE8(Vec *, Vec *, Vec *);
extern u8 fn_800193D8[0x180];
extern u8 lbl_802CA518[0x24ef0];
extern u8 lbl_8036728B;
}

struct CamData_80018B24 {
    u8 pad0[0xD4];
    Vec pos;      // 0xD4
    Vec target;   // 0xE0
    Vec up;       // 0xEC
    f32 dist;     // 0xF8
    f32 rotZ;     // 0xFC
    f32 rotX;     // 0x100
};

struct CamCtrlBase_80018B24 {
    CamData_80018B24 *cam; // 0x00
    u8 pad4[0xC];
    f32 rotZ;     // 0x10
    f32 rotX;     // 0x14
    f32 dist;     // 0x18
    u8 pad1C[0x24];
    Vec f40;      // 0x40
    u8 pad4C[0xC];
    Vec f58;      // 0x58
    f32 offX;     // 0x64
    f32 offY;     // 0x68
    u8 pad6C[8];
};

struct CamCtrl_80018B24 : CamCtrlBase_80018B24 {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
};

extern "C" CamCtrl_80018B24 *lbl_803671C4;

extern "C" void fn_80018B24(void) {
    lbl_803671C4->v14();
    CamCtrl_80018B24 *ctrl = lbl_803671C4;
    if (lbl_8036728B & 1) {
        ctrl->offX = 0.0f;
        ctrl->offY = 0.0f;
    } else {
        f32 s;
        f32 halfW;
        f32 halfH;
        halfH = 0.5f * (f32)*(s32 *)(lbl_802CA518 + 4);
        halfW = 0.5f * (f32)*(s32 *)(lbl_802CA518 + 0);
        s = fn_80059F64(0.0f, 2.0f, 16.0f, ctrl->dist - 14.0f);
        if (s < 0.0f) s = 0.0f;
        if (s > 2.0f) s = 2.0f;
        ctrl->offX = -fn_80059F64(0.0f, s, halfW, ctrl->f40.x - halfW);
        ctrl->offY = -fn_80059F64(0.0f, s, halfH, ctrl->f40.y - halfH);
    }
    ctrl->cam->dist = ctrl->dist;
    ctrl->cam->rotZ = ctrl->rotZ;
    ctrl->cam->rotX = ctrl->rotX;
    ctrl->cam->target.x = ctrl->offX + (ctrl->f40.x + ctrl->f58.x);
    ctrl->cam->target.y = ctrl->offY + (ctrl->f40.y + ctrl->f58.y);
    u8 *p = *(u8 **)(fn_80040844() + 0x30);
    ctrl->cam->target.z = (ctrl->f40.z + ctrl->f58.z) - *(f32 *)(p + 0x48);
    ctrl->cam->up.x = 0.0f;
    ctrl->cam->up.y = -1.0f;
    ctrl->cam->up.z = 0.0f;
    ctrl->cam->pos.x = 0.0f;
    ctrl->cam->pos.y = 0.0f;
    ctrl->cam->pos.z = -ctrl->cam->dist;
    Mtx mZ, mX;
    PSMTXRotRad(mX, 'X', 0.017453292f * ctrl->cam->rotX);
    PSMTXRotRad(mZ, 'Z', 0.017453292f * ctrl->cam->rotZ);
    PSMTXConcat(mZ, mX, mZ);
    PSMTXMultVec(mZ, &ctrl->cam->pos, &ctrl->cam->pos);
    PSMTXMultVec(mZ, &ctrl->cam->up, &ctrl->cam->up);
    ctrl->cam->pos.x += ctrl->cam->target.x;
    ctrl->cam->pos.y += ctrl->cam->target.y;
    ctrl->cam->pos.z += ctrl->cam->target.z;
    fn_80067FE8(&ctrl->cam->pos, &ctrl->cam->up, &ctrl->cam->target);
    fn_8006785C(0, fn_800193D8, ctrl);
}
