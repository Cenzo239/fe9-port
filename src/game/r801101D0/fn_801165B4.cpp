#include "m2c_prelude.h"
#if TARGET_PC
#define FE9_DEF_fn_801165B4
#endif

#include "fe_string.h"
extern "C" char lbl_80273DF8[];
#if !TARGET_PC
extern "C" String fn_80199318(void *);
#endif
#if TARGET_PC
/* slot-first entry (MWCC sret ABI, see fe_string.h) */
static String fn_801165B4_impl(u8 *o);
extern "C" void fn_801165B4(String *ret, u8 *o) { String r = fn_801165B4_impl(o); fn_800C9B6C(ret, &r); }
static String fn_801165B4_impl(u8 *o) {
#else
extern "C" String fn_801165B4(u8 *o) {
#endif
    void *t = *(void **)(o + 0x11c);
    if (t) return fn_80199318(t);
    return String(lbl_80273DF8 + 0x1c);
}
