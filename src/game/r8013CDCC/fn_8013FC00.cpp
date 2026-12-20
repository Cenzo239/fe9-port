#include "m2c_prelude.h"

struct P { s16 x, y; };
extern "C" void fn_8013FC00(P *d, const P &s) { *d = s; }

extern "C" void fn_8013FC14(P *d, const P &s) { *d = s; }
