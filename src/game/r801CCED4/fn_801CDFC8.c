#include "m2c_prelude.h"

typedef struct { u8 pad[0xa]; s16 xa, xc, xe, x10, x12, x14, x16, x18; u8 pad2[0x78 - 0x1a]; s32 x78; } O_801CDFC8;
static inline s16 W(O_801CDFC8 *o) { return o->xe - o->xa; }
static inline s16 H(O_801CDFC8 *o) { return o->x10 - o->xc; }
static inline void Set(O_801CDFC8 *o, s16 a, s16 b, s16 c, s16 d) { o->x12 = a; o->x14 = b; o->x16 = c; o->x18 = d; }
static inline void Move(O_801CDFC8 *o, s16 x, s16 y) { o->xe = x + W(o); o->xa = x; o->x10 = y + H(o); o->xc = y; }
void fn_801CDFC8(O_801CDFC8 *o) {
    s32 w = 0x128;
    if (o->x78 != 0) w = 0x140;
    o->xe = o->xa + w;
    Set(o, 0x10, 8, W(o) - 0x10, H(o) - 8);
    Move(o, (0x200 - W(o)) >> 1, o->xc);
}

extern u8 lbl_802986A8[];
u8 *fn_8000CAA0(void *, void *);
void fn_801403F0(void *);
u32 strlen(const char *);
void fn_800C96F8(void *, char *, u32);
static inline u8 *New_801CE070(void *parent) {
    u8 *p = fn_8000CAA0(lbl_802986A8, parent);
    if (p) {
        fn_801403F0(p);
        *(s32 *)(p + 0x40) = 0;
        *(s32 *)(p + 0x44) = 0;
        *(s32 *)(p + 0x4c) = 0;
        *(s32 *)(p + 0x50) = 0;
        *(s32 *)(p + 0x54) = 0;
        *(s32 *)(p + 0x58) = 0;
        *(s32 *)(p + 0x5c) = 0;
        *(s32 *)(p + 0x58) = 0;
        *(s32 *)(p + 0x48) = 0;
    }
    return p;
}
u8 *fn_801CE070(s32 a, char *str, void *parent) {
    u8 *p = New_801CE070(parent);
    *(s32 *)(p + 0x4c) = 0;
    *(s32 *)(p + 0x50) = a;
    fn_800C96F8(p + 0x54, str, strlen(str));
    return p;
}

static inline u8 *New_801CE11C(void *parent) {
    u8 *p = fn_8000CAA0(lbl_802986A8, parent);
    if (p) {
        fn_801403F0(p);
        *(s32 *)(p + 0x40) = 0;
        *(s32 *)(p + 0x44) = 0;
        *(s32 *)(p + 0x4c) = 0;
        *(s32 *)(p + 0x50) = 0;
        *(s32 *)(p + 0x54) = 0;
        *(s32 *)(p + 0x58) = 0;
        *(s32 *)(p + 0x5c) = 0;
        *(s32 *)(p + 0x58) = 0;
        *(s32 *)(p + 0x48) = 0;
    }
    return p;
}
u8 *fn_801CE11C(s32 a, char *str, s32 b, void *parent) {
    u8 *p = New_801CE11C(parent);
    *(s32 *)(p + 0x4c) = b;
    *(s32 *)(p + 0x50) = a;
    fn_800C96F8(p + 0x54, str, strlen(str));
    return p;
}
