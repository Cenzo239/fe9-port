#include "m2c_prelude.h"
extern const f32 lbl_8036A1E8;

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_161 ""
static void StringPool_80274508(const char **p) {
    *p = "-\000C\000B\000A\000\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o\000Terminate\000Skip\000Opened\000Mine\000Fragile\000Unused\000Torch\000Shooter\000Unused2\000Pit\000Rock\000Tmp\000DoorOpened\000RoofOpened\000TBoxOpened\000VillageVisited\000VillageDestroyed\000FalledPit\000FalledRock\000Animated\000Hide\000\223\372\226{\214\352\000English\000German\000French\000Spanish\000Italian\000Dutch\000BMapSallyCursorProc\000E_SallyToken\000BMapSallyProc\000PID_IKE\000RestoreSallyDisposition\000FinalDisposition";
    *p = S_161;
}

typedef struct {
    void *vt; s32 x4; s16 x8, xa, xc, xe, x10, x12, x14, x16, x18, x1a, x1c; u8 x1e, x1f, x20, x21; s16 x22, x24; f32 x28, x2c, x30; u32 x34; s32 x38;
    s32 x3c, x40, x44, x48; u8 x4c; s16 x4e, x50, x52, x54; s32 x58;
} Prim;
typedef struct { u8 pad[0x44]; void *x44; } Parent;
extern u8 lbl_8028FDB0[], lbl_80292230[], lbl_80293C84[], lbl_80293C58[];
void *fn_8013FF94(void *, s32, s32);
void *fn_800C42D8(u32);
void fn_801400F4(void *, Prim *);
u32 strlen(const char *);
void fn_800C96F8(void *, const char *, u32);
void fn_8000A420(void *);
void fn_8000C188(void *);
static inline Prim *NewPrim(void) {
    Prim *p = (Prim *)fn_800C42D8(0x5c);
    if (p) {
        p->vt = lbl_8028FDB0;
        p->x4 = 0;
        p->vt = lbl_80292230;
        p->x8 = -1;
        p->xa = 0;
        p->xc = 0x190;
        p->xe = 0x260;
        p->x10 = 0x1c0;
        p->x12 = 0;
        p->x14 = 0;
        p->x16 = 0x260;
        p->x18 = 0x30;
        p->x1a = 0;
        p->x1c = 0;
        p->x1e = 0xff;
        p->x1f = 0xff;
        p->x20 = 0xff;
        p->x21 = 0xff;
        p->x22 = 0x316;
        p->x24 = 0;
        p->x28 = lbl_8036A1E8;
        p->x2c = lbl_8036A1E8;
        p->x30 = lbl_8036A1E8;
        p->x34 = 0;
        p->x38 = 0;
        p->vt = lbl_80293C84;
        p->x3c = 0;
        p->x40 = 0;
        p->x44 = 0;
        p->x40 = 0;
        p->x48 = 0;
        p->x4c = 1;
        p->x4e = 0;
        p->x50 = 0;
        p->x52 = 0;
        p->x54 = 0;
        p->vt = lbl_80293C58;
        p->x58 = 1;
        p->x4e = 0x30;
        p->x52 = 0x30;
    }
    return p;
}
static inline void Assign(void *s, const char *c) { fn_800C96F8(s, c, strlen(c)); }
static inline void AddPrim(Parent *parent) {
    Prim *p = NewPrim();
    Prim *q;
    p->x8 = -0x1000;
    p->x48 = 1;
    Assign(&p->x3c, S_161);
    p->x34 |= 0x10;
    p->x58 = 1;
    fn_801400F4(parent, p);
    q = fn_8013FF94(parent, -0x1000, 0);
    if (q) q->x58 = 0;
}
typedef struct { u8 pad[8]; u8 x8; u8 pad2[0x10]; } Cur;
extern Cur lbl_802EF4C8;
void fn_8000C070(void *, s32);
void fn_8011ACFC(void);
void fn_80117F98(Parent *parent) {
    switch (lbl_802EF4C8.x8) {
    case 0x81:
        fn_8000C070(parent, 0x13);
        break;
    default:
        fn_8000A420(parent->x44);
        AddPrim(parent);
        fn_8011ACFC();
        fn_8000C188(parent);
        break;
    }
}
