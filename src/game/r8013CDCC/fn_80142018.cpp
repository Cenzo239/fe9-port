#include "m2c_prelude.h"

struct Sz { s16 w, h; Sz(s16 a, s16 b) : w(a), h(b) {} Sz(const Sz& o) : w(o.w), h(o.h) {} };
struct R { u8 pad[0xa]; s16 x0, y0, x1, y1; };
#if TARGET_PC
/* MWCC returns the Sz through the result slot in r3 (`this` in r4). It is a member pointer
   constant (lbl_802922E4) that fn_80140830 calls as (result, this), and the C callers declare
   `void fn_80142018(Vec2s *out, s16 *)`; clang would return the non-trivial Sz through x8 and
   read `r` from the slot (tools/port/abiscan.py, P3_STUBS round 16) */
extern "C" void fn_80142018(Sz *ret, const R *r) { ret->w = r->x1 - r->x0; ret->h = r->y1 - r->y0; }
#else
extern "C" Sz fn_80142018(const R *r) { return Sz(r->x1 - r->x0, r->y1 - r->y0); }
#endif
