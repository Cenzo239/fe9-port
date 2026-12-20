#include "m2c_prelude.h"

void GXSetProjection(void *, s32);
void GXSetScissor(u32, u32, u32, u32);
void GXSetViewport(f32, f32, f32, f32, f32, f32);
void fn_800661A8(void *);

typedef struct Cam {
    u16 flags;
    u8 x2;
    u8 count;
    f32 vp[6];
    u16 sc[4];
    u8 proj[0x118 - 0x24];
    s16 x118;
    s32 t[5][5];
} Cam;

extern Cam *lbl_803672F8;

static inline Cam *Cur(Cam *c) {
    if (c == NULL) c = lbl_803672F8;
    return c;
}

static inline void Apply(Cam *c) {
    if (c != NULL) {
        GXSetScissor(c->sc[0], c->sc[1], c->sc[2], c->sc[3]);
        GXSetViewport(c->vp[0], c->vp[1], c->vp[2], c->vp[3], c->vp[4], c->vp[5]);
        GXSetProjection(c->proj, (c->flags & 1) ^ 1);
    }
}

static inline void Clear(Cam *c) {
    s32 i, j;
    c = Cur(c);
    if (c != NULL) {
        c->x118 = 0;
        for (j = 0; j < 5; j++)
            for (i = 0; i < 5; i++)
                c->t[i][j] = 0;
    }
}

void fn_800675E8(Cam *c) {
    if (c == NULL) c = lbl_803672F8;
    if (c != NULL) {
        lbl_803672F8 = c;
        Apply(Cur(c));
        fn_800661A8(c);
        Clear(c);
        c->count++;
    }
}
