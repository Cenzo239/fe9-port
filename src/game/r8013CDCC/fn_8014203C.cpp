#include "m2c_prelude.h"

struct Sz { s16 w, h; };
struct R { u8 pad[0xa]; s16 x0, y0, x1, y1; };
extern "C" void fn_8014203C(R *r, const Sz &s) { r->x1 = r->x0 + s.w; r->y1 = r->y0 + s.h; }
