#include "m2c_prelude.h"

typedef struct { u8 pad[0xc]; s8 type; } Ev;
typedef struct { u8 pad[0x30]; Ev *cur; s32 type; u8 (*match)(Ev *); } EvProc;
extern u8 lbl_8028D4F8[];
extern u8 lbl_80330708[];
extern char lbl_8026FC78[];
extern u32 lbl_80367110;
Ev *fn_80013B60(Ev *);
u8 *fn_8000CAA0(void *, void *);
void fn_800BDBC8(void *, char *);
void fn_8000C188(void *);
void fn_800C054C(EvProc *p) {
    while (p->cur) {
        if (p->cur->type == p->type && p->match(p->cur)) {
            Ev *e = p->cur;
            *(Ev **)(fn_8000CAA0(lbl_8028D4F8, p) + 0x30) = e;
            fn_800BDBC8(lbl_80330708 + 0xb4, lbl_8026FC78 + 0x11c);
            lbl_80367110 &= ~1;
            p->cur = fn_80013B60(p->cur);
            if (p->cur) return;
            break;
        }
        p->cur = fn_80013B60(p->cur);
    }
    fn_8000C188(p);
}
