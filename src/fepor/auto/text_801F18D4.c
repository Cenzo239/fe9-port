// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* Static initialiser: the 9-entry array at lbl_80339270, then the object at lbl_803392B8 through
   its inlined constructor chain (each level stores its vtable; the base also stores the name). */
typedef struct Obj_801F18D4 {
    void *name;
    void *vtbl;
} Obj_801F18D4;

extern u8 lbl_80339270[];
extern u8 lbl_803392B8[];
extern u8 lbl_802845E8[];
extern u8 lbl_80286664[];
extern u8 lbl_802863BC[];
extern u8 lbl_802866E4[];
extern u8 lbl_802861E4[];
extern u8 lbl_8029A758[];
extern u8 lbl_8029A7F4[];

static inline void Ctor1_801F18D4(Obj_801F18D4 *o, void *name) {
    o->vtbl = lbl_802845E8;
    o->name = name;
}

static inline void Ctor2_801F18D4(Obj_801F18D4 *o, void *name) {
    Ctor1_801F18D4(o, name);
    o->vtbl = lbl_80286664;
}

static inline void Ctor3_801F18D4(Obj_801F18D4 *o, void *name) {
    Ctor2_801F18D4(o, name);
    o->vtbl = lbl_802863BC;
}

static inline void Ctor4_801F18D4(Obj_801F18D4 *o, void *name) {
    Ctor3_801F18D4(o, name);
    o->vtbl = lbl_802866E4;
}

static inline void Ctor5_801F18D4(Obj_801F18D4 *o, void *name) {
    Ctor4_801F18D4(o, name);
    o->vtbl = lbl_802861E4;
}

static inline void Ctor6_801F18D4(Obj_801F18D4 *o) {
    Ctor5_801F18D4(o, lbl_8029A758);
    o->vtbl = lbl_8029A7F4;
}

void fn_801F18D4(void) {
    void __construct_array(void *, void (*)(void), void *, s32, s32);
    void fn_801F196C(void);

    __construct_array(lbl_80339270, fn_801F196C, 0, 8, 9);
    Ctor6_801F18D4((Obj_801F18D4 *)lbl_803392B8);
}
