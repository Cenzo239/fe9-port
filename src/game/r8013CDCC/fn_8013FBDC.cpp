#include "m2c_prelude.h"

struct P { s16 x, y; };
extern "C" P *fn_8013FBDC(P *a, const P &b) { a->x += b.x; a->y += b.y; return a; }
