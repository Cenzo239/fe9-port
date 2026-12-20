// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Obj_8013275C {
    void *name;
    void *vtbl;
} Obj_8013275C;

extern u8 lbl_802845E8[128];
extern u8 lbl_802916E0[80];
extern u8 lbl_80291694[76];
extern u8 lbl_80291648[76];
extern u8 lbl_802915FC[76];
extern u8 lbl_802915B0[76];
extern u8 lbl_80291564[76];
extern u8 lbl_80291518[76];
extern u8 lbl_80291428[32];
extern u8 lbl_80291448[84];
extern u8 lbl_8029149C[124];
extern void *lbl_80367AA8;
extern void *lbl_80367AAC;
extern void *lbl_80367AB0;
extern void *lbl_80367AB4;
extern void *lbl_80367AB8;
extern void *lbl_80367ABC;
extern void *lbl_80367AC0;
extern Obj_8013275C lbl_80367AC4;
extern void *lbl_80367ACC;

static inline void BaseCtor_8013275C(Obj_8013275C *o, void *name) {
    o->vtbl = lbl_802845E8;
    o->name = name;
}

static inline void Ctor_8013275C(Obj_8013275C *o) {
    BaseCtor_8013275C(o, lbl_80291428);
    o->vtbl = lbl_8029149C;
}

/* Static initialiser: seven table pointers, the object at lbl_80367AC4 (inlined constructor
   chain: base vtable + name, then its own vtable) and one more pointer. */
void fn_8013275C(void) {
    lbl_80367AA8 = lbl_802916E0;
    lbl_80367AAC = lbl_80291694;
    lbl_80367AB0 = lbl_80291648;
    lbl_80367AB4 = lbl_802915FC;
    lbl_80367AB8 = lbl_802915B0;
    lbl_80367ABC = lbl_80291564;
    lbl_80367AC0 = lbl_80291518;
    Ctor_8013275C(&lbl_80367AC4);
    lbl_80367ACC = lbl_80291448;
}
