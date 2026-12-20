#include "m2c_prelude.h"
extern const f32 lbl_8036B630;

void fn_8000C188(void *);
typedef struct { u8 pad[0x30]; f32 x30, x34; } FadeObj;
void fn_801DDE44(FadeObj *o) {
    o->x30 += lbl_8036B630;
    if (o->x30 >= o->x34) fn_8000C188(o);
}
