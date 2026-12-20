#include "m2c_prelude.h"

#pragma cplusplus on
#pragma use_lmw_stmw on

struct Unit_8006FE44;
struct UnitData_8006FE44 {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual const char *GetName(Unit_8006FE44 *u); /* 0x18 */
};

struct Unit_8006FE44 {
    u8 pad00[0x30];
    s16 x; /* 0x30 */
    s16 y; /* 0x32 */
    UnitData_8006FE44 *data; /* 0x34 */
};

struct UnitList_8006FE44 {
    u8 pad00[0x40];
    u8 ids[0x20]; /* 0x40 */
    s8 count;     /* 0x60 */
};

struct Base4_8006FE44 {
    s32 x0;
};

struct TextWin_8006FE44 : Base4_8006FE44 {
    virtual char *GetText();  /* 0x08 */
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48();
    virtual s16 GetHeight(); /* 0x4C */
    virtual s16 GetWidth();  /* 0x50 */

    s16 maxTextW; /* 0x08 */
    u8 pad0A[6];
    s16 centerX;  /* 0x10 */
};

extern "C" {
Unit_8006FE44 *fn_8000B908(u8);
s32 fn_80010428(char **, s32, f32);
s32 fn_80010B78(const char *, s32, f32);
extern f32 lbl_803692E0;
}

static inline void LayoutUnits_8006FE44(TextWin_8006FE44 *w, UnitList_8006FE44 *l) {
    s32 i;
    s8 n;
    s16 tw;
    s16 width;
    s16 step;
    s16 x;
    s16 h;

    for (w->maxTextW = i = 0; i < (n = l->count); i++) {
        tw = fn_80010B78(fn_8000B908(l->ids[i])->data->GetName(fn_8000B908(l->ids[i])), -1, lbl_803692E0);
        if (tw >= w->maxTextW) {
            w->maxTextW = tw;
        }
    }
    width = w->GetWidth();
    step = width / (n + 1);
    x = step;
    h = w->GetHeight();
    for (i = 0; i < n; i++) {
        fn_8000B908(l->ids[i])->x = x;
        fn_8000B908(l->ids[i])->y = h;
        x += step;
    }
}

extern "C" void fn_8006FE44(TextWin_8006FE44 *w, UnitList_8006FE44 *l) {
    s16 lineW;
    s16 maxW;
    char *p;

    LayoutUnits_8006FE44(w, l);
    lineW = 0;
    maxW = -1;
    p = w->GetText();
    while (*p != 0) {
        switch (*p) {
        case '\n':
            if (lineW > maxW) {
                maxW = lineW;
            }
            lineW = 0;
            p++;
            break;
        default:
            lineW += fn_80010428(&p, -1, lbl_803692E0);
            break;
        }
    }
    if (lineW > maxW) {
        maxW = lineW;
    }
    w->centerX = (w->GetWidth() - maxW) >> 1;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
