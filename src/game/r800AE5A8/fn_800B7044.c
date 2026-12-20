#include "m2c_prelude.h"

typedef struct Obj { u8 pad[0x184]; struct Obj *next; } Obj;
typedef struct { Obj *head; u8 pad[8]; } List;
extern List lbl_802CA264[];
void fn_8004EA60(Obj *, s32);
s32 fn_800B7044(s32 i) {
    Obj *o = lbl_802CA264[i].head;
    while (o != 0) {
        Obj *n = o->next;
        fn_8004EA60(o, 0);
        o = n;
    }
    return 1;
}

void fn_8004EB14(Obj *, s32);
s32 fn_800B7098(s32 i) {
    Obj *o = lbl_802CA264[i].head;
    while (o != 0) {
        Obj *n = o->next;
        fn_8004EB14(o, 0);
        o = n;
    }
    return 1;
}

void fn_8004F5EC(Obj *, s32);
s32 fn_800B70EC(s32 i) {
    Obj *o = lbl_802CA264[i].head;
    while (o != 0) {
        Obj *n = o->next;
        fn_8004F5EC(o, 0);
        o = n;
    }
    return 1;
}
