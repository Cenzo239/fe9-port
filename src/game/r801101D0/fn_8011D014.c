#include "m2c_prelude.h"

void fn_800E43EC(void *);
void fn_800E7C88(void *);
typedef struct { u8 pad[0xc]; u32 xc; } Pad;
extern Pad *lbl_80367240;
typedef struct { void *x0; u8 pad[0xac]; s32 xb0; u8 pad2[0x38]; s32 xec; u8 xf0; s32 xf4, xf8; } Obj;
void fn_8011D014(Obj *o) {
    void *p;
    u32 keys;
    fn_800E43EC(o);
    keys = lbl_80367240->xc;
    p = o->x0;
    if (o->xf0) {
        if (keys & 8) o->xec--;
        else if (keys & 4) o->xec++;
        else if (keys & 1) o->xec -= 10;
        else if (keys & 2) o->xec += 10;
        if (o->xec < 0) o->xec = 0;
        if (o->xec >= o->xb0) o->xec = o->xb0 - 1;
        if (o->xec >= o->xf4 + o->xf8) o->xf4 = o->xec - o->xf8 + 1;
        else if (o->xec < o->xf4) o->xf4 = o->xec;
        fn_800E7C88(p);
    }
}
