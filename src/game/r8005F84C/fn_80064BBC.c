#include "m2c_prelude.h"

typedef struct { u32 x0; u16 *offs; u8 *x8; } Blk_64BBC;
typedef struct { u8 pad[8]; Blk_64BBC *blk; } Hdr_64BBC;
void fn_80064C4C(void *, void *, f32);
static inline Blk_64BBC *GetBlk(Hdr_64BBC **h) {
    if (!h) return 0;
    if (*h) return (*h)->blk;
    return 0;
}
static inline void *GetEntry(Blk_64BBC *b, s32 i) {
    u16 o = b->offs[i];
    if (o == 0xffff) return 0;
    return (u8 *)b + o;
}
s32 fn_80064BBC(Hdr_64BBC **h, s32 i, void *arg, f32 t) {
#if TARGET_PC /* fn_80069810 passes the animation context as an s32 game address */
    Blk_64BBC *b = GetBlk((Hdr_64BBC **)fe9_i2p((u32)(uintptr_t)h));
#else
    Blk_64BBC *b = GetBlk(h);
#endif
    void *e;
    if (!b) return 0;
    e = GetEntry(b, i);
    if (!e) return 0;
    fn_80064C4C(e, arg, t);
    return 1;
}
