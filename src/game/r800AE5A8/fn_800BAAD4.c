#include "m2c_prelude.h"

extern u8 *lbl_802EF4C8[];
extern u8 lbl_8026ECB8[];
void *fn_800A876C(void *);
void *fn_8000D354(s8 *);
void *fn_8000BCA4(void *);
void fn_8011D79C(void *);
void *fn_800C0658(void);
void fn_8011D908(void *, void *);
s32 fn_800BAAD4(void) {
    void *p;
    if (lbl_802EF4C8[0] == 0) return 0;
    p = fn_800A876C(*(void **)(lbl_802EF4C8[0] + 0x188));
    if (fn_8000D354((s8 *)p)) {
        if (fn_8000BCA4(lbl_8026ECB8 + 0xa50)) {
            fn_8011D79C(p);
        } else {
            fn_8011D908(p, fn_800C0658());
        }
    }
    return 0;
}

typedef struct { u8 pad[0x19e]; s8 x; s8 y; u8 pad2[0x280 - 0x1a0]; } Unit;
extern Unit lbl_802B14E4[];
extern u8 lbl_80330708[];
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
void fn_8014CBD8(void *, f32, f32);
s32 fn_800BAB64(u8 id) {
    Unit *u = GetUnit(id);
    if (u) fn_8014CBD8(lbl_80330708, u->x, u->y);
    return 1;
}
