#include "m2c_prelude.h"

#pragma use_lmw_stmw on

typedef struct ChapTex_801DDE88 {
    s32 id;
    const char *name;
    u32 tex;
} ChapTex_801DDE88;

typedef struct TexInfo_801DDE88 {
    u16 h;
    u16 w;
} TexInfo_801DDE88;

void fn_80007818(f32, f32, f32, f32);
void fn_80007838(f32, f32, f32, f32);
void fn_80007884(void);
void fn_80007898(s32);
void fn_80009F90(u32, s32, s32);
void fn_8000A248(void);
void fn_8000A258(void);
TexInfo_801DDE88 **fn_8006EDD8(u32, s32);

extern ChapTex_801DDE88 lbl_80299A78[40];
extern f32 lbl_8036B634;

static inline ChapTex_801DDE88 *FindChapTex(s32 id) {
    ChapTex_801DDE88 *e = lbl_80299A78;
    s32 i;
    for (i = 0; i < 40; i++, e++) {
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

void fn_801DDE88(s16 x, s16 y, s32 id) {
    ChapTex_801DDE88 *e = FindChapTex(id);
    u32 tex = e != NULL ? e->tex : 0;

    if (tex != 0) {
        TexInfo_801DDE88 *info = *fn_8006EDD8(tex, 0);
        u16 w = info->w;
        u16 h = info->h;

        fn_8000A258();
        fn_80009F90(tex, 0, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838((f32)x, (f32)y, lbl_8036B634, lbl_8036B634);
        fn_80007818((f32)(x + w), (f32)(y + h), (f32)w, (f32)h);
        fn_80007884();
    }
}
#pragma use_lmw_stmw reset
