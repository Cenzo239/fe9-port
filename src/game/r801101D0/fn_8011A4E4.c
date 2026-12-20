#include "m2c_prelude.h"

/* Function-level statics: nine state objects that only hold a vtable, and the state
   machine itself (guard bytes written out by hand). */
extern s8 lbl_803679F5;
extern void *lbl_803679F8;
extern u8 lbl_8028FD5C[];
extern s8 lbl_803679FC;
extern void *lbl_80367A00;
extern u8 lbl_8028FD08[];
extern s8 lbl_80367A04;
extern void *lbl_80367A08;
extern u8 lbl_8028FCB4[];
extern s8 lbl_80367A0C;
extern void *lbl_80367A10;
extern u8 lbl_8028FC60[];
extern s8 lbl_80367A14;
extern void *lbl_80367A18;
extern u8 lbl_8028FC0C[];
extern s8 lbl_80367A1C;
extern void *lbl_80367A20;
extern u8 lbl_8028FBB8[];
extern s8 lbl_80367A24;
extern void *lbl_80367A28;
extern u8 lbl_8028FB64[];
extern s8 lbl_80367A2C;
extern void *lbl_80367A30;
extern u8 lbl_8028FB10[];
extern s8 lbl_80367A34;
extern void *lbl_80367A38;
extern u8 lbl_8028FABC[];
extern s8 lbl_80367A3C;
typedef struct { void *x0; void *vt; } Machine;
extern Machine lbl_80367A40;
extern u8 lbl_802845E8[], lbl_80286664[], lbl_80286590[], lbl_8028F7EC[], lbl_8028FA3C[];
typedef struct { u8 pad[8]; u8 x8; u8 pad2[0x10]; } Cur;
extern Cur lbl_802EF4C8;
void fn_80024398(Machine *, void *, s32);
void fn_8011A4E4(void *owner) {
    if (!lbl_803679F5) {
        lbl_803679F8 = lbl_8028FD5C;
        lbl_803679F5 = 1;
    }
    if (!lbl_803679FC) {
        lbl_80367A00 = lbl_8028FD08;
        lbl_803679FC = 1;
    }
    if (!lbl_80367A04) {
        lbl_80367A08 = lbl_8028FCB4;
        lbl_80367A04 = 1;
    }
    if (!lbl_80367A0C) {
        lbl_80367A10 = lbl_8028FC60;
        lbl_80367A0C = 1;
    }
    if (!lbl_80367A14) {
        lbl_80367A18 = lbl_8028FC0C;
        lbl_80367A14 = 1;
    }
    if (!lbl_80367A1C) {
        lbl_80367A20 = lbl_8028FBB8;
        lbl_80367A1C = 1;
    }
    if (!lbl_80367A24) {
        lbl_80367A28 = lbl_8028FB64;
        lbl_80367A24 = 1;
    }
    if (!lbl_80367A2C) {
        lbl_80367A30 = lbl_8028FB10;
        lbl_80367A2C = 1;
    }
    if (!lbl_80367A34) {
        lbl_80367A38 = lbl_8028FABC;
        lbl_80367A34 = 1;
    }
    if (!lbl_80367A3C) {
        lbl_80367A40.vt = lbl_802845E8;
        lbl_80367A40.vt = lbl_80286664;
        lbl_80367A40.vt = lbl_80286590;
        lbl_80367A40.x0 = lbl_8028F7EC;
        lbl_80367A40.vt = lbl_8028FA3C;
        lbl_80367A3C = 1;
    }
    lbl_802EF4C8.x8 = 0;
    fn_80024398(&lbl_80367A40, owner, 0);
}
