#include "m2c_prelude.h"

struct P0 { s16 x, y; };
struct Pt : P0 { Pt() {} Pt(s16 a, s16 b) { x = a; y = b; } Pt &operator+=(const Pt &o) { x += o.x; y += o.y; return *this; } };
#if TARGET_PC
/* MWCC returns the Pt through a hidden first argument and every caller passes it (dst, a, b);
   clang would return the 4-byte struct in a register and read dst as a (the Support list's
   scroll bar lost its parent offset in fn_8013F748) */
extern "C" Pt *fn_8013FC28(Pt *r, const Pt &a, const Pt &b) {
    Pt t = a; t += b; *r = t; return r;
}
#else
extern "C" Pt fn_8013FC28(const Pt &a, const Pt &b) {
    Pt r = a; r += b; return r;
}
#endif
