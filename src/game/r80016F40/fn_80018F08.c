#include "m2c_prelude.h"
#pragma cplusplus on

/* fn_80018F08: resets the three game cameras (lbl_802CA2C8[0..2]) and the shot
 * camera lbl_802CA434 (statics of this unit, addressed off one base), then
 * makes camera 0 current. */

/* C++ for the virtual GetFov call (vptr at 0x74, slot 2) */
class Camera {
public:
    void *focus;
    f32 x4;
    f32 x8;
    f32 xc;
    f32 x10;
    f32 x14;
    f32 x18;
    s32 x1c;
    s32 mode;
    u8 x24;
    u8 pad25[3];
    f32 x28;
    u8 pad2C[8];
    f32 x34;
    u8 pad38[8];
    f32 target2[3];  /* 0x40 */
    f32 target[3];   /* 0x4C */
    f32 x58[6];
    f32 x70;
    /* vptr at 0x74 */
    virtual void v0();
    virtual void v1();
    virtual f32 GetFov(s32 mode, f32 t);
};

/* storage of a camera (the statics are plain .bss) */
typedef struct CameraMem {
    u8 pad[0x78];
} CameraMem;

typedef struct ShotCamera {
    CameraMem base;
    u8 x78[4];
} ShotCamera;

extern "C" {
void *fn_80068548(void);
extern u8 lbl_803671C0;
extern u8 lbl_803671C1;
extern Camera *lbl_803671C4;
extern u8 lbl_803671C8;
extern const f32 lbl_80368C88;
extern const f32 lbl_80368C8C;
extern const f32 lbl_80368CA0;
extern const f32 lbl_80368CC8;
}

typedef struct Camera2 {
    CameraMem c;
    u8 x78[4]; /* unknown, ends lbl_802CA2C8 */
} Camera2;

/* lbl_802CA2C8 (three cameras + 4 bytes) and lbl_802CA434 (the shot camera)
 * are .bss statics of the camera unit, defined as separate objects so that
 * MWCC addresses them off one pooled base (see fn_80018E0C) */
static CameraMem lbl_802CA2C8;  /* camera 0 */
#if TARGET_PC /* cameras 1 and 2 lie inside the object lbl_802CA2C8 (no symbols of their own; the host defines
   the block in C, text_80019558.c, whose constructor sets the vptrs): the game's copies, not TU-private ones */
#define lbl_802CA340 (*(CameraMem *)((u8 *)&lbl_802CA2C8 + 0x78))
#define lbl_802CA3B8 (*(Camera2 *)((u8 *)&lbl_802CA2C8 + 0xF0))
#else
static CameraMem lbl_802CA340;  /* camera 1 */
static Camera2 lbl_802CA3B8; /* camera 2 */
#endif
static ShotCamera lbl_802CA434;

#if TARGET_PC
/* Host: the MWCC layout by offset (clang puts its own vptr first and widens `focus`); GetFov through
   the GameCube vtable at +0x74 (slot 2 = +0x10) */
static inline void ResetCamera(Camera *c_) {
    u8 *c = (u8 *)c_;
    f32 f;
    int k;
    *(s32 *)(c + 0x20) = 0;
    *(u32 *)(c + 0x0) = fe9_c32(fn_80068548());
    *(f32 *)(c + 0x10) = lbl_80368C88; *(f32 *)(c + 0x4) = lbl_80368C88;
    *(f32 *)(c + 0x14) = lbl_80368CC8; *(f32 *)(c + 0x8) = lbl_80368CC8;
    f = fe9_vcall<f32>(c, 0x74, 0x10, *(s32 *)(c + 0x20), (f32)lbl_80368C88);
    *(f32 *)(c + 0x18) = f; *(f32 *)(c + 0xC) = f;
    c[0x24] = 1;
    lbl_803671C0 = 0;
    lbl_803671C1 = 0;
    for (k = 0; k < 3; k++) { *(f32 *)(c + 0x40 + 4 * k) = lbl_80368C88; *(f32 *)(c + 0x4C + 4 * k) = lbl_80368C88; }
    *(f32 *)(c + 0x28) = lbl_80368CA0;
    *(f32 *)(c + 0x34) = lbl_80368CA0;
    for (k = 0; k < 6; k++) *(f32 *)(c + 0x58 + 4 * k) = lbl_80368C88;
    *(s32 *)(c + 0x1C) = 0;
    *(f32 *)(c + 0x70) = lbl_80368C8C;
}
#else
static inline void ResetCamera(Camera *c) {
    f32 f;

    c->mode = 0;
    c->focus = fn_80068548();
    c->x4 = c->x10 = lbl_80368C88;
    c->x8 = c->x14 = lbl_80368CC8;
    f = c->GetFov(c->mode, lbl_80368C88);
    c->xc = c->x18 = f;
    c->x24 = 1;
    lbl_803671C0 = 0;
    lbl_803671C1 = 0;
    c->target2[0] = lbl_80368C88;
    c->target[0] = lbl_80368C88;
    c->target2[1] = lbl_80368C88;
    c->target[1] = lbl_80368C88;
    c->target2[2] = lbl_80368C88;
    c->target[2] = lbl_80368C88;
    c->x28 = lbl_80368CA0;
    c->x34 = lbl_80368CA0;
    c->x58[0] = lbl_80368C88;
    c->x58[1] = lbl_80368C88;
    c->x58[2] = lbl_80368C88;
    c->x58[3] = lbl_80368C88;
    c->x58[4] = lbl_80368C88;
    c->x58[5] = lbl_80368C88;
    c->x1c = 0;
    c->x70 = lbl_80368C8C;
}
#endif

extern "C" void fn_80018F08(void) {
    ResetCamera((Camera *)&lbl_802CA2C8);
    ResetCamera((Camera *)&lbl_802CA340);
    ResetCamera((Camera *)&lbl_802CA3B8.c);
    ResetCamera((Camera *)&lbl_802CA434.base);
    lbl_803671C8 = 0;
    lbl_803671C4 = (Camera *)&lbl_802CA2C8;
}
