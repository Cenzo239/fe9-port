#include "m2c_prelude.h"

u8 *fn_8003F87C(s32, s32);
s32 fn_8005C6A0(char *);
extern f32 lbl_803692AC;

typedef struct Vtx20 {
    u8 pad[8];
    u8 r, g, b;
    u8 pad2[0x20 - 0xb];
} Vtx20;

static inline void Reloc(u8 *m) {
    u32 *h = *(u32 **)(m + 0x48);
    if (h != NULL) {
        h[0] += (u32)h;
        h[1] += (u32)h;
    }
}

static inline s32 Clamp(s32 v) {
    if (v > 0xff) v = 0xff;
    return v;
}

static inline void Scale(u8 *m, s32 z) {
    s32 i;
    f32 s = lbl_803692AC;
    for (i = z; i < *(u16 *)(m + 0x54); i++) {
        Vtx20 *v = &(*(Vtx20 **)(m + 0x34))[i];
        s32 r = s * v->r;
        s32 g = s * v->g;
        s32 b = s * v->b;
        if (r > 0xff) r = 0xff;
        if (g > 0xff) g = 0xff;
        if (b > 0xff) b = 0xff;
        v->r = r; v->g = g; v->b = b;
    }
}

u8 *fn_8006CCBC(s32 id, s32 k) {
    u8 ok = 1;
    u8 *m;
    if (fn_8005C6A0((char *)id) & 0x4000) ok = 0;
    m = fn_8003F87C(id, k);
    if (ok) {
        Reloc(m);
        Scale(m, 0);
    }
    return m;
}

u8 *fn_8006CE14(s32 id) {
    u8 ok = 1;
    u8 *m;
    if (fn_8005C6A0((char *)id) & 0x4000) ok = 0;
    m = fn_8003F87C(id, 0);
    if (ok) {
        Reloc(m);
        Scale(m, 0);
    }
    return m;
}

/* in fn_8006CCBC.c */
