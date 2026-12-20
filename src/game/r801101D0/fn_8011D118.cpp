#include "m2c_prelude.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void * fn_800E4688__pt(void *, void *, void *) __asm__(FE9_SYM_PFX "fn_800E4688");
#endif

#include "fe_string.h"

struct SVec { s32 x0; s32 n; String *data; };
struct IVec { s32 x0; s32 n; s32 *data; };
#if TARGET_PC /* size_t: 32-bit long on LLP64 Windows */
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }
#else
inline void *operator new(unsigned long, void *p) { return p; }
#endif
struct Rect { s32 x, y, w, h; Rect() { x = y = w = h = 0; } };
struct Obj {
    u8 pad[0x40]; void *vt; u8 pad1[0x1c];
    s32 x60, x64, x68, x6c; u8 pad2[0x3c];
    SVec xac; IVec xb8; s32 xc4, xc8; Rect xcc; Rect xdc;
    s32 xec; u8 xf0; s32 xf4, xf8; void *xfc;
};
extern "C" {
extern char lbl_8028FDD0[];
void fn_800E4688(void *, void *, void *);
bool fn_800C8EFC(void *);
struct Tok { char s[0x24]; };
Tok fn_800C8D58(void *);
void fn_800CA18C(SVec *, String *, s32, const String *);
void fn_800C9BC4(IVec *, s32 *, s32, const s32 *);
}
static inline void Add(Obj *o, const String &s, s32 v) {
    fn_800CA18C(&o->xac, o->xac.data + o->xac.n, 1, &s);
    fn_800C9BC4(&o->xb8, o->xb8.data + o->xb8.n, 1, &v);
}
static inline void Set(Rect *r, s32 x, s32 y, s32 w, s32 h) { r->x = x; r->y = y; r->w = w; r->h = h; }
extern "C" Obj *fn_8011D118(Obj *o, void *a, void *it) {
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_800E4688__pt(o, a, it);
#else
    fn_800E4688(o, a, (void *)it);
#endif
    o->vt = lbl_8028FDD0;
    o->xac.x0 = 0; o->xac.n = 0; o->xac.data = 0;
    o->xb8.x0 = 0; o->xb8.n = 0; o->xb8.data = 0;
    o->xcc.x = o->xcc.y = o->xcc.w = o->xcc.h = 0;
    o->xdc.x = o->xdc.y = o->xdc.w = o->xdc.h = 0;
    while (fn_800C8EFC(it)) {
        Add(o, String(fn_800C8D58(it).s), 0);
    }
    o->x68 = 8;
    o->x6c = 1;
    o->xc4 = o->x60;
    o->xc8 = o->x64;
    o->xfc = 0;
    Set(&o->xcc, 0, o->xc8, o->x60, o->xc8 + o->xac.n * 16 + 2);
    Set(&o->xdc, o->x60 - 16, 0, o->x60, 16);
    o->xec = 0;
    o->xf0 = 0;
    o->xf4 = 0;
    o->xf8 = 10;
    return o;
}
