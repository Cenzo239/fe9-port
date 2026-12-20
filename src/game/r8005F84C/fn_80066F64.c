#include "m2c_prelude.h"
extern const f32 lbl_80369224;
extern const f32 lbl_80369228;

/* wip draft (m2c, fixed by hand: stack Vec/GXColor temporaries instead of invented statics): fn_80067304. Not built; compiles with cflags_game but does not match. */

typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 r, g, b, a; } GXColor;

/* light table entry, stride 0x2C (see fn_80066F64 / fn_80067058) */
typedef struct {
    GXColor color0; /* 0x00 */
    GXColor color;  /* 0x04 */
    Vec pos;        /* 0x08 */
    Vec dir;        /* 0x14 */
    f32 refDist;    /* 0x20 */
    f32 unk24;      /* 0x24 */
    f32 unk28;      /* 0x28 */
} LightEntry;

extern Vec lbl_8026B744;
extern Vec lbl_8026B750;
extern GXColor lbl_8036C444;
extern GXColor lbl_8036C448;

extern LightEntry *lbl_80366DDC;

static inline void LightInit(LightEntry *light) {
    Vec dir;
    Vec pos;
    GXColor c0;
    GXColor c1;

    dir = lbl_8026B744;
    light->dir.x = dir.x;
    light->dir.y = dir.y;
    light->dir.z = dir.z;
    pos = lbl_8026B750;
    light->pos.x = pos.x;
    light->pos.y = pos.y;
    light->pos.z = pos.z;
    light->refDist = lbl_80369224;
    c0 = lbl_8036C444;
    light->color0.r = c0.r;
    light->color0.g = c0.g;
    light->color0.b = c0.b;
    light->color0.a = c0.a;
    c1 = lbl_8036C448;
    light->color.r = c1.r;
    light->color.g = c1.g;
    light->color.b = c1.b;
    light->color.a = c1.a;
    light->unk24 = lbl_80369228;
    light->unk28 = lbl_80369228;
}

void fn_80066F64(void) {
    s32 i;
    LightEntry *l = lbl_80366DDC;
    for (i = 0; i < 8; i++, l++) LightInit(l);
}
