#include "m2c_prelude.h"

#pragma cplusplus on

struct Vec_80017840 {
    f32 x, y, z;
    Vec_80017840 &operator=(const Vec_80017840 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Cmd_80017840 {
    u8 type;        /* 0x00 */
    u8 pad1[3];
    s32 frames;     /* 0x04 */
    Vec_80017840 v; /* 0x08 */
};

struct Queue_80017840 {
    u8 pad0[0x40];
    Cmd_80017840 *cmds; /* 0x40 */
    u8 count;           /* 0x44 */
};

extern "C" {
Queue_80017840 *fn_8000C0C0(void *);
extern Vec_80017840 lbl_80268324;
extern u8 lbl_802841B0[0x2C];
}

static inline Vec_80017840 MakeVec(f32 x, f32 y, f32 z) {
    Vec_80017840 v = lbl_80268324;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

extern "C" void fn_80017840(s8 type, s32 ms, f32 x, f32 y, f32 z) {
    Queue_80017840 *q = fn_8000C0C0(lbl_802841B0);
    if (q != NULL) {
        q->cmds[q->count].type = type;
        q->cmds[q->count].frames = (s32)((f32)ms / 16.666666f);
        q->cmds[q->count].v = MakeVec(x, y, z);
        q->count++;
    }
}
#pragma cplusplus reset
